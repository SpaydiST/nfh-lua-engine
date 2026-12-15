#include "camera_focus.hpp"
#include <cassert>
#include <cstdio>

#ifdef NDEBUG
#error Focus policy verification requires assertions
#endif

using namespace nfh::b84::scene_render;
using Actor=FocusActor;

static bool at(PointI p,int x,int y) { return p.x==x && p.y==y; }

int main() {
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
    // Real Peep initial poses, but synthetic event sequencing. The previous
    // actor's room continues to own world-click coordinates.
    SceneCamera c;
    constexpr FocusPose woody{{3121,-40},{364,375}}, neighbor{{3,-45},{167,429}};
    assert(!applyFocus(c,policy.reactionPrelude(),woody,neighbor));
    assert(c.update(SceneCamera::nativeView,{3526,736},"room3",woody.roomOrigin,woody.localAnchor,false));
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
