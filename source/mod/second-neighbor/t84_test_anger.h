#pragma once

static unsigned angerRandomChoice;
static unsigned __fastcall angerRandom(void*,void*,unsigned) { return angerRandomChoice; }
struct AngerProfile {
    virtual void addRef() {}
    virtual void dropRef() {}
    virtual void unused8() {}
    virtual void unusedC() {}
    virtual void** level(void** out,void*) { *out=nullptr;return out; }
};
// Reuses the real door graph and finite-duration object XML from testDanger.
// Game input, camera and random choice are fixture services; travel, XML,
// passive timer, catch notification, recipient selection and both EndJobs are native code.
static void testAnger(PianoWorld& world,void* level,void* first,void* second,void* woody,
                      void* routine,void* home,void* away,void* isolated,void* corridor) {
    stage="anger preserves native routine and child jobs";
    Ref notifications,auxiliary;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&notifications.value);
    field<void*>(&world,0xc)=notifications.value;
    AngerProfile profile;field<void*>(&world,0x18)=&profile;
    native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,woody);
    auxiliary.value=makeActor(level,*native<void**>(0x521b9c));
    void* randomTable[3]={nullptr,nullptr,reinterpret_cast<void*>(&angerRandom)};
    field<void*>(&world,GameBuild::world(0x90))=randomTable;
    auto place=[&](void* actor,void* room,int x) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(actor,0x1c),&room);
        POINT point{x,420};native<void(__thiscall*)(void*,const POINT*)>(0x42ec10)(actor,&point);
        field<unsigned>(actor,0x14)=(field<unsigned>(actor,0x14)|0x20)&~4u;
        field<BYTE>(actor,0x78)=0;
    };
    auto reset=[&](void* actor) {
        for(void* who:{first,second,woody})clearJobs(who);
        claims[0]={};claims[1]={};PetAlarm::resetInvestigations(&world);
        field<unsigned>(&world,GameBuild::world(0x84))=0;
        place(first,home,100);place(second,home,150);place(woody,away,500);
        for(void* who:{first,second})field<unsigned>(who,0x38)=0;
        native<Queue>(0x42f250)(actor,routine,&world,false);
    };
    auto trigger=[&](void* actor,const wchar_t* text) {
        Ref name;name.value=makeString(text);
        return native<Trigger>(0x432320)(actor,&world,name.value,field<void*>(home,4),0x100);
    };
    auto tick=[&]() {
        ++field<unsigned>(&world,GameBuild::world(0x58));
        native<void(__thiscall*)(void*)>(0x41b000)(&world);
        check(!context.actor,"anger actor update restores scoped identity");
    };
    for(void* actor:{first,second}) {
        reset(actor);const LONG start=field<LONG>(actor,0x28);
        const unsigned checkpoint=field<unsigned>(routine,0xc),resume=field<unsigned>(routine,0x14);
        auto before=jobs(actor);unsigned runs=investigationRoutineRuns;
        check(trigger(actor,L"anger2@8@1@0@test:timed@woody"),"either actor receives passive anger");
        check(PetAlarm::angry(&world,actor)&&!PetAlarm::investigating(actor)&&jobs(actor)==before,
            "anger sets state without inserting or cancelling any job");
        check(field<unsigned>(routine,0xc)==checkpoint&&field<unsigned>(routine,0x14)==resume,
            "anger leaves native/JSON continuation checkpoints intact");
        for(unsigned i=0;i<7;++i)tick();
        check(PetAlarm::angry(&world,actor)&&investigationRoutineRuns>runs
            &&field<LONG>(actor,0x28)==start&&field<unsigned>(actor,0x38)==0,
            "routine progresses while anger does not search for distant Woody or force running");
        tick();check(!PetAlarm::angry(&world,actor)&&jobs(actor)==before,"anger expires at its exact tick without modifying the queue");
        trigger(actor,L"anger2@8@1@0@test:timed@woody");
        check(!PetAlarm::angry(&world,actor),"anger once quota stays spent");
        reset(actor);place(woody,isolated,500);trigger(actor,L"anger2@*@-1@0@test:hidden@woody");
        field<unsigned>(woody,0x14)|=4;
        for(unsigned i=0;i<20;++i)tick();
        check(PetAlarm::angry(&world,actor)&&field<unsigned>(&world,GameBuild::world(0x84))==0
            &&field<void*>(actor,0x1c)==home,"hidden or unreachable Woody does not end anger or create pursuit");
        reset(actor);trigger(actor,L"anger2@0@1@0@test:zero@woody");tick();
        check(!PetAlarm::angry(&world,actor)&&field<unsigned>(&world,GameBuild::world(0x84))==0,"zero anger duration never enables capture");
        reset(actor);trigger(actor,L"anger2@50@0@0@test:disabled@woody");
        check(!PetAlarm::angry(&world,actor),"zero trigger quota disables anger");

        reset(actor);place(woody,isolated,500);
        PetAlarm::Investigation spec;spec.target=L"woody";
        PetAlarm::InvestigateJob movement(&world,spec);
        check(movement.hop(&world,actor,corridor),"fixture starts the actor's scheduled door route");
        bool inDoor=false;
        for(unsigned i=0;i<250&&!inDoor;++i) { tick();inDoor=pianoAnimation(actor)==L"inv"; }
        if(!inDoor)std::wcerr<<L"door debug actor="<<pathString(field<void*>(actor,4))<<L" room="
            <<pathString(field<void*>(field<void*>(actor,0x1c),4))<<L" x="<<field<LONG>(actor,0x28)
            <<L" anim="<<pianoAnimation(actor)<<L" jobs="<<jobs(actor).size()<<L"\n";
        check(inDoor,"scheduled actor reached an actual door interaction");
        before=jobs(actor);void* used=field<void*>(actor,0x30);const auto anim=pianoAnimation(actor);
        trigger(actor,L"anger2@3@1@0@test:door@woody");
        check(PetAlarm::angry(&world,actor)&&jobs(actor)==before&&field<void*>(actor,0x30)==used
            &&pianoAnimation(actor)==anim,"anger during a door leaves every child, used object and animation untouched");
        for(unsigned i=0;i<250&&jobs(actor).size()>1;++i)tick();
        check(!PetAlarm::angry(&world,actor)&&field<void*>(actor,0x1c)==corridor&&jobs(actor).size()==1,
            "anger expiry does not interrupt the pre-existing door route");
    }
    stage="anger independent timers and room visits";
    reset(second);native<Queue>(0x42f250)(first,routine,&world,false);
    trigger(first,L"anger2@3@2@1@test:visits@woody");trigger(second,L"anger2@7@2@1@test:visits@woody");
    for(unsigned i=0;i<3;++i)tick();
    check(!PetAlarm::angry(&world,first)&&PetAlarm::angry(&world,second),"neighbors own independent anger deadlines");
    trigger(first,L"anger2@3@2@1@test:visits@woody");
    check(!PetAlarm::angry(&world,first),"room rule cannot restart until actor leaves the room");
    place(first,corridor,100);tick();place(first,home,100);tick();
    trigger(first,L"anger2@3@2@1@test:visits@woody");
    check(PetAlarm::angry(&world,first),"room re-entry enables the second quota use");
    for(unsigned i=0;i<3;++i)tick();
    place(first,corridor,100);tick();place(first,home,100);tick();
    trigger(first,L"anger2@3@2@1@test:visits@woody");
    check(!PetAlarm::angry(&world,first),"numeric anger quota exhausted after two visits");
    stage="anger explicit XML recipient";
    reset(second);native<Queue>(0x42f250)(first,routine,&world,false);
    // This graph's earlier danger fixture registered kit/bait conditions.
    // Disable that independent stimulus while checking the Woody rule.
    { Ref name,bait;name.value=makeString(L"kit/bait");
      native<Lookup>(0x433030)(level,&bait.value,name.value);
      field<unsigned>(bait.value,0x14)&=~0x20u; }
    applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='neighbor2'><behavior name='anger'>"
        "<trigger object='woody' position='house' type='2' time='5'/></behavior></actor>",true);
    native<void(__thiscall*)(void*,void*)>(0x45cd40)(field<void*>(&world,0x10),&world);
    check(PetAlarm::angry(&world,second)&&!PetAlarm::angry(&world,first),"game XML delivers anger only to authored neighbor2");
    for(unsigned i=0;i<10&&PetAlarm::angry(&world,second);++i)tick();
    stage="anger native caught notification and two native EndJobs";
    unsigned encounter=0;
    for(void* actor:{first,second,second,second,second,second,second}) {
        static const wchar_t* expectedAnimations[]={L"kill1",L"kill3",L"own_four",L"own_override",L"own_twelve",L"own_one",L"own_one_updated"};
        const wchar_t* expected=expectedAnimations[encounter];
        angerRandomChoice=encounter==0?0:encounter==1?2:encounter==2?1:0;
        if(encounter==2) {
            // Generic stock aliases were loaded earlier. An independent level
            // document must make kill4 the only authored capture action.
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill4' actor='neighbor2' actoranim='own_four' objanim='inv' time='11' noise='0'/></actor>");
            check(authoredCaptureActions(woody,second)==std::vector<std::wstring>{L"kill4"},
                "level-only kill4 overrides the complete generic fallback set on the real Woody template");
            for(const wchar_t* requested:{L"kill1",L"kill2",L"kill3"}) {
                Ref action,use;action.value=makeString(requested);
                native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
                    &use.value,field<void*>(woody,4),action.value,false,false);
                field<unsigned>(&world,GameBuild::world(0x84))=3;
                const auto caller=reinterpret_cast<uintptr_t>(native<void*>(0x46f906));
                prepareCaptureAction(&world,first,use.value,caller);
                check(interactionTargets(use.value,[&](void*,void* name){return named(name,requested);}),
                    "first neighbor retains his exact native kill variant");
                prepareCaptureAction(&world,second,use.value,caller+1);
                check(interactionTargets(use.value,[&](void*,void* name){return named(name,requested);}),
                    "regular use queues are not rewritten as caught-scene actions");
                prepareCaptureAction(&world,second,use.value,caller);
                check(interactionTargets(use.value,[&](void* target,void* name){return named(target,L"woody")&&named(name,L"_secondneighbor_capture_kill4");}),
                    "all three stock choices remap to the only authored kill4 without changing the target");
            }
        } else if(encounter==3) {
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill4' actor='neighbor2' actoranim='own_override' objanim='inv' time='17' noise='0'/></actor>");
            check(authoredCaptureActions(woody,second)==std::vector<std::wstring>{L"kill4"},
                "redefining the same authored action does not duplicate the capture pool");
        } else if(encounter==4) {
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill12' actor='neighbor2' actoranim='own_twelve' objanim='inv' time='13' noise='0'/></actor>");
            check(authoredCaptureActions(woody,second)==std::vector<std::wstring>{L"kill12",L"kill4"},
                "numbered authored actions from separate XML loads merge without stock choices");
        } else if(encounter==5) {
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill1' actor='neighbor2' actoranim='own_one' objanim='inv' time='19' noise='0'/></actor>");
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill1' actor='neighbor' actoranim='level_first' objanim='inv' time='3' noise='0'/></actor>");
            check(authoredCaptureActions(woody,second)==std::vector<std::wstring>{L"kill1",L"kill12",L"kill4"},
                "later level stock aliases cannot turn generic authored capture actions into stock payloads");
        } else if(encounter==6) {
            applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody'>"
                "<action name='kill1' actor='neighbor2' actoranim='own_one_updated' objanim='inv' time='23' noise='0'/></actor>");
        }
        reset(actor);place(actor,corridor,300);
        place(actor==first?second:first,isolated,100);
        if(actor==second) {
            // Production-like scene: the second neighbor runs an authored JSON/XML path carrier with live children.
            pathStore.clear();pathStore.world=&world;pathStore.level=field<void*>(&world,4);pathStore.loaded=true;
            std::string pathError;
            check(PathXml::parse("<neighbor_path version='1' level='custom_path'><actor name='neighbor2' loop='true'><wait time='5000'/></actor></neighbor_path>",
                L"custom_path",pathStore.config,pathError),"experiment path parses");
            clearJobs(actor);
            ensurePathCarrier(&world,actor);
            for(unsigned i=0;i<10;++i)tick();
        }
        trigger(actor,L"anger2@2000@1@0@test:catch@woody");
        PetAlarm::Investigation spec;spec.target=L"woody";
        PetAlarm::InvestigateJob movement(&world,spec);
        check(movement.hop(&world,woody,corridor),"Woody uses a real door to enter the angry neighbor's room");
        for(unsigned i=0;i<1000&&field<unsigned>(&world,GameBuild::world(0x84))==0;++i)tick();
        check(field<unsigned>(&world,GameBuild::world(0x84))==3&&field<void*>(actor,0x1c)==corridor
            &&field<void*>(woody,0x1c)==corridor&&field<LONG>(actor,0x28)==300,
            "Woody entering the room starts native capture without any pursuit or teleport by the neighbor");
        check(actor==second?PetAlarm::captureNeighbor(level)==2:PetAlarm::captureNeighbor(level)<=1,"caught owner is the actual aggressor");
        const uintptr_t unrelated=reinterpret_cast<uintptr_t>(image)+GameBuild::va(0x417ee2)-0x400000;
        check(!caughtNeighbor(level,unrelated),"capture selection cannot rewrite arbitrary native neighbor lookup");
        void* head=field<void*>(notifications.value,8);void* last=field<void*>(head,4);
        check(last!=head,"native caught notification was queued");
        void* message=field<void*>(last,8);
        check(field<void*>(message,0)==native<void*>(0x4e4968),"notification is the genuine endgame message");
        void* handlers[128];for(auto& p:handlers)p=reinterpret_cast<void*>(&ignoreMessage);
        // The real handler constructor at41839e installs4e4758, not the
        // earlier adjacent table4e4728: caught visitor is therefore +a0.
        handlers[0xac/4]=native<void*>(0x42b600);
        BYTE receiver[0x18]{};field<void*>(receiver,0)=handlers;field<void*>(receiver,0x14)=&world;
        method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
        void* bystander=actor==second?first:second;
        check(!hasJobs(bystander),"native caught handler leaves the other neighbor out of the encounter");
        bool endActor=false,endWoody=false;
        for(void* j:jobs(actor))endActor|=method<void*>(j,8)==native<void*>(0x46ff10);
        for(void* j:jobs(woody))endWoody|=method<void*>(j,8)==native<void*>(0x46ff10);
        if(!endActor||!endWoody) {
            std::wcerr<<L"endjob actor="<<pathString(field<void*>(actor,4))<<L" counts="<<jobs(actor).size()<<L"/"<<jobs(woody).size()<<L"\n";
            for(void* j:jobs(actor))std::cerr<<"actor run="<<method<void*>(j,8)<<"\n";
            for(void* j:jobs(woody))std::cerr<<"woody run="<<method<void*>(j,8)<<"\n";
        }
        check(endActor&&endWoody,"native handler installs EndJobs on selected neighbor and Woody");
        if(actor==second) { bool path=false;for(void* j:jobs(actor))path|=method<void*>(j,8)!=native<void*>(0x46ff10);
            check(!path,"authored path carrier cannot outlive the caught scene that took over neighbor2"); }
        bool fear=false,kill=false;unsigned played=0;
        for(unsigned i=0;i<160&&!kill;++i) {
            tick();const auto a=pianoAnimation(actor),w=pianoAnimation(woody);
            fear|=w==L"fear1"||w==L"fear3"||w==L"fear1_loop"||w==L"fear3_loop";
            kill|=a==expected;
        }
        check(fear&&kill,"real native caught scene uses Woody fear and the selected actor's authored kill animation");
        if(encounter>=2) {
            static constexpr unsigned durations[]={0,0,11,17,13,19,23};
            const unsigned duration=durations[encounter];
            for(unsigned i=0;i<duration-1;++i) { played+=pianoAnimation(actor)==expected;tick(); }
            check(played==duration-1,"custom capture retains the authored native action duration");
        }
        if(actor==second) {
            // No export call while state is 0: production worldUpdate must
            // clear the previous owner BEFORE a later stock catch sets 3.
            for(void* who:{first,second,woody})clearJobs(who);
            place(first,home,100);place(second,away,150);place(woody,home,500);
            field<unsigned>(&world,GameBuild::world(0x84))=0;tick();
            check(field<unsigned>(&world,GameBuild::world(0x84))==3&&!PetAlarm::captureNeighbor(level),
                "native later catch after retry cannot inherit the old neighbor2 owner");
        }
        ++encounter;
    }
    angerRandomChoice=0;
    for(void* actor:{first,second,woody})clearJobs(actor);
    PetAlarm::resetInvestigations(&world);claims[0]={};claims[1]={};
    field<void*>(&world,0xc)=nullptr;field<void*>(&world,GameBuild::world(0x90))=nullptr;field<void*>(&world,0x18)=nullptr;field<unsigned>(&world,GameBuild::world(0x84))=2;
}
