#include "world_pointer.hpp"
#include "../rebuild_scene_render/scene_camera.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Cross-room pointer verification needs assertions.
#endif

using namespace nfh::rebuild;
using Status=HostMedia::WorldTarget::Status;
using Result=DiagnosticPointerResult;
using Point=scene_media::PointI;

static_assert(reversedDoorOffset(100,105,24)==18);
static_assert(reversedDoorOffset(100,124,24)==0);
static_assert(reversedDoorOffset(0,5,24)==0);
static_assert(reversedDoorOffset(0xfffffff0u,5,24)==2);
static_assert(reversedDoorOffset(100,99,2147483647)==2147483647);
static_assert(reversedDoorOffset(100,98,2147483647)==0);

static void tick(RunSession& s,unsigned n){
    while(n--){
        assert(!s.terminalReport());
        s.advanceScene();
    }
}
static void drain(RunSession& s){
    const auto busy=[&]{return s.doorCommandPending() || s.arkCommandPending() || s.combineCommandPending() ||
        s.hideCommandPending() || (s.actor() && s.actor()->target());};
    assert(busy());
    for(unsigned n=0;n<1000 && busy();++n)tick(s,1);
    assert(!busy() && !s.terminalReport());
}
int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const std::filesystem::path data=argv[1],graphics=argc==4?argv[2]:"",sound=argc==4?argv[3]:"";
    RunSession s(data,true);
    const auto bind=[&](const std::string& stage){
        assert(s.openStage(stage)==OpenStage::opened);
        auto m=HostMedia::bind(s,data,graphics,sound);
        assert(m && m->hasGraphicsArchive() && m->hasSoundArchive());
        assert(m->worldPointerTarget({450,545}).status==Status::unavailable);
        tick(s,stage=="level_peep"?33:56);
        return m;
    };
    const auto retarget=[&](HostMedia& h, Point pt,std::string_view item={},WorldButton b=WorldButton::left){
        return dispatchWorldPointer(s,h,pt,item,b).result;
    };
    const auto localFloor=[&](const RunSession& run,const HostMedia& h,int apart){
        const auto* room=run.data().observedRoom();
        const auto from=run.actor()->actor()->location.position;
        for(const auto& region:room->floors)if(!region.wall.value_or(false)){
            for(int y=1;y<region.size.y;y+=29)for(int x=1;x<region.size.x;x+=19){
                const Point p{room->offset.x+region.offset.x+x,room->offset.y+region.offset.y+y};
                const auto hit=h.worldPointerTarget(p);
                if(hit.status==Status::floor && hit.room==room->name &&
                   std::abs(std::clamp(hit.local.x,room->path1.x,room->path2.x)-from.x)>=apart)return p;
            }
        }
        assert(false && "authored room floor missing");
        return Point{};
    };
    {
        auto h=bind("level_mail");
        const auto floor=localFloor(s,*h,135);
        constexpr Point chest{985,517}, mailbox{1205,507}, fridge{1270,220};
        assert(h->worldPointerTarget(chest).object=="anc/ark" && h->worldPointerTarget(fridge).room=="kit");
        // Actor is already moving on an R approach. Unsupported releases
        // (known remote fixture, absent item) restore the exact old leg.
        assert(retarget(*h,chest,{},WorldButton::right)==Result::action);
        tick(s,1);
        assert(s.playerSneaking() && s.arkCommandPending() && s.actor()->target());
        const auto target=s.actor()->target();
        const auto where=s.actor()->actor()->location.position;
        const auto frame=s.sceneFrame();
        const auto before=s.trace().size();
        assert(retarget(*h,mailbox,"mousetrap")==Result::no_action);
        assert(retarget(*h,{917,215},"egg")==Result::no_action);
        assert(s.trace().size()==before && s.playerSneaking() && s.arkCommandPending() &&
               s.heldItem("mousetrap")==0 && s.actor()->target()==target && s.sceneFrame()==frame &&
               s.actor()->actor()->location.position==where);
        // Local floor replaces the R approach before any container callback.
        assert(retarget(*h,floor)==Result::walk && !s.arkCommandPending() && !s.playerSneaking());
        assert(s.sceneFrame()==frame && s.actor()->actor()->location.position==where);
        const auto left=s.advanceScene();
        assert(left && left->noise && !s.playerSneaking() && s.actor()->target());
        assert(std::none_of(s.trace().begin(),s.trace().end(),
            [](const auto& t){return t.kind==TraceKind::ark_open_started;}));
        // A new R object action can replace a local floor walk.
        assert(retarget(*h,chest,{},WorldButton::right)==Result::action);
        assert(s.arkCommandPending() && !s.playerSneaking());
        const auto step=s.advanceScene();
        assert(step && !step->noise && s.playerSneaking() && s.actor()->target());
        // A rejected remote action must also keep the serialized approach
        // live; its eventual transfer occurs once, not at either release.
        assert(retarget(*h,{917,215},"egg")==Result::no_action);
        assert(s.arkCommandPending() && s.playerSneaking());
        drain(s);
        assert(s.actor()->room()=="anc" && s.heldItem("mousetrap")==1);
    }
    {
        auto h=bind("level_sofa");
        const auto floor=localFloor(s,*h,85);
        assert(retarget(*h,floor,{},WorldButton::right)==Result::walk);
        tick(s,1);
        assert(s.playerSneaking() && s.actor()->target() && s.heldItem("egg")==0);
        // A remote object supersedes an ordinary local R floor walk.
        const auto towardFridge=retarget(*h,{1270,220});
        assert(towardFridge==Result::action && s.doorCommandPending() && !s.playerSneaking());
        drain(s);
        assert(s.actor()->room()=="kit" && s.heldItem("egg")==1);
    }
    {
        auto h=bind("level_peep");
        const auto floor=localFloor(s,*h,66);
        const auto start=s.actor()->actor()->location.position;
        assert(retarget(*h,floor,{},WorldButton::right)==Result::walk);
        tick(s,1);
        assert(s.playerSneaking() && s.actor()->target() && s.actor()->actor()->location.position!=start);
        // A remote floor replaces the in-progress local floor leg.
        assert(retarget(*h,{2100,380})==Result::walk && s.doorCommandPending() && !s.playerSneaking());
        drain(s);
        assert(s.actor()->room()=="room1" && !s.playerSneaking());
        assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{757,420}));
    }
    // A real open has begun: the new command must not cancel the protected
    // use, disappear, or leave stale input for the next interaction.
    for(const std::string stage:{"level_mail","level_sofa","level_peep"}){
        auto h=bind(stage);
        const bool peep=stage=="level_peep";
        const auto chest=peep?Point{450,545}:Point{985,517};
        const auto key=peep?"egg":stage=="level_sofa"?"saw":"mousetrap";
        const auto count=[&](TraceKind kind){
            return std::count_if(s.trace().begin(),s.trace().end(),
                [&](const auto& e){return e.kind==kind;});
        };
        assert(retarget(*h,chest)==Result::action);
        for(unsigned n=0;n<500 && !count(TraceKind::ark_open_started);++n)tick(s,1);
        assert(count(TraceKind::ark_open_started)==1 && s.arkCommandPending() && !s.actor()->target());
        const auto here=s.actor()->actor()->location.position;
        const auto floor=localFloor(s,*h,80);
        // Older command, then a later right-button floor from the same
        // frame. Non-world releases must not clear the single retained order.
        assert(retarget(*h,chest)==Result::action);
        assert(retarget(*h,floor,{},WorldButton::right)==Result::walk);
        assert(retarget(*h,{99999,0})==Result::no_action);
        assert(s.heldItem(key)==0 && !s.actor()->target() && !s.playerSneaking());
        for(unsigned n=0;n<120 && !count(TraceKind::ark_take_started);++n)tick(s,1);
        assert(count(TraceKind::ark_take_started)==1 && !s.actor()->target());
        assert(s.heldItem(key)==0 && s.actor()->actor()->location.position==here);
        if(peep){
            // Check replacement across ticks in the protected transfer.
            assert(retarget(*h,chest)==Result::action);
            tick(s,1);
            assert(retarget(*h,floor,{},WorldButton::right)==Result::walk);
        }
        for(unsigned n=0;n<120 && s.arkCommandPending();++n)tick(s,1);
        assert(!s.arkCommandPending() && s.heldItem(key)==1 && s.actor()->target());
        assert(s.actor()->actor()->location.position==here && count(TraceKind::ark_transfer)==1);
        tick(s,1);
        assert(s.playerSneaking());
        drain(s);
        assert(count(TraceKind::ark_open_started)==1 && count(TraceKind::ark_finished)==1 &&
               s.heldItem(key)==1 && !s.playerSneaking());
        // 43f6e8 does not suppress the empty object. Only the diagnostic
        // take list should stop advertising a transfer.
        const auto actions=diagnosticActions(s);
        assert(std::none_of(actions.begin(),actions.end(),[](const auto& a){
            return a.kind==DiagnosticActionKind::take && a.target=="anc/ark";
        }));
        assert(h->worldPointerTarget(chest).object=="anc/ark");
        assert(retarget(*h,chest)==Result::action);
        drain(s);
        assert(count(TraceKind::ark_open_started)==2 && count(TraceKind::ark_finished)==2 &&
               count(TraceKind::ark_surprise_started)==1 && count(TraceKind::ark_transfer)==1 &&
               s.heldItem(key)==1);
    }
    std::cout<<"PROTECTED_CONTAINER_OK peep+mail+sofa last-floor+pace transfer-once empty-surprise\n";
    std::cout<<"ACTIVE_RETARGET_OK local-floor/local-approach/remote-floor/remote-object, rejected-keeps-old, pace-reset\n";
    {
        // Use the same shipped resources and normal pointer path, with
        // scoring/punishment disabled so the full authored wait can be
        // observed independently of the neighbor's schedule.
        RunSession t(data,false);
        const auto open=[&](std::string stage){
            assert(t.openStage(stage)==OpenStage::opened);
            auto view=HostMedia::bind(t,data,graphics,sound);
            assert(view && view->hasGraphicsArchive());
            tick(t,stage=="level_peep"?33:56);
            return view;
        };
        auto h=open("level_mail");
        constexpr Point mailbox{1205,507},chest{985,517};
        assert(h->worldPointerTarget(mailbox).object=="anc/mailbox");
        auto command=dispatchWorldPointer(t,*h,mailbox,{},WorldButton::right);
        assert(command.result==Result::action && t.lookCommandPending() && t.actor()->target() &&
               t.activeLookDescription().empty() && !t.playerSneaking());
        tick(t,1);
        assert(t.playerSneaking());
        // Retarget before the real Use child; no description or residual lock.
        assert(dispatchWorldPointer(t,*h,chest).result==Result::action &&
               t.arkCommandPending() && !t.lookCommandPending() && !t.playerSneaking());
        assert(t.activeLookDescription().empty());
        drain(t);
        assert(t.heldItem("mousetrap")==1);
        // On the empty-box branch, keep the newer ordinary UseObject
        // through Woody's surprise. Do not apply a second inventory grant.
        assert(h->worldPointerTarget(chest).object=="anc/ark");
        assert(dispatchWorldPointer(t,*h,chest).result==Result::action);
        for(unsigned n=0;n<100 && t.trace().back().kind!=TraceKind::ark_surprise_started;++n)tick(t,1);
        assert(t.trace().back().kind==TraceKind::ark_surprise_started);
        assert(dispatchWorldPointer(t,*h,localFloor(t,*h,80)).result==Result::walk);
        assert(dispatchWorldPointer(t,*h,mailbox).result==Result::action);
        assert(t.arkCommandPending() && !t.lookCommandPending() && !t.actor()->target());
        for(unsigned n=0;n<150 && t.activeLookDescription().empty();++n)tick(t,1);
        const auto start=t.sceneFrame();
        assert(t.activeLookDescription()=="anc/mailbox" && t.actor()->actor()->animation=="ms2");
        assert(t.actor()->actor()->location.position==t.authoredReach("anc/mailbox","woody")->approach->contact);
        const auto floor=localFloor(t,*h,80);
        // A rejected command doesn't dismiss the existing description.
        assert(dispatchWorldPointer(t,*h,floor,"invalid_item").result==Result::no_action);
        assert(t.lookCommandPending() && t.activeLookDescription()=="anc/mailbox" && !t.actor()->target());
        assert(dispatchWorldPointer(t,*h,floor).result==Result::walk);
        assert(t.sceneFrame()==start && !t.lookCommandPending() &&
               t.activeLookDescription().empty() && t.actor()->target());
        const auto before=t.actor()->actor()->location.position;
        tick(t,1);
        assert(t.sceneFrame()==start+1 && t.actor()->actor()->location.position!=before &&
               t.activeLookDescription().empty());
        assert(t.heldItem("mousetrap")==1);
        // A stage restart must retire the old protected order even if
        // its coordinates are equally valid in the new instance.
        h=open("level_mail");
        assert(dispatchWorldPointer(t,*h,chest).result==Result::action);
        const auto opened=[&]{return std::any_of(t.trace().begin(),t.trace().end(),
            [](const auto& row){return row.kind==TraceKind::ark_open_started;});};
        for(unsigned n=0;n<120 && !opened();++n)tick(t,1);
        assert(opened() && t.arkCommandPending());
        assert(dispatchWorldPointer(t,*h,localFloor(t,*h,80)).result==Result::walk);
        h=open("level_mail");
        assert(dispatchWorldPointer(t,*h,chest).result==Result::action);
        for(unsigned n=0;n<120 && t.arkCommandPending();++n)tick(t,1);
        assert(t.heldItem("mousetrap")==1 && !t.actor()->target() && !t.lookCommandPending());
        h=open("level_sofa");
        constexpr Point microwave{917,215};
        const auto hit=h->worldPointerTarget(microwave);
        assert(hit.object=="kit/microwave" && hit.room=="kit" && t.actor()->room()=="anc");
        assert(dispatchWorldPointer(t,*h,microwave,"egg").result==Result::no_action &&
               !t.doorCommandPending());
        assert(dispatchWorldPointer(t,*h,microwave).result==Result::action &&
               t.doorCommandPending() && t.activeLookDescription().empty());
        for(unsigned n=0;n<500 && t.activeLookDescription().empty();++n)tick(t,1);
        assert(t.actor()->room()=="kit" && t.activeLookDescription()=="kit/microwave" && t.heldItem("egg")==0);
        h=open("level_peep");
        assert(t.activeLookDescription().empty() && !t.lookCommandPending());
        constexpr Point peepSofa{670,310};
        assert(h->worldPointerTarget(peepSofa).object=="lir/sofa");
        assert(dispatchWorldPointer(t,*h,peepSofa).result==Result::action && t.doorCommandPending());
        for(unsigned n=0;n<1000 && t.activeLookDescription().empty();++n)tick(t,1);
        assert(t.actor()->room()=="lir" && t.activeLookDescription()=="lir/sofa");
        h=open("level_peep");
        const auto phone=Point{2895,270}; // room1 offset + phone placement + authored hit region
        assert(h->worldPointerTarget(phone).object=="kit/binoculars");
        assert(dispatchWorldPointer(t,*h,phone).result==Result::action);
        for(unsigned n=0;n<1000 && t.activeLookDescription().empty();++n)tick(t,1);
        assert(t.activeLookDescription()=="kit/binoculars" && t.actor()->room()=="room1");
        assert(dispatchWorldPointer(t,*h,localFloor(t,*h,80),{},WorldButton::right).result==Result::walk);
        assert(!t.lookCommandPending() && t.actor()->target());
        tick(t,1);
        assert(t.playerSneaking());
        std::cout<<"AUTHORED_LOOK_OK mail=retarget+invalid-preserves+valid-dismisses sofa=remote peep=phone+right-walk\n";
    }
    {
        // 43fd00 without a recipe: walk there and `decline`, no words, and
        // the item stays. Only an authored wrong="true" pair has a phrase.
        RunSession t(data,false);
        assert(t.openStage("level_mail")==OpenStage::opened);
        auto h=HostMedia::bind(t,data,graphics,sound);
        assert(h && h->hasGraphicsArchive());
        tick(t,56);
        const auto click=[&](Point p,std::string_view item={},WorldButton b=WorldButton::left){
            return dispatchWorldPointer(t,*h,p,item,b).result;
        };
        const auto pose=[&]{return t.actor() && t.actor()->actor()?t.actor()->actor()->animation:std::string{};};
        const auto declined=[&](std::string_view room){
            for(unsigned n=0;n<500 && pose()!="decline";++n)tick(t,1);
            assert(pose()=="decline" && t.actor()->room()==room && !t.actor()->target());
            unsigned ticks=0;
            for(;ticks<200 && pose()=="decline";++ticks){
                assert(t.activeWrongThought().empty() && t.activeLookDescription().empty());
                tick(t,1);
            }
            assert(pose()=="ms2" && t.heldItem("mousetrap")==1);
            return ticks;
        };
        constexpr Point chest{985,517},mailbox{1205,507},microwave{917,215};
        const auto floor=localFloor(t,*h,100);
        assert(click(floor,"mousetrap")==Result::no_action); // not owned yet
        assert(click(chest)==Result::action);
        drain(t);
        assert(t.heldItem("mousetrap")==1);
        const auto stood=t.actor()->actor()->location.position;
        assert(click(floor,"mousetrap")==Result::action && t.lookCommandPending());
        const auto length=declined("anc");
        // 18 authored ticks plus the start frame, like declinetext's 120+1.
        assert(length==19 && t.actor()->actor()->location.position==stood); // no step to the pixel
        // Any object, a container included, first gets Woody's approach.
        for(const auto& [point,name]:{std::pair{chest,"anc/ark"},std::pair{Point{780,448},"anc/candlebox"}}){
            const auto hit=h->worldPointerTarget(point,true);
            assert(hit.status==Status::object);
            if(hit.object!=name)std::cerr<<"object "<<hit.object<<"\n";
            const auto reach=t.authoredReach(hit.object,"woody");
            assert(reach && reach->approach && click(point,"mousetrap")==Result::action);
            assert(declined("anc")==length && t.actor()->actor()->location.position==reach->approach->contact);
            assert(!t.arkCommandPending() && t.heldItem("mousetrap")==1);
        }
        // Three releases before the next actor update, then three more
        // inside the protected gesture: the newest accepted one runs, and
        // neither a wall nor an unowned item is a message at all.
        assert(click(chest,"mousetrap")==Result::action && click(mailbox)==Result::action &&
               click(floor,"mousetrap",WorldButton::right)==Result::action);
        for(unsigned n=0;n<10 && pose()!="decline";++n)tick(t,1);
        assert(pose()=="decline" && t.playerSneaking() && t.heldItem("mousetrap")==1);
        assert(click(floor)==Result::walk && click(chest,"mousetrap")==Result::action &&
               click(mailbox,"mousetrap")==Result::action);
        assert(click({99999,0},"mousetrap")==Result::no_action && click(floor,"egg")==Result::no_action);
        assert(pose()=="decline" && !t.actor()->target() && !t.combineCommandPending());
        for(unsigned n=0;n<40 && !t.combineCommandPending();++n)tick(t,1);
        assert(t.combineCommandPending() && !t.lookCommandPending() && t.heldItem("mousetrap")==1);
        // The placement Use is protected too: the click waits, then runs.
        const auto started=[&]{return std::any_of(t.trace().begin(),t.trace().end(),
            [](const auto& row){return row.kind==TraceKind::combine_started;});};
        for(unsigned n=0;n<300 && !started();++n)tick(t,1);
        const auto placed=t.actor()->actor()->location.position;
        assert(started() && click(chest)==Result::action && click(floor)==Result::walk);
        for(unsigned n=0;n<200 && t.combineCommandPending();++n){
            assert(t.actor()->actor()->location.position==placed && !t.actor()->target());
            tick(t,1);
        }
        assert(t.heldItem("mousetrap")==0 && t.actor()->target() && !t.arkCommandPending());
        // Remote refusal on a fresh stage: the route first, then the gesture.
        assert(t.openStage("level_mail")==OpenStage::opened);
        h=HostMedia::bind(t,data,graphics,sound);
        tick(t,56);
        assert(click(chest)==Result::action);
        drain(t);
        const auto remote=h->worldPointerTarget(microwave,true);
        assert(remote.object=="kit/microwave" && click(microwave,"mousetrap")==Result::action && t.doorCommandPending());
        assert(declined("kit")==length);
        std::cout<<"SILENT_REFUSAL_OK floor+object+container+remote ticks="<<length<<" latest-of-three combine-buffer\n";
    }
    {
        // 440395 gives +15=1 only to the owner of an accepted use-with;
        // 473082 then posts sfx/illegal.wav when that owner is interrupted.
        constexpr Point chest{985,517},mailbox{1205,507};
        const auto cancel=[&](unsigned stage){
            RunSession t(data,false);
            assert(t.openStage("level_mail")==OpenStage::opened);
            auto h=HostMedia::bind(t,data,graphics,sound);
            tick(t,56);
            const auto click=[&](Point p,std::string_view item={}){return dispatchWorldPointer(t,*h,p,item).result;};
            const auto illegal=[&]{return std::count_if(t.soundRequests().begin(),t.soundRequests().end(),
                [](const auto& r){return r.exactMusic=="sfx/illegal.wav";});};
            assert(click(chest)==Result::action);
            tick(t,1);
            // 43f73b/43f8bf: a container and the hideout sound, a look does not.
            constexpr Point mum{780,448},wardrobe{694,497};
            assert(click(localFloor(t,*h,80))==Result::walk && illegal()==1);
            assert(click(wardrobe)==Result::action);
            tick(t,1);
            assert(t.hideCommandPending() && click(mum)==Result::action && illegal()==2);
            tick(t,1);
            assert(click(localFloor(t,*h,80))==Result::walk && illegal()==2);
            assert(click(chest)==Result::action);
            drain(t);
            assert(t.heldItem("mousetrap")==1 && illegal()==2);
            const auto silent=illegal();
            const auto floor=localFloor(t,*h,80);
            if(stage==0){ // refusal: another owner, no sound
                assert(click(Point{780,448},"mousetrap")==Result::action);
                tick(t,1);
                assert(click(floor)==Result::walk && illegal()==silent);
            }else if(stage==1){ // same room, before the placement
                assert(click(mailbox,"mousetrap")==Result::action && t.combineCommandPending());
                tick(t,1);
                assert(click(floor,"egg")==Result::no_action && illegal()==silent);
                assert(click(floor)==Result::walk && illegal()==silent+1 && !t.combineCommandPending());
                assert(t.soundRequests().back().logicFrame==t.sceneFrame());
            }else if(stage==2){ // finished: no interruption, no sound
                assert(click(mailbox,"mousetrap")==Result::action);
                drain(t);
                assert(t.heldItem("mousetrap")==0 && illegal()==silent);
                return;
            }else{
                assert(t.routeToAdjacentRoom("toi"));
                drain(t);
                assert(t.actor()->room()=="toi" && click(mailbox,"mousetrap")==Result::action && t.doorCommandPending());
                if(stage==3){ // the owner covers the walk to the door
                    assert(!t.inDoorPair() && illegal()==silent);
                    assert(click(Point{190,600})==Result::walk && illegal()==silent+1);
                }else{ // and the turn in the doorway
                    for(unsigned n=0;n<200 && !t.inDoorPair();++n)tick(t,1);
                    tick(t,3);
                    assert(t.inDoorPair() && illegal()==silent && click(Point{190,600})==Result::walk);
                    tick(t,1);
                    assert(illegal()==silent+1);
                }
                drain(t);
                assert(t.actor()->room()=="toi");
            }
            for(unsigned n=0;n<60;++n)tick(t,1);
            assert(t.heldItem("mousetrap")==1 && illegal()==silent+(stage==0?0:1));
        };
        for(unsigned stage=0;stage<5;++stage)cancel(stage);
        // 440f04 interrupts all of Woody's orders before 440f63 asks for the jingle.
        const auto capture=[&](std::uint32_t orderAt){
            RunSession t(data,true);
            assert(t.openStage("level_mail")==OpenStage::opened);
            auto h=HostMedia::bind(t,data,graphics,sound);
            tick(t,56);
            assert(dispatchWorldPointer(t,*h,chest).result==Result::action);
            drain(t);
            assert(dispatchWorldPointer(t,*h,{470,600}).result==Result::walk);
            while(!t.terminalReport() && t.sceneFrame()<1500){
                if(orderAt && t.sceneFrame()==orderAt)
                    assert(dispatchWorldPointer(t,*h,mailbox,"mousetrap").result==Result::action);
                t.advanceScene();
            }
            assert(t.terminalReport() && t.terminalReport()->notice.mode==nfh84::rules::Mode::caught);
            const auto at=t.sceneFrame();
            assert(t.combineCommandPending()==(orderAt!=0));
            const auto before=t.soundRequests().size();
            for(unsigned n=0;n<3 && t.soundRequests().size()==before;++n)t.advanceScene();
            std::vector<std::string> heard;
            for(auto i=before;i<t.soundRequests().size();++i)heard.push_back(t.soundRequests()[i].exactMusic);
            assert((heard==(orderAt?std::vector<std::string>{"sfx/illegal.wav","music/jingle_caught.mp3"}:
                                   std::vector<std::string>{"music/jingle_caught.mp3"})));
            return at;
        };
        const auto caughtAt=capture(0);
        assert(capture(caughtAt-3)==caughtAt);
        std::cout<<"COMBINE_CANCEL_OK floor+door+doorway+capture="<<caughtAt<<" container+hideout+use-with sound once, look+refusal+finish silent\n";
    }
    {
        // 475cc6 leaves the used hideout before any walk; 43fa50 keeps the
        // newest order while the Enter or Leave Use is protected.
        using Phase=nfh::b84::motion::HidePhase;
        constexpr Point chest{985,517},wardrobe{694,497};
        for(unsigned stage=0;stage<5;++stage){
            RunSession t(data,false);
            assert(t.openStage("level_mail")==OpenStage::opened);
            auto h=HostMedia::bind(t,data,graphics,sound);
            tick(t,56);
            const auto click=[&](Point p,std::string_view item={}){return dispatchWorldPointer(t,*h,p,item).result;};
            const auto near=localFloor(t,*h,60);
            const auto illegal=[&]{return std::count_if(t.soundRequests().begin(),t.soundRequests().end(),
                [](const auto& r){return r.exactMusic=="sfx/illegal.wav";});};
            assert(h->worldPointerTarget(wardrobe).object=="anc/wardrobe" && click(wardrobe)==Result::action);
            for(unsigned n=0;n<300 && t.hidePhase()==Phase::free;++n)tick(t,1);
            const auto spot=t.actor()->actor()->location.position;
            assert(t.hideCommandPending() && t.hidePhase()!=Phase::inside);
            if(stage==0){ // two orders inside the Enter Use, then a worthless one
                assert(click(near)==Result::walk && click(chest)==Result::action);
                assert(click({99999,0})==Result::no_action && click(near,"egg")==Result::no_action);
            }else if(stage==1){ // the hideout again: only out
                assert(click(wardrobe)==Result::action);
            }else{
                for(unsigned n=0;n<100 && t.hideCommandPending();++n)tick(t,1);
                tick(t,30);
                assert(t.hidePhase()==Phase::inside && click(near,"egg")==Result::no_action && !t.hideCommandPending());
                assert(click(stage!=3?chest:Point{190,600})==(stage!=3?Result::action:Result::walk));
                if(stage==3){ // and the Leave Use keeps the newest order as well
                    tick(t,3);
                    assert(click(chest)==Result::action && click(Point{190,600})==Result::walk);
                }else if(stage==4){ // which interrupts the order for the chest
                    tick(t,3);
                    assert(click(wardrobe)==Result::action && click(Point{190,600})==Result::walk && illegal()==0);
                }
            }
            bool inside=stage>1;
            for(unsigned n=0;n<200 && (!inside || t.hidePhase()!=Phase::free);++n){
                inside=inside || t.hidePhase()==Phase::inside || !t.hideCommandPending();
                assert(!t.arkCommandPending() && !t.doorCommandPending() && t.actor()->room()=="anc");
                tick(t,1);
            }
            assert(inside && t.hidePhase()==Phase::free);
            for(unsigned n=0;n<400;++n)tick(t,1);
            assert(t.hidePhase()==Phase::free && !t.hideCommandPending());
            assert(t.heldItem("mousetrap")==(stage==0 || stage==2?1:0));
            assert(t.actor()->room()==(stage>=3?"toi":"anc") && illegal()==(stage==4?1:0));
            if(stage==1)assert(std::abs(t.actor()->actor()->location.position.x-spot.x)<60);
        }
        std::cout<<"HIDE_ORDERS_OK enter+inside+leave keep the newest order, always outside first\n";
    }
    {
        // 436c74: same logical room and no 0x04 on either. Tiptoeing is no
        // excuse, the wardrobe and a doorway are, until they are over.
        using Phase=nfh::b84::motion::HidePhase;
        enum class Way {stand,sneak,hide,doorway};
        const auto meet=[&](Way way){
            RunSession t(data,true);
            assert(t.openStage("level_mail")==OpenStage::opened);
            auto h=HostMedia::bind(t,data,graphics,sound);
            tick(t,56);
            const auto click=[&](Point p,WorldButton b=WorldButton::left){
                const auto r=dispatchWorldPointer(t,*h,p,{},b).result;assert(r==Result::action || r==Result::walk);};
            const auto beside=[&]{return t.mailNeighbor()->actor.room=="anc";};
            bool sneaking=false; // on the last tick before the meeting
            if(way==Way::hide)click({694,497});
            else if(way==Way::doorway)click({190,600});
            for(unsigned n=0;n<600 && !t.terminalReport() && !((way==Way::hide || way==Way::doorway) && beside());++n){
                if(way==Way::sneak && t.sceneFrame()==212)click(localFloor(t,*h,150),WorldButton::right);sneaking=t.playerSneaking();
                t.advanceScene();
            }
            if(way==Way::hide){
                assert(t.hidePhase()==Phase::inside);
                tick(t,10);
                assert(beside());
                click({694,497});
                while(!t.terminalReport()){assert(beside() && t.sceneFrame()<400);t.advanceScene();}
                assert(t.hidePhase()==Phase::free);
            }else if(way==Way::doorway){
                assert(t.actor()->room()=="toi" && !t.terminalReport());
                click({510,600});
                bool passing=false;
                while(!t.terminalReport()){
                    passing=passing || t.inDoorPair();
                    assert(beside() && t.sceneFrame()<400);
                    t.advanceScene();
                }
                assert(passing && t.actor()->room()=="anc");
            }else if(way==Way::sneak)assert(sneaking);;
            assert(t.terminalReport() && t.terminalReport()->notice.mode==nfh84::rules::Mode::caught);
            return t.sceneFrame();
        };
        const auto stood=meet(Way::stand);
        assert(meet(Way::sneak)==stood);
        const auto hid=meet(Way::hide),passed=meet(Way::doorway);
        assert(hid>stood && passed>stood);
        std::cout<<"MEETING_OK stand=sneak="<<stood<<" leaves-wardrobe="<<hid<<" leaves-doorway="<<passed<<"\n";
    }
    auto m=bind("level_peep");
    assert(m->worldPointerTarget({-1,200}).status==Status::none);
    assert(m->worldPointerTarget({3526,200}).status==Status::none);
    assert(m->worldPointerTarget({3370,290}).object=="room3/room2");
    assert(m->worldPointerTarget({3500,280}).status==Status::none);
    assert(m->worldPointerTarget({3500,280},true).status==Status::illegal);
    assert(dispatchWorldPointer(s,*m,{3500,280},"egg").result==Result::illegal);
    auto floor=m->worldPointerTarget({2100,380});
    assert(floor.status==Status::floor && floor.room=="room1" && floor.local.x==757 &&
           floor.local.y==420 && floor.hotspot.x==347 && floor.hotspot.y==410);
    assert(dispatchWorldPointer(s,*m,{2100,380},"egg").result==Result::no_action);
    assert(!s.doorCommandPending());
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    assert(s.actor()->room()=="room3" && s.data().observedRoom()->name=="room3");
    tick(s,1);
    assert(s.playerSneaking());
    const auto floorBusy=[&]{return s.doorCommandPending() || (s.actor() && s.actor()->target());};
    for(unsigned n=0;n<1000 && floorBusy();++n){
        tick(s,1);
        if(floorBusy())assert(s.playerSneaking());
    }
    assert(!floorBusy() && s.actor()->room()=="room1" && !s.playerSneaking());
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{757,420}));
    // A remote door with a wall below the pixel is roomGoto, not use-door.
    const auto remote=m->worldPointerTarget({3370,290});
    assert(remote.status==Status::roomGoto && remote.room=="room3" && remote.object.empty());
    assert(m->worldPointerTarget({3370,290},true).object=="room3/room2");
    assert(dispatchWorldPointer(s,*m,{3370,290}).result==Result::walk);
    drain(s);
    assert(s.actor()->room()=="room3");
    assert((s.actor()->actor()->location.position==s.trace().back().position.value()));
    assert(s.trace().back().kind==TraceKind::door_committed);

    // Start from the same clock phase, not after the neighbor has moved
    // through the test corridor during a previous replay.
    m=bind("level_peep");
    // The final floor leg owns its pace; a later left click can replace it.
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    for(unsigned n=0;n<500 && (!s.actor() || s.actor()->room()!="room1" ||
                              s.doorCommandPending());++n)tick(s,1);
    assert(s.actor() && s.actor()->room()=="room1" && s.actor()->target() && s.playerSneaking());
    assert(s.clickWalk({500,0}));
    tick(s,1);
    assert(!s.playerSneaking());
    m=bind("level_peep");

    // Replacing a scene in the middle of a pair destroys the route as well.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    auto retired=std::move(m);
    m=bind("level_peep");
    assert(dispatchWorldPointer(s,*retired,{2100,380}).result==Result::unavailable);
    assert(s.actor()->room()=="room3" && !s.doorCommandPending());
    tick(s,8);
    assert(s.actor()->room()=="room3" && !s.actor()->target() && !s.playerSneaking());
    m=bind("level_peep");
    // On approach there is no active pair to reverse. Cancel the actual
    // pending route without opening a door or changing rooms.
    assert(dispatchWorldPointer(s,*m,{2100,380},{},WorldButton::right).result==Result::walk);
    assert(s.doorCommandPending() && !s.inDoorPair());
    const auto old=s.actor()->target();
    assert(dispatchWorldPointer(s,*m,{3500,395},"egg").result==Result::no_action);
    assert(s.doorCommandPending() && s.actor()->target()==old);
    assert(dispatchWorldPointer(s,*m,{3500,395}).result==Result::walk);
    assert(!s.doorCommandPending() && s.actor()->room()=="room3" && !s.playerSneaking());
    drain(s);
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{379,420}));
    assert(std::none_of(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_pair_started;}));
    m=bind("level_peep");

    // A replacement floor click supersedes the older multi-room route
    // but waits for both departure/arrival reservations to be released.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    assert(s.doorCommandPending() && !s.inDoorPair());
    const Point one{3040,380},last{3150,380};
    assert(m->worldPointerTarget(one).status==Status::floor && m->worldPointerTarget(one).room=="room2");
    assert(m->worldPointerTarget(last).status==Status::floor && m->worldPointerTarget(last).room=="room2");
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor() && s.data().observedRoom()->name=="room3");
    assert(s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    assert(dispatchWorldPointer(s,*m,one).result==Result::walk);
    tick(s,1); // retained across ticks; a fresh pair then supersedes it
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,one).result==Result::walk);
    assert(dispatchWorldPointer(s,*m,last,{},WorldButton::right).result==Result::walk);
    // Invalid releases cannot overwrite a valid buffer.
    assert(dispatchWorldPointer(s,*m,one,"egg").result==Result::no_action);
    assert(dispatchWorldPointer(s,*m,{99999,0}).result==Result::no_action);
    assert(s.inDoorPair() && s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    for(unsigned n=0;n<80 && s.inDoorPair();++n)tick(s,1);
    assert(s.actor() && s.actor()->room()=="room2" && !s.doorCommandPending());
    assert(!s.doorBusy("room3/room2") && !s.doorBusy("room2/room3"));
    assert((s.actor()->target()==nfh::b84::routing::Point{398,420}));
    tick(s,1);
    assert(s.playerSneaking());
    drain(s);
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{398,420}));
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==1);
    m=bind("level_peep");
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    // A roomless Woody has no same-room door override. A retained
    // room-only click toward the arrival ends at the first exit.
    const auto finish=m->worldPointerTarget({3320,290});
    assert(finish.status==Status::roomGoto && finish.room=="room2" && finish.object.empty());
    assert(dispatchWorldPointer(s,*m,{3320,290}).result==Result::walk);
    assert(s.doorBusy("room3/room2") && s.doorBusy("room2/room3"));
    drain(s);
    assert(s.actor()->room()=="room2" && !s.doorBusy("room3/room2") && !s.doorBusy("room2/room3"));
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==1);

    const auto reverse=[&](HostMedia& h, Point to,Point back,std::string_view origin,
                           const std::string& outName,const std::string& inName,int duration){
        assert(dispatchWorldPointer(s,h,to).result==Result::walk);
        for(unsigned n=0;n<150 && !s.inDoorPair();++n)tick(s,1);
        assert(s.inDoorPair() && !s.actor());
        const auto first=s.sceneFrame();
        tick(s,5);
        assert(s.inDoorPair() && s.data().observedRoom()->name==origin);
        assert(s.doorBusy(outName) && s.doorBusy(inName));
        const auto activation=s.activations().size();
        assert(dispatchWorldPointer(s,h,back).result==Result::walk);
        assert(s.doorBusy(outName) && s.doorBusy(inName));
        tick(s,1);
        assert(s.inDoorPair() && s.doorBusy(outName) && s.doorBusy(inName));
        assert(s.data().observedRoom()->name==origin && s.sceneFrame()==first+6);
        const auto proofBegin=s.activations().begin()+activation;
        const auto out=std::u16string(outName.begin(),outName.end());
        const auto in=std::u16string(inName.begin(),inName.end());
        assert(std::any_of(proofBegin,s.activations().end(),[&](const auto& a){
            return a.logicFrame==first+5 && a.packet.object==out && a.packet.animation==u"ms" && a.packet.frame==0;
        }));
        assert(std::any_of(proofBegin,s.activations().end(),[&](const auto& a){
            return a.logicFrame==first+6 && a.packet.object==out && a.packet.animation==u"woody_leave" && a.packet.frame==duration-6;
        }));
        assert(std::any_of(proofBegin,s.activations().end(),[&](const auto& a){
            return a.logicFrame==first+6 && a.packet.object==in && a.packet.animation==u"woody_enter" && a.packet.frame==duration-6;
        }));
        drain(s);
        assert(s.actor()->room()==origin && !s.doorBusy(outName) && !s.doorBusy(inName));
        assert(std::count_if(s.trace().begin(),s.trace().end(),
            [](const auto& r){return r.kind==TraceKind::door_committed;})==1);
        assert(std::count_if(s.trace().begin(),s.trace().end(),
            [](const auto& r){return r.kind==TraceKind::door_pair_started;})==2);
    };

    m=bind("level_peep");
    reverse(*m,{2100,380},{3500,280},"room3","room3/room2","room2/room3",24);
    auto reverseMail=bind("level_mail");
    reverse(*reverseMail,{1170,339},{1100,600},"anc","anc/kit","kit/anc",25);
    auto reverseSofa=bind("level_sofa");
    reverse(*reverseSofa,{1170,339},{1100,600},"anc","anc/kit","kit/anc",25);

    // Stock toilet pair uses unequal baked-Woody clips. At an immediate
    // reverse, shared logical start 23 is greater than the short enter's
    // 16 frames. Repainting must show the bare registered terminal frame,
    // not rewind to frame 0 while the opposite long leave shows Woody.
    const auto visualReverse=[&](HostMedia& h,bool turnTwice){
        namespace sr=nfh::b84::scene_render;
        const Point toilet{190,600},hall{510,600};
        const auto floor=h.worldPointerTarget(toilet);
        assert(floor.room=="toi" && floor.status==Status::floor);
        assert(dispatchWorldPointer(s,h,toilet).result==Result::walk);
        for(unsigned n=0;n<150 && !s.inDoorPair();++n)tick(s,1);
        assert(s.inDoorPair() && !s.actor());
        const auto sync=[&]{const auto loaded=h.synchronize(sr::Alpha::straight);assert(loaded && *loaded);};
        std::vector<std::uint8_t> pixels(1428u*736u*4u);
        sr::PlaybackDraw pass{true,{0,-104},{1428,736},
            {pixels.data(),pixels.size(),0,1428*4},{0,0,1428,736}};
        const auto frame=[](const sr::PlaybackPass& draw,std::string_view name)->const sr::PlaybackFrame& {
            const auto v=std::find_if(draw.frames.begin(),draw.frames.end(),[&](const auto& f){return f.instance==name;});
            assert(v!=draw.frames.end());
            return *v;
        };
        sync();
        const auto original=h.draw(pass);
        assert(original && *original && frame(*original,"anc/toi").frame &&
               frame(*original,"anc/toi").frame->clip=="woody_enter" && frame(*original,"anc/toi").frame->index==0);
        const auto now=s.sceneFrame();
        const auto last=s.activations().size();
        assert(dispatchWorldPointer(s,h,hall).result==Result::walk);
        assert(dispatchWorldPointer(s,h,hall,{},WorldButton::right).result==Result::walk);
        tick(s,1);
        assert(s.inDoorPair() && s.sceneFrame()==now+1);
        assert(std::count_if(s.activations().begin()+last,s.activations().end(),[](const auto& a){
            return a.reverseDoorEnter && a.packet.object==u"toi/anc" &&
                   a.packet.animation==u"woody_enter" && a.packet.frame==23;
        })==1);
        sync();
        pass.advance=false;
        for(bool advance:{false,true,false}){
            pass.advance=advance;
            const auto picture=h.draw(pass);
            assert(picture && *picture);
            const auto& shortEnter=frame(*picture,"toi/anc");
            const auto& longLeave=frame(*picture,"anc/toi");
            const auto& woody=frame(*picture,"woody");
            assert(shortEnter.frame && shortEnter.frame->clip=="woody_enter" && shortEnter.frame->index==15);
            assert(shortEnter.queued && shortEnter.media==sr::MediaError::none && shortEnter.member=="doorright/w_enter_0000.tga");
            assert(!shortEnter.progressed && longLeave.frame && longLeave.frame->clip=="woody_leave" && longLeave.queued);
            if(advance)assert(longLeave.frame->index==23 && longLeave.member=="doorleft/w_enter_0001.tga");
            assert(woody.binding==sr::DrawBindError::roomless && !woody.queued && !woody.frame);
            assert(std::none_of(picture->cues.begin(),picture->cues.end(),[](const auto& cue){return cue.instance=="toi/anc";}));
        }
        // Without the explicit reverse tag, the native rewind stays exact.
        const auto xml=s.data().levelData().read("generic/anims.xml");
        const auto media=sr::AnimationMedia::parse(std::string(xml.begin(),xml.end()));
        sr::AnimationClock native;
        assert(native.activate(media,"doorright","woody_enter",23)==sr::ActivationError::none);
        assert(!native.current().index && native.render_pass(true).index==0);
        if(turnTwice){
            const auto repeated=s.activations().size();
            assert(dispatchWorldPointer(s,h,toilet).result==Result::walk);
            tick(s,1);
            assert(s.inDoorPair() && s.sceneFrame()==now+2);
            assert(std::count_if(s.activations().begin()+repeated,s.activations().end(),[](const auto& a){
                return a.reverseDoorEnter && a.packet.object==u"anc/toi" && a.packet.frame==0;
            })==1);
            sync();
            pass.advance=true;
            const auto undo=h.draw(pass);
            assert(undo && *undo && !frame(*undo,"woody").queued);
            assert(frame(*undo,"anc/toi").frame->index==0 && frame(*undo,"toi/anc").frame->index==0);
        }else{
            tick(s,1);
            sync();
            pass.advance=true;
            const auto follow=h.draw(pass);
            assert(follow && *follow);
            const auto& quiet=frame(*follow,"toi/anc");
            const auto& visible=frame(*follow,"anc/toi");
            assert(quiet.frame && quiet.frame->index==15 && quiet.member=="doorright/w_enter_0000.tga");
            assert(quiet.queued && !quiet.progressed && visible.frame && visible.frame->index==24);
            assert(!frame(*follow,"woody").queued);
        }
        drain(s);
        assert(s.actor()->room()==(turnTwice?"toi":"anc") && !s.doorBusy("anc/toi") && !s.doorBusy("toi/anc"));
        assert(std::count_if(s.trace().begin(),s.trace().end(),
            [](const auto& r){return r.kind==TraceKind::door_committed;})==1);
    };
    auto visualMail=bind("level_mail");
    visualReverse(*visualMail,false);
    auto visualSofa=bind("level_sofa");
    visualReverse(*visualSofa,true);

    m=bind("level_peep");
    // The buffered object is selected while there is no visible Woody.
    // The ordinary real-world route starts from the committed door exit.
    assert(dispatchWorldPointer(s,*m,{2100,380}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{450,545}).result==Result::action);
    assert(s.heldItem("egg")==0);
    drain(s);
    assert(s.actor()->room()=="ancy" && s.sceneFrame()==347 && s.heldItem("egg")==1);
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==4);
    m=bind("level_peep");
    scene_media::SceneCamera camera;
    assert(camera.bindScene({800,512},s.data().active()->layout,*s.data().observedRoom()));
    camera.inspect({2726,0});
    camera.pointer(Point{1,599});
    for(int i=0;i<60;++i)camera.advance(32);
    camera.clearInput();
    const auto projected=camera.worldPoint({450,321});
    assert(projected && projected->x==450 && projected->y==545);
    const auto ark=m->worldPointerTarget(*projected);
    assert(ark.status==Status::object && ark.room=="ancy" && ark.object=="anc/ark");
    assert(dispatchWorldPointer(s,*m,*projected,"superglue").result==Result::no_action);
    assert(!s.doorCommandPending() && s.heldItem("egg")==0);
    assert(dispatchWorldPointer(s,*m,*projected).result==Result::action);
    camera.arrow(scene_media::SceneCamera::Arrow::right,true);
    for(int i=0;i<60;++i)camera.advance(32);
    assert(camera.adjustment().x==-2726);
    drain(s);
    assert(s.actor()->room()=="ancy" && s.sceneFrame()==347 && s.heldItem("egg")==1);
    assert(std::count_if(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_committed;})==4);
    // Verified Peep scene: a remote held action must persist its named
    // target, consume inventory only through the usual installation path.
    for(unsigned i=0;i<1000 && s.stockNeighbor()->actor.room!="room1";++i)tick(s,1);
    const auto couch=m->worldPointerTarget({670,310},true);
    assert(couch.status==Status::object && couch.room=="lir" && couch.object=="lir/sofa");
    const auto livingFloor=m->worldPointerTarget({700,385});
    assert(livingFloor.status==Status::floor && livingFloor.room=="lir");
    assert(dispatchWorldPointer(s,*m,{700,385}).result==Result::walk);
    for(unsigned n=0;n<80 && !s.inDoorPair();++n)tick(s,1);
    assert(s.inDoorPair() && !s.actor());
    assert(dispatchWorldPointer(s,*m,{670,310},"fartbag").result==Result::action);
    assert(s.heldItem("fartbag")==1 && s.inDoorPair());
    drain(s);
    assert(s.heldItem("fartbag")==0 && s.actor()->room()=="lir");

    auto mail=bind("level_mail");
    const auto microwave=mail->worldPointerTarget({917,199});
    assert(microwave.room=="kit" && microwave.object=="kit/microwave");
    assert(dispatchWorldPointer(s,*mail,{917,199},"egg").result==Result::no_action);
    assert(!s.doorCommandPending() && s.actor()->room()=="anc");
    // Replay the authored Mail hide/wait window by clicks. The next
    // two scenes test an actual remote take, not just hover classification.
    const auto worldAction=[&](HostMedia& h, Point pt,std::string_view item={}){
        const auto row=dispatchWorldPointer(s,h,pt,item);
        assert(row.result==Result::action);
        drain(s);
    };
    worldAction(*mail,{985,517});
    worldAction(*mail,{1205,507},"mousetrap");
    worldAction(*mail,{780,448},"marker");
    worldAction(*mail,{694,497});
    // Re-emerge after the neighbor has left the hall.
    while(s.sceneFrame()<513)tick(s,1);
    worldAction(*mail,{694,497});
    worldAction(*mail,{1270,220});
    assert(s.actor()->room()=="kit" && s.heldItem("egg")==1);
    worldAction(*mail,{917,215},"egg");
    assert(s.heldItem("egg")==0);

    auto sofa=bind("level_sofa");
    const auto sofaHit=sofa->worldPointerTarget({444,225});
    assert(sofaHit.status==Status::object && sofaHit.room=="lir" && sofaHit.object=="lir/sofa");
    worldAction(*sofa,{1270,220});
    assert(s.actor()->room()=="kit" && s.heldItem("egg")==1);
    worldAction(*sofa,{917,215},"egg");
    assert(s.sceneFrame()==196 && s.heldItem("egg")==0);
    // Diagnostic Pie is a deterministic second-actor fixture. Submit
    // normal world coordinates while Woody waits on the neighbor's lease.
    assert(s.openDiagnosticPie()==OpenStage::opened);
    auto pie=HostMedia::bind(s,data,graphics,sound);
    assert(pie);
    while(s.sceneFrame()<100)tick(s,1);
    assert(s.walkToInteraction("anc/kit"));
    while(s.sceneFrame()<443)tick(s,1);
    assert(!s.pieNeighbor()->actor.room && s.doorBusy("anc/kit"));
    assert(s.routeToAdjacentRoom("kit"));
    tick(s,2);
    assert(s.doorCommandPending() && !s.inDoorPair() &&
           s.actor()->actor()->animation=="ms3" && !s.actor()->target());
    assert(dispatchWorldPointer(s,*pie,{1100,600}).result==Result::walk);
    assert(!s.doorCommandPending() && s.actor()->room()=="anc" &&
           s.doorBusy("anc/kit") && s.doorBusy("kit/anc"));
    tick(s,1);
    assert(s.doorBusy("anc/kit") && s.doorBusy("kit/anc"));
    assert(std::none_of(s.trace().begin(),s.trace().end(),
        [](const auto& t){return t.kind==TraceKind::door_pair_started;}));
    for(const bool kitchen:{false,true}){
        RunSession t(data,false); // Observe the producer, independent of catch timing.
        assert(t.openStage("level_mail")==OpenStage::opened);
        auto h=HostMedia::bind(t,data,graphics,sound);
        assert(h && h->hasGraphicsArchive() && h->hasSoundArchive());
        tick(t,56);
        const auto click=[&](Point p,std::string_view item={},WorldButton b=WorldButton::left){
            return dispatchWorldPointer(t,*h,p,item,b).result;
        };
        constexpr Point dish{86,546},paper{298,506},toilet{246,486};
        assert(h->worldPointerTarget(dish).object=="toi/soapbracket");
        assert(click(dish)==Result::action);
        drain(t);
        assert(t.actor()->room()=="toi" && t.heldItem("soap")==1);
        const Point floor=kitchen?Point{886,286}:Point{126,558};
        const auto w=h->worldPointerTarget(floor,true);
        const auto at=kitchen?nfh::b84::routing::Point{347,410}:nfh::b84::routing::Point{496,420};
        assert(w.status==Status::floor && w.local.x!=at.x &&
               (w.room==(kitchen?"kit":"toi")) && w.hotspot.x==at.x && w.hotspot.y==at.y);
        const auto key=kitchen?"kit/groundsoap":"toi/groundsoap";
        const auto record=[&](std::string_view name){
            const auto rs=t.drawRecords();
            const auto row=std::find_if(rs.begin(),rs.end(),[&](const auto& r){return r.name==name;});
            assert(row!=rs.end());return *row;
        };
        const auto events=[&]{return std::count_if(t.soundRequests().begin(),t.soundRequests().end(),
            [](const auto& a){return a.event==0u;});};
        const auto before=record(key);
        const auto count=events();
        assert(!before.active && !before.room && !before.gfxOrder);
        assert(click(floor,"soap",WorldButton::right)==Result::action);
        for(unsigned n=0;n<350 && std::none_of(t.trace().begin(),t.trace().end(),
                  [](const auto& row){return row.kind==TraceKind::combine_started;});++n){
            assert(t.heldItem("soap")==1 && !record(key).active);
            tick(t,1);
        }
        assert(t.actor()->room()==w.room && t.actor()->actor()->location.position==at &&
               t.combineCommandPending() && t.heldItem("soap")==1 && t.playerSneaking());
        assert(events()==count && !record(key).active && t.activeWrongThought().empty());
        assert(std::any_of(t.activations().begin(),t.activations().end(),[](const auto& a){
            return a.packet.object==u"woody" && a.packet.animation==u"laydown";
        }));
        tick(t,3);
        assert(t.heldItem("soap")==1 && !record(key).active);
        tick(t,1);
        const auto after=record(key);
        assert(!t.combineCommandPending() && t.heldItem("soap")==0 && events()==count+1 &&
               after.id==before.id && after.incarnation==before.incarnation+1 &&
               after.active && after.room==w.room && after.point==at &&
               after.layer==1 && after.animation==u"ms" && after.gfxOrder && t.mailNeighbor()->points==0);
        const auto update=h->synchronize(nfh::b84::scene_render::Alpha::straight);
        assert(update && *update);
        assert(click(floor,"soap")==Result::no_action);
        if(kitchen)continue;
        assert(h->worldPointerTarget(paper).object=="toi/paperbracket" && click(paper)==Result::action);
        drain(t);
        assert(t.heldItem("toiletpaper")==1);
        const auto old=record("toi/toilet"), newTemplate=record("toi/toiletstuffed");
        assert(old.active && old.layer==2 && !newTemplate.active);
        assert(h->worldPointerTarget(toilet,true).object=="toi/toilet" && click(toilet,"toiletpaper")==Result::action);
        drain(t);
        const auto replacement=record("toi/toiletstuffed");
        assert(!record("toi/toilet").active && replacement.id==newTemplate.id &&
               replacement.incarnation==newTemplate.incarnation+1 && replacement.active &&
               replacement.room=="toi" && (replacement.point==nfh::b84::routing::Point{0,0}) &&
               replacement.layer==1 && replacement.gfxOrder && replacement.animation==u"ms" &&
               t.heldItem("toiletpaper")==0 && events()==count+2 && t.mailNeighbor()->points==0);
        assert(click(toilet,"toiletpaper")==Result::no_action);
    }
    std::cout<<"MAIL_PRODUCERS_OK local+remote authored floor hotspots, real inventory, laydown timing, replacement+event, no award\n";
    std::cout<<"WORLD_POINTER_OK multi-hop=4 take=347 combine=1 floor=sneak wall=room-only rebind=1 mouse+arrow=1 remote-fridge=mail,sofa door-buffer=1 native-reverse=peep,mail,sofa approach-cancel=peep,pie visual-fast-reverse=mail,sofa\n";
}
