#include "diagnostic_pointer.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#ifdef NDEBUG
#error Pie prank verification requires assertions.
#endif

namespace fs=std::filesystem;
namespace r=nfh::b84::scene_render;
namespace motion=nfh::b84::motion;
using namespace nfh::rebuild;
using nfh::b84::routing::Point;
using Phase=PieKitchenPrelude::Phase;
using Pointer=DiagnosticPointerResult;
using Record=PeepSceneRecords::Record;

namespace {
constexpr auto bottle="toi/aftershave",glued="toi/aftershave_glue",tin="toi/grease";
constexpr r::PointI target{455,325}; // Not the shared x=480 edge with grease.
constexpr Point shelf{475,390},basin{420,420},anchor{0,0};
struct Resources {fs::path data,profile,graphics,sound;};

const Record& row(const std::vector<Record>& rows,std::string_view key){
    const auto i=std::find_if(rows.begin(),rows.end(),[&](const auto& rec){return rec.name==key;});
    assert(i!=rows.end());
    return *i;
}
const r::PlaybackFrame& image(const r::PlaybackPass& draw,std::string_view key){
    const auto i=std::find_if(draw.frames.begin(),draw.frames.end(),[&](const auto& rec){return rec.instance==key;});
    assert(i!=draw.frames.end());
    return *i;
}
unsigned trace(const RunSession& s,TraceKind key){
    const auto it=std::find_if(s.trace().begin(),s.trace().end(),[&](const auto& rec){return rec.kind==key;});
    return it==s.trace().end()?0:it->frame;
}
bool introOnly(const RunSession& s){
    return s.soundRequests().size()==1 && s.soundRequests().front().event==5;
}
void step(RunSession& s){
    const auto before=s.sceneFrame();
    s.advanceScene();
    const auto npc=s.pieNeighbor();
    assert(s.sceneFrame()==before+1 && s.isPieDiagnostic() && !s.terminalReport());
    assert(npc && npc->phase!=Phase::blocked && npc->actor.failure==motion::StockNeighborFailure::none);
}
void until(RunSession& s,unsigned end){
    while(s.sceneFrame()<end)step(s);
    assert(s.sceneFrame()==end);
}

std::unique_ptr<HostMedia> enter(RunSession& s,const Resources& files){
    assert(s.openStage("level_pie")==OpenStage::not_in_catalog && s.data().catalog().levels.size()==3);
    assert(s.openDiagnosticPie()==OpenStage::opened && s.startupPending());
    auto m=HostMedia::bind(s,files.data,files.graphics,files.sound);
    assert(m && m->hasGraphicsArchive() && m->hasSoundArchive() && m->hasHouseBackground());
    if(!files.graphics.empty())assert(m->graphicsSource().path==files.graphics && m->soundSource().path==files.sound);
    until(s,56);
    assert(!s.startupPending() && s.actor() && s.actor()->room()=="anc");
    assert(!s.combineNamed(bottle,"superglue") && !s.heldItem("superglue"));
    assert(m->pointerTarget({660,340}).object=="anc/ark");
    assert(dispatchDiagnosticPointer(s,*m,{660,340}).result==Pointer::action);
    // The Ark grants both items on transfer, never on request or on open.
    for(unsigned f=57;f<=95;++f){
        step(s);
        assert(s.heldItem("superglue")==int(f>=94) && s.heldItem("marker")==int(f>=94));
        assert(s.arkCommandPending()==(f<95));
    }
    assert(trace(s,TraceKind::ark_open_started)==73 && trace(s,TraceKind::ark_take_started)==75 &&
           trace(s,TraceKind::ark_transfer)==94 && trace(s,TraceKind::ark_finished)==95);
    assert(!s.combineNamed(bottle,"superglue") && s.heldItem("superglue")==1);
    assert(m->pointerTarget({55,320}).object=="anc/toi");
    assert(dispatchDiagnosticPointer(s,*m,{55,320}).result==Pointer::action && s.doorCommandPending());
    until(s,157);
    assert(!s.doorCommandPending() && s.actor() && s.actor()->room()=="toi");
    assert(m->pointerTarget(target).object==bottle && m->pointerTarget({490,325}).object==tin);
    assert(dispatchDiagnosticPointer(s,*m,target,"marker").result==Pointer::no_action);
    assert(dispatchDiagnosticPointer(s,*m,{490,325},"superglue").result==Pointer::no_action);
    const auto offer=diagnosticClickAction(s,bottle,"superglue");
    assert(offer && offer->kind==DiagnosticActionKind::combine);
    step(s);
    assert(!dispatchDiagnosticAction(s,*offer) && !s.combineCommandPending());
    assert(s.heldItem("superglue")==1 && s.heldItem("marker")==1 && introOnly(s));
    return m;
}

// No UI stub, forced removal or scorer injection: Woody starts the real Use
// while the Neighbor is approaching the shelf. Branch 8 latches at f605,
// two updates before the base item actually disappears. A late commit must
// neither invalidate that queued take nor spend the ingredient.
void edge(const Resources& files,unsigned start,bool shouldCommit){
    RunSession s(files.data,true,files.profile);
    auto m=enter(s,files);
    assert(s.walkToInteraction(bottle));
    until(s,start);
    assert(s.actor()->actor()->location.position==shelf && !s.actor()->target());
    assert(dispatchDiagnosticPointer(s,*m,target,"superglue").result==Pointer::action);
    until(s,604);
    const auto begin=trace(s,TraceKind::combine_started);
    assert(begin==start+2 && !trace(s,TraceKind::combine_committed));
    assert(s.heldItem("superglue")==1 && introOnly(s));
    until(s,605);
    // When the commit and selection coincide, Woody runs first.
    assert(s.pieNeighbor()->state==8 && s.heldItem("superglue")==int(!shouldCommit));
    assert(!diagnosticClickAction(s,bottle,"superglue"));
    until(s,606);
    if(start==592){
        // The rejected install has retired; a *new* click on this still-
        // visible bottle must fail because the NPC already reserved it.
        assert(!s.combineCommandPending() && m->pointerTarget(target).object==bottle);
        assert(dispatchDiagnosticPointer(s,*m,target,"superglue").result==Pointer::no_action);
    }
    until(s,607);
    const auto rows=s.drawRecords();
    for(const auto* name:{bottle,glued}){
        const auto& obj=row(rows,name);
        assert(!obj.active && !obj.animation && !obj.gfxOrder);
    }
    assert(row(rows,glued).incarnation==unsigned(shouldCommit));
    until(s,1000);
    const auto result=*s.pieNeighbor();
    assert(!s.combineCommandPending() && result.completedCycles==1 && result.points==(shouldCommit?20:0));
    assert(result.count==int(shouldCommit) && s.heldItem("superglue")==int(!shouldCommit));
    if(shouldCommit){
        assert(trace(s,TraceKind::combine_committed)==605 && begin+12==605);
    }else{
        assert(!trace(s,TraceKind::combine_committed) && introOnly(s) && !result.dirty);
        const auto& activations=s.activations();
        const auto lastWoody=std::find_if(activations.rbegin(),activations.rend(),[begin](const auto& a){
            return a.packet.object==u"woody" && a.logicFrame<=begin+12+362; // before his first idle gesture
        });
        assert(lastWoody!=activations.rend() && lastWoody->logicFrame==begin+12 &&
               lastWoody->packet.animation==row(s.drawRecords(),"woody").animation &&
               lastWoody->packet.animation!=u"use_mid" && lastWoody->packet.animation!=u"smile");
        // Re-select the new incarnation only after the clean actor has put it back.
        assert(dispatchDiagnosticPointer(s,*m,target,"superglue").result==Pointer::action);
        until(s,1040);
        const auto retry=s.drawRecords();
        assert(!s.heldItem("superglue") && !s.combineCommandPending() && !s.pieNeighbor()->points);
        assert(row(retry,glued).active && !row(retry,bottle).active && row(retry,bottle).incarnation==1);
    }
    assert(fs::is_empty(files.profile));
}

void playback(const Resources& files){
    RunSession s(files.data,true,files.profile);
    auto media=enter(s,files);
    const auto initial=s.drawRecords();
    const auto id=row(initial,glued).id;
    std::uint64_t rank=0;
    for(const auto& item:initial)rank=std::max(rank,item.gfxOrder.value_or(0));
    assert(dispatchDiagnosticPointer(s,*media,target,"superglue").result==Pointer::action);
    assert(s.combineCommandPending() && !s.combineNamed(bottle,"superglue"));
    std::array<std::uint8_t,96u*64u*4u> pixels{},stickyPixels{};
    r::PlaybackDraw pass{true,{-112,-466},{96,64},{pixels.data(),pixels.size(),0,96*4},{0,0,96,64}};
    std::vector<unsigned> masks{3};
    std::vector<std::string> actions;
    std::vector<std::pair<std::size_t,std::string>> stickyCues;
    unsigned stamp=0,removed=0,award=0,dirty=0,firstReturn=0,secondReturn=0;
    std::size_t use=0,sticky=0,shout=0,shave=0,useCue=0,shoutCue=0,pcmBytes=0;
    for(unsigned n=0;n<2300;++n){
        step(s);
        const auto f=s.sceneFrame();
        const auto who=*s.pieNeighbor();
        const auto& a=who.actor;
        const auto rows=s.drawRecords();
        const auto& base=row(rows,bottle);
        const auto& variant=row(rows,glued);
        const auto& grease=row(rows,tin);
        const auto& player=row(rows,"woody");
        const auto update=media->synchronize(r::Alpha::straight);
        assert(update && *update);
        const auto draw=media->draw(pass);
        assert(draw && *draw);
        const auto mask=unsigned(base.active)+2u*unsigned(grease.active)+4u*unsigned(variant.active);
        assert(!(base.active && variant.active) && variant.id==id && base.id==row(initial,bottle).id);
        assert(base.room=="toi" && base.point==anchor && grease.room=="toi" && grease.point==anchor);
        for(const auto* rec:{&base,&grease,&variant}){
            const auto& sprite=image(*draw,rec->name);
            assert(sprite.incarnation==rec->incarnation && sprite.queued==rec->active);
            if(!rec->active){
                assert(!rec->gfxOrder && !rec->animation && sprite.binding==r::DrawBindError::inactive);
                continue;
            }
            assert(rec->layer==1 && rec->gfxOrder && rec->animation==u"ms" && rec->room=="toi" && rec->point==anchor);
            assert(sprite.frame && sprite.frame->clip=="ms" && sprite.media==r::MediaError::none);
            assert(sprite.member==(rec==&variant?"toi/aftershave_glue/aftershave_glue.tga":
                                  rec==&base?"toi/aftershave/aftershave_ms.tga":"toi/grease/grease_ms.tga"));
        }
        if(mask!=masks.back()){
            if(mask==6){
                stamp=f;
                assert(s.actor() && s.actor()->actor()->location.position==shelf && player.animation==u"smile");
                assert(!s.combineCommandPending() && use==12 && trace(s,TraceKind::combine_started)+12==f);
                assert(trace(s,TraceKind::combine_committed)==f && variant.incarnation==1 && variant.gfxOrder==++rank);
                assert(media->pointerTarget(target).object==glued && !diagnosticClickAction(s,glued,"superglue"));
                assert(!who.points && !who.count && !who.dirty && s.soundRequests().size()==2);
                assert(s.soundRequests()[1].event==0 && s.soundRequests()[1].logicFrame==stamp);
                assert(s.routeToAdjacentRoom("anc"));
            }else{
                assert(a.room=="toi" && a.position==shelf);
                if(masks.back()==6){removed=f;assert(mask==2 && who.state==8 && !who.points);}
                if(mask==1 || mask==3){
                    const auto& restored=mask==1?base:grease;
                    // The last place drains the sequence and dispatches
                    // branch 1 in the very same actor update.
                    assert(who.state==(mask==1?12:1));
                    assert(restored.gfxOrder==++rank && restored.incarnation==who.completedCycles+1);
                }
            }
            masks.push_back(mask);
        }
        assert(s.heldItem("superglue")==int(!stamp) && s.heldItem("marker")==1);
        assert(variant.incarnation==unsigned(stamp!=0));
        if(removed)assert(!variant.active && variant.point==anchor && variant.room=="toi");
        const auto& woody=image(*draw,"woody");
        if(woody.queued && woody.progressed && woody.frame && woody.frame->clip=="use_mid"){
            assert(!stamp && woody.frame->index==use && player.point==shelf && player.room=="toi");
            ++use;
        }
        const auto& body=image(*draw,"neighbor");
        if(body.queued && body.progressed && body.frame && a.room=="toi"){
            const auto& clip=body.frame->clip;
            const auto index=body.frame->index;
            if(clip=="stickyaftershave" || clip=="shout2" || clip=="deo" || clip=="shave"){
                assert(!mask && a.position==basin && who.state==10);
                if(!index)actions.push_back(clip);
                if(clip=="stickyaftershave"){
                    assert(!who.points && !who.dirty && removed && who.presentationPreludes==1 && index==sticky);
                    if(index==42)stickyPixels=pixels;
                    ++sticky;
                }
                if(clip=="shout2"){
                    assert(who.points==20 && !who.dirty && index==shout);
                    if(index==0)assert(pixels!=stickyPixels);
                    ++shout;
                }
                if(clip=="shave"){assert(firstReturn && index==shave);++shave;}
            }
        }
        for(const auto& c:draw->cues){
            assert(c.media==r::MediaError::none && c.pcm && c.pcm->pcm.frames && c.pcm->pcm.sample_bytes);
            if(c.instance=="woody" && c.frame.clip=="use_mid"){
                assert(c.frame.index==1 && c.member=="sfx/use1.wav");
                ++useCue;
            }
            if(c.instance!="neighbor")continue;
            if(c.frame.clip=="stickyaftershave"){
                stickyCues.emplace_back(c.frame.index,c.member);
                pcmBytes+=c.pcm->pcm.sample_bytes;
            }
            if(c.frame.clip=="shout2"){
                assert(c.frame.index==0 && c.member=="sfx/na_shout1.wav");
                ++shoutCue;
            }
        }
        if(who.points && !award){
            award=f;
            assert(removed && sticky==57 && !mask && who.state==10 && !who.dirty);
            const auto& audio=s.soundRequests();
            assert(audio.size()==4 && audio[2].logicFrame==award && audio[2].event==3);
            assert(audio[3].logicFrame==award && !audio[3].event && audio[3].exactMusic=="music/jingle_joke.mp3");
        }
        if(who.dirty && !dirty){dirty=f;assert(award && dirty>award && shout==26);}
        assert(who.points==(award?20:0) && who.count==int(award!=0) && who.dirty==bool(dirty));
        assert(who.presentationPreludes<=1 && !who.timers.limit && !who.timers.combo_flag);
        if(award){
            const auto elapsed=f-award; // WorldTick decrements the 60-tick pause on the award tick itself.
            assert(who.timers.combo_pause==(elapsed<59?59-elapsed:0));
            assert(who.timers.combo_remaining==(elapsed<=59?204:elapsed<263?263-elapsed:0));
            assert(who.presentationPreludes==1 && s.soundRequests().size()==4);
        }else assert(!who.timers.combo_remaining && !who.timers.combo_pause);
        if(who.completedCycles && !firstReturn){
            assert(mask==3 && !variant.active && base.incarnation==1 && grease.incarnation==1 && dirty);
            assert(s.actor() && s.actor()->room()=="anc");
            firstReturn=f;
        }
        if(who.completedCycles==2){
            assert(mask==3 && base.incarnation==2 && grease.incarnation==2 && a.room=="kit");
            secondReturn=f;break;
        }
    }
    assert(useCue==1 && sticky==57 && shout==26 && shoutCue==1 && shave==43 && pcmBytes);
    // Frozen host replay, not an assertion about original wall-clock timing.
    assert(stamp==179 && removed==607 && award==697 && dirty==727 && firstReturn==994 && secondReturn==1912);
    assert(masks==std::vector<unsigned>({3,6,2,0,1,3,2,0,1,3}));
    assert(actions==std::vector<std::string>({"stickyaftershave","shout2","deo","shave","deo"}));
    const std::vector<std::pair<std::size_t,std::string>> expected{
        {4,"sfx/na_shave1.wav"},{13,"sfx/na_shave1.wav"},{20,"sfx/na_shave1.wav"},
        {32,"sfx/na_aftershave1.wav"},{36,"sfx/na_aftershave2.wav"},
        {41,"sfx/obj_squieek1.wav"},{42,"sfx/na_aaa_hurt5.wav"}};
    assert(stickyCues==expected);
    assert(s.openStage("level_pie")==OpenStage::not_in_catalog && s.isPieDiagnostic() && s.data().catalog().levels.size()==3);
    assert(s.openDiagnosticPie()==OpenStage::opened && !media->synchronize());
    const auto reset=*s.pieNeighbor();
    assert(!reset.points && !reset.count && !reset.dirty && !reset.completedCycles && !reset.presentationPreludes);
    assert(s.soundRequests().empty() && !s.heldItem("superglue") && !s.heldItem("marker"));
    assert(s.openStage("level_sofa")==OpenStage::opened && !s.pieNeighbor() && fs::is_empty(files.profile));
    std::cout<<"PIE_GLUE_OK install="<<stamp<<" removed="<<removed<<" award="<<award
             <<" dirty="<<dirty<<" returns="<<firstReturn<<","<<secondReturn<<" points=20 pcm_bytes="<<pcmBytes
             <<" clean_second=1 no_save=1\n";
}
} // namespace

int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const Resources files{argv[1],fs::current_path()/"pie-glue-profile",argc==4?argv[2]:"",argc==4?argv[3]:""};
    assert(fs::create_directory(files.profile));
    playback(files);
    // Host fixture schedule: one pre-contact tick, then the 11 operand
    // and its zero test. Failures are checked both while latched and removed.
    edge(files,591,true);
    edge(files,592,false);
    edge(files,600,false);
    std::cout<<"PIE_GLUE_EDGE_OK latched=1 interrupted=1 reselect=1\n";
}
