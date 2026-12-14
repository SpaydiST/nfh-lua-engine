#pragma once

static unsigned investigationRoutineRuns;
static unsigned investigationWorldDestructions;
static void* investigationPriorityTarget;
static bool investigationRoutineBeforeRemoval;
static bool __fastcall investigationRoutine(void*,void*,void*,void*) {
    ++investigationRoutineRuns;
    if(investigationPriorityTarget&&(field<unsigned>(investigationPriorityTarget,0x14)&0x20))investigationRoutineBeforeRemoval=true;
    return false;
}
static void __fastcall investigationWorldDestroyed(void*,void*) { ++investigationWorldDestructions; }
struct InvestigationEvents: PianoEvents {
    void* heads[3][8]{};
    InvestigationEvents() {
        for(unsigned i=0;i<3;++i) {
            heads[i][0]=heads[i][1]=heads[i];
            field<void*>(this,8+i*12)=heads[i];
        }
    }
    ~InvestigationEvents() {
        for(unsigned i=0;i<3;++i)for(void* node=heads[i][0];node!=heads[i];) {
            void* next=field<void*>(node,0);
            if(i==1)release(field<void*>(node,8));
            else native<void(__thiscall*)(void*)>(0x416bd0)(static_cast<BYTE*>(node)+8);
            freeNative(node);node=next;
        }
    }
};
static void applyInvestigationXml(void* world,const char* text,bool triggers=false) {
    FileSystem fs; Screen screen;
    fs.text=text;
    if(!triggers&&!StuckActions::actions.empty()) {
        auto aliases=SecondNeighborXml::expand(fs.text,SecondNeighborXml::Kind::Objects,false);
        auto generated=StuckActions::inject(aliases.text);
        fs.text=generated.text;
        for(size_t at=0;(at=fs.text.find("time=\"auto\"",at))!=std::string::npos;)
            fs.text.replace(at,11,"time=\"3\"");
    }
    Ref parser,list;
    reinterpret_cast<void**(__cdecl*)(void**,void*,void*)>(loader+0x5680)(&parser.value,&fs,&screen);
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&list.value);
    reinterpret_cast<void(__thiscall*)(void*,void*,const char*)>(loader+(triggers?0x50f0:0x4f70))(
        parser.value,list.value,triggers?"trigger.xml":"objects.xml");
    void* table[128]; for(auto& p:table)p=reinterpret_cast<void*>(&ignoreMessage);
    for(unsigned offset=0;offset<(GameBuild::b84?0x1b0u:0x1a8u);offset+=4) {
        void* fn=field<void*>(native<void*>(0x4e6cc8),offset);
        if(fn!=native<void*>(0x401000))table[offset/4]=fn;
    }
    BYTE receiver[0x18]{}; field<void*>(receiver,0)=table; field<void*>(receiver,0x14)=world;
    void* head=field<void*>(list.value,8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* message=field<void*>(node,8);
        method<bool(__thiscall*)(void*,void*)>(message,8)(message,receiver);
    }
    release(field<void*>(receiver,8));
}
// A scenario that exercises both actors must author both actor blocks. The
// production XML adapter intentionally performs no trigger inheritance.
static void applyInvestigationBoth(void* world,const char* text,bool triggers=false) {
    std::string source=text;
    if(triggers) {
        const size_t begin=source.find("<actor name='neighbor'>"),end=source.find("</actor>",begin);
        check(begin!=source.npos&&end!=source.npos,"fixture explicitly supplies two actor rule blocks");
        std::string second=source.substr(begin,end+8-begin);
        second.replace(13,8,"neighbor2");source+=second;
    }
    applyInvestigationXml(world,source.c_str(),triggers);
}
static void loadInvestigationObjects(void* world) {
    applyInvestigationXml(world,"<?xml version='1.0'?>\r\n<actor name='neighbor' gfx='neighbor' hotspot='0/0'>"
        "<speed name='mg0' speed='4' start='0' noise='0'/>"
        "<speed name='mg1' speed='8' start='8' noise='0'/>"
        "<speed name='mg2' speed='4' start='0' noise='0'/>"
        "<speed name='mg3' speed='8' start='8' noise='0'/>"
        "<speed name='mr0' speed='8' start='0' noise='0'/>"
        "<speed name='mr1' speed='18' start='8' noise='0'/>"
        "<speed name='mr2' speed='8' start='0' noise='0'/>"
        "<speed name='mr3' speed='18' start='8' noise='0'/>"
        "<action name='search' actor='neighbor' actoranim='search' actornextanim='ms2' time='3' noise='0'/>"
        "<action name='surprise' actor='neighbor' actoranim='surprise' actornextanim='ms3' time='2' noise='0'/></actor>"
        "<actor name='woody' gfx='woody' hotspot='0/0'>"
        "<speed name='mg1' speed='8' start='0' noise='0'/><speed name='mg3' speed='8' start='0' noise='0'/>"
        "<action name='fear1' actor='woody' actoranim='fear1' actornextanim='fear1_loop' time='2' noise='0'/>"
        "<action name='fear3' actor='woody' actoranim='fear3' actornextanim='fear3_loop' time='2' noise='0'/>"
        "<action name='kill1' actor='neighbor' actoranim='kill1' objanim='inv' time='4' noise='0'/>"
        "<action name='kill2' actor='neighbor' actoranim='kill2' objanim='inv' time='4' noise='0'/>"
        "<action name='kill3' actor='neighbor' actoranim='kill3' objanim='inv' time='4' noise='0'/>"
        "</actor>"
        "<object name='kit/bait' gfx='bait'><hotspot name='neighbor' offset='600/420'/>"
        "<hotspot name='woody' offset='600/420'/>"
        "<action name='change' actor='woody' time='7' behavior='investigate' behavioractor='neighbor' investigatetime='60'/>"
        "<action name='change2' actor='woody' time='7' behavior='investigate' behavioractor='neighbor2' investigatetime='61'/>"
        "<action name='danger_change' actor='woody' time='7' behavior='danger' behavioractor='neighbor2' dangertime='5' dangertype='1'/>"
        "<action name='anger_change' actor='woody' time='7' behavior='anger' behavioractor='neighbor2' angertime='5' angertype='1'/>"
        "</object>");
}
static void testInvestigate() {
    stage="native investigate walking and actor surprise";
    NativeStrings strings;
    Ref level,messages,roomName,room,otherRoomName,otherRoom,neighborName,secondName,neighbor,second,targetName,target,routine,woody;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world; field<void*>(&world,4)=level.value;
    InvestigationEvents events; field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value; field<unsigned>(&world,GameBuild::world(0x84))=2;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    StuckActions::actions={{L"woody",L"fear1"},{L"neighbor2",L"search"},{L"neighbor",L"search"}};
    loadInvestigationObjects(&world);
    roomName.value=makeString(L"kit"); neighborName.value=makeString(L"neighbor");
    secondName.value=makeString(L"neighbor2"); targetName.value=makeString(L"kit/bait");
    POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&low,&high);
    void** slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
    otherRoomName.value=makeString(L"lir");
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&otherRoom.value,&otherRoomName.value,&low,&high);
    slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&otherRoomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&otherRoom.value);
    native<Lookup>(0x433030)(level.value,&neighbor.value,neighborName.value);
    native<Lookup>(0x433030)(level.value,&second.value,secondName.value);
    native<Lookup>(0x433030)(level.value,&target.value,targetName.value);
    { Ref name;name.value=makeString(L"woody");native<Lookup>(0x433030)(level.value,&woody.value,name.value); }
    check(neighbor.value&&second.value&&target.value,"real transformed XML creates two actor templates and target");
    for(void* actor:{neighbor.value,second.value,target.value,woody.value}) {
        retain(room.value); field<void*>(actor,0x1c)=room.value;
        field<unsigned>(actor,0x14)|=0x20;
        field<int>(actor,0x28)=0;field<int>(actor,0x2c)=420;
    }
    field<int>(target.value,0x2c)=0; // Hotspot offsets are relative to the object's origin.
    { Ref action; action.value=makeString(L"surprise");
      check(PetAlarm::hasAction(neighbor.value,neighbor.value,action.value),"native action lookup uses actor name then action name");
    }
    native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,neighbor.value);
    native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,second.value);
    for(const auto& route:routines) {
        Ref job,behavior;
        native<Input>(route.factory)(&job.value,&world,0);
        const auto* p=PetAlarm::profile(job.value);
        check(p!=nullptr,"all16 stock routine factories have investigate callback profiles");
        field<unsigned>(job.value,PetAlarm::stateOf(p))=2;field<unsigned>(job.value,PetAlarm::resumeOf(p))=6;
        native<Queue>(0x42f250)(neighbor.value,job.value,&world,false);
        behavior.value=makeString(L"investigate@200@kit/bait");
        native<Trigger>(0x432320)(neighbor.value,&world,behavior.value,roomName.value,0x100);
        check(PetAlarm::investigating(neighbor.value)&&field<unsigned>(job.value,PetAlarm::stateOf(p))==6,
            "native dispatcher queues investigation and restores the profile's saved return");
        clearJobs(neighbor.value);
    }
    BYTE oldRun[5]; memcpy(oldRun,native<void*>(0x457d80),5);
    jump(native<BYTE*>(0x457d80),reinterpret_cast<void*>(&investigationRoutine));
    native<void**(__cdecl*)(void**)>(0x457ce0)(&routine.value);
    field<unsigned>(routine.value,0x14)=20;
    auto reset=[&](void* actor) {
        clearJobs(actor); claims[0]={};claims[1]={};
        field<int>(actor,0x28)=0;field<int>(actor,0x2c)=420;
        field<unsigned>(actor,0x38)=0;field<unsigned>(target.value,0x14)|=0x20;
        native<Queue>(0x42f250)(actor,routine.value,&world,false);
        investigationRoutineRuns=0;
    };
    auto trigger=[&](void* actor,const wchar_t* encoded) {
        Ref behavior; behavior.value=makeString(encoded);
        return native<Trigger>(0x432320)(actor,&world,behavior.value,roomName.value,0x100);
    };
    auto tick=[&](void* actor) {
        ++field<unsigned>(&world,GameBuild::world(0x58));
        native<void(__thiscall*)(void*)>(0x41b000)(&world);
        check(!context.actor,"world observer and actor update restore second-neighbor scope");
        (void)actor;
    };
    for(void* actor:{neighbor.value,second.value}) {
        reset(actor);
        check(trigger(actor,L"investigate@200@kit/bait"),"native dispatcher accepts new behavior for either neighbor");
        check(field<unsigned>(routine.value,0xc)==20,"investigation preserves piano remote checkpoint");
        auto* current=PetAlarm::investigating(actor); size_t pending=jobs(actor).size();
        trigger(actor,L"investigate@200@kit/bait");
        check(PetAlarm::investigating(actor)==current&&jobs(actor).size()==pending,"active investigation rejects duplicate event");
        bool walked=false,sawInspect=false;
        for(unsigned n=0;n<220&&PetAlarm::investigating(actor);++n) {
            tick(actor);
            if(field<int>(actor,0x28)>0&&field<int>(actor,0x28)<600) {
                walked=true; check(field<unsigned>(actor,0x38)==0,"approach keeps ordinary walk flag");
            }
            sawInspect|=pianoAnimation(actor)==L"surprise";
        }
        check(walked&&field<int>(actor,0x28)==600,"native point travel walks to target hotspot");
        if(!(sawInspect&&!PetAlarm::investigating(actor)&&investigationRoutineRuns>0))
            std::wcerr<<L"investigate debug actor="<<stringText(field<void*>(actor,4))<<L" anim="<<pianoAnimation(actor)
                <<L" inspected="<<sawInspect<<L" active="<<(PetAlarm::investigating(actor)!=nullptr)
                <<L" routine="<<investigationRoutineRuns<<L" jobs="<<jobs(actor).size()<<L"\n";
        check(sawInspect&&!PetAlarm::investigating(actor)&&investigationRoutineRuns>0,
            "arrival surprise completes and native routine resumes");
        reset(actor);
        field<unsigned>(actor,0x38)=2; // The interrupted routine was running.
        check(trigger(actor,L"investigate@200@kit/bait"),"running routine accepts investigation");
        for(unsigned n=0;n<260&&PetAlarm::investigating(actor);++n)tick(actor);
        check(!PetAlarm::investigating(actor),"investigation of a running actor finishes");
        check(field<unsigned>(actor,0x38)==2,"finished investigation restores the routine's running speed");
        reset(actor);
        check(trigger(actor,L"investigate@200@kit/bait"),"missing-target scenario accepted");
        tick(actor);tick(actor);tick(actor);
        int stopped=field<int>(actor,0x28);
        field<unsigned>(target.value,0x14)&=~0x20u;
        bool sawSurprise=false;
        for(unsigned n=0;n<15&&PetAlarm::investigating(actor);++n) { tick(actor); sawSurprise|=pianoAnimation(actor)==L"surprise"; }
        check(sawSurprise&&field<int>(actor,0x28)==stopped,"disappearing target cancels walk and runs local actor surprise");
        check(!PetAlarm::investigating(actor)&&investigationRoutineRuns>0,"target loss returns to routine");
        reset(actor);
        check(trigger(actor,L"investigate@5@kit/bait"),"timed investigation accepted");
        for(unsigned n=0;n<4;++n)tick(actor);
        check(PetAlarm::investigating(actor)&&!PetAlarm::investigating(actor)->failed,"deadline does not expire before exact game tick");
        stopped=field<int>(actor,0x28);sawSurprise=false;
        for(unsigned n=0;n<15&&PetAlarm::investigating(actor);++n) { tick(actor); sawSurprise|=pianoAnimation(actor)==L"surprise"; }
        check(sawSurprise&&field<int>(actor,0x28)==stopped,"deadline cancels current approach and searches in place");
        reset(actor); check(trigger(actor,L"investigate@0@missing"),"missing target at acceptance is a valid investigation failure");
        sawSurprise=false;
        for(unsigned n=0;n<15&&PetAlarm::investigating(actor);++n) { tick(actor); sawSurprise|=pianoAnimation(actor)==L"surprise"; }
        check(sawSurprise&&field<int>(actor,0x28)==0,"explicit zero and absent target surprise without moving");
        clearJobs(actor);
    }
    stage="investigate with an authored path carrier on neighbor2";
    {
        pathStore.clear();pathStore.world=&world;pathStore.level=field<void*>(&world,4);pathStore.loaded=true;
        std::string pathError;
        check(PathXml::parse("<neighbor_path version='1' level='custom_path'><actor name='neighbor2' loop='true'><wait time='5000'/></actor></neighbor_path>",
            L"custom_path",pathStore.config,pathError),"investigate path parses");
        void* actor=second.value;
        reset(actor);clearJobs(actor);
        check(ensurePathCarrier(&world,actor)!=nullptr,"neighbor2 receives the authored path carrier");
        for(unsigned n=0;n<5;++n)tick(actor);
        check(trigger(actor,L"investigate@200@kit/bait"),"path-driven neighbor2 accepts investigation");
        bool walked=false,sawInspect=false;
        for(unsigned n=0;n<260&&PetAlarm::investigating(actor);++n) {
            tick(actor);
            walked|=field<int>(actor,0x28)>0&&field<int>(actor,0x28)<600;
            sawInspect|=pianoAnimation(actor)==L"surprise";
        }
        check(walked&&sawInspect&&!PetAlarm::investigating(actor)&&field<int>(actor,0x28)==600,"path-driven neighbor2 walks, inspects and finishes");
        for(unsigned n=0;n<20;++n)tick(actor);
        check(hasNativeRoutine(actor)&&!jobs(actor).empty(),"authored path carrier survives the investigation");
        pathStore.clear();clearJobs(actor);
    }
    stage="native investigate XML conditions and action notification";
    auto eventTick=[&]() { native<void(__thiscall*)(void*,void*)>(0x45cd40)(&events,&world); };
    auto targetRoom=[&](Ref& value) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(target.value,0x1c),&value.value);
    };
    reset(neighbor.value);reset(second.value);targetRoom(otherRoom);
    applyInvestigationXml(&world,"<?xml version='1.0'?><triggers>"
        "<actor name='neighbor'><behavior name='investigate'><trigger object='kit/bait' position='room' type='once' time='71'/></behavior></actor>"
        "</triggers>",true);
    check(field<unsigned>(&events,0xc)==1,"game trigger.xml registers only the authored first actor, no implicit neighbor2 copy");
    applyInvestigationXml(&world,"<?xml version='1.0'?><triggers>"
        "<actor name='neighbor2'><behavior name='danger'><trigger object='kit/bait' position='house' type='once' time='72'/></behavior></actor>"
        "</triggers>",true);
    eventTick();
    check(!PetAlarm::investigating(neighbor.value)&&PetAlarm::investigating(second.value)
        &&PetAlarm::investigating(second.value)->danger&&PetAlarm::investigating(second.value)->time==72,
        "neighbor2 own house rule fires while the first neighbor's room condition remains false");
    clearJobs(second.value);targetRoom(room);eventTick();
    check(PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value)
        &&PetAlarm::investigating(neighbor.value)->time==71,
        "first neighbor gets his own investigate; second neighbor's consumed quota is independent");
    clearJobs(neighbor.value);
    const unsigned independentRuleCount=field<unsigned>(&events,0xc);
    reset(neighbor.value);reset(second.value);targetRoom(otherRoom);
    applyInvestigationBoth(&world,"<?xml version='1.0'?>\r\n<actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='kit/bait' position='room' type='once' time='80'></trigger>"
        "</behavior></actor>",true);
    check(field<unsigned>(&events,0xc)==independentRuleCount+2,"real trigger XML registers separately authored conditions for both neighbors");
    eventTick();
    check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value)
        &&field<unsigned>(&events,0xc)==independentRuleCount+2,"native room condition remains pending across different rooms");
    targetRoom(room);eventTick();
    for(void* actor:{neighbor.value,second.value}) {
        auto* job=PetAlarm::investigating(actor);
        check(job&&job->time==80&&job->target.value==target.value,"native room event delivers encoded target and deadline");
        clearJobs(actor);
    }
    check(field<unsigned>(&events,0xc)==independentRuleCount+2,"once conditions stay registered for mod-owned acceptance quotas");
    reset(neighbor.value);reset(second.value);eventTick();
    check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),"spent once quota rejects subsequent native deliveries");
    reset(neighbor.value);reset(second.value);targetRoom(otherRoom);
    applyInvestigationBoth(&world,"<?xml version='1.0'?>\r\n<actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='kit/bait' position='house' type='once' time='90'/>"
        "</behavior></actor>",true);
    eventTick();
    for(void* actor:{neighbor.value,second.value}) {
        auto* job=PetAlarm::investigating(actor);
        check(job&&job->time==90,"native house condition delivers investigation across different rooms");
        clearJobs(actor);
    }
    check(field<unsigned>(&events,0xc)==independentRuleCount+4,"house once quota is independent of the previous room rule");
    targetRoom(room);
    for(unsigned which=0;which<2;++which) {
        reset(neighbor.value);reset(second.value);clearJobs(woody.value);
        // A fixture idle anchor avoids entering the player's UI input loop
        // after the native object action finishes. Action/event code is native.
        ProbeJob idle;
        native<Queue>(0x42f250)(woody.value,&idle,&world,false);
        Ref action;action.value=makeString(which?L"change2":L"change");
        check(PetAlarm::objectAction(&world,woody.value,target.value,action.value),"native Woody action is loaded with investigate metadata");
        unsigned elapsed=0;
        while(jobs(woody.value).size()>1&&elapsed<30) {
            ++elapsed;native<Update>(0x42f2d0)(woody.value,&world);eventTick();
            if(elapsed<7)check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),
                "object action retains its own native duration before behavior notification");
        }
        void* actor=which?second.value:neighbor.value;
        void* peer=which?neighbor.value:second.value;
        auto* job=PetAlarm::investigating(actor);
        check(elapsed>=7&&elapsed<30&&job&&job->time==60+which&&job->target.value==target.value
            &&!PetAlarm::investigating(peer),"native completed object action notifies exactly its selected neighbor");
        clearJobs(neighbor.value);clearJobs(second.value);clearJobs(woody.value);
    }
    stage="investigate quotas, room visits and surprise-only destruction";
    auto complete=[&](void* actor,std::vector<std::wstring>* animations=nullptr) {
        for(unsigned n=0;n<250&&PetAlarm::investigating(actor);++n) {
            tick(actor);if(animations)animations->push_back(pianoAnimation(actor));
        }
        check(!PetAlarm::investigating(actor),"investigation finishes without accumulating jobs");
    };
    auto actorRoom=[&](void* actor,Ref& where) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(actor,0x1c),&where.value);
    };
    reset(neighbor.value);reset(second.value);
    applyInvestigationBoth(&world,"<?xml version='1.0'?><actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='kit/bait' position='nearobj' type='always'/>"
        "</behavior></actor>",true);
    eventTick();check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),
        "native nearobj condition rejects an actor far from the target");
    for(void* actor:{neighbor.value,second.value})field<int>(actor,0x28)=600;
    eventTick();
    check(PetAlarm::investigating(neighbor.value)&&PetAlarm::investigating(second.value),"native nearobj starts surprise for either nearby neighbor");
    complete(neighbor.value);complete(second.value);eventTick();
    check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),"nearobj always never loops surprise during the same room visit");
    actorRoom(neighbor.value,otherRoom);tick(neighbor.value);eventTick();actorRoom(neighbor.value,room);eventTick();
    check(PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),"nearobj always rearms only after leaving and returning");
    complete(neighbor.value);
    reset(neighbor.value);reset(second.value);
    applyInvestigationBoth(&world,"<?xml version='1.0'?><actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='kit/bait' position='room' type='3' time='0'/>"
        "</behavior></actor>",true);
    eventTick();
    check(PetAlarm::investigating(neighbor.value)&&PetAlarm::investigating(second.value),"numeric native XML condition reaches each neighbor");
    auto* current=PetAlarm::investigating(neighbor.value);
    eventTick();check(current==PetAlarm::investigating(neighbor.value),"busy native repeated events do not spend extra quota");
    complete(neighbor.value);complete(second.value);
    eventTick();check(!PetAlarm::investigating(neighbor.value)&&!PetAlarm::investigating(second.value),
        "room condition fires once during a continuous room visit");
    for(unsigned visit=2;visit<=4;++visit) {
        actorRoom(neighbor.value,otherRoom);tick(neighbor.value);eventTick();
        actorRoom(neighbor.value,room);eventTick();
        check((PetAlarm::investigating(neighbor.value)!=nullptr)==(visit<=3),"room re-entry rearms only while numeric quota remains");
        check(!PetAlarm::investigating(second.value),"peer remaining in the room has no repeated approach");
        complete(neighbor.value);
    }
    actorRoom(second.value,otherRoom);tick(second.value);actorRoom(second.value,room);eventTick();
    check(PetAlarm::investigating(second.value)&&!PetAlarm::investigating(neighbor.value),"neighbor2 retains its own remaining quota");
    complete(second.value);clearJobs(neighbor.value);clearJobs(second.value);
    reset(neighbor.value);
    trigger(neighbor.value,L"investigate2@0@0@0@manual:disabled@kit/bait");
    check(!PetAlarm::investigating(neighbor.value),"zero quota never creates an investigation");
    const wchar_t* unlimited=L"investigate2@0@-1@0@manual:always@kit/bait";
    for(unsigned n=0;n<4;++n) {
        trigger(neighbor.value,unlimited);check(PetAlarm::investigating(neighbor.value)!=nullptr,"always quota stays available");
        complete(neighbor.value);check((field<unsigned>(target.value,0x14)&0x20)!=0,"always without destroy keeps its target");
    }
    clearJobs(neighbor.value);reset(neighbor.value);
    trigger(neighbor.value,L"investigate2@0@-1@2@manual:always-destroy@kit/bait");
    check(PetAlarm::investigating(neighbor.value)!=nullptr,"always+destroy starts an investigation");
    complete(neighbor.value);
    check(!(field<unsigned>(target.value,0x14)&0x20),"always+destroy removes its target after the reaction");
    field<unsigned>(target.value,0x14)|=0x20;
    clearJobs(neighbor.value);reset(neighbor.value);
    trigger(neighbor.value,L"investigate2@200@1@2@manual:success@kit/bait");
    complete(neighbor.value);
    check(!(field<unsigned>(target.value,0x14)&0x20),"successful final arrival reacts then destroys before resuming routine");
    field<unsigned>(target.value,0x14)|=0x20;
    applyInvestigationBoth(&world,"<?xml version='1.0'?><object name='kit/cleanup' gfx='bait'>"
        "<hotspot name='neighbor' offset='600/420'/>"
        "<action name='destroy' actor='neighbor' actoranim='shout1' actornextanim='ms0' time='22' noise='2'/></object>"
        "<object name='kit/fallback' gfx='bait'><hotspot name='neighbor' offset='600/420'/></object>"
        "<object name='kit/replaced' gfx='bait'><hotspot name='neighbor' offset='600/420'/></object>");
    Ref cleanupName,cleanup,fallbackName,fallback,replacedName,replaced;
    cleanupName.value=makeString(L"kit/cleanup");fallbackName.value=makeString(L"kit/fallback");replacedName.value=makeString(L"kit/replaced");
    native<Lookup>(0x433030)(level.value,&cleanup.value,cleanupName.value);
    native<Lookup>(0x433030)(level.value,&fallback.value,fallbackName.value);
    native<Lookup>(0x433030)(level.value,&replaced.value,replacedName.value);
    for(void* object:{cleanup.value,fallback.value,replaced.value}) {
        check(object!=nullptr,"destruction fixture object exists");
        retain(room.value);field<void*>(object,0x1c)=room.value;field<unsigned>(object,0x14)|=0x20;
    }
    clearJobs(neighbor.value);reset(neighbor.value);clearJobs(second.value);
    const wchar_t* finite=L"investigate2@0@3@2@manual:cleanup@kit/cleanup";
    for(unsigned n=1;n<=2;++n) {
        trigger(neighbor.value,finite);complete(neighbor.value);
        check((field<unsigned>(cleanup.value,0x14)&0x20)!=0,"finite target survives before the last accepted surprise");
    }
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(second.value,0x30),&cleanupName.value);
    trigger(neighbor.value,finite);
    for(unsigned n=0;n<12;++n)tick(neighbor.value);
    check(PetAlarm::investigating(neighbor.value)&&(field<unsigned>(cleanup.value,0x14)&0x20)
        &&pianoAnimation(neighbor.value)!=L"shout1","destruction waits while peer still interacts with the object");
    release(field<void*>(second.value,0x30));field<void*>(second.value,0x30)=nullptr;
    std::vector<std::wstring> animations;
    complete(neighbor.value,&animations);
    check(std::find(animations.begin(),animations.end(),L"shout1")!=animations.end()
        &&!(field<unsigned>(cleanup.value,0x14)&0x20),"final surprise runs custom object destroy before native removal");
    check(field<int>(neighbor.value,0x28)==0,"timeout cleanup does not teleport the neighbor to the object");
    trigger(neighbor.value,finite);check(!PetAlarm::investigating(neighbor.value),"spent finite quota rejects a fourth event");
    clearJobs(neighbor.value);reset(neighbor.value);animations.clear();
    trigger(neighbor.value,L"investigate2@0@1@2@manual:fallback@kit/fallback");
    complete(neighbor.value,&animations);
    check(std::find(animations.begin(),animations.end(),L"use_mid")!=animations.end()
        &&!(field<unsigned>(fallback.value,0x14)&0x20),"missing object destroy uses private actor use_mid then removes target");
    clearJobs(neighbor.value);reset(neighbor.value);
    trigger(neighbor.value,L"investigate2@0@1@2@manual:replaced@kit/replaced");tick(neighbor.value);
    Ref replacement;replacement.value=makeActor(level.value,replacedName.value);
    retain(room.value);field<void*>(replacement.value,0x1c)=room.value;field<unsigned>(replacement.value,0x14)|=0x20;
    complete(neighbor.value);
    check((field<unsigned>(replacement.value,0x14)&0x20)!=0,"replacement object with the same name is never destroyed");
    // destroy="<name>": the final surprise swaps the target for a named object
    // through the native replace effect (OffsetFix hooks that same path).
    applyInvestigationBoth(&world,"<?xml version='1.0'?><object name='kit/swapfrom' gfx='bait'>"
        "<hotspot name='neighbor' offset='600/420'/></object>"
        "<object name='kit/swapkeep' gfx='bait'><hotspot name='neighbor' offset='600/420'/></object>"
        "<object name='kit/swapto' gfx='bait'><hotspot name='neighbor' offset='600/420'/></object>");
    Ref swapFromName,swapFrom,swapKeepName,swapKeep,swapToName,swapTo;
    swapFromName.value=makeString(L"kit/swapfrom");swapKeepName.value=makeString(L"kit/swapkeep");swapToName.value=makeString(L"kit/swapto");
    native<Lookup>(0x433030)(level.value,&swapFrom.value,swapFromName.value);
    native<Lookup>(0x433030)(level.value,&swapKeep.value,swapKeepName.value);
    native<Lookup>(0x433030)(level.value,&swapTo.value,swapToName.value);
    check(swapFrom.value&&swapKeep.value&&swapTo.value,"replacement fixture objects exist");
    for(void* object:{swapFrom.value,swapKeep.value}) {
        retain(room.value);field<void*>(object,0x1c)=room.value;field<unsigned>(object,0x14)|=0x20;
    }
    clearJobs(neighbor.value);reset(neighbor.value);
    InvestigateXml::rememberReplacement<wchar_t>(0,1001,L"kit/swapto");
    trigger(neighbor.value,L"investigate2@0@1@10@0:1001@kit/swapfrom");
    complete(neighbor.value);
    for(unsigned n=0;n<8;++n)tick(neighbor.value);
    check(!(field<unsigned>(swapFrom.value,0x14)&0x20)&&(field<unsigned>(swapTo.value,0x14)&0x20)!=0,
        "destroy=name replaces the target with the named object");
    clearJobs(neighbor.value);reset(neighbor.value);
    InvestigateXml::rememberReplacement<wchar_t>(0,1002,L"kit/nothere");
    trigger(neighbor.value,L"investigate2@0@1@10@0:1002@kit/swapkeep");
    complete(neighbor.value);
    check((field<unsigned>(swapKeep.value,0x14)&0x20)!=0,"missing replacement leaves the target in place");
    // reaction="<action>": the arrival plays that neighbor action instead of surprise.
    applyInvestigationBoth(&world,"<?xml version='1.0'?><object name='kit/react' gfx='bait'>"
        "<hotspot name='neighbor' offset='600/420'/></object>"
        "<actor name='neighbor' gfx='neighbor' hotspot='0/0'>"
        "<action name='dirty_react' actor='neighbor' actoranim='shout0' actornextanim='ms0' time='2' noise='0'/></actor>");
    Ref reactName,react;reactName.value=makeString(L"kit/react");
    native<Lookup>(0x433030)(level.value,&react.value,reactName.value);
    check(react.value!=nullptr,"reaction fixture object exists");
    retain(room.value);field<void*>(react.value,0x1c)=room.value;field<unsigned>(react.value,0x14)|=0x20;
    clearJobs(neighbor.value);reset(neighbor.value);animations.clear();
    InvestigateXml::rememberReaction<wchar_t>(0,2001,L"dirty_react");
    trigger(neighbor.value,L"investigate2@0@1@16@0:2001@kit/react");
    complete(neighbor.value,&animations);
    check(std::find(animations.begin(),animations.end(),L"shout0")!=animations.end()
        &&std::find(animations.begin(),animations.end(),L"surprise")==animations.end(),"reaction=action replaces the stock surprise");
    clearJobs(neighbor.value);reset(neighbor.value);animations.clear();
    InvestigateXml::rememberReaction<wchar_t>(0,2002,L"no_such_action");
    trigger(neighbor.value,L"investigate2@0@1@16@0:2002@kit/react");
    complete(neighbor.value,&animations);
    check(std::find(animations.begin(),animations.end(),L"surprise")!=animations.end(),"missing reaction action falls back to surprise");
    // Stock dirty_microwave: reaction="<action>" swaps the doubletake names only
    // while the native sequence is being built, then restores them.
    void* doubletakeA=*native<void**>(0x5244ec);void* doubletakeB=*native<void**>(0x5244b4);
    void* seenA=nullptr;void* seenB=nullptr;
    InvestigateXml::rememberDirtyReaction<wchar_t>(std::wstring());
    PetAlarm::withDirtyReaction(neighbor.value,[&] { seenA=*native<void**>(0x5244ec);seenB=*native<void**>(0x5244b4); });
    check(seenA==doubletakeA&&seenB==doubletakeB,"dirty microwave keeps the stock doubletake without a reaction attribute");
    InvestigateXml::rememberDirtyReaction<wchar_t>(std::wstring(L"dirty_react"));
    PetAlarm::withDirtyReaction(neighbor.value,[&] { seenA=*native<void**>(0x5244ec);seenB=*native<void**>(0x5244b4); });
    check(seenA!=doubletakeA&&seenA==seenB&&pathString(seenA)==L"dirty_react","dirty microwave build uses the chosen neighbor action");
    check(*native<void**>(0x5244ec)==doubletakeA&&*native<void**>(0x5244b4)==doubletakeB,"stock doubletake names are restored afterwards");
    InvestigateXml::rememberDirtyReaction<wchar_t>(std::wstring(L"no_such_action"));
    PetAlarm::withDirtyReaction(neighbor.value,[&] { seenA=*native<void**>(0x5244ec); });
    check(seenA==doubletakeA,"missing reaction action keeps the stock doubletake");
    InvestigateXml::rememberDirtyReaction<wchar_t>(std::wstring());
    applyInvestigationBoth(&world,"<?xml version='1.0'?><object name='anc/mum_smeared' gfx='anc/mum_smeared'>"
        "<hotspot name='woody' offset='455/390'/><hotspot name='neighbor' offset='435/390'/>"
        "<action name='clean' actor='neighbor' actoranim='idle2' actornextanim='ms0' time='4' noise='0'/>"
        "<action name='destroy' actor='neighbor' actoranim='shout1' time='22' noise='2'/></object>");
    Ref mumName,mum;mumName.value=makeString(L"anc/mum_smeared");
    native<Lookup>(0x433030)(level.value,&mum.value,mumName.value);
    retain(room.value);field<void*>(mum.value,0x1c)=room.value;field<unsigned>(mum.value,0x14)|=0x20;
    field<int>(mum.value,0x2c)=30;
    clearJobs(second.value);reset(neighbor.value);animations.clear();
    investigationPriorityTarget=mum.value;investigationRoutineBeforeRemoval=false;
    trigger(neighbor.value,L"investigate2@200@1@2@manual:mum-once@anc/mum_smeared");
    complete(neighbor.value,&animations);investigationPriorityTarget=nullptr;
    check(std::find(animations.begin(),animations.end(),L"surprise")!=animations.end()
        &&std::find(animations.begin(),animations.end(),L"shout1")!=animations.end()
        &&!(field<unsigned>(mum.value,0x14)&0x20),"actual mum_smeared XML once reacts, runs its destroy action and removes object");
    check(!investigationRoutineBeforeRemoval&&investigationRoutineRuns>0,"old routine cannot run before mum_smeared final removal");
    reset(neighbor.value);field<unsigned>(target.value,0x14)&=~0x20u;
    field<unsigned>(mum.value,0x14)|=0x20;field<int>(neighbor.value,0x28)=435;actorRoom(second.value,otherRoom);
    applyInvestigationBoth(&world,"<?xml version='1.0'?><actor name='neighbor'><behavior name='investigate'>"
        "<trigger object='anc/mum_smeared' position='nearobj' type='once' destroy='true' time='200'/>"
        "</behavior></actor>",true);
    eventTick();auto* mumJob=PetAlarm::investigating(neighbor.value);
    check(mumJob&&mumJob->target.value==mum.value&&mumJob->destroyAfterReaction&&!PetAlarm::investigating(second.value),
        "actual nearobj once XML accepts nearby mum_smeared and arms final cleanup");
    complete(neighbor.value);eventTick();
    check(!(field<unsigned>(mum.value,0x14)&0x20)&&!PetAlarm::investigating(neighbor.value),
        "native nearobj mum_smeared reacts and disappears exactly once");
    clearJobs(neighbor.value);reset(neighbor.value);
    const wchar_t* resetRule=L"investigate2@0@1@0@manual:reset@kit/bait";
    trigger(neighbor.value,resetRule);complete(neighbor.value);trigger(neighbor.value,resetRule);
    check(!PetAlarm::investigating(neighbor.value),"quota remains exhausted until level lifecycle resets it");
    field<unsigned>(&world,GameBuild::world(0x58))=0;trigger(neighbor.value,resetRule);
    check(PetAlarm::investigating(neighbor.value)!=nullptr,"restored earlier game tick starts a fresh quota session");
    complete(neighbor.value);clearJobs(neighbor.value);
    stage="native Stuck nearobj and room events, uninterruptible action and rearming";
    native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,woody.value);
    auto stuckPlaying=[&](void* who) {
        for(const auto& state:PetAlarm::investigationWorlds)if(state.world==&world)
            for(const auto& actor:state.actors)if(actor.actor==who)
                for(const auto& use:actor.rules)if(use.activeJob&&PetAlarm::queuedJob(who,use.activeJob.get()))return true;
        return false;
    };
    clearJobs(neighbor.value);clearJobs(second.value);clearJobs(woody.value);
    field<unsigned>(target.value,0x14)|=0x20;
    for(void* who:{neighbor.value,second.value,woody.value})
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(who,0x1c),&room.value);
    field<int>(woody.value,0x28)=600;
    StuckActions::actions={{L"woody",L"fear1"},{L"neighbor2",L"search"}};

    auto hasStuckAction=[&](void* actor,const wchar_t* actorName,const wchar_t* animation) {
        Ref action; const auto name=StuckActions::actionName(actorName,animation);
        action.value=makeString(name.c_str()); return PetAlarm::hasAction(actor,actor,action.value);
    };
    check(hasStuckAction(woody.value,L"woody",L"fear1")
        &&hasStuckAction(second.value,L"neighbor2",L"search"),
        "loader injects synthetic per-actor stuck animation actions into native templates");
    applyInvestigationXml(&world,"<?xml version='1.0'?><triggers>"
        "<actor name='woody'><behavior name='stuck' anims='fear1'>"
        "<trigger object='kit/bait' position='nearobj' type='always'/>"
        "</behavior></actor>"
        "<actor name='neighbor2'><behavior name='stuck' anims='search'>"
        "<trigger object='kit/bait' position='room' type='always'/>"
        "</behavior></actor></triggers>",true);
    const unsigned stuckEventCount=field<unsigned>(&events,0xc);
    check(stuckEventCount>=2,"native trigger.xml registers Woody nearobj and neighbor2 room stuck events");
    eventTick();
    auto woodyStuckJobs=jobs(woody.value),secondStuckJobs=jobs(second.value);
    check(woodyStuckJobs.size()==1&&secondStuckJobs.size()==1,
        "native EventManager delivers the nearobj and room stuck rules to their authored actors");
    void* woodyStuckJob=woodyStuckJobs[0]; void* secondStuckJob=secondStuckJobs[0];
    check(field<BYTE>(woodyStuckJob,4)==0&&field<BYTE>(secondStuckJob,4)==0,
        "both native stuck animation jobs are marked uninterruptible");
    eventTick();
    check(jobs(woody.value).size()==1&&jobs(woody.value)[0]==woodyStuckJob
        &&jobs(second.value).size()==1&&jobs(second.value)[0]==secondStuckJob,
        "repeated native events preserve each active stuck action without queuing duplicates");
    native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x431cc0)(woody.value,&world,nullptr,2);
    native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x431cc0)(second.value,&world,nullptr,2);
    check(jobs(woody.value).size()==1&&jobs(woody.value)[0]==woodyStuckJob
        &&jobs(second.value).size()==1&&jobs(second.value)[0]==secondStuckJob,
        "native priority-two interruption cannot cancel either stuck action");
    for(unsigned n=0;n<80&&(stuckPlaying(woody.value)||stuckPlaying(second.value));++n)tick(woody.value);
    check(!stuckPlaying(woody.value)&&!stuckPlaying(second.value),
        "native stuck animation jobs complete and release their actor queues");
    eventTick();
    check(!stuckPlaying(woody.value)&&!stuckPlaying(second.value),
        "nearobj and room stuck events do not repeat while actors remain inside their conditions");
    field<int>(woody.value,0x28)=0;
    tick(woody.value);eventTick();
    check(!stuckPlaying(woody.value),"same-room movement outside the nearobj threshold does not deliver Woody's event");
    field<unsigned>(target.value,0x14)|=0x20;
    for(void* who:{neighbor.value,second.value,woody.value})
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(who,0x1c),&room.value);
    field<int>(woody.value,0x28)=600;eventTick();
    check(stuckPlaying(woody.value),
        "Woody's nearobj stuck event rearms after he leaves the same-room threshold");
    for(unsigned n=0;n<80&&stuckPlaying(woody.value);++n)tick(woody.value);
    check(!stuckPlaying(woody.value),"rearmed Woody action completes natively");
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(second.value,0x1c),&otherRoom.value);
    tick(second.value);eventTick();
    check(!stuckPlaying(second.value),"neighbor2 room stuck event stays quiet after leaving its target room");
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(second.value,0x1c),&room.value);
    eventTick();
    check(jobs(second.value).size()==1&&field<BYTE>(jobs(second.value)[0],4)==0,
        "neighbor2 room stuck event rearms after room reentry");
    for(unsigned n=0;n<80&&stuckPlaying(second.value);++n)tick(second.value);
    check(!stuckPlaying(second.value),"rearmed neighbor2 action completes natively");
    eventTick();
    check(!stuckPlaying(woody.value)&&!stuckPlaying(second.value),
        "both stuck events stay consumed during their continuous nearobj and room visits");
    Ref ordinaryStuck;ordinaryStuck.value=makeString(L"stuck2@1@1@test:ordinary@search@kit/bait");
    PetAlarm::alarmDeliveryHook(neighbor.value,nullptr,&world,ordinaryStuck.value,roomName.value,0x100);
    check(jobs(neighbor.value).size()==1&&field<BYTE>(jobs(neighbor.value)[0],4)==0,
        "ordinary neighbor receives its own protected stuck action");
    for(unsigned n=0;n<80&&stuckPlaying(neighbor.value);++n)tick(neighbor.value);
    PetAlarm::alarmDeliveryHook(neighbor.value,nullptr,&world,ordinaryStuck.value,roomName.value,0x100);
    check(!stuckPlaying(neighbor.value),"ordinary neighbor stuck once quota cannot replay");
    stage="stuck with an authored path carrier on neighbor2";
    {
        pathStore.clear();pathStore.world=&world;pathStore.level=field<void*>(&world,4);pathStore.loaded=true;
        std::string pathError;
        check(PathXml::parse("<neighbor_path version='1' level='custom_path'><actor name='neighbor2' loop='true'><wait time='5000'/></actor></neighbor_path>",
            L"custom_path",pathStore.config,pathError),"stuck path parses");
        void* actor=second.value;
        clearJobs(actor);
        check(ensurePathCarrier(&world,actor)!=nullptr,"neighbor2 receives the carrier before stuck");
        for(unsigned n=0;n<5;++n)tick(actor);
        Ref pathStuck;pathStuck.value=makeString(L"stuck2@1@1@test:path2@search@kit/bait");
        PetAlarm::alarmDeliveryHook(actor,nullptr,&world,pathStuck.value,roomName.value,0x100);
        check(stuckPlaying(actor),"neighbor2 with a path carrier plays its stuck action");
        for(unsigned n=0;n<80&&stuckPlaying(actor);++n)tick(actor);
        check(!stuckPlaying(actor),"stuck action on the path-driven neighbor2 completes");
        check(hasNativeRoutine(actor)&&!jobs(actor).empty(),"carrier survives the stuck action");
        clearJobs(actor);pathStore.clear();
    }
    StuckActions::actions.clear();
    auto originalDestroy=PetAlarm::worldDestroyOriginal;
    PetAlarm::worldDestroyOriginal=reinterpret_cast<PetAlarm::WorldUpdate>(&investigationWorldDestroyed);
    PetAlarm::worldDestroyHook(&world,nullptr);PetAlarm::worldDestroyOriginal=originalDestroy;
    check(investigationWorldDestructions==1&&PetAlarm::investigationWorlds.empty(),"world teardown hook clears quotas and forwards native destruction");
    memcpy(native<void*>(0x457d80),oldRun,5);FlushInstructionCache(GetCurrentProcess(),native<void*>(0x457d80),5);
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) {
        void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next;
    }
    freeNative(head);PetAlarm::resetInvestigations(&world);
    check(world.references==1,"investigate fixture releases world references");
}
