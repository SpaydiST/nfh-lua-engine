#pragma once
#include "t84_test_anger.h"

static void __cdecl dangerAlarmClearsScene(void* world,void* actor,void*) {
    // Model the mapped native471940 shared-effect clears; the full animal
    // reaction body is outside this fixture. Cloud messages remain native.
    field<unsigned>(actor,0x38)=0;PetAlarm::motion(world,nullptr);
    native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(world,nullptr,0,0);
}
static void testDanger() {
    stage="native danger legal-door tour";
    NativeStrings strings;
    Ref level,messages,neighborName,secondName,neighbor,second,routine;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world;field<void*>(&world,4)=level.value;
    InvestigationEvents events;field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;field<unsigned>(&world,GameBuild::world(0x84))=2;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    loadInvestigationObjects(&world);
    stage="danger noise icon XML";
    applyInvestigationXml(&world,"<?xml version='1.0'?><icon name='noise' gfx='gui/bubbles/bubble_what.tga'/>");
    neighborName.value=makeString(L"neighbor");secondName.value=makeString(L"neighbor2");
    native<Lookup>(0x433030)(level.value,&neighbor.value,neighborName.value);
    native<Lookup>(0x433030)(level.value,&second.value,secondName.value);
    const wchar_t* roomText[]={L"custom_home",L"custom_corridor",L"custom_upstairs",L"custom_studio",
        L"fro",L"front_only",L"disabled_room",L"isolated"};
    Ref names[8],rooms[8];
    stage="danger custom room construction";
    for(unsigned i=0;i<8;++i) {
        names[i].value=makeString(roomText[i]);POINT low{0,420},high{800,420};
        native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&rooms[i].value,&names[i].value,&low,&high);
        auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&names[i].value);
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&rooms[i].value);
    }
    auto place=[&](void* actor,void* room,int x) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(actor,0x1c),&room);
        POINT point{x,420};native<void(__thiscall*)(void*,const POINT*)>(0x42ec10)(actor,&point);
        field<unsigned>(actor,0x14)|=0x20;
    };
    struct Link { unsigned from,to;int cost;bool enabled; };
    const Link links[]={ {0,1,1000,true},{1,0,1000,true},{1,2,1000,true},{2,1,1000,true},
        {1,3,1000,true},{3,1,1000,true},{0,4,1,true},{4,0,1,true},{4,1,1,true},{1,4,1,true},
        {4,5,1,true},{5,4,1,true},{1,6,1,false},{6,1,1,false} };
    Ref doorNames[_countof(links)],doors[_countof(links)];std::string xml="<?xml version='1.0'?>";
    for(unsigned i=0;i<_countof(links);++i) {
        std::wstring text=std::wstring(roomText[links[i].from])+L"/"+roomText[links[i].to];
        doorNames[i].value=makeString(text.c_str());std::string name;
        for(wchar_t c:text)name.push_back(static_cast<char>(c)); // Fixture names are ASCII.
        xml+="<door name='"+name+"' gfx='doorleft'><hotspot name='neighbor' offset='0/0'/>"
            "<hotspot name='neighbor_out' offset='0/0'/><stdaction name='goto'/>"
            "<action name='enter' actor='neighbor' actoranim='inv' objanim='neighbor_enter' time='3' noise='0'/>"
            "<action name='leave' actor='neighbor' actoranim='inv' actornextanim='ms1' objanim='neighbor_leave' time='4' noise='0'/>"
            "<hotspot name='woody' offset='0/0'/><hotspot name='woody_out' offset='0/0'/>"
            "<action name='enter' actor='woody' actoranim='inv' time='3' noise='0'/>"
            "<action name='leave' actor='woody' actoranim='inv' actornextanim='ms1' time='4' noise='0'/>"
            "<flag name='doorleft'/></door>";
    }
    stage="danger native door XML";applyInvestigationXml(&world,xml.c_str());
    for(unsigned i=0;i<_countof(links);++i) {
        native<Lookup>(0x433030)(level.value,&doors[i].value,doorNames[i].value);
        check(doors[i].value!=nullptr,"real XML creates danger doors");
        place(doors[i].value,rooms[links[i].from].value,i%2?100:700);
        if(!links[i].enabled)field<unsigned>(doors[i].value,0x14)&=~0x20u;
        unsigned reverse=i;
        for(unsigned j=0;j<_countof(links);++j)if(links[j].from==links[i].to&&links[j].to==links[i].from)reverse=j;
        check(reverse!=i,"fixture has authored reverse door");
        native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(rooms[links[i].from].value,
            names[links[i].to].value,doorNames[i].value,doorNames[reverse].value,links[i].cost);
    }
    for(void* actor:{neighbor.value,second.value}) {
        place(actor,rooms[0].value,400);native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,actor);
    }
    stage="danger stock fro shortcut proof";
    // Prove this graph would otherwise choose fro as a cheaper intermediate.
    { Ref route;POINT point{400,420};
      native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&route.value,names[1].value,&point);
      check(native<bool(__thiscall*)(void*,void*,void*)>(0x46cd50)(route.value,level.value,neighbor.value),"stock planner accepts fixture graph");
      std::vector<std::wstring> planned;check(movementRooms(route.value,neighbor.value,true,planned),"stock planned path is readable");
      check(std::find(planned.begin(),planned.end(),L"fro")!=planned.end(),"stock weighted planner really prefers forbidden fro shortcut"); }
    BYTE oldRun[5];memcpy(oldRun,native<void*>(0x457d80),5);
    jump(native<BYTE*>(0x457d80),reinterpret_cast<void*>(&investigationRoutine));
    native<void**(__cdecl*)(void**)>(0x457ce0)(&routine.value);
    auto reset=[&](void* actor) {
        for(void* who:{neighbor.value,second.value})clearJobs(who);
        claims[0]={};claims[1]={};
        place(actor,rooms[0].value,400);field<unsigned>(actor,0x38)=0;
        native<Queue>(0x42f250)(actor,routine.value,&world,false);investigationRoutineRuns=0;
    };
    auto trigger=[&](void* actor,const wchar_t* encoded) {
        Ref behavior;behavior.value=makeString(encoded);
        return native<Trigger>(0x432320)(actor,&world,behavior.value,names[0].value,0x100);
    };
    auto tick=[&]() {
        ++field<unsigned>(&world,GameBuild::world(0x58));native<void(__thiscall*)(void*)>(0x41b000)(&world);
        check(!context.actor,"danger native world update restores neighbor2 scope");
    };
    auto clouds=[&]() {
        std::vector<void*> icons;void* head=field<void*>(messages.value,8);
        for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
            void* message=field<void*>(node,8);
            if(field<void*>(message,0)==native<void*>(0x4e4974))icons.push_back(field<void*>(message,4));
        }
        return icons;
    };
    for(void* actor:{neighbor.value,second.value}) {
        stage="danger native tour execution";
        reset(actor);unsigned motionBefore=world.motionChanges;size_t cloudBefore=clouds().size();
        check(trigger(actor,L"danger2@*@-1@0@manual:tour@kit/bait"),"either neighbor accepts danger behavior");
        auto* job=PetAlarm::investigating(actor);check(job&&job->danger,"danger selects room-tour runtime");
        trigger(actor,L"danger2@*@-1@0@manual:tour@kit/bait");
        check(PetAlarm::investigating(actor)==job,"active danger rejects duplicate notifications");
        std::vector<void*> visited{rooms[0].value},enteredRooms,reactedRooms;
        bool ran=false,usedDoor=false,awaitingReaction=false;void* lastRoom=rooms[0].value;
        POINT entry{};std::wstring lastAnimation;
        for(unsigned n=0;n<500&&PetAlarm::investigating(actor);++n) {
            tick();void* now=field<void*>(actor,0x1c);
            check(now!=rooms[4].value&&now!=rooms[5].value&&now!=rooms[6].value&&now!=rooms[7].value,
                "tour excludes fro, rooms behind fro, disabled doors and isolated rooms");
            // Native door entry temporarily detaches the actor from its room.
            if(now&&now!=lastRoom) {
                check(!awaitingReaction,"previous room entry reacts before the next transition");
                bool edge=false;for(const auto& link:links)edge|=link.enabled&&rooms[link.from].value==lastRoom&&rooms[link.to].value==now;
                check(edge,"every room transition follows an enabled authored door edge");
                if(std::find(visited.begin(),visited.end(),now)==visited.end())visited.push_back(now);
                enteredRooms.push_back(now);awaitingReaction=true;
                entry={field<int>(actor,0x28),field<int>(actor,0x2c)};
                lastRoom=now;
            }
            const auto animation=pianoAnimation(actor);
            if(awaitingReaction)check(field<int>(actor,0x28)==entry.x&&field<int>(actor,0x2c)==entry.y,
                "danger reacts at the room entrance without walking to the center");
            if(animation==L"search"&&lastAnimation!=animation) {
                check(awaitingReaction,"search starts once for each actual room entry, never initially");
                reactedRooms.push_back(now);awaitingReaction=false;
                auto* current=PetAlarm::investigating(actor);
                check(current&&(current->phase==2||(current->phase==1&&current->goalRoom.value!=now)),
                    "next room is selected at entry before search finishes");
                check(world.lastMotion==*native<void**>(0x522038)&&field<unsigned>(actor,0x38)==2,
                    "entrance search preserves danger effects through the final room reaction");
            }
            lastAnimation=animation;
            ran|=animation.find(L"mr")==0;usedDoor|=animation==L"inv";
            if(auto* current=PetAlarm::investigating(actor);current&&current->goalRoom.value)
                check(current->goalRoom.value!=rooms[4].value,"each explicit native hop excludes fro");
        }
        if(PetAlarm::investigating(actor))std::wcerr<<L"danger tour debug room="<<stringText(field<void*>(field<void*>(actor,0x1c),4))
            <<L" x="<<field<int>(actor,0x28)<<L" anim="<<pianoAnimation(actor)<<L" jobs="<<jobs(actor).size()<<L"\n";
        check(!PetAlarm::investigating(actor)&&visited.size()==4&&ran&&usedDoor,
            "native running and door enter/leave visit every legally reachable custom room");
        check(enteredRooms.size()>=4&&enteredRooms==reactedRooms&&!awaitingReaction,
            "every entry including repeated corridor visits performs actor-local search");
        check(field<unsigned>(actor,0x38)==0&&world.motionChanges==motionBefore+2&&!world.lastMotion&&investigationRoutineRuns>0,
            "completed tour calms native motion and resumes saved routine");
        auto icons=clouds();check(icons.size()==cloudBefore+2&&icons[cloudBefore]&&!icons.back(),
            "danger emits the native noise alarm cloud and a matching clear message");
    }
    stage="danger with an authored path carrier on neighbor2";
    {
        pathStore.clear();pathStore.world=&world;pathStore.level=field<void*>(&world,4);pathStore.loaded=true;
        std::string pathError;
        check(PathXml::parse("<neighbor_path version='1' level='custom_path'><actor name='neighbor2' loop='true'><wait time='5000'/></actor></neighbor_path>",
            L"custom_path",pathStore.config,pathError),"danger path parses");
        void* actor=second.value;
        for(void* who:{neighbor.value,second.value})clearJobs(who);
        claims[0]={};claims[1]={};
        place(actor,rooms[0].value,400);field<unsigned>(actor,0x38)=0;
        check(ensurePathCarrier(&world,actor)!=nullptr,"danger: neighbor2 receives the authored path carrier");
        for(unsigned n=0;n<5;++n)tick();
        check(trigger(actor,L"danger2@*@-1@0@manual:tour@kit/bait"),"path-driven neighbor2 accepts danger");
        std::vector<void*> visited{rooms[0].value};
        for(unsigned n=0;n<500&&PetAlarm::investigating(actor);++n) {
            tick();void* now=field<void*>(actor,0x1c);
            if(now&&std::find(visited.begin(),visited.end(),now)==visited.end())visited.push_back(now);
        }
        check(!PetAlarm::investigating(actor)&&visited.size()==4,"path-driven neighbor2 completes the whole danger tour");
        for(unsigned n=0;n<20;++n)tick();
        check(hasNativeRoutine(actor)&&!jobs(actor).empty()&&field<unsigned>(actor,0x38)==0,
            "authored path carrier survives the danger tour and motion is calm");
        pathStore.clear();for(void* who:{neighbor.value,second.value})clearJobs(who);
    }
    stage="danger exact deadline and interruption";
    reset(neighbor.value);trigger(neighbor.value,L"danger2@5@-1@0@manual:deadline@kit/bait");
    for(unsigned i=0;i<4;++i)tick();
    check(PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(neighbor.value)->dangerStopped,"danger stays active before deadline tick");
    int x=field<int>(neighbor.value,0x28);tick();
    check(!PetAlarm::investigating(neighbor.value)&&field<int>(neighbor.value,0x28)==x
        &&field<unsigned>(neighbor.value,0x38)==0&&investigationRoutineRuns>0,"deadline stops interruptible running exactly in place");
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:door-deadline@kit/bait");
    bool door=false;
    for(unsigned n=0;n<80&&PetAlarm::investigating(neighbor.value);++n) {
        tick();
        if(pianoAnimation(neighbor.value)==L"inv") {
            auto* job=PetAlarm::investigating(neighbor.value);job->time=field<unsigned>(&world,GameBuild::world(0x58))-job->began+1;door=true;break;
        }
    }
    check(door,"deadline fixture reaches a native door animation");
    for(unsigned n=0;n<30&&PetAlarm::investigating(neighbor.value);++n)tick();
    check(!PetAlarm::investigating(neighbor.value)&&pianoAnimation(neighbor.value)!=L"inv"
        &&!field<void*>(neighbor.value,0x30)&&field<unsigned>(neighbor.value,0x38)==0,"deadline lets uninterruptible native door finish before calming");
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:reaction-deadline@kit/bait");
    bool reaction=false;
    for(unsigned n=0;n<100&&PetAlarm::investigating(neighbor.value);++n) {
        tick();
        if(pianoAnimation(neighbor.value)==L"search") {
            auto* job=PetAlarm::investigating(neighbor.value);job->time=field<unsigned>(&world,GameBuild::world(0x58))-job->began+1;reaction=true;break;
        }
    }
    check(reaction,"deadline fixture reaches entrance search before any center walk");
    for(unsigned n=0;n<30&&PetAlarm::investigating(neighbor.value);++n)tick();
    check(!PetAlarm::investigating(neighbor.value)&&!field<void*>(neighbor.value,0x30)
        &&field<unsigned>(neighbor.value,0x38)==0&&!world.lastMotion&&!clouds().back(),
        "deadline during search cleans up local action and pending hop before calming");
    reset(second.value);trigger(second.value,L"danger2@10000@-1@0@manual:interrupt@kit/bait");tick();
    native<Interrupt>(0x431cc0)(second.value,&world,nullptr,0);
    check(!PetAlarm::investigating(second.value)&&field<unsigned>(second.value,0x38)==0&&!world.lastMotion,"external native cancellation clears danger state for neighbor2");
    reset(neighbor.value);place(second.value,rooms[3].value,400);
    native<Queue>(0x42f250)(second.value,routine.value,&world,false);
    trigger(neighbor.value,L"danger2@5@-1@0@manual:concurrent-first@kit/bait");
    trigger(second.value,L"danger2@12@-1@0@manual:concurrent-second@kit/bait");
    for(unsigned i=0;i<5;++i)tick();
    check(!PetAlarm::investigating(neighbor.value)&&PetAlarm::investigating(second.value)
        &&world.lastMotion==*native<void**>(0x522038)&&clouds().back(),"first calming neighbor preserves the peer's active native alarm cloud and motion");
    for(unsigned i=0;i<7;++i)tick();
    check(!PetAlarm::investigating(second.value)&&!world.lastMotion&&!clouds().back(),"last concurrent danger clears the shared native alarm effect");
    stage="danger and ordinary alarm shared effect lifetime";
    auto reactionOriginal=PetAlarm::alarmReactionOriginal;
    PetAlarm::alarmReactionOriginal=&dangerAlarmClearsScene;
    auto alarmPeer=[&]() {
        place(second.value,rooms[3].value,400);field<unsigned>(second.value,0x38)=2;
        auto* alarm=new PetAlarm::AlarmJob(names[3].value);alarm->phase=1;
        native<Queue>(0x42f250)(second.value,alarm,&world,false);alarm->dropRef();
    };
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:alarm-overlap@kit/bait");tick();alarmPeer();tick();
    check(PetAlarm::investigating(neighbor.value)&&world.lastMotion==*native<void**>(0x522038)&&clouds().back(),
        "actual alarm reaction detour restores active peer danger after native effect clears");
    native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,0);
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:alarm-cancel@kit/bait");tick();alarmPeer();
    native<Interrupt>(0x431cc0)(second.value,&world,nullptr,0);
    check(PetAlarm::investigating(neighbor.value)&&world.lastMotion==*native<void**>(0x522038)&&clouds().back(),
        "ordinary alarm cancellation preserves active peer danger effects");
    native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,0);
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:danger-cancel@kit/bait");tick();alarmPeer();
    native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,0);
    check(!PetAlarm::investigating(neighbor.value)&&PetAlarm::active(second.value)
        &&world.lastMotion==*native<void**>(0x522038)&&clouds().back(),"danger cancellation preserves another neighbor's ordinary running alarm");
    tick();check(!world.lastMotion&&!clouds().back(),"last ordinary alarm reaction can clear the shared effect after danger ends");
    reset(neighbor.value);trigger(neighbor.value,L"danger2@10000@-1@0@manual:both-cancel@kit/bait");tick();alarmPeer();
    native<Interrupt>(0x431cc0)(neighbor.value,&world,nullptr,0);
    check(PetAlarm::active(second.value)&&world.lastMotion==*native<void**>(0x522038)&&clouds().back(),
        "sequential cancellation preserves the remaining ordinary alarm effect");
    native<Interrupt>(0x431cc0)(second.value,&world,nullptr,0);
    check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::active(second.value)
        &&field<unsigned>(second.value,0x38)==0&&!world.lastMotion&&!clouds().back(),
        "last ordinary alarm cancellation clears both shared effects after danger cancellation");
    PetAlarm::alarmReactionOriginal=reactionOriginal;
    reset(neighbor.value);unsigned motionBefore=world.motionChanges;
    trigger(neighbor.value,L"danger2@0@1@0@manual:once@kit/bait");tick();
    trigger(neighbor.value,L"danger2@0@1@0@manual:once@kit/bait");
    check(!PetAlarm::investigating(neighbor.value)&&world.motionChanges==motionBefore,"zero deadline calms immediately and finite quota is still consumed");
    stage="danger native XML conditions and Woody action";
    Ref baitName,bait,woodyName,woody;baitName.value=makeString(L"kit/bait");woodyName.value=makeString(L"woody");
    native<Lookup>(0x433030)(level.value,&bait.value,baitName.value);
    native<Lookup>(0x433030)(level.value,&woody.value,woodyName.value);
    place(bait.value,rooms[0].value,0);place(woody.value,rooms[0].value,0);
    reset(neighbor.value);native<Queue>(0x42f250)(second.value,routine.value,&world,false);
    applyInvestigationBoth(&world,"<?xml version='1.0'?><actor name='neighbor'><behavior name='danger'>"
        "<trigger object='kit/bait' position='house' type='once' time='0'/>"
        "</behavior></actor>",true);
    auto eventTick=[&]() { native<void(__thiscall*)(void*,void*)>(0x45cd40)(&events,&world); };
    eventTick();
    for(void* actor:{neighbor.value,second.value}) {
        auto* job=PetAlarm::investigating(actor);check(job&&job->danger&&job->time==0,"native house trigger delivers danger metadata to either neighbor");
    }
    tick();eventTick();
    check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),"native danger once condition remains spent after calming");
    ProbeJob idle;native<Queue>(0x42f250)(woody.value,&idle,&world,false);
    { Ref action;action.value=makeString(L"danger_change");
      check(PetAlarm::objectAction(&world,woody.value,bait.value,action.value),"native Woody action accepts danger notification metadata"); }
    unsigned elapsed=0;
    while(jobs(woody.value).size()>1&&elapsed<30) {
        ++elapsed;native<Update>(0x42f2d0)(woody.value,&world);eventTick();
        if(elapsed<7)check(!PetAlarm::investigating(second.value),"danger notification waits for object's own action duration");
    }
    auto* actionDanger=PetAlarm::investigating(second.value);
    check(elapsed>=7&&elapsed<30&&actionDanger&&actionDanger->danger&&actionDanger->time==5
        &&!PetAlarm::investigating(neighbor.value),"completed Woody action targets only neighbor2 danger with separate timer");
    for(unsigned i=0;i<5;++i)tick();
    check(!PetAlarm::investigating(second.value),"action-notified danger calms at its separate deadline");clearJobs(woody.value);
    clearJobs(neighbor.value);clearJobs(second.value);
    testAnger(world,level.value,neighbor.value,second.value,woody.value,routine.value,
        rooms[0].value,rooms[2].value,rooms[7].value,rooms[1].value);
    memcpy(native<void*>(0x457d80),oldRun,5);FlushInstructionCache(GetCurrentProcess(),native<void*>(0x457d80),5);
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) { void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next; }
    freeNative(head);PetAlarm::resetInvestigations(&world);claims[0]={};claims[1]={};
    check(world.references==1,"danger native jobs release world references");
}
