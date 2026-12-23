#include "run_session.hpp"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NFH_MAIL_RELEASE_MEDIA
#include "host_media.hpp"
#endif

#ifdef NDEBUG
#error Mail verification requires enabled assertions.
#endif

// Use only the shared front-end commands. No pre-installed objects, free
// inventory, actor repositioning, score callbacks or terminal overrides.
int main(int argc,char** argv){
    if(argc!=2)return 2;
    namespace fs=std::filesystem;
    namespace m=nfh::b84::motion;
    using namespace nfh::rebuild;
    using namespace nfh::b84::rebuild;
    using nfh84::rules::Mode;
    using nfh::b84::routing::Point;
    const auto data=fs::path(argv[1]);
    const auto dir=fs::current_path()/"mail-win-profile";
    assert(fs::create_directory(dir));
    RunSession s(data,true,dir);
    assert(s.openStage("level_mail")==OpenStage::opened && s.mailNeighbor());
    const auto watches=[&](bool mum,bool microwave){
        const auto& scripts=s.scriptQueue();
        assert(scripts.pending().empty());
        assert(scripts.watches().size()>=6);
        auto it=scripts.watches().begin();
        assert(it->message==u"alarm" && it->route_actor==u"neighbor" && it->probe_actor==u"neighbor" &&
               !it->probe_target && it->key==2 && it->flags==0x2004u);
        for(const auto* pet:{u"dog",u"chili"}){
            ++it;
            assert(it->message==u"wakeup" && it->route_actor==pet && it->probe_actor==pet &&
                   !it->probe_target && it->key==1 && it->flags==0x2001u);
        }
        ++it;
        const auto expect=[&](const char16_t* message,const char16_t* target){
            assert(it!=scripts.watches().end() && it->message==message && it->probe_target==target &&
                   it->route_actor==u"neighbor" && it->probe_actor==u"neighbor" &&
                   it->key==-1 && it->flags==0x1002u);
            ++it;
        };
        if(mum)expect(u"mum_smeared",u"anc/mum_smeared");
        if(microwave)expect(u"dirty_microwave",u"kit/microwavedirty");
        expect(u"soap_on_floor",u"toi/groundsoap");
        expect(u"soap_on_floor",u"kit/groundsoap");
        expect(u"stuffed_toilet",u"toi/toiletstuffed");
        assert(it==scripts.watches().end());
    };
    watches(true,true);
#ifdef NFH_MAIL_RELEASE_MEDIA
    // Optional real archive rehearsal; the ordinary game-data test never
    // requires installed media. One advancing draw per logic tick here is a
    // diagnostic policy, not an assertion about the native compositor rate.
    namespace r=nfh::b84::scene_render;
    auto media=HostMedia::bind(s,data);
    assert(media && media->hasGraphicsArchive() && media->hasSoundArchive());
    std::vector<std::uint8_t> pixels(512u*512u*4u,0x3c);
    const r::PlaybackDraw pass{true,{-440,-200},{512,512},{pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
    const auto checkOverlap=[&](std::string_view expected,std::string_view earlier={},std::string_view later={}){
        const auto original=s.data().observedRoom()->name;
        assert(s.inspectRoom("kit"));
        const auto hit=media->pointerTarget({300,300});
        if(hit.object!=expected)std::cerr<<"Overlapping kitchen objects at frame "<<s.sceneFrame()
            <<": expected "<<expected<<" got "<<hit.object<<" status "<<static_cast<int>(hit.status)<<'\n';
        assert(hit.status==HostMedia::PointerTarget::Status::object && hit.object==expected);
        if(!earlier.empty()){
            auto records=s.drawRecords();
            const auto findRecord=[&](auto n){return std::find_if(records.begin(),records.end(),[&](const auto& x){return x.name==n;});};
            const auto a=findRecord(earlier),b=findRecord(later);
            assert(a!=records.end() && b!=records.end() && a->active && b->active &&
                   a->layer && a->layer==b->layer && a->gfxOrder && b->gfxOrder && *a->gfxOrder<*b->gfxOrder);
            // Verify that the repaint, not just pointer probing, receives the same order.
            assert(media->synchronize(r::Alpha::straight));
            std::uint8_t sample[4]{};
            const auto painted=media->draw({false,{0,0},{1,1},{sample,sizeof(sample),0,4},{0,0,1,1}});
            assert(painted && *painted && painted->cues.empty());
            const auto findFrame=[&](auto n){return std::find_if(painted->frames.begin(),painted->frames.end(),[&](const auto& x){return x.instance==n;});};
            assert(findFrame(earlier)<findFrame(later) && findFrame(later)!=painted->frames.end());
        }
        assert(s.inspectRoom(original));
    };
    unsigned frames=0,submitted=0,pcm=0;
    const auto draw=[&]{
        const auto update=media->synchronize(r::Alpha::straight);
        assert(update && *update);
        const auto image=media->draw(pass);
        assert(image && *image);
        ++frames;
        for(const auto& cue:image->cues){
            assert(cue.pcm && cue.media==r::MediaError::none && !cue.pcm->bytes.empty());
            ++pcm;
        }
        for(const auto& f:image->frames)submitted+=f.queued;
        const auto check=[&](auto instance,auto member){
            const auto i=std::find_if(image->frames.begin(),image->frames.end(),
                [&](const auto& f){return f.instance==instance;});
            assert(i!=image->frames.end() && i->queued && i->media==r::MediaError::none &&
                   i->binding==r::DrawBindError::none && i->member==member);
        };
        if(frames==133)check("anc/mailbox_trap","anc/mailbox/mailbox_closed.tga");
        if(frames==346 || frames==463)check("anc/mum_smeared","anc/mum_smeared/mama5.tga");
        if(frames==463)check("neighbor","neighbor/n_clean_0001.tga");
        if(frames==770 || frames==845){
            check("kit/candlebox_boom","kit/candlebox_boom/candlebox_boom_ms.tga");
            check("kit/microwavedirty","kit/dirtymicrowave/dirtymicro_ms.tga");
        }
        if(frames==845)check("neighbor","neighbor/n_use_mid_0000.tga");
    };
#endif
    const auto tick=[&]{
        const auto frame=s.sceneFrame();
        assert(!s.terminalReport());
        s.advanceScene();
#ifdef NFH_MAIL_RELEASE_MEDIA
        if(media)draw();
#endif
        const auto n=s.mailNeighbor();
        assert(s.sceneFrame()==frame+1 && n && n->fault==mail::Fault::none);
        assert(n->actor.failure==m::StockNeighborFailure::none);
        // Both queue hits in this route are accepted on first delivery.
        watches(s.sceneFrame()<343,s.sceneFrame()<767);
        if(s.terminalReport())assert(s.terminalReport()->notice.mode==Mode::won);
    };
    const auto until=[&](unsigned frame){
        while(s.sceneFrame()<frame)tick();
        assert(s.sceneFrame()==frame);
    };
    const auto drain=[&](auto pending){
        for(unsigned n=0;n<600 && pending();++n)tick();
        assert(!pending() && !s.terminalReport());
    };
    const auto install=[&](auto base,auto item,auto product){
        assert(s.activeMailObject(base)==true && s.activeMailObject(product)==false);
        assert(s.heldItem(item)==1 && s.combineNamed(base,item));
        assert(s.heldItem(item)==1 && s.activeMailObject(product)==false);
        drain([&]{return s.combineCommandPending();});
        assert(s.heldItem(item)==0 && s.activeMailObject(base)==false && s.activeMailObject(product)==true);
        const auto records=s.drawRecords();
        const auto i=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.name==product;});
        assert(i!=records.end() && i->incarnation==1 && i->animation==u"ms" &&
               i->layer==(i->name=="kit/microwavedirty"?2:1));
        const auto& journal=s.activations();
        assert(std::count_if(journal.begin(),journal.end(),[&](const auto& a){
            return a.logicFrame==s.sceneFrame() && a.incarnation==i->incarnation &&
                   a.packet.object==PeepSceneRecords::toName(product) && a.packet.animation==u"ms" &&
                   a.packet.frame==0;
        })==1);
    };
    const auto travel=[&](auto room){
        assert(s.routeToAdjacentRoom(room));drain([&]{return s.doorCommandPending();});
        assert(s.actor() && s.actor()->room()==room);
    };
    const auto restored=[&](std::string_view name,std::string_view variant){
        assert(s.activeMailObject(variant)==false);
        const auto records=s.drawRecords();
        const auto i=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.name==name;});
        assert(i!=records.end() && i->active && i->incarnation==1 && i->animation==u"ms" &&
               i->layer==1 && i->point==(Point{0,0}));
    };
    const auto awarded=[&](unsigned frame,int count,int points,unsigned cue){
        until(frame-1);
        assert(s.mailNeighbor()->count==count-1);
        tick();
        assert(s.mailNeighbor()->count==count && s.mailNeighbor()->points==points);
        const auto& sounds=s.soundRequests();
        assert(std::count_if(sounds.begin(),sounds.end(),[&](const auto& r){
            return r.logicFrame==frame && r.event==cue;
        })==1);
        assert(std::count_if(sounds.begin(),sounds.end(),[&](const auto& r){
            return r.logicFrame==frame && r.exactMusic=="music/jingle_joke.mp3";
        })==1);
    };
    const auto pose=[&](unsigned frame,m::MoveMode mode,const char16_t* name,Point at){
        until(frame);
        const auto n=s.mailNeighbor()->actor;
        assert(n.animation==name && n.mode==mode && n.position==at);
    };

    drain([&]{return s.startupPending();});
    assert(s.sceneFrame()==56 && !s.combineNamed("anc/mum","marker"));
#ifdef NFH_MAIL_RELEASE_MEDIA
    checkOverlap("kit/microwave","kit/microwave","kit/candlebox");
#endif
    assert(s.useNamedArk());drain([&]{return s.arkCommandPending();});
    assert(!s.heldItem("egg") && s.heldItem("boom")==1);
    install("anc/mailbox","mousetrap","anc/mailbox_trap");
    install("anc/mum","marker","anc/mum_smeared");
    assert(!s.mailNeighbor()->points && s.useNamedHideout());
    drain([&]{return s.hideCommandPending();});
    assert(s.hidePhase()==m::HidePhase::inside && s.mailNeighbor()->actor.room=="anc");
    awarded(267,1,20,3);
    until(342);
    restored("anc/mailbox","anc/mailbox_trap");
    // Live neighbor hotspot (435,390), not ordinary mum or sprite origin.
    assert(s.mailNeighbor()->actor.room=="anc" && s.mailNeighbor()->actor.position==(Point{442,420}));
    assert(s.mailNeighbor()->state.state==8 && s.mailNeighbor()->actor.phase==m::StockNeighborPhase::walking);
    tick();
    assert(s.mailNeighbor()->state.state==7 && s.mailNeighbor()->actor.phase==m::StockNeighborPhase::idle);
    // The dirty portrait is at X=435, not ordinary mum's X=455. Only
    // after the doubletake and combo shout should he move from Y420 to Y390.
    pose(346,m::MoveMode::mr,u"doubletake3",{435,420});
    awarded(362,2,33,4);
    pose(365,m::MoveMode::mr,u"shout2_extra",{435,420});
    pose(463,m::MoveMode::mr,u"clean",{435,390});
    until(487);assert(s.activeMailObject("anc/mum_smeared")==true);
    tick();restored("anc/mum","anc/mum_smeared");
    assert(s.mailNeighbor()->state.state==8);
    drain([&]{return s.mailNeighbor()->actor.room=="anc";});
    assert(s.sceneFrame()==513 && s.useNamedHideout());
    drain([&]{return s.hideCommandPending();});
    assert(s.hidePhase()==m::HidePhase::free);
    travel("kit");
    assert(!s.combineNamed("kit/microwave","egg"));
    assert(s.useClassicContainer("kit/fridge"));drain([&]{return s.arkCommandPending();});
    install("kit/microwave","egg","kit/microwavedirty");
    install("kit/candlebox","boom","kit/candlebox_boom");
#ifdef NFH_MAIL_RELEASE_MEDIA
    checkOverlap("kit/microwavedirty");
#endif
    travel("lir");
    until(766);
    // Different Y again: nearobj compares X only against (298,395).
    assert(s.mailNeighbor()->actor.room=="kit" && s.mailNeighbor()->actor.position==(Point{306,420}));
    assert(s.mailNeighbor()->count==2 && s.mailNeighbor()->state.state==2);
    tick();assert(s.mailNeighbor()->state.state==1 && s.mailNeighbor()->actor.phase==m::StockNeighborPhase::idle);
    pose(770,m::MoveMode::normal,u"doubletake3",{298,420});
    awarded(786,3,43,2);
    pose(789,m::MoveMode::normal,u"shout0_medium",{298,420});
    pose(845,m::MoveMode::normal,u"use_mid",{298,395});
    until(869);assert(s.activeMailObject("kit/microwavedirty")==true);
    tick();restored("kit/microwave","kit/microwavedirty");
#ifdef NFH_MAIL_RELEASE_MEDIA
    checkOverlap("kit/candlebox_boom","kit/candlebox_boom","kit/microwave");
#endif
    pose(948,m::MoveMode::normal,u"celebrate_boom",{510,400});
    restored("kit/candlebox","kit/candlebox_boom");
#ifdef NFH_MAIL_RELEASE_MEDIA
    checkOverlap("kit/microwave","kit/microwave","kit/candlebox");
    std::cout<<"MAIL_OVERLAP_FIFO_OK authored, dirty higher layer, f870 candlebox, f948 microwave\n";
#endif
    awarded(982,4,71,4);
    assert(!s.terminalReport()); // wait for the real result-dirty callback
    until(1079);
    const auto* report=s.terminalReport();
    assert(s.reactionPreludes()==4); // one 47b350 per trick: the camera moves once each
    assert(report && report->notice.won && report->notice.mode==Mode::won && report->notice.frame==1079);
    assert(report->notice.distinctTricks==4 && report->notice.quota==71 && report->notice.elapsed<3600);
    assert(report->profileResult==ApplyWorldResult::applied && report->save==StageSaveStatus::written);
    UserData saved(s.data().catalog());
    assert(saved.load(dir));
    const auto* mailRecord=saved.findLevel("level_mail");
    assert(mailRecord && mailRecord->score==4 && mailRecord->quota==71 && mailRecord->state==LevelState::finished);
    assert(!s.advanceScene() && s.sceneFrame()==1079);
    std::cout<<"REAL_MAIL_WIN_OK frame=1079 quota=71 distinct=4 trap=267 mum=362 microwave=786 boom=982"
                " interrupt=mr,normal restores=4 rebuilt profile saved/reloaded\n";
#ifdef NFH_MAIL_RELEASE_MEDIA
    assert(frames==1079 && pcm>0);
    std::cout<<"MAIL_MEDIA_OK draws="<<frames<<" submissions="<<submitted<<" decoded_frame_cues="<<pcm
             <<" installed products=4; not a device playback test\n";
    media.reset();
#endif

    // Reopen with a real win in the profile. The same setup without hiding
    // must lose before any award; the successful best is not overwritten.
    assert(s.openStage("level_mail")==OpenStage::opened);
    watches(true,true);
    drain([&]{return s.startupPending();});
    assert(s.useNamedArk());drain([&]{return s.arkCommandPending();});
    install("anc/mailbox","mousetrap","anc/mailbox_trap");
    install("anc/mum","marker","anc/mum_smeared");
    for(unsigned i=0;i<64 && !s.terminalReport();++i)s.advanceScene();
    const auto* caught=s.terminalReport();
    assert(caught && caught->notice.mode==Mode::caught && caught->notice.quota==0 &&
           caught->notice.distinctTricks==0 && !caught->profileResult && caught->save==StageSaveStatus::not_needed);
    UserData afterCatch(s.data().catalog());
    assert(afterCatch.load(dir) && afterCatch.findLevel("level_mail")->quota==71);
    std::cout<<"REAL_MAIL_REOPEN_CATCH_OK frame="<<caught->notice.frame
             <<" no premature score; previous best retained; not a native Windows verdict\n";
}
