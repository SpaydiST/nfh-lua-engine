#include "classic_container.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <limits>
#include <utility>

namespace nfh84::classic_container {
namespace {

constexpr std::array<std::string_view, Stock{}.size()> itemNames{
    "boom", "egg", "hairrestorer", "laxative", "marker", "mousetrap", "saw",
    "shavingfoam", "soap", "superglue", "toiletpaper"
};
constexpr SourceDescriptor descriptors[] = {
    {Source::ark,          "anc/ark",          "anc", "anc/ark",          "open",    "take0",      "ms0"},
    {Source::fridge,       "kit/fridge",       "kit", "kit/fridge",       "open",    "take0",      "ms0"},
    {Source::firstAid,     "toi/firstaid",     "toi", "toi/firstaid",     "open",    "take_high3", "ms3"},
    {Source::paperBracket, "toi/paperbracket", "toi", "toi/paperbracket", "examine", "take1",      "ms1"},
    {Source::soapBracket,  "toi/soapbracket",  "toi", "toi/soap",         "examine", "take3",      "ms3"}
};
constexpr std::size_t idx(Item i) noexcept { return static_cast<std::size_t>(i); }
constexpr std::size_t idx(Source s) noexcept { return static_cast<std::size_t>(s); }
constexpr bool validEpisode(Episode e) noexcept {
    return e == Episode::sofa || e == Episode::mail || e == Episode::pie;
}
bool atContact(const Observation& seen, const motion::AuthoredApproach& c) {
    return seen.actor.id != seen.target.id && seen.actorName == "woody" && seen.targetName == c.object &&
           seen.actorRoom == c.room && seen.targetRoom == c.room && seen.actorPosition.x == c.contact.x &&
           seen.actorPosition.y == c.contact.y && (seen.targetFlags & 0x30u) == 0x30u;
}

const SourceDescriptor* exactSource(Episode e, std::string_view target, std::string_view room) noexcept {
    const auto list = sources(e);
    const auto it = std::find_if(list.begin(), list.end(),
        [&](const auto& descriptor) { return descriptor.target == target && descriptor.room == room; });
    return it != list.end() ? it : nullptr;
}
Stock allowedKeys(Episode e, Source s) noexcept {
    Stock allowed{};
    switch (s) {
    case Source::ark:
        if (e == Episode::sofa) allowed[idx(Item::saw)] = 1;
        if (e == Episode::mail) allowed[idx(Item::boom)] = allowed[idx(Item::marker)] = allowed[idx(Item::mousetrap)] = 1;
        if (e == Episode::pie) allowed[idx(Item::marker)] = allowed[idx(Item::superglue)] = 1;
        break;
    case Source::fridge: allowed[idx(Item::egg)] = 1; break;
    case Source::firstAid:
        if (e == Episode::sofa) allowed[idx(Item::laxative)] = 1;
        if (e == Episode::pie) allowed[idx(Item::hairrestorer)] = allowed[idx(Item::shavingfoam)] = 1;
        break;
    case Source::paperBracket: allowed[idx(Item::toiletpaper)] = 1; break;
    case Source::soapBracket:
        if (e == Episode::mail || e == Episode::pie) allowed[idx(Item::soap)] = 1;
        break;
    }
    return allowed;
}
bool observedContact(const motion::AuthoredApproach& c, const assets::Object& container) {
    if (!c.named_offset) return false;
    const auto& want = *c.named_offset;
    const auto delta = std::find_if(container.hotspots.begin(), container.hotspots.end(),
                                   [](const auto& h) { return h.name == "woody"; });
    if (delta == container.hotspots.end() || !delta->offset || delta->offset->x != want.x ||
        delta->offset->y != want.y || std::count_if(container.hotspots.begin(), container.hotspots.end(),
            [](const auto& h) { return h.name == "woody"; }) != 1) return false;
    // These bounded classic records fit signed coordinates. Do not silently
    // turn an overflowed or mismatched host contact into an authorized move.
    return std::int64_t(c.anchor.x) + want.x == c.contact.x &&
           std::int64_t(c.anchor.y) + want.y == c.contact.y;
}
jt::Name wide(const std::optional<std::string>& s) {
    if (!s) return {};
    return std::u16string(s->begin(), s->end());
}
std::optional<jt::ResolvedAction> action(const assets::Object& o, std::string_view key,
                                        std::optional<std::string_view> actorBegin,
                                        std::optional<std::string_view> actorAfter,
                                        std::optional<std::string_view> objectBegin, std::int32_t duration) {
    const auto* a = o.uniqueAction(key, "woody");
    // Match the exact quiet variants, including authored absence of names.
    if (!a || a->actorBegin != actorBegin || a->actorAfter != actorAfter || a->objectBegin != objectBegin ||
        a->objectAfter || a->behavior || a->behaviorActor || a->noise != 0 || a->hasAlwaysAttribute ||
        duration < 0 || (a->explicitTicks && a->explicitTicks != duration)) return {};
    return jt::ResolvedAction{{}, wide(a->actorBegin), wide(a->actorAfter), wide(a->objectBegin), {},
                              {}, {}, duration, 0};
}
bool any(const Stock& values) noexcept {
    return std::any_of(values.begin(), values.end(), [](auto n) { return n != 0; });
}

// Completion is recorded only by the actual nested UseTimingJob on its own
// scheduled second phase. No caller-facing phase signal can create a receipt.
class GuardedUse final : public jt::ActorJob {
public:
    using Permit = std::function<bool(jt::TimingHost&)>;
    GuardedUse(jt::EntityId actor, jt::ResolvedAction a, Permit permit, std::shared_ptr<bool> done)
        // Open passes zero at 4751fb; take/surprise inherit the
        // noninterruptible Transfer byte at 47efe5 / 47f03e.
        : ActorJob({0, 2}), permit_(std::move(permit)), completed_(std::move(done)),
          timer_(actor, 0, false, {0, 2},
                 [phase = jt::ResolvedUsePhase{{std::move(a)}, {}}](bool) { return phase; }) {}
    bool started() const noexcept { return started_; }
    jt::Step run(jt::ActorJobQueue& q, jt::TimingHost& host) override {
        if (!permit_(host)) return jt::Step::complete;
        started_ = true;
        const auto step = timer_.run(q, host);
        if (step == jt::Step::complete) *completed_ = true;
        return step;
    }
private:
    Permit permit_;
    std::shared_ptr<bool> completed_;
    jt::UseTimingJob timer_;
    bool started_ = false;
};
} // namespace

std::optional<Item> item(std::string_view key) noexcept {
    const auto i = std::find(itemNames.begin(), itemNames.end(), key);
    if (i == itemNames.end()) return {};
    return static_cast<Item>(i - itemNames.begin());
}
std::string_view name(Item key) noexcept {
    return idx(key) < itemNames.size() ? itemNames[idx(key)] : std::string_view{};
}

SourceList sources(Episode e) noexcept {
    return {descriptors, e == Episode::sofa ? 4u : validEpisode(e) ? 5u : 0u};
}
std::optional<VerifiedDurations> resolveDurations(const assets::Object& container, const assets::Object& woody,
                                                   const assets::AnimationIndex& generic,
                                                   const assets::AnimationIndex& level) {
    namespace startup = nfh::b84::rebuild::startup;
    if (!container.gfxKey || woody.gfxKey != "woody") return {};
    const auto* open = container.uniqueAction("open", "woody");
    const auto* take = container.uniqueAction("take", "woody");
    const auto* surprise = woody.uniqueAction("surprise", "woody");
    if (!open || !take || !surprise) return {};
    const auto a = startup::resolve_live_action_duration(*open, "woody", *container.gfxKey, generic, level);
    const auto b = startup::resolve_live_action_duration(*take, "woody", *container.gfxKey, generic, level);
    const auto c = startup::resolve_live_action_duration(*surprise, "woody", "woody", generic, level);
    if (!a || !b || !c) return {};
    return VerifiedDurations{*a, *b, *c};
}

std::optional<Binding> Binding::bind(Episode e, const motion::AuthoredApproach& contact,
                                     const assets::Object& container, const assets::Object& woody,
                                     VerifiedDurations durations) {
    const auto* source = exactSource(e, contact.object, contact.room);
    if (!validEpisode(e) || !source || container.kind != assets::DefKind::object ||
        container.gfxKey != source->gfx || container.flags != std::vector<std::string>{"container"} ||
        container.defaultActions != std::vector<std::string>{std::string(source->defaultLabel)} ||
        woody.kind != assets::DefKind::actor || woody.gfxKey != "woody" ||
        !observedContact(contact, container)) return {};
    // Fixed scoped contract from the exact parsed Showcase action/clip pairs.
    // The supplied proof must match it; an arbitrary time is not a completion.
    if (durations.open != 0 || durations.take != (source->source == Source::firstAid ? 14 : 18) ||
        durations.surprise != 13) return {};
    // The brackets still receive a native OpenObject child, but their XML
    // "open" record has no actor/object clip and no next animation.
    const auto open = source->defaultLabel == "examine" ? action(container, "open", {}, {}, {}, durations.open) :
                      action(container, "open", "open", source->takeAfter, "open", durations.open);
    const auto take = action(container, "take", source->takeClip, source->takeAfter, {}, durations.take);
    const auto surprise = action(woody, "surprise", "lose", "ms2", {}, durations.surprise);
    if (!open || !take || !surprise) return {};
    Binding bound;
    bound.episode_ = e;
    bound.source_ = source->source;
    bound.contact_ = contact;
    bound.actions_ = {*open, *take, *surprise};
    auto wanted = allowedKeys(e, source->source);
    for (const auto& [label, amount] : container.contents) {
        const auto k = item(label);
        if (!k || !wanted[idx(*k)] || amount < 0 || (e == Episode::pie && amount != 1)) return {};
        wanted[idx(*k)] = 0;
        bound.initial_[idx(*k)] = amount;
    }
    if (any(wanted)) return {};
    return bound;
}

bool Ledger::seed(const Binding& binding) noexcept {
    auto& stock = stocks_[idx(binding.source())];
    if (episode_ != binding.episode() || stock || lease_) return false;
    stock = binding.initialStock();
    return true;
}
bool Ledger::seeded(const Binding& binding) const noexcept {
    return episode_ == binding.episode() && stocks_[idx(binding.source())].has_value();
}
std::int32_t Ledger::stock(Source source, Item key) const noexcept {
    if (idx(source) >= stocks_.size() || idx(key) >= held_.size() || !stocks_[idx(source)]) return 0;
    return stocks_[idx(source)]->at(idx(key));
}
std::int32_t Ledger::held(Item key) const noexcept {
    return idx(key) < held_.size() ? held_[idx(key)] : 0;
}
bool Ledger::spend(Item key) noexcept {
    if (lease_ || idx(key) >= held_.size() || !held_[idx(key)]) return false;
    --held_[idx(key)];
    return true;
}
bool Ledger::exhausted(Source source) const noexcept {
    const auto& old = stocks_[idx(source)];
    return !old || !any(*old);
}
std::optional<Stock> Ledger::transfer(Source source) noexcept {
    auto& old = stocks_[idx(source)];
    if (!old || !lease_) return {};
    Stock delta{};
    for (std::size_t i = 0; i < old->size(); ++i) if ((*old)[i] > 0) {
        if (held_[i] == std::numeric_limits<std::int32_t>::max()) return {};
        delta[i] = 1;
    }
    // Full validation before the first update. Item indices are exact UTF-16
    // lexical order of these ASCII keys, matching the native content walk.
    for (std::size_t i = 0; i < delta.size(); ++i) if (delta[i]) {
        ++held_[i];
        --(*old)[i];
    }
    return delta;
}

struct UseJob::Context {
    Binding binding;
    std::shared_ptr<Ledger> ledger;
    Observe observe;
    NoticeSink sink;
    Observation initial;
    Phase phase = Phase::queued;
    bool leased = false;
    std::shared_ptr<bool> childCompleted;

    bool valid(jt::TimingHost& host) const {
        const auto live = observe();
        return live && live->actor == initial.actor && live->target == initial.target &&
               atContact(*live, binding.contact()) && host.name(initial.actor.id) == jt::Name{u"woody"} &&
               host.name(initial.target.id) == jt::Name{std::u16string(binding.contact().object.begin(),
                                                                     binding.contact().object.end())};
    }
    void notice(NoticeKind kind, Stock delta = {}) const {
        if (sink) sink({kind, delta});
    }
};

UseJob::UseJob(std::shared_ptr<Context> c) : ActorJob({1, 1}), context_(std::move(c)) {}
UseJob::~UseJob() {
    if (context_->leased) context_->ledger->lease_ = false;
}
std::shared_ptr<UseJob> UseJob::make(Binding binding, std::shared_ptr<Ledger> ledger, Observe observe,
                                    NoticeSink sink) {
    if (!ledger || !ledger->seeded(binding) || !observe) return {};
    const auto initial = observe();
    if (!initial || !atContact(*initial, binding.contact())) return {};
    return std::shared_ptr<UseJob>(new UseJob(std::make_shared<Context>(
        Context{std::move(binding), std::move(ledger), std::move(observe), std::move(sink), *initial,
                Phase::queued, false, {}})));
}
Phase UseJob::phase() const noexcept { return context_->phase; }
jt::Step UseJob::run(jt::ActorJobQueue& q, jt::TimingHost& host) {
    auto& c = *context_;
    const auto die = [&] {
        c.phase = Phase::faulted;
        if (c.leased) {
            c.ledger->lease_ = false;
            c.leased = false;
        }
        return jt::Step::complete;
    };
    if (c.phase == Phase::faulted || c.phase == Phase::completed) return jt::Step::complete;
    if (q.head().get() != this || !c.valid(host)) return die();

    const auto start = [&](std::size_t n, Phase next, NoticeKind notice) {
        auto a = c.binding.quietActions()[n];
        a.object = (n == 2 ? c.initial.actor.id : c.initial.target.id);
        c.childCompleted = std::make_shared<bool>(false);
        auto permit = [weak = std::weak_ptr<Context>(context_)](jt::TimingHost& timing) {
            if (const auto active = weak.lock()) return active->leased && active->valid(timing);
            return false;
        };
        c.phase = next;
        auto child = std::make_shared<GuardedUse>(c.initial.actor.id, std::move(a), std::move(permit), c.childCompleted);
        if (!q.queue_and_run_immediately(child, host) || !child->started()) return die();
        c.notice(notice);
        return jt::Step::running;
    };
    const auto finalize = [&] {
        jt::play_animation_if_changed(host, c.initial.target.id,
            c.ledger->exhausted(c.binding.source()) ? jt::Name{u"empty"} : jt::Name{u"ms"}, 0);
        c.phase = Phase::completed;
        c.ledger->lease_ = false;
        c.leased = false;
        c.notice(NoticeKind::finalized);
        return jt::Step::complete;
    };

    switch (c.phase) {
    case Phase::queued:
        if (c.ledger->lease_) return die();
        c.leased = c.ledger->lease_ = true;
        return start(0, Phase::opening, NoticeKind::opened);
    case Phase::opening:
        if (!c.childCompleted || !*c.childCompleted) return die();
        c.childCompleted.reset();
        c.phase = Phase::transferReady; // transfer queues non-immediately after open
        return jt::Step::running;
    case Phase::transferReady:
        return c.ledger->exhausted(c.binding.source()) ? start(2, Phase::surprised, NoticeKind::surpriseStarted) :
                                                        start(1, Phase::taking, NoticeKind::takeStarted);
    case Phase::taking: {
        if (!c.childCompleted || !*c.childCompleted) return die();
        c.childCompleted.reset();
        const auto delta = c.ledger->transfer(c.binding.source());
        if (!delta) return die();
        c.phase = Phase::finalizing;
        if (any(*delta)) c.notice(NoticeKind::transfer, *delta);
        return jt::Step::running;
    }
    case Phase::surprised:
        if (!c.childCompleted || !*c.childCompleted) return die();
        c.childCompleted.reset();
        return finalize(); // empty case never enters the transfer phase
    case Phase::finalizing: return finalize();
    case Phase::completed:
    case Phase::faulted: return jt::Step::complete;
    }
    return die();
}

} // namespace nfh84::classic_container
