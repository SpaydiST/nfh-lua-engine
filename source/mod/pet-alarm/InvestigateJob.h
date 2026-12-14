#pragma once

static bool investigateReady;
static void* investigateTable;
static void makeName(Ref& out,const wchar_t* text) {
    native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&out.value,text);
}
struct Investigation {
    std::wstring target,rule,animation,replacement,reactionAction;
    unsigned time=~0u;
    int count=-1;
    unsigned flags=0; // room visit gate=1, destroy after final reaction=2, replacement name stored by rule identity=8, reaction action stored by rule identity=16.
    bool danger=false,anger=false,stuck=false;
};
static bool investigateNumber(const wchar_t*& p,const wchar_t* last,unsigned& number) {
    const wchar_t* begin=p;number=0;
    while(p!=last&&*p>=L'0'&&*p<=L'9') {
        unsigned digit=static_cast<unsigned>(*p++-L'0');
        if(number>(0x7fffffffu-digit)/10)return false;
        number=number*10+digit;
    }
    return p!=begin;
}
static bool investigation(void* behavior,Investigation& out) {
    if(!behavior)return false;
    const auto* first=field<const wchar_t*>(behavior,4);
    const auto* last=field<const wchar_t*>(behavior,8);
    constexpr wchar_t legacy[]=L"investigate@",prefix[]=L"investigate2@",danger[]=L"danger2@",anger[]=L"anger2@",stuck[]=L"stuck2@";
    if(!first||last<=first||last-first>4096)return false;
    const size_t size=static_cast<size_t>(last-first);
    out.danger=size>_countof(danger)-1&&!wmemcmp(first,danger,_countof(danger)-1);
    out.anger=size>_countof(anger)-1&&!wmemcmp(first,anger,_countof(anger)-1);
    out.stuck=size>_countof(stuck)-1&&!wmemcmp(first,stuck,_countof(stuck)-1);
    const bool options=out.anger||out.danger||out.stuck||(size>_countof(prefix)-1&&!wmemcmp(first,prefix,_countof(prefix)-1));
    const size_t length=out.anger?_countof(anger)-1:out.danger?_countof(danger)-1:out.stuck?_countof(stuck)-1:options?_countof(prefix)-1:_countof(legacy)-1;
    if(size<=length||(!options&&wmemcmp(first,legacy,length)))return false;
    const wchar_t* p=first+length;
    unsigned time=0;
    if(out.stuck)time=~0u;
    else if(*p==L'*') { time=~0u; ++p; }
    else {
        if(!investigateNumber(p,last,time))return false;
    }
    if(!out.stuck&&(p==last||*p++!=L'@'||p==last))return false;
    if(options) {
        unsigned count=0,flags=0;
        if(last-p>=2&&p[0]==L'-'&&p[1]==L'1') { out.count=-1;p+=2; }
        else {
            if(!investigateNumber(p,last,count))return false;
            out.count=static_cast<int>(count);
        }
        if(p==last||*p++!=L'@'||!investigateNumber(p,last,flags)||p==last||*p++!=L'@')return false;
        if(out.stuck?flags>4u:((flags&~27u)||((flags&8u)&&!(flags&2u))))return false;
        const wchar_t* id=p;
        while(p!=last&&*p!=L'@')++p;
        if(p==id||p==last)return false;
        const wchar_t* idEnd=p;
        if(++p==last)return false;
        try {
            out.rule.assign(first,last);
            if(!out.stuck&&(flags&8u)) {
                out.replacement=InvestigateXml::recallReplacement(std::wstring(id,idEnd));
                if(out.replacement.empty())return false;
            }
            if(!out.stuck&&(flags&16u)) {
                out.reactionAction=InvestigateXml::recallReaction(std::wstring(id,idEnd));
                if(out.reactionAction.empty())return false;
            }
        } catch(const std::bad_alloc&) { return false; }
        out.flags=flags;
    }
    if(out.stuck) {
        const wchar_t* anim=p;
        while(p!=last&&*p!=L'@')++p;
        if(p==anim||p==last||++p==last)return false;
        try { out.animation.assign(anim,p-1); } catch(const std::bad_alloc&) { return false; }
    }
    try {
        out.target.assign(p,last);
    } catch(const std::bad_alloc&) { return false; }
    out.time=time; return true;
}
struct InvestigationUse {
    std::wstring rule,target;
    int remaining;
    unsigned position=0;
    bool roomUsed=false,edgeUsed=false,seen=false;
    std::shared_ptr<void> activeJob;
};
struct InvestigationActor {
    void* actor; void* room;
    std::vector<InvestigationUse> rules;
    bool angry=false;
    unsigned angerBegan=0,angerTime=0;
};
struct InvestigationWorld {
    void* world; void* level; unsigned tick;
    std::vector<InvestigationActor> actors;
};
static std::vector<InvestigationWorld> investigationWorlds;
// The stock caught scene resolves "neighbor" again from Woody's job. Keep
// the actual aggressor selected until this world's caught scene has finished.
struct AngerCapture { void* world=nullptr;void* level=nullptr;unsigned tick=0,who=0; };
static AngerCapture angerCapture;
static void refreshAngerCapture(void* world) {
    if(angerCapture.world==world&&(field<void*>(world,4)!=angerCapture.level||field<unsigned>(world,GameBuild::world(0x84))!=3
        ||static_cast<int>(field<unsigned>(world,GameBuild::world(0x58))-angerCapture.tick)<0))angerCapture={};
}
static unsigned captureNeighbor(void* level) {
    if(!angerCapture.who||angerCapture.level!=level)return 0;
    refreshAngerCapture(angerCapture.world);
    return angerCapture.who;
}
static void resetInvestigations(void* world) {
    if(angerCapture.world==world)angerCapture={};
    investigationWorlds.erase(std::remove_if(investigationWorlds.begin(),investigationWorlds.end(),
        [world](const InvestigationWorld& value){return value.world==world;}),investigationWorlds.end());
}
static void refreshInvestigationWorld(InvestigationWorld& state) {
    void* level=field<void*>(state.world,4);
    unsigned tick=field<unsigned>(state.world,GameBuild::world(0x58));
    if(level!=state.level||static_cast<int>(tick-state.tick)<0)state.actors.clear();
    state.level=level;state.tick=tick;
}
static void refreshInvestigationActor(InvestigationActor& state) {
    void* room=field<void*>(state.actor,0x1c);
    if(room!=state.room)for(auto& use:state.rules) {
        use.roomUsed=false;
        if(use.position==1)use.edgeUsed=false;
    }
    state.room=room;
}
static InvestigationActor* investigationActor(void* world,void* actor,bool create) {
    InvestigationWorld* current=nullptr;
    for(auto& state:investigationWorlds)if(state.world==world) { current=&state;break; }
    if(!current) {
        if(!create)return nullptr;
        investigationWorlds.push_back({world,field<void*>(world,4),field<unsigned>(world,GameBuild::world(0x58)),{}});
        current=&investigationWorlds.back();
    }
    refreshInvestigationWorld(*current);
    InvestigationActor* who=nullptr;
    for(auto& state:current->actors)if(state.actor==actor) { who=&state;break; }
    if(!who) {
        if(!create)return nullptr;
        current->actors.push_back({actor,field<void*>(actor,0x1c),{}});who=&current->actors.back();
    }
    refreshInvestigationActor(*who);
    return who;
}
static InvestigationUse* investigationUse(void* world,void* actor,const Investigation& spec,bool create) {
    if(spec.rule.empty()||(spec.count<0&&!(spec.flags&1)&&!spec.stuck))return nullptr;
    auto* who=investigationActor(world,actor,create);
    if(!who)return nullptr;
    for(auto& use:who->rules)if(use.rule==spec.rule)return &use;
    if(!create)return nullptr;
    who->rules.push_back({spec.rule,spec.target,spec.count,spec.flags&5u});return &who->rules.back();
}
static bool investigationAvailable(void* world,void* actor,const Investigation& spec) {
    if(!spec.count)return false;
    auto* use=investigationUse(world,actor,spec,false);
    return !use||(use->remaining!=0&&(!(spec.flags&1)||!use->roomUsed)
        &&(!spec.stuck||!use->edgeUsed));
}
static bool consumeInvestigation(void* world,void* actor,const Investigation& spec) {
    // always/-1 has no counter (use may be null) but destroy still removes the
    // target after its first completed reaction; a destroyed target cannot loop.
    const bool unlimited=spec.count<0;
    auto* use=investigationUse(world,actor,spec,true);
    if(!use)return unlimited&&(spec.flags&2);
    if(use->remaining>0)--use->remaining;
    if(spec.flags&1)use->roomUsed=true;
    if(spec.stuck)use->edgeUsed=true;
    return (spec.flags&2)&&(unlimited||(spec.count>0&&use->remaining==0));
}
static bool queuedJob(void* actor,void* job) {
    if(!job||!actor)return false;
    void* queue=field<void*>(actor,0x18);
    if(!queue)return false;
    void* sentinel=field<void*>(queue,8);
    if(!sentinel)return false;
    for(void* node=field<void*>(sentinel,0);node!=sentinel;node=field<void*>(node,0))
        if(field<void*>(node,8)==job)return true;
    return false;
}
static bool stuckNear(void* world,void* actor,const InvestigationUse& use) {
    Ref targetName,target;
    makeName(targetName,use.target.c_str());
    if(!targetName.value)return false;
    native<void**(__thiscall*)(void*,void**,void*)>(0x433030)(
        field<void*>(world,4),&target.value,targetName.value);
    if(!target.value||(field<unsigned>(target.value,0x14)&0x20)==0
        ||field<void*>(target.value,0x1c)!=field<void*>(actor,0x1c))return false;
    POINT position{};
    auto* hotspot=native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(
        target.value,&position,field<void*>(actor,4));
    if(!hotspot)return false;
    const int64_t delta=static_cast<int64_t>(field<int>(actor,0x28))-hotspot->x;
    return delta>-15&&delta<15;
}
static void finishStuckUpdate(void* world) {
    for(auto& state:investigationWorlds)if(state.world==world) {
        bool relevant=false;
        for(const auto& actor:state.actors)for(const auto& use:actor.rules)
            if(use.rule.compare(0,7,L"stuck2@")==0)relevant=true;
        if(!relevant)return;
        refreshInvestigationWorld(state);
        void* sentinel=field<void*>(world,0x30);
        for(auto who=state.actors.begin();who!=state.actors.end();) {
            bool present=false;
            if(sentinel)for(void* node=field<void*>(sentinel,0);node!=sentinel;node=field<void*>(node,0))
                if(field<void*>(node,8)==who->actor) { present=true;break; }
            if(!present) { who=state.actors.erase(who);continue; }
            for(auto& use:who->rules) {
            if(use.position==4&&use.edgeUsed&&!stuckNear(world,who->actor,use))
                use.edgeUsed=false;
            if(use.activeJob) {
                if(queuedJob(who->actor,use.activeJob.get())) { use.seen=false;continue; }
                use.activeJob.reset();
                // The trigger engine may skip conditions while an action runs.
                // Observe one complete update before considering a new entry.
                use.seen=true;
            } else if(!use.seen&&use.position==0)use.edgeUsed=false;
            use.seen=false;
            }
            ++who;
        }
        break;
    }
}
static void observeInvestigationUses(void* world,void* actor) {
    for(auto& state:investigationWorlds)if(state.world==world) {
        refreshInvestigationWorld(state);
        for(auto& who:state.actors)if(who.actor==actor)refreshInvestigationActor(who);
        break;
    }
}
static void lookupObject(Ref& out,void* world,void* name) {
    native<void**(__thiscall*)(void*,void**,void*)>(0x433030)(field<void*>(world,4),&out.value,name);
}
static bool hasAction(void* object,void* actor,void* name) {
    return object&&native<bool(__thiscall*)(void*,void*,void*)>(0x4302c0)(object,field<void*>(actor,4),name);
}
static bool objectAction(void* world,void* actor,void* object,void* action,bool protect=false) {
    if(!hasAction(object,actor,action))return false;
    Ref job;
    native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
        &job.value,field<void*>(object,4),action,false,false);
    if(!job.value)return false;
    if(protect)field<BYTE>(job.value,4)=0;
    queue(actor,job.value,world); return true;
}
static bool investigationTargetBusy(void* world,void* actor,void* target) {
    void* sentinel=field<void*>(world,0x30);
    if(!sentinel)return false;
    for(void* node=field<void*>(sentinel,0);node!=sentinel;node=field<void*>(node,0)) {
        void* other=field<void*>(node,8);
        void* used=other?field<void*>(other,0x30):nullptr;
        if(other!=actor&&used&&native<bool(__cdecl*)(void*,void*)>(0x4125d0)(used,field<void*>(target,4)))return true;
    }
    return false;
}
static bool anotherDanger(void* world,void* actor);
static bool anotherFastNeighbor(void* world,void* actor);
static bool beginAngerEncounter(void* world,void* actor,void* woody) {
    if(field<unsigned>(world,GameBuild::world(0x84))>1)return true;
    // Finish Woody's uninterruptible door/action before starting the stock
    // caught scene. It supplies the approach, fear and kill animations.
    if(!native<bool(__thiscall*)(void*,void*,unsigned)>(0x42fa30)(woody,world,1))return false;
    const auto* first=field<const wchar_t*>(field<void*>(actor,4),4);
    const auto* last=field<const wchar_t*>(field<void*>(actor,4),8);
    const bool second=last-first==9&&!wmemcmp(first,L"neighbor2",9);
    angerCapture={world,field<void*>(world,4),field<unsigned>(world,GameBuild::world(0x58)),second?2u:1u};
    field<unsigned>(world,GameBuild::world(0x84))=3;
    native<void(__thiscall*)(void*)>(0x418ff0)(world);
    ModLog::write("PetAlarmFix",second?"anger: Woody caught by neighbor2.\r\n":"anger: Woody caught by neighbor.\r\n");
    return true;
}
// Anger is an actor-local mode, not a job. Its deadline never owns or
// interrupts the actor's current object, door, JSON cursor or native routine.
static bool angry(void* world,void* actor) {
    auto* state=investigationActor(world,actor,false);
    if(!state||!state->angry)return false;
    if(field<unsigned>(world,GameBuild::world(0x84))>1||(state->angerTime!=~0u
        &&field<unsigned>(world,GameBuild::world(0x58))-state->angerBegan>=state->angerTime))state->angry=false;
    return state->angry;
}
static void startAnger(void* world,void* actor,const Investigation& spec) {
    if(field<unsigned>(world,GameBuild::world(0x84))>1||angry(world,actor)||!investigationAvailable(world,actor,spec))return;
    try {
        auto* state=investigationActor(world,actor,true);
        consumeInvestigation(world,actor,spec);
        state->angerBegan=field<unsigned>(world,GameBuild::world(0x58));state->angerTime=spec.time;
        state->angry=spec.time!=0;
        ModLog::write("PetAlarmFix","anger: actor mode enabled; routine continues.\r\n");
    } catch(const std::bad_alloc&) {
        ModLog::write("PetAlarmFix","anger: cannot allocate actor state.\r\n");
    }
}
static void observeAnger(void* world,void* actor) {
    if(!angry(world,actor)||field<BYTE>(actor,0x78)
        ||(field<unsigned>(actor,0x14)&0x24)!=0x20)return;
    Ref name,woody;makeName(name,L"woody");lookupObject(woody,world,name.value);
    if(!woody.value||field<BYTE>(woody.value,0x78)
        ||(field<unsigned>(woody.value,0x14)&0x24)!=0x20)return;
    void* room=field<void*>(actor,0x1c);
    if(room&&room==field<void*>(woody.value,0x1c))beginAngerEncounter(world,actor,woody.value);
}
struct InvestigateJob {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual bool run(void* world,void* actor) {
        // Investigations walk (or run, in danger mode). The interrupted routine,
        // or its still-queued movement child, expects its own speed afterwards.
        if(!speedSaved) { savedSpeed=field<unsigned>(actor,0x38);speedSaved=true; }
        const bool done=step(world,actor);
        if(done)field<unsigned>(actor,0x38)=savedSpeed;
        return done;
    }
    bool step(void* world,void* actor) {
        if(danger)return runDanger(world,actor);
        if(noiseRoom.value) {
            field<unsigned>(actor,0x38)=0;
            if(field<void*>(actor,0x30)) {
                Ref leave;
                native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
                if(!leave.value)return true;
                queue(actor,leave.value,world);return false;
            }
            if(phase==2)return true;
            if(expired(world)||arrived(actor)||phase==1) {
                phase=2;react(world,actor);return false;
            }
            Ref move;
            native<void**(__cdecl*)(void**,void*,void*,bool)>(0x46d6d0)(
                &move.value,noiseRoom.value,world,false);
            if(!move.value)return true;
            phase=1;queue(actor,move.value,world);return false;
        }
        if(phase==3)return finishDestroy(world,actor);
        if(phase==2) {
            if(!reacted||!destroyAfterReaction||!live(world)||target.value==actor)return true;
            if(investigationTargetBusy(world,actor,target.value))return false;
            phase=3;
            if(objectAction(world,actor,target.value,destroy.value,true)
                ||objectAction(world,actor,actor,fallbackDestroy.value,true))return false;
            ModLog::write("PetAlarmFix","investigate: destroy animation unavailable; target preserved.\r\n");
            return true;
        }
        if(!live(world))failed=true;
        if(time!=~0u&&field<unsigned>(world,GameBuild::world(0x58))-began>=time&&!arrived(actor))failed=true;
        // Even immediate failure must finish native leave before a local reaction.
        if(field<void*>(actor,0x30)) {
            Ref leave;
            native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
            if(!leave.value)return true;
            queue(actor,leave.value,world); return false;
        }
        field<unsigned>(actor,0x38)=0;
        if(failed) {
            phase=2;
            reacted=react(world,actor,destroyAfterReaction);
            if(reacted)
                ModLog::write("PetAlarmFix","investigate: target lost or deadline reached; actor surprise.\r\n");
            else ModLog::write("PetAlarmFix","investigate: actor surprise action unavailable; resuming routine.\r\n");
            return false;
        }
        if(arrived(actor)) {
            phase=2;
            // The reaction is actor-local. It finishes before final cleanup and
            // before the saved routine can resume from the queue underneath.
            reacted=react(world,actor,destroyAfterReaction);
            ModLog::write("PetAlarmFix",reacted?"investigate: arrived; actor surprise.\r\n"
                :"investigate: actor surprise action unavailable; target preserved.\r\n");
            return false;
        }
        POINT point{};
        destination(actor,point);
        void* room=field<void*>(target.value,0x1c);
        // If a completed native route did not arrive and the destination did
        // not move, it is unreachable. Do not retry forever without a timer.
        if(phase==1&&room==goalRoom.value&&point.x==goal.x&&point.y==goal.y) {
            failed=true; return step(world,actor);
        }
        Ref move;
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(
            &move.value,field<void*>(room,4),&point);
        if(!move.value) { failed=true; return step(world,actor); }
        retain(room); release(goalRoom.value); goalRoom.value=room; goal=point;
        phase=1; queue(actor,move.value,world); return false;
    }
    virtual void** interrupt(void** output,void* world,void* actor) {
        if(danger)calm(world,actor);
        else field<unsigned>(actor,0x38)=0;
        if(speedSaved)field<unsigned>(actor,0x38)=savedSpeed;
        *output=nullptr; return output;
    }
    virtual void trigger(void*,void*,void*,void*,unsigned) {}
    virtual bool accepts(void*,void*,void*,void*,unsigned) { return false; }
    BYTE interruptible=1,padding[3]{};
    // Native movement/action children use priority2. Keeping this at1 lets
    // Interrupt(...,2) cancel just those children and preserve this and routine.
    unsigned priority=1,references=1,phase=0,time,began,savedSpeed=0;
    bool speedSaved=false;
    bool failed=false,destroyAfterReaction=false,reacted=false,danger=false,dangerStarted=false,dangerStopped=false;
    Ref name,target,noiseRoom,goalRoom,reaction,defaultReaction,destroy,fallbackDestroy,forbidden,hopFrom,replacement;
    // A missing custom action falls back to the stock surprise.
    bool react(void* world,void* actor,bool protect=false) {
        return objectAction(world,actor,actor,reaction.value,protect)
            ||(defaultReaction.value&&objectAction(world,actor,actor,defaultReaction.value,protect));
    }
    std::vector<void*> visitedRooms;
    std::vector<std::pair<void*,void*>> blockedEdges;
    POINT goal{};
    InvestigateJob(void* world,const Investigation& spec,void* sourceRoom=nullptr):time(spec.time),began(field<unsigned>(world,GameBuild::world(0x58))),danger(spec.danger) {
        investigateTable=*reinterpret_cast<void**>(this);
        makeName(name,spec.target.c_str()); lookupObject(target,world,name.value);
        noiseRoom.value=sourceRoom;retain(sourceRoom);
        makeName(reaction,danger?L"search":spec.reactionAction.empty()?L"surprise":spec.reactionAction.c_str());
        if(!danger&&!spec.reactionAction.empty())makeName(defaultReaction,L"surprise");
        makeName(destroy,L"destroy");makeName(fallbackDestroy,L"_petalarm_destroy");
        if(danger)makeName(forbidden,L"fro");
        if(!spec.replacement.empty())makeName(replacement,spec.replacement.c_str());
    }
    bool expired(void* world) const { return time!=~0u&&field<unsigned>(world,GameBuild::world(0x58))-began>=time; }
    bool legalEdge(void* world,void* from,void* to,const RoomNeighbors::Connection& edge) const {
        if(!edge.doorIn||!edge.doorOut)return false;
        Ref in,out;lookupObject(in,world,edge.doorIn);lookupObject(out,world,edge.doorOut);
        return in.value&&out.value&&(field<unsigned>(in.value,0x14)&0x20)
            &&(field<unsigned>(out.value,0x14)&0x20)&&field<void*>(in.value,0x1c)==from
            &&field<void*>(out.value,0x1c)==to;
    }
    void* nextRoom(void* world,void* start) {
        struct Step { void* room;size_t parent; };
        std::vector<Step> route{{start,0}};
        for(size_t i=0;i<route.size()&&route.size()<=20000;++i) {
            void* from=route[i].room;
            if(i&&std::find(visitedRooms.begin(),visitedRooms.end(),from)==visitedRooms.end()) {
                while(route[i].parent)i=route[i].parent;
                return route[i].room;
            }
            bool valid=RoomNeighbors::visitConnections(from,[&](RoomNeighbors::Connection* edge) {
                if(native<bool(__cdecl*)(void*,void*)>(0x4125d0)(edge->name,forbidden.value))return;
                Ref room;native<void**(__thiscall*)(void*,void**,void*)>(0x4331b0)(field<void*>(world,4),&room.value,edge->name);
                if(!room.value||!legalEdge(world,from,room.value,*edge))return;
                if(std::find(blockedEdges.begin(),blockedEdges.end(),std::make_pair(from,room.value))!=blockedEdges.end())return;
                for(const auto& step:route)if(step.room==room.value)return;
                if(route.size()<20001)route.push_back({room.value,i});
            });
            if(!valid)return nullptr;
        }
        return nullptr;
    }
    bool hop(void* world,void* actor,void* room) {
        POINT point{
            static_cast<LONG>((static_cast<int64_t>(field<int>(room,0x14))+field<int>(room,0x1c))/2),
            static_cast<LONG>((static_cast<int64_t>(field<int>(room,0x18))+field<int>(room,0x20))/2)};
        Ref move;native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&move.value,field<void*>(room,4),&point);
        if(!move.value||field<unsigned>(move.value,0x24))return false;
        void* head=field<void*>(move.value,0x20);
        if(!head||field<void*>(head,0)!=head||field<void*>(head,4)!=head)return false;
        void* node=native<void*(__cdecl*)(size_t)>(0x486fd0)(12);
        if(!node)return false;
        // This is the GoTo job's owned NativeString path, not the actor job
        // queue. Match its allocator, retained values and native destructor.
        void* previous=field<void*>(head,4);
        field<void*>(node,0)=head;field<void*>(node,4)=previous;
        field<void*>(node,8)=field<void*>(room,4);retain(field<void*>(node,8));
        field<void*>(previous,0)=node;field<void*>(head,4)=node;
        field<unsigned>(move.value,0x24)=1;field<BYTE>(move.value,0x15)=1;
        // A single authored edge prevents the native weighted pathfinder
        // from silently selecting fro as an intermediate room.
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&hopFrom.value,&field<void*>(actor,0x1c));
        native<void(__thiscall*)(void**,void**)>(0x4615d0)(&goalRoom.value,&room);
        phase=1;queue(actor,move.value,world);return true;
    }
    bool calm(void* world,void* actor) {
        field<unsigned>(actor,0x38)=0;
        if(dangerStarted) {
            dangerStarted=false;
            // The native alarm cloud and fast scene motion belong to the
            // world. Keep them until the other neighbor's danger also ends.
            if(!anotherDanger(world,actor)&&!anotherFastNeighbor(world,actor)) {
                motion(world,nullptr);
                native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(world,nullptr,0,0);
            }
            ModLog::write("PetAlarmFix","danger: calm; resuming routine.\r\n");
        }
        return true;
    }
    bool runDanger(void* world,void* actor) {
        if(expired(world))dangerStopped=true;
        // Complete the old interaction's native leave before running or
        // calming; an uninterruptible door animation is never torn down.
        if(field<void*>(actor,0x30)) {
            Ref leave;native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
            if(!leave.value)return calm(world,actor);
            queue(actor,leave.value,world);return false;
        }
        if(dangerStopped||phase==2)return calm(world,actor);
        void* room=field<void*>(actor,0x1c);
        if(!room)return calm(world,actor);
        if(!dangerStarted) {
            native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(world,*native<void**>(0x52204c),0,0);
            motion(world,*native<void**>(0x522038));dangerStarted=true;
        }
        field<unsigned>(actor,0x38)=2;
        try {
            const bool entered=phase==1&&room==goalRoom.value;
            if(phase==1&&!entered)blockedEdges.push_back({hopFrom.value,goalRoom.value});
            if(std::find(visitedRooms.begin(),visitedRooms.end(),room)==visitedRooms.end())visitedRooms.push_back(room);
            void* next=nextRoom(world,room);
            const bool moving=next&&hop(world,actor,next);
            if(!moving)phase=2;
            // Choose/queue the next hop at the entrance. Native push-front
            // puts this local reaction above it, including on revisits.
            const bool reacting=entered&&objectAction(world,actor,actor,reaction.value);
            if(entered&&!reacting)
                ModLog::write("PetAlarmFix","danger: actor search action unavailable; continuing tour.\r\n");
            if(moving||reacting)return false;
        } catch(const std::bad_alloc&) {
            ModLog::write("PetAlarmFix","danger: route allocation failed; stopping safely.\r\n");
        }
        return calm(world,actor);
    }
    // Use the same native replace effect as JSON "replace" and combine.xml, so
    // OffsetFix (when loaded) carries the target's offset and layer over.
    bool replaceTarget(void* world,void* actor) {
        Ref to;lookupObject(to,world,replacement.value);
        if(!to.value) {
            ModLog::write("PetAlarmFix","investigate: replacement object missing; target preserved.\r\n");
            return true;
        }
        Ref functor;
        native<void**(__thiscall*)(void**,void**,void**)>(0x43bda0)(&functor.value,&name.value,&replacement.value);
        if(!functor.value) {
            ModLog::write("PetAlarmFix","investigate: replace effect unavailable; target preserved.\r\n");
            return true;
        }
        field<unsigned>(functor.value,0xc)=1;
        // Apply the native effect right here, like the plain removal does. A
        // queued effect job could be interrupted by the next "always" event
        // before it ran, leaving the target in place to be investigated again.
        native<void(__thiscall*)(void*,void*,void*)>(0x470530)(functor.value,world,actor);
        ModLog::write("PetAlarmFix","investigate: final surprise completed; target replaced.\r\n");
        return true;
    }
    bool finishDestroy(void* world,void* actor) {
        if(!live(world))return true;
        if(field<void*>(actor,0x30)) {
            Ref leave;
            native<void**(__cdecl*)(void**,void*)>(0x46b0b0)(&leave.value,field<void*>(actor,0x30));
            if(!leave.value)return true;
            queue(actor,leave.value,world);return false;
        }
        if(investigationTargetBusy(world,actor,target.value))return false;
        if(replacement.value)return replaceTarget(world,actor);
        // Native level removal also emits the renderer message, disables the
        // object and unregisters an animated actor. Do not erase map nodes.
        native<void(__thiscall*)(void*,void*)>(0x419f60)(world,name.value);
        ModLog::write("PetAlarmFix","investigate: final surprise completed; target destroyed.\r\n");
        return true;
    }
    bool live(void* world) const {
        if(noiseRoom.value)return true;
        if(!target.value)return false;
        Ref current; lookupObject(current,world,name.value);
        return current.value==target.value&&(field<unsigned>(target.value,0x14)&0x20)
            &&field<void*>(target.value,0x1c);
    }
    void destination(void* actor,POINT& point) const {
        native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(target.value,&point,field<void*>(actor,4));
    }
    bool arrived(void* actor) const {
        if(noiseRoom.value) {
            void* room=field<void*>(actor,0x1c);
            return room&&native<bool(__cdecl*)(void*,void*)>(0x4125d0)(field<void*>(room,4),noiseRoom.value);
        }
        if(!target.value||!field<void*>(target.value,0x1c)
            ||field<void*>(actor,0x1c)!=field<void*>(target.value,0x1c))return false;
        POINT point{}; destination(actor,point);
        return field<int>(actor,0x28)==point.x&&field<int>(actor,0x2c)==point.y;
    }
};
static InvestigateJob* investigating(void* actor) {
    if(!investigateTable)return nullptr;
    void* jobs=field<void*>(actor,0x18);
    void* sentinel=field<void*>(jobs,8);
    for(void* node=field<void*>(sentinel,0);node!=sentinel;node=field<void*>(node,0)) {
        void* job=field<void*>(node,8);
        if(job&&*static_cast<void**>(job)==investigateTable)return static_cast<InvestigateJob*>(job);
    }
    return nullptr;
}
static bool anotherDanger(void* world,void* actor) {
    if(!investigateReady||!investigateTable)return false;
    void* head=field<void*>(world,0x30);if(!head)return false;
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* other=field<void*>(node,8);if(!other||other==actor)continue;
        auto* job=investigating(other);
        if(job&&job->danger&&job->dangerStarted)return true;
    }
    return false;
}
static bool anotherFastNeighbor(void* world,void* actor) {
    if(!investigateReady)return false;
    void* head=field<void*>(world,0x30);if(!head)return false;
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* other=field<void*>(node,8);if(!other||other==actor||field<unsigned>(other,0x38)!=2)continue;
        void* name=field<void*>(other,4);if(!name)continue;
        const auto* begin=field<const wchar_t*>(name,4);const auto* end=field<const wchar_t*>(name,8);
        if(begin&&end&&((end-begin==8&&!wmemcmp(begin,L"neighbor",8))
            ||(end-begin==9&&!wmemcmp(begin,L"neighbor2",9))))return true;
    }
    return false;
}
static void restoreDangerEffects(void* world) {
    if(!anotherDanger(world,nullptr))return;
    native<void(__thiscall*)(void*,void*,unsigned,unsigned)>(0x419180)(world,*native<void**>(0x52204c),0,0);
    motion(world,*native<void**>(0x522038));
}
static void observeInvestigation(void* world,void* actor) {
    observeInvestigationUses(world,actor);
    observeAnger(world,actor);
    auto* job=investigating(actor);
    if(job&&job->danger) {
        if(job->expired(world))job->dangerStopped=true;
        // Room entry completes the hop; do not continue towards its old
        // center point. Native interruption waits for uninterruptible doors
        // and preserves this priority1 job and the saved routine below it.
        if(job->dangerStopped||(job->phase==1&&field<void*>(actor,0x1c)==job->goalRoom.value))
            native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x431cc0)(actor,world,nullptr,2);
        return;
    }
    if(!job||job->phase>=2)return;
    if(!job->live(world)||(job->time!=~0u&&field<unsigned>(world,GameBuild::world(0x58))-job->began>=job->time&&!job->arrived(actor)))
        job->failed=true;
    if(!job->failed)return;
    // Native cancellation refuses an uninterruptible door/leave animation.
    // Retry on later ticks; never delete queue nodes or move actor coordinates.
    native<void(__thiscall*)(void*,void*,void*,unsigned)>(0x431cc0)(actor,world,nullptr,2);
}
using WorldUpdate=void(__thiscall*)(void*);
static WorldUpdate worldUpdateOriginal;
static WorldUpdate worldDestroyOriginal;
static void __fastcall worldDestroyHook(void* world,void*) {
    // State owns no native pointers. Erase before the engine releases rooms,
    // actors and the level, so allocator address reuse cannot inherit quotas.
    resetNearestAlarms(world);resetInvestigations(world);worldDestroyOriginal(world);
}
static void __fastcall worldUpdateHook(void* world,void*) {
    // Clear before native state detection: a retry on the same world must not
    // reuse neighbor2 for a later ordinary catch by the first neighbor.
    refreshAngerCapture(world);
    void* sentinel=field<void*>(world,0x30);
    if(investigateReady&&sentinel)for(void* node=field<void*>(sentinel,0);node!=sentinel;) {
        void* next=field<void*>(node,0);
        Ref actor; actor.value=field<void*>(node,8); retain(actor.value);
        if(actor.value)observeInvestigation(world,actor.value);
        node=next;
    }
    worldUpdateOriginal(world);
    finishStuckUpdate(world);
}
