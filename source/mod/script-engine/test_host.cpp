// Tests the DLL layer (file lookup, exports, tick counting, store file) without
// the game: this exe lives in testroot\bin, so data is testroot\data.
#include "ScriptEngine.cpp"
#include <iostream>
static int total=0,bad=0;
static void check(bool ok,const char* label) { ++total; if(!ok) { ++bad; std::cout<<"FAIL "<<label<<"\n"; } }
static bool logged(const std::string& part) { for(const auto& line:ScriptEngine::testLog)if(line.find(part)!=line.npos)return true; return false; }
static size_t count(const std::string& part) { size_t n=0;for(const auto& line:ScriptEngine::testLog)if(line.find(part)!=line.npos)++n; return n; }
static void put(const std::wstring& path,const std::string& text) {
    ModStorage::ensureDirectory(ModStorage::directory(path));
    HANDLE file=CreateFileW(path.c_str(),GENERIC_WRITE,0,nullptr,CREATE_ALWAYS,0,nullptr);
    DWORD written=0;WriteFile(file,text.data(),static_cast<DWORD>(text.size()),&written,nullptr);CloseHandle(file);
}
// A stand-in modloader.bnd: a zip with stored (uncompressed) entries.
static std::string storedZip(const std::vector<std::pair<std::string,std::string>>& files) {
    std::string out,central;
    auto u16=[](std::string& s,unsigned v){ s.push_back(char(v));s.push_back(char(v>>8)); };
    auto u32=[&](std::string& s,unsigned v){ u16(s,v&0xffff);u16(s,v>>16); };
    for(const auto& f:files) {
        const unsigned crc=static_cast<unsigned>(mz_crc32(MZ_CRC32_INIT,reinterpret_cast<const unsigned char*>(f.second.data()),f.second.size()));
        const unsigned offset=static_cast<unsigned>(out.size()),size=static_cast<unsigned>(f.second.size()),name=static_cast<unsigned>(f.first.size());
        u32(out,0x04034b50);u16(out,20);u16(out,0);u16(out,0);u16(out,0);u16(out,0);u32(out,crc);u32(out,size);u32(out,size);u16(out,name);u16(out,0);
        out+=f.first+f.second;
        u32(central,0x02014b50);u16(central,20);u16(central,20);u16(central,0);u16(central,0);u16(central,0);u16(central,0);u32(central,crc);u32(central,size);u32(central,size);
        u16(central,name);u16(central,0);u16(central,0);u16(central,0);u16(central,0);u32(central,0);u32(central,offset);central+=f.first;
    }
    const unsigned at=static_cast<unsigned>(out.size());out+=central;
    u32(out,0x06054b50);u16(out,0);u16(out,0);u16(out,unsigned(files.size()));u16(out,unsigned(files.size()));u32(out,unsigned(central.size()));u32(out,at);u16(out,0);
    return out;
}
static void packScripts(const std::wstring& data,const std::vector<std::pair<std::string,std::string>>& files) { put(data+L"\\modloader.bnd",storedZip(files)); }
int main() {
    const auto root=ModStorage::directory(ModStorage::directory(ModStorage::modulePath()));
    const auto data=root+L"\\data";
    ModStorage::removeTree(data);ModStorage::removeTree(root+L"\\docs");
    ModStorage::testDocuments=root+L"\\docs";
    check(ModStorage::dataRoot()==data,"data folder beside bin");
    put(data+L"\\scripts\\init.lua",R"( log("loose file must not run") )");       // loose files are not read any more
    packScripts(data,{
        {"scripts/init.lua","\xef\xbb\xbf" R"(
        local runs = store.get("runs", 0) + 1
        store.set("runs", runs)
        log("init runs", runs)
        on("tick", function(t) if t <= 3 then log("tick", t) end end)
        on("object_setup", function(actor, room) log("setup", actor, room) end)
        on("level_end", function(name) log("closed level", name) end)
        on("ask", function(a) if a == "no" then return false end end)
    )"},
        {"scripts/levels/level_peep.lua",R"( log("peep level file", game.level) )"},
        {"level_peep/script.lua",R"( log("peep folder file") )"}});
    int world=0,other=0;
    ScriptEngineLevelStart(&world,L"level_peep");
    check(ScriptEngine::testLog.empty()&&ScriptEngineVersion()==0,"exports are inert before ModInit");
    ModInit();
    check(ScriptEngineVersion()==1&&logged("init runs 1")&&logged("Loaded scripts/init.lua"),"ModInit loads init.lua with BOM");
    ScriptEngineLevelStart(&world,L"level_peep");
    check(logged("peep level file level_peep")&&logged("peep folder file")&&logged("2 script file(s)"),"level scripts from both places");
    ScriptEngineEmit("object_setup",L"neighbor",L"lir",0);
    check(logged("setup neighbor lir"),"emit passes text arguments");
    check(ScriptEngineEmit("ask",L"no",nullptr,0)==1&&ScriptEngineEmit("ask",L"yes",nullptr,0)==0,"emit reports a false answer");
    for(unsigned clock=7;clock<=10;++clock) {
        ScriptEngineClock(&world,clock);
        ScriptEngineClock(&world,clock);
        ScriptEngineClock(&other,clock+50);
    }
    check(count("tick")==3&&logged("tick 3"),"one tick per clock step, other worlds ignored");
    ScriptEngineClock(&world,5000);
    check(!logged("ran too long"),"clock jump is capped");
    ScriptEngineLevelEnd();
    ScriptEngineLevelEnd(); // idempotent and late callbacks from the released World are ignored
    ScriptEngineClock(&world,5001);
    check(count("closed level level_peep")==1&&ScriptEngine::level.empty()&&ScriptEngine::tickWorld==nullptr,
          "level exit clears scope and retires the World");
    ScriptEngineLevelStart(&world,L"..\\evil");
    check(!logged("evil"),"unsafe level name ignored");
    packScripts(data,{{"scripts/init.lua",R"( log("reloaded init", store.get("runs")) )"}});
    ScriptEngineReload();
    check(logged("reloaded init 1")&&!logged("loose file must not run"),"reload rereads scripts and keeps the store");
    const auto file=ScriptEngine::storeFile();
    check(!file.empty()&&ModStorage::isFile(file)&&file.find(root+L"\\docs")!=file.npos,"store file in the profile folder");
    for(const auto& line:ScriptEngine::testLog)if(line.find("ERROR")!=line.npos) { ++bad; std::cout<<"unexpected: "<<line<<"\n"; }
    std::cout<<(bad?"FAIL ":"PASS ")<<total-bad<<"/"<<total<<"\n";
    return bad!=0;
}
