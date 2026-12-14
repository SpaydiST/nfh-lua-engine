#pragma once

// Native EventManager has already evaluated each actor's own trigger.xml.
// Arbitrate pending notifications before native432320 can interrupt any jobs.
using AlarmEvents=void(__thiscall*)(void*,void*);
using AlarmDelivery=bool(__thiscall*)(void*,void*,void*,void*,unsigned);
static AlarmEvents alarmEventsOriginal;
static AlarmDelivery alarmDeliveryOriginal;
struct AlarmDispatch { void* manager;void* world; };
static thread_local AlarmDispatch alarmDispatch{};
static std::wstring alarmText(void* value) {
    if(!value)return {};
    auto first=field<const wchar_t*>(value,4),last=field<const wchar_t*>(value,8);
    if(!first||last<first||last-first>4096)return {};
    return {first,last};
}
static unsigned alarmNeighbor(void* actor) {
    const auto name=alarmText(field<void*>(actor,4));
    return name==L"neighbor"?1:name==L"neighbor2"?2:0;
}
static void* alarmRoutine(void* actor) {
    void* queue=field<void*>(actor,0x18);
    if(!queue)return nullptr;
    void* head=field<void*>(queue,8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        void* job=field<void*>(node,8);if(profile(job))return job;
    }
    return nullptr;
}
static bool alarmQueued(void* actor,void* job) {
    void* queue=field<void*>(actor,0x18);if(!queue)return false;
    void* head=field<void*>(queue,8);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0))
        if(field<void*>(node,8)==job)return true;
    return false;
}
struct AlarmClaim {
    void* world;void* level;void* actor;std::wstring source;unsigned form,lastTick;
    bool pending=true;
    Ref routine;
    AlarmClaim(void* w,void* a,std::wstring s,unsigned f):
        world(w),level(field<void*>(w,4)),actor(a),source(std::move(s)),form(f),lastTick(field<unsigned>(w,GameBuild::world(0x58))) { retain(actor); }
    ~AlarmClaim() { release(actor); }
};
static std::vector<std::unique_ptr<AlarmClaim>> alarmClaims;
static void resetNearestAlarms(void* world) {
    alarmClaims.erase(std::remove_if(alarmClaims.begin(),alarmClaims.end(),
        [&](const std::unique_ptr<AlarmClaim>& c){return c->world==world;}),alarmClaims.end());
}
static bool alarmRecord(void* node,const std::wstring& source,unsigned form) {
    if(!isAlarm(field<void*>(node,8))||(field<unsigned>(node,0x1c)&0x100)!=form)return false;
    void* name=field<void*>(node,0x14);if(!name)return source.empty();
    auto first=field<const wchar_t*>(name,4),last=field<const wchar_t*>(name,8);
    return first&&last>=first&&static_cast<size_t>(last-first)==source.size()&&std::equal(first,last,source.begin());
}
static bool alarmPending(void* manager,const AlarmClaim& claim) {
    if(!claim.actor)return false;
    void* head=field<void*>(manager,0x20);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0))
        if(alarmRecord(node,claim.source,claim.form)&&native<bool(__cdecl*)(void*,void*)>(0x4125d0)(
            field<void*>(node,0xc),field<void*>(claim.actor,4)))return true;
    return false;
}
static void pruneNearestAlarms(void* manager,void* world) {
    alarmClaims.erase(std::remove_if(alarmClaims.begin(),alarmClaims.end(),[&](const std::unique_ptr<AlarmClaim>& c){
        if(c->world!=world)return false;
        if(c->level!=field<void*>(world,4))return true;
        const unsigned tick=field<unsigned>(world,GameBuild::world(0x58));
        if(tick<c->lastTick)return true;
        c->lastTick=tick;
        if(c->pending)return !alarmPending(manager,*c);
        if(active(c->actor))return false;
        // Seasons2/3 first switch their existing routine into its alarm states;
        // movement children are created on a later Run. Their native filter
        // rejects alarm throughout that state sequence (including child gaps).
        if(c->routine.value&&alarmQueued(c->actor,c->routine.value)) {
            const auto* p=profile(c->routine.value);
            if(p&&!native<Filter>(p->filter)(c->routine.value,world,c->actor,*native<void**>(0x524488),nullptr,0x100))return false;
        }
        return true;
    }),alarmClaims.end());
}
static bool alarmAccepts(void* world,void* actor,void* behavior,void* source,unsigned flags) {
    if(field<BYTE>(actor,0x78)||!(field<unsigned>(actor,0x14)&0x20))return false;
    if(active(actor))return false;
    if(void* job=alarmRoutine(actor)) {
        const auto* p=profile(job);
        if(p)return native<Filter>(p->filter)(job,world,actor,behavior,source,flags);
    }
    return false;
}
static constexpr int64_t noAlarmRoute=INT64_MAX/4;
static int64_t alarmDistance(void* world,void* actor,void* source,unsigned flags) {
    Ref target;
    void* room=nullptr;int x=0;
    if(flags&0x100) {
        native<void**(__thiscall*)(void*,void**,void*)>(0x4331b0)(field<void*>(world,4),&target.value,source);
        room=target.value;
        if(room)x=static_cast<int>((static_cast<int64_t>(field<int>(room,0x14))+field<int>(room,0x1c))/2);
    } else {
        lookupObject(target,world,source);
        if(target.value&&(field<unsigned>(target.value,0x14)&0x20)) {
            room=field<void*>(target.value,0x1c);x=field<int>(target.value,0x28);
        }
    }
    if(!room||!field<void*>(actor,0x1c))return noAlarmRoute;
    Ref exitName;const auto name=alarmText(field<void*>(actor,4))+L"_out";makeName(exitName,name.c_str());
    struct Step { void* room;void* door;int x;int64_t distance;bool visited=false; };
    std::vector<Step> steps{{field<void*>(actor,0x1c),nullptr,field<int>(actor,0x28),0}};
    int64_t best=noAlarmRoute;
    auto delta=[](int a,int b) { const int64_t d=static_cast<int64_t>(a)-b;return d<0?-d:d; };
    // ponytail: linear Dijkstra is sufficient for small authored house graphs;
    // use a heap if levels grow to thousands of door endpoints.
    for(size_t count=0;count<steps.size()&&steps.size()<=20000;++count) {
        size_t index=steps.size();
        for(size_t i=0;i<steps.size();++i)if(!steps[i].visited&&(index==steps.size()||steps[i].distance<steps[index].distance))index=i;
        if(index==steps.size()||steps[index].distance>=best)break;
        steps[index].visited=true;const Step from=steps[index];
        if(from.room==room)best=std::min(best,from.distance+delta(from.x,x));
        const bool valid=RoomNeighbors::visitConnections(from.room,[&](RoomNeighbors::Connection* edge){
            if(!edge->doorIn||!edge->doorOut)return;
            Ref to,in,out;
            native<void**(__thiscall*)(void*,void**,void*)>(0x4331b0)(field<void*>(world,4),&to.value,edge->name);
            lookupObject(in,world,edge->doorIn);lookupObject(out,world,edge->doorOut);
            if(!to.value||!in.value||!out.value||!(field<unsigned>(in.value,0x14)&0x20)
                ||!(field<unsigned>(out.value,0x14)&0x20)||field<void*>(in.value,0x1c)!=from.room
                ||field<void*>(out.value,0x1c)!=to.value)return;
            POINT entrance{},exit{};
            native<void(__thiscall*)(void*,POINT*,void*)>(0x430030)(in.value,&entrance,field<void*>(actor,4));
            native<void(__thiscall*)(void*,POINT*,void*)>(0x430030)(out.value,&exit,exitName.value);
            const int64_t cost=from.distance+delta(from.x,entrance.x)+std::max(0,edge->cost);
            for(auto& step:steps)if(step.door==out.value) { step.distance=std::min(step.distance,cost);return; }
            if(steps.size()<20001)steps.push_back({to.value,out.value,exit.x,cost});
        });
        if(!valid)return noAlarmRoute;
    }
    return steps.size()>20000?noAlarmRoute:best;
}
static AlarmClaim* chooseAlarm(void* manager,void* world,void* source,void* behavior,unsigned flags) {
    const auto name=alarmText(source);const unsigned form=flags&0x100;
    for(const auto& c:alarmClaims)if(c->world==world&&c->source==name&&c->form==form)return c.get();
    void* candidates[2]{};unsigned candidateFlags[2]{};
    void* head=field<void*>(manager,0x20);
    for(void* node=field<void*>(head,0);node!=head;node=field<void*>(node,0)) {
        if(!alarmRecord(node,name,form))continue;
        Ref actor;lookupObject(actor,world,field<void*>(node,0xc));
        const unsigned id=actor.value?alarmNeighbor(actor.value):0;
        if(id) { candidates[id-1]=actor.value;candidateFlags[id-1]=field<unsigned>(node,0x1c); }
    }
    // With one matching subscriber there is no competition. Preserve native
    // delivery even while the actor is detached from its room by a door job.
    void* winner=candidates[0]?candidates[0]:candidates[1];
    if(candidates[0]&&candidates[1]) {
        winner=nullptr;int64_t best=noAlarmRoute;
        for(unsigned i=0;i<2;++i) {
            void* actor=candidates[i];
            if(!alarmAccepts(world,actor,behavior,source,candidateFlags[i]))continue;
            // A missing room during Enter/Leave is transient, not an
            // unreachable route. Retain BOTH notifications until comparable.
            if(!field<void*>(actor,0x1c))return nullptr;
            const int64_t distance=alarmDistance(world,actor,source,flags);
            if(distance<best) { winner=actor;best=distance; }
        }
    }
    // A null owner consumes an unreachable/unaccepted notification without
    // interrupting either routine. Keep the decision through this entire tick.
    auto claim=std::make_unique<AlarmClaim>(world,winner,name,form);auto* result=claim.get();
    alarmClaims.push_back(std::move(claim));return result;
}
static void __fastcall alarmEventsHook(void* manager,void*,void* world) {
    const auto previous=alarmDispatch;alarmDispatch={manager,world};
    struct Restore { AlarmDispatch value;~Restore(){alarmDispatch=value;} } restore{previous};
    pruneNearestAlarms(manager,world);
    alarmEventsOriginal(manager,world);
}
static bool __fastcall alarmDeliveryHook(void* actor,void*,void* world,void* behavior,void* source,unsigned flags) {
    const auto* stuckFirst=behavior?field<const wchar_t*>(behavior,4):nullptr;
    const auto* stuckLast=behavior?field<const wchar_t*>(behavior,8):nullptr;
    if(investigateReady&&stuckFirst&&stuckLast-stuckFirst>7&&!wmemcmp(stuckFirst,L"stuck2@",7))
        return dispatchStuck(actor,world,behavior,source,flags,alarmDeliveryOriginal);
    if(_ReturnAddress()!=native<void*>(0x45cfd5)||alarmDispatch.world!=world||!alarmDispatch.manager||!isAlarm(behavior))
        return alarmDeliveryOriginal(actor,world,behavior,source,flags);
    AlarmClaim* claim=nullptr;
    try {
        if(!alarmNeighbor(actor))return alarmDeliveryOriginal(actor,world,behavior,source,flags);
        claim=chooseAlarm(alarmDispatch.manager,world,source,behavior,flags);
        if(!claim)return false;
        if(claim->actor!=actor||!claim->pending)return true;
        if(!claim->routine.value)if(void* job=alarmRoutine(actor)) {
            const auto* p=profile(job);
            if(p&&!seasonOne(p)) { claim->routine.value=job;retain(job); }
        }
    } catch(const std::bad_alloc&) { return false; } // Keep the pending event for retry.
    const bool delivered=alarmDeliveryOriginal(actor,world,behavior,source,flags);
    // There is no allocation after native delivery: S1 ownership follows its
    // actual AlarmJob; S2/3 ownership follows the retained routine state.
    if(delivered)claim->pending=false;
    return delivered;
}
