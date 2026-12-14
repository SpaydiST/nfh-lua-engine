#pragma once

struct VisitEntry { unsigned state; const wchar_t* object; };
struct VisitRedirect { unsigned from,to,reverse,origin=~0u; };
struct Route {
    DWORD run,handler;
    unsigned state,checkpoint,start;
    const VisitEntry* entries; size_t entryCount;
    const VisitRedirect* redirects; size_t redirectCount;
};
static constexpr VisitEntry mailVisits[]={
    {0,L"kit/candlebox"},{1,L"kit/candlebox"},{3,L"kit/cake"},
    {5,L"anc/mailbox"},{7,L"toi/firstaid"}
};
// Candle selection is cached and consumed by the cake step. They form one
// native activity; with two activities, reversing changes the starting phase.
static constexpr VisitEntry peepVisits[]={
    {0,L"lir/sofa"},{1,L"lir/sofa"},{3,L"kit/binoculars"}
};
static constexpr VisitEntry sofaVisits[]={
    {0,L"lir/sofa"},{2,L"kit/beer"},{5,L"lir/sofa"},{6,L"lir/sofa"},{10,L"toi/toilet"}
};
static constexpr VisitEntry pianoVisits[]={
    {0,L"lir/score"},{1,L"lir/score"},{6,L"kit/window"},
    // Both ball variants lead into window actions (including state 11's
    // queued approach). Reserve that shared activity before taking the ball.
    {8,L"kit/window"},{10,L"kit/window"},{12,L"anc/flower"},{14,L"toi/toilet"}
};
static constexpr VisitRedirect pianoReverse[]={
    {4,6,12},{9,6,12},{7,12,1,6},{13,1,6},{16,1,6}
};
static constexpr VisitEntry bathVisits[]={
    {0,L"lir/book"},{1,L"lir/book"},{3,L"lir/candy"},{5,L"kit/milkbottle"},
    {7,L"toi/bath"},{16,L"toi/toilet"}
};
static constexpr VisitEntry pigVisits[]={
    {0,L"bed/teeth"},{1,L"bed/keyboard"},{3,L"bed/teeth"},{5,L"bed/bed"},
    {10,L"bed/teeth"},{12,L"bed/keyboard"},{15,L"kit/babybottle"},
    {18,L"anc/pig"},{22,L"kit/babybottle"},{24,L"kit/cookiebox"},{26,L"chili"}
};
static constexpr VisitEntry laundryVisits[]={
    {0,L"kit/detergent"},{1,L"kit/detergent"},{3,L"bas/washingmachine"},
    {5,L"bas/tumbledrier"},{7,L"bed/ironingboard"},{9,L"bal/clothes"},
    {11,L"wor/aquarium"},{13,L"bal/clothes"},{15,L"bed/ironingboard"},{21,L"lir/vacuum"}
};
static constexpr VisitEntry hunterVisits[]={
    {0,L"kit/polish"},{1,L"kit/polish"},{3,L"wor/cups"},{5,L"kit/polish"},
    {7,L"lir/tabacbox"},{9,L"lir/phono"},{11,L"lir/records"},{13,L"lir/phono"},
    {15,L"lir/tabacbox"},{17,L"lir/phono"},{19,L"bas/gun"},
    {21,L"bed/hat"},{25,L"bal/woodhorn"}
};
static constexpr VisitRedirect hunterReverse[]={
    // Keep polish/cups/return and open/insert/close phonograph chains intact.
    {8,9,25},{16,19,1},{18,19,1},{20,21,9},{24,25,19},{26,1,21}
};
static constexpr VisitEntry fitnessVisits[]={
    {0,L"wor/book"},{1,L"wor/book"},{3,L"wor/aquarium"},{5,L"lir/mat"},
    {7,L"wor/book"},{19,L"bed/trampoline"},{11,L"lir/hometrainer"},
    {13,L"kit/mixer"},{9,L"bas/expander"},{17,L"bas/barbell"},{15,L"anc/skippingrope"}
};
static constexpr VisitRedirect fitnessReverse[]={
    {8,19,15},{8,9,15},{8,11,15},
    {20,11,1},{12,13,19},{14,9,11},{10,17,13},{18,15,9},{16,1,17}
};
static constexpr VisitEntry pieVisits[]={
    {0,L"kit/applepie"},{1,L"kit/applepie"},{3,L"kit/microwave"},
    {5,L"kit/whippedcream"},{7,L"toi/aftershave"},{9,L"toi/basin"},{11,L"toi/aftershave"}
};
static constexpr VisitEntry barbecueVisits[]={
    {0,L"kit/meatbowl"},{1,L"kit/meatbowl"},{3,L"bal/barbecue"},{5,L"bal/beer"},
    {7,L"bal/barbecue"},{11,L"bal/plant"},{13,L"bal/barbecue"},{15,L"lir/table"},{19,L"lir/wine"}
};
static constexpr VisitEntry diyVisits[]={
    {0,L"lir/stoolkit"},{1,L"bas/valve"},{3,L"toi/basin"},{5,L"bas/valve"},
    {7,L"kit/heater"},{9,L"bas/heatvalve"},{11,L"anc/fuse"},{13,L"wor/ladder"},
    {16,L"anc/fuse"},{18,L"lir/stoolkit"},{20,L"bal/anglegrinder"}
};
static constexpr VisitRedirect diyReverse[]={
    {19,20,11},{21,7,18},{21,1,18},{8,3,1},{10,3,1},
    {4,11,20},{6,11,20},{17,18,7}
};
static constexpr VisitEntry artVisits[]={
    {0,L"bal/picture"},{1,L"bed/posingspot"},{3,L"bed/magnesiumbottle"},
    {5,L"bed/camera"},{7,L"kit/stool"},{10,L"lir/statue"},{12,L"lir/footstool"},
    {15,L"bal/picture"},{18,L"bal/picture"}
};
static constexpr VisitRedirect artReverse[]={
    {6,7,15},{9,10,1},{13,15,7},{19,1,10}
};
static constexpr VisitEntry suntanVisits[]={
    {0,L"toi/toothbrushset"},{1,L"toi/toothbrushset"},{3,L"kit/coffeebox"},
    {6,L"toi/toothbrushset"},{7,L"bal/ewer"},{9,L"bal/foldingchair"},
    {13,L"bal/ewer"},{15,L"anc/flower"},{17,L"bal/ewer"}
};
static constexpr VisitEntry tutorial2Visits[]={{2,L"lir/sign1"},{4,L"kit/sign2"}};
static constexpr VisitEntry tutorial3Visits[]={{5,L"lir/sign1"},{7,L"kit/sign2"}};
// Two dependent activities keep their internal sequence and use a different
// starting phase. Bath and laundry are one dependency chain, so only their
// object leases change. Tutorial stages also retain their native order.
static Route routes[16]={
    {0x45b170,0x497e88,0x10,0x14,3,peepVisits,_countof(peepVisits),nullptr,0},
    {0x459e60,0x497cda,0xc,0x10,2,sofaVisits,_countof(sofaVisits),nullptr,0},
    {0x457d80,0x4979ae,0xc,0x10,1,pianoVisits,_countof(pianoVisits),pianoReverse,_countof(pianoReverse)},
    {0x456b30,0x4975ca,0x10,0x14,1,bathVisits,_countof(bathVisits),nullptr,0},
    {0x4531d0,0x4971e6,0x10,0x14,12,pigVisits,_countof(pigVisits),nullptr,0},
    {0x43ef10,0x494a29,0xc,0x10,1,laundryVisits,_countof(laundryVisits),nullptr,0},
    {0x44fe00,0x496ba0,0xc,0x10,25,hunterVisits,_countof(hunterVisits),hunterReverse,_countof(hunterReverse)},
    {0x44d9c0,0x496575,0xc,0x10,15,fitnessVisits,_countof(fitnessVisits),fitnessReverse,_countof(fitnessReverse)},
    {0x44bc30,0x4960bf,0xc,0x10,7,pieVisits,_countof(pieVisits),nullptr,0},
    {0x449c50,0x495e56,0xc,0x10,19,barbecueVisits,_countof(barbecueVisits),nullptr,0},
    {0x43bf70,0x49450b,0x10,0x14,20,diyVisits,_countof(diyVisits),diyReverse,_countof(diyReverse)},
    {0x4417f0,0x494e14,0xc,0x10,15,artVisits,_countof(artVisits),artReverse,_countof(artReverse)},
    {0x4489b0,0x495a8a,0x10,0x14,5,mailVisits,_countof(mailVisits),nullptr,0},
    {0x446cc0,0x4958d9,0xc,0x10,9,suntanVisits,_countof(suntanVisits),nullptr,0},
    {0x444ea0,0x4951f0,0xc,0x10,0,tutorial2Visits,_countof(tutorial2Visits),nullptr,0},
    {0x443ce0,0x494fe0,0xc,0x10,0,tutorial3Visits,_countof(tutorial3Visits),nullptr,0}
};

// Build 84 renumbered the native state machines of two scripts: the "help"
// state (14) of pig and art was removed, so every later state moved down by one.
// Stock data, authored files and the static tables above keep Build 78 numbers;
// only the native job fields are translated.
static constexpr size_t routePig=4,routeArt=11;
static bool renumbered(size_t route) { return GameBuild::b84&&(route==routePig||route==routeArt); }
static unsigned nativeState(size_t route,unsigned value) {
    return renumbered(route)&&value>14&&value<0x10000?value-1:value;
}
static unsigned fileState(size_t route,unsigned value) {
    return renumbered(route)&&value>=14&&value<0x10000?value+1:value;
}
static unsigned routeState(void* job,size_t route) { return fileState(route,field<unsigned>(job,routes[route].state)); }
static void setRouteState(void* job,size_t route,unsigned value) { field<unsigned>(job,routes[route].state)=nativeState(route,value); }
static unsigned routeCheckpoint(void* job,size_t route) { return fileState(route,field<unsigned>(job,routes[route].checkpoint)); }
static void setRouteCheckpoint(void* job,size_t route,unsigned value) { field<unsigned>(job,routes[route].checkpoint)=nativeState(route,value); }
// Build 84 dropped one world-mode gate field per script (offset in Build 78
// layout, -1 where none existed) and the world-mode word itself.
static constexpr int removedGate[16]={12,32,28,12,12,28,-1,24,-1,28,12,20,-1,-1,-1,-1};
// Value every Build 78 factory stores in that gate in ordinary play (measured on
// the real Build 78 factories); Build 84's native code behaves as if it held it.
static constexpr int gateDefault[16]={9000,0,0,0,0,0,0,0,0,0,9000,9000,0,0,0,0};

using RoutineRun=bool(__thiscall*)(void*,void*,void*);
static RoutineRun routineOriginal[_countof(routes)]{};
struct VisitClaim {
    void* world=nullptr;
    void* actor=nullptr;
    void* job=nullptr;
    const wchar_t* owned=nullptr;
    const wchar_t* waiting=nullptr;
    bool leaving=false;
    unsigned origin=~0u;
    const wchar_t* physical=nullptr; // Authored visits reserve their object as well as any activity lock.
    bool active=false; // Intent is published before walking; ownership starts at interaction.
};
// Only the two supported neighbors participate. No native object flag, job
// layout or serialized queue is repurposed for mod-owned state.
// Slot 0 = neighbor, 1 = neighbor2, 2.. = other actors that neighbor_path.json gives a
// route (names filled in when the level's path file is loaded, see PathStore).
constexpr size_t actorSlotCount=8;
static VisitClaim claims[actorSlotCount];
static std::wstring extraActors[actorSlotCount];
static int neighborIndex(void* name) {
    if(named(name,L"neighbor"))return 0;
    if(named(name,L"neighbor2"))return 1;
    for(size_t i=2;i<actorSlotCount;++i)if(!extraActors[i].empty()&&named(name,extraActors[i].c_str()))return static_cast<int>(i);
    return -1;
}
static const char* actorLabel(int who) { return who==0?"neighbor":who==1?"neighbor2":"actor"; }
static bool queued(void* actor,void* job) {
    void* head=field<void*>(field<void*>(actor,0x18),8);
    for(void* n=field<void*>(head,0);n!=head;n=field<void*>(n,0))
        if(field<void*>(n,8)==job)return true;
    return false;
}
static void cleanClaim(void* world,void* actor) {
    int index=neighborIndex(field<void*>(actor,4));
    if(index<0)return;
    auto& claim=claims[index];
    if(claim.world!=world||claim.actor!=actor||!queued(actor,claim.job))claim={};
}
static void resetClaim(void* name) {
    int index=neighborIndex(name); if(index>=0)claims[index]={};
}
static bool sameObject(const wchar_t* a,const wchar_t* b) {
    // The native football activity also approaches/uses the window.
    auto key=[](const wchar_t* name) {
        return name&&(!wcscmp(name,L"kit/football")||!wcscmp(name,L"kit/bowlingball"))?L"kit/window":name;
    };
    a=key(a);b=key(b);
    return a&&b&&!wcscmp(a,b);
}
static const VisitEntry* visitEntry(const Route& route,unsigned state) {
    for(size_t i=0;i<route.entryCount;++i)if(route.entries[i].state==state)return &route.entries[i];
    return nullptr;
}
static void cleanPeer(void* world,int index) {
    if(index<0||index>1)return;                         // the claim handshake is between the two neighbors only
    auto& peer=claims[1-index];
    if(!peer.job)return;
    if(peer.world!=world) { peer={}; return; }
    Ref name,actor;
    native<void**(__cdecl*)(void**,const wchar_t*)>(0x412db0)(&name.value,index?L"neighbor":L"neighbor2");
    lookupOriginal(field<void*>(world,4),&actor.value,name.value);
    // Never dereference a remembered actor/job after a reset or cancellation.
    if(actor.value!=peer.actor||!actor.value||!queued(actor.value,peer.job))peer={};
}
static bool runRoute(size_t index,void* job,void* world,void* actor,bool reverse=true) {
    Scope scope(world,actor);
    const auto& route=routes[index];
    int who=neighborIndex(field<void*>(actor,4));
    if(who<0)return routineOriginal[index](job,world,actor);
    cleanClaim(world,actor); cleanPeer(world,who);
    auto& mine=claims[who];
    if(mine.job!=job)mine={world,actor,job};
    unsigned before=routeState(job,index);
    if(const auto* entry=visitEntry(route,before)) {
        if(mine.owned&&(mine.leaving||!sameObject(mine.owned,entry->object))) {
            mine.owned=nullptr; mine.leaving=false; mine.active=false;
        }
        mine.owned=entry->object; mine.waiting=nullptr; mine.origin=before;
    }
    bool finished=routineOriginal[index](job,world,actor);
    if(finished) { mine={}; return true; }
    unsigned after=routeState(job,index);
    if(who==1&&reverse)for(size_t i=0;i<route.redirectCount;++i) {
        const auto& redirect=route.redirects[i];
        if(before==redirect.from&&after==redirect.to&&(redirect.origin==~0u||redirect.origin==mine.origin)) {
            if(routeCheckpoint(job,index)==after)
                setRouteCheckpoint(job,index,redirect.reverse);
            after=redirect.reverse; setRouteState(job,index,after); break;
        }
    }
    // A native Run yields after queuing its final actions. Keep ownership until
    // the next Run: queued leave animations must finish before another visit.
    if(after!=before&&visitEntry(route,after))mine.leaving=true;
    return false;
}
template<size_t index> static bool __fastcall routineHook(void* job,void*,void* world,void* actor) {
    return runConfiguredRoute(index,job,world,actor);
}
static void* const routineCallbacks[]={
    reinterpret_cast<void*>(&routineHook<0>),reinterpret_cast<void*>(&routineHook<1>),
    reinterpret_cast<void*>(&routineHook<2>),reinterpret_cast<void*>(&routineHook<3>),
    reinterpret_cast<void*>(&routineHook<4>),reinterpret_cast<void*>(&routineHook<5>),
    reinterpret_cast<void*>(&routineHook<6>),reinterpret_cast<void*>(&routineHook<7>),
    reinterpret_cast<void*>(&routineHook<8>),reinterpret_cast<void*>(&routineHook<9>),
    reinterpret_cast<void*>(&routineHook<10>),reinterpret_cast<void*>(&routineHook<11>),
    reinterpret_cast<void*>(&routineHook<12>),reinterpret_cast<void*>(&routineHook<13>),
    reinterpret_cast<void*>(&routineHook<14>),reinterpret_cast<void*>(&routineHook<15>)
};
