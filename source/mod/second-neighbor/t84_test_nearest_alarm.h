#pragma once

struct AlarmWait {
    virtual void addRef(){++refs;}
    virtual void dropRef(){--refs;}
    virtual bool run(void*,void*){return false;}
    virtual void** interrupt(void** out,void*,void*){++interrupted;*out=nullptr;return out;}
    virtual void trigger(void*,void*,void*,void*,unsigned){}
    virtual bool accepts(void*,void*,void*,void*,unsigned){return false;}
    BYTE interruptible=1,pad[3]{};unsigned priority=2,refs=1,interrupted=0;
};
struct NearestAlarmFixture {
    NativeStrings strings;
    Ref level,messages,names[4],rooms[4],first,second,bait,routinesForActors[2],doorIn,doorOut;
    PianoWorld world;
    InvestigationEvents events;
    unsigned initialState=2;
    NearestAlarmFixture() {
        native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
        field<void*>(&world,4)=level.value;field<void*>(&world,0x10)=&events;
        reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
        field<void*>(&world,8)=messages.value;field<unsigned>(&world,GameBuild::world(0x84))=2;
        field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
        loadInvestigationObjects(&world);
        const wchar_t* text[]={L"kit",L"lir",L"anc",L"isolated"};
        for(unsigned i=0;i<4;++i) {
            names[i].value=makeString(text[i]);POINT low{0,420},high{800,420};
            native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&rooms[i].value,&names[i].value,&low,&high);
            auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&names[i].value);
            native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&rooms[i].value);
        }
        auto lookup=[&](Ref& out,const wchar_t* text){Ref name;name.value=makeString(text);native<Lookup>(0x433030)(level.value,&out.value,name.value);};
        lookup(first,L"neighbor");lookup(second,L"neighbor2");lookup(bait,L"kit/bait");
        place(first.value,0,100);place(second.value,0,500);place(bait.value,0,700);
        applyInvestigationXml(&world,"<?xml version='1.0'?>"
            "<door name='lir/kit' gfx='door'><hotspot name='neighbor' offset='0/0'/>"
            "<hotspot name='neighbor_out' offset='0/0'/></door>"
            "<door name='kit/lir' gfx='door'><hotspot name='neighbor' offset='0/0'/>"
            "<hotspot name='neighbor_out' offset='0/0'/></door>");
        lookup(doorIn,L"lir/kit");lookup(doorOut,L"kit/lir");place(doorIn.value,1,0);place(doorOut.value,0,100);
        native<void(__thiscall*)(void*,void*,void*,void*,int)>(0x435f30)(rooms[1].value,names[0].value,
            field<void*>(doorIn.value,4),field<void*>(doorOut.value,4),100);
        setup(0x457ce0);
    }
    void place(void* actor,unsigned room,int x) {
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(actor,0x1c),&rooms[room].value);
        field<unsigned>(actor,0x14)|=0x20;field<int>(actor,0x28)=x;field<int>(actor,0x2c)=420;
    }
    void setup(DWORD factory) {
        PetAlarm::resetNearestAlarms(&world);
        initialState=2;
        for(unsigned i=0;i<2;++i) {
            void* actor=i?second.value:first.value;clearJobs(actor);release(routinesForActors[i].value);routinesForActors[i].value=nullptr;
            native<Input>(factory)(&routinesForActors[i].value,&world,0);
            auto* p=PetAlarm::profile(routinesForActors[i].value);
            if(p->table==0x4e80f4)initialState=6; // Tutorial3 states2..4 are already alarm.
            field<unsigned>(routinesForActors[i].value,PetAlarm::stateOf(p))=initialState;field<unsigned>(routinesForActors[i].value,PetAlarm::resumeOf(p))=6;
            native<Queue>(0x42f250)(actor,routinesForActors[i].value,&world,false);
        }
    }
    void rules(const char* firstPosition="house",const char* secondPosition="house",bool reverse=false,const char* type="always") {
        std::string xml="<?xml version='1.0'?>";
        for(unsigned j=0;j<2;++j) {
            unsigned i=reverse?1-j:j;const char* position=i?secondPosition:firstPosition;if(!position)continue;
            xml+="<actor name='";xml+=i?"neighbor2":"neighbor";xml+="'><behavior name='alarm'><trigger object='kit/bait' position='";
            xml+=position;xml+="' type='";xml+=type;xml+="'/></behavior></actor>";
        }
        applyInvestigationXml(&world,xml.c_str(),true);
    }
    void tick(){native<void(__thiscall*)(void*,void*)>(0x45cd40)(&events,&world);check(!context.actor&&!PetAlarm::alarmDispatch.world,"alarm dispatch restores both scopes");}
    void pending(void* actor) {
        Ref alarm;alarm.value=makeString(L"alarm");
        uintptr_t payload[]={reinterpret_cast<uintptr_t>(alarm.value),reinterpret_cast<uintptr_t>(field<void*>(actor,4)),0,
            reinterpret_cast<uintptr_t>(field<void*>(bait.value,4)),0,4};
        native<void(__thiscall*)(void*,void*)>(0x45cd00)(&events,payload);
    }
    void noise(unsigned strength,unsigned flags=0) {
        // The native noise list owns20-byte nodes (45c9c0); retain the source
        // exactly as its constructor does. Native45cd40 still matches XML.
        void* head=field<void*>(&events,0x14),*previous=field<void*>(head,4);
        void* node=allocate(20);field<void*>(node,0)=head;field<void*>(node,4)=previous;
        field<void*>(node,8)=flags&0x100?names[0].value:field<void*>(bait.value,4);retain(field<void*>(node,8));
        field<unsigned>(node,0xc)=strength;field<unsigned>(node,0x10)=flags;
        field<void*>(previous,0)=node;field<void*>(head,4)=node;++field<unsigned>(&events,0x18);
    }
    void winner(unsigned id) {
        auto responding=[&](unsigned i){
            void* actor=i?second.value:first.value;const auto* p=PetAlarm::profile(routinesForActors[i].value);
            return jobs(actor).size()>1||field<unsigned>(routinesForActors[i].value,PetAlarm::stateOf(p))!=initialState;
        };
        if(responding(0)!=(id==1)||responding(1)!=(id==2)) {
            std::cerr<<"winner debug wanted="<<id<<" jobs="<<jobs(first.value).size()<<","<<jobs(second.value).size()<<"\n";
            for(const auto& c:PetAlarm::alarmClaims)std::wcerr<<L"claim "<<c->source<<L" actor="<<(c->actor?stringText(field<void*>(c->actor,4)):L"NULL")<<L" pending="<<c->pending<<L"\n";
        }
        check(responding(0)==(id==1)&&responding(1)==(id==2),"exactly the chosen neighbor enters alarm response");
    }
    ~NearestAlarmFixture() {
        PetAlarm::resetNearestAlarms(&world);clearJobs(first.value);clearJobs(second.value);
        freeNative(field<void*>(&world,0x30));PetAlarm::resetInvestigations(&world);claims[0]={};claims[1]={};
    }
};
static void testNearestAlarm() {
    stage="custom behaviors: native noise threshold and source forms";
    for(unsigned sourceForm:{0u,0x100u})for(const char* behavior:{"investigate","danger"})for(unsigned strength:{1u,2u}) {
        NearestAlarmFixture f;
        const auto xml=std::string("<?xml version='1.0'?><actor name='neighbor'><behavior name='")+behavior+
            "'><trigger noise='2' position='house' type='once'/></behavior></actor>";
        applyInvestigationXml(&f.world,xml.c_str(),true);
        f.noise(strength,sourceForm);f.tick();
        if(strength==1) {
            check(!PetAlarm::investigating(f.first.value),"native noise below threshold does not trigger custom behavior");continue;
        }
        auto* job=PetAlarm::investigating(f.first.value);
        check(job&&job->danger==(std::string(behavior)=="danger"),"native noise delivers the requested custom behavior");
        if(!job->danger)check(job->noiseRoom.value&&stringText(job->noiseRoom.value)==L"kit",
            "noise investigate resolves both object-source and room-source forms to the source room");
        if(!job->danger) {
            f.place(f.first.value,1,0);field<unsigned>(f.first.value,0x38)=2;
            check(!job->run(&f.world,f.first.value)&&job->phase==1
                &&field<unsigned>(f.first.value,0x38)==0,"noise investigation queues native walking and clears inherited run mode");
        }
    }

    for(const char* behavior:{"investigate","danger"}) {
        NearestAlarmFixture f;
        const auto xml=std::string("<?xml version='1.0'?><actor name='neighbor'><behavior name='")+behavior+
            "'><trigger object='kit/bait' actor='neighbor2' position='room' type='once'/></behavior></actor>";
        applyInvestigationXml(&f.world,xml.c_str(),true);f.tick();
        auto* job=PetAlarm::investigating(f.first.value);
        check(job&&job->danger==(std::string(behavior)=="danger"),"native actor condition activates custom behavior");
        if(!job->danger)check(job->target.value==f.bait.value,"actor qualifier preserves the authored object target");
    }

    stage="nearest alarm: XML conditions and native delivery";
    for(bool reverse:{false,true})for(unsigned winner:{1u,2u}) {
        NearestAlarmFixture f;f.rules("house","house",reverse);
        if(winner==1){f.place(f.first.value,0,650);f.place(f.second.value,0,100);}
        AlarmWait idle;void* loser=winner==1?f.second.value:f.first.value;
        native<Queue>(0x42f250)(loser,&idle,&f.world,false);
        f.tick();
        if(!PetAlarm::active(winner==1?f.first.value:f.second.value)||PetAlarm::active(loser)) {
            std::cerr<<"nearest debug order="<<reverse<<" wanted="<<winner<<" jobs="<<jobs(f.first.value).size()<<","<<jobs(f.second.value).size()<<" claims="<<PetAlarm::alarmClaims.size()<<"\n";
            for(const auto& c:PetAlarm::alarmClaims)std::wcerr<<L"claim "<<c->source<<L" actor="<<(c->actor?stringText(field<void*>(c->actor,4)):L"NULL")<<L" pending="<<c->pending<<L"\n";
        }
        check(PetAlarm::active(winner==1?f.first.value:f.second.value)&&!PetAlarm::active(loser),"nearest actor wins regardless of XML registration order");
        check(idle.interrupted==0&&jobs(loser).size()==2,"loser's current action and routine are never interrupted");
        // Always/noise can emit again on the next event tick. Keep one owner.
        f.place(loser,0,700);f.tick();
        check(!PetAlarm::active(loser)&&idle.interrupted==0,"repeat signal does not recruit a closer second responder during an alarm");
        clearJobs(loser); // Stack job must leave the queue before its lifetime ends.
    }
    { NearestAlarmFixture f;f.place(f.first.value,0,500);f.rules("house","house",true);f.tick();f.winner(1); }
    { NearestAlarmFixture f;f.rules("house",nullptr);f.tick();f.winner(1); }
    { NearestAlarmFixture f;field<BYTE>(f.second.value,0x78)=1;f.rules();f.tick();f.winner(1); }
    { NearestAlarmFixture f;f.place(f.first.value,1,700);f.rules("room","house");f.tick();f.winner(2); }
    { NearestAlarmFixture f;f.place(f.first.value,1,0);f.rules("house","room");f.tick();f.winner(2); }
    { NearestAlarmFixture f;f.place(f.first.value,3,700);f.rules();f.tick();f.winner(2); }
    { NearestAlarmFixture f;f.place(f.first.value,1,0);f.place(f.second.value,0,0);f.rules();f.tick();f.winner(1); }
    { NearestAlarmFixture f;f.place(f.first.value,1,0);f.place(f.second.value,0,0);
      field<unsigned>(f.doorIn.value,0x14)&=~0x20u;f.rules();f.tick();f.winner(2); }
    { NearestAlarmFixture f;f.place(f.first.value,1,700);f.rules();f.tick();f.winner(2); }
    { NearestAlarmFixture f;f.place(f.first.value,3,0);f.place(f.second.value,3,0);f.rules();f.tick();f.winner(0);f.tick();f.winner(0); }
    stage="nearest alarm: busy recipient retries without changing ownership";
    { NearestAlarmFixture f;AlarmWait blocked;blocked.interruptible=0;
      native<Queue>(0x42f250)(f.second.value,&blocked,&f.world,false);f.rules();f.tick();
      check(!PetAlarm::active(f.first.value)&&!PetAlarm::active(f.second.value),"native uninterruptible action defers selected alarm");
      f.place(f.first.value,0,700);blocked.interruptible=1;f.tick();
      check(PetAlarm::active(f.second.value)&&!PetAlarm::active(f.first.value),"pending winner stays selected while nearer actor moves past");
      check(blocked.interrupted==1,"winner's native action is interrupted only when interruptible");clearJobs(f.second.value); }
    stage="nearest alarm: completed/cancelled response releases ownership";
    { NearestAlarmFixture f;AlarmWait blocked;blocked.interruptible=0;
      native<Queue>(0x42f250)(f.second.value,&blocked,&f.world,false);
      field<unsigned>(&f.world,GameBuild::world(0x58))=50;f.pending(f.first.value);f.pending(f.second.value);f.tick();
      check(PetAlarm::alarmClaims.size()==1&&PetAlarm::alarmClaims[0]->actor==f.second.value,"pending ownership exists before restore");
      field<unsigned>(&f.world,GameBuild::world(0x58))=5;f.place(f.first.value,0,690);f.pending(f.first.value);blocked.interruptible=1;f.tick();
      check(PetAlarm::active(f.first.value)&&!PetAlarm::active(f.second.value)&&blocked.interrupted==0,"same-world tick rollback drops old owner and reselects from restored positions");
      clearJobs(f.second.value); }
    { NearestAlarmFixture f;f.rules();f.tick();f.winner(2);
      clearJobs(f.second.value);auto* p=PetAlarm::profile(f.routinesForActors[1].value);
      field<unsigned>(f.routinesForActors[1].value,PetAlarm::stateOf(p))=f.initialState;
      native<Queue>(0x42f250)(f.second.value,f.routinesForActors[1].value,&f.world,false);
      f.place(f.first.value,0,690);f.tick();f.winner(1); }
    { NearestAlarmFixture f;f.rules("house","house",false,"once");f.tick();f.winner(2);
      check(field<unsigned>(&f.events,0xc)==0,"native once registrations are spent at XML match even for the losing subscriber"); }
    stage="nearest alarm: detached actors keep pending door deliveries";
    for(bool both:{false,true}) {
        NearestAlarmFixture f;AlarmWait door[2];
        for(unsigned i=0;i<(both?2u:1u);++i) {
            void* actor=i?f.second.value:f.first.value;door[i].interruptible=0;
            native<Queue>(0x42f250)(actor,&door[i],&f.world,false);f.pending(actor);
            release(field<void*>(actor,0x1c));field<void*>(actor,0x1c)=nullptr;
        }
        f.tick();check(field<unsigned>(&f.events,0x24)==(both?2u:1u),"roomless door actors keep all native pending notifications");
        f.place(f.first.value,0,100);f.place(f.second.value,0,500);
        door[0].interruptible=door[1].interruptible=1;f.tick();
        check(PetAlarm::active(both?f.second.value:f.first.value)&&!PetAlarm::active(both?f.first.value:f.second.value),"door completion delivers only the selected alarm");
        check(field<unsigned>(&f.events,0x24)==0,"native scheduler removes delivered and losing records");
        clearJobs(f.first.value);clearJobs(f.second.value);
    }
    stage="nearest alarm: real noise thresholds and room-source form";
    for(unsigned flags:{0u,0x100u})for(unsigned strength:{2u,3u}) {
        NearestAlarmFixture f;
        applyInvestigationXml(&f.world,"<?xml version='1.0'?><actor name='neighbor'><behavior name='alarm'>"
            "<trigger noise='2' position='house' type='always'/></behavior></actor>"
            "<actor name='neighbor2'><behavior name='alarm'><trigger noise='3' position='room' type='always'/></behavior></actor>",true);
        f.noise(strength,flags);f.tick();f.winner(strength==2?1:2);f.tick();f.winner(strength==2?1:2);
    }
    stage="nearest alarm: all native season routines";
    for(const auto& routine:routines) {
        const auto routineStage=PathXml::utf8(routine.level);stage=routineStage.c_str();
        NearestAlarmFixture f;f.setup(routine.factory);f.rules();f.tick();
        f.winner(2);f.tick();f.winner(2);
        if(!PetAlarm::seasonOne(PetAlarm::profile(f.routinesForActors[1].value))) {
            const auto* p=PetAlarm::profile(f.routinesForActors[1].value);
            field<unsigned>(f.routinesForActors[1].value,PetAlarm::stateOf(p))=f.initialState;
            f.place(f.first.value,0,700);f.tick();f.winner(1);
        }
    }
    stage="nearest alarm: explicitly addressed events stay addressed";
    { NearestAlarmFixture f;Ref alarm;alarm.value=makeString(L"alarm");
      check(native<PetAlarm::AlarmDelivery>(0x432710)(f.first.value,&f.world,alarm.value,field<void*>(f.bait.value,4),4),"direct alarm delivery succeeds");f.winner(1); }
    check(PetAlarm::alarmClaims.empty(),"alarm fixture cleanup releases native actor and job references");
}
