#include "run_session.hpp"
#include "peep_scene_records.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error The Peep verification requires enabled assertions.
#endif

int main(int argc,char** argv){
    if(argc!=2)return 2;
    using namespace nfh::rebuild;
    using nfh84::peep::RecipeSet;
    using nfh84::peep::Status;
    RunSession s{std::filesystem::path(argv[1])};
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto doors=LiveDoors::load(s.data().active()->layout);
    assert(doors && doors->active("room3/room2","room3") && !doors->active("room3/room2","room2"));
    assert(!doors->active("kit/anc","kit"));
    assert(doors->reserve("room3/room2","room2/room3",1));
    assert(!doors->reserve("room2/room3","room3/room2",2));
    assert(!doors->release("room3/room2","room2/room3",2));
    assert(doors->busy("room3/room2") && doors->busy("room2/room3"));
    assert(doors->release("room3/room2","room2/room3",1));
    assert(!doors->busy("room3/room2") && !doors->busy("room2/room3"));
    const auto defs=[&](const char* path) {
        const auto bytes=s.data().levelData().read(path);
        return nfh84::assets::parseObjectsXml(std::string(bytes.begin(),bytes.end()));
    };
    auto world=PeepSceneRecords::build(s.data().active()->layout,defs("generic/objects.xml"),defs("level_peep/objects.xml"));
    assert(world);
    const auto* normal=world->find("kit/binoculars");
    const auto* glued=world->find("kit/binoculars_glue");
    assert(normal && normal->active && normal->point && normal->room=="room1" && glued && !glued->active);
    const auto origin=normal->point;
    assert(world->installGlue("room1",{0,0}));
    assert(!normal->active && normal->room=="room1" && normal->point==origin);
    assert(glued->layer==1 && glued->animation==u"ms");
    assert(glued->active && glued->incarnation==1 && !world->retireGlue(glued->id,0));
    assert(world->retireGlue(glued->id,glued->incarnation) && !glued->active && glued->room=="room1");
    using Trap=PeepSceneRecords::Trap;
    const auto* sofa=world->find("lir/sofa"),*bagged=world->find("lir/sofa_fartbag");
    assert(sofa && bagged && sofa->active && !bagged->active);
    assert(world->placeVariant(Trap::sofa,"lir",{0,0}));
    assert((bagged->point==nfh::b84::routing::Point{0,0} && !sofa->active));
    assert(!world->restoreVariant(Trap::sofa,sofa->id,0,bagged->id,0,u"ms"));
    assert(world->restoreVariant(Trap::sofa,sofa->id,0,bagged->id,1,u"ms"));
    assert((sofa->active && sofa->point==nfh::b84::routing::Point{330,-47} && !bagged->active));
    const auto* tv=world->find("lir/tv"),*twisted=world->find("lir/twistedantenna");
    assert(tv && twisted && world->placeVariant(Trap::antenna,"lir",{0,0}));
    assert((twisted->point==nfh::b84::routing::Point{522,-65} && twisted->layer==3 && twisted->animation==u"ms"));
    assert(world->restoreVariant(Trap::antenna,tv->id,0,twisted->id,1,u"ms",1));
    assert((tv->active && tv->point==nfh::b84::routing::Point{522,-65} && tv->layer==1));
    assert(s.peepRecipeSet()==RecipeSet::providedArchive);
    assert(s.actor() && s.actor()->availability()==ActorBindStatus::no_pose);
    assert(s.startupPending() && s.sceneFrame()==0);
    for(unsigned i=0;i<32;++i) {
        assert(!s.advanceWalkOnce());
        assert(s.startupPending() && s.sceneFrame()==i+1);
    }
    assert(!s.advanceWalkOnce());
    assert(!s.startupPending() && s.sceneFrame()==33 && s.actor()->availability()==ActorBindStatus::ready);
    const auto frozen=s.drawRecords();
    const auto liveWoody=std::find_if(frozen.begin(),frozen.end(),[](const auto& r){return r.name=="woody";});
    assert(liveWoody!=frozen.end() && liveWoody->active && liveWoody->room=="room3" && liveWoody->animation==u"start");
    std::vector<std::u16string> woodyClips;
    for(const auto& event:s.activations())if(event.packet.object==u"woody" && event.packet.animation)
        woodyClips.push_back(*event.packet.animation);
    assert((woodyClips==std::vector<std::u16string>{u"ms2",u"decline",u"ms2",u"start"}));
    assert(s.actor()->room()=="room3" && s.actor()->actor()->animation=="start");
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{364,375}));
    assert(s.edgeWalk(true));
    assert(s.advanceWalkOnce() && s.sceneFrame()==34);
    assert(!s.walkToInteraction("room3/room2")); // One scheduled job at a time.
    for(unsigned i=0;i<80 && s.actor()->target();++i)assert(s.advanceWalkOnce());
    assert(!s.actor()->target());
    assert(!s.walkToInteraction("kit/binoculars")); // Same live room, not object ID prefix.
    assert(s.inspectRoom("room1"));
    assert(!s.walkToInteraction("kit/binoculars")); // Inspecting a room is not relocation.
    assert(s.inspectRoom("room3"));
    assert(s.walkToInteraction("room3/room2"));
    for(unsigned i=0;i<80 && s.actor()->target();++i)assert(s.advanceWalkOnce());
    assert(!s.actor()->target() && s.actor()->room()=="room3");
    assert((s.actor()->actor()->location.position==nfh::b84::routing::Point{282,413}));

    const auto arkReach=s.authoredReach("anc/ark","woody");
    assert(arkReach && arkReach->approach && arkReach->approach->room=="ancy");
    assert((arkReach->approach->contact==nfh::b84::routing::Point{122,382}));
    namespace ark=nfh84::peep::ark;
    assert(s.openPeepArk({})->status==ark::Status::waiting);
    assert(s.advancePeepArk(ark::Signal::takeFinished)->status==ark::Status::rejected);
    const auto reach=s.authoredReach("kit/binoculars","woody");
    assert(reach && reach->approach && reach->approach->room=="room1");
    assert((reach->approach->contact==nfh::b84::routing::Point{1573,416}));
    assert(s.submitPeep({"kit/binoculars","combine","bin"})->status==Status::rejected);
    assert(s.submitPeep({"kit/binoculars","combine","superglue"})->status==Status::waiting);
    assert(s.submitPeep({"kit/binoculars","present",{}})->status==Status::observed);
    assert(s.submitPeep({"kit/binoculars_glue","absent",{}})->status==Status::observed);
    assert(s.submitPeep({"superglue","present",{}})->status==Status::observed);
    // Deliberately only prove a request is emitted for the authored action,
    // not that the player acquired a real item or reached the live target.
    const auto request=s.submitPeep({"kit/binoculars","combine","superglue"});
    assert(request && request->status==Status::interaction && request->count==1 &&
           request->events[0].kind==nfh84::peep::Kind::approach);
    std::cout<<"REAL_PEEP_RECIPE_OK superglue contact=room1:1573/416 pending actual approach\n";

    RunSession travel{std::filesystem::path(argv[1])};
    assert(travel.openStage("level_peep")==OpenStage::opened);
    assert(travel.stockNeighbor() && travel.stockNeighbor()->actor.room=="lir" && travel.stockNeighbor()->actor.animation==u"ms2");
    assert((travel.stockNeighbor()->actor.position==nfh::b84::routing::Point{167,429}));
    assert(!travel.useNamedDoor("room3/room2"));
    for(unsigned i=0;i<33;++i)travel.advanceWalkOnce();
    assert(!travel.useNamedDoor("room2/room1"));
    assert(!travel.useNamedArk() && travel.heldItem("superglue")==0);
    assert(!travel.combineNamed("kit/binoculars","superglue"));
    using nfh::b84::routing::Point;
    const auto go=[&](std::string_view door,std::string_view next,Point exit,unsigned delay){
        const auto first=travel.trace().size();
        assert(travel.useNamedDoor(door));
        assert(!travel.useNamedDoor(door) && !travel.clickWalk({111,222}) && !travel.inspectRoom("room1"));
        unsigned roomless=0;
        for(unsigned i=0;i<512 && travel.doorCommandPending();++i) {
            travel.advanceWalkOnce();
            if(travel.inDoorPair()){assert(!travel.actor() && travel.doorBusy(door));++roomless;}
        }
        assert(roomless==delay && !travel.doorCommandPending() && !travel.doorBusy(door));
        assert(travel.actor() && travel.actor()->room()==next && travel.actor()->actor()->location.position==exit);
        std::optional<std::uint32_t> started,committed;
        for(std::size_t i=first;i<travel.trace().size();++i){
            const auto& row=travel.trace()[i];
            if(row.kind==TraceKind::door_pair_started){assert(!started);started=row.frame;assert(row.position==exit);}
            if(row.kind==TraceKind::door_committed){assert(!committed);committed=row.frame;assert(row.position==exit);}
        }
        assert(started && committed && *committed-*started==delay);
    };
    go("room3/room2","room2",{518,420},24);
    go("room2/room1","room1",{1570,415},24);
    assert(!travel.combineNamed("kit/binoculars","superglue") && !travel.installedBinoculars());
    go("room1/room4","room4",{1237,370},26);
    go("fro/anc","ancy",{825,424},24);
    assert(!travel.useNamedDoor("anc/fro")); // Native default is `end`, not `goto`.
    assert(travel.useNamedArk());
    assert(!travel.useNamedArk() && !travel.useNamedDoor("anc/lir") && travel.heldItem("superglue")==0);
    std::optional<std::uint32_t> opened,taking,credited,finished;
    for(unsigned i=0;i<512 && travel.arkCommandPending();++i){
        travel.advanceWalkOnce();
        for(const auto& row:travel.trace()){
            if(row.kind==TraceKind::ark_open_started)opened=row.frame;
            if(row.kind==TraceKind::ark_take_started)taking=row.frame;
            if(row.kind==TraceKind::ark_transfer)credited=row.frame;
            if(row.kind==TraceKind::ark_finished)finished=row.frame;
        }
        assert(travel.heldItem("superglue")==int(credited.has_value()));
    }
    assert(opened && taking && credited && finished && *taking==*opened+2 && *credited==*taking+19 && *finished==*credited+1);
    assert(!travel.arkCommandPending() && travel.arkPose()==u"empty");
    assert(travel.heldItem("egg")==1 && travel.heldItem("fartbag")==1 && travel.heldItem("superglue")==1);
    assert(!travel.actor()->target() && (travel.actor()->actor()->location.position==Point{122,382}));
    assert(travel.useNamedArk());
    for(unsigned i=0;i<512 && travel.arkCommandPending();++i)travel.advanceWalkOnce();
    assert(!travel.arkCommandPending() && travel.arkPose()==u"empty" && travel.heldItem("superglue")==1);
    unsigned surprises=0,transfers=0;
    std::uint32_t surpriseFrame=0, lastArkFinish=0;
    for(const auto& row:travel.trace()){
        if(row.kind==TraceKind::ark_surprise_started){++surprises;surpriseFrame=row.frame;}
        if(row.kind==TraceKind::ark_transfer)++transfers;
        if(row.kind==TraceKind::ark_finished)lastArkFinish=row.frame;
    }
    assert(surprises==1 && transfers==1 && lastArkFinish==surpriseFrame+14);
    assert(!travel.combineNamed("kit/binoculars","superglue")); // No remote input.
    go("anc/lir","lir",{482,364},26);
    go("lir/kit","kit",{289,420},25);
    assert(!travel.useNamedDoor("kit/anc")); // A token in a link isn't a placed object.
    go("kit/room1","room1",{297,416},25);
    assert(!travel.combineNamed("kit/binoculars","bin"));
    assert(travel.combineNamed("kit/binoculars","superglue") && !travel.installedBinoculars());
    assert(!travel.combineNamed("kit/binoculars","superglue"));
    std::optional<std::uint32_t> used,placed;
    for(unsigned i=0;i<512 && travel.combineCommandPending();++i){
        travel.advanceWalkOnce();
        for(const auto& row:travel.trace()){
            if(row.kind==TraceKind::combine_started) {used=row.frame;assert((row.position==Point{1573,416}));}
            if(row.kind==TraceKind::combine_committed){placed=row.frame;assert((row.position==Point{0,0}));}
        }
        assert(travel.heldItem("superglue")==int(!placed.has_value()));
        assert(travel.installedBinoculars().has_value()==placed.has_value());
    }
    assert(used && placed && *placed-*used==24);
    assert(!travel.combineCommandPending() && !travel.actor()->target());
    assert(travel.actor()->actor()->animation=="smile");
    assert((travel.actor()->actor()->location.position==Point{1573,416}));
    assert(travel.installedBinoculars()->room=="room1" && (travel.installedBinoculars()->point==Point{0,0}));
    assert(!travel.combineNamed("kit/binoculars","superglue") && !travel.walkToInteraction("kit/binoculars"));
    assert(travel.stockNeighbor()->points==0 && travel.stockNeighbor()->liveGlue);
    for(unsigned i=0;i<2000 && travel.stockNeighbor()->liveGlue;++i)travel.advanceScene();
    const auto reaction=travel.stockNeighbor();
    if(reaction->points!=30 || reaction->liveGlue) {
        std::cerr<<"Stock NPC stopped at scene frame "<<travel.sceneFrame()<<" room="
                 <<reaction->actor.room.value_or("roomless")<<" x="<<reaction->actor.position.x
                 <<" y="<<reaction->actor.position.y<<" phase="<<int(reaction->actor.phase)
                 <<" failure="<<int(reaction->actor.failure)<<" score="<<reaction->points
                 <<" events="<<travel.reactionTrace()->size()<<" script="<<int(*reaction->scriptStatus)<<'\n';
    }
    assert(reaction->points==30 && reaction->count==1 && reaction->dirty && !reaction->liveGlue);
    const auto afterRetire=travel.drawRecords();
    const auto drawnGlue=std::find_if(afterRetire.begin(),afterRetire.end(),[](const auto& r){return r.name=="kit/binoculars_glue";});
    assert(drawnGlue!=afterRetire.end() && !drawnGlue->active && travel.installedBinoculars());
    using E=psn::GlueEventKind;
    const auto* events=travel.reactionTrace();
    const auto frameOf=[&](E kind){
        for(const auto& row:*events)if(row.kind==kind){
            assert((row.room=="room1" && row.position==Point{1573,416}));
            return std::optional{row.frame};
        }
        return std::optional<std::uint32_t>{};
    };
    const auto useDone=frameOf(E::useCompleted),award=frameOf(E::award),dirty=frameOf(E::resultDirty),retire=frameOf(E::retired);
    assert(useDone && award && dirty && retire && *useDone>=*placed+30 && *award>=*useDone && *dirty>*award && *retire>=*dirty);
    const auto burn=std::find_if(travel.activations().begin(),travel.activations().end(),[](const auto& event){
        return event.packet.object==u"neighbor" && event.packet.animation==u"burn";
    });
    assert(burn!=travel.activations().end() && burn->packet.frame==0 && burn->logicFrame+30==*useDone);
    const auto requestOn=[&](std::uint32_t tick,std::optional<std::uint32_t> event,std::string_view music){
        return std::any_of(travel.soundRequests().begin(),travel.soundRequests().end(),[&](const auto& r){
            return r.logicFrame==tick && r.event==event && r.exactMusic==music;
        });
    };
    assert(requestOn(*placed,0u,{}) && requestOn(*award,3u,{}) && requestOn(*award,std::nullopt,"music/jingle_joke.mp3"));
    for(unsigned i=0;i<200;++i)travel.advanceScene();
    assert(travel.stockNeighbor()->points==30 && travel.stockNeighbor()->count==1);
    assert(!travel.combineNamed("kit/microwave","egg") && !travel.useNamedAntenna());
    go("room1/kit","kit",{869,409},24);
    assert(travel.combineNamed("kit/microwave","egg"));
    for(unsigned i=0;i<512 && travel.combineCommandPending();++i)travel.advanceScene();
    assert(!travel.combineCommandPending() && travel.heldItem("egg")==0);
    assert(travel.activePeepObject("kit/microwavedirty")==true && travel.activePeepObject("kit/microwave")==false);
    for(unsigned i=0;i<2000 && travel.activePeepObject("kit/microwavedirty")==true;++i)travel.advanceScene();
    if(travel.activePeepObject("kit/microwavedirty")==true){
        const auto n=*travel.stockNeighbor();
        std::cerr<<"Microwave unresolved frame="<<travel.sceneFrame()<<" room="<<n.actor.room.value_or("roomless")
                 <<" point="<<n.actor.position.x<<","<<n.actor.position.y<<" queuedNear="<<n.microwavePending
                 <<" actor phase="<<int(n.actor.phase)<<" failure="<<int(n.actor.failure)<<" count="<<n.count
                 <<" script="<<n.scriptState<<" safe checks="<<n.microwaveSafeChecks<<" plans="<<n.microwavePlanChecks
                 <<" dispatches="<<n.microwaveDispatches<<'\n';
    }
    assert(travel.activePeepObject("kit/microwavedirty")==false && travel.activePeepObject("kit/microwave")==true);
    assert(travel.stockNeighbor()->count==2 && (travel.stockNeighbor()->points==46 || travel.stockNeighbor()->points==49));
    go("kit/lir","lir",{763,420},24);
    assert(travel.combineNamed("lir/sofa","fartbag"));
    for(unsigned i=0;i<512 && travel.combineCommandPending();++i)travel.advanceScene();
    assert(!travel.combineCommandPending() && travel.heldItem("fartbag")==0);
    assert(travel.activePeepObject("lir/sofa_fartbag")==true && travel.activePeepObject("lir/sofa")==false);
    for(unsigned i=0;i<2000 && travel.activePeepObject("lir/sofa_fartbag")==true;++i)travel.advanceScene();
    assert(travel.activePeepObject("lir/sofa_fartbag")==false && travel.activePeepObject("lir/sofa")==true);
    assert(travel.stockNeighbor()->count==3 && travel.stockNeighbor()->points>=71);
    assert(travel.useNamedAntenna());
    for(unsigned i=0;i<512 && travel.combineCommandPending();++i)travel.advanceScene();
    assert(!travel.combineCommandPending());
    assert(travel.activePeepObject("lir/twistedantenna")==true && travel.activePeepObject("lir/tv")==false);
    assert(!travel.useNamedAntenna());
    for(unsigned i=0;i<2000 && travel.activePeepObject("lir/twistedantenna")==true;++i)travel.advanceScene();
    assert(travel.activePeepObject("lir/twistedantenna")==false && travel.activePeepObject("lir/tv")==true);
    assert(travel.stockNeighbor()->count==4 && travel.stockNeighbor()->points>=91);
    std::cout<<"REAL_PEEP_FOUR_REACTIONS_OK count="<<travel.stockNeighbor()->count
             <<" progress="<<travel.stockNeighbor()->points<<" of 100\n";
    std::cout<<"REAL_PEEP_INSTALLS_OK earned ingredients consumed in all three inventory recipes plus ordinary antenna use\n";
    assert(travel.openStage("level_peep")==OpenStage::opened);
    assert(travel.stockNeighbor() && travel.stockNeighbor()->points==0 && !travel.stockNeighbor()->liveGlue);
    using NPCPhase=nfh::b84::motion::StockNeighborPhase;
    for(unsigned i=0;i<500 && travel.stockNeighbor()->actor.phase!=NPCPhase::roomless;++i)travel.advanceScene();
    assert(travel.stockNeighbor()->actor.phase==NPCPhase::roomless);
    // Drop a live queued transition while the scoped door lease references
    // the old scene. It must release safely before the new registry is built.
    assert(travel.openStage("level_peep")==OpenStage::opened);
    assert(!travel.doorBusy("lir/kit") && travel.stockNeighbor()->actor.room=="lir" && travel.sceneFrame()==0);
    RunSession caught{std::filesystem::path(argv[1]),true};
    assert(caught.openStage("level_peep")==OpenStage::opened);
    for(unsigned i=0;i<33;++i)caught.advanceScene();
    for(auto door:{"room3/room2","room2/room1"}){
        assert(caught.useNamedDoor(door));
        for(unsigned i=0;i<600 && caught.doorCommandPending() && !caught.terminalReport();++i)caught.advanceScene();
        assert(!caught.doorCommandPending());
    }
    assert(caught.actor() && caught.actor()->room()=="room1");
    for(unsigned i=0;i<2000 && !caught.terminalReport();++i)caught.advanceScene();
    const auto* failed=caught.terminalReport();
    assert(failed && failed->notice.mode==nfh84::rules::Mode::caught && failed->notice.quota==0 && !failed->profileResult);
    assert(failed->notice.musicCue=="music/jingle_caught.mp3"); // queued intent, no early playback
    const auto terminalFrame=caught.sceneFrame();
    assert(!caught.resultReady() && !caught.caughtPresentationActive() && !caught.useNamedDoor("room1/room2"));
    assert(!caught.advanceScene() && caught.sceneFrame()==terminalFrame+1 && caught.caughtPresentationActive());
    for(unsigned n=0;n<600 && !caught.resultReady();++n)caught.advanceScene();
    assert(caught.resultReady() && !caught.caughtPresentationActive() && caught.terminalReport()==failed);
    const auto caughtFrozen=caught.sceneFrame();
    assert(caughtFrozen>terminalFrame+60 && !caught.advanceScene() && caught.sceneFrame()==caughtFrozen);
    std::cout<<"REAL_PEEP_CATCH_OK same-room encounter ends play without awarding progress\n";
    for(auto stage:{"level_sofa","level_mail"}){
        RunSession classic{std::filesystem::path(argv[1])};
        using Phase=nfh::b84::rebuild::startup::ClassicIntroPhase;
        assert(classic.openStage(stage)==OpenStage::opened && classic.startupPending());
        assert(classic.classicWoody() && classic.classicWoody()->room=="fro" && classic.classicWoody()->position==(Point{380,218}));
        assert(!classic.clickWalk({840,420}) && !classic.useNamedDoor("fro/anc"));
        for(unsigned i=1;i<=56;++i){
            classic.advanceScene();
            if(i==22){
                assert(classic.classicWoody()->phase==Phase::roomless && !classic.classicWoody()->room);
                assert(classic.doorBusy("fro/anc") && classic.doorBusy("anc/fro"));
            }
            if(i==46)assert(classic.classicWoody()->room=="anc" && !classic.doorBusy("fro/anc"));
        }
        assert(!classic.startupPending() && classic.sceneFrame()==56 && classic.classicWoody()->phase==Phase::complete);
        assert(classic.actor() && classic.actor()->room()=="anc" && classic.actor()->actor()->animation=="start");
        assert((classic.actor()->actor()->location.position==Point{840,420}));
        assert(!classic.useClassicContainer("kit/fridge"));
        assert(!classic.useClassicContainer("toi/paperbracket"));
        assert(classic.useNamedArk());
        for(unsigned i=0;i<512 && classic.arkCommandPending();++i)classic.advanceScene();
        assert(!classic.arkCommandPending());
        const bool mail=std::string_view(stage)=="level_mail";
        assert(classic.heldItem("saw")==int(!mail) && classic.heldItem("boom")==int(mail) &&
               classic.heldItem("marker")==int(mail) && classic.heldItem("mousetrap")==int(mail));
        assert(classic.heldItem("egg")==0 && classic.heldItem("superglue")==0);
        assert(classic.useNamedArk());
        for(unsigned i=0;i<512 && classic.arkCommandPending();++i)classic.advanceScene();
        assert(!classic.arkCommandPending() && classic.heldItem("boom")==int(mail) && classic.heldItem("saw")==int(!mail));
        assert(classic.edgeWalk(false));
        assert(classic.advanceScene());
    }
    std::cout<<"REAL_CLASSIC_INTROS_OK Sofa and Mail route FRO through timed doors to ANC, transfer distinct Ark supplies once\n";
    RunSession postal{std::filesystem::path(argv[1])};
    assert(postal.openStage("level_mail")==OpenStage::opened && postal.mailNeighbor());
    for(unsigned i=0;i<56;++i)postal.advanceScene();
    assert(postal.useNamedArk());
    for(unsigned i=0;i<512 && postal.arkCommandPending();++i)postal.advanceScene();
    assert(postal.heldItem("mousetrap")==1 && postal.heldItem("boom")==1);
    const auto mailCombine=[&](auto target,auto item){
        assert(postal.combineNamed(target,item));
        for(unsigned i=0;i<512 && postal.combineCommandPending();++i)postal.advanceScene();
        assert(!postal.combineCommandPending() && postal.heldItem(item)==0);
    };
    mailCombine("anc/mailbox","mousetrap");
    assert(postal.routeToAdjacentRoom("kit"));
    for(unsigned i=0;i<600 && postal.doorCommandPending();++i)postal.advanceScene();
    assert(!postal.doorCommandPending() && postal.actor()->room()=="kit");
    mailCombine("kit/candlebox","boom");
    for(unsigned i=0;i<3200 && postal.mailNeighbor()->count<2;++i)postal.advanceScene();
    const auto mail=postal.mailNeighbor();
    if(mail->count!=2){
        std::cerr<<"Mail blocked frame="<<postal.sceneFrame()<<" state="<<mail->state.state<<" fault="<<int(mail->fault)
                 <<" neighbor room="<<mail->actor.room.value_or("roomless")<<" phase="<<int(mail->actor.phase)
                 <<" point="<<mail->actor.position.x<<","<<mail->actor.position.y<<" points="<<mail->points<<'\n';
    }
    assert(mail->count==2 && (mail->points==45 || mail->points==48));
    for(unsigned i=0;i<256;++i)postal.advanceScene();
    assert(postal.mailNeighbor()->count==2 && postal.activeMailObject("anc/mailbox")==true &&
           postal.activeMailObject("kit/candlebox")==true);
    std::cout<<"REAL_MAIL_SPECIAL_REACTIONS_OK Ark, installed trap and candle, two autonomous awards and restores\n";
    RunSession postalCaught{std::filesystem::path(argv[1]),true};
    assert(postalCaught.openStage("level_mail")==OpenStage::opened);
    for(unsigned i=0;i<2000 && !postalCaught.terminalReport();++i)postalCaught.advanceScene();
    assert(postalCaught.terminalReport() && postalCaught.terminalReport()->notice.mode==nfh84::rules::Mode::caught &&
           postalCaught.terminalReport()->notice.quota==0 && !postalCaught.terminalReport()->profileResult);
    std::cout<<"REAL_MAIL_CATCH_OK classic scene shares verified terminal and rejects a same-room encounter\n";
    RunSession postalHidden{std::filesystem::path(argv[1]),true};
    using Hide=nfh::b84::motion::HidePhase;
    assert(postalHidden.openStage("level_mail")==OpenStage::opened);
    for(unsigned i=0;i<56;++i)postalHidden.advanceScene();
    assert(postalHidden.hidePhase()==Hide::free && postalHidden.useNamedHideout());
    for(unsigned i=0;i<300 && postalHidden.hideCommandPending() && !postalHidden.terminalReport();++i)postalHidden.advanceScene();
    assert(postalHidden.hidePhase()==Hide::inside && !postalHidden.terminalReport() && !postalHidden.edgeWalk(true));
    for(unsigned i=0;i<1200 && postalHidden.mailNeighbor()->actor.room!="anc" && !postalHidden.terminalReport();++i)postalHidden.advanceScene();
    assert(postalHidden.mailNeighbor()->actor.room=="anc" && postalHidden.actor()->room()=="anc" && !postalHidden.terminalReport());
    for(unsigned i=0;i<1200 && postalHidden.mailNeighbor()->actor.room=="anc" && !postalHidden.terminalReport();++i)postalHidden.advanceScene();
    assert(postalHidden.mailNeighbor()->actor.room!="anc" && postalHidden.hidePhase()==Hide::inside && !postalHidden.terminalReport());
    assert(postalHidden.useNamedHideout());
    for(unsigned i=0;i<300 && postalHidden.hideCommandPending() && !postalHidden.terminalReport();++i)postalHidden.advanceScene();
    assert(postalHidden.hidePhase()==Hide::free && !postalHidden.terminalReport());
    std::cout<<"REAL_MAIL_HIDE_OK placed wardrobe prevents catch while Neighbor shares ANC, then timed leave\n";
    std::cout<<"REAL_PEEP_NAMED_TRAVEL_OK 7 timed doors, earned Ark glue, installed prank, queued stock reaction scored 30 once\n";
    return 0;
}
