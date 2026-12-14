#pragma once
#include <vector>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include "NeighborPathXml.h"

// Reader for the "Re:Neighbour" routine language (routine.nsc): a small
// Python-like script. It is an authoring format only. It compiles to the same
// validated expanded XML jobs as the JSON format, so there is no second
// scheduler: every statement becomes an engine job, a variable edit or a goto.
//
// Execution model (matches the original code the files are exported from):
//   * a "step N" block runs whenever the neighbour finished his task;
//   * conditions and variable edits run at once, tasks given with do(...) are
//     queued and start after the block, next_step(...) selects the next block;
//   * to keep exactly that order the compiler follows every condition path and
//     emits "edits, then tasks, then the jump" for each of them.
namespace NeighborPathNsc {
struct Error { std::string message; unsigned line; };
[[noreturn]] static void reject(unsigned line,const std::string& text) { throw Error{text,line}; }

// ---------------------------------------------------------------- tokens
enum { T_NAME,T_NUM,T_STR,T_OP,T_NL,T_IND,T_DED,T_END };
struct Tok { int type=T_END; std::string text; long long number=0; unsigned line=0; };

static std::vector<Tok> lex(const std::string& source) {
    std::vector<Tok> out;
    size_t i=0;const size_t n=source.size();unsigned line=1;int depth=0;bool lineStart=true;
    std::vector<unsigned> indents{0};
    if(n>=3&&static_cast<unsigned char>(source[0])==0xef&&static_cast<unsigned char>(source[1])==0xbb&&static_cast<unsigned char>(source[2])==0xbf)i=3;
    auto push=[&](int type,std::string text={},long long number=0) { out.push_back(Tok{type,std::move(text),number,line}); };
    while(i<n) {
        if(lineStart&&depth==0) {
            unsigned column=0;size_t j=i;
            while(j<n&&(source[j]==' '||source[j]=='\t')) {
                if(source[j]=='\t')reject(line,"tabs are not allowed, indent with 4 spaces");
                ++column;++j;
            }
            if(j>=n) { i=j;break; }
            if(source[j]=='\r'||source[j]=='\n'||source[j]=='#') {
                while(j<n&&source[j]!='\n')++j;
                if(j<n) { ++j;++line; }
                i=j;continue;
            }
            i=j;lineStart=false;
            if(column>indents.back()) { indents.push_back(column);push(T_IND); }
            else while(column<indents.back()) {
                indents.pop_back();push(T_DED);
                if(column>indents.back())reject(line,"inconsistent indentation");
            }
        }
        const char c=source[i];
        if(c=='\n') {
            ++i;
            if(depth==0) { if(!out.empty()&&out.back().type!=T_NL)push(T_NL);lineStart=true; }
            ++line;continue;
        }
        if(c==' '||c=='\t'||c=='\r') { ++i;continue; }
        if(c=='#') { while(i<n&&source[i]!='\n')++i;continue; }
        if(c=='"'||c=='\'') {
            std::string text;++i;bool closed=false;
            while(i<n) {
                const char d=source[i];
                if(d==c) { ++i;closed=true;break; }
                if(d=='\n'||d=='\r')break;
                if(d=='\\') {
                    if(i+1>=n)break;
                    const char e=source[i+1];
                    if(e=='n')text+='\n'; else if(e=='t')text+='\t'; else if(e=='\\'||e=='"'||e=='\'')text+=e;
                    else reject(line,"unknown escape in a string");
                    i+=2;continue;
                }
                if(static_cast<unsigned char>(d)<32)reject(line,"control character in a string");
                text+=d;++i;
                if(text.size()>512)reject(line,"string is longer than 512 characters");
            }
            if(!closed)reject(line,"string is not closed");
            push(T_STR,std::move(text));continue;
        }
        if(c>='0'&&c<='9') {
            long long value=0;size_t j=i;
            if(c=='0'&&j+1<n&&(source[j+1]=='x'||source[j+1]=='X')) {
                j+=2;size_t start=j;
                while(j<n&&isxdigit(static_cast<unsigned char>(source[j]))) {
                    const char d=source[j];value=value*16+(d<='9'?d-'0':(d|32)-'a'+10);
                    if(value>0x7fffffff)reject(line,"number is too large");++j;
                }
                if(j==start)reject(line,"hexadecimal number without digits");
            } else while(j<n&&source[j]>='0'&&source[j]<='9') {
                value=value*10+(source[j]-'0');if(value>0x7fffffff)reject(line,"number is too large");++j;
            }
            if(j<n&&(isalnum(static_cast<unsigned char>(source[j]))||source[j]=='_'))reject(line,"invalid number");
            push(T_NUM,source.substr(i,j-i),value);i=j;continue;
        }
        if(isalpha(static_cast<unsigned char>(c))||c=='_') {
            size_t j=i;while(j<n&&(isalnum(static_cast<unsigned char>(source[j]))||source[j]=='_'))++j;
            push(T_NAME,source.substr(i,j-i));i=j;continue;
        }
        if(i+1<n) {
            const std::string two=source.substr(i,2);
            if(two=="=="||two=="!="||two=="<="||two==">=") { push(T_OP,two);i+=2;continue; }
        }
        if(strchr("+-*&|^<>=(),:.",c)) {
            if(c=='(')++depth; else if(c==')') { if(!depth)reject(line,"unexpected ')'");--depth; }
            push(T_OP,std::string(1,c));++i;continue;
        }
        reject(line,std::string("unexpected character '")+c+"'");
    }
    if(depth)reject(line,"missing ')'");
    if(!out.empty()&&out.back().type!=T_NL)push(T_NL);
    while(indents.size()>1) { indents.pop_back();push(T_DED); }
    push(T_END);
    return out;
}

// ------------------------------------------------------------------- AST
struct Expr;using ExprP=std::shared_ptr<Expr>;
struct Expr {
    enum Kind { Num,Str,Bool,Name,Bin,Un,Call } kind=Num;
    long long number=0;std::string text;unsigned line=0;
    std::vector<ExprP> args;std::vector<std::pair<std::string,ExprP>> named;
};
struct Stmt;using StmtP=std::shared_ptr<Stmt>;using List=std::vector<StmtP>;
struct Stmt {
    enum Kind { Pass,Assign,Call,If,Match } kind=Pass;
    unsigned line=0;std::string name;ExprP expr;
    struct Branch { ExprP condition;List body;std::vector<ExprP> values;bool otherwise=false; };
    std::vector<Branch> branches;List elseBody;bool hasElse=false;
};
struct Block { std::vector<unsigned> steps;List body;unsigned line=0; };
struct Module {
    std::string level;
    std::map<std::string,bool> variables; // name -> single byte
    std::vector<Block> blocks;
    List every;bool hasEvery=false;bool hasOther=false;
    std::vector<std::string> notes;
};

// ---------------------------------------------------------------- parser
struct Parser {
    std::vector<Tok> t;size_t p=0;
    const Tok& cur() const { return t[p]; }
    bool op(const char* text) const { return cur().type==T_OP&&cur().text==text; }
    bool name(const char* text) const { return cur().type==T_NAME&&cur().text==text; }
    void expectOp(const char* text) {
        if(!op(text))reject(cur().line,std::string("expected '")+text+"'");
        ++p;
    }
    void endLine() {
        if(cur().type!=T_NL&&cur().type!=T_END)reject(cur().line,"unexpected text at the end of the line");
        if(cur().type==T_NL)++p;
    }
    ExprP make(Expr::Kind kind,unsigned line) { auto e=std::make_shared<Expr>();e->kind=kind;e->line=line;return e; }
    ExprP binary(const std::string& o,ExprP a,ExprP b,unsigned line) {
        auto e=make(Expr::Bin,line);e->text=o;e->args={std::move(a),std::move(b)};return e;
    }
    ExprP parseOr() {
        auto left=parseAnd();
        while(name("or")) { auto line=cur().line;++p;left=binary("or",left,parseAnd(),line); }
        return left;
    }
    ExprP parseAnd() {
        auto left=parseNot();
        while(name("and")) { auto line=cur().line;++p;left=binary("and",left,parseNot(),line); }
        return left;
    }
    ExprP parseNot() {
        if(name("not")) { auto e=make(Expr::Un,cur().line);++p;e->text="not";e->args={parseNot()};return e; }
        return parseCompare();
    }
    ExprP parseCompare() {
        auto left=parseBitOr();
        static const char* ops[]={"==","!=","<=",">=","<",">"};
        for(const char* o:ops)if(op(o)) { auto line=cur().line;++p;return binary(o,left,parseBitOr(),line); }
        return left;
    }
    ExprP parseBitOr() { auto l=parseBitXor();while(op("|")) { auto line=cur().line;++p;l=binary("|",l,parseBitXor(),line); }return l; }
    ExprP parseBitXor() { auto l=parseBitAnd();while(op("^")) { auto line=cur().line;++p;l=binary("^",l,parseBitAnd(),line); }return l; }
    ExprP parseBitAnd() { auto l=parseSum();while(op("&")) { auto line=cur().line;++p;l=binary("&",l,parseSum(),line); }return l; }
    ExprP parseSum() {
        auto l=parseTerm();
        while(op("+")||op("-")) { auto o=cur().text;auto line=cur().line;++p;l=binary(o,l,parseTerm(),line); }
        return l;
    }
    ExprP parseTerm() { auto l=parseUnary();while(op("*")) { auto line=cur().line;++p;l=binary("*",l,parseUnary(),line); }return l; }
    ExprP parseUnary() {
        if(op("-")) {
            auto line=cur().line;++p;auto inner=parseUnary();
            if(inner->kind==Expr::Num) { inner->number=-inner->number;return inner; }
            auto e=make(Expr::Un,line);e->text="-";e->args={inner};return e;
        }
        return parsePrimary();
    }
    ExprP parsePrimary() {
        const Tok token=cur();
        if(token.type==T_NUM) { ++p;auto e=make(Expr::Num,token.line);e->number=token.number;return e; }
        if(token.type==T_STR) { ++p;auto e=make(Expr::Str,token.line);e->text=token.text;return e; }
        if(token.type==T_OP&&token.text=="(") { ++p;auto e=parseOr();expectOp(")");return e; }
        if(token.type==T_NAME) {
            ++p;
            if(token.text=="True"||token.text=="False") { auto e=make(Expr::Bool,token.line);e->number=token.text=="True";return e; }
            if(op("(")) {
                ++p;auto e=make(Expr::Call,token.line);e->text=token.text;
                while(!op(")")) {
                    if(cur().type==T_NAME&&t[p+1].type==T_OP&&t[p+1].text=="=") {
                        auto key=cur().text;p+=2;e->named.emplace_back(key,parseOr());
                    } else {
                        if(!e->named.empty())reject(cur().line,"a positional argument cannot follow name=value");
                        e->args.push_back(parseOr());
                    }
                    if(op(","))++p; else if(!op(")"))reject(cur().line,"expected ',' or ')'");
                }
                ++p;return e;
            }
            auto e=make(Expr::Name,token.line);e->text=token.text;return e;
        }
        reject(token.line,"expected a value");
    }
    List block() {
        List list;
        if(cur().type==T_NL) {
            ++p;
            if(cur().type!=T_IND)reject(cur().line,"expected an indented block");
            ++p;
            while(cur().type!=T_DED) {
                if(cur().type==T_END)reject(cur().line,"unexpected end of the file");
                list.push_back(statement());
            }
            ++p;
        } else list.push_back(statement());
        if(list.empty())reject(cur().line,"empty block (use pass)");
        return list;
    }
    StmtP statement() {
        auto s=std::make_shared<Stmt>();s->line=cur().line;
        if(cur().type==T_IND)reject(cur().line,"unexpected indentation");
        if(name("pass")) { ++p;endLine();s->kind=Stmt::Pass;return s; }
        if(name("if")) {
            ++p;s->kind=Stmt::If;
            Stmt::Branch first;first.condition=parseOr();expectOp(":");first.body=block();s->branches.push_back(std::move(first));
            while(name("elif")) {
                ++p;Stmt::Branch next;next.condition=parseOr();expectOp(":");next.body=block();s->branches.push_back(std::move(next));
            }
            if(name("else")) { ++p;expectOp(":");s->elseBody=block();s->hasElse=true; }
            return s;
        }
        if(name("elif")||name("else"))reject(cur().line,"'"+cur().text+"' without a matching 'if'");
        if(name("match")) {
            ++p;s->kind=Stmt::Match;s->expr=parseOr();expectOp(":");
            if(cur().type!=T_NL)reject(cur().line,"expected a block of 'case' lines");
            ++p;if(cur().type!=T_IND)reject(cur().line,"expected an indented block");++p;
            while(cur().type!=T_DED) {
                if(!name("case"))reject(cur().line,"expected 'case'");
                ++p;Stmt::Branch branch;
                if(cur().type==T_NAME&&cur().text=="_") { ++p;branch.otherwise=true; }
                else do { branch.values.push_back(parseOr()); } while(op(",")&&(++p,true));
                expectOp(":");branch.body=block();s->branches.push_back(std::move(branch));
            }
            ++p;
            if(s->branches.empty())reject(s->line,"match without cases");
            return s;
        }
        auto e=parseOr();
        if(op("=")) {
            if(e->kind!=Expr::Name)reject(cur().line,"only a variable can be assigned");
            ++p;s->kind=Stmt::Assign;s->name=e->text;s->expr=parseOr();endLine();return s;
        }
        if(e->kind!=Expr::Call)reject(s->line,"expected a statement such as think(...), do(...), next_step(...) or an assignment");
        s->kind=Stmt::Call;s->expr=e;endLine();return s;
    }
    Module module() {
        Module m;
        while(cur().type!=T_END) {
            if(cur().type==T_NL) { ++p;continue; }
            const Tok head=cur();
            if(head.type!=T_NAME)reject(head.line,"expected 'level', 'var', 'step' or a setting at the top level");
            if(head.text=="level") {
                ++p;if(cur().type!=T_STR)reject(cur().line,"level needs a quoted name");m.level=cur().text;++p;endLine();
            } else if(head.text=="step_offset") {
                ++p;if(cur().type!=T_NUM)reject(cur().line,"step_offset needs a number");++p;endLine();
            } else if(head.text=="animal_noise"||head.text=="animal_noise_step"||head.text=="original_noise_reaction") {
                ++p;expectOp("=");(void)parseOr();endLine();
                if(head.text=="animal_noise")m.notes.push_back("animal_noise is ignored: animal alarms are handled by SecondNeighbor/PetAlarm");
            } else if(head.text=="var") {
                ++p;if(cur().type!=T_NAME)reject(cur().line,"var needs a name");
                const std::string variable=cur().text;++p;expectOp("=");
                if(!(name("field")||name("byte_field")))reject(cur().line,"expected field(0x..) or byte_field(0x..)");
                const bool byte=name("byte_field");++p;expectOp("(");
                if(cur().type!=T_NUM)reject(cur().line,"expected a field offset");++p;expectOp(")");endLine();
                if(variable=="step"||variable=="back_step")reject(head.line,"'"+variable+"' is reserved");
                if(!m.variables.emplace(variable,byte).second)reject(head.line,"variable '"+variable+"' is declared twice");
            } else if(head.text=="step") {
                ++p;Block b;b.line=head.line;
                do {
                    if(cur().type!=T_NUM)reject(cur().line,"step needs a number");
                    if(cur().number>4095)reject(cur().line,"step numbers go up to 4095");
                    b.steps.push_back(static_cast<unsigned>(cur().number));++p;
                } while(op(",")&&(++p,true));
                expectOp(":");b.body=block();m.blocks.push_back(std::move(b));
            } else if(head.text=="every_step") {
                ++p;expectOp(":");if(m.hasEvery)reject(head.line,"every_step is declared twice");
                m.every=block();m.hasEvery=true;
            } else if(head.text=="other_steps") {
                ++p;expectOp(":");(void)block();m.hasOther=true;
                m.notes.push_back("other_steps is ignored: only the listed steps are compiled");
            } else reject(head.line,"unknown top-level word '"+head.text+"'");
        }
        return m;
    }
};

// -------------------------------------------------------------- compiler
using Attrs=std::vector<std::pair<std::string,std::string>>;
struct XmlStep { std::string tag;Attrs attrs;std::vector<XmlStep> children; };
// Stock "repair" pairs: broken object -> normal object, taken from the game's own
// repair sequences (see stock-paths.json).
static const std::pair<const char*,const char*> repairPairs[]={
    {"bal/anglegrinder_manipulated","bal/anglegrinder"},{"bal/clothes_food","bal/clothes"},{"bal/foldingchair_pins","bal/foldingchair"},
    {"bas/barbell_sawed","bas/barbell"},{"bas/expander_elastic","bas/expander"},{"bas/tumbledrier_smashed","bas/tumbledrier"},
    {"bas/washingmachine_wine","bas/washingmachine"},{"kit/microwavedirty","kit/microwave"},{"kit/potterswheel_fast","kit/potterswheel"},
    {"kit/stool_pins","kit/stool"},{"lir/phono_nail","lir/phono_open"},{"lir/scoresmeared","lir/score"},{"lir/sofa_broken","lir/sofa"},
    {"lir/stickybook","lir/book"},{"lir/stoolkit_pain","lir/stoolkit"},{"lir/twistedantenna","lir/tv"},{"lir/vinegar","lir/wine"},
    {"toi/toiletstuffed","toi/toilet"},{"wor/cups_black","wor/cups"},{"wor/ladder_cut","wor/ladder"}};

struct Compiler {
    const Module& module;
    struct Event { bool close=false;std::string tag;Attrs attrs;bool open=false; };
    std::vector<Event> out;unsigned labels=0,temporaries=0,line=0,currentStep=0;size_t emitted=0;
    std::set<std::string> stepRefs;std::vector<std::pair<unsigned,unsigned>> refs;
    std::vector<std::string>& notes;
    static constexpr size_t maximum=1800;
    explicit Compiler(const Module& m,std::vector<std::string>& n):module(m),notes(n) {}

    // -- output
    void count() {
        if(++emitted>maximum)reject(line,"step "+std::to_string(currentStep)+" is too branchy: every condition repeats the rest of the block; split it into several steps");
    }
    void raw(const std::string& tag,const Attrs& attrs,bool open=false) {
        count();out.push_back(Event{false,tag,attrs,open});
    }
    void emit(const XmlStep& step) {
        raw(step.tag,step.attrs,!step.children.empty());
        if(!step.children.empty()) { for(const auto& c:step.children)emit(c);out.push_back(Event{true,{},{},false}); }
    }
    std::string newLabel() { return "__nsc_L"+std::to_string(++labels); }
    std::string newTemp() { return "__nsc_t"+std::to_string(++temporaries); }
    void label(const std::string& name) { raw("label",{{"name",name}}); }

    // -- names and values
    static std::string variableName(const std::string& name) { return "nsc_"+name; }
    bool declared(const std::string& name) const { return module.variables.count(name)!=0; }
    // A value usable in an XML attribute. Needs may add helper steps before the job.
    std::string text(const ExprP& e,std::vector<XmlStep>& pre) {
        line=e->line;
        switch(e->kind) {
        case Expr::Str:
            if(!e->text.empty()&&e->text[0]=='$')reject(e->line,"strings cannot start with '$'");
            if(e->text.empty())reject(e->line,"an empty name");
            return e->text;
        case Expr::Num:return std::to_string(e->number);
        case Expr::Bool:return e->number?"1":"0";
        case Expr::Name:
            if(e->text=="me")return "self";
            if(e->text=="step")return "$state";
            if(e->text=="back_step")return "$checkpoint";
            if(declared(e->text))return "$"+variableName(e->text);
            if(e->text.rfind("noise_",0)==0)reject(e->line,"'"+e->text+"' belongs to the Re:Neighbour animal reaction, which this mod replaces with its own alarms");
            reject(e->line,"unknown name '"+e->text+"' (declare variables with var)");
        case Expr::Call:
            if(e->text=="my_name"&&e->args.empty())return "self";
            if(e->text=="first_existing"&&e->args.size()==2) {
                const auto tmp=newTemp();
                pre.push_back(XmlStep{"select",{{"variable",tmp},{"object",text(e->args[0],pre)},{"alternative",text(e->args[1],pre)}},{}});
                return "$"+tmp;
            }
            if(e->text=="find"&&e->args.size()==1&&e->args[0]->kind==Expr::Str)return e->args[0]->text;
            reject(e->line,"'"+e->text+"(...)' cannot be used as a name here");
        default:reject(e->line,"expected a name or a number");
        }
    }
    long long integer(const ExprP& e,const char* what) {
        if(e->kind==Expr::Num||e->kind==Expr::Bool)return e->number;
        reject(e->line,std::string(what)+" must be a number");
    }
    // -- argument access
    struct Args {
        const Expr& call;std::vector<ExprP> positional;std::map<std::string,ExprP> named;
        Args(const Expr& c,std::initializer_list<const char*> positionalNames,std::initializer_list<const char*> keywords,size_t required,bool variadic=false):call(c) {
            std::vector<std::string> names(positionalNames.begin(),positionalNames.end());
            if(!variadic&&c.args.size()>names.size())reject(c.line,c.text+"() takes at most "+std::to_string(names.size())+" values");
            positional=c.args;
            std::map<std::string,ExprP> seen;
            for(const auto& item:c.named) {
                bool keyword=false;
                for(const char* k:keywords)if(item.first==k)keyword=true;
                size_t slot=names.size();
                for(size_t i=0;i<names.size();++i)if(item.first==names[i])slot=i;
                if(slot<names.size()&&slot<c.args.size())reject(c.line,c.text+"(): '"+item.first+"' is given twice");
                if(!keyword&&slot==names.size())reject(c.line,c.text+"(): unknown parameter '"+item.first+"'");
                if(seen.count(item.first))reject(c.line,c.text+"(): '"+item.first+"' is given twice");
                seen[item.first]=item.second;
                if(slot<names.size()) {
                    if(positional.size()<=slot)positional.resize(slot+1);
                    positional[slot]=item.second;
                } else named[item.first]=item.second;
            }
            if(!variadic) {
                if(positional.size()<required)reject(c.line,c.text+"() needs "+std::to_string(required)+" values");
                for(size_t i=0;i<required;++i)if(!positional[i])reject(c.line,c.text+"() needs "+std::to_string(required)+" values");
            }
        }
        ExprP get(size_t index) const { return index<positional.size()?positional[index]:nullptr; }
        ExprP key(const char* k) const { auto f=named.find(k);return f==named.end()?nullptr:f->second; }
    };

    // -- tasks
    static bool simpleChildTag(const std::string& tag) {
        static const std::set<std::string> ok={"use","enter","leave","replace","remove","place","activity","speed","walk","move","object_state","transfer","approach","event","align"};
        return ok.count(tag)!=0;
    }
    std::string speed(const ExprP& e) {
        line=e->line;
        if(e->kind==Expr::Str) {
            static const std::map<std::string,std::string> styles={{"walk","walk"},{"sneak","1"},{"run","run"},{"run_to_toilet","sick"},{"bowling","4"},{"skate","5"},{"pie","6"}};
            auto f=styles.find(e->text);if(f==styles.end())reject(e->line,"unknown walk style '"+e->text+"'");return f->second;
        }
        reject(e->line,"walk_style needs a quoted style name");
    }
    void tasks(const ExprP& call,std::vector<XmlStep>& list,bool child,bool deferred) {
        line=call->line;(void)deferred;
        if(call->kind!=Expr::Call)reject(call->line,"expected a task such as act(...) or walk_to(...)");
        const std::string& n=call->text;
        std::vector<XmlStep> pre;
        auto flat=[&](XmlStep step) {
            for(auto& p:pre)list.push_back(std::move(p));
            pre.clear();list.push_back(std::move(step));
        };
        auto thenChildren=[&](const ExprP& then,std::vector<XmlStep>& children) {
            if(!then)return;
            std::vector<XmlStep> inner;tasks(then,inner,true,false);
            for(auto& c:inner) {
                if(!simpleChildTag(c.tag)||(c.tag=="event"&&c.attrs[0].second!="prank-start")||!c.children.empty())
                    reject(then->line,"then= accepts one simple task: act, sit_in, get_up, walk_to, replace_object, remove_object, add_object, set_object_anim, think_now, walk_style, prank_begins");
                children.push_back(std::move(c));
            }
        };
        if(n=="act") {
            Args a(*call,{"object","anim"},{"interruptible","flag"},2);
            Attrs attrs{{"object",text(a.get(0),pre)},{"action",text(a.get(1),pre)}};
            if(auto i=a.key("interruptible")) { if(integer(i,"interruptible"))attrs.push_back({"option","true"}); }
            if(auto f=a.key("flag")) { if(integer(f,"flag"))notes.push_back("line "+std::to_string(call->line)+": act(flag=...) is ignored"); }
            flat({"use",attrs,{}});return;
        }
        if(n=="walk_to"||n=="step_to") {
            Args a(*call,{"object"},{"interruptible","then"},1);
            bool interruptible=n=="walk_to";
            if(auto i=a.key("interruptible"))interruptible=integer(i,"interruptible")!=0;
            XmlStep step{"approach",{{"object",text(a.get(0),pre)},{"enter",interruptible?"true":"false"}},{}};
            if(n=="step_to"&&!a.key("interruptible"))step.attrs[1].second="false";
            if(child&&a.key("then"))reject(call->line,"then= cannot be nested");
            thenChildren(a.key("then"),step.children);
            flat(std::move(step));return;
        }
        if(n=="walk_to_room") { Args a(*call,{"room"},{},1);flat({"walk",{{"room",text(a.get(0),pre)}},{}});return; }
        if(n=="walk_to_object") {
            Args a(*call,{"object","room"},{},2);
            flat({"move",{{"object",text(a.get(0),pre)},{"room",text(a.get(1),pre)}},{}});return;
        }
        if(n=="sit_in") {
            Args a(*call,{"object"},{"trick_variant"},1);
            Attrs attrs{{"object",text(a.get(0),pre)}};
            if(auto v=a.key("trick_variant"))attrs.push_back({"alternative",text(v,pre)});
            flat({"enter",attrs,{}});return;
        }
        if(n=="get_up") { Args a(*call,{"object"},{},1);flat({"leave",{{"object",text(a.get(0),pre)}},{}});return; }
        if(n=="trick"||n=="trick_scene") {
            const bool scene=n=="trick_scene";
            Args a(*call,{"object"},{"shout_dir","flags","then","anim","at"},1);
            Attrs attrs{{"object",text(a.get(0),pre)}};
            long long dir=a.key("shout_dir")?integer(a.key("shout_dir"),"shout_dir"):0;
            long long flags=a.key("flags")?integer(a.key("flags"),"flags"):0;
            if(dir<0||dir>3)reject(call->line,"shout_dir is 0..3");
            if(flags<0||flags>3)reject(call->line,"flags is 0..3");
            attrs.push_back({"anger",std::to_string(dir)});attrs.push_back({"mode",std::to_string(flags)});
            XmlStep step{"react",attrs,{}};
            if(scene) {
                if(!a.key("anim")||!a.key("at"))reject(call->line,"trick_scene needs anim= and at=");
                if(a.key("then"))reject(call->line,"trick_scene does not take then=");
                step.attrs.push_back({"action",text(a.key("anim"),pre)});step.attrs.push_back({"target",text(a.key("at"),pre)});
            } else {
                if(a.key("anim")||a.key("at"))reject(call->line,"anim= and at= belong to trick_scene");
                thenChildren(a.key("then"),step.children);
            }
            flat(std::move(step));return;
        }
        if(n=="prank_begins") { Args a(*call,{},{},0);flat({"event",{{"type","prank-start"}},{}});return; }
        if(n=="replace_object"||n=="switch_object") {
            Args a(*call,{"from","to"},{"flags","mode"},2);
            Attrs attrs{{"from",text(a.get(0),pre)},{"to",text(a.get(1),pre)}};
            auto f=a.key("flags")?a.key("flags"):a.key("mode");
            if(f) { long long v=integer(f,"flags");if(v<0||v>2)reject(call->line,"flags is 0..2");attrs.push_back({"flags",std::to_string(v)}); }
            flat({"replace",attrs,{}});return;
        }
        if(n=="remove_object") { Args a(*call,{"object"},{},1);flat({"remove",{{"object",text(a.get(0),pre)}},{}});return; }
        if(n=="add_object") { Args a(*call,{"object","room"},{},2);flat({"place",{{"object",text(a.get(0),pre)},{"room",text(a.get(1),pre)}},{}});return; }
        if(n=="set_object_anim"||n=="set_anim") {
            Args a(*call,{"object","anim"},{},2);
            ExprP object=a.get(0);
            if(object->kind==Expr::Call&&object->text=="find"&&object->args.size()==1)object=object->args[0];
            flat({"object_state",{{"object",text(object,pre)},{"value",text(a.get(1),pre)}},{}});return;
        }
        if(n=="put_item"||n=="take_item") {
            Args a(*call,{"object","item"},{},2);
            flat({"transfer",{{"object",text(a.get(0),pre)},{"item",text(a.get(1),pre)},{"direction",n=="put_item"?"give":"take"}},{}});return;
        }
        if(n=="think_now") { Args a(*call,{"name"},{},1);flat({"activity",{{"name",text(a.get(0),pre)},{"deferred","true"}},{}});return; }
        if(n=="walk_style") {
            Args a(*call,{"style"},{},1);
            flat({"speed",{{"value",speed(a.get(0))},{"deferred","true"}},{}});return;
        }
        if(n=="repair") {
            if(child)reject(call->line,"repair cannot be used inside then=");
            Args a(*call,{"object"},{"to"},1);
            const auto object=text(a.get(0),pre);
            for(auto& p:pre)list.push_back(std::move(p));
            pre.clear();
            const auto first=newTemp(),second=newTemp();
            list.push_back({"test",{{"type","action"},{"variable",first},{"object",object},{"action","repair"}},{}});
            list.push_back({"use",{{"object",object},{"action","repair"},{"ifvar",first},{"equals","1"}},{}});
            list.push_back({"set",{{"variable",second},{"value","0"}},{}});
            list.push_back({"test",{{"type","action"},{"variable",second},{"object",object},{"action","clean"},{"ifvar",first},{"equals","0"}},{}});
            list.push_back({"use",{{"object",object},{"action","clean"},{"ifvar",second},{"equals","1"}},{}});
            std::string normal;
            if(auto to=a.key("to"))normal=text(to,pre);
            else for(const auto& pair:repairPairs)if(object==pair.first)normal=pair.second;
            if(normal.empty())notes.push_back("line "+std::to_string(call->line)+": repair(\""+object+"\") has no known normal object; pass to=\"...\" to replace it");
            else list.push_back({"replace",{{"from",object},{"to",normal},{"flags","1"}},{}});
            return;
        }
        if(n=="sequence") {
            Args a(*call,{},{"interruptible"},0,true);
            if(child)reject(call->line,"sequence cannot be nested inside then=");
            bool interruptible=a.key("interruptible")&&integer(a.key("interruptible"),"interruptible")!=0;
            std::vector<XmlStep> inner;
            for(const auto& item:call->args)tasks(item,inner,false,true);
            bool simple=true;
            for(const auto& s:inner)if(!simpleChildTag(s.tag)||s.attrs.empty()||std::any_of(s.attrs.begin(),s.attrs.end(),[](const auto& x) { return x.first=="ifvar"; })||(s.tag=="event"&&s.attrs[0].second!="prank-start"))simple=false;
            if(interruptible&&simple&&!inner.empty()) {
                // Plain children can live in one interruptible native sequence.
                bool ok=std::none_of(inner.begin(),inner.end(),[](const auto& s) { return !s.children.empty(); });
                if(ok) { list.push_back({"sequence",{{"option","true"}},std::move(inner)});return; }
            }
            if(interruptible)notes.push_back("line "+std::to_string(call->line)+": interruptible sequence uses actions that cannot share one native sequence; compiled as separate steps");
            for(auto& s:inner)list.push_back(std::move(s));
            return;
        }
        if(n=="check_episode_end")reject(call->line,"check_episode_end() has no equivalent in this mod; trick() already checks the end of the episode");
        reject(call->line,"unknown task '"+n+"'");
    }

    // -- immediate statements
    bool statementUsesNoise(const Stmt& s) {
        std::function<bool(const ExprP&)> expr=[&](const ExprP& e)->bool {
            if(!e)return false;
            if(e->kind==Expr::Name&&e->text.rfind("noise_",0)==0)return true;
            if(e->kind==Expr::Call&&e->text=="shout_at_animal")return true;
            for(const auto& a:e->args)if(expr(a))return true;
            for(const auto& a:e->named)if(expr(a.second))return true;
            return false;
        };
        if(expr(s.expr))return true;
        for(const auto& b:s.branches) {
            if(expr(b.condition))return true;
            for(const auto& v:b.values)if(expr(v))return true;
            for(const auto& x:b.body)if(statementUsesNoise(*x))return true;
        }
        for(const auto& x:s.elseBody)if(statementUsesNoise(*x))return true;
        return false;
    }

    // -- conditions
    struct Operand { bool variable=false;std::string text; };
    bool testCall(const Expr& e,std::string& variable) {
        std::vector<XmlStep> pre;
        auto emitTest=[&](Attrs attrs) {
            variable=newTemp();attrs.insert(attrs.begin()+1,{"variable",variable});
            for(auto& p:pre)emit(p);
            emit({"test",attrs,{}});return true;
        };
        if(e.text=="exists"&&e.args.size()==1)return emitTest({{"type","active"},{"object",text(e.args[0],pre)}});
        if(e.text=="object_is"&&e.args.size()==2)return emitTest({{"type","variant"},{"object",text(e.args[0],pre)},{"alternative",text(e.args[1],pre)}});
        if(e.text=="is_near"&&e.args.size()==1)return emitTest({{"type","at-object"},{"object",text(e.args[0],pre)}});
        if(e.text=="item_count"&&e.args.size()==2) {
            ExprP who=e.args[0];
            if(who->kind==Expr::Call&&who->text=="find"&&who->args.size()==1)who=who->args[0];
            Attrs attrs{{"type","inventory"},{"object",text(e.args[1],pre)}};
            if(!(who->kind==Expr::Name&&who->text=="me")&&!(who->kind==Expr::Call&&who->text=="my_name"))attrs.push_back({"actor",text(who,pre)});
            return emitTest(attrs);
        }
        return false;
    }
    Operand operand(const ExprP& e) {
        line=e->line;
        Operand o;
        if(e->kind==Expr::Call) {
            std::string variable;
            if(e->text=="at_step_start"&&e->args.size()==1&&e->args[0]->kind==Expr::Name&&declared(e->args[0]->text))
                return {true,variableName(e->args[0]->text)+"__start"};
            if(testCall(*e,variable))return {true,variable};
            std::vector<XmlStep> pre;
            o.text=text(e,pre);for(auto& p:pre)emit(p);
            o.variable=false;return o;
        }
        if(e->kind==Expr::Name) {
            if(e->text=="step")return {true,"state"};
            if(e->text=="back_step")return {true,"checkpoint"};
            if(declared(e->text))return {true,variableName(e->text)};
        }
        std::vector<XmlStep> pre;o.text=text(e,pre);
        if(!o.text.empty()&&o.text[0]=='$')return {true,o.text.substr(1)};
        return o;
    }
    static const char* flip(const std::string& o) {
        return o=="lt"?"gt":o=="le"?"ge":o=="gt"?"lt":o=="ge"?"le":o=="ne"?"ne":"eq";
    }
    void jump(const std::string& to,const Attrs& extra={}) {
        Attrs attrs{{"label",to}};for(const auto& e:extra)attrs.push_back(e);raw("goto",attrs);
    }
    void condition(const ExprP& e,const std::string& yes,const std::string& no) {
        line=e->line;
        if(e->kind==Expr::Bool||e->kind==Expr::Num) { jump(e->number?yes:no);return; }
        if(e->kind==Expr::Un&&e->text=="not") { condition(e->args[0],no,yes);return; }
        if(e->kind==Expr::Bin&&(e->text=="and"||e->text=="or")) {
            const auto middle=newLabel();
            if(e->text=="and")condition(e->args[0],middle,no); else condition(e->args[0],yes,middle);
            label(middle);condition(e->args[1],yes,no);return;
        }
        if(e->kind==Expr::Bin&&(e->text=="=="||e->text=="!="||e->text=="<"||e->text=="<="||e->text==">"||e->text==">=")) {
            std::string op=e->text=="=="?"eq":e->text=="!="?"ne":e->text=="<"?"lt":e->text=="<="?"le":e->text==">"?"gt":"ge";
            Operand a=operand(e->args[0]),b=operand(e->args[1]);
            if(!a.variable&&b.variable) { std::swap(a,b);op=flip(op); }
            if(!a.variable) {
                // Two literals: decide now.
                long long x=0,y=0;bool numeric=false;
                try { x=std::stoll(a.text);y=std::stoll(b.text);numeric=true; } catch(...) {}
                bool result=op=="eq"?a.text==b.text:op=="ne"?a.text!=b.text:numeric&&(op=="lt"?x<y:op=="le"?x<=y:op=="gt"?x>y:x>=y);
                jump(result?yes:no);return;
            }
            Attrs extra{{"ifvar",a.text},{"equals",b.variable?"$"+b.text:b.text}};
            if(op!="eq")extra.push_back({"compare",op});
            jump(yes,extra);jump(no);return;
        }
        if(e->kind==Expr::Bin)reject(e->line,"operator '"+e->text+"' cannot be used in a condition");
        // Truth value of a variable or a test.
        Operand a=operand(e);
        if(!a.variable)reject(e->line,"this value cannot be used as a condition");
        jump(yes,{{"ifvar",a.text},{"equals","0"},{"compare","ne"}});jump(no);
    }

    // -- block
    struct Frame { const List* list;size_t index; };
    struct Ctx {
        ExprP next,back,resume;bool hasNext=false,backNext=false,ended=false;
        std::vector<ExprP> doing;
    };
    void finish(const Ctx& ctx) {
        for(const auto& call:ctx.doing) {
            std::vector<XmlStep> steps;tasks(call,steps,false,false);
            for(const auto& s:steps)emit(s);
        }
        Attrs extra;
        std::string target="$state";bool dynamic=true;
        if(ctx.hasNext) {
            line=ctx.next->line;
            if(ctx.next->kind==Expr::Num) {
                if(ctx.next->number<0||ctx.next->number>4095)reject(line,"step numbers are 0..4095");
                target="s"+std::to_string(ctx.next->number);dynamic=false;refs.emplace_back(static_cast<unsigned>(ctx.next->number),line);
            } else {
                std::vector<XmlStep> pre;const auto value=text(ctx.next,pre);
                for(const auto& p:pre)emit(p);
                if(value[0]!='$')reject(line,"next step must be a number or a variable");
                target=value;
            }
        } else if(ctx.ended) { raw("complete",{});return; }
        std::vector<XmlStep> pre;
        if(ctx.back) extra.push_back({"checkpoint",text(ctx.back,pre)});
        else if(ctx.backNext) extra.push_back({"checkpoint","$state"});
        if(ctx.resume)extra.push_back({"resume",text(ctx.resume,pre)});
        for(const auto& p:pre)emit(p);
        jump(target,extra);
        if(dynamic)raw("complete",{});
    }
    void assign(const Stmt& s,Ctx& ctx) {
        line=s.line;
        if(s.name=="step") { ctx.next=s.expr;ctx.hasNext=true;ctx.ended=false;return; }
        if(s.name=="back_step") { ctx.back=s.expr;return; }
        if(!declared(s.name))reject(s.line,"unknown variable '"+s.name+"' (declare it with var)");
        const auto target=variableName(s.name);
        const ExprP& e=s.expr;
        auto set=[&](const std::string& value) { raw("set",{{"variable",target},{"value",value}}); };
        if(e->kind==Expr::Bin&&(e->text=="+"||e->text=="-")&&e->args[1]->kind==Expr::Num) {
            const long long amount=e->text=="+"?e->args[1]->number:-e->args[1]->number;
            const auto& left=e->args[0];
            if(!(left->kind==Expr::Name&&left->text==s.name)) {
                std::vector<XmlStep> pre;const auto value=text(left,pre);for(const auto& p:pre)emit(p);set(value);
            }
            raw("add",{{"variable",target},{"value",std::to_string(amount)}});return;
        }
        if(e->kind==Expr::Call) {
            std::string variable;
            std::vector<XmlStep> pre;
            if(e->text=="first_existing"&&e->args.size()==2) {
                raw("select",{{"variable",target},{"object",text(e->args[0],pre)},{"alternative",text(e->args[1],pre)}});
                for(const auto& p:pre)emit(p);return;
            }
            if(testCall(*e,variable)) { raw("set",{{"variable",target},{"value","$"+variable}});return; }
        }
        if(e->kind==Expr::Bin)reject(s.line,"an expression can only be a value, a variable, or a variable plus/minus a number");
        std::vector<XmlStep> pre;const auto value=text(e,pre);for(const auto& p:pre)emit(p);set(value);
    }
    void call(const Stmt& s,Ctx& ctx) {
        const Expr& c=*s.expr;line=s.line;const std::string& n=c.text;
        if(n=="do") {
            Args a(c,{"task"},{"actor","at_once"},1);
            if(a.key("actor"))reject(s.line,"do(actor=...) is not supported");
            ctx.doing.push_back(a.get(0));return;
        }
        if(n=="next_step") {
            Args a(c,{"step"},{"back","resume"},1);
            ctx.next=a.get(0);ctx.hasNext=true;ctx.ended=false;ctx.backNext=true;ctx.back=a.key("back");ctx.resume=a.key("resume");return;
        }
        if(n=="think") {
            Args a(c,{"name"},{},1);std::vector<XmlStep> pre;
            const auto value=text(a.get(0),pre);for(const auto& p:pre)emit(p);raw("activity",{{"name",value}});return;
        }
        if(n=="walk_style") { Args a(c,{"style"},{},1);raw("speed",{{"value",speed(a.get(0))}});return; }
        if(n=="end_episode") { Args a(c,{},{},0);raw("event",{{"type","finish"}});ctx.ended=true;return; }
        if(n=="send_signal") {
            Args a(c,{"name","source","target"},{},3);std::vector<XmlStep> pre;
            Attrs attrs{{"type","notification"},{"name",text(a.get(0),pre)},{"source",text(a.get(1),pre)},{"target",text(a.get(2),pre)}};
            for(const auto& p:pre)emit(p);raw("event",attrs);return;
        }
        if(n=="give_item") {
            Args a(c,{"item","count"},{},2);std::vector<XmlStep> pre;
            Attrs attrs{{"actor","self"},{"object",text(a.get(0),pre)},{"value",std::to_string(integer(a.get(1),"count"))}};
            for(const auto& p:pre)emit(p);raw("inventory",attrs);return;
        }
        if(n=="music"||n=="look_at") {
            notes.push_back("line "+std::to_string(s.line)+": "+n+"() is ignored (no equivalent in this mod)");return;
        }
        if(n=="set_anim"||n=="switch_object"||n=="replace_object"||n=="remove_object"||n=="add_object"||n=="set_object_anim"||n=="put_item"||n=="take_item") {
            // Immediate game calls become single queued jobs, exactly as in the stock paths.
            ctx.doing.push_back(s.expr);return;
        }
        if(n=="shout_at_animal"||n=="call_engine"||n=="read"||n=="read_byte"||n=="poke"||n=="poke_byte"||n=="engine_callback"||n=="engine_job"||n=="run_command"||n=="unsigned_lt"||n=="low_byte")
            reject(s.line,n+"() calls game code directly and cannot be compiled by this mod");
        if(n=="act"||n=="walk_to"||n=="walk_to_room"||n=="sequence"||n=="trick"||n=="sit_in"||n=="get_up"||n=="prank_begins")
            reject(s.line,n+"() is a task: write do("+n+"(...))");
        reject(s.line,"unknown statement '"+n+"(...)'");
    }
    void run(const List* list,size_t index,Ctx ctx,std::vector<Frame> cont) {
        for(;;) {
            while(index>=list->size()) {
                if(cont.empty()) { finish(ctx);return; }
                list=cont.back().list;index=cont.back().index;cont.pop_back();
            }
            const Stmt& s=*(*list)[index];line=s.line;
            switch(s.kind) {
            case Stmt::Pass:++index;continue;
            case Stmt::Assign:assign(s,ctx);++index;continue;
            case Stmt::Call:call(s,ctx);++index;continue;
            case Stmt::If:case Stmt::Match: {
                std::vector<Frame> rest=cont;rest.push_back({list,index+1});
                if(s.kind==Stmt::If) {
                    for(const auto& b:s.branches) {
                        const auto yes=newLabel(),no=newLabel();
                        condition(b.condition,yes,no);label(yes);
                        run(&b.body,0,ctx,rest);label(no);
                    }
                } else {
                    const Stmt::Branch* otherwise=nullptr;
                    for(const auto& b:s.branches) {
                        if(b.otherwise) { otherwise=&b;continue; }
                        ExprP test;
                        for(const auto& v:b.values) {
                            auto cmp=std::make_shared<Expr>();cmp->kind=Expr::Bin;cmp->text="==";cmp->line=v->line;cmp->args={s.expr,v};
                            if(!test)test=cmp;
                            else { auto either=std::make_shared<Expr>();either->kind=Expr::Bin;either->text="or";either->line=v->line;either->args={test,cmp};test=either; }
                        }
                        const auto yes=newLabel(),no=newLabel();
                        condition(test,yes,no);label(yes);run(&b.body,0,ctx,rest);label(no);
                    }
                    if(otherwise) { run(&otherwise->body,0,ctx,rest);return; }
                }
                if(s.kind==Stmt::If&&s.hasElse) { run(&s.elseBody,0,ctx,rest);return; }
                ++index;continue;
            }
            }
        }
    }
    void collectStart(const List& list,std::set<std::string>& names) {
        std::function<void(const ExprP&)> expr=[&](const ExprP& e) {
            if(!e)return;
            if(e->kind==Expr::Call&&e->text=="at_step_start"&&e->args.size()==1&&e->args[0]->kind==Expr::Name)names.insert(e->args[0]->text);
            for(const auto& a:e->args)expr(a);for(const auto& a:e->named)expr(a.second);
        };
        for(const auto& s:list) {
            expr(s->expr);
            for(const auto& b:s->branches) { expr(b.condition);for(const auto& v:b.values)expr(v);collectStart(b.body,names); }
            collectStart(s->elseBody,names);
        }
    }
    std::string compile(unsigned level) {
        (void)level;
        std::set<unsigned> defined;std::vector<std::pair<unsigned,const Block*>> order;
        std::set<unsigned> skipped;
        for(const auto& b:module.blocks) {
            bool noise=false;
            for(const auto& s:b.body)if(statementUsesNoise(*s))noise=true;
            for(unsigned n:b.steps) {
                if(!defined.insert(n).second&&!skipped.count(n))reject(b.line,"step "+std::to_string(n)+" is defined twice");
                if(noise) { skipped.insert(n);notes.push_back("step "+std::to_string(n)+" skipped: it is the Re:Neighbour animal-noise reaction (handled by SecondNeighbor/PetAlarm)"); }
                else order.emplace_back(n,&b);
            }
        }
        if(!defined.count(0))notes.push_back("no 'step 0' block: the neighbour starts at the first block he is asked for");
        const bool init=!module.variables.empty();
        if(init) {
            currentStep=0;
            label("__nsc_start");
            for(const auto& v:module.variables)raw("set",{{"variable",variableName(v.first)},{"value","0"}});
            raw("goto",{{"label","$state"}});raw("complete",{});
        }
        for(const auto& item:order) {
            currentStep=item.first;
            List merged;if(module.hasEvery)merged=module.every;
            merged.insert(merged.end(),item.second->body.begin(),item.second->body.end());
            raw("label",{{"name","s"+std::to_string(item.first)},{"entry",std::to_string(item.first)},{"boundary","true"}});
            std::set<std::string> starts;collectStart(merged,starts);
            for(const auto& v:starts) {
                if(!declared(v))reject(item.second->line,"unknown variable '"+v+"' in at_step_start");
                raw("set",{{"variable",variableName(v)+"__start"},{"value","$"+variableName(v)}});
            }
            run(&merged,0,Ctx{},{});
        }
        for(const auto& ref:refs) {
            if(skipped.count(ref.first))reject(ref.second,"step "+std::to_string(ref.first)+" is the skipped animal reaction");
            if(!defined.count(ref.first))reject(ref.second,"there is no 'step "+std::to_string(ref.first)+"' block");
        }
        return init?"__nsc_start":"";
    }
};

// Parses a routine.nsc into the engine configuration. Both neighbours run the
// same routine (the original level code does too).
static bool parse(const std::string& bytes,const std::wstring& level,NeighborPathXml::Config& out,std::string& error,
    std::vector<std::string>* notesOut=nullptr) {
    if(bytes.empty()||bytes.size()>NeighborPathXml::limit) { error="routine.nsc is empty or larger than 1 MiB";return false; }
    try {
        Parser parser;parser.t=lex(bytes);Module module=parser.module();
        const auto expected=NeighborPathXml::utf8(level);
        if(module.level.empty())reject(1,"missing level \"...\" line");
        if(module.level!=expected)reject(1,"the file is for level '"+module.level+"', not '"+expected+"'");
        if(module.blocks.empty())reject(1,"no step blocks");
        std::vector<std::string> notes=module.notes;
        Compiler compiler(module,notes);
        const auto start=compiler.compile(0);
        NeighborPathXml::Builder builder(level);std::string inner;
        auto fail=[&]() { error="routine.nsc: compiled schedule rejected: "+inner;return false; };
        if(!builder.open("neighbor_path",{{"version","2"},{"level",expected}},true,inner))return fail();
        for(const char* actor:{"neighbor","neighbor2"}) {
            NeighborPathXml::Attrs attrs{{"name",actor},{"loop","true"}};
            if(!start.empty())attrs.push_back({"start",start});
            if(!builder.open("actor",attrs,true,inner))return fail();
            for(const auto& event:compiler.out) {
                if(!(event.close?builder.close(inner):builder.open(event.tag,event.attrs,event.open,inner)))return fail();
            }
            if(!builder.close(inner))return fail();
        }
        if(!builder.close(inner))return fail();
        NeighborPathXml::Config parsed;
        if(!builder.finish(parsed,inner))return fail();
        out=std::move(parsed);if(notesOut)*notesOut=std::move(notes);error.clear();return true;
    } catch(const Error& e) {
        error="routine.nsc line "+std::to_string(e.line)+": "+e.message;return false;
    }
}
}
