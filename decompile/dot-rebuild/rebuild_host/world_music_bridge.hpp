#pragma once
#include "../rebuild_audio/world_music.hpp"
#include "run_session.hpp"

namespace nfh::rebuild {
// Only on actual World ticks, including pre-ready ticks without jobs.
// Do not derive a fast override from proximity, score, or episode name.
inline std::optional<b84::audio::MusicMessage> worldMusicTick(
        b84::audio::WorldMusic& policy,const RunSession& session) noexcept {
    if(session.isPieDiagnostic() || session.terminalReport())return {};
    policy.observeSneak(session.playerSneaking());
    return policy.poll(session.sceneFrame());
}
}
