#include "diagnostic_pointer.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <memory>
#include <string_view>
#include <utility>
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
constexpr Point shelf{475,390},table{550,395},basin{420,420},anchor{0,0};
struct Recipe {
    const char *base,*product,*item;
    r::PointI click;
    Point contact;
};
constexpr Recipe foam{"kit/whippedcream","kit/foamcream","shavingfoam",{522,305},table};
constexpr Recipe grease{"toi/grease","toi/grease_exchanged","hairrestorer",{490,325},shelf};
constexpr Recipe glue{"toi/aftershave","toi/aftershave_glue","superglue",{455,325},shelf};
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
    assert(!s.combineNamed(foam.base,foam.item) && !s.combineNamed(grease.base,grease.item));
    return m;
}

void click(RunSession& s,HostMedia& m,r::PointI p,std::string_view key,
           std::string_view item={},Pointer expected=Pointer::action){
    assert(m.pointerTarget(p).object==key);
    assert(dispatchDiagnosticPointer(s,m,p,item).result==expected);
}
void install(RunSession& s,HostMedia& m,const Recipe& recipe){
    assert(s.heldItem(recipe.item)==1);
    click(s,m,recipe.click,recipe.base,recipe.item);
    assert(s.combineCommandPending() && !s.combineNamed(recipe.base,recipe.item));
}

// Stock transfers on the take tick, not on request or on the opening pose.
void takeStock(RunSession& s,HostMedia& m,bool ark){
    if(ark){
        click(s,m,{660,340},"anc/ark");
        until(s,95);
        assert(s.heldItem(glue.item)==1 && s.heldItem("marker")==1);
    }
    const unsigned ready=ark?183:151;
    click(s,m,{55,320},"anc/toi");
    until(s,ready-26);
    assert(s.actor()->room()=="toi" && !s.combineNamed(grease.base,grease.item));
    click(s,m,{368,295},"toi/firstaid");
    while(s.sceneFrame()<ready){
        step(s);
        const auto f=s.sceneFrame();
        assert(s.heldItem(foam.item)==int(f>=ready-1) && s.heldItem(grease.item)==int(f>=ready-1));
        assert(s.arkCommandPending()==(f<ready));
    }
    const Point cabinet{405,420};
    assert(s.actor()->actor()->location.position==cabinet && introOnly(s));
    assert(!diagnosticClickAction(s,"toi/firstaid") && !s.combineNamed(foam.base,foam.item));
    click(s,m,grease.click,grease.base,foam.item,Pointer::no_action);
    click(s,m,glue.click,glue.base,grease.item,Pointer::no_action);
}
void kitchen(RunSession& s,HostMedia& m){
    click(s,m,{600,313},"toi/anc");
    until(s,s.sceneFrame()+34);
    click(s,m,{780,325},"anc/kit");
    until(s,s.sceneFrame()+75);
    assert(s.actor()->room()=="kit" && !s.combineNamed(grease.base,grease.item));
    click(s,m,foam.click,foam.base,grease.item,Pointer::no_action);
}

// Freeze both sides of the scheduler boundary. A commit on the dispatch
// tick goes first; a one-tick-late Use must retire without spending stock.
void edge(const Resources& files,bool cream,bool late){
    RunSession s(files.data,true,files.profile);
    auto m=enter(s,files);
    takeStock(s,*m,false);
    if(cream)kitchen(s,*m);
    const auto& r=cream?foam:grease;
    const auto& other=cream?grease:foam;
    const unsigned latch=cream?340:605;
    const unsigned start=latch-14+unsigned(late);
    assert(s.walkToInteraction(r.base));
    until(s,start-1);
    assert(s.actor()->actor()->location.position==r.contact && !s.actor()->target());
    const auto old=diagnosticClickAction(s,r.base,r.item);
    step(s);
    assert(old && old->kind==DiagnosticActionKind::combine && !dispatchDiagnosticAction(s,*old));
    install(s,*m,r);
    until(s,latch-1);
    assert(trace(s,TraceKind::combine_started)==start+2 && !trace(s,TraceKind::combine_committed));
    assert(introOnly(s) && s.heldItem(r.item)==1);
    step(s);
    assert(s.pieNeighbor()->state==(cream?6:8) && s.heldItem(r.item)==int(late));
    step(s);
    assert(!s.combineCommandPending() && !diagnosticClickAction(s,r.base,r.item));
    assert(!s.combineNamed(r.base,r.item) && s.heldItem(other.item)==1);
    if(late){
        click(s,*m,r.click,r.base,r.item,Pointer::no_action);
        const auto rows=s.drawRecords();
        assert(row(rows,r.base).active && !row(rows,r.product).active && !row(rows,r.product).incarnation);
        assert(row(rows,"woody").animation!=u"smile" && row(rows,"woody").animation!=u"use_mid");
        until(s,950);
        const auto clean=*s.pieNeighbor();
        assert(clean.completedCycles==1 && !clean.points && !clean.count && !clean.dirty && !clean.presentationPreludes);
        assert(s.heldItem(r.item)==1 && introOnly(s) && !trace(s,TraceKind::combine_committed));
        install(s,*m,r);
        until(s,964);
    }
    const auto rows=s.drawRecords();
    assert(trace(s,TraceKind::combine_committed)==(late?964:latch));
    assert(!s.heldItem(r.item) && s.heldItem(other.item)==1);
    assert(!row(rows,r.base).active && row(rows,r.product).active && row(rows,r.product).incarnation==1);
    const unsigned award=(cream?416:731)+(late?918:0);
    until(s,award-1);
    assert(!s.pieNeighbor()->points && s.pieNeighbor()->presentationPreludes==1);
    step(s);
    assert(s.pieNeighbor()->points==15 && s.pieNeighbor()->count==1 && !s.pieNeighbor()->dirty);
    assert(s.soundRequests().size()==4 && s.soundRequests()[2].event==3);
    until(s,award+300);
    assert(s.pieNeighbor()->dirty && s.pieNeighbor()->points==15 && s.pieNeighbor()->count==1);
    assert(fs::is_empty(files.profile));
}

// Even while the item itself is invisible in a hand, the same registration
// must survive until the authored Remove. A placed replacement is a new one.
void object(const std::vector<Record>& rows,const r::PlaybackPass& draw,const char* key,
            unsigned generation,bool active,bool invisible=false){
    const auto& obj=row(rows,key);
    const auto& sprite=image(draw,key);
    assert(obj.incarnation==generation && obj.active==active && sprite.incarnation==generation);
    assert(sprite.queued==(active && !invisible));
    if(!active){
        assert(!obj.gfxOrder && !obj.animation && sprite.binding==r::DrawBindError::inactive);
        return;
    }
    assert(obj.point==anchor && obj.layer==1 && obj.gfxOrder && obj.room==(key[0]=='k'?"kit":"toi"));
    if(invisible){assert(obj.animation==u"inv");return;}
    assert(obj.animation==u"ms" && sprite.frame && sprite.frame->clip=="ms" && sprite.media==r::MediaError::none);
    const std::string name(key);
    const auto member=name+"/"+name.substr(name.find('/')+1)+(name==glue.product?".tga":"_ms.tga");
    assert(sprite.member==member);
}

struct Pose {unsigned start,length;const char* clip;Phase phase;Point at;};
constexpr Pose poses[]{
    {342,31,"shavingfoam",Phase::cream,table},{375,40,"spit",Phase::eat_foam,table},
    {419,26,"shout2",Phase::shout,table},
    {683,57,"stickyaftershave",Phase::shave_glue,basin},{744,26,"shout2",Phase::shout,basin},
    {773,47,"deohair",Phase::grow_hair,basin},{824,92,"shout2_extra",Phase::shout,basin},
    {1462,31,"whippedcream",Phase::cream,table},{1494,29,"eatcake",Phase::eat,table},
    {1758,43,"shave",Phase::shave,basin},{1802,33,"deo",Phase::grease_hair,basin}
};
using Cues=std::vector<std::pair<unsigned,std::string>>;
void checkCues(const Cues& heard){
    Cues expected{
        {344,"give_take2"},{346,"na_shake3"},{348,"na_shake4"},{349,"na_shake3"},
        {351,"na_shake4"},{353,"na_shake3"},{357,"na_cream1"},{371,"give_take2"},
        {375,"na_eats_hm1"},{380,"na_eats1"},{391,"na_eats3"},{396,"na_shock_bah1"},{401,"na_brrr1"},
        {419,"na_shout1"},{744,"na_shout1"},{775,"na_happygrunt1"}};
    for(unsigned i=9;i<=21;++i)expected.emplace_back(773+i,i%2?"na_brush1":"na_brush2");
    expected.insert(expected.end(),{
        {796,"na_boingfx1"},{797,"na_use1"},{801,"na_aaa_whine1"},
        {824,"na_shout1"},{829,"na_run1"},{835,"na_run2"},{841,"na_run1"},{847,"na_run1"},
        {854,"na_step1"},{856,"na_aaa_long4"},{858,"na_step2"},{874,"na_backbreak1"},
        {875,"na_aaa_whine1"},{888,"na_wheeze4"},{895,"na_wheeze3"},{903,"na_wheeze4"},{911,"na_wheeze3"}});
    for(auto& c:expected)c.second="sfx/"+c.second+".wav";
    assert(heard==expected);
}

// A real Ark -> FirstAid -> kitchen -> bathroom itinerary. No score, stock,
// placement or actor injections. Frame numbers are a host regression oracle,
// not a claim that the original game ran on these ticks.
void triple(const Resources& files){
    RunSession s(files.data,true,files.profile);
    auto m=enter(s,files);
    takeStock(s,*m,true);
    kitchen(s,*m);
    assert(s.sceneFrame()==292);
    install(s,*m,foam);
    std::array<std::uint8_t,96u*64u*4u> pixels{},kitchenPixels{},sinkPixels{};
    r::PlaybackDraw pass{true,{-1120,-192},{96,64},{pixels.data(),pixels.size(),0,96*4},{0,0,96,64}};
    Cues cues;
    std::size_t pcmBytes=0;
    std::vector<unsigned> starts,commits,uses;
    for(unsigned f=293;f<=2068;++f){
        step(s);
        const auto who=*s.pieNeighbor();
        const auto rows=s.drawRecords();
        if(f==660)pass.target_adjustment={-112,-466};
        const auto update=m->synchronize(r::Alpha::straight);
        assert(update && *update);
        const auto draw=m->draw(pass);
        assert(draw && *draw);
        const auto& woody=image(*draw,"woody");
        const auto& body=image(*draw,"neighbor");
        for(const auto& pose:poses){
            const bool window=f>=pose.start && f<pose.start+pose.length;
            if(!window)continue;
            assert(who.phase==pose.phase && who.actor.position==pose.at);
            assert(who.actor.room==(pose.at==table?"kit":"toi") && who.state==(pose.at==table?6:10));
            assert(body.queued && body.progressed && body.frame && body.frame->clip==pose.clip);
            assert(body.frame->index==f-pose.start && body.media==r::MediaError::none && !body.member.empty());
        }
        if(f==396)kitchenPixels=pixels;
        if(f==419)assert(kitchenPixels!=pixels);
        if(f==796)sinkPixels=pixels;
        if(f==824)assert(sinkPixels!=pixels);
        for(const auto& c:draw->cues){
            assert(c.media==r::MediaError::none && c.pcm && c.pcm->pcm.frames && c.pcm->pcm.sample_bytes);
            const auto& clip=c.frame.clip;
            if(c.instance=="woody" && clip=="use_mid"){
                assert(c.frame.index==1 && c.member=="sfx/use1.wav");
                uses.push_back(f);
            }
            if(c.instance=="neighbor" && (clip=="shavingfoam" || clip=="spit" || clip=="deohair" ||
               clip=="shout2" || clip=="shout2_extra")){
                assert(body.frame && body.frame->index==c.frame.index && body.frame->clip==clip);
                cues.emplace_back(f,c.member);
                pcmBytes+=c.pcm->pcm.sample_bytes;
            }
        }
        object(rows,*draw,foam.base,f>=447,f<323 || f>=447,f>=1462 && f<1493);
        object(rows,*draw,foam.product,f>=323,f>=323 && f<447,f>=342 && f<373);
        object(rows,*draw,glue.base,(f>=942)+(f>=1860),f<463 || (f>=942 && f<1727) || f>=1860);
        object(rows,*draw,glue.product,f>=463,f>=463 && f<651);
        object(rows,*draw,grease.base,(f>=948)+(f>=1866),f<477 || (f>=948 && f<1733) || f>=1866);
        object(rows,*draw,grease.product,f>=477,f>=477 && f<657);
        assert(s.heldItem("marker")==1);
        for(const auto& [recipe,stamp]:{std::pair{foam,323u},std::pair{glue,463u},std::pair{grease,477u}}){
            assert(s.heldItem(recipe.item)==int(f<stamp));
            const auto& player=row(rows,"woody");
            if(f>=stamp-12 && f<stamp){
                assert(s.combineCommandPending() && player.point==recipe.contact && player.animation==u"use_mid");
                assert(woody.queued && woody.progressed && woody.frame && woody.frame->clip=="use_mid");
                assert(woody.frame->index==f-(stamp-12));
            }
            if(f==stamp){
                assert(!s.combineCommandPending() && player.point==recipe.contact && player.animation==u"smile");
                // The kitchen door overlaps this click. Once the original
                // can loses its earlier rank, the door wins the same-layer tie.
                assert(m->pointerTarget(recipe.click).object==(stamp==323?"kit/anc":recipe.product));
                assert(!diagnosticClickAction(s,recipe.product,recipe.item));
                assert(s.soundRequests().back().logicFrame==stamp && s.soundRequests().back().event==0);
            }
        }
        assert(who.points==(f>=416)*15+(f>=741)*20+(f>=821)*18);
        assert(who.count==(f>=416)+(f>=741)+(f>=821) && who.dirty==(f>=446));
        assert(who.presentationPreludes==unsigned((f>=374)+(f>=682)+(f>=772)));
        assert(who.completedCycles==unsigned((f>=1150)+(f>=2068)) && !who.timers.limit);
        const auto& audio=s.soundRequests();
        assert(audio.size()==1u+(f>=323)+(f>=463)+(f>=477)+2u*who.count);
        if(f==416 || f==741 || f==821){
            const auto& event=audio[audio.size()-2];
            assert(event.logicFrame==f && event.event==(f==821?4u:3u));
            assert(!audio.back().event && audio.back().logicFrame==f && audio.back().exactMusic=="music/jingle_joke.mp3");
            assert(who.timers.combo_remaining==204 && who.timers.combo_pause==59 && who.timers.combo_flag==(f==821));
        }
        if(f>=1150)assert(!who.timers.combo_flag && !who.timers.combo_remaining && !who.timers.combo_pause);
        if(f==323)click(s,*m,{447,325},"kit/anc");
        if(f==368)click(s,*m,{55,320},"anc/toi");
        if(f==442)install(s,*m,glue);
        if(f==463)install(s,*m,grease);
        if(f==477)click(s,*m,{600,313},"toi/anc");
        if(f>=512)assert(s.actor()->room()=="anc" && !s.doorCommandPending());
    }
    for(const auto& event:s.trace()){
        if(event.kind==TraceKind::combine_started)starts.push_back(event.frame);
        if(event.kind==TraceKind::combine_committed)commits.push_back(event.frame);
    }
    assert(starts==std::vector<unsigned>({311,451,465}) && commits==std::vector<unsigned>({323,463,477}));
    assert(uses==std::vector<unsigned>({312,452,466}) && pcmBytes);
    checkCues(cues);
    assert(s.openStage("level_pie")==OpenStage::not_in_catalog && s.isPieDiagnostic());
    assert(s.openDiagnosticPie()==OpenStage::opened && !m->synchronize());
    const auto reset=*s.pieNeighbor();
    assert(!reset.points && !reset.count && !reset.dirty && !reset.completedCycles && !reset.presentationPreludes);
    assert(diagnosticItems(s).empty() && s.soundRequests().empty());
    assert(s.openStage("level_sofa")==OpenStage::opened && !s.pieNeighbor() && fs::is_empty(files.profile));
    std::cout<<"PIE_NEW_TRICKS_OK installs=323,463,477 awards=416,741,821 points=15,35,53"
             <<" returns=1150,2068 pcm_cues="<<cues.size()<<" pcm_bytes="<<pcmBytes<<" clean_second=1 no_save=1\n";
}
} // namespace

int main(int argc,char** argv){
    if(argc!=2 && argc!=4)return 2;
    const Resources files{argv[1],fs::current_path()/"pie-tricks-profile",argc==4?argv[2]:"",argc==4?argv[3]:""};
    assert(fs::create_directory(files.profile));
    triple(files);
    for(bool cream:{true,false})for(bool late:{false,true})edge(files,cream,late);
    std::cout<<"PIE_NEW_TRICKS_EDGE_OK cream=340 grease=605 cancelled=2 reselected=2\n";
}
