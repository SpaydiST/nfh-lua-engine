#pragma once
// Included inside Layers99. The supported Loader's load-level vtable slot is
// independent of PetAlarm's factory and SecondNeighbor's constructor detours.
namespace LevelLayers {
using Load=void(__thiscall*)(void*,void*,void*);
static Load originalLoad;
static uint64_t generation;
static std::wstring current,rootOverride,legacyOverride;
static constexpr const char* initial=R"XML(<?xml version="1.0" encoding="utf-8"?>
<layers>
  <!-- Settings apply only to this level. Unlisted layers use Normal, opacity 1.
  <layer id="10" mode="multiply" opacity="0.6"/>
  <layer id="20" mode="screen" opacity="1"/>
  -->
</layers>
)XML";
static inline LayerConfig::Settings normal() {
    LayerConfig::Settings result;
    for(auto& setting:result)setting={LayerBlend::Mode::Normal,1.0f};
    return result;
}
static inline uint64_t begin() {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    if(Render::capture.target)Render::capture.finish();
    Render::capture.active=false;
    Render::settings=normal();Render::enabled=false;current.clear();
    return ++generation;
}
static inline std::wstring file(const std::wstring& level) {
    if(!ModStorage::levelName(level))return {};
    const auto root=rootOverride.empty()?ModResources::root():rootOverride;
    if(root.empty())return {};
    if(ModResources::archive(root)) {
        const auto relative=level+L"/99Layer.xml";
        if(!ModResources::exists(root,relative)) {
            const auto bin=legacyOverride.empty()?ModStorage::directory(ModStorage::modulePath()):legacyOverride+L"\\bin";
            const auto oldData=legacyOverride.empty()?ModStorage::dataRoot():legacyOverride;
            for(const auto& old:{ModStorage::legacyRoot()+L"\\"+level+L"\\99Layer.xml",
                oldData+L"\\"+level+L"\\99Layer.xml",bin+L"\\Layers99.xml",bin+L"\\99Layer.xml",ModStorage::legacyRoot()+L"\\Layers99.xml"})if(ModStorage::isFile(old)) {
                if(!ModResources::importFile(root,relative,old,64u*1024u))return {};
                break;
            }
            if(!ModResources::exists(root,relative))for(const auto& global:{L"Layers99.xml",L"99Layer.xml"})if(ModResources::exists(root,global)) {
                const auto cached=ModResources::file(root,global,64u*1024u);
                if(cached.empty()||!ModResources::importFile(root,relative,cached,64u*1024u))return {};
                break;
            }
        }
        if(!ModResources::ensure(root,relative,initial))return {};
        return ModResources::file(root,relative,64u*1024u);
    }
    const auto target=root+L"\\"+level+L"\\99Layer.xml";
    const auto data=legacyOverride.empty()?ModStorage::dataRoot():legacyOverride;
    if(!ModStorage::migrateFile(data+L"\\"+level+L"\\99Layer.xml",target))return {};
    if(rootOverride.empty()) {
        const auto bin=ModStorage::directory(ModStorage::modulePath());
        for(const auto& source:{bin+L"\\Layers99.xml",bin+L"\\99Layer.xml",root+L"\\Layers99.xml"})
            if(!ModStorage::migrateFile(source,target))return {};
    }
    return ModStorage::createOnce(target,initial)?target:std::wstring{};
}
static inline void activate(const std::wstring& level,uint64_t ticket) {
    auto settings=normal();
    bool valid=false;
    std::string error;
    if(ModStorage::levelName(level)) {
        try {
            auto path=file(level);
            valid=!path.empty()&&LayerConfig::load(path.c_str(),settings,error);
            if(path.empty())error="Cannot read/create modloader.bnd layer settings; using Normal.";
        } catch(const std::bad_alloc&) { error="Cannot allocate level settings; using Normal."; }
    }
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(ticket!=generation)return; // An older asynchronous load cannot replace a newer level.
    Render::settings=valid?settings:normal();
    current=ModStorage::levelName(level)?level:std::wstring{};
    Render::enabled=false;
    if(valid&&Render::ready)for(const auto& setting:settings)
        if(setting.mode!=LayerBlend::Mode::Normal||setting.opacity!=1.0f)Render::enabled=true;
    Render::reportedWaiting=Render::reportedContext=Render::reportedActive=false;
    if(!error.empty())log(error.c_str());
    if(valid) {
        std::string name;for(wchar_t c:level)name+=static_cast<char>(c);
        log(("Loaded modloader.bnd/"+name+"/99Layer.xml").c_str());
    }
}
// Loader receives a refcounted UTF-16 game String, not an ANSI path. Its view
// must be ended through slot +0x10, including when copying throws.
static inline std::wstring name(void* string) {
    if(!string)return {};
    auto table=*static_cast<void***>(string);
    using UnaryString=void(__thiscall*)(void*);
    reinterpret_cast<UnaryString>(table[0])(string);
    struct Owner { void* value;void** table;~Owner(){reinterpret_cast<UnaryString>(table[1])(value);} } owner{string,table};
    struct Range { const wchar_t* first;const wchar_t* last; } range{};
    reinterpret_cast<void(__thiscall*)(void*,Range*)>(table[3])(string,&range);
    struct View { void* value;void** table;~View(){reinterpret_cast<UnaryString>(table[4])(value);} } view{string,table};
    const auto first=reinterpret_cast<uintptr_t>(range.first),last=reinterpret_cast<uintptr_t>(range.last);
    if(!first||last<first||(last-first)%sizeof(wchar_t)||(last-first)/sizeof(wchar_t)>120)return {};
    std::wstring level(range.first,(last-first)/sizeof(wchar_t));
    return ModStorage::levelName(level)?level:std::wstring{};
}
static inline void __fastcall loadHook(void* self,void*,void* messages,void* path) {
    const auto ticket=begin();
    std::wstring level;
    try { level=name(path); } catch(const std::bad_alloc&) { log("Cannot copy level name; using Normal."); }
    // The native method loads generic resources and <path>/level.xml
    // synchronously. Loading screens keep native drawing until it returns.
    originalLoad(self,messages,path);
    activate(level,ticket);
}
static inline bool install(BYTE* loader) {
    auto slot=reinterpret_cast<void**>(loader+A->loaderSlot);
    if(*slot!=loader+A->loaderLoad)return false;
    DWORD protection=0;
    if(!VirtualProtect(slot,sizeof(void*),PAGE_READWRITE,&protection))return false;
    originalLoad=reinterpret_cast<Load>(*slot);
    InterlockedExchangePointer(slot,reinterpret_cast<void*>(&loadHook));
    DWORD ignored;VirtualProtect(slot,sizeof(void*),protection,&ignored);
    return true;
}
}
