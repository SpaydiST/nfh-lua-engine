#pragma once
// Mod archives inside data\modloader.bnd, laid out like the game's own archives:
//   mods/<name>/gamedata/<level>/level.xml   logic, level layout, menus   (stock: gamedata.bnd)
//   mods/<name>/gfxdata/<object>/x.tga       pictures                      (stock: gfxdata.bnd)
//   mods/<name>/sfxdata/..., sfxdatahigh/... sounds                        (stock: sfxdata.bnd, sfxdatahigh.bnd)
//   mods/<name>/scripts/...                  Lua                            (read by ScriptEnginemod.dll)
// A file found here replaces the stock one; with several mods the last name (alphabetical) wins.
#include <algorithm>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace ModOverlay {
static std::mutex lock;
static std::unique_ptr<ModResources::Reader> archive;
static std::vector<std::string> names;   // mod folders, alphabetical
static bool scanned,tried;
static std::vector<BYTE> (*readOverride)(const std::string&);       // tests only
static std::vector<std::string> (*namesOverride)();                 // tests only

static ModResources::Reader* open() {
    if(!tried) {
        tried=true;
        const auto data=ModStorage::dataRoot();
        if(!data.empty())archive.reset(new(std::nothrow) ModResources::Reader(data+L"\\modloader.bnd"));
    }
    return archive&&archive->ready?archive.get():nullptr;
}
// Mod folder names under mods/ for this mount (requires lock).
static const std::vector<std::string>& mods() {
    if(namesOverride) { static std::vector<std::string> fixed; fixed=namesOverride(); return fixed; }
    if(!scanned) {
        scanned=true;
        std::set<std::string> found;
        if(ModResources::Reader* r=open()) {
            const mz_uint count=mz_zip_reader_get_num_files(&r->zip);
            for(mz_uint i=0;i<count&&i<500000;++i) {
                char name[512];
                if(!mz_zip_reader_get_filename(&r->zip,i,name,sizeof(name)))continue;
                if(strncmp(name,"mods/",5))continue;
                const char* end=strchr(name+5,'/');
                if(end&&end>name+5)found.insert(std::string(name+5,static_cast<size_t>(end-(name+5))));
            }
        }
        names.assign(found.begin(),found.end());
    }
    return names;
}
// A caller may retain the snapshot while a reload replaces the mount.
static inline std::vector<std::string> modNames() {
    std::lock_guard<std::mutex> guard(lock);
    return mods();
}
// Keep the previous archive alive through level_end, then invalidate both the
// selected handle and discovery result before scripts start again.
static inline void invalidate() {
    std::lock_guard<std::mutex> guard(lock);
    archive.reset();
    names.clear();
    scanned=false;
    tried=false;
}
// A clean relative path with forward slashes, or empty.
static std::string clean(const char* path) {
    std::string out;
    if(!path)return out;
    for(const char* p=path;*p;++p)out.push_back(*p=='\\'?'/':*p);
    if(out.empty()||out.size()>200||out[0]=='/'||out.find("..")!=std::string::npos||out.find(':')!=std::string::npos)return {};
    return out;
}
// Read one member while the mount is locked. Missing or unusable entries
// allow ordinary fallback to a lower-priority source.
static bool readMember(const std::string& key,std::vector<BYTE>& out,std::string* from,
                       size_t limit=64u*1024u*1024u) {
    if(readOverride) {
        auto bytes=readOverride(key);
        if(bytes.empty()||bytes.size()>limit)return false;
        out=std::move(bytes);
    } else {
        ModResources::Reader* r=open();
        if(!r)return false;
        const int index=mz_zip_reader_locate_file(&r->zip,key.c_str(),nullptr,0);
        mz_zip_archive_file_stat info{};
        if(index<0||!mz_zip_reader_file_stat(&r->zip,static_cast<mz_uint>(index),&info)||
           info.m_is_directory||info.m_is_encrypted||!info.m_is_supported||
           info.m_uncomp_size>limit)return false;
        std::vector<BYTE> bytes(static_cast<size_t>(info.m_uncomp_size));
        if(!bytes.empty()&&!mz_zip_reader_extract_to_mem(&r->zip,info.m_file_index,bytes.data(),bytes.size(),0))return false;
        out=std::move(bytes);
    }
    if(from)*from=key;
    return true;
}
// kind = "gamedata", "gfxdata", "sfxdata", "sfxdatahigh" ...; path as the game asks for it.
static bool read(const char* kind,const char* path,std::vector<BYTE>& out,std::string* from=nullptr,
                 size_t limit=64u*1024u*1024u) {
    const std::string rel=clean(path);
    if(rel.empty())return false;
    std::lock_guard<std::mutex> guard(lock);
    const auto& list=mods();
    for(size_t i=list.size();i-->0;)
        if(readMember("mods/"+list[i]+"/"+kind+"/"+rel,out,from,limit))return true;
    return false;
}
// Quality preference is local to a mod; it must never reorder different mods.
static bool readSound(const char* path,std::vector<BYTE>& out,std::string* from=nullptr) {
    const std::string rel=clean(path);
    if(rel.empty())return false;
    std::lock_guard<std::mutex> guard(lock);
    const auto& list=mods();
    for(size_t i=list.size();i-->0;) {
        const std::string prefix="mods/"+list[i]+"/";
        if(readMember(prefix+"sfxdatahigh/"+rel,out,from)||
           readMember(prefix+"sfxdata/"+rel,out,from))return true;
    }
    return false;
}
// Is there any mod folder at all? (cheap guard before wrapping file systems)
static bool any() { std::lock_guard<std::mutex> guard(lock); return !mods().empty(); }
// Does any mod provide it (without reading it)?
static bool has(const char* kind,const char* path) {
    const std::string rel=clean(path);
    if(rel.empty())return false;
    std::lock_guard<std::mutex> guard(lock);
    const auto& list=mods();
    for(size_t i=list.size();i-->0;) {
        const std::string key="mods/"+list[i]+"/"+kind+"/"+rel;
        if(readOverride) { if(!readOverride(key).empty())return true;continue; }
        ModResources::Reader* r=open();
        if(!r)return false;
        if(mz_zip_reader_locate_file(&r->zip,key.c_str(),nullptr,0)>=0)return true;
    }
    return false;
}
}
