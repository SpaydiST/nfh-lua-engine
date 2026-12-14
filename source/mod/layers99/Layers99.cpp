#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <map>
#include <mutex>
#include <string>
#include <vector>
#include "../host_guard.h"
#include "../ModLog.h"
#include "../ModResources.h"
#include "LayerConfig.h"
#include "LayerPixels.h"
#include "LayerTransform.h"
#include "Addresses.h"

namespace Layers99 {
// Preserve the native object layout and ownership. Bucket 4 holds stable,
// ascending logical-layer groups; the engine still owns and draws every node.
struct Node { Node* next; Node* prev; void* object; };
struct List { DWORD allocator; Node* head; unsigned count; };
struct Entry { Node* node; int layer; };
struct State { std::vector<Entry> entries; };
static_assert(sizeof(Node)==12 && sizeof(List)==12,"x86 engine ABI");
static std::map<void*,State> states;
static std::recursive_mutex mutex;
static BYTE* base;
static LONG started;
using Message=bool (__thiscall*)(void*,void*);
using Unary=void (__thiscall*)(void*);
using Lookup=void** (__stdcall*)(void*,void**,void*);
static Message originalCreate,originalRemove;
static Unary originalClear,originalRelease;
static void* hitAddress;
static List& list(void* engine,int n) { return reinterpret_cast<List*>(static_cast<BYTE*>(engine)+12)[n]; }
static void log(const char* s) { ModLog::write("Layers99",s); }
static int validLayer(int n) { return std::max(0,std::min(99,n)); }
static int physical(int n) { return std::min(4,n); }
static int layer(const State* state,Node* node) {
    if(state) {
        const auto& entries=state->entries;
        auto it=std::lower_bound(entries.begin(),entries.end(),node,[](const Entry& e,Node* n){
            return reinterpret_cast<uintptr_t>(e.node)<reinterpret_cast<uintptr_t>(n);
        });
        if(it!=entries.end() && it->node==node) return it->layer;
    }
    return 4;
}
static State* stateFor(void* engine) {
    auto it=states.find(engine); return it==states.end()?nullptr:&it->second;
}
#include "ObjectEffects.h"
#include "LayerRenderer.h"
#include "LevelLayers.h"
static bool contains(const List& l,Node* wanted) {
    if(l.head) for(Node* n=l.head->next;n!=l.head;n=n->next) if(n==wanted) return true;
    return false;
}
static void prune(void* engine) {
    State* s=stateFor(engine);
    if(!s) return;
    auto& entries=s->entries;
    entries.erase(std::remove_if(entries.begin(),entries.end(),[engine](const Entry& e){
        return !contains(list(engine,4),e.node);
    }),entries.end());
}
// Reserve before native mutation so metadata allocation cannot leave a newly
// inserted high layer half configured. A failed allocation skips this operation.
static bool prepare(void* engine,int requested) {
    try {
        if(requested>4 || stateFor(engine)) {
            auto& e=states[engine].entries;
            e.reserve(e.size()+1);
        }
        return true;
    } catch(...) { log("Operation skipped: layer metadata allocation failed."); return false; }
}
static void assign(void* engine,Node* node,int requested) {
    State* s=stateFor(engine);
    if(!s) return;
    auto& entries=s->entries;
    entries.erase(std::remove_if(entries.begin(),entries.end(),[node](const Entry& e){return e.node==node;}),entries.end());
    if(requested>4) {
        auto at=std::lower_bound(entries.begin(),entries.end(),node,[](const Entry& e,Node* n){
            return reinterpret_cast<uintptr_t>(e.node)<reinterpret_cast<uintptr_t>(n);
        });
        entries.insert(at,{node,requested});
    }
    // Native insertion appends. Splice this node before the first higher group,
    // retaining insertion order inside a layer, with no allocations/ref changes.
    Node* head=list(engine,4).head;
    Node* before=head->next;
    while(before!=head && (before==node || layer(s,before)<=requested)) before=before->next;
    if(before!=head && before!=node) {
        node->prev->next=node->next; node->next->prev=node->prev;
        node->prev=before->prev; node->next=before;
        before->prev->next=node; before->prev=node;
    }
}
static bool __fastcall createHook(void* receiver,void*,void* message) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    auto fields=static_cast<DWORD*>(message);
    if(!static_cast<BYTE*>(message)[0x14]) return originalCreate(receiver,message);
    void* engine=static_cast<void**>(receiver)[1];
    const int requested=validLayer(static_cast<int>(fields[4]));
    if(!prepare(engine,requested)) return true;
    DWORD copy[7]; memcpy(copy,message,sizeof(copy)); copy[4]=physical(requested);
    const unsigned count=list(engine,physical(requested)).count;
    bool result=originalCreate(receiver,copy);
    if(requested>=4 && list(engine,4).count==count+1) assign(engine,list(engine,4).head->prev,requested);
    return result;
}
struct Ref {
    void* value=nullptr;
    ~Ref() { if(value) reinterpret_cast<Unary>((*static_cast<void***>(value))[1])(value); }
};
static void __fastcall moveHook(void* engine,void*,void* name,int requested) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    requested=validLayer(requested);
    if(!prepare(engine,requested)) return;
    Ref object;
    reinterpret_cast<Lookup>(base+A->lookup)(static_cast<void**>(engine)[1],&object.value,name);
    Node* found=nullptr;
    int from=0,best=-1;
    State* s=stateFor(engine);
    for(int i=4;i>=0;i--) {
        Node* head=list(engine,i).head;
        if(head) for(Node* n=head->next;n!=head;n=n->next) if(n->object==object.value) {
            int logical=i==4?layer(s,n):i;
            if(logical>best) {found=n;from=i;best=logical;}
        }
    }
    if(!found) return;
    // Splice the owned native node instead of freeing/reallocating it. This
    // preserves reference counts, including duplicate appearances of an object.
    found->prev->next=found->next; found->next->prev=found->prev;
    --list(engine,from).count;
    List& target=list(engine,physical(requested));
    found->next=target.head; found->prev=target.head->prev;
    target.head->prev->next=found; target.head->prev=found; ++target.count;
    if(requested>=4) assign(engine,found,requested);
    else if(s) {
        auto& e=s->entries;
        e.erase(std::remove_if(e.begin(),e.end(),[found](const Entry& x){return x.node==found;}),e.end());
    }
}
// The native hit tester has a private register ABI (ESI=object, EAX=point).
static bool hit(void* object,const void* point) {
    BYTE result;
    __asm {
        push esi
        mov esi,object
        mov eax,point
        call hitAddress
        mov result,al
        pop esi
    }
    return result!=0;
}
static bool select(Node* n,const void* point,void** out) {
    if(Effects::any())
        if(const Effects::Effect* fx=Effects::forObject(n->object)) if(fx->k==0) return false;   // an invisible object is not clicked
    if(!hit(n->object,point)) return false;
    *out=static_cast<void**>(n->object)[12];
    if(*out) reinterpret_cast<Unary>((*static_cast<void***>(*out))[0])(*out);
    return true;
}
static void** __fastcall hitHook(void* engine,void*,void** out,const void* point) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    Node* head=list(engine,4).head;
    State* s=stateFor(engine);
    // Highest logical layer first; native forward order within each layer.
    if(head) {
        Node* end=head;
        while(end->prev!=head) {
            Node* begin=end->prev;
            int group=layer(s,begin);
            while(begin->prev!=head && layer(s,begin->prev)==group) begin=begin->prev;
            for(Node* n=begin;n!=end;n=n->next) if(select(n,point,out)) return out;
            end=begin;
        }
    }
    for(int i=3;i>0;i--) {
        head=list(engine,i).head;
        if(head) for(Node* n=head->next;n!=head;n=n->next) if(select(n,point,out)) return out;
    }
    *out=nullptr; return out;
}
static bool __fastcall removeHook(void* receiver,void*,void* message) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    bool result=originalRemove(receiver,message);
    prune(static_cast<void**>(receiver)[1]); return result;
}
static void __fastcall clearHook(void* engine,void*) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    states.erase(engine); Effects::forget(engine); originalClear(engine);
}
static void __fastcall releaseHook(void* engine,void*) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    if(reinterpret_cast<DWORD*>(engine)[A->refCountIndex]==1) { states.erase(engine); Effects::forget(engine); }
    originalRelease(engine);
}
static bool install(BYTE* image) {
    std::lock_guard<std::recursive_mutex> lock(mutex);
    Render::restoreLists();
    struct Patch { DWORD slot,target; void* hook; DWORD protection; } patches[_countof(A->slots)];
    for(size_t i=0;i<_countof(A->slots);i++) {
        void* hook=nullptr; DWORD target=0;
        switch(A->slots[i].kind) {
        case KUpdate: hook=reinterpret_cast<void*>(&Render::updateHook); target=A->update; break;
        case KHit: hook=reinterpret_cast<void*>(&hitHook); target=A->hit; break;
        case KClear: hook=reinterpret_cast<void*>(&clearHook); target=A->clear; break;
        case KRelease: hook=reinterpret_cast<void*>(&releaseHook); target=A->release; break;
        case KMove: hook=reinterpret_cast<void*>(&moveHook); target=A->move; break;
        case KRemove: hook=reinterpret_cast<void*>(&removeHook); target=A->remove; break;
        default: hook=reinterpret_cast<void*>(&createHook); target=A->create; break;
        }
        patches[i]={A->slots[i].slot,target,hook,0};
    }
    for(const auto& p:patches) if(*reinterpret_cast<void**>(image+p.slot)!=image+p.target) return false;
    base=image; hitAddress=base+A->hitTest;
    originalCreate=reinterpret_cast<Message>(base+A->create);
    originalRemove=reinterpret_cast<Message>(base+A->remove);
    originalClear=reinterpret_cast<Unary>(base+A->clear);
    originalRelease=reinterpret_cast<Unary>(base+A->release);
    Render::originalUpdate=reinterpret_cast<Render::Update>(base+A->update);
    unsigned changed=0;
    for(;changed<_countof(patches);changed++) {
        auto& p=patches[changed];
        if(!VirtualProtect(image+p.slot,4,PAGE_READWRITE,&p.protection)) break;
    }
    if(changed!=_countof(patches)) {
        while(changed) { auto& p=patches[--changed]; DWORD ignored; VirtualProtect(image+p.slot,4,p.protection,&ignored); }
        return false;
    }
    for(const auto& p:patches) InterlockedExchangePointer(reinterpret_cast<void* volatile*>(image+p.slot),p.hook);
    for(unsigned i=_countof(patches);i>0;) { auto& p=patches[--i]; DWORD ignored; VirtualProtect(image+p.slot,4,p.protection,&ignored); }
    return true;
}
}
// ---- object effects for scripts (C ABI; ScriptEnginemod.dll calls these) --------------
// values: alpha, multiply r g b a, add r g b (all 0..1; multiply up to 4); blend: a mode
// name from BlendModes.h ("normal", "multiply", "screen", ...). 1 = set, 0 = refused,
// -1 = the drawing path is unavailable (Layers99 or WindowAlphaFix not active).
extern "C" __declspec(dllexport) int __cdecl Layers99EffectSet(const wchar_t* name,const float* values,const char* blend) {
    using namespace Layers99;
    if(!name||!values)return 0;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(!Render::ready)return -1;
    Effects::Effect fx;
    fx.alpha=values[0];
    for(int i=0;i<4;++i)fx.mul[i]=values[1+i];
    for(int i=0;i<3;++i)fx.add[i]=values[5+i];
    for(int i=0;i<8;++i)if(!(values[i]==values[i]))return 0;                   // NaN
    if(blend&&*blend&&!LayerBlend::parse(blend,fx.blend))return 0;
    int result=0;
    try { result=Effects::set(name,fx)?1:0; } catch(...) { result=0; }
    static unsigned reports;
    if(reports<20) {
        ++reports;
        char line[220];std::string n;for(const wchar_t* c=name;*c&&n.size()<100;++c)n+=*c<128?char(*c):'?';
        sprintf_s(line,"EFFECT SET %s: alpha %.2f tint %.2f %.2f %.2f %.2f add %.2f %.2f %.2f blend %s -> %d (effects now %u).",
            n.c_str(),values[0],values[1],values[2],values[3],values[4],values[5],values[6],values[7],blend&&*blend?blend:"normal",result,unsigned(Effects::table.size()));
        log(line);
    }
    return result;
}
// Crop of an object (kinds as in Effects::Crop); kind 0 removes it. The object keeps its other effect values.
extern "C" __declspec(dllexport) int __cdecl Layers99EffectCrop(const wchar_t* name,int kind,float a,float b,float c,float d,int invert) {
    using namespace Layers99;
    if(!name||kind<0||kind>4)return 0;
    for(float v:{a,b,c,d})if(!(v==v))return 0;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(!Render::ready)return -1;
    Effects::Crop crop;crop.kind=kind;crop.p[0]=a;crop.p[1]=b;crop.p[2]=c;crop.p[3]=d;crop.invert=invert!=0;
    for(auto& e:Effects::table)if(e.name==name) { e.fx.crop=crop;e.fx.prepare();return 1; }
    if(!kind)return 1;
    Effects::Effect fx;fx.crop=crop;
    try { return Effects::set(name,fx)?1:0; } catch(...) { return 0; }
}
extern "C" __declspec(dllexport) int __cdecl Layers99EffectClear(const wchar_t* name) {
    using namespace Layers99;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    return Effects::clear(name)?1:0;
}
extern "C" __declspec(dllexport) unsigned __cdecl Layers99EffectVersion() { return Layers99::Render::ready?1u:0u; }
// Transparency for whatever is painted until it is set back to 1 (the script engine wraps
// one menu page's render with it). Pictures go through the same painters as the scene;
// text and filled shapes are not painters and stay opaque.
extern "C" __declspec(dllexport) int __cdecl Layers99PaintAlpha(float alpha) {
    using namespace Layers99;
    if(!Render::ready)return -1;
    static thread_local Effects::Effect page;
    if(!(alpha<1.0f)) { Effects::current=nullptr; return 1; }
    page=Effects::Effect{};page.alpha=alpha<0.0f?0.0f:alpha;page.prepare();
    Effects::current=&page;Effects::currentObject=nullptr;
    return 1;
}
// Nested paint effects for the menu: a page's alpha, inside it a button's glow. Push
// multiplies the alpha and adds the brightening to what is already active; pop goes back.
namespace Layers99 { namespace PaintStack {
struct Level { float alpha,add; Effects::Crop crop; LayerXf::Xf xf; bool hasXf=false; };
static thread_local Level levels[8];
static thread_local int depth;
static thread_local Effects::Effect fx[8];
static void apply() {
    if(!depth) { Effects::current=nullptr; return; }
    const Level& top=levels[depth-1];
    Effects::Effect& e=fx[depth-1];
    e=Effects::Effect{}; e.alpha=top.alpha; e.add[0]=e.add[1]=e.add[2]=top.add; e.crop=top.crop;
    for(int i=depth;i-->0;)if(levels[i].hasXf&&e.xf.count<LayerXf::maxChain)e.xf.xf[e.xf.count++]=levels[i].xf;   // inner first
    e.prepare();
    Effects::current=e.identity?nullptr:&e; Effects::currentObject=nullptr;
}
}}
extern "C" __declspec(dllexport) int __cdecl Layers99PaintPush(float alpha,float add) {
    using namespace Layers99;
    if(!Render::ready)return -1;
    if(PaintStack::depth>=8)return 0;
    float a=alpha<0.0f?0.0f:alpha>1.0f?1.0f:alpha, b=add<0.0f?0.0f:add>1.0f?1.0f:add;
    if(PaintStack::depth) { a*=PaintStack::levels[PaintStack::depth-1].alpha; b=std::min(1.0f,b+PaintStack::levels[PaintStack::depth-1].add); }
    PaintStack::levels[PaintStack::depth++]={a,b,Effects::Crop{},LayerXf::Xf{},false};
    PaintStack::apply();
    return 1;
}
// Crop for what is painted at the top paint level (set right after Push, ends with its Pop):
// kinds and values as in Effects::Crop. 1 = set, 0 = refused, -1 = no drawing path.
extern "C" __declspec(dllexport) int __cdecl Layers99PaintCrop(int kind,float a,float b,float c,float d,int invert) {
    using namespace Layers99;
    if(!Render::ready)return -1;
    if(!PaintStack::depth||kind<0||kind>4)return 0;
    for(float v:{a,b,c,d})if(!(v==v))return 0;
    Effects::Crop& crop=PaintStack::levels[PaintStack::depth-1].crop;
    crop.kind=kind;crop.p[0]=a;crop.p[1]=b;crop.p[2]=c;crop.p[3]=d;crop.invert=invert!=0;
    PaintStack::apply();
    return 1;
}
// Flip / scale / rotation of what is painted at the top paint level: values = scale x, scale y (> 0),
// rotation (degrees, clockwise), flip x, flip y (0/1), pivot x, pivot y (screen pixels), pivot given (0/1).
// Without a pivot every picture turns about its own centre. 1 = set, 0 = refused, -1 = no drawing path.
static bool readXf(const float* v,LayerXf::Xf& t) {
    for(int i=0;i<8;++i)if(!(v[i]==v[i]))return false;
    if(!(v[0]>0.0f)||!(v[1]>0.0f)||v[0]>64.0f||v[1]>64.0f)return false;
    t.sx=v[0];t.sy=v[1];t.rot=v[2];t.flipX=v[3]!=0.0f;t.flipY=v[4]!=0.0f;t.px=v[5];t.py=v[6];t.pivot=v[7]!=0.0f;
    return true;
}
extern "C" __declspec(dllexport) int __cdecl Layers99PaintTransform(const float* v) {
    using namespace Layers99;
    if(!Render::ready)return -1;
    if(!v||!PaintStack::depth)return 0;
    LayerXf::Xf t;
    if(!readXf(v,t))return 0;
    PaintStack::Level& level=PaintStack::levels[PaintStack::depth-1];
    level.xf=t;level.hasXf=!t.identity();
    PaintStack::apply();
    return 1;
}
// The same for a named object of the level; scale 1, no rotation and no flip removes it.
extern "C" __declspec(dllexport) int __cdecl Layers99EffectTransform(const wchar_t* name,const float* v) {
    using namespace Layers99;
    if(!name||!v)return 0;
    LayerXf::Xf t;
    if(!readXf(v,t))return 0;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(!Render::ready)return -1;
    for(auto& e:Effects::table)if(e.name==name) {
        e.fx.xf.count=t.identity()?0:1;if(e.fx.xf.count)e.fx.xf.xf[0]=t;
        e.fx.prepare();return 1;
    }
    if(t.identity())return 1;
    Effects::Effect fx;fx.xf.xf[0]=t;fx.xf.count=1;
    try { return Effects::set(name,fx)?1:0; } catch(...) { return 0; }
}
extern "C" __declspec(dllexport) int __cdecl Layers99PaintPop() {
    using namespace Layers99;
    if(PaintStack::depth>0)--PaintStack::depth;
    PaintStack::apply();
    return 1;
}
// Camera for scripts: hold the scene's scroll offset (screen = world + offset, so the
// offset is minus the world point at the top-left of the view) or let the game have it.
extern "C" __declspec(dllexport) int __cdecl Layers99CameraHold(void* scene,int offsetX,int offsetY,int hold) {
    using namespace Layers99;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(!Render::ready)return -1;
    Camera::scene=scene;Camera::held=hold!=0&&scene;Camera::x=offsetX;Camera::y=offsetY;
    return 1;
}
extern "C" __declspec(dllexport) int __cdecl Layers99CameraShake(void* scene,int pixels,int milliseconds) {
    using namespace Layers99;
    std::lock_guard<std::recursive_mutex> lock(mutex);
    if(!Render::ready)return -1;
    Camera::scene=scene;
    Camera::shake=pixels<0?0:pixels>64?64:pixels;
    Camera::shakeStart=GetTickCount();Camera::shakeLength=milliseconds<1?1:static_cast<DWORD>(milliseconds);
    return 1;
}
#ifndef LAYERS99_TEST
extern "C" __declspec(dllexport) void __cdecl ModInit() {
    using namespace Layers99;
    if(InterlockedCompareExchange(&started,1,0)) return;
    HMODULE pinned;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
        reinterpret_cast<LPCWSTR>(&ModInit),&pinned)) return;
    // This game's normal import table already loads GFXEngine.dll. ModInit runs
    // on ModLoader's worker, outside DllMain: finish all work before returning.
    HMODULE gfx=GetModuleHandleW(L"GFXEngine.dll");
    const HostGuard::Build build=HostGuard::engineAny(gfx);
    if(build==HostGuard::Build::None) { log("REFUSED: GFXEngine.dll is absent or unsupported."); return; }
    A=build==HostGuard::Build::B84?&addr84:&addr78;
    LevelLayers::begin();
    if(!install(reinterpret_cast<BYTE*>(gfx))) {
        log("REFUSED: engine hook pointers differ from the supported build.");return;
    }
    log("ACTIVE: logical XML layers 0..99; native sprite ownership preserved.");
    HMODULE loader=GetModuleHandleW(L"Loader.dll");
    const bool supported=HostGuard::exeBuild(HostGuard::path(nullptr))==build&&HostGuard::loaderMatches(loader,build);
    // Install eagerly: a Normal first level must not prevent another level
    // from enabling blending later. enabled only selects the drawing path.
    Render::ready=supported&&Render::install(reinterpret_cast<BYTE*>(GetModuleHandleW(nullptr)))
        &&LevelLayers::install(reinterpret_cast<BYTE*>(loader));
    log(Render::ready?"ACTIVE: per-level modloader.bnd/<level>/99Layer.xml; reload on level load."
        :"BLEND DISABLED: unsupported painter or level-loader hooks; layer count extension remains available.");
}
BOOL WINAPI DllMain(HINSTANCE h,DWORD reason,LPVOID) {
    if(reason==DLL_PROCESS_ATTACH) DisableThreadLibraryCalls(h);
    return TRUE;
}
#endif

