#include "host_media.hpp"
#include "diagnostic_pointer.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#ifdef NDEBUG
#error Pie diagnostic verification requires assertions.
#endif

namespace fs=std::filesystem;
namespace r=nfh::b84::scene_render;
namespace motion=nfh::b84::motion;
using namespace nfh::rebuild;
using nfh::b84::routing::Point;
using Phase=PieKitchenPrelude::Phase;

namespace {
const r::PlaybackFrame& image(const r::PlaybackPass& draw,std::string_view key){
    const auto i=std::find_if(draw.frames.begin(),draw.frames.end(),[&](const auto& x){return x.instance==key;});
    assert(i!=draw.frames.end());
    return *i;
}
const PeepSceneRecords::Record& record(const std::vector<PeepSceneRecords::Record>& rows,std::string_view key){
    const auto i=std::find_if(rows.begin(),rows.end(),[&](const auto& x){return x.name==key;});
    assert(i!=rows.end());
    return *i;
}

// Neighbor is absent only inside one actual two-ended door lease. Coordinates
// are arrival door position + neighbor_out; delay is max(enter,leave)+zero check.
struct Doors {
    struct Leg { const char *from,*to,*departure,*arrival; Point exit; unsigned ticks; };
    static constexpr Leg legs[]{
        {"kit","anc","kit/anc","anc/kit",{761,370},23},
        {"anc","toi","anc/toi","toi/anc",{551,420},20},
        {"toi","anc","toi/anc","anc/toi",{88,420},20},
        {"anc","kit","anc/kit","kit/anc",{458,367},23}
    };
    unsigned completed=0,elapsed=0;
    void observe(const RunSession& s,const motion::StockNeighborSnapshot& a,const r::PlaybackPass& draw){
        const auto& leg=legs[completed%4];
        if(a.room){
            if(elapsed){
                assert(elapsed==leg.ticks && a.room==leg.to);
                ++completed;
                elapsed=0;
            }
            assert(a.room==legs[completed%4].from);
            for(const auto& edge:legs)assert(!s.doorBusy(edge.departure));
            return;
        }
        assert(a.phase==motion::StockNeighborPhase::roomless && a.animation==u"inv" && a.position==leg.exit);
        ++elapsed;
        assert(a.mode==motion::MoveMode::normal && elapsed<=leg.ticks);
        for(const auto& edge:legs){
            const std::string_view key=edge.departure;
            assert(s.doorBusy(key)==(key==leg.departure || key==leg.arrival));
        }
        const auto& in=image(draw,leg.departure);
        const auto& out=image(draw,leg.arrival);
        assert(in.queued && in.frame && in.frame->clip=="neighbor_enter");
        assert(out.queued && out.frame && out.frame->clip=="neighbor_leave");
        assert(!image(draw,"neighbor").queued && image(draw,"neighbor").binding==r::DrawBindError::roomless);
    }
};

// A removed object is not a destroyed marker. Check both the world and
// actual compositor on every tick, including the two half-empty shelf states.
struct Shelf {
    std::array<PeepSceneRecords::Record,2> last;
    std::uint64_t rank=0;
    std::vector<unsigned> masks{3};
    explicit Shelf(const std::vector<PeepSceneRecords::Record>& initial)
        :last{record(initial,"toi/aftershave"),record(initial,"toi/grease")} {
        for(const auto& item:last)assert(item.active && !item.incarnation && item.gfxOrder);
        for(const auto& item:initial)rank=std::max(rank,item.gfxOrder.value_or(0));
    }
    void observe(const RunSession& s,const motion::StockNeighborSnapshot& a,const r::PlaybackPass& draw){
        const auto rows=s.drawRecords();
        unsigned mask=0;
        for(unsigned n=0;n<last.size();++n){
            auto& prev=last[n];
            const auto& item=record(rows,prev.name);
            const auto& view=image(draw,item.name);
            assert(item.id==prev.id && item.room=="toi" && item.point==(Point{0,0}) && item.layer==1);
            assert(view.incarnation==item.incarnation && view.queued==item.active);
            if(item.active!=prev.active)assert(a.room=="toi" && a.position==(Point{475,390}));
            if(item.active && !prev.active){
                assert(item.incarnation==prev.incarnation+1 && item.gfxOrder && *item.gfxOrder>rank);
                rank=*item.gfxOrder;
                const auto& journal=s.activations();
                assert(std::count_if(journal.begin(),journal.end(),[&](const auto& packet){
                    return packet.logicFrame==s.sceneFrame() && packet.incarnation==item.incarnation &&
                        packet.packet.object==PeepSceneRecords::toName(item.name) &&
                        packet.packet.animation==u"ms" && packet.packet.frame==0;
                })==1);
            } else {
                assert(item.incarnation==prev.incarnation);
                if(item.active)assert(item.gfxOrder==prev.gfxOrder);
            }
            if(item.active){
                mask|=1u<<n;
                assert(item.animation==u"ms" && view.frame && view.frame->clip=="ms");
                assert(view.member==(n?"toi/grease/grease_ms.tga":"toi/aftershave/aftershave_ms.tga"));
            } else assert(!item.animation && !item.gfxOrder && view.binding==r::DrawBindError::inactive);
            prev=item;
        }
        if(mask!=masks.back())masks.push_back(mask);
        if(mask==3)assert(last[0].gfxOrder<last[1].gfxOrder);
    }
};
}

int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const fs::path data(argv[1]);
    const auto profile=fs::current_path()/"pie-isolated-profile";
    assert(fs::create_directory(profile));
    RunSession s(data,true,profile);
    assert(s.data().catalog().levels.size()==3 && s.openStage("level_pie")==OpenStage::not_in_catalog);
    const auto status=s.openDiagnosticPie();
    if(status!=OpenStage::opened)std::cerr<<"Pie diagnostic bind: "<<s.data().lastError()<<" status="<<static_cast<int>(status)<<'\n';
    assert(status==OpenStage::opened && s.data().activeId()=="level_pie" && s.isPieDiagnostic());
    assert(s.data().catalog().levels.size()==3 && s.startupPending());
    auto media=argc==4?HostMedia::bind(s,data,argv[2],argv[3]):HostMedia::bind(s,data);
    assert(media && media->hasHouseBackground() && media->hasGraphicsArchive() && media->hasSoundArchive());
    if(argc==4)assert(media->graphicsSource().path==argv[2] && media->soundSource().path==argv[3]);
    assert(s.pieNeighbor() && s.pieNeighbor()->actor.mode==motion::MoveMode::normal);
    std::array<std::uint8_t,96u*64u*4u> pixels{},firstShave{};
    // One advancing draw per logic tick is a test policy, not a native frame-rate claim.
    r::PlaybackDraw pass{true,{-720,-440},{96,64},{pixels.data(),pixels.size(),0,96*4},{0,0,96,64}};
    bool mediaBefore=false,woodyDraw=false,neighborDraw=false,carryDraw=false,actualAudio=false,walkedInCarry=false;
    std::vector<Phase> phases;
    std::vector<unsigned> cooks,cycles;
    std::vector<std::string> bathroom;
    int branch=-1;
    unsigned shaveCues=0,brushCues=0;
    unsigned cookStart=0,shave=0,brush=0,returnedToMarker=0,mealEnds=0;
    std::size_t shaveBytes=0;
    Doors doors;
    Shelf shelf(s.drawRecords());
    for(unsigned tick=1;tick<=3000;++tick){
        s.advanceScene();
        const auto f=s.sceneFrame();
        assert(f==tick && !s.terminalReport());
        const auto who=s.pieNeighbor();
        assert(who && who->phase!=Phase::blocked && who->actor.failure==motion::StockNeighborFailure::none);
        const auto& a=who->actor;
        if(branch!=who->state){
            assert(who->state==(branch<0?0:branch==0?2:branch==12?1:branch+1));
            branch=who->state;
        }
        if(f==22)assert(s.classicWoody() && !s.classicWoody()->room);
        if(f==56)assert(!s.startupPending() && s.actor() && s.actor()->room()=="anc" && s.actor()->actor()->animation=="start");
        if(phases.empty() || phases.back()!=who->phase){
            phases.push_back(who->phase);
            if(who->phase==Phase::cook)cookStart=f;
            if(who->phase==Phase::remove){
                assert(cookStart && f>cookStart && f-cookStart>=189 && f-cookStart<=194);
                cooks.push_back(f-cookStart);
                cookStart=0;
            }
        }
        if(a.mode==motion::MoveMode::piewalk){
            assert(a.room=="kit");
            if(a.phase==motion::StockNeighborPhase::walking)walkedInCarry=true;
        }else assert(a.mode==motion::MoveMode::normal);
        if(a.room=="kit" && a.position==(Point{550,395}) && a.animation==u"ms3")mealEnds|=1u<<cycles.size();
        pass.target_adjustment=a.room=="toi"?r::PointI{-112,-466}:r::PointI{-720,-440};
        const auto update=media->synchronize(r::Alpha::straight);
        assert(update && *update);
        const auto draw=media->draw(pass);
        assert(draw && *draw);
        doors.observe(s,a,*draw);
        shelf.observe(s,a,*draw);
        const auto mask=shelf.masks.back();
        if(a.room=="toi" && a.phase==motion::StockNeighborPhase::walking && a.target==(Point{475,390}) && !mask)
            returnedToMarker|=1u<<cycles.size();
        mediaBefore=mediaBefore || std::any_of(pixels.begin(),pixels.end(),[](auto n){return n!=0;});
        const auto& body=image(*draw,"neighbor");
        woodyDraw=woodyDraw || image(*draw,"woody").queued;
        if(body.queued && body.frame){
            neighborDraw=true;
            const auto& clip=body.frame->clip;
            if(clip.find("piewalk")==0)carryDraw=true;
            if(a.room=="toi" && body.progressed &&
               (clip=="take_short" || clip=="give_short" || clip=="shave" || clip=="deo")){
                const auto index=body.frame->index;
                if(index==0)bathroom.push_back(clip);
                if(clip=="take_short" || clip=="give_short"){
                    assert(a.position==(Point{475,390}));
                    if(clip=="take_short")assert(mask==2 || mask==0);
                    else assert(mask==0 || mask==1);
                } else {
                    assert(!mask && a.position==(Point{420,420}));
                    if(clip=="shave"){
                        assert(index==shave%43);
                        if(index==0)firstShave=pixels;
                        ++shave;
                    }else{
                        assert(index==brush%33);
                        if(index==0)assert(pixels!=firstShave);
                        ++brush;
                    }
                }
            }
        }
        for(const auto& cue:draw->cues){
            assert(cue.pcm && cue.media==r::MediaError::none && cue.pcm->pcm.frames && cue.pcm->pcm.sample_bytes);
            actualAudio=true;
            if(cue.instance!="neighbor")continue;
            if(cue.frame.clip=="shave"){
                ++shaveCues;
                const auto i=cue.frame.index;
                assert(i==5 || i==13 || i==21 || i==32 || i==36);
                assert(cue.member==(i==32?"sfx/na_aftershave1.wav":i==36?"sfx/na_aftershave2.wav":"sfx/na_shave1.wav"));
                if(i<32)shaveBytes+=cue.pcm->pcm.sample_bytes;
            }
            if(cue.frame.clip=="deo"){
                ++brushCues;
                const auto i=cue.frame.index;
                assert(i==2 || (i>=9 && i<=23));
                assert(cue.member==(i==2?"sfx/na_happygrunt1.wav":i%2?"sfx/na_brush1.wav":"sfx/na_brush2.wav"));
            }
        }
        if(who->completedCycles>cycles.size()){
            cycles.push_back(f);
            assert(who->completedCycles==cycles.size() && doors.completed==4*cycles.size());
            assert(branch==2 && a.room=="kit" && a.mode==motion::MoveMode::normal && a.position==(Point{550,395}));
            assert(mask==3 && shelf.last[0].incarnation==cycles.size() && shelf.last[1].incarnation==cycles.size());
            if(cycles.size()==2)break;
        }
    }
    // Frozen host regression, not a capture of original wall-clock timing.
    assert(cycles==std::vector<unsigned>({948,1866}) && mealEnds==3 && returnedToMarker==3);
    assert(cooks==std::vector<unsigned>({191,191}));
    const std::vector<std::string> changes{"take_short","take_short","shave","deo","give_short","give_short"};
    auto twice=changes;
    twice.insert(twice.end(),changes.begin(),changes.end());
    assert(bathroom==twice && shave==86 && brush==66 && shaveBytes && shaveCues==10 && brushCues==32);
    assert(shelf.masks==std::vector<unsigned>({3,2,0,1,3,2,0,1,3}));
    for(auto phase:{Phase::take,Phase::carrying_to_oven,Phase::put,Phase::cook,Phase::remove,Phase::carrying_to_cream,
                    Phase::cream,Phase::eat})assert(std::count(phases.begin(),phases.end(),phase)>=2);
    assert(phases.front()==Phase::pie_approach && mediaBefore && woodyDraw && neighborDraw && carryDraw && actualAudio && walkedInCarry);
    assert(fs::is_empty(profile) && s.data().catalog().levels.size()==3);
    assert(s.openStage("level_pie")==OpenStage::not_in_catalog && s.isPieDiagnostic());
    assert(s.actor() && s.actor()->room()=="anc" && !s.heldItem("marker"));
    const auto picked=dispatchDiagnosticPointer(s,*media,{660,340});
    assert(picked.result==DiagnosticPointerResult::action && s.arkCommandPending());
    for(unsigned n=0;n<400 && s.arkCommandPending();++n)s.advanceScene();
    assert(!s.arkCommandPending() && s.heldItem("marker")==1 && s.heldItem("superglue")==1);
    assert(s.routeToAdjacentRoom("kit") && s.doorCommandPending());
    for(unsigned n=0;n<400 && s.doorCommandPending();++n)s.advanceScene();
    assert(!s.doorCommandPending() && s.actor() && s.actor()->room()=="kit");
    assert(s.useClassicContainer("kit/fridge"));
    for(unsigned n=0;n<400 && s.arkCommandPending();++n)s.advanceScene();
    assert(!s.arkCommandPending() && s.heldItem("egg")==1 && fs::is_empty(profile));
    assert(s.pieNeighbor() && s.pieNeighbor()->phase!=Phase::blocked && !s.terminalReport());
    std::cout<<"PIE_ROUTE_OK frame="<<s.sceneFrame()<<" returns="<<cycles.front()<<","<<cycles.back()
             <<" cook="<<cooks.front()<<" doors="<<doors.completed<<" bathroom_pcm="<<shaveCues+brushCues
             <<" shave_pcm_bytes="<<shaveBytes
             <<" media=house,Woody,Neighbor,carry,bathroom,PCM campaign_unchanged=1 no_save=1\n";
    assert(s.openStage("level_sofa")==OpenStage::opened && !s.isPieDiagnostic() && !s.pieNeighbor());
    assert(!media->synchronize() && fs::is_empty(profile));
}
