#include "camera_focus.hpp"
#include <cassert>
#include <cstdio>
#include <vector>

#ifdef NDEBUG
#error Focus policy verification requires assertions
#endif

using namespace nfh::b84::scene_render;
using Actor=FocusActor;

static bool at(PointI p,int x,int y) { return p.x==x && p.y==y; }

static void freeCamera() {
    SceneCamera c;
    using Arrow=SceneCamera::Arrow;
    assert(c.bind(SceneCamera::nativeView,{3000,1500},"r",{0,0}));
    c.pan({500,300});
    c.pointer(PointI{792,592});
    assert(!c.advance(8));
    c.pointer(PointI{793,593});
    assert(c.advance(8) && at(c.adjustment(),-502,-302));
    assert(c.advance(16) && at(c.adjustment(),-512,-312));
    c.arrow(Arrow::left,true);
    c.arrow(Arrow::right,true);
    assert(!c.advance(8)); // opposite arrows still override BOTH mouse axes
    c.arrow(Arrow::right,false);
    assert(c.advance(8) && at(c.adjustment(),-510,-312));
    c.arrow(Arrow::left,false);
    c.pointer(PointI{8,8});
    assert(!c.advance(8));
    c.pointer(PointI{7,7});
    assert(c.advance(32) && at(c.adjustment(),-490,-292));
    assert(c.advance(32) && at(c.adjustment(),-438,-240));
    assert(c.advance(32) && at(c.adjustment(),-374,-176));
    c.clearInput();
    assert(!c.advance(8));
    c.arrow(Arrow::down,true);
    assert(c.requestFocus({0,0},{775,482}));
    assert(c.advance(32) && at(c.adjustment(),-375,-176) && !c.targeting());
    assert(c.advance(8) && at(c.adjustment(),-375,-178));
    c.noteFocusPacket(); // unresolved packet suppresses one graphics pass
    assert(!c.advance(0) && !c.advance(8));
    assert(c.advance(8) && at(c.adjustment(),-375,-182));
    c.clearInput();
    assert(!c.advance(8));
    c.pointer(PointI{800,510});assert(!c.advance(16));
    c.pointer(PointI{799,600});assert(!c.advance(16));
    c.pointer(PointI{0,0});c.pointer({});assert(!c.advance(16));
    // Intro event is not inferred from global frame 2. Duplicate draws
    // may not issue another target; holding takes effect on a logic step.
    CameraFocusPolicy focus;
    unsigned woody=0,neighbor=0;
    const auto dispatch=[&](Actor actor){if(actor==Actor::woody)++woody;else ++neighbor;};
    focus.afterLogic(2,{},false,0,dispatch);
    focus.afterLogic(101,101,false,0,dispatch);
    focus.afterLogic(101,101,false,0,dispatch);
    assert(woody==1 && !neighbor);
    focus.toggleNeighbor(0x20);
    focus.afterLogic(101,101,false,0,dispatch);
    assert(!neighbor);
    focus.afterLogic(102,101,false,0,dispatch);
    focus.afterLogic(103,101,false,0,dispatch);
    assert(neighbor==2 && woody==1);
    assert(focus.pointer(1,0).consumesPointer);
    focus.afterLogic(104,101,false,0,dispatch);
    assert(neighbor==2 && woody==1);
    focus.afterLogic(105,101,true,0,dispatch);
    assert(focus.priority() && focus.held()==Actor::woody && woody==2);
}

int main() {
    freeCamera();
    CameraFocusPolicy policy;
    assert(!policy.autoscroll() && !policy.priority() && !policy.held());
    assert(policy.reactionPrelude().visitor68 && !policy.reactionPrelude().smooth);
    assert(!policy.pointer(1,0).consumesPointer);
    assert(!policy.afterEnabledWork().smooth);
    policy.setAutoscroll(true);
    assert(policy.reactionPrelude().visitor68 && policy.reactionPrelude().smooth==Actor::neighbor);
    assert(!policy.held());
    // Each selection updates the indicator, except a suppressed request.
    assert(policy.toggleNeighbor(std::nullopt).neighborIndicator==false);
    assert(policy.toggleNeighbor(1u).neighborIndicator==false);
    assert(!policy.held());
    assert(policy.toggleNeighbor(0x21u).neighborIndicator==true && policy.held()==Actor::neighbor);
    assert(policy.toggleNeighbor(0x21u).neighborIndicator==false && !policy.held());
    assert(policy.select(Actor::woody,0x20,true).neighborIndicator==false);
    assert(!policy.toggleNeighbor(0x20).neighborIndicator && policy.priority());
    assert(!policy.center(Actor::neighbor).smooth);
    assert(policy.pointer(1,0).consumesPointer && policy.held()==Actor::woody);
    assert(policy.select(Actor::neighbor,0x20,true).neighborIndicator==true);
    assert(policy.held()==Actor::neighbor && policy.priority());
    // Locking is independent of actor validation; a blocked empty selection
    // does not prevent a one-shot center via the second getter.
    assert(policy.select(Actor::woody,0,true).neighborIndicator==false);
    assert(policy.priority() && !policy.held());
    assert(policy.center(Actor::woody).smooth==Actor::woody);
    for(unsigned change=0;change<=7;++change)for(unsigned down=0;down<=7;++down) {
        CameraFocusPolicy free;
        free.toggleNeighbor(0x20);
        const auto result=free.pointer(change,down);
        const bool released=((change&1u) && !(down&1u)) || ((change&2u) && !(down&2u));
        assert(result.consumesPointer && !result.smooth);
        assert(result.neighborIndicator.has_value()==released);
        assert(!result.neighborIndicator.value_or(false) && bool(free.held())!=released);
    }
    {
        // The host feeds a running count of neighbour reactions.
        for(const bool on:{false,true}){
            CameraFocusPolicy p;
            p.setAutoscroll(on);
            std::vector<Actor> sent;
            const auto send=[&](Actor a){sent.push_back(a);};
            p.afterLogic(1,{},false,0,send);
            p.afterLogic(2,{},false,1,send);
            p.afterLogic(2,{},false,1,send); // repaint
            p.afterLogic(3,{},false,1,send);
            assert(sent.size()==(on?1u:0u) && (!on || sent[0]==Actor::neighbor));
            p.afterLogic(4,{},false,2,send);
            assert(sent.size()==(on?2u:0u));
        }
        CameraFocusPolicy late;
        std::vector<Actor> sent;
        const auto send=[&](Actor a){sent.push_back(a);};
        late.afterLogic(1,{},false,1,send);
        late.setAutoscroll(true); // enabling it does not replay an old reaction
        late.afterLogic(2,{},false,1,send);
        assert(sent.empty());
    }
    // Real Peep initial poses, but synthetic event sequencing. The previous
    // actor's room continues to own world-click coordinates.
    SceneCamera c;
    constexpr FocusPose woody{{3121,-40},{364,375}}, neighbor{{3,-45},{167,429}};
    assert(!applyFocus(c,policy.reactionPrelude(),woody,neighbor));
    assert(c.bind(SceneCamera::nativeView,{3526,736},"room3",woody.roomOrigin));
    assert(c.snapFocus(woody.roomOrigin,woody.localAnchor));
    assert(at(c.adjustment(),-2726,-29));
    assert(applyFocus(c,policy.reactionPrelude(),woody,neighbor));
    assert(at(c.target(),0,-78) && at(c.adjustment(),-2726,-29));
    assert(c.advance(16) && at(c.adjustment(),-2694,-61));
    const auto click=c.roomPoint({791,274},"room3");
    assert(click && at(*click,364,375));
    assert(!c.roomPoint({791,274},"lir"));
    for(unsigned i=0;i<500;++i) {
        assert(!applyFocus(c,policy.afterEnabledWork(),woody,neighbor));
        c.advance(16);
    }
    assert(at(c.adjustment(),0,-78)); // no automatic expiry
    CameraFocusPolicy loop(true);
    assert(loop.toggleNeighbor(0x20).neighborIndicator==true);
    auto back=loop.center(Actor::woody);
    assert(back.neighborIndicator==false && back.smooth==Actor::woody && !loop.held());
    assert(applyFocus(c,back,woody,neighbor) && at(c.target(),-2726,-29));
    assert(!applyFocus(c,loop.reactionPrelude(),woody,{}) && at(c.target(),-2726,-29));
    assert(applyFocus(c,loop.reactionPrelude(),woody,neighbor) && at(c.target(),0,-78));
    loop.select(Actor::woody,0x20,true);
    assert(applyFocus(c,loop.afterEnabledWork(),woody,neighbor) && at(c.target(),-2726,-29));
    // A late unresolved pose is not an implicit clear.
    assert(!applyFocus(c,loop.afterEnabledWork(),{},neighbor) && at(c.target(),-2726,-29));
    std::puts("CAMERA_FOCUS_OK autoscroll=off/on; priority; 64 pointer masks; ordered reaction, hold, center");
}
