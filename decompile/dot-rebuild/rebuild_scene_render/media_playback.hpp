#pragma once

#include "world_draw.hpp"

#include <memory>

namespace nfh::b84::scene_render {

// A host-owned registry supplies the exact local placement and current identity.
// A changed incarnation is a new drawable, even when both names are reused.
struct PlaybackSubject {
    std::string instance;
    std::string object;
    bool active = false;
    Residence residence = Residence::roomless;
    std::string room;
    std::optional<PointI> anchor;
    std::optional<std::int32_t> layer;
    std::optional<RectI> clip = std::nullopt; // Half-open, already in target coordinates.
    std::optional<Alpha> alpha = std::nullopt; // No normalization guessed from missing metadata.
    std::uint64_t incarnation = 0;
};

struct PlaybackActivation {
    std::string instance;
    std::string object;
    std::optional<std::string> clip; // Empty optional is the host's explicit clear, not a default pose.
    std::int32_t first = 0;
    std::uint64_t incarnation = 0;
    bool reverse_door_enter = false;
};

enum class SnapshotError { none, limit, invalid_subject, duplicate_instance, allocation };
enum class JournalStatus { applied, orphaned, stale, invalid_packet, unresolved_selection };
struct JournalResult {
    JournalStatus status;
    SelectionError selection = SelectionError::none;
};
struct PlaybackUpdate {
    SnapshotError error;
    std::vector<JournalResult> journal; // Exactly one result per input packet on accepted snapshots.
    explicit operator bool() const noexcept { return error==SnapshotError::none; }
};

struct PlaybackLimits {
    std::size_t max_subjects = 2048;
    std::size_t max_journal = 8192;
    std::size_t max_unique_textures = 256;
    std::size_t max_unique_cues = 256;
    std::size_t max_decoded_pixels = 16u*1024u*1024u;
    std::size_t max_pcm_bytes = 16u*1024u*1024u;
    Limits compose;
    tga::DecodeOptions texture;
};

// Borrowed, already decoded storage (valid for one render call). Submitting
// this as the first bucket-zero draw keeps target validation transactional.
struct PlaybackBackdrop {
    Sprite sprite;
    PointI world_origin;
};

struct PlaybackDraw {
    bool advance = false;
    PointI target_adjustment; // Already-resolved camera translation; not a world-space camera position.
    Extent target;
    raster::WriteRows target_rows;
    RectI viewport;
};

enum class ResourceState { not_requested, missing_alpha_policy, limited, attempted };

struct PlaybackFrame {
    std::string instance;
    std::optional<FrozenFrame> frame;
    DrawBindError binding = DrawBindError::none;
    std::string member; // Exact key even if unavailable; empty when metadata could not bind.
    std::optional<PointI> origin;
    ResourceState resource = ResourceState::not_requested;
    MediaError media = MediaError::none;
    tga::Error format = tga::Error::none;
    bool progressed = false;
    bool queued = false; // Submitted to composition; not a claim that the clip exposed pixels.
    std::uint64_t incarnation = 0;
};

struct PlaybackCue {
    std::string instance;
    FrozenFrame frame;
    std::string member;
    ResourceState resource;
    MediaError media = MediaError::none;
    std::shared_ptr<const PcmCue> pcm; // A validated candidate; no sound is played.
    std::uint64_t incarnation = 0;
};

struct PlaybackPass {
    Error error;
    std::vector<PlaybackFrame> frames; // In caller's snapshot order, including skipped records.
    std::vector<PlaybackCue> cues; // In ordinary native bucket/submission order; entries, not repaint echoes.
    explicit operator bool() const noexcept { return error==Error::none; }
};

class MediaPlayback {
public:
    // These are the explicitly provided union of exact registered names, not a filename search.
    MediaPlayback(SceneDrawCatalog catalog, nfh84::assets::ArchiveNames sound_registrations,
                  PlaybackLimits limits = {});
    // Animation cursors borrow the owned, stable catalog.
    MediaPlayback(const MediaPlayback&) = delete;
    MediaPlayback& operator=(const MediaPlayback&) = delete;
    MediaPlayback(MediaPlayback&&) = delete;
    MediaPlayback& operator=(MediaPlayback&&) = delete;

    // Snapshot input order is the supplied same-bucket order. This never
    // synthesizes activations from placement names or clip changes. Pure
    // coordinate-only updates retain the exact instance/object/incarnation's cursor.
    PlaybackUpdate update(std::vector<PlaybackSubject> subjects,
                          const std::vector<PlaybackActivation>& journal);

    // Advance only for this explicit draw pass. Missing media is local to
    // an item; composition failure commits neither cursors nor cue events.
    // Caller owns background initialization and both exact archive roles.
    const SceneDrawCatalog& catalog() const noexcept {return catalog_;}

    std::optional<PointI> text_origin(std::string_view instance,PointI target_adjustment) const noexcept;

    // Opt in only for one immutable, scene-mounted archive whose contents
    // and identity the caller keeps stable until unmounted. Other sources
    // passed solely to render use the per-pass decoder, never these bytes.
    void cacheTexturesFrom(const bnd::Archive* mounted,std::size_t maxPixels=6u*1024u*1024u,
                           std::size_t maxMembers=256) noexcept;
    struct TextureCacheStats {std::size_t members=0,pixels=0,hits=0;};
    TextureCacheStats textureCacheStats() const noexcept {
        return {cachedTextures_.size(),cachedPixels_,textureHits_};
    }
    PlaybackPass render(const PlaybackDraw&, const bnd::Archive* graphics = nullptr,
                        const bnd::Archive* sound = nullptr,
                        std::optional<PlaybackBackdrop> backdrop = std::nullopt);
private:
    struct Entry {
        PlaybackSubject live;
        DrawableClock clock;
    };
    SceneDrawCatalog catalog_;
    nfh84::assets::ArchiveNames sounds_;
    PlaybackLimits limits_;
    std::vector<Entry> entries_;
    std::map<std::string,std::size_t,std::less<>> indices_;

    struct CachedTexture {
        std::shared_ptr<const tga::Image> pixels;
        std::uint64_t used;
    };
    void rememberTexture(const std::string&,const std::shared_ptr<const tga::Image>&) noexcept;
    std::map<std::string,CachedTexture,std::less<>> cachedTextures_;
    const bnd::Archive* mountedGraphics_=nullptr; // never dereferenced outside render
    std::size_t maxTexturePixels_=0,maxTextureMembers_=0,cachedPixels_=0,textureHits_=0;
    std::uint64_t textureClock_=0;
};

} // namespace nfh::b84::scene_render
