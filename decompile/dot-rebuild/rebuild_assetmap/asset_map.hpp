#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace nfh84::assets {

struct Error : std::runtime_error { using std::runtime_error::runtime_error; };
// Strict attribute-only subset shared by asset and dialog readers.
// Returns owned nodes; no external entities or filesystem access.
struct AttributeNode {
    std::string tag;
    std::map<std::string, std::string, std::less<>> attrs;
    std::vector<AttributeNode> children;
};
std::vector<AttributeNode> parseAttributeXml(std::string_view xml);

enum class State : std::size_t { normal = 0, hover = 1, pressed = 2 };
enum class DefKind { object, door, actor, icon };

struct AnimationSpeedDef {
    std::string animation;
    // Distinguish an omitted field from a zero supplied in the object XML.
    std::optional<std::int32_t> speed, start, noise;
};
struct HotspotOffset { std::int32_t x, y; };
struct HotspotDef {
    std::string name;
    std::optional<HotspotOffset> offset;
};
struct ActionDef {
    std::string name, actor;
    // `auto` is distinct from a numeric zero until the caller binds the
    // verified native action-table context. Never use sprite frame counts.
    std::optional<std::int32_t> explicitTicks;
    std::optional<std::string> actorBegin, actorAfter, objectBegin, objectAfter;
    std::optional<std::string> behavior, behaviorActor;
    std::optional<std::int32_t> noise;
    bool hasAlwaysAttribute = false;
};
struct Object {
    DefKind kind;
    // A logical graphics object name, NOT an archive path.
    std::optional<std::string> gfxKey;
    std::vector<AnimationSpeedDef> speeds; // Direct speed children of an actor.
    std::vector<HotspotDef> hotspots; // Ordered direct definitions; duplicates are preserved.
    std::vector<ActionDef> actions{};
    std::vector<std::string> flags{}, defaultActions{};
    std::vector<std::pair<std::string,std::int32_t>> contents{};
    // Exact actor binding. Ambiguous authored pairs fail closed.
    const ActionDef* uniqueAction(std::string_view action, std::string_view actor) const noexcept;
};
struct Inventory {
    std::array<std::optional<std::string>, 3> paths;
    const std::string* image(State state) const noexcept;
};
struct ObjectIndex {
    std::map<std::string, Object, std::less<>> objects;
    std::map<std::string, Inventory, std::less<>> inventory;
    const Object* object(std::string_view name) const noexcept;
    const Inventory* item(std::string_view name) const noexcept;
};

enum class Playback { loop, oneshot };
struct Frame {
    // When omitted in XML, do not synthesize a replacement image.
    std::optional<std::string> gfx;
};
struct Animation {
    Playback playback;
    std::vector<Frame> frames;
};
using AnimationSet = std::map<std::string, Animation, std::less<>>;
struct AnimationIndex {
    std::map<std::string, AnimationSet, std::less<>> objects;
    const Animation* find(std::string_view gfxKey, std::string_view animation) const noexcept;
};

using ArchiveNames = std::set<std::string, std::less<>>;
ObjectIndex parseObjectsXml(std::string_view xml);
// The one object table of a running level: generic/objects.xml first, then the
// level's own file added to it by the rules of a repeated definition.
ObjectIndex overlay(ObjectIndex base, const ObjectIndex& level);
AnimationIndex parseAnimsXml(std::string_view xml);

// A file row and its enclosing gfxdata/object groups, in input order. The
// native attribute names and fallback/precedence are not assumed here.
using MetadataFields = std::map<std::string, std::string, std::less<>>;
struct GfxDataGroup {
    std::string tag;
    MetadataFields fields;
};
struct GfxDataFile {
    std::vector<GfxDataGroup> groups;
    MetadataFields fields;
};
struct GfxDataIndex {
    std::size_t objects = 0;
    std::size_t gfxdataBlocks = 0;
    std::vector<GfxDataFile> files;
};
GfxDataIndex indexGfxDataXml(std::string_view xml);

// Native Build 84 gamedata.bnd stores a signed offset per (graphics object,
// frame image name). The image is a basename shared with anims.xml, not a
// separate alias target and not a proven full gfxdata.bnd archive path.
struct GfxImage {
    std::int32_t offsetX, offsetY;
};
using GfxImageSet = std::map<std::string, GfxImage, std::less<>>;
struct NativeGfxIndex {
    std::size_t fileCount = 0;
    std::map<std::string, GfxImageSet, std::less<>> objects;
    const GfxImage* find(std::string_view gfxObject, std::string_view image) const noexcept;
};
// Parses one scope (generic or an episode); exact keys only. Cross-scope
// selection, archive paths and precedence are intentionally left to callers.
NativeGfxIndex parseNativeGfxDataXml(std::string_view xml);

class ExplicitGfxAliases {
public:
    // Only use selectors whose semantics have been verified for the input set.
    // A row with either field populated must have both. Duplicate logical
    // names are rejected even if their TGA values happen to match.
    ExplicitGfxAliases(const std::vector<GfxDataFile>& files,
                       std::string_view aliasAttribute, std::string_view tgaAttribute);
    std::size_t size() const noexcept { return paths_.size(); }
    const std::string* path(std::string_view logical) const noexcept;
    // Exact match. Missing aliases or entries never trigger a basename,
    // implicit identity, case-insensitive or cross-catalog fallback.
    std::optional<std::string_view> resolve(std::string_view logical,
                                            const ArchiveNames& entries) const noexcept;
private:
    MetadataFields paths_;
};

// An exact relative image name present in the caller's archive listing.
// Does not consult explicit aliases or invent a fallback search.
std::optional<std::string_view> exactArchiveSprite(std::string_view candidate,
                                                 const ArchiveNames& entries) noexcept;

} // namespace nfh84::assets
