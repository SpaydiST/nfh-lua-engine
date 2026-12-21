#pragma once

#include "../rebuild_assetmap/asset_map.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

namespace nfh::b84::scene_render {

// A selected input scope: generic/anims.xml or one episode's anims.xml.
// The visual parser remains shared with FrameBinding; this extension indexes
// exact frame-sfx operands by the same graphics object, clip and frame slot.
class AnimationMedia {
public:
    using Sounds = std::vector<std::optional<std::string>>;

    static AnimationMedia parse(std::string_view xml);
    const nfh84::assets::AnimationIndex& animations() const noexcept { return animations_; }
    const Sounds* sounds(std::string_view gfx_key, std::string_view clip) const noexcept;
private:
    nfh84::assets::AnimationIndex animations_;
    std::map<std::string, std::map<std::string, Sounds, std::less<>>, std::less<>> sounds_;
};

// Scope-explicit filename membership, not native slot IDs, registration
// precedence, or mixer gains. Repeated file names deduplicate intentionally.
nfh84::assets::ArchiveNames parse_sound_filenames(std::string_view xml);

enum class ActivationError {
    none, no_object, no_gfx_object, no_animation, too_many_frames
};

struct AnimationSample {
    std::optional<std::size_t> index;
    std::optional<std::string_view> image;
    std::optional<std::string_view> cue; // Exact frame operand. Not a playback claim.
    bool progressed = false;
};

// One cursor per active drawable selection. Media must outlive the clock and
// stay in place; returned views borrow its storage. The host chooses the
// effective scope. Call render_pass(true) once per explicitly advancing
// native-equivalent draw, not blindly once per logic update or repaint.
class AnimationClock {
public:
    // The incoming packet is already an activation: each call resets the
    // cursor even for the same clip. Logical dedup is upstream of the packet.
    // A missing requested clip clears the previous result, not a fallback.
    ActivationError activate(const AnimationMedia&, std::string_view gfx,
                             std::string_view clip, std::int32_t start_frame) noexcept;
    ActivationError activate_object(const AnimationMedia&, const nfh84::assets::ObjectIndex&,
                                    std::string_view object, std::optional<std::string_view> clip,
                                    std::int32_t start_frame) noexcept;
    void clear() noexcept;
    AnimationSample render_pass(bool advance) noexcept;
    AnimationSample current() const noexcept; // Pure repaint view; never a cue.
private:
    const nfh84::assets::Animation* track_ = nullptr;
    const AnimationMedia::Sounds* sounds_ = nullptr;
    std::int32_t cursor_ = -1;
};

} // namespace nfh::b84::scene_render
