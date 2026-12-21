#pragma once

// Portable application-profile component for the Build 84 reconstruction.
// The v1 XML is a new, explicit interchange format, NOT the original .ngh.
#include <cstdint>
#include <filesystem>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace nfh::b84::rebuild {
enum class LevelState : std::uint8_t { illegal, locked, playable, finished, perfect };
enum class SetState : std::uint8_t { illegal, locked, playable, finished, bronze, silver, gold };

struct Level {
    std::string name;
    std::string set;
    LevelState state{LevelState::locked};
    std::int32_t reachable{}, score{}, quota{}, minquota{}, time{};
};
struct LevelSet {
    std::string name;
    std::string nextset;
    SetState state{SetState::locked};
};
struct Catalog {
    std::vector<LevelSet> sets;
    std::vector<Level> levels;
};
// A syntactically valid profile record for a level or set outside the loaded catalog.
struct ForeignRecord { bool level{}; std::string name, state; std::int32_t score{}, quota{}; };
struct RunResult {
    bool completed{};
    bool perfect{};
    std::int32_t score{};
};
struct UserDataError : std::runtime_error { using std::runtime_error::runtime_error; };

// Throws UserDataError for malformed XML or invalid field representations.
// UserData construction checks catalog-wide identity, grouping and nextset links.
Catalog parseCatalogXml(std::string_view xml);

class UserData {
public:
    // Normal load/save only ever use the reconstructed profile.
    static constexpr char filename[] = "userdata.rebuild.xml";
    explicit UserData(Catalog catalog);

    const Catalog& catalog() const noexcept { return state_; }
    const Level* findLevel(std::string_view) const noexcept;
    const LevelSet* findSet(std::string_view) const noexcept;
    bool recordRun(std::string_view level, RunResult result);
    // Apply the canonical record from a validated World win projection.
    // Unlike the generic run adapter, this keeps best quota and score tag separate.
    bool applyResolvedWorldRecord(std::string_view level, std::int32_t quota,
                                  std::int32_t scoreTag, LevelState rank) noexcept;
    void reset();
    // Recompute sequential sets using the verified Build 84 algorithm.
    void refreshProgress() noexcept;
    // Missing file -> false, resetting to defaults. Malformed/read failure ->
    // exception, preserving current state. Unknown records don't add levels, but
    // they are kept and written back by save() so progress for levels outside the
    // current catalog (another mod, an older build) is never erased.
    bool load(const std::filesystem::path& directory);
    // Write via staging followed by same-filesystem replacement.
    void save(const std::filesystem::path& directory) const;
    // In-memory equivalents; useful to hosts with their own filesystem.
    std::string writeXml() const;
    void readXml(std::string_view);
    // Diagnostic UTF-16LE XML stream bytes before any file packaging.
    // Not an on-disk userdata.ngh export. No file I/O.
    std::string writeBuild84XmlPayload() const;
    // Explicit, read-only Build 84 import. Requires the complete matching
    // catalog; malformed or noncanonical data leaves current state unchanged.
    void readBuild84Ngh(std::string_view packed);
    // Read one explicitly selected regular file and create a NEW rebuilt
    // profile in a separate existing directory. Never replaces an existing profile.
    // On failure throws UserDataError without committing in-memory changes.
    void importBuild84Profile(const std::filesystem::path& sourceFile,
                              const std::filesystem::path& rebuiltDirectory);
private:
    using Index = std::map<std::string, std::size_t, std::less<>>;
    Catalog base_;
    Catalog state_;
    Index sets_;
    Index levels_;
    // Valid profile records whose names are not in this catalog. Carried through
    // load -> save unchanged (v1 XML only).
    std::vector<ForeignRecord> foreign_;
    std::vector<std::vector<std::size_t>> members_;
    void recomputeProgress(Catalog&) const noexcept;
    Catalog parseProfile(std::string_view xml, bool originalPayload, std::vector<ForeignRecord>* foreign = nullptr) const;
    Catalog parseBuild84Ngh(std::string_view packed) const;
};
} // namespace nfh::b84::rebuild
