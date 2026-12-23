#include "../rebuild_host/camera_input.hpp"
#include "../rebuild_host/diagnostic_pointer.hpp"
#include "../rebuild_host/episode_ui.hpp"

#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error Scene camera verification requires assertions
#endif

namespace {
using namespace nfh::rebuild;
using namespace nfh::b84::scene_render;

constexpr auto view=SceneCamera::nativeView;
static_assert(view.width==ui::width && view.height==ui::worldHeight);
bool at(PointI p,int x,int y) { return p.x==x && p.y==y; }

void math() {
    SceneCamera c;
    constexpr Extent level{2400,1600};
    assert(!c.worldPoint({0,0}));
    // A cold scene without a visible actor can be painted; no fake pose.
    assert(c.bind(view,level,"a",{500,200}));
    assert(at(c.adjustment(),0,0));
    assert(c.snapFocus({500,200},{500,500}));
    assert(at(c.adjustment(),-600,-394));
    assert(at(*c.roomPoint({400,306},"a"),500,500));
    assert(!c.roomPoint({400,306},"stale"));
    assert(!c.worldPoint({-1,0}) && !c.worldPoint({0,-1}));
    assert(!c.worldPoint({800,511}) && !c.worldPoint({799,512}));
    assert(at(*c.worldPoint({799,511}),1399,905));
    assert(c.requestFocus({500,200},{1000,480}));
    assert(at(c.target(),-1100,-374));
    assert(!c.advance(7));
    assert(c.advance(1) && at(c.adjustment(),-616,-378));
    assert(c.advance(16) && at(c.adjustment(),-648,-374));
    // The logical pixel maps against the OLD intermediate state, not target.
    assert(at(*c.roomPoint({400,306},"a"),548,480));
    assert(c.advance(39) && at(c.adjustment(),-712,-374));
    assert(c.advance(1) && at(c.adjustment(),-728,-374));
    assert(c.advance(47) && at(c.adjustment(),-792,-374));
    assert(!c.advance(1)); // debt dropped, including 7 extra ms
    assert(c.advance(0xffffffffu) && at(c.adjustment(),-856,-374));
    for(int i=0;i<20;++i)c.advance(16);
    assert(at(c.adjustment(),-1100,-374) && !c.advance(8));
    assert(!c.targeting());
    c.pan({-300,200});
    assert(at(c.adjustment(),-800,-574));
    assert(c.bind(view,level,"a",{500,200}) && !c.advance(16));
    assert(at(c.adjustment(),-800,-574));
    assert(c.requestFocus({500,200},{5,10}) && c.advance(8));
    assert(at(c.adjustment(),-784,-558));
    c.pan({1,1});
    assert(c.bind(view,level,"b",{1200,-40}) && !c.targeting());
    assert(at(c.adjustment(),-785,-559) && !c.roomPoint({2,3},"a"));
    assert(c.requestFocus({1200,-40},{50,400}) && c.advance(8));
    assert(at(c.adjustment(),-801,-543) && at(c.target(),-850,-54));
    assert(at(*c.roomPoint({449,221},"b"),50,804));
    constexpr auto low=(std::numeric_limits<std::int32_t>::min)();
    constexpr auto high=(std::numeric_limits<std::int32_t>::max)();
    c.pan({low,high});
    assert(at(c.adjustment(),0,-1088));
    c.pan({high,low});
    assert(at(c.adjustment(),-1600,0));
    assert(c.bind(view,{200,150},"small",{low,high}) && c.requestFocus({low,high},{low,high}));
    assert(at(c.adjustment(),0,0) && !c.roomPoint({0,0},"small"));
    assert(!c.worldPoint({200,0}) && !c.worldPoint({0,150}));
    assert(!c.bind(view,{0,150},"bad",{0,0}) && !c.worldPoint({0,0}));
    assert(!c.bind({10,-1},level,"bad",{0,0}));
    assert(!c.bind(view,level,"",{0,0}));
    // Check inverse and clipping across signed origins, mixed edges, and
    // extreme input values; widen the independent oracle before summing.
    const std::int32_t samples[]{low,-5000,-1,0,1,306,400,700,4000,high};
    for(const auto a:samples)for(const auto b:samples)for(const auto d:samples) {
        c={};
        assert(c.bind(view,level,"x",{a,b}) && c.snapFocus({a,b},{d,a}));
        const auto x=std::clamp(std::int64_t{400}-a-d,std::int64_t{-1600},std::int64_t{0});
        const auto y=std::clamp(std::int64_t{306}-b-a,std::int64_t{-1088},std::int64_t{0});
        assert(at(c.adjustment(),static_cast<int>(x),static_cast<int>(y)));
        const auto p=c.roomPoint({22,28},"x");
        const auto lx=22-x-a,ly=28-y-b;
        assert(bool(p)==(lx>=low && lx<=high && ly>=low && ly<=high));
        if(p)assert(p->x==lx && p->y==ly);
    }
}

struct CameraProbe {
    RunSession& run;
    HostMedia& media;
    SceneCamera camera{};
    std::optional<PointI> focus;
    unsigned redraws=0;
    CameraFocusPolicy policy{};
    unsigned received=0;

    // Mirror the host's visible data dependency, without a Windows timer.
    void update(bool tick) {
        const auto* room=run.data().observedRoom();
        const auto& layout=run.data().active()->layout;
        assert(room);
        focus.reset();
        for(const auto& record:run.drawRecords())
            if(record.name=="woody" && record.active && record.room && *record.room==room->name && record.point)
                focus=PointI{record.point->x,record.point->y};
        assert(camera.bindScene(view,layout,*room));
        if(tick) {
            policy.afterLogic(run.sceneFrame(),run.introFocusFrame(),false,run.reactionPreludes(),[&](FocusActor actor) {
                ++received;
                assert(focusFromRecords(camera,actor,layout,run.drawRecords()));
            });
            camera.advance(16);
        }
    }
    std::vector<std::uint8_t> redraw(bool progress=false) {
        const auto frame=run.sceneFrame();
        const auto ready=media.synchronize(Alpha::straight);
        assert(ready && *ready);
        std::vector<std::uint8_t> pixels(view.width*view.height*4,24);
        const auto pass=media.draw({progress,camera.adjustment(),view,
            {pixels.data(),pixels.size(),0,view.width*4},{0,0,view.width,view.height}});
        assert(pass && *pass && run.sceneFrame()==frame);
        if(!progress) {
            assert(pass->cues.empty());
            assert(std::none_of(pass->frames.begin(),pass->frames.end(),[](const auto& f){return f.progressed;}));
            ++redraws;
        }
        if(media.hasHouseBackground())assert(std::any_of(pixels.begin(),pixels.end(),[](auto p){return p!=24;}));
        return pixels;
    }
    bool step() {
        run.advanceScene();
        update(true);
        // Graphics-only timer intervals must not progress scene animation
        // or duplicate an already emitted sound cue.
        bool moved=false;
        for(int i=0;i<4;++i)if(camera.advance(16)) {
            moved=true;
            redraw();
        }
        return moved;
    }
    PointI click(PointI pixel,int x,int y,std::string_view expected) {
        const auto* room=run.data().observedRoom();
        assert(room);
        std::optional<PointI> mappedPoint;
        // Reproject to actual scaled borderless clients too. Test the first
        // physical pixel corresponding to the requested moving logical hit.
        for(auto area:{ui::fit(800,600),ui::fit(1920,1080),ui::fit(1255,1100),
                      ui::fit(1920,1080,true),ui::fit(1365,767,true),ui::fit(1080,1920,true)}) {
            const int cx=area.left+(pixel.x*(area.right-area.left)+799)/800;
            const int cy=area.top+(pixel.y*(area.bottom-area.top)+599)/600;
            const auto mapped=area.map(cx,cy);
            assert(mapped && mapped->x==pixel.x && mapped->y==pixel.y);
            assert(!area.map(area.left-1,cy) && !area.map(cx,area.bottom));
            mappedPoint=camera.roomPoint({mapped->x,mapped->y},room->name);
            assert(mappedPoint && at(*mappedPoint,x,y));
            if(!expected.empty())assert(media.pointerTarget(*mappedPoint).object==expected);
        }
        return mappedPoint.value();
    }
};

void shortcuts(RunSession& s) {
    assert(s.openStage("level_peep",true,RunSession::IntroGate::waitForPresentation)==OpenStage::opened);
    SceneCamera camera;
    CameraFocusPolicy focus;
    assert(camera.bindScene(view,s.data().active()->layout,*s.data().observedRoom()));
    const auto key=[&](unsigned code,bool down,bool playing=true){
        return cameraKey(camera,focus,s,code,down,playing);
    };
    assert(key(0x23,false) && key('3',false) && !camera.targeting() && !focus.held());
    assert(s.acknowledgeEpisodeIntro(s.sceneSerial()) && s.startupPending());
    assert(!key('2',false) && !key(0x61,false)); // no focus_mother handler, no numpad alias
    assert(!key(0x23,false,false) && !focus.held());
    assert(key('1',true) && key('1',true) && !focus.held());
    assert(key('1',false) && focus.held()==FocusActor::neighbor && !camera.targeting());
    assert(key(0x23,true) && focus.held());
    assert(key(0x23,false) && !focus.held());
    assert(key(0x23,false) && focus.held()==FocusActor::neighbor);
    assert(key('3',true) && !camera.targeting() && focus.held());
    assert(key('3',false) && !focus.held() && at(camera.target(),-2726,-29));
    camera.inspect({300,80});
    assert(key(0x27,true) && camera.advance(8) && at(camera.adjustment(),-302,-80));
    assert(key(0x27,false,false) && !camera.advance(8));
    assert(key(0x25,true) && key(0x28,true) && camera.advance(8) && at(camera.adjustment(),-300,-82));
    assert(key(0x25,false) && key(0x28,false) && !camera.advance(8));
    assert(key(0x26,true) && camera.advance(8) && at(camera.adjustment(),-300,-80));
    assert(key(0x26,false) && !camera.advance(8));
    assert(!key(0x24,false,false) && !camera.targeting());
    std::cout<<"CAMERA_KEYS_OK press/repeat, release gates, active entrance, center vs hold, arrow states\n";
}

void classic(RunSession& s,const std::filesystem::path& data,std::string_view stage) {
    assert(s.openStage(std::string(stage))==OpenStage::opened);
    auto media=HostMedia::bind(s,data);
    assert(media);
    CameraProbe p{s,*media,{},{}};
    assert(!s.introFocusFrame());
    p.update(false);
    assert(p.focus && at(*p.focus,380,218));
    if(stage=="level_mail")assert(at(p.camera.adjustment(),-617,-13));
    else assert(at(p.camera.adjustment(),-104,-9));
    p.redraw();
    int firstVisible=0,firstX=0,firstY=0;
    for(int tick=1;tick<=56;++tick) {
        p.step();
        const auto* room=s.data().observedRoom();
        if(room && p.focus && !firstVisible) {
            const auto pos=p.camera.adjustment();
            const auto x=room->offset.x+p.focus->x+pos.x;
            const auto y=room->offset.y+p.focus->y+pos.y;
            if(x>=0 && y>=0 && x<view.width && y<view.height) {
                firstVisible=tick;firstX=x;firstY=y;
                assert(at(*p.camera.roomPoint({x,y},room->name),p.focus->x,p.focus->y));
            }
        }
    }
    assert(s.introFocusFrame()==2 && p.received==1 && !p.camera.targeting());
    assert(firstVisible==14 && firstX==784 && firstY==373 && !s.startupPending() && s.actor() && s.actor()->room()=="anc");
    assert(p.focus && at(*p.focus,840,420));
    assert(at(p.camera.adjustment(),-628,-224));
    assert(at(*p.camera.roomPoint({537,373},"anc"),840,420));
    p.redraw();
    if(stage=="level_mail") {
        const auto ark=p.click({357,293},660,340,"anc/ark");
        assert(dispatchDiagnosticPointer(s,*media,ark).result==DiagnosticPointerResult::action);
        for(int i=0;i<100 && s.arkCommandPending();++i)p.step();
        assert(s.heldItem("mousetrap")==1);
        assert(p.received==1 && !p.camera.targeting() && at(p.camera.adjustment(),-628,-224));
    }
    std::cout<<"CAMERA "<<stage<<" first_anchor="<<firstVisible<<":"<<firstX<<","<<firstY
             <<" arrived=537,373 graphics_only="<<p.redraws<<'\n';
}

void peep(RunSession& s,const std::filesystem::path& data) {
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto media=HostMedia::bind(s,data);
    assert(media);
    CameraProbe p{s,*media,{},{}};
    p.update(false);
    assert(!s.introFocusFrame());
    assert(at(p.camera.adjustment(),0,-78));
    p.redraw();
    p.step();
    assert(at(p.camera.adjustment(),0,-78));
    p.update(false);
    assert(at(p.camera.adjustment(),0,-78));
    assert(!s.introFocusFrame());
    assert(p.step() && at(p.camera.adjustment(),-160,-29));
    assert(s.introFocusFrame()==2 && p.received==1);
    p.update(false);
    assert(p.received==1);
    for(int i=2;i<33;++i)p.step();
    assert(at(p.camera.adjustment(),-2726,-29));
    assert(p.redraws>65);
    assert(!s.startupPending());
    const auto frozen=p.redraw(true);
    p.camera.pan({-100,29});
    p.update(false);
    const auto shifted=p.redraw();
    if(media->hasHouseBackground()) {
        // Every shared pixel (including actors) moves together, not just
        // rectangles used for hit testing. No new animation frame on repaint.
        assert(frozen!=shifted);
        for(int row=0; row<view.height-29; ++row) {
            const auto from=frozen.begin()+(row+29)*view.width*4;
            const auto into=shifted.begin()+(row*view.width+100)*4;
            assert(std::equal(from,from+(view.width-100)*4,into));
        }
    }
    p.click({745,232},250,330,"room3/room2");
    // A redraw after a manual pan must not undo the pan.
    p.update(false);
    assert(!p.camera.advance(16) && at(p.camera.adjustment(),-2626,-58));
    assert(cameraKey(p.camera,p.policy,s,0x24,true,true) && !p.camera.targeting());
    assert(cameraKey(p.camera,p.policy,s,0x24,false,true) && p.camera.targeting());
    for(int offset=32;offset<=96;offset+=32) {
        assert(p.camera.advance(16));
        p.redraw();
        p.click({745-offset,261},250,330,"room3/room2");
    }
    assert(p.camera.advance(16) && !p.camera.advance(16));
    assert(p.redraw()==frozen);
    const auto door=p.click({645,261},250,330,"room3/room2");
    assert(dispatchDiagnosticPointer(s,*media,door).result==DiagnosticPointerResult::action);
    unsigned roomless=0;
    for(int i=0;i<200 && s.doorCommandPending();++i) {
        p.step();
        if(!p.focus)++roomless;
    }
    assert(roomless==24 && s.actor() && s.actor()->room()=="room2" && p.focus);
    assert(!p.camera.roomPoint({645,261},"room3"));
    for(int i=0;i<100 && p.camera.advance(16);++i)p.redraw();
    const auto* room=s.data().observedRoom();
    const auto pos=p.camera.adjustment();
    const int x=room->offset.x+p.focus->x+pos.x,y=room->offset.y+p.focus->y+pos.y;
    // The logical room changed, the camera did not follow Woody.
    assert(p.received==1 && !p.camera.targeting() && at(pos,-2726,-29));
    assert(x==544 && y==351);
    assert(at(*p.camera.roomPoint({x,y},"room2"),p.focus->x,p.focus->y));
    p.redraw();
    std::cout<<"CAMERA level_peep door=645,261 roomless="<<roomless
             <<" arrived="<<x<<","<<y<<" graphics_only="<<p.redraws<<'\n';
}
}
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    math();
    const std::filesystem::path data=argv[1];
    RunSession s(data,true);
    shortcuts(s);
    classic(s,data,"level_mail");
    classic(s,data,"level_sofa");
    peep(s,data);
}
