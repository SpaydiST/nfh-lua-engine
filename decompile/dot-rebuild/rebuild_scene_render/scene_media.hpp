#pragma once

#include "frame_binding.hpp"
#include "../rebuild_audio/pcm_wave.hpp"
#include "../rebuild_bnd/bnd.hpp"

namespace nfh::b84::scene_render {

// Resource confirmation only. None of these statuses advances the script,
// considers an invisible state an error at runtime, or schedules playback.
enum class MediaError {
    none, no_metadata, invalid_layer, invalid_reference, archive_unavailable,
    member_missing, bad_archive_payload, unsupported_payload, ambiguous_member
};

struct SceneTexture {
    std::optional<PreparedFrame> texture;
    MediaError error;
    FrameError frame_error = FrameError::none;
    tga::Error format_error = tga::Error::none;
};

// Exact logical TGA token; mounted media may resolve a unique case-only
// spelling difference in the full physical ZIP path (e.g. W_triumph).
// The archive argument must be the caller-selected, known graphics archive.
SceneTexture load_scene_texture(const BoundFrame& frame, const bnd::Archive* archive,
                                PointI origin, std::int32_t layer, Alpha alpha,
                                tga::DecodeOptions options = {});

struct PcmCue {
    bnd::Bytes bytes;
    audio::PcmInfo pcm;
};

struct SceneCue {
    std::optional<PcmCue> cue;
    MediaError error;
};

// Candidate is an explicit filename from a verified frame or event choice,
// not the action/event name; registrations are exact paths already checked
// in the caller-selected sfxdata.xml scope(s). The function doesn't select
// RNG variants, apply volume, infer a cue from a clip name, or play sound.
SceneCue load_scene_cue(std::string_view candidate,
                       const nfh84::assets::ArchiveNames& registrations,
                       const bnd::Archive* archive);

} // namespace nfh::b84::scene_render
