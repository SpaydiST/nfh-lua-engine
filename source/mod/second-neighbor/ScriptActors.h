#pragma once
// Actor queries and commands for ScriptEnginemod.dll. Everything here uses the
// same game functions NeighborPath already drives (move, approach, use, leave,
// queue, interrupt). An actor is only commanded after the game's own actor
// update has been seen for it, so a script cannot push jobs into an object
// that merely shares the name lookup.
// Commands are accepted only while the game is inside one of our level hooks
// (the script tick, a level event): outside of that the world pointer may be
// stale.
namespace ScriptActors {
struct Seen { void* actor=nullptr; void* room=nullptr; std::wstring used; };
struct Plan {
    void* actor=nullptr; std::wstring name;
    int kind=0;                      // 1 walk, 2 go, 3 use
    std::wstring object,action;
    int phase=0;                     // 0 waiting for a room, 1 moving/approaching, 2 using
    void* child=nullptr;             // retained
    bool useCompleted=false;         // set only by the actual Use hook
    // A move/approach job replaces itself with path jobs, so "the job left the
    // queue" does not mean "arrived". The plan ends on arrival, or when the
    // queue has stayed at its earlier length for a while without arriving.
    // "Stopped" = same room and point for three seconds of level time. (Queue
    // length was tried first and misfired when a command replaced another.)
    unsigned stillSince=0; bool stillKnown=false;
    void* lastRoom=nullptr; LONG lastX=0,lastY=0;
    void* room=nullptr; POINT point{};
    bool held=false;                 // neighbors: child is a PlanHolder (see below)
};
// A neighbor's script command behaves like a trigger reaction: the routine is
// set aside, the command runs, and the routine resumes from its interrupted step.
// The holder is a native job with priority 1 (like PetAlarm's investigation):
// it stays in front of the routine carrier and owns the command's steps, which
// it queues ahead of itself as priority-2 children. A priority-2 interrupt (a
// stock reaction) drops those children but keeps the holder, which then queues
// them again; a full interrupt (capture, actor.stop) drops the holder itself.
// Native job ABI: six virtual slots, interruptible byte at +4, priority at +8.
struct PlanHolder {
    virtual void addRef() { ++references; }
    virtual void dropRef() { if(!--references)delete this; }
    virtual bool run(void* world,void* actor);   // world, then the actor that owns the queue
    virtual void** interrupt(void** output,void*,void*) { *output=nullptr;return output; }
    virtual void trigger(void*,void*,void*,void*,unsigned) {}
    virtual bool accepts(void*,void*,void*,void*,unsigned) { return false; }
    BYTE interruptible=1;
    BYTE padding[3]{};
    unsigned priority=1;
    unsigned references=1;
    int kind=0;                      // 1 walk, 2 go, 3 use
    int phase=0;                     // 0 start, 1 moving, 2 using, 3 done
    bool self=false,ok=false;
    bool cancelled=false;            // replaced by a newer command: leave at the next run
    bool leftSeat=false;
    unsigned retries=0;
    void* first=nullptr;             // retained: the job built by the command
    void* useChild=nullptr;          // retained: the exact Use job, not an earlier approach
    bool useCompleted=false;
    void* room=nullptr; POINT point{};
    std::wstring name,object,action;
    // A virtual destructor would add a seventh slot to the engine ABI.
    ~PlanHolder() { release(first);release(useChild); }
};
static_assert(offsetof(PlanHolder,interruptible)==4&&offsetof(PlanHolder,priority)==8,"native job prefix");
// `updating` (declared in SecondNeighbor.cpp): the actor whose own jobs are running now.
static void* world;
static int liveDepth;
static int noWorldDepth;              // end callbacks cannot touch the next world's objects
static int ownDepth;                 // jobs queued by a script command
static std::vector<Seen> seen;
static std::vector<Plan> plans;
static std::vector<std::wstring> locked;
// A puppet is an actor that only its script moves: external orders and its own
// reactions are refused (lock + trigger veto) and, for an actor that walks a routine,
// a Hold job (a PlanHolder of kind 4 that never finishes) sits in front of the routine
// carrier, so the routine waits where it is and resumes when the puppet is released.
// A controlled actor (actor.control) is a puppet that is not locked: the player's clicks
// reach it, but its routine and its own reactions stay set aside.
struct Puppet { std::wstring name; PlanHolder* hold=nullptr; bool player=false; };
// level_catch: the next level-mode question (game.exe 0x436bb0, Build 84) is answered "caught" once.
static bool catchRequested=false;
// level_win / level_lose / goal_set (Build 84): modeHook answers 5 (won) / 4 (time over) once, or 5 as soon as
// the score reaches the goal override. The score is world+0x60 (0..100); score changes go through the game's
// addScore 0x438070 (world, points, bonus, x) and the dirty byte world+0x8a makes the level mode re-check it.
// (analysis\script-engine\score-endconditions.md)
static bool winRequested=false,loseRequested=false;
static int goalOverride=-1;
static std::vector<Puppet> puppets;
// Build 84 keeps the name of the actor the player commands in one global ref<String>
// (0x5195e0, "woody" = the static 0x519628 at start). Clicks, WASD and the game's own
// woody/neighbor switch message (0x43f020) all resolve the actor through it.
// Build 78's counterpart is not mapped, so control is refused there.
static void** playerSlot() { return GameBuild::b84?reinterpret_cast<void**>(0x5195e0):nullptr; }
static bool playerChanged;
static std::wstring controlledName;               // what actor.control asked for
static bool setPlayer(const std::wstring& name) {
    void** slot=playerSlot();
    if(!slot)return false;
    Ref made;void* ref=nullptr;
    // The game compares the woody and neighbor names by pointer, so those two keep their statics.
    if(name==L"woody")ref=*native<void**>(0x521bac);
    else if(name==L"neighbor")ref=*native<void**>(0x521b70);
    else { programName(made,name);ref=made.value; }
    if(!ref)return false;
    if(*slot!=ref) {
        method<void(__thiscall*)(void*)>(ref,0)(ref);                 // the slot's own reference
        void* old=*slot;*slot=ref;
        if(old)method<void(__thiscall*)(void*)>(old,4)(old);
    }
    playerChanged=name!=L"woody";
    controlledName=playerChanged?name:std::wstring();
    return true;
}
static void forgetPuppets() {
    for(auto& p:puppets)if(p.hold) { p.hold->cancelled=true;release(p.hold); }
    puppets.clear();
    if(playerChanged)setPlayer(L"woody");
    controlledName.clear();           // control ends with the level
}
static bool isPuppet(const std::wstring& name) { for(const auto& p:puppets)if(p.name==name)return true; return false; }
static bool announced;
static unsigned runGeneration;
static void clearOutcomeRequests() { catchRequested=winRequested=loseRequested=false; }
// Called on every native run boundary, including reuse of the World pointer.
static void reset(void* current) {
    for(auto& plan:plans) {
        if(plan.held)static_cast<PlanHolder*>(plan.child)->cancelled=true;
        release(plan.child);
    }
    forgetPuppets();
    plans.clear();seen.clear();locked.clear();announced=false;
    clearOutcomeRequests();goalOverride=-1;
    world=current;++runGeneration;
}
struct NoWorld {
    NoWorld() { ++noWorldDepth; }
    ~NoWorld() { --noWorldDepth; }
};
struct Live {
    Live(void* current) {
        if(world!=current)reset(current);
        ++liveDepth;
    }
    ~Live() { --liveDepth; }
};
struct Own { Own() { ++ownDepth; } ~Own() { --ownDepth; } };
static bool tracked(void* actor) { for(const auto& s:seen)if(s.actor==actor)return true; return false; }
// The game keeps two copies of an object's position: its own (+0x28/+0x2c, used
// for approach points) and the graphic object's in GFXEngine, which draws the
// gfxdata pictures and hit-tests the anims regions from it. When the game
// places an object (0x41be70 [84: 0x43ab40]) it posts a position message
// (vtable 0x4e4908 [84: 0x4e0974]: +4 name, +8 x, +0xc y, +0x10 references) to
// the world's message queue (world+8, slot +8; the queue keeps its own reference,
// as Loader's list 0x10009100 does); the GFX receiver (slot 0x154, GFX 84 0x28790) then
// moves the graphic object (+4/+8) and its mouse area. object_move does the same.
struct PositionMessage { void* vtable; void* name; LONG x,y; LONG references; };
static_assert(sizeof(PositionMessage)==0x14,"game position message");
static void postPosition(const std::wstring& objectName,LONG x,LONG y) {
    void* queue=world?field<void*>(world,8):nullptr;
    if(!queue)return;
    Ref name;programName(name,objectName);
    if(!name.value)return;
    auto* message=native<PositionMessage*(__cdecl*)(size_t)>(0x486fd0)(sizeof(PositionMessage));   // the game's operator new
    if(!message)return;
    message->vtable=native<void*>(0x4e4908);
    message->name=name.value;method<void(__thiscall*)(void*)>(name.value,0)(name.value);
    message->x=x;message->y=y;message->references=0;
    method<void(__thiscall*)(void*)>(message,0)(message);          // ours; the queue takes its own
    method<void(__thiscall*)(void*,void*)>(queue,8)(queue,message);
    method<void(__thiscall*)(void*)>(message,4)(message);
}
// The game's own "play animation" (78 0x418a00 [84 0x4377f0], thiscall(world,
// target, String* name, int startFrame)): it remembers the name at target+0x3c
// and posts the animation message that GFX plays (receiver slot 0x15c/0x168).
// It skips a name equal to the remembered one, so a finished oneshot would not
// restart: the remembered name is cleared first (setter 78 0x42f5c0 [84
// 0x4450a0], null-safe). The scripts check the name against the graphic's
// animation set before this (an unknown name would blank the object).
static bool playAnimation(void* target,const std::wstring& animation) {
    Ref name;programName(name,animation);
    if(!name.value||!target||!world)return false;
    native<void(__thiscall*)(void*,void*)>(0x42f5c0)(target,nullptr);
    native<void(__thiscall*)(void*,void*,void*,int)>(0x418a00)(world,target,name.value,0);
    return true;
}
static bool isLocked(const std::wstring& name) { for(const auto& l:locked)if(l==name)return true; return false; }
static const wchar_t* kindName(int kind) { return kind==1?L"walk":kind==2?L"go":L"use"; }
static void emitFinished(const std::wstring& name,int kind,bool ok) {
    if(ScriptBridge::emitEvent)ScriptBridge::emitEvent("actor_done",name.c_str(),kindName(kind),ok?1.0:0.0);
}
static void finish(size_t index,bool ok) {
    Plan plan=std::move(plans[index]);
    plans.erase(plans.begin()+index);
    release(plan.child);
    emitFinished(plan.name,plan.kind,ok);
}
static void useFinished(void* current,void* actor,void* job) {
    if(current!=world)return;
    for(auto& plan:plans)if(plan.actor==actor) {
        if(plan.held) {
            auto* holder=static_cast<PlanHolder*>(plan.child);
            if(holder->phase==2&&holder->useChild==job)holder->useCompleted=true;
        } else if(plan.phase==2&&plan.child==job)plan.useCompleted=true;
        return;
    }
}
// Runs when the holder is at the head of the queue, i.e. its last child has
// finished or was dropped. Returns true when the command is over.
bool PlanHolder::run(void* current,void* actor) {
    try {
        Own own;
        auto queueChild=[&](void* job) { queueOriginal(actor,job,current,false); };
        auto log=[&](const std::string& text) {
            ModLog::write("SecondNeighbor",("script plan "+PathXml::utf8(name)+": "+text+"\r\n").c_str());
        };
        if(cancelled)return true;
        if(kind==4)return false;                 // puppet hold: wait here until released
        if(phase==0) {
            // Sitting or lying on something else: get up first, as the routine does.
            void* used=field<void*>(actor,0x30);
            if(!leftSeat&&used&&!self&&pathString(used)!=object) { leftSeat=true;if(pathLeave(current,actor))return false; }
            phase=self?2:1;
            if(first) {
                if(self) { useChild=first;retain(useChild); }
                queueChild(first);release(first);first=nullptr;return false;
            }
        }
        if(phase==1) {
            Ref target;
            bool arrived=false;
            if(kind==1) {
                const LONG dx=field<LONG>(actor,0x28)-point.x;
                arrived=field<void*>(actor,0x1c)==room&&dx>=-20&&dx<=20;
            } else {
                pathLookup(target,current,object);
                if(!pathLive(current,target.value)) { log("target "+PathXml::utf8(object)+" is gone");return true; }
                arrived=pathAtObject(actor,target.value);
            }
            if(arrived) {
                if(kind!=3) { ok=true;phase=3;return true; }
                Ref act,use;programName(act,action);
                if(!act.value||!pathHasAction(target.value,actor,act.value)) { log("no action "+PathXml::utf8(action));return true; }
                native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&use.value,field<void*>(target.value,4),act.value,false,false);
                if(!use.value)return true;
                phase=2;useChild=use.value;retain(useChild);
                queueChild(useChild);return false;
            }
            if(!field<void*>(actor,0x1c))return false;          // in a doorway: wait for the room
            if(retries>=3) { log("did not arrive after 3 attempts");return true; }
            ++retries;
            Ref again;
            if(kind==1)native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&again.value,field<void*>(room,4),&point);
            else native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&again.value,field<void*>(target.value,4),true);
            if(!again.value)return true;
            log("way to "+(kind==1?std::string("the point"):PathXml::utf8(object))+" was interrupted, sent again ("+std::to_string(retries)+"/3)");
            queueChild(again.value);
            return false;
        }
        if(phase==2) { ok=useCompleted;phase=3; }
        return true;
    } catch(const std::bad_alloc&) { return true; }
}
// The actor can be taken over now: in a room, and no protected door or use job running.
static bool takeOver(void* actor) {
    if(!field<void*>(actor,0x1c))return false;
    if(!native<bool(__thiscall*)(void*,void*,unsigned)>(0x42fa30)(actor,world,2))return false;
    Own own;void* child=pathPendingChild(world,actor);
    interruptOriginal(actor,world,nullptr,2);          // keeps the routine carrier (priority 1)
    pathInterrupted(world,actor,child);                // the routine will retry its step later
    cleanClaim(world,actor);
    return true;
}
// One step of a script plan: the previous job has left the actor's queue.
static void advance(void* actor) {
    for(size_t i=0;i<plans.size();++i) {
        if(plans[i].actor!=actor)continue;
        Plan& plan=plans[i];
        if(plan.held) {
            auto* holder=static_cast<PlanHolder*>(plan.child);
            if(plan.phase==0) {
                if(!takeOver(actor))return;
                plan.phase=1;
                Own own;queueOriginal(actor,holder,world,false);
                return;
            }
            if(queued(actor,holder))return;
            field<unsigned>(actor,0x38)=0;                  // walk again, not run
            finish(i,holder->ok);
            return;
        }
        if(plan.phase==0) {
            // An actor passing through a door has no room. The game's route
            // search reads the room without a check (crash at 44C061 on
            // 2026-11-14), so the job is held back until the actor is in one.
            if(!field<void*>(actor,0x1c))return;
            plan.phase=1;plan.stillKnown=false;
            Own own;queueOriginal(actor,plan.child,world,false);
            return;
        }
        if(plan.child&&queued(actor,plan.child)) { plan.stillKnown=false;return; }
        const unsigned clock=field<unsigned>(world,GameBuild::world(0x58));
        void* nowRoom=field<void*>(actor,0x1c);
        const LONG nowX=field<LONG>(actor,0x28),nowY=field<LONG>(actor,0x2c);
        if(!nowRoom||!plan.stillKnown||nowRoom!=plan.lastRoom||nowX!=plan.lastX||nowY!=plan.lastY) {
            plan.stillKnown=nowRoom!=nullptr;plan.stillSince=clock;
            plan.lastRoom=nowRoom;plan.lastX=nowX;plan.lastY=nowY;
        }
        const unsigned still=plan.stillKnown?clock-plan.stillSince:0;
        if(plan.phase==2) { if(still>=12)finish(i,plan.useCompleted);return; }
        Ref object;
        bool arrived;
        // The game snaps a walk target to the floor line, so only x is compared, with some slack.
        if(plan.kind==1) {
            const LONG dx=field<LONG>(actor,0x28)-plan.point.x;
            arrived=field<void*>(actor,0x1c)==plan.room&&dx>=-20&&dx<=20;
        }
        else {
            pathLookup(object,world,plan.object);
            if(!pathLive(world,object.value)) { finish(i,false);return; }
            arrived=pathAtObject(actor,object.value);
        }
        if(!arrived) { if(still>=36)finish(i,false);return; }
        if(plan.kind!=3) { finish(i,true);return; }
        Ref action,use;
        programName(action,plan.action);
        if(!action.value||!pathHasAction(object.value,actor,action.value)) { finish(i,false);return; }
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&use.value,field<void*>(object.value,4),action.value,false,false);
        if(!use.value) { finish(i,false);return; }
        release(plan.child);plan.child=use.value;retain(plan.child);plan.phase=2;plan.useCompleted=false;plan.stillKnown=false;
        Own own;queueOriginal(actor,use.value,world,false);
        return;
    }
}
// Keeps the Hold of a puppet that walks a routine in front of its carrier. Not while a
// command of the script runs (the command's holder must be first; the Hold goes back
// after it) and not during the caught scene.
static void holdPuppet(void* actor,const std::wstring& name) {
    for(auto& p:puppets) {
        if(p.name!=name)continue;
        if(neighborIndex(field<void*>(actor,4))<0)return;
        for(const auto& plan:plans)if(plan.actor==actor)return;
        if(p.hold&&queued(actor,p.hold))return;
        if(field<unsigned>(world,GameBuild::world(0x84))==3)return;
        if(!takeOver(actor))return;
        auto* hold=new PlanHolder();hold->kind=4;
        // The click handler (0x4454a0, priority 1) is refused by any fixed priority-1 job such as the
        // stock routine carrier, unless a job of lower priority stands in front of it: a controlled
        // actor's hold has priority 0, so the player's orders pass and run ahead of it.
        if(p.player)hold->priority=0;
        Own own;queueOriginal(actor,hold,world,false);
        if(p.hold)release(p.hold);
        p.hold=hold;
        if(!queued(actor,hold)) { release(p.hold);p.hold=nullptr; }
        return;
    }
}
// While an actor is controlled: put the control back if the game moved the player name
// (ChangeActorMsg, a cutscene), and log why a click may be refused, so a stuck control can be
// diagnosed from the log. 0x42fa30 is the check the click handler makes (priority 1).
static void maintainControl(void* actor,const std::wstring& name) {
    void** slot=playerSlot();
    if(!slot||!playerChanged||name!=controlledName)return;
    const std::wstring now=*slot?pathString(*slot):std::wstring();
    if(now!=controlledName) {
        ModLog::write("SecondNeighbor",("control: the game set the player to '"+PathXml::utf8(now)+"', putting '"+PathXml::utf8(controlledName)+"' back\r\n").c_str());
        const std::wstring again=controlledName;
        setPlayer(again);
    }
    static unsigned lastClock;static int lastOk=-1;static void* lastWorld;
    const unsigned clock=field<unsigned>(world,GameBuild::world(0x58));
    const int ok=native<bool(__thiscall*)(void*,void*,unsigned)>(0x42fa30)(actor,world,1)?1:0;
    if(lastWorld==world&&ok==lastOk&&clock-lastClock<240)return;
    lastWorld=world;lastOk=ok;lastClock=clock;
    std::string line="control: "+PathXml::utf8(name)+" takes a click: "+(ok?"yes":"NO")+"; queue:";
    void* head=field<void*>(field<void*>(actor,0x18),8);
    const uintptr_t base=reinterpret_cast<uintptr_t>(image);
    int guard=0;
    for(void* n=field<void*>(head,0);n!=head&&guard<12;n=field<void*>(n,0),++guard) {
        void* job=field<void*>(n,8);
        const uintptr_t run=reinterpret_cast<uintptr_t>(method<void*>(job,8));
        char one[96];
        sprintf_s(one," %06X(p%u,%s)",static_cast<unsigned>(run>=base?run-base+0x400000:0),field<unsigned>(job,8),field<BYTE>(job,4)?"int":"FIXED");
        line+=one;
    }
    ModLog::write("SecondNeighbor",(line+"\r\n").c_str());
}
// After the game's own update of an actor.
static void actorUpdated(void* current,void* actor) {
    if(!ScriptBridge::emitEvent||!current||!actor)return;
    try {
        Live live(current);
        Seen* entry=nullptr;
        for(auto& s:seen)if(s.actor==actor)entry=&s;
        const std::wstring name=pathString(field<void*>(actor,4));
        if(name.empty())return;
        void* room=field<void*>(actor,0x1c);
        const std::wstring used=pathString(field<void*>(actor,0x30));
        if(!entry) {
            seen.emplace_back();entry=&seen.back();
            entry->actor=actor;entry->room=room;entry->used=used;
        } else {
            if(room&&entry->room!=room) {       // no room while passing through a door
                entry->room=room;
                ScriptBridge::emitEvent("actor_room",name.c_str(),pathString(field<void*>(room,4)).c_str(),0);
            }
            if(entry->used!=used) {
                const std::wstring before=entry->used;
                for(auto& s:seen)if(s.actor==actor)s.used=used;      // 'entry' may have moved during the event above
                if(!before.empty())ScriptBridge::emitEvent("actor_leave",name.c_str(),before.c_str(),0);
                if(!used.empty())ScriptBridge::emitEvent("actor_use",name.c_str(),used.c_str(),0);
            }
        }
        advance(actor);
        holdPuppet(actor,name);
        maintainControl(actor,name);
    } catch(const std::bad_alloc&) {}
}
static void announce() {
    if(announced||seen.empty())return;
    announced=true;
    std::string line="Script actors seen in this level:";
    for(const auto& s:seen)line+=" "+PathXml::utf8(pathString(field<void*>(s.actor,4)));
    ModLog::write("SecondNeighbor",(line+"\r\n").c_str());
}
// Every refusal of an order or a reaction is written to the log (the same one at most every
// 48 clock steps, about 4 seconds), so "the neighbor did not react" can be traced to its cause.
static void logVeto(const char* why,const std::wstring& name,const std::wstring& what,const std::wstring& from,unsigned clock) {
    struct Seen { std::string key;unsigned clock; };
    static std::vector<Seen> seenVetoes;
    const std::string line=std::string(why)+": "+PathXml::utf8(name)+" / "+PathXml::utf8(what)+(from.empty()?std::string():" from "+PathXml::utf8(from));
    for(auto& s:seenVetoes)if(s.key==line) {
        if(clock-s.clock<48)return;
        s.clock=clock;
        ModLog::write("SecondNeighbor",(line+" (clock "+std::to_string(clock)+")\r\n").c_str());
        return;
    }
    if(seenVetoes.size()>=64)seenVetoes.erase(seenVetoes.begin());
    seenVetoes.push_back(Seen{line,clock});
    ModLog::write("SecondNeighbor",(line+" (clock "+std::to_string(clock)+")\r\n").c_str());
}
// True = the job must not be queued. Asked for every job the game queues.
static bool queueVeto(void* current,void* actor,void* job,bool immediate) {
    if(ownDepth||!ScriptBridge::emitEvent||!current||!actor||!job)return false;
    try {
        Live live(current);
        const std::wstring name=pathString(field<void*>(actor,4));
        if(name.empty())return false;
        // A locked actor takes no orders from outside (the player, other actors),
        // but its own running jobs may still queue their next steps.
        const uintptr_t run=reinterpret_cast<uintptr_t>(method<void*>(job,8)),base=reinterpret_cast<uintptr_t>(image);
        wchar_t code[16]{};
        swprintf_s(code,L"%06X",static_cast<unsigned>(run>=base?run-base+0x400000:0));       // address in this build's game.exe
        if(isLocked(name)) {
            if(actor==updating)return false;
            logVeto("locked actor refused an outside order",name,code,L"",field<unsigned>(current,GameBuild::world(0x58)));
            ScriptBridge::emitEvent("actor_blocked",name.c_str(),code,immediate?1.0:0.0);
            return true;
        }
        return ScriptBridge::emitEvent("actor_job",name.c_str(),code,immediate?1.0:0.0)!=0;
    } catch(const std::bad_alloc&) { return false; }
}
static bool interruptVeto(void* current,void* actor) {
    if(ownDepth||actor==updating||!ScriptBridge::emitEvent||!current||!actor||world!=current||locked.empty())return false;
    try {
        const std::wstring name=pathString(field<void*>(actor,4));
        if(!isLocked(name))return false;
        logVeto("locked actor refused an interrupt",name,L"interrupt",L"",field<unsigned>(current,GameBuild::world(0x58)));
        Live live(current);
        ScriptBridge::emitEvent("actor_blocked",name.c_str(),L"interrupt",0);
        return true;
    } catch(const std::bad_alloc&) { return false; }
}
// An actor is about to perform an action on an object (a Use job starts).
// Asked once per job: a waiting job is run again every frame. The game reuses
// freed job addresses (sit/sit_remo alternate at one address), so the memory
// is cleared when a job is queued and when it finishes.
static void* askedJob;static void* askedWorld;
static void forgetAsked(void* job) { if(askedJob==job)askedJob=nullptr; }
static bool actionVeto(void* current,void* actor,void* job) {
    if(!ScriptBridge::emitEvent3||!current||!actor||!job||(askedJob==job&&askedWorld==current))return false;
    try {
        askedJob=job;askedWorld=current;
        std::wstring target,action;
        interactionTargets(job,[&](void* name,void* act) { target=pathString(name);action=pathString(act);return true; });
        const std::wstring name=pathString(field<void*>(actor,4));
        if(name.empty()||action.empty())return false;
        if(target.empty())target=name;                    // an action on the actor itself
        Live live(current);
        return ScriptBridge::emitEvent3("actor_action",name.c_str(),target.c_str(),action.c_str(),0)!=0;
    } catch(const std::bad_alloc&) { return false; }
}
// A Use job has finished (its run returned true). Interrupted or refused jobs never get here.
static void actionDone(void* current,void* actor,void* job) {
    forgetAsked(job);
    if(!ScriptBridge::emitEvent3||!current||!actor||!job)return;
    try {
        std::wstring target,action;
        interactionTargets(job,[&](void* name,void* act) { target=pathString(name);action=pathString(act);return true; });
        const std::wstring name=pathString(field<void*>(actor,4));
        if(name.empty()||action.empty())return;
        if(target.empty())target=name;
        Live live(current);
        ScriptBridge::emitEvent3("action_done",name.c_str(),target.c_str(),action.c_str(),0);
    } catch(const std::bad_alloc&) {}
}
// A behavior trigger reaches an actor (for example the neighbor noticing a prank).
static bool triggerVeto(void* current,void* actor,void* behavior,void* source) {
    if(ownDepth||!ScriptBridge::emitEvent3||!current||!actor||!behavior)return false;
    try {
        const std::wstring name=pathString(field<void*>(actor,4));
        if(name.empty())return false;
        const unsigned now=field<unsigned>(current,GameBuild::world(0x58));
        if(isPuppet(name)) {                           // a puppet does not react on its own
            logVeto("puppet ignored a trigger",name,pathString(behavior),pathString(source),now);
            return true;
        }
        // Some triggers are offered every frame for as long as their cause
        // lasts (seen in game: "anger" and "investigate", about 500 times a
        // level). The same trigger from the same source is reported once a
        // second; in between the last answer is reused.
        struct Recent { void* world;void* actor;std::wstring behavior,source;unsigned clock;bool refused; };
        static std::vector<Recent> recent;
        const std::wstring what=pathString(behavior),from=pathString(source);
        const unsigned clock=field<unsigned>(current,GameBuild::world(0x58));
        if(!recent.empty()&&recent[0].world!=current)recent.clear();
        Recent* entry=nullptr;
        for(auto& r:recent)if(r.actor==actor&&r.behavior==what&&r.source==from)entry=&r;
        if(entry&&clock-entry->clock<12)return entry->refused;
        Live live(current);
        const bool refused=ScriptBridge::emitEvent3("actor_trigger",name.c_str(),what.c_str(),from.c_str(),0)!=0;
        logVeto(refused?"a script refused a trigger":"trigger reached the actor",name,what,from,clock);
        entry=nullptr;
        for(auto& r:recent)if(r.actor==actor&&r.behavior==what&&r.source==from)entry=&r;
        if(!entry) { if(recent.size()>=64)recent.erase(recent.begin());recent.push_back(Recent{current,actor,what,from,clock,refused}); }
        else { entry->clock=clock;entry->refused=refused; }
        return refused;
    } catch(const std::bad_alloc&) { return false; }
}
static void setPlan(void* actor,const std::wstring& name,int kind,void* child,const std::wstring& object,const std::wstring& action,
    void* room=nullptr,POINT point={}) {
    for(size_t i=plans.size();i--;)if(plans[i].actor==actor) {
        if(plans[i].held)static_cast<PlanHolder*>(plans[i].child)->cancelled=true;
        release(plans[i].child);plans.erase(plans.begin()+i);
    }
    Plan plan;plan.room=room;plan.point=point;
    const bool inRoom=field<void*>(actor,0x1c)!=nullptr;plan.actor=actor;plan.name=name;plan.kind=kind;plan.object=object;plan.action=action;plan.phase=inRoom?1:0;plan.child=child;
    if(neighborIndex(field<void*>(actor,4))>=0) {
        // Neighbors walk a routine: hold it, run the command, let it resume.
        auto* holder=new PlanHolder();
        holder->kind=kind;holder->self=kind==3&&object==name;holder->first=child;retain(child);
        holder->room=room;holder->point=point;holder->name=name;holder->object=object;holder->action=action;
        plan.child=holder;plan.held=true;plan.phase=0;
        plans.push_back(plan);
        advance(actor);               // takes over now when it can, otherwise on a later update
        return;
    }
    retain(child);
    plans.push_back(plan);
    if(!inRoom)return;            // queued by advance() once the actor is in a room
    Own own;queueOriginal(actor,child,world,false);
}
static int answer(const std::wstring& value,wchar_t* out,unsigned capacity) {
    if(!out||value.size()+1>capacity)return 0;
    wmemcpy(out,value.c_str(),value.size()+1);
    return 2;
}
// Results: -1 not inside level code, -2 unknown actor, 0 no, 1 yes, 2 text, 3 number.
static int command(const char* what,const wchar_t* a,const wchar_t* b,const wchar_t* c,double x,double y,int flag,double* number,wchar_t* out,unsigned capacity) {
    if(noWorldDepth||!liveDepth||!world||!what||!a||!*a)return -1;
    const std::string name=what;
    const std::wstring first=a,second=b?b:L"",third=c?c:L"";
    announce();
    if(name=="object_exists") { Ref object;pathLookup(object,world,first);return pathLive(world,object.value)?1:0; }
    // The level's music: world vt+0x20 setMusic(String key, bool override) (78 0x417d50 [84
    // 0x436b20]) then vt+0x24 posts it now. The world re-posts its key every 12 ticks, so the
    // override key is what keeps a script's music playing; "*" = back to the game's music.
    if(name=="world_music") {
        Ref key;if(first!=L"*")programName(key,first);
        if(first!=L"*"&&!key.value)return 0;
        method<void(__thiscall*)(void*,void*,bool)>(world,0x20)(world,key.value,true);
        method<void(__thiscall*)(void*)>(world,0x24)(world);
        return 1;
    }
    // Objects during play. Position and room are the same fields as an actor's
    // (+0x28/+0x2c, room +0x1c; the approach point 0x430030 reads them too).
    // Placing, removing, replacing and object states use the game's own effects,
    // the ones neighbor_path.json uses (functor: three slots, run(world, actor) at +8),
    // run right here on behalf of Woody (or any actor of the level).
    // Live action records (what objects.xml loaded): the object's std::map at +0x4c,
    // header node at map+4 (its +4 = root; leaves point back at the header). Node:
    // +0x0c key, +0x10 name, +0x14 actor, +0x18 actoranim, +0x1c actornextanim,
    // +0x20 objanim, +0x24 objnextanim, +0x28 behavior, +0x2c behavioractor (strings),
    // +0x30 always (byte), +0x34 time, +0x38 noise. Found with the native fixture by
    // loading an action with a different value in every attribute. The Use job reads
    // the record when it starts, so a change applies from the next time the action runs.
    if(name=="action_get"||name=="action_set") {
        // action_get: c = actor ("" = the first actor with that action).
        // action_set: c = "actor\nfield\nvalue" (three texts are all the host passes).
        std::wstring actorName=third,key,value;
        if(name=="action_set") {
            const size_t a1=third.find(L'\n'),a2=a1==std::wstring::npos?a1:third.find(L'\n',a1+1);
            if(a2==std::wstring::npos)return 0;
            actorName=third.substr(0,a1);key=third.substr(a1+1,a2-a1-1);value=third.substr(a2+1);
        }
        Ref object;pathLookup(object,world,first);
        if(!object.value)return 0;
        void* head=field<void*>(static_cast<BYTE*>(object.value)+0x4c,4);
        if(!head)return 0;
        void* found=nullptr;
        std::vector<void*> todo{field<void*>(head,4)};
        for(unsigned guard=0;!todo.empty()&&guard<4096&&!found;++guard) {
            void* node=todo.back();todo.pop_back();
            if(!node||node==head)continue;
            if(pathString(field<void*>(node,0x10))==second&&(actorName.empty()||pathString(field<void*>(node,0x14))==actorName))found=node;
            todo.push_back(field<void*>(node,0));todo.push_back(field<void*>(node,8));
        }
        if(!found)return 0;
        static const struct { const wchar_t* key; unsigned offset; } texts[]={
            {L"actoranim",0x18},{L"actornextanim",0x1c},{L"objanim",0x20},{L"objnextanim",0x24},{L"behavior",0x28},{L"behavioractor",0x2c}};
        if(name=="action_get") {
            std::wstring out2=L"actor="+pathString(field<void*>(found,0x14))+L"\n";
            for(const auto& t:texts)out2+=std::wstring(t.key)+L"="+pathString(field<void*>(found,t.offset))+L"\n";
            out2+=L"always="+std::wstring(field<BYTE>(found,0x30)?L"1":L"0")+L"\n";
            out2+=L"time="+std::to_wstring(field<LONG>(found,0x34))+L"\nnoise="+std::to_wstring(field<LONG>(found,0x38))+L"\n";
            return answer(out2,out,capacity);
        }
        for(const auto& t:texts)if(key==t.key) {
            if(value.size()>64)return 0;
            Ref fresh;
            if(!value.empty()) { programName(fresh,value);if(!fresh.value)return 0; }
            void*& slotRef=field<void*>(found,t.offset);
            void* old=slotRef;slotRef=fresh.value;fresh.value=nullptr;     // the record owns the new string
            release(old);
            return 1;
        }
        if(key==L"time"||key==L"noise"||key==L"always") {
            if(value.empty()||value.size()>7)return 0;
            long n=0;size_t i=value[0]==L'-'?1:0;
            if(i==value.size())return 0;
            for(;i<value.size();++i) { if(value[i]<L'0'||value[i]>L'9')return 0; n=n*10+(value[i]-L'0'); }
            if(value[0]==L'-')n=-n;
            if(key==L"always")field<BYTE>(found,0x30)=n?1:0;
            else field<LONG>(found,key==L"time"?0x34:0x38)=n;
            return 1;
        }
        return 0;
    }
    // The approach point of an object for an actor, in room coordinates (it includes the shift).
    if(name=="object_hx"||name=="object_hy") {
        Ref object,who;pathLookup(object,world,first);
        if(!pathLive(world,object.value)||!number)return 0;
        programName(who,second);
        if(!who.value)return 0;
        POINT point{};native<POINT*(__thiscall*)(void*,POINT*,void*)>(0x430030)(object.value,&point,who.value);
        *number=name=="object_hx"?point.x:point.y;return 3;
    }
    // objects.xml flags live in one word at object+0x14 (Loader's bits); other bits are the
    // engine's own (0x20 = on the level, 0x04 = hidden actor ...) and stay untouched.
    if(name=="object_flag"||name=="object_flag_set") {
        static const std::pair<const wchar_t*,unsigned> bits[]={{L"container",0x10},{L"hideout",0x40},{L"singleuse",0x80},
            {L"neighbor_hideout",0x100},{L"doorup",0x200},{L"doordown",0x400},{L"doorleft",0x800},{L"doorright",0x1000}};
        unsigned bit=0;for(const auto& entry:bits)if(second==entry.first)bit=entry.second;
        Ref object;pathLookup(object,world,first);
        if(!bit||!object.value)return name=="object_flag"?-1:0;
        if(name=="object_flag")return (field<unsigned>(object.value,0x14)&bit)?1:0;
        native<void(__thiscall*)(void*,unsigned,bool)>(0x426b70)(object.value,bit,flag!=0);
        return 1;
    }
    // Approach point of an object for an actor: map at object+0x40 of offsets from the
    // object's position; setter 78 0x431b40 [84 0x4475b0] inserts or updates. x/y are
    // room coordinates like object.hotspot returns; flag also sets "<actor>_out" (leave).
    if(name=="object_hotspot_set") {
        Ref object;pathLookup(object,world,first);
        if(!pathLive(world,object.value)||second.empty())return 0;
        POINT offset{static_cast<LONG>(x)-field<LONG>(object.value,0x28),static_cast<LONG>(y)-field<LONG>(object.value,0x2c)};
        Ref who;programName(who,second);
        if(!who.value)return 0;
        native<void(__thiscall*)(void*,void*,const POINT*)>(0x431b40)(object.value,who.value,&offset);
        if(flag) {
            Ref leave;programName(leave,second+L"_out");
            if(leave.value)native<void(__thiscall*)(void*,void*,const POINT*)>(0x431b40)(object.value,leave.value,&offset);
        }
        return 1;
    }
    if(name=="object_anim") {
        Ref object;pathLookup(object,world,first);
        if(!pathLive(world,object.value)||second.empty())return 0;
        return playAnimation(object.value,second)?1:0;
    }
    if(name=="object_room"||name=="object_x"||name=="object_y"||name=="object_move") {
        Ref object;pathLookup(object,world,first);
        if(!pathLive(world,object.value))return 0;
        if(name=="object_room")return answer(pathString(field<void*>(field<void*>(object.value,0x1c),4)),out,capacity);
        if(name=="object_move") {
            const POINT point{static_cast<LONG>(x),static_cast<LONG>(y)};
            if(GameBuild::b84) {
                if(!field<void*>(world,8))return 0;
                // Build 84 Move (thiscall World, object, point) updates both
                // positions and the native layer 3/4 when an eligible actor crosses path1.y.
                native<void(__thiscall*)(void*,void*,const POINT*)>(0x437550)(world,object.value,&point);
            } else {
                field<LONG>(object.value,0x28)=point.x;field<LONG>(object.value,0x2c)=point.y;
                postPosition(first,point.x,point.y);
            }
            return 1;
        }
        if(!number)return 0;
        *number=field<LONG>(object.value,name=="object_x"?0x28:0x2c);return 3;
    }
    if(name=="object_place"||name=="object_remove"||name=="object_replace"||name=="object_state") {
        Ref object;pathLookup(object,world,first);
        if(!object.value)return 0;
        void* doer=nullptr;
        { Ref woody;pathLookup(woody,world,L"woody");if(woody.value&&tracked(woody.value))doer=woody.value; }
        if(!doer)for(const auto& s:seen)if(s.actor) { doer=s.actor;break; }
        if(!doer)return 0;
        Ref target,other,functor;programName(target,first);
        if(name=="object_remove") {
            if(!pathLive(world,object.value))return 0;
            native<void**(__thiscall*)(void**,void**)>(0x43be40)(&functor.value,&target.value);
        } else if(name=="object_place") {
            Ref room;pathLookup(room,world,second,true);
            if(!room.value)return 0;
            programName(other,second);
            native<void**(__thiscall*)(void**,void**,void**)>(0x43bed0)(&functor.value,&target.value,&other.value);
            if(functor.value)field<unsigned>(functor.value,0xc)=flag?1u:0u;
        } else if(name=="object_replace") {
            Ref to;pathLookup(to,world,second);
            if(!pathLive(world,object.value)||!to.value)return 0;
            programName(other,second);
            native<void**(__thiscall*)(void**,void**,void**)>(0x43bda0)(&functor.value,&target.value,&other.value);
            if(functor.value)field<unsigned>(functor.value,0xc)=1;
        } else {
            programName(other,second);
            if(!other.value)return 0;
            native<void**(__thiscall*)(void**,void**,void**)>(0x441750)(&functor.value,&target.value,&other.value);
        }
        if(!functor.value)return 0;
        Own own;
        method<void(__thiscall*)(void*,void*,void*)>(functor.value,8)(functor.value,world,doer);
        return 1;
    }
    if(name=="actor_lock") {
        for(size_t i=locked.size();i--;)if(locked[i]==first)locked.erase(locked.begin()+i);
        if(flag)locked.push_back(first);
        return 1;
    }
    // The registry: every actor the game updated in this level run (Woody, neighbors, ...).
    if(name=="actor_list") {
        std::wstring names;
        for(const auto& s:seen) {
            const std::wstring each=pathString(field<void*>(s.actor,4));
            if(!each.empty())names+=each+L"\n";
        }
        return answer(names,out,capacity);
    }
    if(name=="score_get"||name=="score_add"||name=="score_set"||name=="goal_get"||name=="goal_set"||name=="level_win"||name=="level_lose") {
        if(!GameBuild::b84)return -3;
        int* score=reinterpret_cast<int*>(static_cast<BYTE*>(world)+0x60);
        if(name=="score_get") { if(!number)return 0;*number=*score;return 3; }
        if(name=="goal_get") { if(!number)return 0;*number=goalOverride>=0?goalOverride:100;return 3; }
        if(name=="goal_set") { goalOverride=x<0?-1:x>100?100:static_cast<int>(x);return 1; }
        if(name=="level_win"||name=="level_lose") {
            if(field<unsigned>(world,GameBuild::world(0x84))>=3)return 0;
            clearOutcomeRequests();
            if(name=="level_win")winRequested=true;else loseRequested=true;
            return 1;
        }
        const int target=name=="score_set"?static_cast<int>(x<0?0:x>100?100:x)-*score:static_cast<int>(x);
        if(target) {
            Own own;
            reinterpret_cast<void(__thiscall*)(void*,int,int,int)>(image+(0x438070-0x400000))(world,target,0,0);   // a Build 84 address, not a 78 one: no GameBuild::va
        }
        *(static_cast<BYTE*>(world)+0x8a)=1;
        if(number)*number=*score;
        return 1;
    }
    if(name=="level_catch") {                              // the neighbor gets Woody: ends the level as a loss
        if(!GameBuild::b84)return -3;
        if(field<unsigned>(world,GameBuild::world(0x84))>=3)return 0;
        clearOutcomeRequests();catchRequested=true;return 1;
    }
    if(name=="actor_controlled") {
        void** slot=playerSlot();
        return slot&&*slot?answer(pathString(*slot),out,capacity):answer(L"",out,capacity);
    }
    Ref found;pathLookup(found,world,first);
    void* actor=found.value;
    if(!actor||!tracked(actor))return -2;
    if(name=="actor_control") {
        if(!playerSlot())return -3;                       // Build 78: not mapped
        void** slot=playerSlot();
        const std::wstring before=*slot?pathString(*slot):std::wstring();
        // The actor that was controlled goes back to its own life.
        for(size_t i=puppets.size();i--;)if(puppets[i].player&&puppets[i].name!=first) {
            if(puppets[i].hold) { puppets[i].hold->cancelled=true;release(puppets[i].hold); }
            puppets.erase(puppets.begin()+i);
        }
        for(size_t i=puppets.size();i--;)if(puppets[i].name==first) {
            if(puppets[i].hold) { puppets[i].hold->cancelled=true;release(puppets[i].hold); }
            puppets.erase(puppets.begin()+i);
        }
        for(size_t i=locked.size();i--;)if(locked[i]==first)locked.erase(locked.begin()+i);   // clicks must get through
        if(!setPlayer(first))return 0;
        if(first!=L"woody") {
            puppets.push_back(Puppet{first,nullptr,true});
            holdPuppet(actor,first);
        }
        // The game's focus message only knows woody and neighbor; other actors keep the view.
        if(flag&&(first==L"woody"||first==L"neighbor")&&before!=first) {
            void* view=nullptr;Ref focus;
            if(first==L"neighbor") { programName(focus,first);view=focus.value; }
            method<void(__thiscall*)(void*,void*,bool)>(world,0x40)(world,view,false);
        }
        return 1;
    }
    if(name=="actor_puppet") {
        for(size_t i=puppets.size();i--;)if(puppets[i].name==first) {
            if(puppets[i].hold) { puppets[i].hold->cancelled=true;release(puppets[i].hold); }
            puppets.erase(puppets.begin()+i);
        }
        for(size_t i=locked.size();i--;)if(locked[i]==first)locked.erase(locked.begin()+i);
        if(flag) {
            locked.push_back(first);puppets.push_back(Puppet{first,nullptr});
            holdPuppet(actor,first);
        }
        return 1;
    }
    // Every actor object carries its own item counts (the game's inventory owner): read with
    // the 0x4305b0 query NeighborPath already uses, change with the "inventory" step's 0x418cd0.
    if(name=="actor_item") {
        if(!number)return 0;
        Ref item;programName(item,second);
        if(!item.value)return 0;
        *number=static_cast<double>(native<unsigned(__thiscall*)(void*,void*)>(0x4305b0)(actor,item.value));
        return 3;
    }
    if(name=="actor_give") {
        Ref item;programName(item,second);
        if(!item.value)return 0;
        Own own;
        native<void(__thiscall*)(void*,void*,void*,LONG)>(0x418cd0)(world,actor,item.value,static_cast<LONG>(x));
        return 1;
    }
    if(name=="actor_puppeted")return isPuppet(first)?1:0;
    if(name=="actor_locked") { for(const auto& l:locked)if(l==first)return 1; return 0; }
    if(name=="actor_path")return neighborIndex(field<void*>(actor,4))>=0?1:0;     // walks a neighbor_path routine
    if(name=="actor_room") { void* room=field<void*>(actor,0x1c);return answer(room?pathString(field<void*>(room,4)):L"",out,capacity); }
    if(name=="actor_x"||name=="actor_y") { if(!number)return 0;*number=field<LONG>(actor,name=="actor_x"?0x28:0x2c);return 3; }
    if(name=="actor_using")return answer(pathString(field<void*>(actor,0x30)),out,capacity);
    if(name=="actor_anim") {
        Ref animation;native<void**(__thiscall*)(void*,void**)>(0x42f590)(actor,&animation.value);
        return answer(pathString(animation.value),out,capacity);
    }
    if(name=="actor_busy") {
        for(const auto& plan:plans)if(plan.actor==actor)return 1;
        void* sentinel=field<void*>(field<void*>(actor,0x18),8);
        return field<void*>(sentinel,0)!=sentinel?1:0;
    }
    if(name=="actor_walk") {
        Ref room,move;pathLookup(room,world,second,true);
        if(!room.value)return 0;
        const POINT point{static_cast<LONG>(x),static_cast<LONG>(y)};
        native<void**(__cdecl*)(void**,void*,const POINT*)>(0x46c9c0)(&move.value,field<void*>(room.value,4),&point);
        if(!move.value)return 0;
        field<unsigned>(actor,0x38)=flag?2u:0u;
        setPlan(actor,first,1,move.value,L"",L"",room.value,point);
        return 1;
    }
    if(name=="actor_use"&&second==first) {
        // An action on the actor itself (shout, fear...): no approach, the Use
        // job is aimed at the actor's own name, as the game does.
        if(!field<void*>(actor,0x1c))return 0;
        Ref action,use;programName(action,third);
        if(!action.value||!pathHasAction(actor,actor,action.value))return 0;
        native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(&use.value,field<void*>(actor,4),action.value,false,false);
        if(!use.value)return 0;
        setPlan(actor,first,3,use.value,second,third);
        if(!plans.empty()&&plans.back().actor==actor&&!plans.back().held)plans.back().phase=2;
        return 1;
    }
    if(name=="actor_go"||name=="actor_use") {
        Ref object,approach;pathLookup(object,world,second);
        if(!pathLive(world,object.value))return 0;
        if(name=="actor_use") {
            Ref action;programName(action,third);
            if(!action.value||!pathHasAction(object.value,actor,action.value))return 0;
        }
        native<void**(__cdecl*)(void**,void*,bool)>(0x434cc0)(&approach.value,field<void*>(object.value,4),true);
        if(!approach.value)return 0;
        field<unsigned>(actor,0x38)=flag?2u:0u;
        setPlan(actor,first,name=="actor_go"?2:3,approach.value,second,third);
        return 1;
    }
    // Between rooms the actor is mid-transition: nothing is queued or cut short there.
    if((name=="actor_leave"||name=="actor_stop"||name=="actor_play")&&!field<void*>(actor,0x1c))return 0;
    if(name=="actor_leave") { Own own;return pathLeave(world,actor)?1:0; }
    if(name=="actor_stop") {
        int stopped=0;
        for(size_t i=plans.size();i--;)if(plans[i].actor==actor) {
            if(plans[i].held)static_cast<PlanHolder*>(plans[i].child)->cancelled=true;
            stopped=plans[i].kind;
            release(plans[i].child);plans.erase(plans.begin()+i);
        }
        // Finish the native interruption before telling Lua. The handler
        // can submit a replacement; the old stop must not drop those jobs.
        {
            Own own;void* child=pathPendingChild(world,actor);
            interruptOriginal(actor,world,nullptr,0);
            pathInterrupted(world,actor,child);
            cleanClaim(world,actor);
        }
        if(stopped)emitFinished(first,stopped,false);
        return 1;
    }
    if(name=="actor_trigger") {
        // Same call the game makes: (actor, world, behavior name, source name, 0x100).
        Ref behavior,source;programName(behavior,second);
        void* room=field<void*>(actor,0x1c);
        if(!third.empty())programName(source,third);
        void* from=source.value?source.value:room?field<void*>(room,4):nullptr;
        if(!behavior.value||!from)return 0;
        Own own;Scope scope(world,actor);
        return triggerOriginal(actor,world,behavior.value,from,0x100)?1:0;
    }
    if(name=="actor_play")return playAnimation(actor,second)?1:0;
    // Walk speed per animation (<speed name=... speed= start= noise=/> inside <actor>): a map at
    // actor+0x64, getter 78 0x42ff50 [84 0x4459c0] fills {speed, start, noise} and leaves it alone
    // when there is no entry; setter 78 0x431ab0 [84 0x447520] inserts or updates.
    if(name=="actor_speed"||name=="actor_speed_set") {
        Ref animation;programName(animation,second);
        if(!animation.value)return 0;
        int values[3]={INT_MIN,INT_MIN,INT_MIN};
        native<void*(__thiscall*)(void*,int*,void*)>(0x42ff50)(actor,values,animation.value);
        const bool known=values[0]!=INT_MIN;
        if(name=="actor_speed") {
            if(!known)return 0;
            wchar_t line[64];swprintf_s(line,L"%d %d %d",values[0],values[1],values[2]);
            return answer(line,out,capacity);
        }
        // third = "speed\nstart\nnoise"; an empty part keeps the current value (0 for a new entry).
        int next[3]={known?values[0]:0,known?values[1]:0,known?values[2]:0};
        size_t at=0;
        for(int i=0;i<3;++i) {
            const size_t end=third.find(L'\n',at);
            const std::wstring part=third.substr(at,end==std::wstring::npos?std::wstring::npos:end-at);
            if(!part.empty()) {
                long n=0;size_t k=part[0]==L'-'?1:0;if(k==part.size())return 0;
                for(;k<part.size();++k) { if(part[k]<L'0'||part[k]>L'9'||n>100000)return 0; n=n*10+(part[k]-L'0'); }
                next[i]=static_cast<int>(part[0]==L'-'?-n:n);
            }
            if(end==std::wstring::npos)break;
            at=end+1;
        }
        if(next[0]<1)return 0;                                  // 0 never arrives, below 0 walks away
        native<void(__thiscall*)(void*,void*,int,int,int)>(0x431ab0)(actor,animation.value,next[0],next[1],next[2]);
        return 1;
    }
    // Movement style (actor+0x38): which animation set walking uses.
    if(name=="actor_style") { if(!number)return 0;*number=field<unsigned>(actor,0x38);return 3; }
    if(name=="actor_style_set") {
        const int style=static_cast<int>(x);
        if(style<0||style>6)return 0;
        static const wchar_t* prefix[7]={L"mg",L"sn",L"mr",L"mrwc",L"mgbowling",L"skate",L"piewalk"};
        // the actor must have speeds for that set, else its step would be garbage
        Ref animation;programName(animation,std::wstring(prefix[style])+(style==4||style==5?L"1":L"0"));
        int values[3]={INT_MIN,INT_MIN,INT_MIN};
        if(animation.value)native<void*(__thiscall*)(void*,int*,void*)>(0x42ff50)(actor,values,animation.value);
        if(values[0]==INT_MIN||values[0]<1)return 0;
        field<unsigned>(actor,0x38)=static_cast<unsigned>(style);
        return 1;
    }
    return 0;
}
}
