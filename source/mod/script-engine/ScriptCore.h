#pragma once
// Game-independent script engine core: a sandboxed Lua 5.4 state plus the
// prelude (events, timers, coroutines, per-level scope, store). The host
// supplies file reading, logging and store persistence.
extern "C" {
#include "lua.h"
#include "lualib.h"
#include "lauxlib.h"
}
#include <cstdlib>
#include <functional>
#include <string>
#include <vector>
#include "ScriptPrelude.h"
#include "ScriptBuiltin.h"

namespace ScriptCore {
struct Value {
    enum Type { Nil,Bool,Number,Text } type=Nil;
    bool flag=false; double number=0; std::string text;
    Value()=default;
    Value(bool v):type(Bool),flag(v) {}
    Value(double v):type(Number),number(v) {}
    Value(int v):type(Number),number(v) {}
    Value(const char* v):type(Text),text(v) {}
    Value(const std::string& v):type(Text),text(v) {}
};
// Whole numbers reach Lua as integers, so scripts print 3 and not 3.0.
inline void pushNumber(lua_State* state,double number) {
    if(number>=-9007199254740992.0&&number<=9007199254740992.0&&number==static_cast<double>(static_cast<long long>(number)))lua_pushinteger(state,static_cast<lua_Integer>(number));
    else lua_pushnumber(state,number);
}
inline constexpr size_t StoreByteLimit=4u*1024u*1024u;
struct Host {
    std::function<bool(const std::string&,std::string&)> read;   // relative path -> bytes
    std::function<void(const std::string&)> log;
    std::function<bool(std::string&)> loadStore;
    std::function<bool(const std::string&)> saveStore;  // true only after durable replacement
    // Game-side commands (menu pages, later actors): a name plus plain values.
    std::function<Value(const std::string&,const std::vector<Value>&)> command;
    int build=84;
};
// Script paths: forward slashes, no parent folders, no drive or root.
inline bool safePath(const std::string& path) {
    if(path.empty()||path.size()>200||path[0]=='/'||path[0]=='.')return false;
    char prior='/';
    for(char c:path) {
        const bool ok=(c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='_'||c=='-'||c=='.'||c=='/';
        if(!ok||(c=='.'&&prior=='/')||(c=='/'&&prior=='/')||(c=='.'&&prior=='.'))return false;
        prior=c;
    }
    return prior!='/'&&prior!='.';
}
class Engine {
    lua_State* L=nullptr;
    Host host;
    int hostRef=LUA_NOREF;
    size_t used=0;
    long budget=0;
    static constexpr size_t memoryLimit=64u*1024u*1024u;
    static constexpr long budgetUnits=5000;      // x10000 VM instructions per host call
    static Engine* self(lua_State* state) { return *static_cast<Engine**>(lua_getextraspace(state)); }
    static void* allocate(void* context,void* block,size_t oldSize,size_t newSize) {
        auto* engine=static_cast<Engine*>(context);
        if(!block)oldSize=0;
        if(!newSize) { engine->used-=oldSize; free(block); return nullptr; }
        if(newSize>oldSize&&engine->used+(newSize-oldSize)>memoryLimit)return nullptr;
        void* out=realloc(block,newSize);
        if(out)engine->used=engine->used-oldSize+newSize;
        return out;
    }
    static void watchdog(lua_State* state,lua_Debug*) {
        if(--self(state)->budget<0)luaL_error(state,"script ran too long (endless loop?)");
    }
    static int rawLog(lua_State* state) {
        size_t n=0;const char* text=luaL_checklstring(state,1,&n);
        auto* engine=self(state);
        if(engine->host.log)engine->host.log(std::string(text,n));
        return 0;
    }
    static int rawRead(lua_State* state) {
        size_t n=0;const char* text=luaL_checklstring(state,1,&n);
        const std::string path(text,n);std::string bytes;
        auto* engine=self(state);
        if(!safePath(path)||!engine->host.read||!engine->host.read(path,bytes)) { lua_pushnil(state); return 1; }
        if(bytes.size()>=3&&!bytes.compare(0,3,"\xef\xbb\xbf"))bytes.erase(0,3);
        lua_pushlstring(state,bytes.data(),bytes.size());
        return 1;
    }
    static int rawSave(lua_State* state) {
        size_t n=0;const char* text=luaL_checklstring(state,1,&n);
        auto* engine=self(state);
        const bool ok=n<=StoreByteLimit&&engine->host.saveStore&&engine->host.saveStore(std::string(text,n));
        lua_pushboolean(state,ok);
        return 1;
    }
    static int rawHost(lua_State* state) {
        size_t n=0;const char* text=luaL_checklstring(state,1,&n);
        const std::string name(text,n);
        std::vector<Value> args;
        const int top=lua_gettop(state);
        for(int i=2;i<=top;++i) {
            switch(lua_type(state,i)) {
            case LUA_TBOOLEAN: args.emplace_back(lua_toboolean(state,i)!=0); break;
            case LUA_TNUMBER: args.emplace_back(static_cast<double>(lua_tonumber(state,i))); break;
            case LUA_TSTRING: { size_t size=0;const char* value=lua_tolstring(state,i,&size); args.emplace_back(std::string(value,size)); break; }
            default: args.emplace_back();
            }
        }
        auto* engine=self(state);
        const Value result=engine->host.command?engine->host.command(name,args):Value();
        switch(result.type) {
        case Value::Bool: lua_pushboolean(state,result.flag); break;
        case Value::Number: pushNumber(state,result.number); break;
        case Value::Text: lua_pushlstring(state,result.text.data(),result.text.size()); break;
        default: lua_pushnil(state);
        }
        return 1;
    }
    static int traceback(lua_State* state) {
        lua_State* from=state;int message=1;
        if(lua_isthread(state,1)) { from=lua_tothread(state,1); message=2; }
        const char* text=lua_tostring(state,message);
        luaL_traceback(state,from,text?text:"(error object is not text)",from==state?1:0);
        return 1;
    }
    static int handler(lua_State* state) {
        const char* text=lua_tostring(state,1);
        luaL_traceback(state,state,text?text:"(error object is not text)",1);
        return 1;
    }
    void push(const Value& value) {
        switch(value.type) {
        case Value::Bool: lua_pushboolean(L,value.flag); break;
        case Value::Number: pushNumber(L,value.number); break;
        case Value::Text: lua_pushlstring(L,value.text.data(),value.text.size()); break;
        default: lua_pushnil(L);
        }
    }
    Value pop() {
        Value out;
        switch(lua_type(L,-1)) {
        case LUA_TBOOLEAN: out=Value(lua_toboolean(L,-1)!=0); break;
        case LUA_TNUMBER: out=Value(static_cast<double>(lua_tonumber(L,-1))); break;
        case LUA_TSTRING: { size_t n=0;const char* text=lua_tolstring(L,-1,&n); out=Value(std::string(text,n)); break; }
        default: break;
        }
        lua_pop(L,1);
        return out;
    }
    // Calls host.<name>(args...) from the prelude. Errors are logged, never thrown.
    bool call(const char* name,const std::vector<Value>& args,Value* result=nullptr) {
        if(!L)return false;
        const int top=lua_gettop(L);
        if(!lua_checkstack(L,static_cast<int>(args.size())+8)) { lua_settop(L,top); return false; }
        lua_pushcfunction(L,&handler);
        lua_rawgeti(L,LUA_REGISTRYINDEX,hostRef);
        lua_getfield(L,-1,name);
        lua_remove(L,-2);
        for(const auto& value:args)push(value);
        budget=budgetUnits;
        const int status=lua_pcall(L,static_cast<int>(args.size()),1,top+1);
        bool ok=status==LUA_OK;
        if(ok) { Value value=pop(); if(result)*result=value; }
        else {
            const char* text=lua_tostring(L,-1);
            if(host.log)host.log(std::string("ERROR in engine call ")+name+": "+(text?text:"unknown"));
        }
        lua_settop(L,top);
        return ok;
    }
public:
    Engine()=default;
    Engine(const Engine&)=delete;
    Engine& operator=(const Engine&)=delete;
    ~Engine() { stop(); }
    bool running() const { return L!=nullptr; }
    size_t memory() const { return used; }
    bool start(const Host& value) {
        stop();
        host=value;used=0;
        L=lua_newstate(&allocate,this);
        if(!L)return false;
        *static_cast<Engine**>(lua_getextraspace(L))=this;
        static const luaL_Reg libraries[]={{LUA_GNAME,luaopen_base},{LUA_COLIBNAME,luaopen_coroutine},{LUA_TABLIBNAME,luaopen_table},
            {LUA_STRLIBNAME,luaopen_string},{LUA_MATHLIBNAME,luaopen_math},{LUA_UTF8LIBNAME,luaopen_utf8}};
        for(const auto& library:libraries) { luaL_requiref(L,library.name,library.func,1); lua_pop(L,1); }
        lua_sethook(L,&watchdog,LUA_MASKCOUNT,10000);
        budget=budgetUnits;
        lua_pushcfunction(L,&handler);
        if(luaL_loadbufferx(L,prelude,sizeof(prelude)-1,"=prelude","t")!=LUA_OK) { fail("prelude"); return false; }
        lua_pushcfunction(L,&rawLog);
        lua_pushcfunction(L,&rawRead);
        lua_pushcfunction(L,&rawSave);
        std::string stored;
        if(host.loadStore&&host.loadStore(stored)&&!stored.empty()&&stored.size()<=StoreByteLimit)
            lua_pushlstring(L,stored.data(),stored.size());
        else lua_pushnil(L);
        lua_pushcfunction(L,&traceback);
        lua_pushinteger(L,host.build);
        lua_pushcfunction(L,&rawHost);
        lua_pushlstring(L,builtin_draw,sizeof(builtin_draw)-1);     // modules inside the DLL (lua/*.lua)
        lua_pushlstring(L,builtin_tracer,sizeof(builtin_tracer)-1);
        lua_pushlstring(L,builtin_debugmode,sizeof(builtin_debugmode)-1);
        lua_pushinteger(L,static_cast<lua_Integer>(StoreByteLimit));
        if(lua_pcall(L,11,1,1)!=LUA_OK||!lua_istable(L,-1)) { fail("prelude"); return false; }
        hostRef=luaL_ref(L,LUA_REGISTRYINDEX);
        lua_settop(L,0);
        return true;
    }
    void stop() {
        if(!L)return;
        call("level_end",{});
        call("flush",{});
        lua_close(L);
        L=nullptr;hostRef=LUA_NOREF;used=0;
    }
    // Loads scripts/init.lua (if present) and raises game_start.
    bool init(bool* found=nullptr) {
        Value result;const bool ok=call("init",{},&result);
        if(found)*found=result.type==Value::Bool&&result.flag;
        return ok;
    }
    // Returns how many level script files were found, or -1 on failure.
    int levelStart(const std::string& level) {
        Value result;
        if(!call("level_start",{Value(level)},&result))return -1;
        return result.type==Value::Number?static_cast<int>(result.number):0;
    }
    void levelEnd() { call("level_end",{}); }
    void tick() { call("tick",{}); }
    // Every frame of a menu or level screen: interface clock in milliseconds.
    void frame(double now) { call("frame",{Value(now)}); }
    // A line typed in the in-game console.
    void console(const std::string& line) { call("console",{Value(line)}); }
    // Tab completion: "new line\ncandidates", or nil.
    Value complete(const std::string& line) { Value result;call("complete",{Value(line)},&result);return result; }
    bool flush() { Value result;return call("flush",{},&result)&&result.type==Value::Bool&&result.flag; }
    // Raises an event; the first non-nil handler result is returned.
    Value emit(const std::string& event,const std::vector<Value>& args={}) {
        std::vector<Value> all;all.reserve(args.size()+1);all.emplace_back(event);
        all.insert(all.end(),args.begin(),args.end());
        Value result;call("dispatch",all,&result);
        return result;
    }
private:
    void fail(const char* where) {
        const char* text=lua_tostring(L,-1);
        if(host.log)host.log(std::string("ERROR starting ")+where+": "+(text?text:"unknown"));
        lua_close(L);L=nullptr;hostRef=LUA_NOREF;used=0;
    }
};
}
