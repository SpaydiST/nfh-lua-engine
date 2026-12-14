#pragma once
#include "JsonReader.h"
#include "NeighborPathXml.h"
#include <algorithm>
#include <set>

// JSON is the authoring format. It is compiled straight into the validated engine
// jobs (no intermediate text); no second scheduler or runtime expression language.
namespace NeighborPathJson {
using V=NeighborJson::Value;
using T=NeighborJson::Type;
using Attr=std::map<std::string,std::string>;
struct Error { std::string message; };
[[noreturn]] static void reject(const std::string& where,const std::string& reason) { throw Error{where+": "+reason}; }
static const V* member(const V& value,const char* key) {
    auto found=value.object.find(key);return found==value.object.end()?nullptr:&found->second;
}
static void keys(const V& value,std::initializer_list<const char*> allowed,const std::string& where) {
    if(value.type!=T::Object)reject(where,"expected an object");
    for(const auto& item:value.object) {
        bool found=false;for(const char* key:allowed)if(item.first==key)found=true;
        if(!found)reject(where,"unknown field '"+item.first+"'");
    }
}
static std::string scalar(const V& value,const std::string& where) {
    if(value.type!=T::String&&value.type!=T::Number&&value.type!=T::Bool)reject(where,"expected string, number or boolean");
    if(value.text.size()>2048)reject(where,"value is too long");
    if(value.text.rfind("$__json_",0)==0)reject(where,"__json_ is reserved for the compiler");
    for(unsigned char c:value.text)if(c<32)reject(where,"control characters are not allowed here");
    return value.text;
}
static std::string text(const V* value,const std::string& where,bool empty=false) {
    if(!value||value->type!=T::String)reject(where,"expected a string");
    auto result=scalar(*value,where);if(!empty&&result.empty())reject(where,"name must not be empty");return result;
}
static bool boolean(const V* value,const std::string& where,bool fallback) {
    if(!value)return fallback;if(value->type!=T::Bool)reject(where,"expected true or false");return value->text=="true";
}
[[maybe_unused]] static std::string quoted(const std::string& value) {
    std::string out="\"";
    for(char c:value) { if(c=='&')out+="&amp;";else if(c=='<')out+="&lt;";else if(c=='>')out+="&gt;";else if(c=='\"')out+="&quot;";else out+=c; }
    return out+'"';
}
static bool safeName(const std::string& value) {
    if(value.empty()||value[0]=='$'||value.rfind("__json_",0)==0)return false;
    return std::all_of(value.begin(),value.end(),[](unsigned char c) { return c>=32; });
}
struct Compiler {
    NeighborPathXml::Builder* builder=nullptr;
    unsigned serial=0;
    std::set<std::string> paths;
    std::vector<std::string> references;
    void emit(const std::string& tag,const Attr& attrs={},bool open=false) {
        const NeighborPathXml::Attrs list(attrs.begin(),attrs.end());std::string error;
        if(!builder->open(tag,list,open,error))reject("JSON schedule",error);
    }
    void closeStep() { std::string error;if(!builder->close(error))reject("JSON schedule",error); }
    std::string privateName() { return "__json_"+std::to_string(++serial); }
    void go(const V& value,const std::string& where) {
        Attr attrs;
        if(value.type==T::String)attrs["label"]=text(&value,where);
        else {
            keys(value,{"go","checkpoint","resume","note"},where);
            attrs["label"]=text(member(value,"go"),where+".go");
            for(const char* key:{"checkpoint","resume"})if(auto v=member(value,key))attrs[key]=scalar(*v,where+'.'+key);
        }
        if(attrs["label"][0]!='$')references.push_back(attrs["label"]);
        emit("goto",attrs);
    }
    Attr condition(const V& value,const std::string& where) {
        keys(value,{"variable","test","object","alternative","action","value","actor","equals","compare"},where);
        Attr result;
        const V* variable=member(value,"variable");const V* test=member(value,"test");
        if(variable&&scalar(*variable,where+".variable").rfind("__json_",0)==0)reject(where,"__json_ is reserved for the compiler");
        if(!variable&&!test)reject(where,"expected variable or test");
        if(!test) {
            for(const char* key:{"object","alternative","action","value","actor"})if(member(value,key))reject(where,"test arguments require test");
            result["ifvar"]=text(variable,where+".variable");
        } else {
            Attr attrs{{"type",text(test,where+".test")},{"variable",variable?text(variable,where+".variable"):privateName()}};
            for(const char* key:{"object","alternative","action","value","actor"})if(auto v=member(value,key))attrs[key]=scalar(*v,where+'.'+key);
            result["ifvar"]=attrs["variable"];emit("test",attrs);
        }
        if(auto equals=member(value,"equals"))result["equals"]=equals->type==T::Bool?(equals->text=="true"?"1":"0"):scalar(*equals,where+".equals");
        else result["equals"]="1";
        if(auto compare=member(value,"compare"))result["compare"]=text(compare,where+".compare");
        return result;
    }
    void list(const V* value,const std::string& where,bool engine=false) {
        if(!value||value->type!=T::Array)reject(where,"expected an array of steps");
        for(size_t i=0;i<value->array.size();++i)step(value->array[i],where+'['+std::to_string(i)+']',engine);
    }
    // Short conditions taken from the Re:Neighbour language: {"exists":"obj"},
    // {"object_is":"normal","alternative":"variant"}, {"near":"obj"}, {"not":c},
    // {"all":[c,...]} and {"any":[c,...]}. Plain variable/test conditions keep
    // compiling exactly as before.
    static bool modernCondition(const V& value) {
        if(value.type!=T::Object)return false;
        for(const char* key:{"exists","object_is","near","not","all","any"})if(member(value,key))return true;
        return false;
    }
    void quickTest(const std::string& type,const Attr& extra,const std::string& yes,const std::string& no) {
        const auto result=privateName();
        Attr attrs{{"type",type},{"variable",result}};
        for(const auto& item:extra)attrs[item.first]=item.second;
        emit("test",attrs);
        emit("goto",{{"label",yes},{"ifvar",result},{"equals","1"}});
        emit("goto",{{"label",no}});
    }
    void branch(const V& value,const std::string& yes,const std::string& no,const std::string& where,unsigned depth=0) {
        if(depth>16)reject(where,"conditions are nested too deeply");
        if(!modernCondition(value)) {
            auto attrs=condition(value,where);attrs["label"]=yes;emit("goto",attrs);emit("goto",{{"label",no}});return;
        }
        if(auto inner=member(value,"not")) {
            keys(value,{"not","note"},where);branch(*inner,no,yes,where+".not",depth+1);return;
        }
        for(const char* key:{"all","any"})if(auto list=member(value,key)) {
            keys(value,{key,"note"},where);
            if(list->type!=T::Array||list->array.empty())reject(where+'.'+key,"expected a nonempty list of conditions");
            const bool all=std::string(key)=="all";
            for(size_t i=0;i<list->array.size();++i) {
                const auto context=where+'.'+key+'['+std::to_string(i)+']';
                if(i+1==list->array.size())branch(list->array[i],yes,no,context,depth+1);
                else {
                    const auto next=privateName();
                    if(all)branch(list->array[i],next,no,context,depth+1); else branch(list->array[i],yes,next,context,depth+1);
                    emit("label",{{"name",next}});
                }
            }
            return;
        }
        if(auto object=member(value,"exists")) {
            keys(value,{"exists","note"},where);quickTest("active",{{"object",text(object,where+".exists")}},yes,no);return;
        }
        if(auto object=member(value,"near")) {
            keys(value,{"near","note"},where);quickTest("at-object",{{"object",text(object,where+".near")}},yes,no);return;
        }
        if(auto object=member(value,"object_is")) {
            keys(value,{"object_is","alternative","note"},where);
            quickTest("variant",{{"object",text(object,where+".object_is")},{"alternative",text(member(value,"alternative"),where+".alternative")}},yes,no);return;
        }
    }
    // Names from the Re:Neighbour language for do-steps; they compile to the stock jobs.
    struct Alias { const char* operation;std::vector<std::pair<const char*,const char*>> renames;Attr defaults; };
    static const std::map<std::string,Alias>& aliases() {
        static const std::map<std::string,Alias> table={
            {"act",{"use",{{"anim","action"},{"interruptible","option"}},{}}},
            {"walk_to",{"approach",{},{}}},
            {"step_to",{"approach",{},{{"enter","false"}}}},
            {"walk_to_room",{"walk",{},{}}},
            {"sit_in",{"enter",{{"trick_variant","alternative"}},{}}},
            {"get_up",{"leave",{},{}}},
            {"trick",{"react",{{"shout_dir","anger"},{"flags","mode"}},{}}},
            {"prank_begins",{"event",{},{{"type","prank-start"}}}},
            {"think",{"activity",{},{}}},
            {"walk_style",{"speed",{{"style","value"}},{}}},
            {"replace_object",{"replace",{},{}}},
            {"remove_object",{"remove",{},{}}},
            {"add_object",{"place",{},{}}},
            {"set_object_anim",{"object_state",{{"anim","value"}},{}}}};
        return table;
    }
    static std::string walkStyle(const std::string& value) {
        static const std::map<std::string,std::string> styles={{"sneak","1"},{"run_to_toilet","sick"},{"bowling","4"},{"skate","5"},{"pie","6"}};
        auto found=styles.find(value);return found==styles.end()?value:found->second;
    }
    void match(const V& value,const std::string& where) {
        keys(value,{"match","cases","else","note"},where);
        const auto variable=text(member(value,"match"),where+".match");
        const V* cases=member(value,"cases");
        if(!cases||cases->type!=T::Array||cases->array.empty())reject(where+".cases","expected a nonempty list of cases");
        const auto done=privateName();std::vector<std::string> labels;
        for(size_t i=0;i<cases->array.size();++i) {
            const auto context=where+".cases["+std::to_string(i)+']';const auto& item=cases->array[i];
            keys(item,{"when","steps","note"},context);
            labels.push_back(privateName());
            const V* when=member(item,"when");
            if(!when)reject(context,"expected when");
            std::vector<const V*> values;
            if(when->type==T::Array) { for(const auto& v:when->array)values.push_back(&v); } else values.push_back(when);
            if(values.empty())reject(context+".when","expected at least one value");
            for(const auto* v:values)emit("goto",{{"label",labels.back()},{"ifvar",variable},{"equals",scalar(*v,context+".when")}});
        }
        if(auto otherwise=member(value,"else"))list(otherwise,where+".else");
        emit("goto",{{"label",done}});
        for(size_t i=0;i<cases->array.size();++i) {
            emit("label",{{"name",labels[i]}});list(member(cases->array[i],"steps"),where+".cases["+std::to_string(i)+"].steps");
            emit("goto",{{"label",done}});
        }
        emit("label",{{"name",done}});
    }
    void step(const V& value,const std::string& where,bool engine=false) {
        if(value.type!=T::Object)reject(where,"expected a step object");
        if(member(value,"match")) {
            if(engine)reject(where,"match belongs outside an engine sequence");
            match(value,where);return;
        }
        if(auto test=member(value,"if");test&&modernCondition(*test)) {
            if(engine)reject(where,"conditions belong outside an engine sequence");
            keys(value,{"if","then","else","note"},where);
            auto yes=privateName(),no=privateName(),done=privateName();
            branch(*test,yes,no,where+".if");
            emit("label",{{"name",no}});
            if(auto otherwise=member(value,"else"))list(otherwise,where+".else");
            emit("goto",{{"label",done}});emit("label",{{"name",yes}});
            list(member(value,"then"),where+".then");emit("label",{{"name",done}});return;
        }
        if(auto test=member(value,"if")) {
            if(engine)reject(where,"conditions belong outside an engine sequence");
            keys(value,{"if","then","else","note"},where);
            auto yes=privateName(),done=privateName();auto attrs=condition(*test,where+".if");
            attrs["label"]=yes;emit("goto",attrs);
            if(auto otherwise=member(value,"else"))list(otherwise,where+".else");
            emit("goto",{{"label",done}});emit("label",{{"name",yes}});
            list(member(value,"then"),where+".then");emit("label",{{"name",done}});return;
        }
        if(member(value,"go")) {
            if(engine)reject(where,"go belongs outside an engine sequence");
            go(value,where);return;
        }
        auto operation=text(member(value,"do"),where+".do");
        const Alias* alias=nullptr;
        if(auto named=aliases().find(operation);named!=aliases().end()) { alias=&named->second;operation=alias->operation; }
        static const std::set<std::string> allowed={"visit","move","wait","set","add","select","approach","use","leave","enter",
            "replace","remove","place","activity","speed","react","event","test","complete","walk","object_state","select_pet","align","sequence","inventory","transfer"};
        if(!allowed.count(operation))reject(where,"unknown operation '"+operation+"'");
        Attr attrs;
        for(const auto& item:value.object) {
            if(item.first=="do"||item.first=="note"||item.first=="actions"||item.first=="steps")continue;
            if(item.first.empty()||!std::all_of(item.first.begin(),item.first.end(),[](char c) { return (c>='a'&&c<='z')||c=='_'; }))reject(where,"invalid attribute '"+item.first+"'");
            std::string key=item.first;
            if(alias)for(const auto& rename:alias->renames)if(key==rename.first)key=rename.second;
            if(attrs.count(key))reject(where,"'"+key+"' is given twice");
            attrs[key]=scalar(item.second,where+'.'+item.first);
            if(item.second.type==T::Bool&&(key=="equals"||(operation=="set"&&key=="value")))attrs[key]=item.second.text=="true"?"1":"0";
            if((key=="variable"||key=="ifvar")&&attrs[key].rfind("__json_",0)==0)reject(where,"__json_ is reserved for the compiler");
        }
        if(alias)for(const auto& fallback:alias->defaults)if(!attrs.count(fallback.first)&&!(fallback.first=="enter"&&attrs.count("interruptible")))attrs[fallback.first]=fallback.second;
        if(operation=="speed"&&attrs.count("value"))attrs["value"]=walkStyle(attrs["value"]);
        const V* actions=member(value,"actions");const V* children=member(value,"steps");
        if(actions) {
            if(operation!="visit"&&operation!="use")reject(where,"actions is supported by visit and use");
            if(children||attrs.count("action"))reject(where,"actions cannot be combined with action or steps");
            if(actions->type!=T::Array||actions->array.empty())reject(where+".actions","expected a nonempty action list");
            std::vector<std::string> names;
            for(size_t i=0;i<actions->array.size();++i)names.push_back(text(&actions->array[i],where+".actions["+std::to_string(i)+']'));
            if(operation=="use") {
                for(const auto& name:names) { auto use=attrs;use["action"]=name;emit("use",use); }
            } else if(names.size()==1) { attrs["action"]=names[0];emit("visit",attrs); }
            else {
                if(engine)reject(where,"visit belongs outside an engine sequence");
                // Keep one visit/lease and one native interaction across all actions.
                // The existing visit interpreter advances actionIndex after each use.
                emit("visit",attrs,true);
                for(const auto& name:names)emit("use",{{"object",attrs["object"]},{"action",name}});
                closeStep();
            }
        } else if(children) {
            if(operation!="approach"&&operation!="react"&&operation!="sequence")reject(where,"steps is supported by approach, react and sequence");
            if(engine)reject(where,"engine sequences cannot be nested");
            emit(operation,attrs,true);list(children,where+".steps",true);closeStep();
        } else emit(operation,attrs);
    }
    void actor(const V& value,const std::string& where) {
        keys(value,{"actor","start","loop","paths","before","note"},where);
        const auto name=text(member(value,"actor"),where+".actor");
        const V* routes=member(value,"paths");
        if(!routes||routes->type!=T::Array||routes->array.empty())reject(where+".paths","expected at least one named path");
        paths.clear();references.clear();
        std::vector<std::string> names;
        for(size_t i=0;i<routes->array.size();++i) {
            auto context=where+".paths["+std::to_string(i)+']';const auto& path=routes->array[i];
            keys(path,{"name","state","steps","next","note"},context);
            auto id=text(member(path,"name"),context+".name");
            if(!safeName(id)||!paths.insert(id).second)reject(context,"reserved or duplicate path name");names.push_back(id);
        }
        const auto start=member(value,"start")?text(member(value,"start"),where+".start"):names.front();
        if(!paths.count(start))reject(where+".start","path does not exist");
        bool loop=boolean(member(value,"loop"),where+".loop",true);
        emit("actor",{{"name",name},{"loop",loop?"true":"false"},{"start",start}},true);
        for(size_t i=0;i<routes->array.size();++i) {
            auto context=where+".paths["+names[i]+']';const auto& path=routes->array[i];
            Attr attrs{{"name",names[i]},{"boundary","true"}};
            if(auto state=member(path,"state")) {
                if(state->type!=T::Number)reject(context+".state","expected an integer");attrs["entry"]=scalar(*state,context+".state");
            }
            emit("label",attrs);
            if(auto before=member(value,"before"))list(before,where+".before");
            list(member(path,"steps"),context+".steps");
            if(auto next=member(path,"next")) {
                if(next->type==T::Null)emit("complete");else go(*next,context+".next");
            } else if(i+1<names.size())emit("goto",{{"label",names[i+1]}});
            else if(loop)emit("goto",{{"label",start}});
            else emit("complete");
        }
        for(const auto& reference:references)if(!paths.count(reference))reject(where,"target path '"+reference+"' does not exist");
        closeStep();
    }
    void run(const V& value,const std::wstring& level) {
        keys(value,{"version","level","actors","note"},"root");
        auto version=member(value,"version");if(!version||version->type!=T::Number||version->text!="1")reject("version","expected 1");
        if(auto requested=member(value,"level"))if(text(requested,"level")!=NeighborPathXml::utf8(level))reject("level","does not match the loaded level");
        auto actors=member(value,"actors");if(!actors||actors->type!=T::Array||actors->array.empty()||actors->array.size()>NeighborPathXml::maxActors)reject("actors","expected one to eight actors");
        emit("neighbor_path",{{"version","2"},{"level",NeighborPathXml::utf8(level)}},true);
        for(size_t i=0;i<actors->array.size();++i)actor(actors->array[i],"actors["+std::to_string(i)+']');
        closeStep();
    }
};
static bool parse(const std::string& bytes,const std::wstring& level,NeighborPathXml::Config& out,std::string& error) {
    V value;if(!NeighborJson::parse(bytes,value,error))return false;
    try {
        NeighborPathXml::Builder builder(level);Compiler compiler;compiler.builder=&builder;compiler.run(value,level);
        NeighborPathXml::Config parsed;if(!builder.finish(parsed,error)) { error="JSON schedule: "+error;return false; }
        out=std::move(parsed);error.clear();return true;
    } catch(const Error& e) { error=e.message;return false; }
}
}
