#define LAYERS99_TEST
#include "Layers99.cpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <unordered_map>

using namespace Layers99;
static bool (*volatile fixtureInstallReference)(BYTE*)=&Layers99::install;
static int checks;
static void check(bool value,const char* message) {
    ++checks; if(!value) { std::cerr<<"FAIL: "<<message<<"\n"; std::exit(1); }
}

struct Surface {
    void** vtable;
    int refs=1,format;
    Render::Size size;
    int pitch;
    std::vector<BYTE> bytes;
    int locks=0,unlocks=0;
    Surface(Render::Size s,int f,int p):vtable(surfaceTable()),format(f),size(s),pitch(p),bytes(size_t(p)*s.height,0xcd) {}
    static void** surfaceTable();
    uint32_t pixel(int x,int y) const { return *reinterpret_cast<const uint32_t*>(bytes.data()+y*pitch+x*4); }
    void pixel(int x,int y,uint32_t value) { *reinterpret_cast<uint32_t*>(bytes.data()+y*pitch+x*4)=value; }
};
static ULONG __fastcall addRef(void* p,void*) { return ++static_cast<Surface*>(p)->refs; }
static ULONG __fastcall releaseRef(void* p,void*) { return --static_cast<Surface*>(p)->refs; }
static Render::Size* __fastcall getSize(void* p,void*,Render::Size* out) { *out=static_cast<Surface*>(p)->size; return out; }
static int __fastcall getFormat(void* p,void*) { return static_cast<Surface*>(p)->format; }
static void __fastcall lockSurface(void* p,void*,Render::Bits* out) { auto s=static_cast<Surface*>(p); ++s->locks; *out={s->bytes.data(),s->pitch}; }
static void __fastcall unlockSurface(void* p,void*) { ++static_cast<Surface*>(p)->unlocks; }
void** Surface::surfaceTable() {
    static void* table[8]={reinterpret_cast<void*>(&addRef),reinterpret_cast<void*>(&releaseRef),nullptr,nullptr,
        reinterpret_cast<void*>(&getSize),reinterpret_cast<void*>(&getFormat),reinterpret_cast<void*>(&lockSurface),reinterpret_cast<void*>(&unlockSurface)};
    return table;
}
static int sourceAlphaMode=1;
static int __cdecl sourceMode(void*) { return sourceAlphaMode; }
struct Painter { void** vtable; int* context; void* source; void* spare; int position[8]{}; };
static void initPainter(Painter& p,Surface& s,int x=0,int y=0) {
    static void* table[10]{}; p={}; p.vtable=table; p.context=p.position; p.source=&s; p.position[6]=x; p.position[7]=y;
}
static void setPixel(Surface& s,uint32_t value) { s.pixel(0,0,value); }
static void testCaptureModesAndPixels() {
    Render::sourceMode=&sourceMode;
    const uint32_t background=0xff396381,group=0xb0884b97;
    Surface a({1,1},1,8),b({1,1},1,8),target({1,1},3,8);
    setPixel(a,0x80e08040); setPixel(b,0x604020e0);
    Painter pa{},pb{}; initPainter(pa,a); initPainter(pb,b);
    Render::Rect one{0,0,1,1};
    for(unsigned mode=0;mode<LayerBlend::mode_count;mode++) {
        target.pixel(0,0,background);
        Render::settings[42]={static_cast<LayerBlend::Mode>(mode),0.6f};
        Render::capture.begin(42);
        check(Render::capture.draw(&pa,&one,&target),"32-bit first sprite captured");
        check(Render::capture.draw(&pb,&one,&target),"32-bit overlap captured");
        check(Render::capture.pixels[0]==0xb05e3468,"overlap accumulates once into premultiplied layer buffer");
        Render::capture.finish();
        auto expected=LayerBlend::composite(background,group,static_cast<LayerBlend::Mode>(mode),0.6f,0,0,42);
        check(target.pixel(0,0)==expected,"mode vector blends completed layer once");
        check(target.refs==1 && target.locks==target.unlocks,"target reference and lock balance");
        check(target.bytes[4]==0xcd,"padded target pitch remains untouched");
    }
    Surface premul({1,1},1,8),opaque({1,1},3,8),out({1,1},3,8);
    setPixel(premul,0x80402010); setPixel(opaque,0x00112233); out.pixel(0,0,background);
    Painter pp{},po{}; initPainter(pp,premul); initPainter(po,opaque); sourceAlphaMode=2;
    Render::settings[3]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(3);
    check(Render::capture.draw(&pp,&one,&out),"premultiplied format-1 source accepted");
    Render::capture.finish();
    check(out.pixel(0,0)==LayerBlend::composite(background,0x80804020,LayerBlend::Mode::Multiply,0.5f,0,0,3),"premultiplied source unpremultiplied once");
    out.pixel(0,0,background); Render::settings[3]={LayerBlend::Mode::Normal,0.5f}; Render::capture.begin(3);
    check(Render::capture.draw(&po,&one,&out),"format-3 source accepted"); Render::capture.finish();
    check(out.pixel(0,0)==LayerBlend::composite(background,0xff112233,LayerBlend::Mode::Normal,0.5f,0,0,3),"format-3 source is treated as opaque");

    Surface clipped({2,1},1,12),clipOut({3,2},3,16); clipped.pixel(0,0,0xffaabbcc); clipped.pixel(1,0,0xff204060);
    for(int y=0;y<2;y++) for(int x=0;x<3;x++) clipOut.pixel(x,y,background);
    Painter pc{}; initPainter(pc,clipped,-1,1); Render::settings[9]={LayerBlend::Mode::Multiply,0.4f}; Render::capture.begin(9);
    Render::Rect clip{0,0,3,2}; check(Render::capture.draw(&pc,&clip,&clipOut),"negative-position source clipped"); Render::capture.finish();
    check(clipOut.pixel(0,1)==LayerBlend::composite(background,0xff204060,LayerBlend::Mode::Multiply,0.4f,0,1,9),"negative position maps visible source pixel correctly");
    check(clipOut.pixel(1,1)==background && clipOut.pixel(0,0)==background && clipOut.bytes[12]==0xcd,"clipped pixels and padded rows preserved");

    Surface tinySurface({1,1},1,4),hugeTarget({8193,1},3,8193*4); Painter ph{}; initPainter(ph,tinySurface);
    Render::settings[0]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(0);
    Render::Rect hugeClip{0,0,8193,1};
    check(!Render::capture.draw(&ph,&hugeClip,&hugeTarget),"8193-pixel destination limit rejects capture");
    Surface badDestination({2,1},3,4); Painter pbp{}; initPainter(pbp,tinySurface); Render::capture.begin(0);
    Render::Rect wide{0,0,2,1}; check(!Render::capture.draw(&pbp,&wide,&badDestination),"undersized destination pitch falls back");
    check(!Render::capture.active && !Render::capture.target && hugeTarget.refs==1 && badDestination.refs==1,"failed capture releases target and disables blending");
}

struct TestObject { int id,logical; Painter* paint=nullptr; Render::Rect clip{0,0,1,1}; Node node{}; };
struct Engine { alignas(16) BYTE bytes[0x240]{}; Node sentinels[5]{}; };
struct Context { void** table; };
static int beginCalls,endCalls,objectCalls;
static std::vector<int> drawn;
static Engine* activeEngine;
static bool reenterOnDraw;
static bool serviceOnDraw;
static void __fastcall contextBegin(void*,void*,void*) { ++beginCalls; }
static void __fastcall contextEnd(void*,void*) { ++endCalls; }
static void __fastcall objectDraw(void*,void*,void* object,void*,void* output,char) {
    auto o=static_cast<TestObject*>(object); ++objectCalls; drawn.push_back(o->id);
    if(o->paint) {
        Render::capture.draw(o->paint,&o->clip,output);
        if(serviceOnDraw) {
            serviceOnDraw=false;
            auto& f=*Render::frame; auto savedTarget=Render::capture.target;
            const auto priorCalls=objectCalls;
            Render::method<Render::Begin>(f.context,11)(f.context,nullptr);
            check(objectCalls==priorCalls && Render::capture.active && Render::capture.target==savedTarget,
                "same-target text clip begin preserves capture without recursively rendering layers");
            Render::method<Unary>(f.context,12)(f.context);
            check(Render::capture.active && Render::capture.target==savedTarget,
                "same-target text clip end preserves parent capture and buffer");
        }
        if(reenterOnDraw) { reenterOnDraw=false; Render::updateHook(activeEngine->bytes,nullptr,nullptr,0,1,nullptr); }
    }
}
static void initEngine(Engine& e,Context& c,Surface& target,void** table) {
    memset(e.bytes,0,sizeof(e.bytes)); c.table=table; static_cast<void**>(static_cast<void*>(e.bytes))[2]=&c;
    static_cast<void**>(static_cast<void*>(e.bytes))[0x18]=&target;
    for(int i=0;i<5;i++) { Node* h=&e.sentinels[i]; h->next=h->prev=h; list(e.bytes,i)={0,h,0}; }
    static BYTE treeA[24],treeB[24]; *reinterpret_cast<void**>(treeA)=treeA; *reinterpret_cast<void**>(treeB)=treeB;
    *reinterpret_cast<void**>(e.bytes+0xb4)=treeA; *reinterpret_cast<void**>(e.bytes+0xc0)=treeB;
}
static void insert(Engine& e,int bucket,TestObject& o) {
    Node* h=list(e.bytes,bucket).head; o.node.object=&o; o.node.prev=h->prev; o.node.next=h;
    h->prev->next=&o.node; h->prev=&o.node; ++list(e.bytes,bucket).count;
    if(bucket==4) states[e.bytes].entries.push_back({&o.node,o.logical});
}
static void sortEntries(void* engine) { auto& v=states[engine].entries; std::sort(v.begin(),v.end(),[](const Entry&a,const Entry&b){return reinterpret_cast<uintptr_t>(a.node)<reinterpret_cast<uintptr_t>(b.node);}); }
static void testManualBeginAndRestore() {
    sourceAlphaMode=1;
    Surface a({1,1},1,8),b({1,1},1,8),target({1,1},3,8); setPixel(a,0x80e08040); setPixel(b,0x604020e0); target.pixel(0,0,0xff396381);
    Painter pa{},pb{}; initPainter(pa,a); initPainter(pb,b); TestObject o0{0,0},o2a{2,2,&pa},o2b{3,2,&pb},o7{7,7},o99{99,99};
    Engine e; void* baseTable[29]{}; baseTable[11]=reinterpret_cast<void*>(&contextBegin); baseTable[12]=reinterpret_cast<void*>(&contextEnd);
    Context c{}; initEngine(e,c,target,baseTable); insert(e,0,o0); insert(e,2,o2a); insert(e,2,o2b); insert(e,4,o7); insert(e,4,o99); sortEntries(e.bytes);
    Render::settings[2]={LayerBlend::Mode::Multiply,0.6f}; Render::drawObject=reinterpret_cast<Render::ObjectDraw>(&objectDraw);
    Render::Frame f{}; f.engine=e.bytes; f.context=&c; f.originalTable=baseTable; f.animate=1; Render::frame=&f; c.table=f.table;
    drawn.clear(); beginCalls=endCalls=objectCalls=0;
    Render::beginHook(&c,nullptr,nullptr);
    check(drawn.empty() && !f.hidden,"non-frame begin does not render engine layers");
    Render::endHook(&c,nullptr);
    Render::renderLayers(f);
    check((drawn==std::vector<int>{0,2,3,7,99}),"beginHook renders physical and logical layer order once");
    check(list(e.bytes,0).head==nullptr && list(e.bytes,2).head==nullptr && list(e.bytes,4).head==nullptr,"beginHook hides heads from native loop");
    Render::restoreLists();
    check(list(e.bytes,0).head==&e.sentinels[0] && list(e.bytes,4).head==&e.sentinels[4],"mutation restore returns exact saved heads");
    Render::endHook(&c,nullptr);
    check(beginCalls==1 && endCalls==2 && target.refs==1,"begin/end callbacks and capture target balance");
    check(target.pixel(0,0)==LayerBlend::composite(0xff396381,0xb0884b97,LayerBlend::Mode::Multiply,0.6f,0,0,2),"same-layer overlaps receive opacity once");
    Render::frame=nullptr; states.erase(e.bytes);
}

static DWORD tAssert,tGetTarget,tRegion,tRect,tFrame;
static void selectBuild(const wchar_t* gfxPath) {
    auto bytes=HostGuard::read(gfxPath); check(!bytes.empty(),"read GFXEngine for build selection");
    auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data()); auto nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    if(nt->OptionalHeader.SizeOfImage==0xe9000) { A=&addr84; tAssert=0x22c40; tGetTarget=0x241a0; tRegion=0x19ac0; tRect=0x1ae20; tFrame=0x25060; }
    else { A=&addr78; tAssert=0x60410; tGetTarget=0x61910; tRegion=0x20040; tRect=0x213d0; tFrame=0x25160; }
}
static BYTE* mapPe(const wchar_t* path) {
    auto bytes=HostGuard::read(path); check(!bytes.empty(),"read fixture PE");
    auto dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes.data()); auto nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes.data()+dos->e_lfanew);
    check(dos->e_magic==IMAGE_DOS_SIGNATURE && nt->Signature==IMAGE_NT_SIGNATURE && nt->FileHeader.Machine==IMAGE_FILE_MACHINE_I386,"fixture is x86 PE");
    BYTE* image=static_cast<BYTE*>(VirtualAlloc(nullptr,nt->OptionalHeader.SizeOfImage,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE)); check(image!=nullptr,"private PE mapping");
    memcpy(image,bytes.data(),nt->OptionalHeader.SizeOfHeaders); auto sections=IMAGE_FIRST_SECTION(nt);
    for(unsigned i=0;i<nt->FileHeader.NumberOfSections;i++) memcpy(image+sections[i].VirtualAddress,bytes.data()+sections[i].PointerToRawData,sections[i].SizeOfRawData);
    auto reloc=nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_BASERELOC];
    if(!reloc.VirtualAddress && nt->OptionalHeader.ImageBase==0x400000 && wcsstr(path,L"game.exe"))
        reloc={0x1e6000,0x1c2b0};
    DWORD delta=static_cast<DWORD>(reinterpret_cast<uintptr_t>(image)-nt->OptionalHeader.ImageBase);
    for(DWORD offset=0;reloc.VirtualAddress && offset<reloc.Size;) { auto block=reinterpret_cast<IMAGE_BASE_RELOCATION*>(image+reloc.VirtualAddress+offset); if(!block->SizeOfBlock) break;
        auto entries=reinterpret_cast<WORD*>(block+1); DWORD n=(block->SizeOfBlock-sizeof(*block))/2;
        for(DWORD j=0;j<n;j++) if((entries[j]>>12)==IMAGE_REL_BASED_HIGHLOW) *reinterpret_cast<DWORD*>(image+block->VirtualAddress+(entries[j]&4095))+=delta;
        offset+=block->SizeOfBlock;
    }
    return image;
}
static void jump(BYTE* at,void* target) { at[0]=0xe9; int32_t d=static_cast<int32_t>(reinterpret_cast<BYTE*>(target)-at-5); memcpy(at+1,&d,4); }
static BYTE* gfxImage; static int nativeDraws;
static void __fastcall nativeObjectDraw(void*,void*,void* object,void*,void* output,char animate) {
    ++nativeDraws; objectDraw(nullptr,nullptr,object,nullptr,output,animate);
}
static void callNativeFrame(void* engine,void* viewport,char animate) {
    void* entry=gfxImage+tFrame;
    __asm {
        push esi
        push edi
        mov esi,viewport
        mov ecx,esi
        movzx eax,animate
        push eax
        mov edi,engine
        call entry
        pop edi
        pop esi
    }
}
static BYTE* gameImage; static int updateDepth,nestedChecks,tableCloneChecks;
static void __fastcall fixtureUpdate(void* engine,void*,void*,DWORD,char animate,void*) {
    ++updateDepth; auto context=reinterpret_cast<Context*>(static_cast<void**>(engine)[2]);
    if(updateDepth==1) {
        auto clone=context->table; auto original=Render::frame->originalTable;
        check(clone!=original && clone[-1]==original[-1] && clone[11]==reinterpret_cast<void*>(&Render::beginHook) && clone[12]==reinterpret_cast<void*>(&Render::endHook),"updateHook clones native RTTI and context callbacks");
        for(int i=0;i<29;i++) if(i!=11 && i!=12) check(clone[i]==original[i],"updateHook preserves context table metadata");
        ++tableCloneChecks;
        const int priorDraws=nativeDraws;
        auto firstHead=list(engine,4).head;
        Render::method<Render::Begin>(context,11)(context,reinterpret_cast<void*>(0x87654321));
        check(nativeDraws==priorDraws && !Render::frame->hidden && list(engine,4).head==firstHead,
            "loading-message context begin preserves layer lists and does not draw incomplete objects");
        Render::method<Unary>(context,12)(context);
        check(nativeDraws==priorDraws && !Render::capture.active,"loading-message context end keeps capture disabled");
        callNativeFrame(engine,reinterpret_cast<void*>(0x12345678),animate);
    } else {
        ++nestedChecks;
        check(context->table==reinterpret_cast<void**>(gameImage+A->gameTableA),"nested update sees original context table");
        check(!Render::capture.active && !Render::capture.target,"nested update enters after capture flushed");
        check(list(engine,0).head!=nullptr,"nested update sees restored native lists");
        if(updateDepth==2) Render::updateHook(engine,nullptr,nullptr,0,animate,nullptr);
        check(context->table==reinterpret_cast<void**>(gameImage+A->gameTableA),"nested return restores exact previous table");
    }
    --updateDepth;
}
static void testNativeFrameAndNestedUpdate(const wchar_t* gamePath,const wchar_t* gfxPath) {
    gameImage=mapPe(gamePath); gfxImage=mapPe(gfxPath);
    check(*reinterpret_cast<void**>(gameImage+A->gameTableA+11*4)==gameImage+A->beginFn && *reinterpret_cast<void**>(gameImage+A->gameTableA+12*4)==gameImage+A->endFn,"actual game DirectDraw table matches verified callbacks");
    check(*reinterpret_cast<void**>(gameImage+A->gameTableB+11*4)==gameImage+A->beginFn && *reinterpret_cast<void**>(gameImage+A->gameTableB+12*4)==gameImage+A->endFn,"second actual game context table matches verified callbacks");
    jump(gameImage+A->beginFn,reinterpret_cast<void*>(&contextBegin)); jump(gameImage+A->endFn,reinterpret_cast<void*>(&contextEnd));
    jump(gfxImage+A->drawObject,reinterpret_cast<void*>(&nativeObjectDraw));
    base=gfxImage;
    Render::game=gameImage; Render::sourceMode=&sourceMode; Render::enabled=true; Render::originalUpdate=reinterpret_cast<Render::Update>(&fixtureUpdate);
    Render::drawObject=reinterpret_cast<Render::ObjectDraw>(gfxImage+A->drawObject);
    Surface src({1,1},1,8),target({1,1},3,8); setPixel(src,0x80e08040); target.pixel(0,0,0xff396381);
    Painter p{}; initPainter(p,src); TestObject obj{8,8,&p}; Engine e; Context c{}; initEngine(e,c,target,reinterpret_cast<void**>(gameImage+A->gameTableA)); insert(e,4,obj); sortEntries(e.bytes); activeEngine=&e;
    Render::settings[8]={LayerBlend::Mode::Multiply,0.5f}; reenterOnDraw=true; serviceOnDraw=true; nativeDraws=0; beginCalls=endCalls=0; nestedChecks=0; tableCloneChecks=0;
    Render::updateHook(e.bytes,nullptr,nullptr,0,1,nullptr);
    check(tableCloneChecks==1 && nestedChecks==2,"native context clone and three-level update recursion execute");
    check(c.table==reinterpret_cast<void**>(gameImage+A->gameTableA),"outer update restores original table");
    check(list(e.bytes,4).head==&e.sentinels[4] && beginCalls==3 && endCalls==3,"native frame hides buckets then restores them at end");
    check(nativeDraws==1,"native GFX frame skips lists already rendered by beginHook");
    check(target.refs==1 && !Render::capture.active && Render::frame==nullptr,"reentrant capture and frame state fully released");
    states.erase(e.bytes); VirtualFree(gameImage,0,MEM_RELEASE); VirtualFree(gfxImage,0,MEM_RELEASE); gameImage=gfxImage=base=nullptr;
}

struct NativeClipAttempt { void** vtable; Render::Rect rect; int refs=1,kind=1; };
struct NativeRegionAttempt { void** vtable; int refs=1; };
static int attemptClipRefs,attemptTargetCalls,attemptRegionCalls,attemptHardwareCalls,attemptStage;
static Surface* attemptTarget;
static NativeRegionAttempt* attemptRegion;
static void* attemptExpectedPainter;
static ULONG __fastcall attemptClipAddRef(void* p,void*) { ++attemptClipRefs; return ++static_cast<NativeClipAttempt*>(p)->refs; }
static ULONG __fastcall attemptClipRelease(void* p,void*) { --attemptClipRefs; return --static_cast<NativeClipAttempt*>(p)->refs; }
static int __fastcall attemptClipType(void* p,void*) { attemptStage=2; return static_cast<NativeClipAttempt*>(p)->kind; }
static void __fastcall attemptGetClip(void* p,void*,void** out) {
    attemptStage=1; auto clip=static_cast<void**>(p)[5]; *out=clip;
    Render::method<ULONG (__thiscall*)(void*)>(clip,0)(clip);
}
// ABI under test: thiscall(context, out), implemented by fastcall(context, edx, out).
static void* __fastcall attemptGetTarget(void*,void*,void** out) {
    attemptStage=3; ++attemptTargetCalls; *out=attemptTarget; attemptStage=4;
    Render::method<ULONG (__thiscall*)(void*)>(attemptTarget,0)(attemptTarget);
    attemptStage=5; return out;
}
static ULONG __fastcall attemptRegionAddRef(void* p,void*) { return ++static_cast<NativeRegionAttempt*>(p)->refs; }
static ULONG __fastcall attemptRegionRelease(void* p,void*) { return --static_cast<NativeRegionAttempt*>(p)->refs; }
static void* __fastcall attemptGetRegion(void*,void*,void** out) {
    ++attemptRegionCalls; *out=attemptRegion;
    Render::method<ULONG (__thiscall*)(void*)>(attemptRegion,0)(attemptRegion);
    return out;
}
static Render::Rect* __fastcall attemptGetRect(void* p,void*,Render::Rect* out) {
    *out=static_cast<NativeClipAttempt*>(p)->rect; return out;
}
static Render::Rect* hardwareRect;
static void* hardwareRegionWrapper;
static void* hardwareTargetWrapper;
static void __fastcall attemptHardwareDraw(void* p,void*,const Render::Rect* rect,void* region,void* target) {
    ++attemptHardwareCalls; check(p==attemptExpectedPainter,"native hardware fallback receiver is original painter");
    check(rect && rect->left==0 && rect->top==0 && rect->right==1 && rect->bottom==1,"native hardware fallback receives clipped rectangle");
    check(region==attemptRegion,"native hardware fallback receives original region surface");
    check(target==attemptTarget,"native hardware fallback receives original target surface");
    hardwareRect=const_cast<Render::Rect*>(rect); hardwareRegionWrapper=region; hardwareTargetWrapper=target;
}
static void __cdecl attemptAssert(int,const char*) {}
static int dumpExc(EXCEPTION_POINTERS* e){ auto a=reinterpret_cast<BYTE*>(e->ExceptionRecord->ExceptionAddress); std::cerr<<"EXC "<<std::hex<<e->ExceptionRecord->ExceptionCode<<" at "<<(void*)a<<" game+"<<(void*)(a-gameImage)<<" gfx+"<<(void*)(a-gfxImage)<<" eax="<<e->ContextRecord->Eax<<" ecx="<<e->ContextRecord->Ecx<<" edx="<<e->ContextRecord->Edx<<" esi="<<e->ContextRecord->Esi<<" edi="<<e->ContextRecord->Edi<<" ret="<<*reinterpret_cast<void**>(e->ContextRecord->Esp)<<" ret2="<<reinterpret_cast<void**>(e->ContextRecord->Esp)[1]<<" ret3="<<reinterpret_cast<void**>(e->ContextRecord->Esp)[2]<<" game="<<(void*)gameImage<<" exe="<<(void*)GetModuleHandleW(nullptr)<<std::dec<<std::endl; return EXCEPTION_EXECUTE_HANDLER; }
static LONG CALLBACK vehHandler(EXCEPTION_POINTERS* e){ if(e->ExceptionRecord->ExceptionCode==0xC0000005){dumpExc(e);} return EXCEPTION_CONTINUE_SEARCH; }
static void tryPaint(void* p){ AddVectoredExceptionHandler(1,vehHandler); Render::paintHook(p,nullptr); }

static void __fastcall attemptUnusedDraw(void*,void*,const Render::Rect*,void*) {}
static void testNativePainterProxy(const wchar_t* gamePath) {
    gameImage=mapPe(gamePath); jump(gameImage+tGetTarget,reinterpret_cast<void*>(&attemptGetTarget));
    jump(gameImage+tAssert,reinterpret_cast<void*>(&attemptAssert));
    std::cerr<<"p1"<<std::endl; auto slots=Render::painterSlots(gameImage);
    check(slots.size()==A->painterCount,"mapped game contains all clipped painter vtables");
    base=gameImage;
    check(Render::install(gameImage),"native painter hooks install into all vtable slots");
    std::cerr<<"p2"<<std::endl; unsigned hooked=0;
    for(DWORD slot:slots) hooked+=*reinterpret_cast<void**>(gameImage+slot)==reinterpret_cast<void*>(&Render::paintHook);
    check(hooked==A->painterCount && Render::originalPaint==reinterpret_cast<Unary>(gameImage+A->painter),"all vtable slots point to paintHook and preserve original entry");
    static void* clipVtable[3]={reinterpret_cast<void*>(&attemptClipAddRef),reinterpret_cast<void*>(&attemptClipRelease),reinterpret_cast<void*>(&attemptClipType)};
    static void* contextVtable[11]{}; contextVtable[10]=reinterpret_cast<void*>(&attemptGetClip);
    NativeClipAttempt clip{clipVtable,{0,0,1,1},1,1};
    void* context[8]{}; context[0]=contextVtable; context[5]=&clip;
    Surface source({1,1},1,8),target({1,1},3,8); setPixel(source,0x80804020); target.pixel(0,0,0xff396381); attemptTarget=&target;
    static void* painterVtable[10]{}; painterVtable[A->drawSlot]=reinterpret_cast<void*>(&attemptUnusedDraw);
    Painter painter{}; painter.vtable=painterVtable; painter.context=reinterpret_cast<int*>(context); painter.source=&source;
    Render::sourceMode=&sourceMode;
    sourceAlphaMode=1; Render::settings[0]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(0);
    std::cerr<<"p3"<<std::endl; attemptTargetCalls=attemptClipRefs=attemptStage=0; tryPaint(&painter); std::cerr<<"p4"<<std::endl;
    check(attemptTargetCalls==1 && attemptStage==5,"native 786c0 requests and receives target through output-address ABI");
    check(clip.refs==1 && attemptClipRefs==0 && target.refs==2,"native 786c0 balances clip refs and capture retains target once");
    check(Render::capture.target==&target && Render::capture.pixels[0]==0x80402010,"native 786c0 dispatch captures expected premultiplied pixel");
    check(painter.vtable==painterVtable && painterVtable[A->drawSlot]==reinterpret_cast<void*>(&attemptUnusedDraw),"native painter dispatch leaves cached vtable unchanged");
    Render::capture.finish();
    check(target.pixel(0,0)==LayerBlend::composite(0xff396381,0x80804020,LayerBlend::Mode::Multiply,0.5f,0,0,0),"native 786c0 presents completed layer once");
    check(target.refs==1 && source.locks==source.unlocks,"native proxy releases target and balances source locks");

    static void* regionVtable[2]={reinterpret_cast<void*>(&attemptRegionAddRef),reinterpret_cast<void*>(&attemptRegionRelease)};
    NativeRegionAttempt region{regionVtable,1}; attemptRegion=&region; clip.kind=2;
    painterVtable[A->hardwareSlot]=reinterpret_cast<void*>(&attemptHardwareDraw); attemptExpectedPainter=&painter;
    jump(gameImage+tRegion,reinterpret_cast<void*>(&attemptGetRegion));
    jump(gameImage+tRect,reinterpret_cast<void*>(&attemptGetRect));
    target.pixel(0,0,0xff396381); attemptTargetCalls=attemptRegionCalls=attemptHardwareCalls=0;
    hardwareRect=nullptr; hardwareRegionWrapper=hardwareTargetWrapper=nullptr;
    Render::settings[0]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(0);
    Render::paintHook(&painter,nullptr);
    check(attemptTargetCalls==1 && attemptRegionCalls==1 && attemptHardwareCalls==1,"native clip-kind-2 dispatch reaches hardware fallback once");
    check(clip.refs==1 && region.refs==1 && target.refs==1,"native clip-kind-2 balances clip, region and target references");
    check(hardwareRect && hardwareRegionWrapper && hardwareTargetWrapper,"native hardware fallback forwards all three stack arguments");
    check(!Render::capture.active && !Render::capture.target && target.pixel(0,0)==0xff396381,"hardware fallback flushes capture as normal and preserves native target output");
    Render::capture.active=false; Render::game=nullptr; Render::originalPaint=nullptr; base=nullptr;
    VirtualFree(gameImage,0,MEM_RELEASE); gameImage=nullptr;
}

static void* observedPaint;
static void __fastcall observePaint(void* painter,void*) { observedPaint=painter; }
static void* observedProxy;
static bool proxyTableOverridden;
static Surface* proxyOutput;
static Render::Rect proxyClip{0,0,1,1};
static void __fastcall proxyPaint(void* painter,void*) {
    observedProxy=painter; auto proxy=static_cast<Render::PainterProxy*>(painter);
    proxyTableOverridden=proxy->vtable!=*static_cast<void***>(proxy->original)
        && proxy->vtable[A->drawSlot]==reinterpret_cast<void*>(&Render::captureDraw);
    Render::method<Render::Draw>(painter,A->drawSlot)(painter,&proxyClip,proxyOutput);
}
static int nativeFallbackCalls;
static void __fastcall nativeFallback(void* painter,void*,const Render::Rect*,void* output) {
    ++nativeFallbackCalls; auto source=static_cast<Surface*>(static_cast<void**>(painter)[2]);
    static_cast<Surface*>(output)->pixel(0,0,source->pixel(0,0));
}
static void testPainterProxyAndUnsupportedFallback() {
    static void* originalVtable[10]{}; originalVtable[A->drawSlot]=reinterpret_cast<void*>(&nativeFallback);
    Surface source({1,1},1,8),target({1,1},3,8); setPixel(source,0x80804020); target.pixel(0,0,0xff396381);
    Painter painter{}; initPainter(painter,source); painter.vtable=originalVtable; proxyOutput=&target;
    Render::originalPaint=reinterpret_cast<Unary>(&proxyPaint); Render::sourceMode=&sourceMode; sourceAlphaMode=1;
    Render::settings[0]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(0);
    observedProxy=nullptr; proxyTableOverridden=false; Render::paintHook(&painter,nullptr);
    check(observedProxy!=&painter && proxyTableOverridden,"paintHook dispatches through a temporary vtable proxy");
    check(painter.vtable==originalVtable && originalVtable[A->drawSlot]==reinterpret_cast<void*>(&nativeFallback),"paintHook leaves the cached painter vtable unchanged");
    check(Render::capture.pixels[0]==0x80402010 && target.refs==2,"proxy captures premultiplied pixels and retains output once");
    Render::capture.finish();
    check(target.pixel(0,0)==LayerBlend::composite(0xff396381,0x80804020,LayerBlend::Mode::Multiply,0.5f,0,0,0) && target.refs==1,"proxy presents once and releases output reference");

    Surface unsupported({1,1},9,8),fallbackTarget({1,1},3,8); setPixel(unsupported,0xff112233); fallbackTarget.pixel(0,0,0xff396381);
    Painter legacy{}; initPainter(legacy,unsupported); legacy.vtable=originalVtable; proxyOutput=&fallbackTarget;
    Render::settings[0]={LayerBlend::Mode::Multiply,0.5f}; Render::capture.begin(0); nativeFallbackCalls=0;
    Render::paintHook(&legacy,nullptr);
    check(nativeFallbackCalls==1 && !Render::capture.active && !Render::capture.target,"unsupported format falls back through native draw in order");
    check(fallbackTarget.pixel(0,0)==0xff112233 && fallbackTarget.refs==1,"unsupported format fallback preserves native full-opacity output and references");
}
static void testNormalBypass() {
    Render::capture.active=false; Render::capture.target=nullptr; Render::settings[0]={LayerBlend::Mode::Normal,1.0f};
    Render::capture.begin(0); check(!Render::capture.active,"normal full-opacity layer bypasses capture");
    int painter=42; observedPaint=nullptr; Render::originalPaint=reinterpret_cast<Unary>(&observePaint);
    Render::paintHook(&painter,nullptr);
    check(observedPaint==&painter,"normal paint passes original painter without proxy");
}
static void testCrops() {
    using Effects::Crop;
    Crop none; check(none.inside(0,0,10,10),"no crop shows everything");
    Crop rect; rect.kind=1; rect.p[0]=2; rect.p[1]=3; rect.p[2]=4; rect.p[3]=2;
    check(rect.inside(2,3,10,10)&&rect.inside(5,4,10,10)&&!rect.inside(6,4,10,10)&&!rect.inside(2,5,10,10)&&!rect.inside(1,3,10,10),"a rectangle crop keeps its pixels only");
    rect.invert=true; check(!rect.inside(2,3,10,10)&&rect.inside(0,0,10,10),"an inverted rectangle keeps the rest");
    Crop disc; disc.kind=2; disc.p[0]=-1e9f; disc.p[1]=-1e9f; disc.p[2]=0; disc.p[3]=0;
    check(disc.inside(5,5,10,10)&&disc.inside(5,0,10,10)&&!disc.inside(0,0,10,10)&&!disc.inside(9,9,10,10),"a circle crop defaults to the picture's centre and half its short side");
    disc.p[3]=3; check(!disc.inside(5,5,10,10)&&disc.inside(5,1,10,10),"an inner radius leaves a ring");
    Crop level; level.kind=3; level.p[0]=0; level.p[1]=0.4f;
    check(level.inside(0,9,10,10)&&level.inside(0,6,10,10)&&!level.inside(0,5,10,10)&&!level.inside(9,0,10,10),"reveal from the bottom is a rising level");
    level.p[1]=1.0f; check(level.inside(0,0,10,10),"a full level shows everything");
    level.p[1]=0.0f; check(!level.inside(0,9,10,10),"an empty level shows nothing");
    level.p[0]=2; level.p[1]=0.5f; check(level.inside(2,9,10,10)&&!level.inside(5,0,10,10),"reveal from the left");
    Crop hand; hand.kind=4; hand.p[0]=0.25f; hand.p[1]=0; hand.p[2]=1;
    check(hand.inside(8,2,10,10)&&!hand.inside(2,2,10,10)&&!hand.inside(8,8,10,10),"a quarter sweep clockwise from the top shows the top right quadrant");
    hand.p[0]=0.5f; check(hand.inside(8,8,10,10)&&!hand.inside(2,8,10,10),"half a sweep reaches the bottom right");
    hand.p[2]=0; hand.p[0]=0.25f; check(hand.inside(2,2,10,10)&&!hand.inside(8,2,10,10),"a counter-clockwise sweep starts on the left");
    // drawn: a 4x4 sprite with a level crop shows only its lower half
    Render::sourceMode=&sourceMode; sourceAlphaMode=0;
    Surface src({4,4},1,16),target({4,4},3,16);
    for(int y=0;y<4;++y)for(int x=0;x<4;++x){ src.pixel(x,y,0xff00ff00); target.pixel(x,y,0xff000000); }
    Painter p{}; initPainter(p,src);
    Render::Rect all{0,0,4,4};
    Effects::Effect fx; fx.crop.kind=3; fx.crop.p[0]=0; fx.crop.p[1]=0.5f; fx.prepare();
    check(!fx.identity,"a crop makes the effect active");
    check(Render::effectDraw(fx,&p,&all,&target)&&target.pixel(0,0)==0xff000000&&target.pixel(3,1)==0xff000000&&target.pixel(0,2)==0xff00ff00&&target.pixel(3,3)==0xff00ff00,
        "a cropped object draws only the revealed rows");
}
static void testObjectEffects() {
    // pixel math: premultiplied in, premultiplied out
    Effects::Effect none; none.prepare();
    check(none.identity&&none.apply(0x80402010)==0x80402010,"an untouched effect leaves pixels as they are");
    Effects::Effect half; half.alpha=0.5f; half.prepare();
    check(!half.identity&&half.apply(0xff806040)==0x80403020,"alpha scales all premultiplied channels");
    Effects::Effect red; red.mul[1]=0; red.mul[2]=0; red.prepare();
    check(red.apply(0xff806040)==0xff800000,"multiply keeps only the chosen colour");
    Effects::Effect flash; flash.add[0]=flash.add[1]=flash.add[2]=1.0f; flash.prepare();
    check(flash.apply(0x80102030)==0x80808080&&flash.apply(0)==0,"add brightens up to the pixel's own alpha; transparent stays transparent");
    Effects::Effect gone; gone.alpha=0; gone.prepare();
    check(gone.k==0&&gone.apply(0xffffffff)==0,"alpha 0 draws nothing");

    // direct draw into the frame (object not in a blended layer)
    Render::sourceMode=&sourceMode; sourceAlphaMode=0;              // premultiplied source
    Surface src({1,1},1,8),target({1,1},3,8); setPixel(src,0xff806040); target.pixel(0,0,0xff000000);
    Painter p{}; initPainter(p,src);
    Render::Rect one{0,0,1,1};
    check(Render::effectDraw(half,&p,&one,&target)&&target.pixel(0,0)==0xff403020&&target.locks==target.unlocks&&src.locks==src.unlocks,
        "a half-transparent object is blended over the frame; locks balance");
    // the real frame is XRGB: its alpha byte is 0 (seen in game: dst 00787767); it must count as opaque
    target.pixel(0,0,0x00787767); setPixel(src,0xf0a07070);
    check(Render::effectDraw(half,&p,&one,&target)&&target.pixel(0,0)==LayerPixels::over(half.apply(0xf0a07070),0xff787767,false)
        &&(target.pixel(0,0)&0xffffff)!=0x787877,"over an XRGB frame the colours stay (no grey silhouette)");
    setPixel(src,0xff806040);
    Effects::Effect mul; mul.blend=LayerBlend::Mode::Multiply; mul.prepare();
    target.pixel(0,0,0xff808080);
    Effects::currentObject=nullptr;
    check(Render::effectDraw(mul,&p,&one,&target)&&target.pixel(0,0)==LayerBlend::compositeOpaque(0xff808080,0xff806040,LayerBlend::Mode::Multiply,1.0f,0,0,0),
        "an object blend mode uses the shared blend code");
    Surface sixteen({1,1},2,8); Painter p16{}; initPainter(p16,sixteen);
    check(!Render::effectDraw(half,&p16,&one,&target),"a 16-bit source falls back to the native draw");
    sourceAlphaMode=1;                                              // straight source is premultiplied first
    setPixel(src,0x80ff0000); target.pixel(0,0,0xff000000);
    Effects::Effect plain; plain.mul[1]=1.0f; plain.alpha=1.0f; plain.add[0]=0; plain.prepare(); plain.identity=false;
    check(Render::effectDraw(plain,&p,&one,&target)&&target.pixel(0,0)==0xff800000,"a straight source is premultiplied before the effect");

    // inside a blended layer the effect goes into the layer buffer
    sourceAlphaMode=0; setPixel(src,0xff806040);
    Surface layered({1,1},3,8); layered.pixel(0,0,0xff000000);
    Render::settings[7]={LayerBlend::Mode::Screen,1.0f}; Render::capture.begin(7);
    Effects::current=&half;
    check(Render::capture.draw(&p,&one,&layered)&&Render::capture.pixels[0]==0x80403020,"an effect inside a blended layer reaches the layer buffer once");
    Render::capture.finish(); Render::capture.active=false; Effects::current=nullptr;

    // the painter proxy routes an effect object's paint to the effect draw
    target.pixel(0,0,0xff000000);
    void* table[10]{}; Render::PainterProxy proxy{table,p.context,p.source,&p};
    Effects::current=&half;
    Render::captureDraw(&proxy,nullptr,&one,&target);
    check(target.pixel(0,0)==0xff403020,"the proxy draws an effect object with its effect");
    Effects::current=nullptr;

    // table: lookup by resolved object, forget on engine clear, clear by name
    Effects::table.clear();
    int objectA=0,objectB=0,engine=0;
    Effects::Entry a; a.name=L"lir/tv"; a.fx=half; a.object=&objectA; a.engine=&engine; Effects::table.push_back(a);
    Effects::Entry b; b.name=L"lir/sofa"; b.fx=red; b.object=&objectB; b.engine=&engine; Effects::table.push_back(b);
    check(Effects::any()&&Effects::forObject(&objectA)==&Effects::table[0].fx&&Effects::forObject(&objectB)==&Effects::table[1].fx
        &&!Effects::forObject(&engine),"each object finds its own effect only");
    { Effects::NodeScope scope(&objectB); check(Effects::current==&Effects::table[1].fx&&Effects::currentObject==&objectB,"the layer pass marks the drawn object"); }
    check(!Effects::current&&!Effects::currentObject,"the mark ends with the object");
    Effects::forget(&engine);
    check(!Effects::forObject(&objectA)&&Effects::table.size()==2,"a cleared engine drops the object pointers, not the effects");
    check(Effects::clear(L"lir/tv")&&Effects::table.size()==1&&!Effects::clear(L"lir/tv")&&Effects::clear(nullptr)&&!Effects::any(),"effects clear by name and all at once");
    // a menu page's transparency: everything painted until it is set back
    const bool wasReady=Render::ready; Render::ready=true;
    check(Layers99PaintAlpha(0.5f)==1&&Effects::current&&Effects::current->k==128&&!Effects::current->identity,"page alpha marks everything painted next");
    target.pixel(0,0,0x00000000); setPixel(src,0xff806040);
    Render::captureDraw(&proxy,nullptr,&one,&target);
    check(target.pixel(0,0)==LayerPixels::over(Effects::current->apply(0xff806040),0xff000000,false),"a page picture is blended at the page alpha");
    check(Layers99PaintAlpha(1.0f)==1&&!Effects::current,"alpha 1 ends it");
    // nested: a page at half alpha, a glowing button inside it
    check(Layers99PaintPush(0.5f,0.0f)==1&&Effects::current&&Effects::current->k==128,"page level pushed");
    check(Layers99PaintPush(1.0f,0.25f)==1&&Effects::current&&Effects::current->k==128&&Effects::current->plus[0]==64,"button glow adds on top of the page alpha");
    check(Layers99PaintPop()==1&&Effects::current&&Effects::current->plus[0]==0&&Effects::current->k==128,"pop returns to the page level");
    check(Layers99PaintPop()==1&&!Effects::current,"pop to nothing");
    check(Layers99PaintPush(1.0f,0.0f)==1&&!Effects::current&&Layers99PaintPop()==1,"an identity level paints natively");
    Render::ready=false; check(Layers99PaintAlpha(0.5f)==-1&&!Effects::current&&Layers99PaintPush(0.5f,0.0f)==-1,"without the drawing path nothing is marked");
    Render::ready=wasReady;
    sourceAlphaMode=1;
}
static void testCamera() {
    alignas(16) BYTE scene[0x100]{},other[0x100]{};
    auto at=[](BYTE* e,int off)->int& { return *reinterpret_cast<int*>(e+off); };
    at(scene,0xa0)=1600;at(scene,0xa4)=600;                       // level 1600x600, view 800x512
    at(scene,0x6c)=-10;at(scene,0x70)=-5;at(scene,0x64)=-300;at(scene,0x68)=-20;at(scene,0x7c)=16;
    Camera::scene=scene;Camera::held=true;Camera::x=-500;Camera::y=-40;Camera::shake=0;
    POINT j=Camera::beforePass(scene);
    check(j.x==0&&j.y==0&&at(scene,0x6c)==-500&&at(scene,0x70)==-40&&at(scene,0x64)==1&&at(scene,0x68)==1&&at(scene,0x7c)==0,
        "a held camera wins over the game's slide and scrolling");
    Camera::x=-5000;Camera::y=300;Camera::beforePass(scene);
    check(at(scene,0x6c)==-800&&at(scene,0x70)==0,"the held camera stays inside the level");
    at(other,0x6c)=-7;Camera::beforePass(other);
    check(at(other,0x6c)==-7,"another scene is not touched");
    Camera::held=false;at(scene,0x6c)=-123;Camera::beforePass(scene);
    check(at(scene,0x6c)==-123,"a released camera belongs to the game again");
    Camera::shake=8;Camera::shakeStart=GetTickCount();Camera::shakeLength=100000;
    j=Camera::beforePass(scene);
    check(j.x>=-8&&j.x<=8&&j.y>=-8&&j.y<=8&&at(scene,0x6c)==-123,"shake is a small draw-only offset");
    Camera::shakeStart=GetTickCount()-200000;Camera::beforePass(scene);
    check(Camera::shake==0,"shake ends by itself");
    Camera::scene=nullptr;
}
int wmain(int argc,wchar_t** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    SetUnhandledExceptionFilter([](EXCEPTION_POINTERS* e)->LONG{ auto a=reinterpret_cast<BYTE*>(e->ExceptionRecord->ExceptionAddress); std::cerr<<"EXC "<<std::hex<<e->ExceptionRecord->ExceptionCode<<" at "<<(void*)a<<" game+"<<(void*)(a-gameImage)<<" gfx+"<<(void*)(a-gfxImage)<<" eax="<<e->ContextRecord->Eax<<" ecx="<<e->ContextRecord->Ecx<<" edx="<<e->ContextRecord->Edx<<std::endl; return EXCEPTION_EXECUTE_HANDLER; });
    check(fixtureInstallReference!=nullptr,"production install entry linked into fixture");
    check(argc>=3,"game.exe and GFXEngine.dll arguments supplied");
    selectBuild(argv[2]); testCaptureModesAndPixels(); testManualBeginAndRestore(); std::cerr<<"stage frame"<<std::endl; testNativeFrameAndNestedUpdate(argv[1],argv[2]); std::cerr<<"stage painter"<<std::endl; testNativePainterProxy(argv[1]); std::cerr<<"stage fallback"<<std::endl; testPainterProxyAndUnsupportedFallback(); testNormalBypass(); testObjectEffects(); testCrops(); testCamera();
    std::cout<<"PASS: "<<checks<<" whole-layer renderer fixture checks.\n"; return 0;
}
