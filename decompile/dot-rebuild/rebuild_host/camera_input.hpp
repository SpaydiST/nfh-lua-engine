#pragma once
#include "run_session.hpp"
#include "../rebuild_scene_render/camera_focus.hpp"
#include <algorithm>
#include <cstdint>

namespace nfh::rebuild {
// Stock shortcuts.xml, not invented bindings for unassigned functions.
// E:412be0 emits 0 (press), 1 (release). E:4083ce handles named actions
// on release only. Arrows are separate state, including releases outside play.
inline bool cameraKey(b84::scene_render::SceneCamera& camera,
                      b84::scene_render::CameraFocusPolicy& policy,
                      const RunSession& run,std::uint32_t key,bool pressed,bool playing) {
    using namespace b84::scene_render;
    using Arrow=SceneCamera::Arrow;
    if(playing || !pressed)switch(key) {
        case 0x25: camera.arrow(Arrow::left,pressed);return true;
        case 0x26: camera.arrow(Arrow::up,pressed);return true;
        case 0x27: camera.arrow(Arrow::right,pressed);return true;
        case 0x28: camera.arrow(Arrow::down,pressed);return true;
    }
    const bool hold=key==0x23 || key=='1'; // End
    const bool center=key==0x24 || key=='3'; // Home
    if(!playing || (!hold && !center))return false;
    // E:4397d0 reads World+88, enabled on acknowledgement. NOT the end
    // of Woody's entrance animation. No camera action during the title.
    const auto* stage=run.data().active();
    if(pressed || !stage || run.episodeIntroPending())return true;
    if(hold){
        const auto records=run.drawRecords();
        const bool present=std::any_of(records.begin(),records.end(),[](const auto& record){
            return record.name=="neighbor" && record.active;
        });
        (void)policy.toggleNeighbor(present?std::optional<std::uint32_t>{0x20}:std::nullopt);
    }else if(const auto action=policy.center(FocusActor::woody);action.smooth){
        (void)focusFromRecords(camera,*action.smooth,stage->layout,run.drawRecords());
    }
    return true;
}

// The HUD has a separate route from center_neighbor and focus_neighbor.
// G:100147d0 handles click bit 4 only and queues a smooth +b0. It neither
// clears nor toggles the actor retained by the world. G:10003701 replaces
// a second click inside GetDoubleClickTime by 0x2000, ignored here.
struct PortraitCamera {
    std::uint32_t lastRelease=0;
    bool release(b84::scene_render::SceneCamera& camera,const RunSession& run,
                 std::uint32_t now,std::uint32_t doubleClickMs) {
        const auto* stage=run.data().active();
        if(!stage || run.episodeIntroPending() || run.terminalReport())return false;
        if(now-lastRelease<=doubleClickMs){lastRelease=0;return false;}
        lastRelease=now;
        return b84::scene_render::focusFromRecords(camera,b84::scene_render::FocusActor::neighbor,
                                                   stage->layout,run.drawRecords());
    }
};
} // namespace nfh::rebuild
