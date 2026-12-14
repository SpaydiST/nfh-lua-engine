// Reuse the console-only raw-PE, native allocator and Loader fixtures. The
// renamed entry point is never invoked; no game entry point/UI is launched.
#define wmain unusedSecondNeighborFixtureMain
#include "../second-neighbor/test_native.cpp"
#undef wmain
#define OFFSET_FIX_TEST
#include "OffsetFix.cpp"

struct OffsetFixture {
    NativeStrings strings;
    Ref level,messages,roomName,room,aName,bName,cName,actorName,a,b,c,actor;
    PianoWorld world;
    OffsetFixture() {
        native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);field<void*>(&world,4)=level.value;
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x93d0)(&messages.value);
        field<void*>(&world,8)=messages.value;field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
        roomName.value=makeString(L"kit");POINT low{0,420},high{800,420};
        native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&low,&high);
        auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
        aName.value=makeString(L"kit/original");bName.value=makeString(L"kit/prank");cName.value=makeString(L"kit/tool");actorName.value=makeString(L"woody");
        a.value=makeActor(level.value,aName.value);b.value=makeActor(level.value,bName.value);c.value=makeActor(level.value,cName.value);
        actor.value=makeActor(level.value,actorName.value);place(actor.value,{400,420});
        place(a.value,{135,-37});place(c.value,{-99,12});
    }
    void place(void* object,POINT point,unsigned layer=2) {
        native<void(__thiscall*)(void*,const POINT*)>(0x42ec10)(object,&point);
        native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x41be70)(&world,field<void*>(object,4),roomName.value,layer);
    }
    void swap(void* from,void* to) {
        Ref effect;void* fromName=field<void*>(from,4),*toName=field<void*>(to,4);
        native<void**(__thiscall*)(void**,void**,void**)>(0x43bda0)(&effect.value,&fromName,&toName);
        field<unsigned>(effect.value,0xc)=2;
        method<InteractionEffect>(effect.value,8)(effect.value,&world,actor.value);
        check(field<unsigned>(effect.value,0xc)==2,"temporary layer inheritance never rewrites a shared replacement recipe");
    }
    void repair(const wchar_t* actorText) {
        Ref name,repairActor,sequence;name.value=makeString(actorText);repairActor.value=makeActor(level.value,name.value);
        place(repairActor.value,{135,-37});
        native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&sequence.value,false);
        native<RepairJobs>(0x472120)(&world,repairActor.value,sequence.value,aName.value,bName.value,false);
        native<Queue>(0x42f250)(repairActor.value,sequence.value,&world,false);
        for(unsigned i=0;i<40&&hasJobs(repairActor.value);++i)native<Update>(0x42f2d0)(repairActor.value,&world);
        check(!hasJobs(repairActor.value),"native repair sequence finishes for either neighbor");
        clearJobs(repairActor.value);
    }
    void combine(POINT requested,bool consume=true,bool secondConsumed=false) {
        // Native Combination::Do reads the output at+8, ingredient list at+14,
        // and layer at+20. All payload names are borrowed for this call.
        BYTE combination[0x28]{};BYTE head[16]{},nodes[2][16]{};
        field<void*>(combination,8)=bName.value;field<void*>(combination,0x14)=head;field<unsigned>(combination,0x20)=3;
        field<void*>(head,0)=nodes[0];field<void*>(head,4)=nodes[1];
        for(unsigned i=0;i<2;++i) {
            field<void*>(nodes[i],0)=i?static_cast<void*>(head):static_cast<void*>(nodes[1]);
            field<void*>(nodes[i],4)=i?static_cast<void*>(nodes[0]):static_cast<void*>(head);
            field<void*>(nodes[i],8)=i?cName.value:aName.value;field<BYTE>(nodes[i],0xc)=static_cast<BYTE>(i?secondConsumed:consume);
        }
        native<OffsetFix::Combine>(0x433fc0)(combination,&world,actor.value,&requested);
        check(field<unsigned>(combination,0x20)==3,"temporary layer inheritance never rewrites a shared combination recipe");
    }
    void xmlRecipe(Ref& out,const char* attributes) {
        FileSystem fs;Screen screen;Ref gameLoader,list;
        fs.text=std::string("<?xml version='1.0'?>\n<!-- layer='7' in a comment is not an attribute -->\n<combination name='kit/prank'")
            +attributes+"><ingredient name='kit/original' remove='true'/></combination>";
        reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5580)(&gameLoader.value,&fs,&screen);
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x93d0)(&list.value);
        reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+0x4e70)(gameLoader.value,list.value,"generic\\combine.xml");
        BYTE receiver[0x18]{};field<void*>(receiver,0)=native<void*>(0x4e4758);field<void*>(receiver,0x14)=&world;
        void* head=field<void*>(list.value,8);
        for(void* n=field<void*>(head,0);n!=head;n=field<void*>(n,0))
            method<bool(__thiscall*)(void*,void*)>(field<void*>(n,8),8)(field<void*>(n,8),receiver);
        native<void**(__thiscall*)(void*,void**,unsigned)>(0x432e20)(level.value,&out.value,0);
        check(out.value!=nullptr,"real XML messages create and populate a native combination recipe");
        release(list.value);list.value=nullptr;release(gameLoader.value);gameLoader.value=nullptr;
        check(fs.references==1&&screen.references==1,"combination XML loader releases its filesystem and screen refs");
    }
    void xmlPlace(void* object,POINT point,unsigned layer) {
        // Core's real initial-level placement handler receives the same layer
        // scalar used by the XML/GFX placement message; Core itself ignores it.
        native<void(__thiscall*)(void*,void*)>(0x419f60)(&world,field<void*>(object,4));
        OffsetFix::layers.erase(object);
        BYTE receiver[0x18]{};field<void*>(receiver,4)=roomName.value;field<void*>(receiver,0x14)=&world;
        DWORD message[]={0,reinterpret_cast<DWORD>(field<void*>(object,4)),static_cast<DWORD>(point.x),static_cast<DWORD>(point.y),layer,1,0};
        check(native<OffsetFix::XmlPlace>(0x429310)(receiver,message),"real native initial XML placement succeeds");
    }
    unsigned layer() {
        unsigned result=~0u;void* head=field<void*>(messages.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8);
            if(field<void*>(message,0)==native<void*>(0x4e48fc))result=field<unsigned>(message,0x10);
        }
        check(result!=~0u,"native graphics placement contains a layer request");return result;
    }
    void position(void* object,POINT expected) {
        const auto actual=field<POINT>(object,0x28);
        check(actual.x==expected.x&&actual.y==expected.y,"native core coordinates preserve the expected level placement");
        check(field<void*>(object,0x1c)==room.value&&(field<unsigned>(object,0x14)&0x20),"replacement remains placed in the source room");
        // Both native placement messages must agree before the renderer sees
        // them. Inspect the last message of each type after each replacement.
        POINT first{},second{};bool foundFirst=false,foundSecond=false;
        void* head=field<void*>(messages.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8),*table=field<void*>(message,0);
            if(table==native<void*>(0x4e48fc)) { first=field<POINT>(message,8);foundFirst=true; }
            if(table==native<void*>(0x4e4908)) { second=field<POINT>(message,8);foundSecond=true; }
        }
        check(foundFirst&&foundSecond&&first.x==expected.x&&first.y==expected.y&&second.x==expected.x&&second.y==expected.y,
            "native graphics placement messages already contain the inherited offset");
    }
    ~OffsetFixture() {
        void* head=field<void*>(&world,0x30);
        for(void* node=field<void*>(head,0);node!=head;) {void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next;}
        freeNative(head);
    }
};
static void offsetCases(bool fixed,bool paired=false) {
    stage=fixed?"offsetfix replacement and combination":"baseline native offset reset reproduction";
    { OffsetFixture f;f.swap(f.a.value,f.b.value);f.position(f.b.value,fixed?POINT{135,-37}:POINT{0,0});
      for(unsigned i=0;fixed&&i<20;++i) { f.swap(f.b.value,f.a.value);f.position(f.a.value,{135,-37});f.swap(f.a.value,f.b.value);f.position(f.b.value,{135,-37}); } }
    { OffsetFixture f;f.combine({0,0});f.position(f.b.value,fixed?POINT{135,-37}:POINT{0,0}); }
    for(const wchar_t* name:{L"neighbor",L"neighbor2"}) { OffsetFixture f;f.repair(name);f.position(f.b.value,fixed?POINT{135,-37}:POINT{0,0}); }
    if(!fixed)return;
    { OffsetFixture f;f.combine({67,89});f.position(f.b.value,{67,89}); }
    { OffsetFixture f;f.combine({0,0},true,true);f.position(f.b.value,{-99,12}); }
    { OffsetFixture f;f.combine({0,0},false,false);f.position(f.b.value,{0,0}); }
    { OffsetFixture f;f.place(f.a.value,{0,0});f.swap(f.a.value,f.b.value);f.position(f.b.value,{0,0}); }
    if(paired) {
        OffsetFixture f;field<unsigned>(f.a.value,0x14)&=~0x20u;
        f.swap(f.a.value,f.b.value);
        check(!(field<unsigned>(f.b.value,0x14)&0x20)&&field<int>(f.b.value,0x28)==0,
            "SecondNeighbor stale-source guard still skips invalid replacements without moving the destination");
    }
}
static void layerCases(bool fixed) {
    stage=fixed?"offsetfix inherited layer":"baseline native layer reset";
    for(unsigned layer:{0u,4u,5u,33u,99u}) {
        { OffsetFixture f;f.place(f.a.value,{135,-37},layer);f.swap(f.a.value,f.b.value);
          check(f.layer()==(fixed?layer:2u),"replacement emits the original logical layer, including zero and99");
          if(fixed) { f.swap(f.b.value,f.a.value);check(f.layer()==layer,"same-frame repair/replacement roundtrip keeps its layer"); } }
        for(POINT point:{POINT{0,0},POINT{67,89}}) {
            OffsetFixture f;f.place(f.a.value,{135,-37},layer);f.combine(point);
            check(f.layer()==(fixed?layer:3u),"combination inherits layer independently of default or explicit destination point");
        }
    }
    for(const wchar_t* name:{L"neighbor",L"neighbor2"}) {
        OffsetFixture f;f.place(f.a.value,{135,-37},99);f.repair(name);
        check(fixed?f.layer()==99:f.layer()!=99,"both native neighbor repair sequences preserve source layer99");
    }
    if(!fixed)return;
    { OffsetFixture f;f.xmlPlace(f.a.value,{135,-37},33);f.swap(f.a.value,f.b.value);
      f.position(f.b.value,{135,-37});check(f.layer()==33,"initial level XML layer is captured before replacement"); }
    { OffsetFixture f;f.place(f.a.value,{135,-37},33);f.place(f.c.value,{-99,12},99);
      f.combine({0,0},true,true);f.position(f.b.value,{-99,12});
      check(f.layer()==99,"last consumed world ingredient supplies both layer and offset"); }
    { OffsetFixture f;f.place(f.a.value,{135,-37},33);f.combine({0,0},false,false);
      check(f.layer()==3,"no consumed world object leaves the requested combination layer intact"); }
    { OffsetFixture f;f.place(f.a.value,{135,-37},33);OffsetFix::layers.erase(f.a.value);f.combine({0,0});
      check(f.layer()==3,"missing layer metadata falls back to native placement without guessing"); }
    { OffsetFixture f;f.place(f.a.value,{135,-37},33);BYTE otherWorld[0x98]{};field<void*>(otherWorld,4)=f.level.value;
      OffsetFix::layerContext(otherWorld);unsigned value=0;
      check(!OffsetFix::currentLayer(&f.world,f.a.value,value),"a different world clears nonowning layer metadata");
      f.place(f.a.value,{135,-37},99);f.swap(f.a.value,f.b.value);check(f.layer()==99,"new runtime placement updates layer metadata"); }
}
static void explicitLayerCases(bool fixed) {
    stage=fixed?"explicit combine.xml layer precedence":"native combine.xml layer default/clamp";
    struct Case { const char* attributes;unsigned nativeLayer,wanted;bool explicitLayer; };
    for(const auto& item:{Case{"",1,33,false},Case{" layer='0'",0,0,true},Case{" layer='1'",1,1,true},
        Case{" layer='2'",2,2,true},Case{" layer='3'",3,3,true},Case{" layer='4'",3,4,true},
        Case{" layer='33'",3,33,true},Case{" layer='99'",3,99,true},Case{" layer=' +7 '",3,7,true}}) {
        {
            OffsetFixture f;f.place(f.a.value,{135,-37},33);Ref recipe;f.xmlRecipe(recipe,item.attributes);
            const unsigned declared=field<unsigned>(recipe.value,0x20);
            if(fixed)check(OffsetFix::explicitCombinations.count(recipe.value)==static_cast<unsigned>(item.explicitLayer),
                "attribute presence survives XML queue lifetime, including explicit default1 and zero");
            POINT requested{};native<OffsetFix::Combine>(0x433fc0)(recipe.value,&f.world,f.actor.value,&requested);
            check(f.layer()==(fixed?item.wanted:item.nativeLayer),"explicit XML layer wins; missing XML layer inherits source");
            f.position(f.b.value,fixed?POINT{135,-37}:POINT{0,0});
            check(field<unsigned>(recipe.value,0x20)==declared,"executing a recipe never changes its stored layer");
            if(fixed) { f.swap(f.b.value,f.a.value);check(f.layer()==item.wanted,"repair preserves the post-combination layer"); }
        }
        if(fixed)check(OffsetFix::explicitCombinations.empty(),"destroying a level removes combination-presence metadata");
    }
}
int wmain(int argc,wchar_t** argv) {
    if(argc==3&&!wcscmp(argv[1],L"--dll")) {
        HMODULE dll=LoadLibraryW(argv[2]);check(dll&&GetProcAddress(dll,"ModInit"),"release DLL loads and exports undecorated ModInit");
        FreeLibrary(dll);std::cout<<"PASS OffsetFix release DLL export\n";return 0;
    }
    if(argc!=4)return 2;
    if(!VirtualAlloc(reinterpret_cast<void*>(0x400000),0x350000,MEM_RESERVE,PAGE_NOACCESS))return 8;
    SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);AddVectoredExceptionHandler(1,&fault);
    BYTE* game=mapGame(argv[1]);HMODULE xml=LoadLibraryW(argv[2]);check(xml!=nullptr,"load native XML library without game startup");
    image=game;loader=reinterpret_cast<BYTE*>(xml);
    offsetCases(false);
    layerCases(false);
    explicitLayerCases(false);
    const bool first=!wcscmp(argv[3],L"before");
    if(first) { check(OffsetFix::install(game,loader),"OffsetFix installs before other mods");offsetCases(true);layerCases(true);explicitLayerCases(true); }
    std::wstring gfxPath(argv[2]);gfxPath.resize(gfxPath.find_last_of(L"/\\")+1);gfxPath+=L"GFXEngine.dll";
    HMODULE gfx=LoadLibraryW(gfxPath.c_str());check(HostGuard::engine(gfx),"graphics library profile accepted");
    check(SecondNeighbor::install(game,loader,reinterpret_cast<BYTE*>(gfx)),"SecondNeighbor still installs with OffsetFix");
    check(PetAlarm::install(game)&&PetAlarm::installInvestigate(game,loader),"PetAlarm still installs with OffsetFix");
    if(!first)check(OffsetFix::install(game,loader),"OffsetFix installs after other mods");
    offsetCases(true,true);
    layerCases(true);
    explicitLayerCases(true);
    testObjectWaiting();testPianoAlarm();testNearestAlarm();testExpandedNeighborPaths();
    check(allocations==frees,"all native fixture allocations are released");
    std::cout<<"PASS "<<checks<<" offset/compatibility checks; allocations="<<allocations<<" frees="<<frees<<"\n";
    return 0;
}
