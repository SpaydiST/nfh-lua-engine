#pragma once

#include "animation_clock.hpp"
#include "scene_media.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <array>
#include <string>

namespace nfh::b84::scene_render {

// A watched instance supplies its own room-local position, effective
// layer, and membership. A deliberately global object is distinct from a
// roomless actor in a doorway. Strings borrow caller storage during plan().
enum class Residence { room, global, roomless };
struct DrawSubject {
    std::string_view object;
    bool active;
    Residence residence;
    std::string_view room;
    std::optional<PointI> anchor;
    std::optional<std::int32_t> layer;
};
struct FrozenFrame {
    std::string object;
    std::string clip;
    std::size_t index;
};
struct DrawScopeSource {
    std::string_view objects;
    std::string_view animations;
    std::string_view graphics;
};

enum class DrawBindError {
    none, inactive, roomless, unknown_room, missing_anchor, missing_layer,
    special_layer, mismatched_object, ambiguous_graphic, no_graphic,
    ambiguous_animation, no_animation, no_frame, no_image, no_offset,
    conflicting_offset, coordinate_range, invalid_member
};
struct DrawablePlan {
    FrameBinding binding; // Scoped metadata views; the catalog owns them.
    PointI origin;
    std::int32_t layer;
    std::string member; // Native world file-system key, exact case.
};
struct DrawPlan {
    std::optional<DrawablePlan> value;
    DrawBindError error;
    explicit operator bool() const noexcept { return value.has_value(); }
};

enum class SelectionError { none, no_graphic, ambiguous_graphic, no_animation, ambiguous_animation, too_many_frames };
struct FrameEntry {
    std::optional<FrozenFrame> frame;
    std::optional<std::string_view> cue;
    bool progressed;
};

class SceneDrawCatalog;

// A logical animation activation and the advancing-draw pulse occur
// outside planning/composition. A frozen packet survives later advances
// and can be drawn repeatedly without replaying frame-entry sounds.
class DrawableClock {
public:
    SelectionError activate(const SceneDrawCatalog&, std::string_view object,
                            std::optional<std::string_view> clip, std::int32_t first,
                            bool reverse_door_enter=false);
    FrameEntry render_pass(bool advance);
    FrameEntry current() const;
private:
    AnimationClock clock_;
    std::string object_, clip_;
    FrameEntry packet(const AnimationSample&) const;
};

class SceneDrawCatalog {
public:
    // The primary and secondary metadata scopes are never a hidden
    // "try fallback" for clips. Only unique tracks or exactly equal
    // *definition facets* may participate; conflicting offsets fail.
    static SceneDrawCatalog parse(const nfh84::config::Layout&,
                                  DrawScopeSource generic, DrawScopeSource episode);
    DrawBindError subject_status(const DrawSubject&) const noexcept;
    DrawPlan plan(const DrawSubject&, const FrozenFrame&,
                  PointI target_adjustment) const;
    // Authored pointer regions are independent of frame dimensions and image alpha.
    bool hit_region(const DrawSubject&,std::string_view clip,PointI room_local) const noexcept;
    // A text region belongs to the GFX definition, not to an animation frame.
    std::optional<PointI> text_origin(const DrawSubject&,PointI target_adjustment) const noexcept;
    // A cached world backdrop must not suppress a frame change or a cue.
    bool is_static_loop(std::string_view object,std::string_view clip) const noexcept;
private:
    friend class DrawableClock;
    struct GraphicDefinition { std::optional<std::string> gfx; PointI pivot; bool authoredPivot=false; };
    struct Region { PointI position, size; };
    struct Scope {
        std::map<std::string,GraphicDefinition,std::less<>> definitions;
        AnimationMedia animation;
        std::map<std::string,std::vector<Region>,std::less<>> regions;
        std::map<std::string,PointI,std::less<>> textRegions;
        nfh84::assets::NativeGfxIndex offsets;
    };
    struct Selection {
        const GraphicDefinition* definition;
        const Scope* scope;
        SelectionError error;
    };
    static Scope parse_scope(DrawScopeSource);
    Selection track(std::string_view object,std::string_view clip) const noexcept;
    std::array<Scope,2> scopes_;
    std::map<std::string,PointI,std::less<>> rooms_;
};

// The native ordinary in-world file message concatenates the graphics
// OBJECT KEY, literal '/' and exact IMAGE field. This is not the logical
// placement ID, a basename search, or a rule for GUI/raw image loads.
std::optional<std::string> native_world_member(const FrameBinding&);

// Validates the same scoped binding-derived key at read time. Alpha,
// viewport and final draw-list order still belong to the rendering host.
SceneTexture load_world_texture(const DrawablePlan&, const nfh::bnd::Archive*,
                                Alpha, tga::DecodeOptions = {});

} // namespace nfh::b84::scene_render
