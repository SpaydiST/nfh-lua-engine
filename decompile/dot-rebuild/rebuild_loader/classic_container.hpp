#pragma once

#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_motion/interaction_reach.hpp"
#include "../rebuild_timing/animation_timing.hpp"

#include <array>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>

namespace nfh84::classic_container {

namespace jt = nfh::b84::rebuild::timing;
namespace motion = nfh::b84::motion;

enum class Episode { sofa, mail, pie };
enum class Source { ark, fridge, firstAid, paperBracket, soapBracket };
// Native container walks use lexical name order. These are local indexes,
// never native record IDs or serialized ordinals.
enum class Item { boom, egg, hairrestorer, laxative, marker, mousetrap, saw,
                  shavingfoam, soap, superglue, toiletpaper, count };
using Stock = std::array<std::int32_t, static_cast<std::size_t>(Item::count)>;
std::optional<Item> item(std::string_view name) noexcept;
std::string_view name(Item item) noexcept;

struct VerifiedDurations {
    // Bind through Loader's named action table/oneshot-duration rule first.
    std::int32_t open, take, surprise;
};

struct SourceDescriptor {
    Source source;
    std::string_view target, room, gfx, defaultLabel;
    std::string_view takeClip, takeAfter;
};
struct SourceList {
    const SourceDescriptor* data;
    std::size_t count;
    const SourceDescriptor* begin() const noexcept { return data; }
    const SourceDescriptor* end() const noexcept { return data + count; }
};
// Canonical named targets supported by the Sofa/Mail/Pie projections.
SourceList sources(Episode) noexcept;
// Practical bridge for callers loading raw objects/anims through the BND
// reader. Uses the independent verified Loader duration resolver.
std::optional<VerifiedDurations> resolveDurations(const assets::Object& container,
                                                   const assets::Object& woody,
                                                   const assets::AnimationIndex& generic,
                                                   const assets::AnimationIndex& level);

class Binding {
public:
    // The host supplies the exact contact derived from this scope's placement
    // and Woody hotspot, plus durations resolved using the actual clip index.
    // No XML, timer or game-wide generic/episode fallback is invented here.
    static std::optional<Binding> bind(Episode, const motion::AuthoredApproach&,
                                       const assets::Object& container,
                                       const assets::Object& woody, VerifiedDurations);
    Episode episode() const noexcept { return episode_; }
    Source source() const noexcept { return source_; }
    const motion::AuthoredApproach& contact() const noexcept { return contact_; }
    const Stock& initialStock() const noexcept { return initial_; }
    const std::array<jt::ResolvedAction, 3>& quietActions() const noexcept { return actions_; }
private:
    Binding() = default;
    Episode episode_{};
    Source source_{};
    motion::AuthoredApproach contact_;
    Stock initial_{};
    // open, take, surprise; the observed target ID is bound only at runtime.
    std::array<jt::ResolvedAction, 3> actions_{};
};

class UseJob;
class Ledger {
public:
    explicit Ledger(Episode episode) noexcept : episode_(episode) {}
    Ledger(const Ledger&) = delete;
    Ledger& operator=(const Ledger&) = delete;
    // Once per source per stage. An exhausted container cannot be reseeded.
    bool seed(const Binding&) noexcept;
    std::int32_t stock(Source, Item) const noexcept;
    std::int32_t held(Item) const noexcept;
    // Call only at an already-verified prank consumption point.
    bool spend(Item) noexcept;
    // A verified world mutation may still reject stale object identities.
    // Keep ownership of the unit throughout the callback: on false (or an
    // exception before commit) the caller retains it. No nested spending.
    template<class Commit> bool spendIf(Item key, Commit&& commit) {
        const auto i=static_cast<std::size_t>(key);
        if(lease_ || i>=held_.size() || held_[i]<=0)return false;
        struct Release { bool& flag; ~Release(){flag=false;} } release{lease_};
        lease_=true;
        if(!commit())return false;
        --held_[i];
        return true;
    }
    bool seeded(const Binding&) const noexcept;
private:
    friend class UseJob;
    bool lease_ = false;
    Episode episode_;
    Stock held_{};
    std::array<std::optional<Stock>, 5> stocks_{};
    bool exhausted(Source) const noexcept;
    std::optional<Stock> transfer(Source) noexcept;
};

struct Identity {
    jt::EntityId id{};
    std::uint64_t incarnation{};
    friend bool operator==(Identity a, Identity b) noexcept {
        return a.id == b.id && a.incarnation == b.incarnation;
    }
};
struct Observation {
    Identity actor, target;
    std::string actorName, targetName, actorRoom, targetRoom;
    jt::Point actorPosition;
    // 0x10 container flag; 0x20 active flag. Must be actual live flags.
    std::uint32_t targetFlags{};
};
using Observe = std::function<std::optional<Observation>()>;
enum class Phase { queued, opening, transferReady, taking, surprised, finalizing, completed, faulted };
enum class NoticeKind { opened, takeStarted, surpriseStarted, transfer, finalized };
struct Notice {
    NoticeKind kind;
    // transfer only: per item, unit removed from source and credited to Woody
    Stock delta{};
};
using NoticeSink = std::function<void(const Notice&)>;

class UseJob final : public jt::ActorJob {
public:
    // Construct only after authoritative approach has actually arrived at the
    // contact. The host owns approach, input/priority gates and stage reset.
    // The observer must keep validating the same two live incarnations.
    static std::shared_ptr<UseJob> make(Binding, std::shared_ptr<Ledger>, Observe,
                                        NoticeSink = {});
    ~UseJob() override;
    jt::Step run(jt::ActorJobQueue&, jt::TimingHost&) override;
    Phase phase() const noexcept;
private:
    struct Context;
    explicit UseJob(std::shared_ptr<Context>);
    std::shared_ptr<Context> context_;
};

} // namespace nfh84::classic_container
