#pragma once
// A neighbor's script command sets the routine aside and resumes it afterwards
// (ScriptActors::PlanHolder), checked on the real job queue and interrupt.
struct FixtureRoutine {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual bool run(void*,void*) { ++runs;return false; }
    virtual void** interrupt(void** output,void*,void*) { *output=nullptr;return output; }
    virtual void trigger(void*,void*,void*,void*,unsigned) {}
    virtual bool accepts(void*,void*,void*,void*,unsigned) { return false; }
    BYTE interruptible=1;
    BYTE padding[3]{};
    unsigned priority=1;
    unsigned references=1;
    unsigned runs=0;
};
static void testScriptPlan() {
    stage="script command holds the neighbor routine and resumes it";
    NativeStrings strings;
    Ref level,messages,roomName,room,firstName,targetName,target,first;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world;field<void*>(&world,4)=level.value;
    InvestigationEvents events;field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;field<unsigned>(&world,GameBuild::world(0x84))=2;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    loadInvestigationObjects(&world);
    applyInvestigationXml(&world,"<?xml version='1.0'?>"
        "<object name='kit/desk' gfx='desk'><hotspot name='neighbor' offset='600/420'/>"
        "<hotspot name='neighbor_out' offset='600/420'/>"
        "<action name='read' actor='neighbor' actoranim='search' actornextanim='ms0' time='6' noise='0'/></object>");
    roomName.value=makeString(L"kit");firstName.value=makeString(L"neighbor");targetName.value=makeString(L"kit/desk");
    POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&low,&high);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
    lookupOriginal(level.value,&first.value,firstName.value);
    lookupOriginal(level.value,&target.value,targetName.value);
    check(first.value&&target.value,"plan fixture loads the neighbor and the object");
    for(void* object:{first.value,target.value}) {
        retain(room.value);field<void*>(object,0x1c)=room.value;field<unsigned>(object,0x14)|=0x20;
        field<LONG>(object,0x28)=100;field<LONG>(object,0x2c)=420;
    }
    field<LONG>(target.value,0x2c)=0;
    native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,first.value);
    clearJobs(first.value);
    auto tick=[&]() {
        ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(first.value,&world);
        ScriptActors::advance(first.value);
    };
    auto* routine=new FixtureRoutine();
    queueOriginal(first.value,routine,&world,false);
    ScriptActors::Live live(&world);

    {   // World pointer reuse still starts a fresh run.
        double number=0;wchar_t text[64]{};
        const auto run=[&](const char* cmd,double x) {
            return ScriptActors::command(cmd,L"*",L"",L"",x,0,0,&number,text,64);
        };
        check(run("goal_set",5)==1&&run("level_win",0)==1&&ScriptActors::winRequested,
            "running world accepts an explicit goal and a result");
        {
            ScriptActors::NoWorld noWorld;
            check(run("goal_set",9)==-1&&run("score_get",0)==-1,
                "teardown cannot change the next world's native rules");
        }
        ScriptActors::reset(&world);
        check(run("goal_get",0)==3&&number==100&&!ScriptActors::winRequested
            &&!ScriptActors::loseRequested&&!ScriptActors::catchRequested,
            "new run in reused World returns to default result state");
    }
    auto command=[&]() {
        Ref approach;
        native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,targetName.value,true);
        check(approach.value!=nullptr,"real approach job for the command");
        ScriptActors::setPlan(first.value,L"neighbor",3,approach.value,L"kit/desk",L"read");
        check(!ScriptActors::plans.empty()&&ScriptActors::plans.back().held,"a neighbor's command gets a holder");
        auto* holder=static_cast<ScriptActors::PlanHolder*>(ScriptActors::plans.back().child);
        retain(holder);
        return holder;
    };
    auto* holder=command();
    auto queue=jobs(first.value);
    check(queue.size()==2&&queue[0]==holder&&queue[1]==routine,"the holder goes in front of the routine");
    for(unsigned i=0;i<6;++i)tick();
    queue=jobs(first.value);
    check(queue.size()>2&&queue.back()==routine&&std::find(queue.begin(),queue.end(),holder)!=queue.end(),"the command's steps run ahead of the holder and the routine");
    interruptOriginal(first.value,&world,nullptr,2);       // a stock reaction drops priority-2 jobs
    queue=jobs(first.value);
    check(queue.size()==2&&queue[0]==holder&&queue[1]==routine,"a priority-2 interrupt keeps the holder and the routine");
    for(unsigned i=0;i<600&&!ScriptActors::plans.empty();++i)tick();
    check(ScriptActors::plans.empty()&&holder->ok&&holder->retries==1,"the holder sends its step again and finishes the command");
    queue=jobs(first.value);
    check(!queue.empty()&&queue[0]==routine&&routine->runs>0,"the routine is back at the head and runs again");
    release(holder);
    // A full interrupt (capture, actor.stop) cancels the command.
    holder=command();
    tick();
    interruptOriginal(first.value,&world,nullptr,0);
    tick();
    check(ScriptActors::plans.empty()&&!holder->ok&&jobs(first.value).empty(),"a full interrupt drops the holder; the command fails");
    release(holder);
    // A newer command replaces an older one; the old holder leaves at its next run.
    auto* routine2=new FixtureRoutine();
    queueOriginal(first.value,routine2,&world,false);
    auto* older=command();
    auto* newer=command();
    check(older->cancelled&&!newer->cancelled&&ScriptActors::plans.size()==1,"the older command is cancelled");
    for(unsigned i=0;i<600&&!ScriptActors::plans.empty();++i)tick();
    queue=jobs(first.value);
    check(newer->ok&&std::find(queue.begin(),queue.end(),older)==queue.end()&&!queue.empty()&&queue[0]==routine2,"only the routine is left");
    release(older);release(newer);

    // A Use which is dropped by the real installed veto hook is not a
    // successful script command, even when its approach finished first.
    {
        static unsigned vetoes=0,completions=0;
        vetoes=completions=0;
        const auto previous=ScriptBridge::emitEvent3;
        ScriptBridge::emitEvent3=[](const char* ev,const wchar_t* who,const wchar_t* what,const wchar_t* action,double)->int {
            if(wcscmp(who,L"neighbor")||wcscmp(what,L"kit/desk")||wcscmp(action,L"read"))return 0;
            if(!strcmp(ev,"actor_action")) { ++vetoes;return 1; }
            if(!strcmp(ev,"action_done"))++completions;
            return 0;
        };
        auto* refused=command();
        for(unsigned i=0;i<600&&!ScriptActors::plans.empty();++i)tick();
        ScriptBridge::emitEvent3=previous;
        check(ScriptActors::plans.empty()&&vetoes==1&&completions==0&&!refused->ok,
            "a vetoed Use ends the script plan without success");
        release(refused);
    }
    {
        ScriptActors::seen.push_back({first.value,room.value,{}});
        static unsigned stops=0;
        stops=0;
        retain(routine2);
        auto* stopped=command();
        const auto previous=ScriptBridge::emitEvent;
        ScriptBridge::emitEvent=[](const char* ev,const wchar_t* who,const wchar_t* kind,double ok)->int {
            if(!strcmp(ev,"actor_done")&&!wcscmp(who,L"neighbor")&&!wcscmp(kind,L"use")&&ok==0)++stops;
            return 0;
        };
        wchar_t text[64]{};
        check(ScriptActors::command("actor_stop",L"neighbor",L"",L"",0,0,0,nullptr,text,64)==1
            &&ScriptActors::plans.empty()&&stopped->cancelled&&stops==1,
            "public actor.stop reports exactly one failure");
        check(ScriptActors::command("actor_stop",L"neighbor",L"",L"",0,0,0,nullptr,text,64)==1
            &&stops==1,"stopping an empty plan does not send a spurious completion");
        ScriptBridge::emitEvent=previous;
        ScriptActors::seen.clear();
        release(stopped);
        // Full interruption drops other jobs too; restore a routine for
        // the following puppet tests without calling the script API.
        if(!queued(first.value,routine2))queueOriginal(first.value,routine2,&world,false);
        release(routine2);
    }
    // Puppet: a Hold sits in front of the routine; commands run ahead of it; releasing resumes the routine.
    {
        stage="puppet hold keeps the routine waiting";
        ScriptActors::Seen puppetSeen;puppetSeen.actor=first.value;ScriptActors::seen.push_back(puppetSeen);
        double number=0;wchar_t text[64]{};
        auto puppet=[&](int on) { return ScriptActors::command("actor_puppet",L"neighbor",L"",L"",0,0,on,&number,text,64); };
        auto kindAt=[&](size_t index) { auto q=jobs(first.value);return index<q.size()?static_cast<ScriptActors::PlanHolder*>(q[index])->kind:-1; };
        const unsigned before=routine2->runs;
        check(puppet(1)==1&&ScriptActors::isPuppet(L"neighbor")&&ScriptActors::isLocked(L"neighbor"),"puppet mode locks the actor");
        queue=jobs(first.value);
        check(queue.size()==2&&kindAt(0)==4&&queue[1]==routine2,"the hold goes in front of the routine");
        for(unsigned i=0;i<6;++i)tick();
        check(routine2->runs==before&&kindAt(0)==4,"the routine waits while the puppet is held");
        auto* inside=command();
        for(unsigned i=0;i<600&&!ScriptActors::plans.empty();++i)tick();
        ScriptActors::holdPuppet(first.value,L"neighbor");
        queue=jobs(first.value);
        check(inside->ok&&queue.size()==2&&kindAt(0)==4&&queue[1]==routine2&&routine2->runs==before,"a command runs ahead of the hold and the hold is back after it");
        release(inside);
        interruptOriginal(first.value,&world,nullptr,0);
        ScriptActors::holdPuppet(first.value,L"neighbor");
        queue=jobs(first.value);
        check(kindAt(0)==4,"a full interrupt drops the hold and it is put back");
        check(puppet(0)==1&&!ScriptActors::isPuppet(L"neighbor")&&!ScriptActors::isLocked(L"neighbor"),"releasing unlocks the actor");
        tick();tick();
        check(kindAt(0)!=4,"the released hold leaves the queue");
        ScriptActors::seen.clear();
    }
    // Control: the player's actor name global points at the controlled actor; clicks stay open.
    {
        stage="actor.control moves the player name";
        ScriptActors::Seen controlSeen;controlSeen.actor=first.value;ScriptActors::seen.push_back(controlSeen);
        double number=0;wchar_t text[64]{};
        auto control=[&](const wchar_t* who,int camera) { return ScriptActors::command("actor_control",who,L"",L"",0,0,camera,&number,text,64); };
        auto kindAt=[&](size_t index) { auto q=jobs(first.value);return index<q.size()?static_cast<ScriptActors::PlanHolder*>(q[index])->kind:-1; };
        if(!GameBuild::b84)check(control(L"neighbor",0)==-3&&!ScriptActors::isPuppet(L"neighbor"),"control is refused where the player slot is not mapped");
        else {
            // The test process never ran the game's static initializers: give the three names a value.
            void** woodyStatic=native<void**>(0x521bac);void** neighborStatic=native<void**>(0x521b70);
            Ref woodyName,neighborName;
            const bool madeWoody=!*woodyStatic,madeNeighbor=!*neighborStatic;
            if(!*woodyStatic) { programName(woodyName,L"woody");method<void(__thiscall*)(void*)>(woodyName.value,0)(woodyName.value);*woodyStatic=woodyName.value; }
            if(!*neighborStatic) { programName(neighborName,L"neighbor");method<void(__thiscall*)(void*)>(neighborName.value,0)(neighborName.value);*neighborStatic=neighborName.value; }
            void** playerRef=ScriptActors::playerSlot();
            void* playerBefore=*playerRef;
            if(!*playerRef) { method<void(__thiscall*)(void*)>(*woodyStatic,0)(*woodyStatic);*playerRef=*woodyStatic; }
            check(control(L"neighbor",0)==1&&*playerRef==*neighborStatic,"the player name now points at the neighbor");
            check(ScriptActors::isPuppet(L"neighbor")&&!ScriptActors::isLocked(L"neighbor"),"a controlled actor is held but not locked");
            queue=jobs(first.value);
            check(kindAt(0)==4,"a hold goes in front of the actor's jobs");
            check(!queue.empty()&&static_cast<ScriptActors::PlanHolder*>(queue[0])->priority==0,"the hold of a controlled actor has priority 0 so clicks pass");
            text[0]=0;
            check(ScriptActors::command("actor_controlled",L"*",L"",L"",0,0,0,&number,text,64)>=0&&std::wstring(text)==L"neighbor","actor.controlled names the actor");
            ScriptActors::forgetPuppets();
            tick();tick();                       // the cancelled hold leaves the queue
            check(*playerRef==*woodyStatic&&!ScriptActors::playerChanged,"control ends with the level");
            // Give back what this block made, so the allocation check stays balanced.
            if(*playerRef!=playerBefore) { if(*playerRef)method<void(__thiscall*)(void*)>(*playerRef,4)(*playerRef);*playerRef=playerBefore; }   // the slot as the process had it
            if(madeWoody) { method<void(__thiscall*)(void*)>(*woodyStatic,4)(*woodyStatic);*woodyStatic=nullptr; }
            if(madeNeighbor) { method<void(__thiscall*)(void*)>(*neighborStatic,4)(*neighborStatic);*neighborStatic=nullptr; }
        }ScriptActors::seen.clear();
    }
    // Items belong to the actor object: give, count, take away.
    {
        stage="actor items are counted per actor";
        ScriptActors::Seen itemSeen;itemSeen.actor=first.value;ScriptActors::seen.push_back(itemSeen);
        double number=0;wchar_t text[64]{};
        auto item=[&]() { number=-1;ScriptActors::command("actor_item",L"neighbor",L"testkey",L"",0,0,0,&number,text,64);return static_cast<int>(number); };
        auto give=[&](int count) { return ScriptActors::command("actor_give",L"neighbor",L"testkey",L"",count,0,0,&number,text,64); };
        check(item()==0,"a new item starts at zero");
        check(give(2)==1&&item()==2,"give adds to the actor");
        check(give(-1)==1&&item()==1,"a negative count takes away");
        give(-1);
        ScriptActors::seen.clear();
    }
    // Objects during play: position fields and the game's own remove/place effects, run directly.
    {
        stage="script object commands on real effects";
        ScriptActors::Seen seenNeighbor;seenNeighbor.actor=first.value;ScriptActors::seen.push_back(seenNeighbor);
        double number=0;wchar_t text[64]{};
        auto run=[&](const char* what,const wchar_t* a,const wchar_t* b,double x,double y,int flag) {
            number=0;text[0]=0;return ScriptActors::command(what,a,b,L"",x,y,flag,&number,text,64);
        };
        check(run("object_room",L"kit/desk",L"",0,0,0)==2&&std::wstring(text)==L"kit","object room");
        check(run("object_x",L"kit/desk",L"",0,0,0)==3&&number==100,"object x");
        check(run("object_hx",L"kit/desk",L"neighbor",0,0,0)==3&&number==700,"approach point = XML offset 600 + shift 100");
        check(run("object_move",L"kit/desk",L"",321,0,0)==1&&field<LONG>(target.value,0x28)==321&&field<LONG>(target.value,0x2c)==0,"object moves");

        // Build 84 updates the eligible actor's depth only when crossing
        // path1.y. The queue receives layer 4, then layer 3 on return.
        {
            static std::vector<unsigned> depth;
            static unsigned positions;
            depth.clear();positions=0;
            struct MoveQueue {
                static void __fastcall post(void*,void*,void* msg) {
                    const auto vt=field<void*>(msg,0);
                    if(!named(field<void*>(msg,4),L"neighbor"))return;
                    if(vt==native<void*>(0x4e09b0))depth.push_back(field<unsigned>(msg,8));
                    if(vt==native<void*>(0x4e0974))++positions;
                }
            };
            void* table[3]={nullptr,nullptr,reinterpret_cast<void*>(&MoveQueue::post)};
            void* fakeQueue[1]={table};
            void* saved=field<void*>(&world,8);field<void*>(&world,8)=fakeQueue;
            field<LONG>(first.value,0x2c)=420;
            const bool moved=run("object_move",L"neighbor",L"",100,419,0)==1
                &&run("object_move",L"neighbor",L"",100,418,0)==1
                &&run("object_move",L"neighbor",L"",100,420,0)==1;
            field<void*>(&world,8)=saved;
            check(moved&&depth==std::vector<unsigned>{4,3}&&positions==3
                &&field<LONG>(first.value,0x2c)==420,
                "object.move follows the native actor layer boundary and posts every position");
        }
        {   // The graphic object follows through the game's own position message on the world queue.
            struct Posted { std::vector<std::wstring> names;std::vector<POINT> points;bool ok=true;void* kept=nullptr;void* delivered=nullptr; };
            static Posted posted;posted=Posted{};
            struct Queue {
                static void __fastcall post(void*,void*,ScriptActors::PositionMessage* m) {
                    posted.ok=posted.ok&&m->vtable==native<void*>(0x4e4908)&&m->references==1;
                    posted.names.push_back(pathString(m->name));posted.points.push_back({m->x,m->y});
                    method<void(__thiscall*)(void*)>(m,0)(m);posted.kept=m;  // a queue keeps its own reference
                }
                static void __fastcall receive(void*,void*,void* m) { posted.delivered=m; }
            };
            void* table[3]={nullptr,nullptr,reinterpret_cast<void*>(&Queue::post)};
            void* fakeQueue[1]={table};                                    // an object whose first field is its table
            void* saved=field<void*>(&world,8);field<void*>(&world,8)=fakeQueue;
            {   // object_anim: the game's play call remembers the name (+0x3c) and posts the animation message;
            // the same name again still goes through (the remembered name is cleared first).
            // The animation message (vtable 78 0x4e4920 / 84 0x4e098c: +4 target, +8 animation, +0xc frame) reaches a stand-in queue.
            static std::vector<std::wstring> animPosted;animPosted.clear();
            struct AnimQueue {
                static void __fastcall post(void*,void*,void* m) {
                    if(field<void*>(m,0)==native<void*>(0x4e4920))
                        animPosted.push_back(pathString(field<void*>(m,4))+L"|"+pathString(field<void*>(m,8))+L"|"+std::to_wstring(field<int>(m,0xc)));
                }
            };
            void* animTable[3]={nullptr,nullptr,reinterpret_cast<void*>(&AnimQueue::post)};
            void* animQueue[1]={animTable};
            void* savedQueue=field<void*>(&world,8);field<void*>(&world,8)=animQueue;
            const bool played=run("object_anim",L"kit/desk",L"open",0,0,0)==1;
            const std::wstring remembered=pathString(field<void*>(target.value,0x3c));
            const bool again=run("object_anim",L"kit/desk",L"open",0,0,0)==1;
            const bool refused=run("object_anim",L"nothing",L"open",0,0,0)==0&&run("object_anim",L"kit/desk",L"",0,0,0)==0;
            field<void*>(&world,8)=savedQueue;
            check(played&&remembered==L"open"&&again&&refused&&animPosted.size()==2&&animPosted[0]==L"kit/desk|open|0"&&animPosted[1]==animPosted[0],
                "object_anim plays through the game's call (name remembered, message posted) and replays the same name");
        }
        {   // Runtime properties: flags, approach points, walk speed and style.
            const unsigned engineBits=field<unsigned>(target.value,0x14)&~0x1fd0u;
            const bool flags=run("object_flag_set",L"kit/desk",L"hideout",0,0,1)==1&&run("object_flag",L"kit/desk",L"hideout",0,0,0)==1
                &&run("object_flag_set",L"kit/desk",L"hideout",0,0,0)==1&&run("object_flag",L"kit/desk",L"hideout",0,0,0)==0
                &&run("object_flag",L"kit/desk",L"sparkly",0,0,0)==-1&&run("object_flag_set",L"kit/desk",L"sparkly",0,0,1)==0
                &&(field<unsigned>(target.value,0x14)&~0x1fd0u)==engineBits;
            const bool hotspot=run("object_hotspot_set",L"kit/desk",L"scriptbot",555,410,1)==1
                &&run("object_hx",L"kit/desk",L"scriptbot",0,0,0)==3&&number==555&&run("object_hy",L"kit/desk",L"scriptbot",0,0,0)==3&&number==410
                &&run("object_hx",L"kit/desk",L"scriptbot_out",0,0,0)==3&&number==555;
            auto act=[&](const char* what,const wchar_t* b,const wchar_t* c,double x) { text[0]=0;number=0;return ScriptActors::command(what,L"neighbor",b,c,x,0,0,&number,text,64); };
            const bool speed=act("actor_speed_set",L"mg0",L"7\n2\n1",0)==1&&act("actor_speed",L"mg0",L"",0)==2&&std::wstring(text)==L"7 2 1"
                &&act("actor_speed_set",L"mg0",L"9",0)==1&&act("actor_speed",L"mg0",L"",0)==2&&std::wstring(text)==L"9 2 1"
                &&act("actor_speed_set",L"mg0",L"0",0)==0&&act("actor_speed",L"nothing0",L"",0)==0;
            const unsigned savedStyle=field<unsigned>(first.value,0x38);
            const bool style=act("actor_style_set",L"",L"",0)==1&&act("actor_style",L"",L"",0)==3&&number==0
                &&act("actor_style_set",L"",L"",6)==(act("actor_speed",L"piewalk0",L"",0)==2?1:0)&&act("actor_style_set",L"",L"",7)==0;
            field<unsigned>(first.value,0x38)=savedStyle;
            check(flags&&hotspot&&speed&&style,"object flags, approach points, walk speed and style change through the game's own setters");
        }
        {   // When a setup starts a new level run (scripts restart) and when it does not.
            using namespace ScriptBridge;
            int w1=0,w2=0,lv=0;
            seenWorld=nullptr;seenLevel=nullptr;seenName.clear();seenSetups.clear();startClock=lastClock=0;
            const bool firstRun=freshRun(&w1,&lv,L"level_peep",L"woody",true,0);
            const bool others=freshRun(&w1,&lv,L"level_peep",L"neighbor",true,0)||freshRun(&w1,&lv,L"level_peep",L"neighbor2",false,0);
            const bool episode=freshRun(&w1,&lv,L"level_peep",L"neighbor2",false,1214)||freshRun(&w1,&lv,L"level_peep",L"woody",true,1214);
            const bool restart=freshRun(&w1,&lv,L"level_peep",L"woody",true,0);
            const bool sameTick=freshRun(&w1,&lv,L"level_peep",L"woody",true,0);
            const bool newWorld=freshRun(&w2,&lv,L"level_peep",L"woody",true,900);
            check(firstRun&&!others&&!episode&&restart&&sameTick&&newWorld,
                "scripts restart with a new world or a restart (clock back), not when the game sets actors up again later (next episode)");
            seenWorld=nullptr;seenLevel=nullptr;seenName.clear();seenSetups.clear();startClock=lastClock=0;
        }
        check(run("object_move",L"kit/desk",L"",-40,25,0)==1&&posted.names.size()==1&&posted.names[0]==L"kit/desk"
                &&posted.points[0].x==-40&&posted.points[0].y==25&&posted.ok,
                "object_move posts the game's position message (name, x, y) to the world queue");
            if(void* m=posted.kept) {
                // Delivery: the game's own accept passes the message to the receiver's set-position slot
                // (Build 84 0x154 = GFX 0x28790; Build 78 0x148).
                void* receiverTable[0x60]{};receiverTable[(GameBuild::b84?0x154:0x148)/4]=reinterpret_cast<void*>(&Queue::receive);
                void* receiver[2]={receiverTable,nullptr};
                method<void(__thiscall*)(void*,void*)>(m,8)(m,receiver);
                check(posted.delivered==m&&field<LONG>(m,0x10)==1,"the game's accept hands the message to the receiver's set-position slot; only the queue's reference is left");
                method<void(__thiscall*)(void*)>(m,4)(m);
            }
            field<void*>(&world,8)=saved;
            check(run("object_move",L"kit/desk",L"",321,0,0)==1&&posted.names.size()==1,"no queue, no message");
        }
        check(run("object_hx",L"kit/desk",L"neighbor",0,0,0)==3&&number==921&&run("object_hy",L"kit/desk",L"neighbor",0,0,0)==3&&number==420,
            "the approach point moves with the shift");
        check(run("object_remove",L"kit/desk",L"",0,0,0)==1&&!pathLive(&world,target.value),"the game's remove effect takes the object off the level");
        check(run("object_move",L"kit/desk",L"",1,1,0)==0&&run("object_remove",L"kit/desk",L"",0,0,0)==0,"a removed object cannot be moved or removed again");
        check(run("object_place",L"kit/desk",L"kit",0,0,1)==1&&pathLive(&world,target.value),"the game's place effect puts it back into the room");
        check(run("object_place",L"kit/desk",L"nowhere",0,0,1)==0&&run("object_room",L"nothing",L"",0,0,0)==0,"unknown room and object");
        // Live action records: read and change what objects.xml loaded.
        wchar_t big[512]{};
        auto act=[&](const char* what,const wchar_t* c) { big[0]=0;return ScriptActors::command(what,L"kit/desk",L"read",c,0,0,0,&number,big,512); };
        check(act("action_get",L"neighbor")==2&&std::wstring(big).find(L"actoranim=search\n")!=std::wstring::npos
            &&std::wstring(big).find(L"actornextanim=ms0\n")!=std::wstring::npos&&std::wstring(big).find(L"time=6\n")!=std::wstring::npos,"the live record reads as loaded");
        check(act("action_set",L"neighbor\ntime\n20")==1&&act("action_set",L"neighbor\nactoranim\nuse_mid")==1&&act("action_set",L"\nobjanim\nchanged")==1,"fields change");
        check(act("action_get",L"")==2&&std::wstring(big).find(L"time=20\n")!=std::wstring::npos&&std::wstring(big).find(L"actoranim=use_mid\n")!=std::wstring::npos
            &&std::wstring(big).find(L"objanim=changed\n")!=std::wstring::npos,"the changes are in the record");
        check(act("action_set",L"neighbor\nactoranim\n")==1&&act("action_get",L"neighbor")==2&&std::wstring(big).find(L"actoranim=\n")!=std::wstring::npos,"an empty value clears a name");
        check(act("action_set",L"neighbor\ncolor\n1")==0&&act("action_set",L"neighbor\ntime\nx")==0&&act("action_set",L"woody\ntime\n1")==0
            &&act("action_set",L"neighbor")==0,"unknown fields, bad numbers, other actors and short commands are refused");
        check(act("action_set",L"neighbor\nactoranim\nsearch")==1&&act("action_set",L"neighbor\ntime\n6")==1&&act("action_set",L"neighbor\nobjanim\n")==1,"put back");
        ScriptActors::seen.clear();
    }
    clearJobs(first.value);
    release(routine);release(routine2);
    void* empty=nullptr;native<void**(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(first.value,0x30),&empty);
    pathStore.clear();claims[0]={};claims[1]={};
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) { void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next; }
    freeNative(head);
    for(void* object:{first.value,target.value}) { release(field<void*>(object,0x1c));field<void*>(object,0x1c)=nullptr; }
}
