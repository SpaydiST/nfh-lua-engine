#pragma once
#include "run_session.hpp"
#include "../rebuild_bnd/media_archives.hpp"
#include "../rebuild_scene_render/media_playback.hpp"

namespace nfh::rebuild {
namespace scene_media=b84::scene_render;

// Device-independent view of one live scene, with no pending UI
// actions, camera guesses or automatic audio playback. The RunSession owner
// must outlive the bridge and explicitly select each advancing render pass.
class HostMedia {
public:
    static std::unique_ptr<HostMedia> bind(const RunSession&,const std::filesystem::path& data,
        const std::filesystem::path& graphicsOverride={},const std::filesystem::path& soundOverride={},
        std::string* bindError=nullptr);
    std::optional<scene_media::PlaybackUpdate> synchronize(std::optional<scene_media::Alpha> alpha={});
    std::optional<scene_media::PlaybackPass> draw(const scene_media::PlaybackDraw&);
    std::optional<scene_media::PointI> worldTextOrigin(std::string_view speaker,
        scene_media::PointI adjustment) const noexcept {
        if(!boundTo(run_))return {};
        return playback_.text_origin(speaker,adjustment);
    }
    struct PointerTarget {
        enum class Status { unavailable, none, floor, object, ambiguous };
        Status status;
        std::string object;
    };
    bool boundTo(const RunSession& run) const noexcept {return &run==&run_ && run.sceneSerial()==scene_;}
    PointerTarget pointerTarget(scene_media::PointI roomLocal) const;
    struct WorldTarget {
        enum class Status { unavailable, none, ambiguous, object, floor, roomGoto, illegal };
        Status status=Status::unavailable;
        std::string room{},object{};
        scene_media::PointI local{};
        scene_media::PointI hotspot{}; // Floor metadata, never the projected mouse x.
        std::uint64_t incarnation=0;
    };
    // Input +24 uses a WORLD point, not the current room as a pick mask.
    WorldTarget worldPointerTarget(scene_media::PointI world,bool hasHeld=false) const;
    bool hasGraphicsArchive() const noexcept {return graphics_.get()!=nullptr;}
    bool hasSoundArchive() const noexcept {return sound_.get()!=nullptr;}
    // This cache belongs to one scene and mounted graphics source. A valid
    // metadata path is reported even when that archive/member was absent.
    bool hasHouseBackground() const noexcept {return house_.texture.has_value() || animatedHouse_;}
    std::string_view houseMember() const noexcept {return houseMember_;}
    std::size_t houseLoadAttempts() const noexcept {return houseLoadAttempts_;}
    scene_media::MediaError houseError() const noexcept {return house_.error;}
    const bnd::MediaSource& graphicsSource() const noexcept {return graphics_;}
    const bnd::MediaSource& soundSource() const noexcept {return sound_;}
private:
    HostMedia(const RunSession& run,scene_media::SceneDrawCatalog catalog,nfh84::assets::ArchiveNames names)
        :run_(run),scene_(run.sceneSerial()),playback_(std::move(catalog),std::move(names)){}
    const RunSession& run_;
    std::uint64_t scene_;
    scene_media::MediaPlayback playback_;
    std::size_t next_=0;
    std::vector<scene_media::PlaybackSubject> scenery_; // the level's objects outside every room
    std::vector<scene_media::PlaybackActivation> sceneryStart_; // sent with the first snapshot
    bnd::MediaSource graphics_,sound_;
    nfh84::assets::ArchiveNames doors_;
    WorldTarget pickObject(scene_media::PointI point,const nfh84::config::Room* restrictRoom) const;
    void bindHouse(const nfh84::config::Layout&);
    void bindScenery(const nfh84::config::Layout&);
    scene_media::SceneTexture house_{{},scene_media::MediaError::no_metadata};
    bool animatedHouse_=false; // drawn as the first of the scenery
    std::string houseMember_;
    std::size_t houseLoadAttempts_=0;
    std::optional<scene_media::Alpha> houseAlpha_;
};
}
