#include "peep_antenna.hpp"

#include <algorithm>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace nfh::b84::rebuild::peep_antenna {
namespace {
namespace asset = nfh84::assets;
namespace config = nfh84::config;
using jt::Step;
using Kind = EventKind;

bool canonical(const std::optional<Target>& target) {
    return target && target->room == living_room && target->point == object_anchor;
}
bool actionMatches(const asset::ActionDef* action, std::string_view begin, std::string_view after,
                   std::int32_t ticks) {
    return action && action->explicitTicks == ticks && action->actorBegin == begin &&
           action->actorAfter == after && !action->objectBegin && !action->objectAfter &&
           action->noise == 0 && !action->behavior && !action->behaviorActor && !action->hasAlwaysAttribute;
}
bool hotspotMatches(const asset::Object& object, std::string_view key, Point expected) {
    unsigned matches = 0;
    for (const auto& hotspot : object.hotspots) if (hotspot.name == key) {
        if (!hotspot.offset || Point{hotspot.offset->x,hotspot.offset->y} != expected) return false;
        ++matches;
    }
    return matches == 1;
}

// 0x476530: each SequenceJob invocation pushes one child non-immediately;
// the actor scheduler may complete a child and re-enter its parent that tick.
class Sequence final : public jt::ActorJob {
public:
    explicit Sequence(std::vector<Job> jobs) : jt::ActorJob({0,2}), jobs_(std::move(jobs)) {}
    Step run(jt::ActorJobQueue& q, jt::TimingHost&) override {
        if (next_ == jobs_.size()) return Step::complete;
        q.push(std::move(jobs_[next_++]));
        return Step::running;
    }
private:
    std::vector<Job> jobs_;
    std::size_t next_{};
};
class Callback final : public jt::ActorJob {
public:
    using Run = std::function<Step(jt::ActorJobQueue&, jt::TimingHost&)>;
    explicit Callback(Run fn) : jt::ActorJob({0,2}), fn_(std::move(fn)) {}
    Step run(jt::ActorJobQueue& q, jt::TimingHost& h) override {return fn_(q,h);}
private:
    Run fn_;
};
template<class F> Job callback(F fn) {return std::make_shared<Callback>(std::move(fn));}
Job ownUse(Id actor, Id object, jt::Name begin, jt::Name after, std::int32_t ticks) {
    jt::ResolvedAction action;
    action.object = object;
    action.actor_begin = std::move(begin);
    action.actor_after = std::move(after);
    action.duration = ticks;
    return std::make_shared<jt::UseTimingJob>(actor,0,false,jt::JobTraits{1,2},
        [action](bool){return jt::ResolvedUsePhase{{action},std::nullopt};});
}

struct Flow {
    Runtime& runtime;
    ReactionScorer& scorer;
    Profile profile;
    Id actor;
    Target target;
    bool aborted = false, didMoveMode = false, scored = false, repairStarted = false, repairFinished = false;

    bool correctActor(const jt::TimingHost& host) const {
        return host.name(actor) == jt::Name{u"neighbor"};
    }
    bool live(const jt::TimingHost& host) {
        if (!correctActor(host) || runtime.baseActive() != false ||
            runtime.activeTwisted() != std::optional{target} ||
            host.name(target.id) != jt::Name{u"lir/twistedantenna"}) aborted = true;
        return !aborted;
    }
    bool atContact() const {
        const auto now = runtime.actorPosition(actor);
        return now && now->room == target.room && now->point == neighbor_contact;
    }
    void emit(Kind kind, std::string_view name = {}, std::optional<ReactionAward> award = {},
              std::optional<TimerUpdate> timer = {}, std::uint32_t number = 0) {
        runtime.emit({kind,actor,target,name,award,timer,number});
    }
};

// A guard around directly queued children does not simulate their result. The
// live Use/Approach owns every update and only its actual return retires it.
Job guarded(std::shared_ptr<Flow> flow, Job child, bool needsContact = false) {
    return callback([flow,child=std::move(child),needsContact](auto& q, auto& host) {
        if (!flow->live(host)) return Step::complete;
        if (needsContact && !flow->atContact()) {
            flow->aborted = true;
            return Step::complete;
        }
        return child->run(q,host);
    });
}
} // namespace

std::optional<Profile> bindProvidedProfile(
    std::string_view go, std::string_view ga, std::string_view eo, std::string_view ea,
    std::string_view combine, std::string_view tricks, std::string_view level) {
    const auto recipes = nfh84::peep::recognizeProvidedRecipeSet(combine,eo,tricks,level);
    const auto times = startup::bind_peep_live_action_timings(go,ga,eo,ea);
    if (recipes != nfh84::peep::RecipeSet::providedArchive || !times) return std::nullopt;
    try {
        const auto definitions = asset::parseObjectsXml(eo);
        const auto* tv = definitions.object(base);
        const auto* product = definitions.object(twisted);
        if (!tv || !product || tv->kind != asset::DefKind::object || tv->gfxKey != base ||
            product->kind != asset::DefKind::object || product->gfxKey != twisted ||
            tv->flags != std::vector<std::string>{"singleuse"} ||
            tv->defaultActions != std::vector<std::string>{"use"} ||
            !hotspotMatches(*tv,"neighbor",{186,482}) || !hotspotMatches(*product,"neighbor",{186,482}) ||
            !hotspotMatches(*tv,"woody",{186,484}) || !hotspotMatches(*product,"woody",{186,484}) ||
            !actionMatches(tv->uniqueAction("use","woody"),"use_mid","smile",11) ||
            !actionMatches(product->uniqueAction("repair",neighbor),"use_mid","ms0",23)) return std::nullopt;
        const auto layout = config::parseLayout(level);
        const auto table = config::parseTricks(tricks);
        unsigned tvs = 0, products = 0, matchingTricks = 0;
        for (const auto& room : layout.rooms) for (const auto& p : room.placements) {
            if (p.name == twisted) ++products;
            if (p.name != base) continue;
            const auto v = config::initializeRoomPlacement(p);
            if (room.name != living_room || p.kind != config::Placement::Kind::object ||
                Point{v.position.x,v.position.y} != object_anchor ||
                v.layer != 1 || v.animation != "ms" || !v.visible) return std::nullopt;
            ++tvs;
        }
        for (const auto& trick : table) if (trick.name == twisted) {
            const auto v = config::initializeTrickValues(trick);
            if (v.quota != std::array<std::int32_t,4>{20,0,0,0} || v.angryTime != -1) return std::nullopt;
            ++matchingTricks;
        }
        if (tvs != 1 || products != 0 || matchingTricks != 1 ||
            layout.alias != "level13" || layout.angryTime != 280) return std::nullopt;
        Profile out;
        out.discover_ = times->neighbor.at("discover3");
        out.ordinaryShout_ = times->neighbor.at("shout0");
        out.comboShout_ = times->neighbor.at("shout2_extra");
        out.repair_ = *product->uniqueAction("repair",neighbor)->explicitTicks;
        out.install_ = *tv->uniqueAction("use","woody")->explicitTicks;
        out.defaultCombo_ = layout.angryTime;
        out.restoredLayer_ = 1; // 0x47dd31 → 0x4793bc → 0x43ab40
        out.installedLayer_ = 12; // combination record pinned by raw recipe digest
        return out;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

Plan prepare(unsigned step, Id actor, const Profile& profile, Runtime& runtime, ReactionScorer& scorer) {
    const auto ordinary = runtime.baseActive();
    if (step < 6 || step > 8 || !ordinary) return {};
    if (step == 6 && *ordinary) return {Status::returnToSofa,1,6,{},{}};
    // Native case 6 selects the fallback by absence of the base alone; this
    // executable adapter additionally requires the fallback to be real before
    // authorizing an actual child/repair, so invalid world states stay blocked.
    const auto target = runtime.activeTwisted();
    if (*ordinary || !canonical(target) || actor == target->id) return {};
    auto flow = std::make_shared<Flow>(Flow{runtime,scorer,profile,actor,*target});
    if (step == 6) {
        auto discover = ownUse(actor,actor,std::u16string(u"discover3"),std::nullopt,profile.discover());
        return {Status::planned,7,6,{},guarded(flow,std::move(discover))};
    }
    if (step == 7) {
        auto approach = runtime.approach(actor,*target,neighbor_contact);
        if (!approach) return {};
        std::vector<Job> children;
        children.push_back(callback([flow](auto&,auto& host) {
            if (!flow->live(host)) return Step::complete;
            if (!flow->runtime.setMoveMode(flow->actor,2)) return Step::running;
            flow->didMoveMode = true;
            return Step::complete;
        }));
        children.push_back(guarded(flow,std::move(approach)));
        children.push_back(callback([flow](auto&,auto& host) {
            if (flow->didMoveMode && flow->correctActor(host) &&
                !flow->runtime.setMoveMode(flow->actor,0)) return Step::running;
            return Step::complete;
        }));
        return {Status::planned,8,7,"shout",std::make_shared<Sequence>(std::move(children))};
    }

    // AddRepairJobs reads isActorAtObject when it builds the outer sequence;
    // its optional approach is appended *after* reaction, before repair.
    if (!runtime.actorPosition(actor)) return {};
    Job returnToContact;
    if (!flow->atContact()) {
        returnToContact = runtime.approach(actor,*target,neighbor_contact);
        if (!returnToContact) return {};
    }
    std::vector<Job> outer;
    outer.push_back(callback([flow](auto&,auto& host) {
        if (!flow->live(host)) return Step::complete;
        flow->emit(Kind::preludeVisitor68);
        const auto follow = flow->runtime.legacyPreludeFollowsActor(flow->actor);
        if (!follow) flow->emit(Kind::unresolvedPreludeCondition);
        else if (*follow) flow->emit(Kind::actorMessageB0,neighbor);
        return Step::complete;
    }));
    outer.push_back(callback([flow](auto& q,auto& host) {
        if (!flow->live(host) || flow->scored) return Step::complete;
        const auto combo = flow->runtime.combo();
        if (!combo || combo->defaultDuration != flow->profile.defaultCombo()) return Step::running;
        const VerifiedReaction request{twisted,combo->remaining != 0};
        const auto quote = flow->scorer.quoteReaction(request);
        if (!quote || quote->angryTime != -1 ||
            quote->award.base != (quote->award.first ? 20 : 0)) return Step::running;

        if (quote->award.base != 0) {
            const auto comboActive = request.comboActive;
            const auto shout = comboActive ? u"shout2_extra" : u"shout0";
            const auto ticks = comboActive ? flow->profile.comboShout() : flow->profile.ordinaryShout();
            std::vector<Job> inner;
            inner.push_back(callback([flow](auto&,auto& childHost) {
                if (flow->live(childHost)) flow->emit(Kind::shoutTopic,"shout");
                return Step::complete;
            }));
            inner.push_back(guarded(flow,ownUse(flow->actor,flow->actor,std::u16string(shout),
                std::u16string(comboActive ? u"ms3" : u"ms0"),ticks)));
            inner.push_back(callback([flow](auto&,auto& childHost) {
                if (flow->live(childHost)) {
                    flow->scorer.markResultDirty();
                    flow->emit(Kind::resultDirty);
                }
                return Step::complete;
            }));
            auto nested = std::make_shared<Sequence>(std::move(inner));
            const auto award = flow->scorer.recordReaction(request);
            if (!award) return Step::running;
            flow->scored = true;
            flow->emit(Kind::award,twisted,award);
            flow->emit(Kind::comboTimer,{}, {}, extendCombo(*combo,combo->defaultDuration));
            flow->emit(Kind::eventSfx,{}, {}, {}, comboActive ? 4u : 3u);
            flow->emit(Kind::musicCue,"music/jingle_joke.mp3");
            q.push(std::move(nested));
            return Step::running;
        }
        // Native zero quota still records execution; no shout, dirty or timer.
        if (!flow->scorer.recordReaction(request)) return Step::running;
        flow->scored = true;
        return Step::running;  // TrickReactionJob performs its own final call
    }));
    if (returnToContact) outer.push_back(guarded(flow,std::move(returnToContact)));
    auto repair = ownUse(actor,target->id,std::u16string(u"use_mid"),std::u16string(u"ms0"),profile.repair());
    outer.push_back(callback([flow,repair=std::move(repair)](auto& q,auto& host) {
        if (!flow->live(host) || !flow->scored || !flow->atContact()) {
            flow->aborted = true;
            return Step::complete;
        }
        flow->repairStarted = true;
        const auto status = repair->run(q,host);
        if (status == Step::complete) flow->repairFinished = true;
        return status;
    }));
    outer.push_back(callback([flow](auto&,auto& host) {
        if (!flow->live(host) || !flow->repairStarted || !flow->repairFinished || !flow->atContact() ||
            host.animation(flow->actor) != jt::Name{u"ms0"}) return Step::complete;
        if (!flow->runtime.restoreBase(flow->target,flow->profile.restoredLayer())) return Step::running;
        flow->emit(Kind::restored,base);
        return Step::complete;
    }));
    return {Status::planned,1,8,{},std::make_shared<Sequence>(std::move(outer))};
}
} // namespace nfh::b84::rebuild::peep_antenna
