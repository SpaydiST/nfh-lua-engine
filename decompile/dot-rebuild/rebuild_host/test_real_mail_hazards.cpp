#include "host_media.hpp"
#include "world_pointer.hpp"

#include <algorithm>
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Run the Mail hazards regression with assertions.
#endif

using namespace nfh::rebuild;
using namespace nfh::b84::rebuild;
using Point=nfh::b84::raster::PointI;
namespace fs=std::filesystem;
namespace {
void exercise(const fs::path& data,bool kitchen,bool soap,bool stuffed){
    // Isolate normal neighbor signals from Woody/neighbor catch while the
    // real player input and NPC queues are used. No artificial actor positions.
    RunSession s(data,false);
    assert(s.openStage("level_mail")==OpenStage::opened);
    auto h=HostMedia::bind(s,data);assert(h && h->hasGraphicsArchive() && h->hasSoundArchive());
    const auto tick=[&]{
        const auto before=s.sceneFrame();s.advanceScene();
        if(s.sceneFrame()!=before+1 || s.mailNeighbor()->fault!=mail::Fault::none)
            std::cerr<<"HAZ_FAULT frame="<<s.sceneFrame()<<" expected="<<before+1<<" fault="<<unsigned(s.mailNeighbor()->fault)
                     <<" state="<<s.mailNeighbor()->state.state<<" resume="<<s.mailNeighbor()->state.resume
                     <<" count="<<s.mailNeighbor()->count<<" actor="<<s.mailNeighbor()->actor.position.x<<","<<s.mailNeighbor()->actor.position.y<<std::endl;
        assert(s.sceneFrame()==before+1 && s.mailNeighbor()->fault==mail::Fault::none);
    };
    const auto drain=[&]{
        for(unsigned n=0;n<600 && (s.doorCommandPending() || s.arkCommandPending() ||
                                  s.combineCommandPending());++n)tick();
        assert(!s.doorCommandPending() && !s.arkCommandPending() && !s.combineCommandPending());
    };
    const auto click=[&](Point p,std::string_view item={}){
        assert(dispatchWorldPointer(s,*h,p,item,WorldButton::left).result==DiagnosticPointerResult::action);
        drain();
    };
    for(unsigned n=0;n<56;++n)tick();
    if(soap){
        click({86,546});
        assert(s.heldItem("soap")==1);
        click(kitchen?Point{886,286}:Point{126,558},"soap");
        assert(s.heldItem("soap")==0 && s.activeMailObject(kitchen?"kit/groundsoap":"toi/groundsoap")==true);
    }
    if(stuffed){
        click({298,506});assert(s.heldItem("toiletpaper")==1);
        click({246,486},"toiletpaper");
        assert(s.heldItem("toiletpaper")==0 && s.activeMailObject("toi/toiletstuffed")==true);
    }
    assert(s.mailNeighbor()->count==0 && s.mailNeighbor()->points==0);
    if(!kitchen){
        if(s.actor()->room()=="toi"){assert(s.routeToAdjacentRoom("anc"));drain();}
        assert(s.actor()->room()=="anc" && s.useClassicContainer("anc/ark"));drain();
        // A live swap during an already queued ordinary mailbox Use is
        // separately bounded by the current stock adapter. Wait for the
        // normal mailbox visit to finish and the next kitchen approach.
        for(unsigned n=0;n<1200 && (s.mailNeighbor()->state.state!=2 ||
              s.mailNeighbor()->state.resume!=1 || s.mailNeighbor()->actor.room!="kit");++n)tick();
        assert(s.mailNeighbor()->state.state==2 && s.mailNeighbor()->state.resume==1 &&
               s.heldItem("mousetrap")==1 && s.combineNamed("anc/mailbox","mousetrap"));drain();
        assert(s.heldItem("mousetrap")==0 && s.activeMailObject("anc/mailbox_trap")==true);
    }
    const auto soapKey=kitchen?"kit/groundsoap":"toi/groundsoap";
    const auto until= s.sceneFrame()+1800;
    unsigned first=0,second=0,firstDeclined=0;
    std::string firstTarget;
    while(s.sceneFrame()<until){
        const auto cnt=s.mailNeighbor()->count;
        const auto previousWatchCount=s.scriptQueue().watches().size();
        const auto prev=s.mailNeighbor()->actor;
        tick();
        if(s.scriptQueue().watches().size()!=previousWatchCount && !firstDeclined){
            firstDeclined=s.sceneFrame();
            const auto still=[&](std::u16string_view key){return std::any_of(
               s.scriptQueue().watches().begin(),s.scriptQueue().watches().end(),
               [&](const auto& w){return w.probe_target && *w.probe_target==key;});};
            firstTarget=(!still(u"toi/toiletstuffed") && !still(u"toi/groundsoap"))?"both":
                         (!still(u"toi/toiletstuffed"))?"toilet":"soap";
            if(soap && stuffed){
                const auto& pending=s.scriptQueue().pending();
                assert(firstTarget=="both" && pending.size()==1 &&
                       pending.front().message==u"stuffed_toilet" && pending.front().probe_target==u"toi/toiletstuffed");
            }
            std::cout<<"MAIL_HAZARD_ACCEPT frame="<<firstDeclined<<" x="<<prev.position.x
                     <<" y="<<prev.position.y<<" watch="<<firstTarget<<std::endl;
        }
        if(cnt!=s.mailNeighbor()->count){
            if(kitchen || cnt>=1){
                if(!first)first=s.sceneFrame();else second=s.sceneFrame();
            }
        }
        if((!soap || s.activeMailObject(soapKey)==false) &&
           (!stuffed || s.activeMailObject("toi/toilet")==true) && first && s.scriptQueue().pending().empty())break;
    }
    const int expected=(kitchen?0:1)+(soap?1:0)+(stuffed?1:0);
    assert(s.sceneFrame()<until && s.mailNeighbor()->count==expected && first>firstDeclined);
    assert(firstDeclined==(kitchen?400u:775u));
    assert(first==(kitchen?402u:soap?(stuffed?778u:777u):794u) &&
           second==(soap && stuffed?927u:0u));
    assert(s.mailNeighbor()->points==(kitchen?10:(soap&&stuffed?46:33)));
    const auto scoredAudio=[&](unsigned frame){
        const auto& events=s.soundRequests();
        return std::any_of(events.begin(),events.end(),[&](const auto& event){
            return event.logicFrame==frame && event.event==(kitchen?2u:4u);
        }) && std::any_of(events.begin(),events.end(),[&](const auto& event){
            return event.logicFrame==frame && event.exactMusic=="music/jingle_joke.mp3";
        });
    };
    assert(scoredAudio(first) && (!second || scoredAudio(second)));
    if(soap){
        const auto rs=s.drawRecords();
        const auto row=std::find_if(rs.begin(),rs.end(),[&](const auto& ob){return ob.name==soapKey;});
        assert(row!=rs.end() && !row->active && !row->gfxOrder && row->incarnation==1);
    }

    const auto animationFrame=[&](std::u16string_view a,std::u16string_view b){
        for(const auto& row:s.activations())
            if(row.packet.object==u"neighbor" && row.packet.animation &&
                (*row.packet.animation==a || *row.packet.animation==b))return row.logicFrame;
        return decltype(s.sceneFrame()){0};
    };
    if(soap)assert(animationFrame(u"slip1",u"slip3")>first);
    if(stuffed){
        const auto clean=animationFrame(u"use_low",u"use_low");
        assert(clean>first && clean<s.sceneFrame() && !s.activeMailObject("toi/toiletstuffed").value_or(false));
        const auto draws=s.drawRecords();
        const auto found=std::find_if(draws.begin(),draws.end(),[](const auto& row){return row.name=="toi/toilet";});
        assert(found!=draws.end() && found->active && found->incarnation==1 && found->layer==1);
    }
    if(soap && stuffed){
        assert(second>animationFrame(u"slip1",u"slip3") && firstTarget=="both");
    }
    for(unsigned n=0;n<500;++n)tick();
    assert(s.mailNeighbor()->count==expected && s.scriptQueue().pending().empty());
    std::cout<<"MAIL_HAZARD_OK "<<(kitchen?"kit":"toi")<<" soap="<<soap<<" clogged="<<stuffed
             <<" first="<<first<<" second="<<second<<" points="<<s.mailNeighbor()->points<<'\n';
}
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    exercise(argv[1],true,true,false);
    exercise(argv[1],false,true,false);
    exercise(argv[1],false,false,true);
    exercise(argv[1],false,true,true);
}
