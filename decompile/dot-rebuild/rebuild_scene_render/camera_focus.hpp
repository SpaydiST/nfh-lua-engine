#pragma once

#include "scene_camera.hpp"

namespace nfh::b84::scene_render {

enum class FocusActor { woody, neighbor };

// An ordered emission, NOT a permanent target. Optional false means a
// delivered "not neighbor" indicator; nullopt means no indicator packet.
struct FocusEvents {
    bool visitor68=false;
    std::optional<bool> neighborIndicator;
    std::optional<FocusActor> smooth;
    bool consumesPointer=false;
};

class CameraFocusPolicy {
public:
    // New GameOptions +4 starts at 0. Do not equate this with the time limit.
    explicit CameraFocusPolicy(bool autoscroll=false) noexcept : autoscroll_(autoscroll) {}
    void setAutoscroll(bool value) noexcept { autoscroll_=value; }
    bool autoscroll() const noexcept { return autoscroll_; }
    std::optional<FocusActor> held() const noexcept { return held_; }
    bool priority() const noexcept { return priority_; }

    // World +0x40 (0x4388e0). Null flags mean the requested object lookup
    // failed. Unlike the +0xb0 one-shot message this tests active bit 0x20.
    FocusEvents select(std::optional<FocusActor> actor,std::optional<std::uint32_t> flags,
                       bool priority) noexcept {
        if(priority_ && !priority)return {};
        held_=actor && (flags.value_or(0)&0x20u)?actor:std::nullopt;
        priority_=priority; // independent even when an invalid actor was cleared
        return {false,held_==FocusActor::neighbor,{},false};
    }

    // focus_neighbor is a toggle, not a centered-once operation.
    FocusEvents toggleNeighbor(std::optional<std::uint32_t> neighborFlags) noexcept {
        return held_?select({},{},false):select(FocusActor::neighbor,neighborFlags,false);
    }

    // center_woody / center_neighbor clear a normal retained target, then
    // check the getter again. A surviving priority target blocks the command.
    FocusEvents center(FocusActor actor) noexcept {
        FocusEvents out;
        if(held_)out=select({},{},false);
        if(!held_)out.smooth=actor;
        return out;
    }

    // Only the native camera capture branch, after UI capture has declined.
    // Both press and release are consumed. A release attempts a normal clear,
    // not a simultaneous world click and not an implied return to Woody.
    FocusEvents pointer(std::uint16_t changed,std::uint16_t down) noexcept {
        if(!held_)return {};
        FocusEvents out;
        if((changed & ~down & 3)!=0)out=select({},{},false);
        out.consumesPointer=true;
        return out;
    }

    // First +0x68; then a single smooth request when autoscroll is enabled.
    // The prelude does not select persistent focus or arm a return timer.
    FocusEvents reactionPrelude() const noexcept {
        FocusEvents out;
        out.visitor68=true;
        if(autoscroll_)out.smooth=FocusActor::neighbor;
        return out;
    }

    // Call once in the enabled-world tail, AFTER actor updates and timers.
    // Keep requests in source order: if both resolve, this one supersedes a
    // prelude target. No held actor means no further command, not "Woody".
    FocusEvents afterEnabledWork() const noexcept {
        return {false,{},held_,false};
    }
    // A redraw or duplicate notification for the same frame is not a
    // second world step. Reset on stage replacement with the rest of policy.
    template<class Dispatch>
    void afterLogic(std::uint32_t frame,std::optional<std::uint32_t> introFrame,
                    bool forceWoody,std::uint32_t reactionPreludes,Dispatch&& dispatch) {
        if(lastFrame_==frame)return;
        lastFrame_=frame;
        if(introFrame==frame)dispatch(FocusActor::woody);
        // 47b415: every neighbour reaction starts with this callback. It is
        // sent from the actor update, so a retained target still wins below.
        if(preludes_!=reactionPreludes){
            preludes_=reactionPreludes;
            if(const auto focus=reactionPrelude().smooth)dispatch(*focus);
        }
        if(forceWoody && !forced_)(void)select(FocusActor::woody,0x20u,true);
        forced_=forceWoody;
        if(const auto focus=afterEnabledWork().smooth)dispatch(*focus);
    }
private:
    std::optional<std::uint32_t> lastFrame_;
    std::uint32_t preludes_=0;
    bool forced_=false;
    bool autoscroll_=false;
    std::optional<FocusActor> held_;
    bool priority_=false;
};

struct FocusPose {
    PointI roomOrigin;
    PointI localAnchor;
};

// The caller owns live actor identity, pose lifetime and observation order.
// A missing resolved pose must not erase a preceding valid request. No
// traversal of a dialogue, script queue or gameplay registry during render.
inline bool applyFocus(SceneCamera& camera,const FocusEvents& event,
                       std::optional<FocusPose> woody,std::optional<FocusPose> neighbor) noexcept {
    if(!event.smooth)return false;
    camera.noteFocusPacket();
    const auto& pose=*event.smooth==FocusActor::woody?woody:neighbor;
    return pose && camera.requestFocus(pose->roomOrigin,pose->localAnchor);
}

// Lookup happens only for an emitted packet, never to chase a moving actor.
template<class Records>
inline bool focusFromRecords(SceneCamera& camera,FocusActor who,
                             const nfh84::config::Layout& layout,const Records& records) {
    camera.noteFocusPacket();
    const auto* name=who==FocusActor::woody?"woody":"neighbor";
    for(const auto& record:records){
        if(!record.active || record.name!=name || !record.point || !record.room)continue;
        for(const auto& room:layout.rooms)
            if(room.name==*record.room)
                return camera.requestFocus({room.offset.x,room.offset.y},{record.point->x,record.point->y});
    }
    return false;
}

} // namespace nfh::b84::scene_render
