#pragma once

using InteractionRun=bool(__thiscall*)(void*,void*,void*);
static InteractionRun enterOriginal,useOriginal,leaveOriginal;
using InteractionEffect=void(__thiscall*)(void*,void*,void*);
using RepairJobs=void(__cdecl*)(void*,void*,void*,void*,void*,bool);
static InteractionEffect replaceOriginal;
static RepairJobs repairOriginal;

struct LeaveContext { void* world=nullptr;void* actor=nullptr;void* target=nullptr; };
static thread_local LeaveContext leaveContext;

// Use jobs keep their target/action list while their native timing child runs.
// Inspect the live queue rather than retaining actors/jobs across level resets.
template<class F> static bool interactionTargets(void* job,F&& visit) {
    void* head=field<void*>(job,0x10);
    if(!head)return false;
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0))
        if(visit(field<void*>(node,8),field<void*>(node,0xc)))return true;
    return false;
}
static bool interactionMatches(void* name,const std::wstring& key) {
    return name&&programSame(pathString(name).c_str(),key.c_str());
}
static void interactionDropMissingUse(void* world,void* actor) {
    void* used=field<void*>(actor,0x30);
    if(!used)return;
    Ref object;lookupOriginal(field<void*>(world,4),&object.value,used);
    if(pathLive(world,object.value))return;
    native<void(__thiscall*)(void*,void*)>(0x42efc0)(actor,nullptr);
    native<void(__thiscall*)(void*,unsigned,bool)>(0x426b70)(actor,4,false);
    resetClaim(field<void*>(actor,4));
    // There is no surviving object on which to play Leave. Restore the actor
    // directly, without calculating an exit hotspot on the removed template.
    Ref idle;programName(idle,L"ms0");
    native<void(__thiscall*)(void*,void*,void*,bool)>(0x418a00)(world,actor,idle.value,false);
}
static bool __fastcall leaveHook(void* job,void*,void* world,void* actor) {
    Scope scope(world,actor);
    void* used=field<void*>(actor,0x30);
    void* target=field<void*>(job,0xc);
    if(used&&!interactionMatches(used,pathString(target)))return true;
    if(used) {
        Ref object;lookupOriginal(field<void*>(world,4),&object.value,target);
        if(!pathLive(world,object.value)) { interactionDropMissingUse(world,actor);return true; }
    }
    // Validate ownership BEFORE native Leave clears usedObject. It queues
    // Use("leave") with immediate=true, starting that child inside this scope.
    struct Restore { LeaveContext previous=leaveContext;~Restore() { leaveContext=previous; } } restore;
    leaveContext=used?LeaveContext{world,actor,target}:LeaveContext{};
    return leaveOriginal(job,world,actor);
}
static bool interactionLeaving(void* world,void* actor,const std::wstring& key) {
    if(interactionMatches(field<void*>(actor,0x30),key))return true;
    return leaveContext.world==world&&leaveContext.actor==actor&&interactionMatches(leaveContext.target,key);
}
static bool interactionClaimMatches(int who,const std::wstring& key) {
    const auto& mine=claims[who];
    if(programSame(mine.owned,key.c_str())||programSame(mine.physical,key.c_str()))return true;
    const auto& state=pathStore.actors[who];
    if(state.caseLease&&pathStore.world==mine.world&&state.actor==mine.actor&&state.job==mine.job)
        for(const auto& lock:state.caseLocks)if(programSame(lock.c_str(),key.c_str()))return true;
    return false;
}
static bool interactionPhysicalBusy(void* world,void* actor,const std::wstring& key) {
    if(key.empty())return false;
    void* head=field<void*>(world,0x30);
    if(head)for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* other=field<void*>(node,8);
        if(!other||other==actor)continue;
        if(interactionMatches(field<void*>(other,0x30),key))return true;
        void* jobs=field<void*>(other,0x18);
        void* queue=jobs?field<void*>(jobs,8):nullptr;
        if(queue)for(void* item=field<void*>(queue,0);item!=queue;item=field<void*>(item,0)) {
            void* job=field<void*>(item,8);
            if(method<void*>(job,8)==native<void*>(0x46e540)&&field<BYTE>(job,0x24)
                &&interactionTargets(job,[&](void* name,void*) { return interactionMatches(name,key); }))return true;
        }
    }
    return false;
}
static bool interactionSceneBusy(void* world,void* actor,const std::wstring& key) {
    int who=neighborIndex(field<void*>(actor,4));
    if(who>=0)cleanClaim(world,actor);
    bool acquiring=who>=0&&interactionClaimMatches(who,key);
    // Acquire dependent objects as one set. An actor already inside B must
    // finish before a different actor can start a scene using A and B.
    if(acquiring) {
        const auto& mine=claims[who];
        if(mine.owned&&interactionPhysicalBusy(world,actor,mine.owned))return true;
        if(mine.physical&&interactionPhysicalBusy(world,actor,mine.physical))return true;
        const auto& state=pathStore.actors[who];
        if(state.caseLease)for(const auto& lock:state.caseLocks)
            if(interactionPhysicalBusy(world,actor,lock))return true;
    }
    // Authored scene locks and aliases still protect dependent multi-object
    // activities, but only after one of their interactions actually starts.
    for(int peer=0;peer<2;++peer) {
        auto& claim=claims[peer];
        if(claim.actor==actor)continue;
        cleanPeer(world,1-peer);
        if(!claim.active)continue;
        if(interactionClaimMatches(peer,key))return true;
        if(!acquiring)continue;
        if(claims[who].owned&&interactionClaimMatches(peer,claims[who].owned))return true;
        const auto& state=pathStore.actors[who];
        if(state.caseLease)for(const auto& lock:state.caseLocks)
            if(interactionClaimMatches(peer,lock))return true;
    }
    return false;
}
static bool interactionBusy(void* world,void* actor,void* target,bool sceneLocks=true) {
    if(!target||named(target,L"")||interactionMatches(target,pathString(field<void*>(actor,4))))return false;
    const std::wstring key=pathString(target);
    if(interactionPhysicalBusy(world,actor,key))return true;
    // An existing occupant can finish its own action and Leave even if a
    // restored/authored scene also requests somebody else's occupied object.
    // Continuing that action does not acquire the conflicting scene lock set.
    if(!sceneLocks||interactionMatches(field<void*>(actor,0x30),key))return false;
    return interactionSceneBusy(world,actor,key);
}
static void interactionClaim(void* world,void* actor,void* target,bool waiting) {
    int who=neighborIndex(field<void*>(actor,4));if(who<0)return;
    cleanClaim(world,actor);
    auto& mine=claims[who];
    if(mine.world!=world||!interactionClaimMatches(who,pathString(target)))return;
    auto& state=pathStore.actors[who];
    if(waiting) {
        // Use storage owned by the carrier, never the temporary target string.
        state.waiting=programKey(pathString(target));mine.waiting=state.waiting.c_str();
    } else {
        mine.active=!interactionSceneBusy(world,actor,pathString(target));
        mine.waiting=nullptr;state.waiting.clear();
    }
}
static bool __fastcall enterHook(void* job,void*,void* world,void* actor) {
    Scope scope(world,actor);
    if(!field<void*>(actor,0x30)) {
        void* name=field<void*>(job,0xc);
        Ref object;lookupOriginal(field<void*>(world,4),&object.value,name);
        if(field<void*>(job,0x10)&&(!object.value||!(field<unsigned>(object.value,0x14)&0x20))) {
            name=field<void*>(job,0x10);
            release(object.value);object.value=nullptr;
            lookupOriginal(field<void*>(world,4),&object.value,name);
        }
        if(!pathLive(world,object.value))return true;
        if(object.value) {
            bool busy=interactionBusy(world,actor,name);
            interactionClaim(world,actor,name,busy);
            // Woody's following Use performs one decline instead of the
            // requested action. Do not enter (or animate) the busy object.
            if(busy)return named(field<void*>(actor,4),L"woody");
        }
    }
    return enterOriginal(job,world,actor);
}
static bool interactionDecline(void* job,void* actor) {
    Ref action,replacement;
    native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&action.value,L"decline");
    native<void**(__cdecl*)(void**,void*,void*,bool,bool)>(0x46f1b0)(
        &replacement.value,field<void*>(actor,4),action.value,false,false);
    if(!replacement.value)return false;
    // Keep this queued job's identity, priority and reference count. A native
    // destructor disposes its old targets and callbacks; no original trick or
    // inventory event survives the refusal. The replacement remains a normal,
    // serializable engine action with its XML-defined duration/animation.
    for(size_t offset=0xc;offset<=0x24;offset+=4) {
        DWORD old=field<DWORD>(job,offset);
        field<DWORD>(job,offset)=field<DWORD>(replacement.value,offset);
        field<DWORD>(replacement.value,offset)=old;
    }
    return true;
}
namespace ScriptActors {
    static bool actionVeto(void*,void*,void*);
    static void actionDone(void*,void*,void*);
    static void useFinished(void*,void*,void*);
}
static bool __fastcall useHook(void* job,void*,void* world,void* actor) {
    if(!field<BYTE>(job,0x24)&&ScriptActors::actionVeto(world,actor,job))return true;   // a script refused the action
    Scope scope(world,actor);
    if(!field<BYTE>(job,0x24)) {
        // Recheck when the job actually starts, including every retry after
        // waiting. Replaced objects remain in the lookup table as templates.
        // A named missing object must not fall back to an actor's self action.
        if(neighborIndex(field<void*>(actor,4))>=0&&interactionTargets(job,[&](void* name,void*) {
            if(!name||named(name,L"")||named(name,pathString(field<void*>(actor,4)).c_str()))return false;
            Ref object;lookupOriginal(field<void*>(world,4),&object.value,name);
            return !pathLive(world,object.value);
        })) { interactionDropMissingUse(world,actor);return true; }
        void* busy=nullptr;
        interactionTargets(job,[&](void* name,void* action) {
            Ref object;lookupOriginal(field<void*>(world,4),&object.value,name);
            if(!object.value||object.value==actor||!pathHasAction(object.value,actor,action))return false;
            // Always let the occupant leave its previous object, including
            // overlapping restored/aliased occupants. A stray Leave aimed at
            // somebody else's object still obeys normal occupancy.
            if(named(action,L"leave")&&interactionLeaving(world,actor,pathString(name)))return false;
            if(interactionBusy(world,actor,name,!named(action,L"leave"))) { busy=name;return true; }
            return false;
        });
        if(busy) {
            interactionClaim(world,actor,busy,true);
            if(!named(field<void*>(actor,4),L"woody"))return false;
            if(!interactionDecline(job,actor))return false;
        } else interactionTargets(job,[&](void* name,void* action) {
            if(!named(action,L"leave"))interactionClaim(world,actor,name,false);
            return false;
        });
    }
    const bool done=useOriginal(job,world,actor);
    if(done) {
        // The owner drops the job after this hook. Record this specific
        // Use before the Lua callback can replace or cancel its plan.
        ScriptActors::useFinished(world,actor,job);
        ScriptActors::actionDone(world,actor,job);
    }
    return done;
}
static void __fastcall replaceHook(void* effect,void*,void* world,void* actor) {
    Ref from,to;
    lookupOriginal(field<void*>(world,4),&from.value,field<void*>(effect,4));
    lookupOriginal(field<void*>(world,4),&to.value,field<void*>(effect,8));
    // The destination normally is an inactive variant. Only the source must
    // still be placed when a deferred repair/replacement callback executes.
    if(!pathLive(world,from.value)||!to.value)return;
    replaceOriginal(effect,world,actor);
}
static void __cdecl repairHook(void* world,void* actor,void* sequence,void* name,void* replacement,bool activate) {
    Scope scope(world,actor);
    Ref from,to;
    lookupOriginal(field<void*>(world,4),&from.value,name);
    lookupOriginal(field<void*>(world,4),&to.value,replacement);
    if(!pathLive(world,from.value)||!to.value)return;
    repairOriginal(world,actor,sequence,name,replacement,activate);
}
