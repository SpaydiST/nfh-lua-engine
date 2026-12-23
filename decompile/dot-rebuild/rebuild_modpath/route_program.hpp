#pragma once

#include "json_reader.hpp"

#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// neighbor_path.json, compiled the way the shipped mod compiles it
// (source/mod/second-neighbor/NeighborPathJson.h): every named path becomes a
// boundary label, and every condition a test followed by a conditional goto.
// This file only compiles. RouteStockHost runs the instructions.
namespace nfh::b84::route {
using Json=NeighborJson::Value;
using JsonType=NeighborJson::Type;

struct Instruction {
    std::string op;
    std::map<std::string,std::string,std::less<>> args;
    std::vector<Instruction> children;
    bool container=false; // "steps" was written, even if it is empty
    const std::string& get(std::string_view key) const {
        static const std::string none;
        const auto i=args.find(key);
        return i==args.end()?none:i->second;
    }
    bool has(std::string_view key) const {return args.find(key)!=args.end();}
    bool flag(std::string_view key,bool fallback=false) const {
        const auto i=args.find(key);
        return i==args.end()?fallback:i->second=="true" || i->second=="1";
    }
};

struct Program {
    std::string actor,start;
    bool loop=true;
    std::vector<Instruction> code;
    std::map<std::string,std::size_t,std::less<>> labels; // paths and compiler labels
    std::vector<std::string> paths;                       // authored names, in order
};

class Compiler {
public:
    static Program compile(const Json& actor) {
        Compiler c;
        c.run(actor);
        return std::move(c.out_);
    }
private:
    using Args=decltype(Instruction::args);
    [[noreturn]] static void fail(const std::string& at,const std::string& why){throw std::runtime_error(at+": "+why);}
    static const Json* member(const Json& v,const char* key){
        const auto i=v.object.find(key);
        return i==v.object.end()?nullptr:&i->second;
    }
    static std::string scalar(const Json& v,const std::string& at){
        if(v.type!=JsonType::String && v.type!=JsonType::Number && v.type!=JsonType::Bool)
            fail(at,"expected string, number or boolean");
        return v.text;
    }
    static std::string text(const Json* v,const std::string& at){
        if(!v || v->type!=JsonType::String || v->text.empty())fail(at,"expected a name");
        return v->text;
    }
    std::string fresh(){return "__json_"+std::to_string(++serial_);}
    void emit(std::string op,Args args={}){out_.code.push_back({std::move(op),std::move(args),{},false});}
    void label(const std::string& name){
        if(!out_.labels.emplace(name,out_.code.size()).second)fail(name,"label is defined twice");
        emit("label",{{"name",name}});
    }
    void go(const Json& v,const std::string& at){
        Args args;
        if(v.type==JsonType::String)args["label"]=text(&v,at);
        else {
            args["label"]=text(member(v,"go"),at+".go");
            for(const char* key:{"checkpoint","resume"})if(const auto* x=member(v,key))args[key]=scalar(*x,at);
        }
        if(args["label"][0]!='$')references_.push_back(args["label"]);
        emit("goto",std::move(args));
    }
    static bool shortForm(const Json& v){
        if(v.type!=JsonType::Object)return false;
        for(const char* key:{"exists","object_is","near","not","all","any"})if(member(v,key))return true;
        return false;
    }
    void quick(const char* type,Args args,const std::string& yes,const std::string& no){
        const auto result=fresh();
        args["type"]=type;args["variable"]=result;
        emit("test",std::move(args));
        emit("goto",{{"label",yes},{"ifvar",result},{"equals","1"}});
        emit("goto",{{"label",no}});
    }
    void branch(const Json& v,const std::string& yes,const std::string& no,const std::string& at,unsigned depth=0){
        if(depth>16)fail(at,"conditions are nested too deeply");
        if(!shortForm(v)){
            if(v.type!=JsonType::Object)fail(at,"expected a condition");
            const auto* variable=member(v,"variable");
            const auto* test=member(v,"test");
            if(!variable && !test)fail(at,"expected variable or test");
            auto name=variable?text(variable,at):fresh();
            if(test){
                Args args{{"type",text(test,at)},{"variable",name}};
                for(const char* key:{"object","alternative","action","value","actor"})
                    if(const auto* x=member(v,key))args[key]=scalar(*x,at);
                emit("test",std::move(args));
            }
            Args args{{"label",yes},{"ifvar",name},{"equals","1"}};
            if(const auto* x=member(v,"equals"))
                args["equals"]=x->type==JsonType::Bool?(x->text=="true"?"1":"0"):scalar(*x,at);
            if(const auto* x=member(v,"compare"))args["compare"]=text(x,at);
            emit("goto",std::move(args));
            emit("goto",{{"label",no}});
            return;
        }
        if(const auto* inner=member(v,"not"))return branch(*inner,no,yes,at+".not",depth+1);
        for(const char* key:{"all","any"})if(const auto* rows=member(v,key)){
            if(rows->type!=JsonType::Array || rows->array.empty())fail(at,"expected conditions");
            const bool all=std::string_view(key)=="all";
            for(std::size_t i=0;i<rows->array.size();++i){
                if(i+1==rows->array.size()){branch(rows->array[i],yes,no,at,depth+1);continue;}
                const auto next=fresh();
                branch(rows->array[i],all?next:yes,all?no:next,at,depth+1);
                label(next);
            }
            return;
        }
        if(const auto* x=member(v,"exists"))return quick("active",{{"object",text(x,at)}},yes,no);
        if(const auto* x=member(v,"near"))return quick("at-object",{{"object",text(x,at)}},yes,no);
        quick("variant",{{"object",text(member(v,"object_is"),at)},{"alternative",text(member(v,"alternative"),at)}},yes,no);
    }
    void list(const Json* v,const std::string& at,std::vector<Instruction>* nested=nullptr){
        if(!v || v->type!=JsonType::Array)fail(at,"expected an array of steps");
        for(std::size_t i=0;i<v->array.size();++i)step(v->array[i],at+'['+std::to_string(i)+']',nested);
    }
    void match(const Json& v,const std::string& at){
        const auto variable=text(member(v,"match"),at+".match");
        const auto* cases=member(v,"cases");
        if(!cases || cases->type!=JsonType::Array || cases->array.empty())fail(at,"expected cases");
        const auto done=fresh();
        std::vector<std::string> names;
        for(const auto& row:cases->array){
            names.push_back(fresh());
            const auto* when=member(row,"when");
            if(!when)fail(at,"expected when");
            const auto one=[&](const Json& value){
                emit("goto",{{"label",names.back()},{"ifvar",variable},{"equals",scalar(value,at)}});
            };
            if(when->type==JsonType::Array)for(const auto& value:when->array)one(value);
            else one(*when);
        }
        if(const auto* other=member(v,"else"))list(other,at+".else");
        emit("goto",{{"label",done}});
        for(std::size_t i=0;i<names.size();++i){
            label(names[i]);
            list(member(cases->array[i],"steps"),at+".cases");
            emit("goto",{{"label",done}});
        }
        label(done);
    }
    void step(const Json& v,const std::string& at,std::vector<Instruction>* nested){
        if(v.type!=JsonType::Object)fail(at,"expected a step");
        if(const auto* test=member(v,"if")){
            if(nested)fail(at,"conditions belong outside an engine sequence");
            const auto yes=fresh(),no=fresh(),done=fresh();
            branch(*test,yes,no,at+".if");
            label(no);
            if(const auto* other=member(v,"else"))list(other,at+".else");
            emit("goto",{{"label",done}});
            label(yes);
            list(member(v,"then"),at+".then");
            label(done);
            return;
        }
        if(member(v,"match")){
            if(nested)fail(at,"match belongs outside an engine sequence");
            return match(v,at);
        }
        if(member(v,"go")){
            if(nested)fail(at,"go belongs outside an engine sequence");
            return go(v,at);
        }
        auto op=text(member(v,"do"),at+".do");
        Args args,defaults;
        std::map<std::string,std::string> rename;
        static const std::map<std::string,std::pair<const char*,std::map<std::string,std::string>>> aliases{
            {"act",{"use",{{"anim","action"},{"interruptible","option"}}}},{"walk_to",{"approach",{}}},
            {"step_to",{"approach",{}}},{"walk_to_room",{"walk",{}}},{"sit_in",{"enter",{{"trick_variant","alternative"}}}},
            {"get_up",{"leave",{}}},{"trick",{"react",{{"shout_dir","anger"},{"flags","mode"}}}},
            {"prank_begins",{"event",{}}},{"think",{"activity",{}}},{"walk_style",{"speed",{{"style","value"}}}},
            {"replace_object",{"replace",{}}},{"remove_object",{"remove",{}}},{"add_object",{"place",{}}},
            {"set_object_anim",{"object_state",{{"anim","value"}}}}};
        if(const auto a=aliases.find(op);a!=aliases.end()){
            if(op=="step_to")defaults["enter"]="false";
            if(op=="prank_begins")defaults["type"]="prank-start";
            op=a->second.first;rename=a->second.second;
        }
        static const std::set<std::string> known{"visit","move","wait","set","add","select","approach","use","leave","enter",
            "replace","remove","place","activity","speed","react","event","test","complete","walk","object_state",
            "select_pet","align","sequence","inventory","transfer"};
        if(!known.count(op))fail(at,"unknown operation '"+op+"'");
        for(const auto& [name,value]:v.object){
            if(name=="do" || name=="note" || name=="actions" || name=="steps")continue;
            const auto r=rename.find(name);
            const auto& key=r==rename.end()?name:r->second;
            args[key]=value.type==JsonType::Bool && (key=="equals" || (op=="set" && key=="value"))?
                (value.text=="true"?"1":"0"):scalar(value,at+'.'+name);
        }
        for(const auto& d:defaults)args.insert(d);
        if(op=="speed"){
            static const std::map<std::string,std::string> styles{{"walk","0"},{"sneak","1"},{"run","2"},{"sick","3"},
                {"run_to_toilet","3"},{"bowling","4"},{"skate","5"},{"pie","6"}};
            if(const auto s=styles.find(args["value"]);s!=styles.end())args["value"]=s->second;
        }
        auto& target=nested?*nested:out_.code;
        if(const auto* actions=member(v,"actions")){
            if((op!="use" && op!="visit") || actions->type!=JsonType::Array || actions->array.empty())
                fail(at,"actions is supported by visit and use");
            if(op=="visit"){
                Instruction visit{op,args,{},true};
                for(const auto& a:actions->array)visit.children.push_back({"use",{{"object",args["object"]},{"action",text(&a,at)}},{},false});
                target.push_back(std::move(visit));
            } else for(const auto& a:actions->array){
                auto one=args;
                one["action"]=text(&a,at);
                target.push_back({op,std::move(one),{},false});
            }
            return;
        }
        Instruction made{op,std::move(args),{},false};
        if(const auto* steps=member(v,"steps")){
            if(op!="approach" && op!="react" && op!="sequence")fail(at,"steps is supported by approach, react and sequence");
            if(nested)fail(at,"engine sequences cannot be nested");
            made.container=true;
            list(steps,at+".steps",&made.children);
        }
        target.push_back(std::move(made));
    }
    void run(const Json& v){
        if(v.type!=JsonType::Object)fail("actor","expected an object");
        out_.actor=text(member(v,"actor"),"actor");
        const auto* routes=member(v,"paths");
        if(!routes || routes->type!=JsonType::Array || routes->array.empty())fail(out_.actor,"expected at least one path");
        for(const auto& path:routes->array)out_.paths.push_back(text(member(path,"name"),out_.actor+".paths"));
        const std::set<std::string> names(out_.paths.begin(),out_.paths.end());
        if(names.size()!=out_.paths.size())fail(out_.actor,"duplicate path name");
        out_.start=member(v,"start")?text(member(v,"start"),out_.actor+".start"):out_.paths.front();
        if(!names.count(out_.start))fail(out_.actor+".start","path does not exist");
        if(const auto* loop=member(v,"loop"))out_.loop=loop->text=="true";
        for(std::size_t i=0;i<routes->array.size();++i){
            const auto& path=routes->array[i];
            const auto at=out_.actor+'.'+out_.paths[i];
            label(out_.paths[i]);
            out_.code.back().args["boundary"]="1";
            if(const auto* state=member(path,"state"))out_.code.back().args["entry"]=scalar(*state,at+".state");
            if(const auto* before=member(v,"before"))list(before,at+".before");
            list(member(path,"steps"),at+".steps");
            if(const auto* next=member(path,"next")){
                if(next->type==JsonType::Null)emit("complete");
                else go(*next,at+".next");
            } else if(i+1<out_.paths.size())emit("goto",{{"label",out_.paths[i+1]}});
            else if(out_.loop)emit("goto",{{"label",out_.start}});
            else emit("complete");
        }
        for(const auto& r:references_)if(!names.count(r))fail(out_.actor,"path '"+r+"' does not exist");
    }
    Program out_;
    unsigned serial_=0;
    std::vector<std::string> references_;
};

// source/mod/second-neighbor/NeighborPathCompatibility.h: the first Art and
// Fitness exports came back from an alarm to the alarm itself. The mod mends
// that block in memory while loading; so does this. Files stay as written.
inline unsigned repairAlarmReturn(std::string_view level,Program& program){
    const int start=level=="level_art"?20:level=="level_fitness"?21:-1;
    if(start<0)return 0;
    const auto entry=std::to_string(start),after=std::to_string(start+1);
    const std::string room=start==20?"$stored_room":"$noise_target";
    std::string at;
    bool noise=false,walk=false,pet=false;
    const auto follow=[&](const Instruction& s){if(s.op=="label" && (s.has("entry") || s.has("boundary")))at=s.get("entry");};
    for(const auto& s:program.code){
        follow(s);
        if(at==entry && s.op=="activity" && s.get("name")=="noise")noise=true;
        if(at==entry && s.op=="walk" && s.get("room")==room)walk=true;
        if(at==after && s.op=="select_pet" && s.get("room")==room && s.get("variable")=="noise_pet")pet=true;
    }
    if(!noise || !walk || !pet)return 0;
    unsigned repaired=0;
    at.clear();
    for(auto& s:program.code){
        follow(s);
        if((at!=entry && at!=after) || s.op!="goto" || s.get("resume")!=entry || s.get("checkpoint")!="$state" || s.has("ifvar"))continue;
        const auto to=program.labels.find(s.get("label"));
        if(to==program.labels.end() || program.code[to->second].get("entry")!=std::to_string((at==entry?start:start+1)+1))continue;
        s.args["resume"]="$resume_state";
        ++repaired;
    }
    return repaired;
}

// A few steps of the exports disagree with the scripts they came from: DIY goes back to the fuse and to the ladder forever (native cases 0xc and 0xe
// of Level_DIY::run go on to 0xd and 0xf), and Suntan never brushes its teeth
// after the soil coffee (Level_Suntan::run 5 -> 6 -> 2), skips the poisoned
// ewer once the bees have stung him (only case 0x10 sets +0x1d) and does not
// mind the dead flower (case 0x10 ends with a trick reaction). Mended in memory, and
// only where the exported target is still there.
inline unsigned mendTransitions(std::string_view level,Program& program){
    const auto path=[&](std::string_view entry)->std::string {
        for(const auto& s:program.code)if(s.op=="label" && s.get("entry")==entry)return s.get("name");
        return {};
    };
    struct Row { const char* level; const char* in; const char* wrong; const char* right; };
    unsigned mended=0;
    for(const Row& row:{Row{"level_DIY","12","11","13"},Row{"level_DIY","14","13","15"},Row{"level_suntan","6","7","2"}}){
        const auto wrong=path(row.wrong),right=path(row.right);
        if(level!=row.level || wrong.empty() || right.empty())continue;
        std::string at;
        for(auto& s:program.code){
            if(s.op=="label" && s.has("entry"))at=s.get("entry");
            else if(at==row.in && s.op=="goto" && s.get("label")==wrong){s.args["label"]=right;++mended;}
        }
    }
    if(level=="level_suntan"){
        std::string at;
        for(std::size_t i=0;i<program.code.size();++i){
            auto& s=program.code[i];
            if(s.op=="label" && s.has("entry"))at=s.get("entry");
            if(at=="12" && s.op=="set" && s.get("variable")=="sunbath_bitten" && s.get("value")=="1"){s.args["value"]="0";++mended;}
            if(at!="16" || s.op!="replace" || s.get("to")!="anc/deadflower" ||
               (i+1<program.code.size() && program.code[i+1].op=="react"))continue;
            program.code.insert(program.code.begin()+std::ptrdiff_t(i)+1,
                {"react",{{"object","anc/deadflower"},{"anger","0"},{"mode","0"}},{},false});
            for(auto& [name,where]:program.labels)if(where>i)++where;
            ++mended;
        }
    }
    if(const auto brush=path("6");level=="level_suntan" && !brush.empty()){
        std::string at;
        for(std::size_t i=0;i+1<program.code.size();++i){
            const auto& s=program.code[i];
            if(s.op=="label" && s.has("entry"))at=s.get("entry");
            if(at!="5" || s.op!="replace" || s.get("from")!="kit/coffeebox_soil" || program.code[i+1].op!="test")continue;
            program.code[i+1]={"goto",{{"label",brush},{"checkpoint","$state"},{"resume","3"}},{},false};
            ++mended;
        }
    }
    return mended;
}

// Route of one actor. Throws when the file is unreadable; an absent actor is
// an empty optional-like Program without code.
inline Program load(const std::string& levelId,const std::string& json,std::string_view actor) {
    Json file;
    std::string error;
    if(!NeighborJson::parse(json,file,error))throw std::runtime_error("neighbor_path.json: "+error);
    const auto level=file.object.find("level");
    if(level!=file.object.end() && level->second.text!=levelId)
        throw std::runtime_error("neighbor_path.json: written for "+level->second.text);
    const auto rows=file.object.find("actors");
    if(rows==file.object.end() || rows->second.type!=JsonType::Array)throw std::runtime_error("neighbor_path.json: no actors");
    for(const auto& row:rows->second.array){
        const auto who=row.object.find("actor");
        if(who!=row.object.end() && who->second.text==actor){
            auto program=Compiler::compile(row);
            (void)repairAlarmReturn(levelId,program);
            (void)mendTransitions(levelId,program);
            return program;
        }
    }
    return {};
}
}
