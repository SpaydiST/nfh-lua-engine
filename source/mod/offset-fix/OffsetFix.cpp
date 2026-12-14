#define UNICODE
#define NOMINMAX
#include <windows.h>
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <new>
#include <cstdlib>
#include <cwctype>
#include "../host_guard.h"
#include "../ModLog.h"
#include "../second-neighbor/NativeHooks.h"

namespace OffsetFix {
static BYTE* image;
static LONG started;
template<class T> static T& field(void* p,size_t offset) { return *reinterpret_cast<T*>(static_cast<BYTE*>(p)+offset); }
struct Profile {
    DWORD combine,combineSeh,place,placeSeh,xmlPlace,xmlPlaceSeh,factory,factorySeh,destroy,destroySeh;
    DWORD switchSlot,switchFunction,lookup,setPosition;
    DWORD parse,parseSeh,messageTable,layerName;
};
static const Profile profile78={0x33fc0,0x93350,0x1be70,0x910d8,0x29310,0x91fb0,0x2d4a0,0x9262b,0x2d2b0,0x92656,
    0xe726c+8,0x70530,0x33030,0x2ec10,0x9c70,0x1a15f,0x274e8,0x3e178};
static const Profile profile84={0x49f80,0x8dc90,0x3ab40,0x8c2a8,0x3ea50,0x8cc60,0x42f50,0x8cffb,0x42d60,0x8cf16,
    0xe1bd8,0x792c0,0x48bf0,0x44670,0x9bf0,0x19fff,0x274c4,0x3e178};
static const Profile* P=&profile78;
template<class T> static T native(DWORD rva) { return reinterpret_cast<T>(image+rva); }
static void release(void* p) { if(p)reinterpret_cast<void(__thiscall*)(void*)>((*static_cast<void***>(p))[1])(p); }
struct Ref {
    void* value=nullptr;~Ref(){release(value);}
    Ref()=default;Ref(const Ref&)=delete;Ref& operator=(const Ref&)=delete;
};
static void lookup(Ref& out,void* world,void* name) {
    native<void**(__thiscall*)(void*,void**,void*)>(P->lookup)(field<void*>(world,4),&out.value,name);
}
static bool placed(void* object) { return object&&(field<unsigned>(object,0x14)&0x20)&&field<void*>(object,0x1c); }
// CoreActor has no layer field. Keep only nonowning metadata for the current
// world/level, populated by the native XML and runtime placement paths.
static void* layerWorld;
static void* layerLevel;
static std::map<void*,unsigned> layers;
static void layerContext(void* world) {
    void* level=field<void*>(world,4);
    if(layerWorld!=world||layerLevel!=level) { layers.clear();layerWorld=world;layerLevel=level; }
}
static void rememberLayer(void* world,void* name,unsigned layer) {
    layerContext(world);Ref object;lookup(object,world,name);
    if(!placed(object.value))return;
    try { layers[object.value]=layer; }
    catch(const std::bad_alloc&) { layers.erase(object.value); }
}
static bool currentLayer(void* world,void* object,unsigned& layer) {
    layerContext(world);const auto found=layers.find(object);
    if(found==layers.end())return false;
    layer=found->second;return true;
}
struct SavedLayer {
    unsigned& value;unsigned saved;
    explicit SavedLayer(unsigned& v):value(v),saved(v){}
    ~SavedLayer(){value=saved;}
};
using Switch=void(__thiscall*)(void*,void*,void*);
using Combine=void(__thiscall*)(void*,void*,void*,const POINT*);
using Place=void(__thiscall*)(void*,void*,void*,unsigned);
using XmlPlace=bool(__thiscall*)(void*,void*);
static Switch switchOriginal;
static Combine combineOriginal;
static Place placeOriginal;
static XmlPlace xmlPlaceOriginal;
using Parse=void(__thiscall*)(void*,void*,void*);
using Factory=void**(__thiscall*)(void**,void*,void*,void*,void*,void*,void*);
using Destroy=void(__thiscall*)(void*);
static BYTE* xml;
static Parse parseOriginal;
static Factory factoryOriginal;
static Destroy destroyOriginal;
static std::set<void*> explicitCombinations;
static thread_local void* explicitMessage;
struct MessageScope {
    void* saved=explicitMessage;
    explicit MessageScope(void* message) { explicitMessage=message; }
    ~MessageScope(){explicitMessage=saved;}
};
// Preserve attribute presence until the queued XML message creates its recipe.
// This proxy owns the native message; it adds no pending-pointer cache.
struct CombinationMessage {
    virtual void addRef(){++references;}
    virtual void dropRef(){if(!--references)delete this;}
    virtual bool apply(void* receiver) {
        MessageScope scope(original);
        return reinterpret_cast<bool(__thiscall*)(void*,void*)>((*static_cast<void***>(original))[2])(original,receiver);
    }
    unsigned references=1;
    void* original;
    CombinationMessage(void* message,unsigned layer):original(message) {
        reinterpret_cast<void(__thiscall*)(void*)>((*static_cast<void***>(original))[0])(original);
        field<unsigned>(original,0x10)=layer;
    }
    ~CombinationMessage(){release(original);}
};
static void __fastcall parseHook(void* receiver,void*,void* name,void* attributes) {
    void* list=field<void*>(receiver,4),*head=field<void*>(list,8),*previous=field<void*>(head,4);
    parseOriginal(receiver,name,attributes);
    void* tail=field<void*>(head,4);
    if(tail==head||tail==previous)return;
    void*& message=field<void*>(tail,8);
    if(field<void*>(message,0)!=xml+P->messageTable)return;
    Ref text;
    reinterpret_cast<void**(__thiscall*)(void*,void**,void*)>((*static_cast<void***>(attributes))[5])(
        attributes,&text.value,*reinterpret_cast<void**>(xml+P->layerName));
    if(!text.value)return; // Missing layer keeps the native message and inherits later.
    // Loader clamps combination layers to 0..3. Read the supplied number from
    // the same native String, preserving the extended 0..99 range as well.
    unsigned layer=field<unsigned>(message,0x10);
    const wchar_t* first=field<const wchar_t*>(text.value,4),*last=field<const wchar_t*>(text.value,8);
    if(first&&last>first&&last-first<=32) {
        wchar_t buffer[33]{},*end;
        memcpy(buffer,first,static_cast<size_t>(last-first)*sizeof(wchar_t));
        const auto number=std::wcstoul(buffer,&end,10);
        if(end!=buffer) {
            while(std::iswspace(*end))++end;
            if(!*end&&number<=99)layer=static_cast<unsigned>(number);
        }
    }
    auto* proxy=new(std::nothrow) CombinationMessage(message,layer);
    if(proxy) { void* original=message;message=proxy;release(original); }
}
static void** __fastcall factoryHook(void** out,void*,void* id,void* name,void* animation,void* layer,void* inv,void* trick) {
    void** result=factoryOriginal(out,id,name,animation,layer,inv,trick);
    explicitCombinations.erase(*result);
    if(*result&&explicitMessage&&layer==static_cast<BYTE*>(explicitMessage)+0x10)
        try { explicitCombinations.insert(*result); }catch(const std::bad_alloc&){}
    return result;
}
static void __fastcall destroyHook(void* combination,void*) {
    explicitCombinations.erase(combination);destroyOriginal(combination);
}
static void __fastcall placeHook(void* world,void*,void* name,void* room,unsigned layer) {
    placeOriginal(world,name,room,layer);rememberLayer(world,name,layer);
}
static bool __fastcall xmlPlaceHook(void* receiver,void*,void* message) {
    const bool ok=xmlPlaceOriginal(receiver,message);
    if(ok)rememberLayer(field<void*>(receiver,0x14),field<void*>(message,4),field<unsigned>(message,0x10));
    return ok;
}

static void __fastcall switchHook(void* effect,void*,void* world,void* actor) {
    Ref from,to;lookup(from,world,field<void*>(effect,4));lookup(to,world,field<void*>(effect,8));
    const bool copy=placed(from.value)&&to.value;
    SavedLayer layer(field<unsigned>(effect,0xc));
    POINT old{};
    if(copy) {
        currentLayer(world,from.value,layer.value);
        old=field<POINT>(to.value,0x28);
        // World::Place reads this position when creating BOTH graphics and
        // core placement messages. Set it before placement, never one frame late.
        native<void(__thiscall*)(void*,const POINT*)>(P->setPosition)(to.value,&field<POINT>(from.value,0x28));
    }
    switchOriginal(effect,world,actor);
    // A stale-source guard in another mod may decline the native replacement.
    if(copy&&from.value!=to.value&&(placed(from.value)||!placed(to.value)))
        native<void(__thiscall*)(void*,const POINT*)>(P->setPosition)(to.value,&old);
}
static void __fastcall combineHook(void* combination,void*,void* world,void* actor,const POINT* position) {
    POINT inherited{};unsigned inheritedLayer=0;bool copy=false,copyLayer=false;
    // A nonzero explicitly requested destination is intentional placement.
    // Only the native zero default loses a replaced object's level position.
    void* head=field<void*>(combination,0x14);
    if(head)for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        if(!field<BYTE>(node,0xc))continue; // Nonconsumed tools are not the replaced object.
        Ref input;lookup(input,world,field<void*>(node,8));
        if(placed(input.value)) {
            inherited=field<POINT>(input.value,0x28);copy=true;
            copyLayer=currentLayer(world,input.value,inheritedLayer);
        }
    }
    // Native combination execution also chooses the LAST consumed world
    // ingredient's room. Use that same ingredient as the placement anchor.
    SavedLayer layer(field<unsigned>(combination,0x20));
    if(copyLayer&&!explicitCombinations.count(combination))layer.value=inheritedLayer;
    const bool defaultPosition=position&&!position->x&&!position->y;
    combineOriginal(combination,world,actor,copy&&defaultPosition?&inherited:position);
}
static NativeHooks hookSet;
static NativeHook nativeHooks[6]{};
static bool install(BYTE* base,BYTE* xmlBase) {
    image=base;xml=xmlBase;
    auto* slot=reinterpret_cast<void* volatile*>(base+P->switchSlot);
    if(*slot!=base+P->switchFunction)return false;
    auto at=[](BYTE* module,DWORD rva){return static_cast<DWORD>(reinterpret_cast<uintptr_t>(module)+rva);};
    nativeHooks[0]={base+P->combine,reinterpret_cast<void*>(&combineHook),at(base,P->combineSeh)};
    nativeHooks[1]={base+P->place,reinterpret_cast<void*>(&placeHook),at(base,P->placeSeh)};
    nativeHooks[2]={base+P->xmlPlace,reinterpret_cast<void*>(&xmlPlaceHook),at(base,P->xmlPlaceSeh)};
    nativeHooks[3]={base+P->factory,reinterpret_cast<void*>(&factoryHook),at(base,P->factorySeh)};
    nativeHooks[4]={base+P->destroy,reinterpret_cast<void*>(&destroyHook),at(base,P->destroySeh)};
    nativeHooks[5]={xmlBase+P->parse,reinterpret_cast<void*>(&parseHook),at(xmlBase,P->parseSeh)};
    if(!hookSet.prepare(nativeHooks,_countof(nativeHooks))) { hookSet.discard();return false; }
    DWORD previous;
    if(!VirtualProtect(const_cast<void**>(slot),sizeof(void*),PAGE_READWRITE,&previous)) { hookSet.discard();return false; }
    switchOriginal=reinterpret_cast<Switch>(*slot);
    combineOriginal=reinterpret_cast<Combine>(nativeHooks[0].original);
    placeOriginal=reinterpret_cast<Place>(nativeHooks[1].original);
    xmlPlaceOriginal=reinterpret_cast<XmlPlace>(nativeHooks[2].original);
    factoryOriginal=reinterpret_cast<Factory>(nativeHooks[3].original);
    destroyOriginal=reinterpret_cast<Destroy>(nativeHooks[4].original);
    parseOriginal=reinterpret_cast<Parse>(nativeHooks[5].original);
    const bool ok=hookSet.install();
    if(ok)InterlockedExchangePointer(slot,reinterpret_cast<void*>(&switchHook));
    DWORD ignored;VirtualProtect(const_cast<void**>(slot),sizeof(void*),previous,&ignored);
    if(!ok)hookSet.discard();
    return ok;
}
static_assert(sizeof(void*)==4,"OffsetFix uses the supported x86 game ABI");
}
#ifndef OFFSET_FIX_TEST
extern "C" __declspec(dllexport) void __cdecl ModInit() {
    using namespace OffsetFix;
    if(InterlockedCompareExchange(&started,1,0))return;
    const HostGuard::Build build=HostGuard::exeBuild(HostGuard::path(nullptr));
    if(build==HostGuard::Build::None) {
        ModLog::write("OffsetFix","REFUSED: unsupported executable.\r\n");return;
    }
    P=build==HostGuard::Build::B84?&profile84:&profile78;
    HMODULE loader=GetModuleHandleW(L"Loader.dll");
    if(!loader||!HostGuard::loaderMatches(loader,build)) {
        ModLog::write("OffsetFix","REFUSED: unsupported XML loader.\r\n");return;
    }
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned))return;
    ModLog::write("OffsetFix",install(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)),reinterpret_cast<BYTE*>(loader))
        ?"ACTIVE: replacements preserve placement/layer; explicit combine.xml layer takes priority.\r\n"
        :"REFUSED: native replacement locations differ or are already modified.\r\n");
}
BOOL WINAPI DllMain(HINSTANCE module,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH)DisableThreadLibraryCalls(module);return TRUE;
}
#endif
