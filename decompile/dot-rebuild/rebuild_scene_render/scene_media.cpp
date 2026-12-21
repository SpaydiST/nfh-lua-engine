#include "scene_media.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace nfh::b84::scene_render {
namespace {
bool supported_cue_name(std::string_view name) noexcept {
    // All confirmed visual-slice cues are sfx/<ASCII basename>.wav.
    if (name.size()<=8 || name.size()>260 || name.substr(0,4)!="sfx/" ||
        name.substr(name.size()-4)!=".wav") return false;
    for (const char c : name.substr(4,name.size()-8)) {
        const bool ok=(c>='a' && c<='z') || (c>='A' && c<='Z') ||
                      (c>='0' && c<='9') || c=='_' || c=='-';
        if (!ok) return false;
    }
    return true;
}
}

SceneTexture load_scene_texture(const BoundFrame& frame, const bnd::Archive* archive,
                                PointI origin, std::int32_t layer, Alpha alpha,
                                tga::DecodeOptions options) {
    if (!frame) return {{},MediaError::no_metadata,frame.error};
    if (layer<0 || layer>4) return {{},MediaError::invalid_layer};
    const std::string name(frame.binding->image);
    const nfh84::assets::ArchiveNames exact{name};
    if (!exact_frame_member(*frame.binding,exact)) return {{},MediaError::invalid_reference};
    if (!archive) return {{},MediaError::archive_unavailable};
    bnd::Bytes bytes;
    try {
        const auto physical=archive->media_member(name);
        if (physical.empty()) return {{},MediaError::member_missing};
        bytes=archive->read(physical);
    } catch (const bnd::AmbiguousMediaMember&) {
        return {{},MediaError::ambiguous_member};
    } catch (const std::runtime_error&) {
        return {{},MediaError::bad_archive_payload};
    }
    auto prepared=prepare_frame(*frame.binding,exact,name,bytes,origin,layer,alpha,options);
    if (!prepared) return {{},MediaError::unsupported_payload,FrameError::none,prepared.texture_error};
    return {std::move(prepared.frame),MediaError::none};
}

SceneCue load_scene_cue(std::string_view candidate,
                       const nfh84::assets::ArchiveNames& registrations,
                       const bnd::Archive* archive) {
    const auto exact=registrations.find(candidate);
    if (!supported_cue_name(candidate) || exact==registrations.end()) return {{},MediaError::invalid_reference};
    if (!archive) return {{},MediaError::archive_unavailable};
    const std::string name(*exact);
    bnd::Bytes bytes;
    try {
        const auto physical=archive->media_member(name);
        if (physical.empty()) return {{},MediaError::member_missing};
        bytes=archive->read(physical);
    } catch (const bnd::AmbiguousMediaMember&) {
        return {{},MediaError::ambiguous_member};
    } catch (const std::runtime_error&) {
        return {{},MediaError::bad_archive_payload};
    }
    try {
        const auto info=audio::inspect_pcm(bytes);
        return {PcmCue{std::move(bytes),info},MediaError::none};
    } catch (const std::runtime_error&) {
        return {{},MediaError::unsupported_payload};
    }
}

} // namespace nfh::b84::scene_render
