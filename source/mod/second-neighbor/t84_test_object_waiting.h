#pragma once

static void testObjectWaiting() {
    stage="native object occupancy, arrival and Woody decline";
    NativeStrings strings;
    Ref level,messages,roomName,room,firstName,secondName,woodyName,helperName;
    Ref first,second,woody,helper,targetName,target,otherName,other,read,change;
    native<void*(__thiscall*)(void**)>(0x41cc30)(&level.value);
    PianoWorld world;field<void*>(&world,4)=level.value;
    InvestigationEvents events;field<void*>(&world,0x10)=&events;
    reinterpret_cast<void**(__cdecl*)(void**)>(loader+0x9310)(&messages.value);
    field<void*>(&world,8)=messages.value;field<unsigned>(&world,GameBuild::world(0x84))=2;
    field<void*>(&world,0x30)=native<void*(__cdecl*)()>(0x42f620)();
    loadInvestigationObjects(&world);
    applyInvestigationXml(&world,"<?xml version='1.0'?><actor name='woody' gfx='woody'>"
        "<speed name='mg0' speed='4' start='0' noise='0'/><speed name='mg1' speed='8' start='0' noise='0'/>"
        "<speed name='mg2' speed='4' start='0' noise='0'/><speed name='mg3' speed='8' start='0' noise='0'/>"
        "<action name='decline' actor='woody' actoranim='decline' actornextanim='ms0' time='5' noise='0'/></actor>"
        "<actor name='helper' gfx='neighbor'><action name='search' actor='helper' actoranim='search' time='4' noise='0'/></actor>"
        "<object name='kit/desk' gfx='desk'><hotspot name='neighbor' offset='600/420'/>"
        "<hotspot name='neighbor_out' offset='600/420'/><hotspot name='woody' offset='600/420'/>"
        "<hotspot name='woody_out' offset='600/420'/><hotspot name='helper' offset='600/420'/>"
        "<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='ms0' time='3' noise='0'/>"
        "<action name='read' actor='neighbor' actoranim='search' actornextanim='ms0' time='10' noise='0'/>"
        "<action name='enter' actor='woody' actoranim='ms0' time='0' noise='0'/>"
        "<action name='leave' actor='woody' actoranim='ms0' time='1' noise='0'/>"
        "<action name='change' actor='woody' actoranim='change' objanim='changed' time='10' noise='0'/>"
        "<action name='read' actor='helper' actoranim='search' actornextanim='ms0' time='4' noise='0'/></object>"
        "<object name='kit/desk-b' gfx='desk'><hotspot name='neighbor' offset='200/420'/>"
        "<hotspot name='neighbor_out' offset='200/420'/>"
        "<action name='enter' actor='neighbor' actoranim='ms0' time='0' noise='0'/>"
        "<action name='leave' actor='neighbor' actoranim='ms0' time='3' noise='0'/>"
        "<action name='read' actor='neighbor' actoranim='search' actornextanim='ms0' time='10' noise='0'/></object>");
    roomName.value=makeString(L"kit");firstName.value=makeString(L"neighbor");
    secondName.value=makeString(L"neighbor2");woodyName.value=makeString(L"woody");helperName.value=makeString(L"helper");
    targetName.value=makeString(L"kit/desk");read.value=makeString(L"read");change.value=makeString(L"change");
    POINT low{0,420},high{800,420};
    native<void*(__thiscall*)(void**,void**,const POINT*,const POINT*)>(0x42d220)(&room.value,&roomName.value,&low,&high);
    auto slot=native<void**(__thiscall*)(void*,void**)>(0x4339f0)(static_cast<BYTE*>(level.value)+0x10,&roomName.value);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(slot,&room.value);
    lookupOriginal(level.value,&first.value,firstName.value);lookupOriginal(level.value,&second.value,secondName.value);
    lookupOriginal(level.value,&woody.value,woodyName.value);lookupOriginal(level.value,&helper.value,helperName.value);
    lookupOriginal(level.value,&target.value,targetName.value);
    otherName.value=makeString(L"kit/desk-b");lookupOriginal(level.value,&other.value,otherName.value);
    check(first.value&&second.value&&woody.value&&helper.value&&target.value,"occupancy fixture loads four real actors and object");
    for(void* object:{first.value,second.value,woody.value,helper.value,target.value,other.value}) {
        retain(room.value);field<void*>(object,0x1c)=room.value;field<unsigned>(object,0x14)|=0x20;
        field<LONG>(object,0x28)=0;field<LONG>(object,0x2c)=420;
    }
    field<LONG>(target.value,0x2c)=0;field<LONG>(other.value,0x2c)=0;
    for(void* actor:{first.value,second.value,woody.value,helper.value})native<void(__thiscall*)(void*,void*)>(0x41af70)(&world,actor);
    auto tick=[&](void* actor) { ++field<unsigned>(&world,GameBuild::world(0x58));native<Update>(0x42f2d0)(actor,&world); };
    auto leave=[&](void* actor) {
        clearJobs(actor);
        if(field<void*>(actor,0x30)) {
            Ref job;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&job.value,field<void*>(actor,0x30));
            queueOriginal(actor,job.value,&world,false);
            for(unsigned i=0;i<30&&hasJobs(actor);++i)tick(actor);
        }
        if(hasJobs(actor)||field<void*>(actor,0x30)) {
            std::wcerr<<L"Leave stalled: actor="<<pathString(field<void*>(actor,4))
                <<L" used="<<pathString(field<void*>(actor,0x30))<<L"\n";
            for(void* pending:jobs(actor)) {
                std::cerr<<"job Run="<<std::hex<<expandedPathRun(pending)<<std::dec<<"\n";
                if(expandedPathRun(pending)==0x46e540)interactionTargets(pending,[&](void* name,void* action) {
                    std::wcerr<<L"target="<<pathString(name)<<L" action="<<pathString(action)<<L"\n";return false;
                });
            }
        }
        check(!hasJobs(actor)&&!field<void*>(actor,0x30),"native leave releases occupancy");
    };
    auto use=[&](void* actor,void* action,Ref& out) {
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&out.value,targetName.value,action,false,false);
        queueOriginal(actor,out.value,&world,false);
    };
    auto approachUse=[&](void* actor,void* action) {
        Ref sequence,approach,job;
        native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&sequence.value,false);
        native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,targetName.value,true);
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&job.value,targetName.value,action,false,false);
        native<void(__thiscall*)(void*,void*)>(0x46d930)(sequence.value,approach.value);
        native<void(__thiscall*)(void*,void*)>(0x46d930)(sequence.value,job.value);
        queueOriginal(actor,sequence.value,&world,false);
    };
    // Two neighbors approaching the same occupied object must both walk.
    // A peer's same-direction walk must not reserve the whole room and make
    // the second neighbor wait at its old position instead of the hotspot.
    stage="busy object with concurrent native approaches";
    field<LONG>(helper.value,0x28)=600;
    Ref busy;use(helper.value,read.value,busy);tick(helper.value);
    check(field<BYTE>(busy.value,0x24),"third actor starts a real native object action");
    for(bool differentHeight:{true,false}) {
        field<LONG>(first.value,0x28)=100;
        LONG secondStart=differentHeight?560:0;
        field<LONG>(second.value,0x28)=secondStart;field<LONG>(second.value,0x2c)=differentHeight?390:420;
        approachUse(first.value,read.value);approachUse(second.value,read.value);
        for(unsigned i=0;i<30;++i) { tick(first.value);tick(second.value); }
        check(field<LONG>(first.value,0x28)>100&&field<LONG>(first.value,0x28)<600
            &&field<LONG>(second.value,0x28)>secondStart&&field<LONG>(second.value,0x28)<=600,
            "both native approaches leave their previous positions even when hotspot heights differ");
        for(unsigned i=0;i<220;++i) { tick(first.value);tick(second.value); }
        for(void* actor:{first.value,second.value}) {
            check(field<LONG>(actor,0x28)==600&&field<LONG>(actor,0x2c)==420&&hasJobs(actor)
                &&!field<void*>(actor,0x30)&&pianoAnimation(actor)!=L"search",
                "both neighbors wait at the next occupied hotspot rather than their previous position");
            clearJobs(actor);field<LONG>(actor,0x28)=0;
        }
    }
    clearJobs(helper.value);
    // First actor stays in the object, without relying on a path/neighbor2 lease.
    stage="native object occupancy, arrival and Woody decline";
    field<LONG>(first.value,0x28)=600;
    Ref enter;native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&enter.value,targetName.value,nullptr);
    queueOriginal(first.value,enter.value,&world,false);
    for(unsigned i=0;i<20&&hasJobs(first.value);++i)tick(first.value);
    check(named(field<void*>(first.value,0x30),L"kit/desk"),"native Enter records the occupying actor");
    approachUse(second.value,read.value);
    bool walked=false;
    for(unsigned i=0;i<220;++i) {
        tick(second.value);
        LONG x=field<LONG>(second.value,0x28);walked|=x>0&&x<600;
        check(pianoAnimation(second.value)!=L"search","waiting actor never starts the occupied object action");
    }
    check(walked&&field<LONG>(second.value,0x28)==600&&hasJobs(second.value)
        &&!field<void*>(second.value,0x30),"second neighbor approaches first, then waits at the object");
    const std::wstring objectAnim=pianoAnimation(target.value);
    approachUse(woody.value,change.value);
    auto woodyCommands=[&]() { for(void* pending:jobs(woody.value))if(expandedPathRun(pending)!=0x4702b0)return true;return false; };
    unsigned declineFrames=0,declineStarts=0;bool woodyWalked=false,wasDeclining=false;
    for(unsigned i=0;i<240&&woodyCommands();++i) {
        tick(woody.value);LONG x=field<LONG>(woody.value,0x28);woodyWalked|=x>0&&x<600;
        bool declining=pianoAnimation(woody.value)==L"decline";
        declineFrames+=declining;declineStarts+=declining&&!wasDeclining;wasDeclining=declining;
        check(pianoAnimation(target.value)==objectAnim,"declined Woody command does not change object animation");
    }
    check(woodyWalked&&field<LONG>(woody.value,0x28)==600&&declineFrames>=5&&declineStarts==1&&!woodyCommands()
        &&!field<void*>(woody.value,0x30),"Woody arrives, declines once and finishes without entering the occupied object");
    leave(first.value);
    bool readAfterRelease=false;
    for(unsigned i=0;i<80&&hasJobs(second.value);++i) { tick(second.value);readAfterRelease|=pianoAnimation(second.value)==L"search"; }
    check(readAfterRelease&&!hasJobs(second.value),"waiting neighbor resumes its original action when the object is free");
    leave(second.value);

    // Direct XML Use actions do not necessarily Enter. Their active native
    // jobs must also prevent other actors from using the same target.
    Ref owner,waiter;
    use(woody.value,change.value,owner);tick(woody.value);
    check(field<BYTE>(owner.value,0x24)&&!field<void*>(woody.value,0x30),"direct Woody Use starts without an Enter lease");
    field<LONG>(helper.value,0x28)=600;
    use(helper.value,read.value,waiter);tick(helper.value);
    check(!field<BYTE>(waiter.value,0x24)&&hasJobs(helper.value),"arbitrary actor waits for a direct Woody action");
    for(unsigned i=0;i<50&&queued(woody.value,owner.value);++i)tick(woody.value);
    for(unsigned i=0;i<50&&hasJobs(helper.value);++i)tick(helper.value);
    check(!queued(woody.value,owner.value)&&!hasJobs(helper.value)&&field<BYTE>(waiter.value,0x24),"direct Use releases its occupancy at native completion");
    Ref own,ownSecond;use(first.value,read.value,own);tick(first.value);
    use(first.value,read.value,ownSecond);tick(first.value);
    check(field<BYTE>(ownSecond.value,0x24),"an actor's own jobs cannot block that actor");
    clearJobs(first.value);

    // Cancellation removes only a waiting action; there is no stale mod lock.
    Ref held,cancelled;use(first.value,read.value,held);tick(first.value);
    use(helper.value,read.value,cancelled);tick(helper.value);
    check(!field<BYTE>(cancelled.value,0x24),"cancellation fixture reaches occupied action wait");
    clearJobs(helper.value);clearJobs(first.value);
    check(!interactionBusy(&world,woody.value,targetName.value),"cancelled native jobs do not leave occupancy behind");

    // A whole A -> B scene must wait at A while a preexisting actor owns B.
    // Execute the public JSON schedule and real native children to completion.
    auto enterAt=[&](void* actor,void* name,LONG x) {
        field<LONG>(actor,0x28)=x;
        Ref job;native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&job.value,name,nullptr);
        queueOriginal(actor,job.value,&world,false);
        for(unsigned i=0;i<20&&hasJobs(actor);++i)tick(actor);
        check(interactionMatches(field<void*>(actor,0x30),pathString(name)),"preexisting scene occupant enters through the native job");
    };
    auto schedule=[&](const std::string& json) {
        pathStore.clear();claims[0]={};claims[1]={};
        pathStore.world=&world;pathStore.level=level.value;pathStore.loaded=true;
        std::string error;
        check(NeighborPathJson::parse(json,L"custom_path",pathStore.config,error),"occupancy regression uses the public JSON parser");
        check(validateNativeSteps(pathStore.config,error),"occupancy regression schedule is valid");
        for(void* actor:{first.value,second.value})ensurePathCarrier(&world,actor);
    };
    enterAt(second.value,otherName.value,200);field<LONG>(first.value,0x28)=0;
    schedule(R"JSON({"version":1,"actors":[
      {"actor":"neighbor","loop":false,"paths":[{"name":"both","steps":[
        {"do":"approach","object":"kit/desk"},{"do":"use","object":"kit/desk","action":"read"},{"do":"leave"},
        {"do":"approach","object":"kit/desk-b"},{"do":"use","object":"kit/desk-b","action":"read"},{"do":"leave"}],"next":null}]},
      {"actor":"neighbor2","loop":false,"paths":[{"name":"finish_b","steps":[
        {"do":"use","object":"kit/desk-b","action":"read"},{"do":"leave"}],"next":null}]}]})JSON");
    for(unsigned i=0;i<220;++i)tick(first.value);
    check(field<LONG>(first.value,0x28)==600&&!field<void*>(first.value,0x30)&&!claims[0].active
        &&hasJobs(first.value),"multi-object scene approaches A then waits without claiming occupied B");
    unsigned readA=0,readB=0,ownerRead=0;
    auto reading=[&](void* actor,const wchar_t* name) {
        for(void* pending:jobs(actor))if(expandedPathRun(pending)==0x46e540&&field<BYTE>(pending,0x24)
            &&interactionTargets(pending,[&](void* target,void* action) { return named(target,name)&&named(action,L"read"); }))return true;
        return false;
    };
    for(unsigned i=0;i<650&&(hasJobs(first.value)||hasJobs(second.value));++i) {
        tick(first.value);tick(second.value);
        readA+=reading(first.value,L"kit/desk");readB+=reading(first.value,L"kit/desk-b");
        ownerRead+=reading(second.value,L"kit/desk-b");
    }
    check(readA>=10&&readB>=10&&ownerRead>=10&&!hasJobs(first.value)&&!hasJobs(second.value)
        &&!field<void*>(first.value,0x30)&&!field<void*>(second.value,0x30),
        "preexisting B owner finishes and the complete A-to-B JSON scene resumes without circular waiting");
    pathStore.clear();claims[0]={};claims[1]={};

    // Two restored occupants can finish their current objects even when both
    // new case lock sets include the other occupied object.
    enterAt(first.value,targetName.value,600);enterAt(second.value,otherName.value,200);
    schedule(R"JSON({"version":1,"actors":[
      {"actor":"neighbor","loop":false,"paths":[{"name":"finish_a","steps":[
        {"do":"use","object":"kit/desk","action":"read","lock":"kit/desk-b"},{"do":"leave"}],"next":null}]},
      {"actor":"neighbor2","loop":false,"paths":[{"name":"finish_b","steps":[
        {"do":"use","object":"kit/desk-b","action":"read","lock":"kit/desk"},{"do":"leave"}],"next":null}]}]})JSON");
    for(unsigned i=0;i<100&&(hasJobs(first.value)||hasJobs(second.value));++i) { tick(first.value);tick(second.value); }
    check(!hasJobs(first.value)&&!hasJobs(second.value)&&!field<void*>(first.value,0x30)&&!field<void*>(second.value,0x30),
        "existing occupants finish and leave despite conflicting scene acquisition requests");
    pathStore.clear();claims[0]={};claims[1]={};

    // An overlapping/restored occupancy cannot stop an actor leaving its
    // previous object. Only the next interaction is allowed to wait.
    stage="overlapping occupants can leave their previous object";
    enterAt(first.value,targetName.value,600);
    native<void(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(second.value,0x30),&targetName.value);
    leave(first.value);leave(second.value);
    Ref leaveAction,strayLeave,occupied;leaveAction.value=makeString(L"leave");
    use(helper.value,read.value,occupied);tick(helper.value);
    use(second.value,leaveAction.value,strayLeave);tick(second.value);
    check(!field<BYTE>(strayLeave.value,0x24)&&queued(second.value,strayLeave.value),
        "stray Leave cannot act on another actor's occupied target");
    clearJobs(second.value);
    // An explicit JSON Leave(B) must not exit another actor's B when this
    // actor is actually occupying A. Native Leave itself does not check that.
    enterAt(second.value,otherName.value,200);
    Ref wrongLeave;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&wrongLeave.value,targetName.value);
    queueOriginal(second.value,wrongLeave.value,&world,false);
    for(unsigned i=0;i<5;++i)tick(second.value);
    check(!hasJobs(second.value)&&named(field<void*>(second.value,0x30),L"kit/desk-b")
        &&field<LONG>(second.value,0x28)==200&&field<BYTE>(occupied.value,0x24),
        "mismatched native Leave is skipped without touching the occupied foreign target or own position");
    leave(second.value);
    // A following, unstarted Leave parent is not proof that a bare Use was
    // produced by a valid exit. Test this while the actor owns no object.
    Ref following,forged;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&following.value,targetName.value);
    queueOriginal(second.value,following.value,&world,false);
    use(second.value,leaveAction.value,forged);
    check(jobs(second.value).size()==2,"standalone Leave control has a following native Leave parent");
    tick(second.value);
    check(!field<BYTE>(forged.value,0x24)&&queued(second.value,forged.value),
        "unstarted native Leave parent cannot authorize a foreign standalone Use");
    clearJobs(second.value);clearJobs(helper.value);
    // Native Leave starts its child synchronously. Its scoped permission must
    // be gone when it returns, including after cancellation of the animation.
    enterAt(second.value,otherName.value,200);
    Ref exitCancelled;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&exitCancelled.value,otherName.value);
    queueOriginal(second.value,exitCancelled.value,&world,false);
    check(!method<InteractionRun>(exitCancelled.value,8)(exitCancelled.value,&world,second.value),
        "native Leave yields after immediately starting its child");
    bool immediateLeave=false;
    for(void* pending:jobs(second.value))if(expandedPathRun(pending)==0x46e540&&field<BYTE>(pending,0x24))immediateLeave=true;
    check(immediateLeave&&!leaveContext.actor&&!leaveContext.target,
        "native exit starts synchronously and restores its scoped permission before returning");
    clearJobs(second.value);tick(second.value);
    enterAt(first.value,otherName.value,200);
    Ref afterExit;native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
        &afterExit.value,otherName.value,leaveAction.value,false,false);
    queueOriginal(second.value,afterExit.value,&world,false);tick(second.value);
    check(!field<BYTE>(afterExit.value,0x24),"cancelled exit grants no permission to a later foreign Leave");
    clearJobs(second.value);leave(first.value);

    stage="queued interaction target replaced while a neighbor waits";
    for(void* actor:{first.value,second.value}) {
        for(void* peer:{first.value,second.value,woody.value,helper.value})clearJobs(peer);
        field<unsigned>(target.value,0x14)|=0x20;
        void* peer=actor==first.value?second.value:first.value;
        Ref occupiedAction,stale;use(peer,read.value,occupiedAction);tick(peer);
        use(actor,read.value,stale);tick(actor);
        check(queued(actor,stale.value)&&!field<BYTE>(stale.value,0x24),"stale-action fixture really waits behind the other neighbor");
        const auto animation=pianoAnimation(actor);
        // A repaired prank keeps its template in the table, but removes it
        // from the live level. A non-null lookup alone cannot validate it.
        field<unsigned>(target.value,0x14)&=~0x20u;clearJobs(peer);
        tick(actor);
        check(!queued(actor,stale.value)&&!field<BYTE>(stale.value,0x24)&&pianoAnimation(actor)==animation,
            "waiting neighbor skips a removed prank instead of starting its old action");
    }
    field<unsigned>(target.value,0x14)|=0x20;

    stage="missing targets complete without entering, self fallback or stale exit";
    Ref missing,search;missing.value=makeString(L"kit/removed-prank");search.value=makeString(L"search");
    for(void* actor:{first.value,second.value}) {
        const auto animation=pianoAnimation(actor);
        Ref missingUse,missingEnter;
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
            &missingUse.value,missing.value,search.value,false,false);
        queueOriginal(actor,missingUse.value,&world,false);tick(actor);
        check(!hasJobs(actor)&&!field<BYTE>(missingUse.value,0x24)&&pianoAnimation(actor)==animation,
            "missing named object does not become an unintended actor self action");
        native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&missingEnter.value,missing.value,nullptr);
        queueOriginal(actor,missingEnter.value,&world,false);tick(actor);
        check(!hasJobs(actor)&&!field<void*>(actor,0x30),"native Enter safely skips a nonexistent object");

        // A template can retain its active flag after detachment. Presence in
        // the room and the level table are required as well as the flag.
        void* savedRoom=field<void*>(target.value,0x1c);field<void*>(target.value,0x1c)=nullptr;
        Ref detached;use(actor,read.value,detached);tick(actor);
        check(!hasJobs(actor)&&!field<BYTE>(detached.value,0x24),"roomless target cannot start a queued object action");
        field<void*>(target.value,0x1c)=savedRoom;

        const unsigned savedFlags=field<unsigned>(target.value,0x14);
        field<unsigned>(target.value,0x14)|=0x140;
        enterAt(actor,targetName.value,600);
        check(field<unsigned>(actor,0x14)&4,"native Enter records the special interaction flag before removal");
        Ref invisible;invisible.value=makeString(L"inv");
        native<void(__thiscall*)(void*,void*,void*,bool)>(0x418a00)(&world,actor,invisible.value,false);
        field<unsigned>(target.value,0x14)&=~0x20u;
        leave(actor);
        check(pianoAnimation(actor)==L"ms0"&&!(field<unsigned>(actor,0x14)&4),
            "exit from a removed object restores idle and clears the native interaction flag");
        field<unsigned>(target.value,0x14)=savedFlags;

        Ref self;
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
            &self.value,field<void*>(actor,4),search.value,false,false);
        queueOriginal(actor,self.value,&world,false);tick(actor);
        check(field<BYTE>(self.value,0x24)&&pianoAnimation(actor)==L"search",
            "a valid actor self action still starts after a missing-object skip");
        clearJobs(actor);
    }
    Ref absentVariants;field<unsigned>(target.value,0x14)&=~0x20u;field<unsigned>(other.value,0x14)&=~0x20u;
    native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&absentVariants.value,targetName.value,otherName.value);
    queueOriginal(second.value,absentVariants.value,&world,false);tick(second.value);
    check(!hasJobs(second.value)&&!field<void*>(second.value,0x30),"native Enter skips when neither alternative is live");
    field<unsigned>(other.value,0x14)|=0x20;
    Ref alternate;
    native<void**(__cdecl*)(void**,void*,void*)>(0x46b030)(&alternate.value,targetName.value,otherName.value);
    queueOriginal(second.value,alternate.value,&world,false);
    for(unsigned i=0;i<20&&hasJobs(second.value);++i)tick(second.value);
    check(named(field<void*>(second.value,0x30),L"kit/desk-b"),"native Enter still chooses the live alternative");
    leave(second.value);
    field<unsigned>(target.value,0x14)|=0x20;

    stage="deferred native repair and replacement validate their current source";
    auto replace=[&](void* from,void* to) {
        Ref effect;
        native<void**(__thiscall*)(void**,void**,void**)>(0x43bda0)(&effect.value,&from,&to);
        field<unsigned>(effect.value,0xc)=0;
        method<InteractionEffect>(effect.value,8)(effect.value,&world,second.value);
    };
    auto repair=[&](void* actor,void* from,void* to) {
        Ref sequence;native<void**(__cdecl*)(void**,bool)>(0x46d9c0)(&sequence.value,false);
        native<RepairJobs>(0x472120)(&world,actor,sequence.value,from,to,false);
        queueOriginal(actor,sequence.value,&world,false);
        for(unsigned i=0;i<20&&hasJobs(actor);++i)tick(actor);
        check(!hasJobs(actor),"repair of a missing source or destination completes as a no-op");
    };
    for(void* actor:{first.value,second.value}) {
        repair(actor,missing.value,otherName.value);
        field<unsigned>(target.value,0x14)&=~0x20u;
        repair(actor,targetName.value,otherName.value);
        field<unsigned>(target.value,0x14)|=0x20;
        repair(actor,targetName.value,missing.value);
    }
    const auto beforeTarget=pianoAnimation(target.value),beforeOther=pianoAnimation(other.value);
    field<unsigned>(target.value,0x14)&=~0x20u;
    replace(targetName.value,otherName.value);
    check(!(field<unsigned>(target.value,0x14)&0x20)&&pathLive(&world,other.value)
        &&pianoAnimation(target.value)==beforeTarget&&pianoAnimation(other.value)==beforeOther,
        "deferred replacement skips a source already removed by the other neighbor");
    replace(missing.value,otherName.value);
    field<unsigned>(target.value,0x14)|=0x20;
    replace(targetName.value,missing.value);
    check(pathLive(&world,target.value)&&pathLive(&world,other.value),"missing replacement destination leaves the source intact");
    field<unsigned>(other.value,0x14)&=~0x20u;
    replace(targetName.value,otherName.value);
    check(!pathLive(&world,target.value)&&pathLive(&world,other.value),"valid native replacement can still place an inactive destination");
    replace(otherName.value,targetName.value);
    check(pathLive(&world,target.value)&&!pathLive(&world,other.value),"reverse native replacement restores the live source for following actions");
    field<unsigned>(other.value,0x14)|=0x20;

    Ref flower,deadFlower;flower.value=makeString(L"anc/flower");deadFlower.value=makeString(L"anc/deadflower");
    native<void**(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(first.value,0x30),&flower.value);
    check(interactionBusy(&world,woody.value,deadFlower.value),"normal and prank variants share occupancy");
    void* empty=nullptr;native<void**(__thiscall*)(void**,void**)>(0x4615d0)(&field<void*>(first.value,0x30),&empty);
    pathStore.clear();claims[0]={};claims[1]={};
    for(void* actor:{first.value,second.value,woody.value,helper.value})clearJobs(actor);
    void* head=field<void*>(&world,0x30);
    for(void* node=field<void*>(head,0);node!=head;) { void* next=field<void*>(node,0);release(field<void*>(node,8));freeNative(node);node=next; }
    freeNative(head);
}
