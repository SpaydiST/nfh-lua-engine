#include "pie_neighbor_script.hpp"
#include "../rebuild_loader/level_config.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace nfh::b84::rebuild::pie {
namespace {
using sv = std::string_view;
using Kind = ScriptJobKind;
constexpr sv neighbor = "neighbor", pieKey = "kit/applepie";
constexpr sv microwave = "kit/microwave", dirty = "kit/microwavedirty";
constexpr sv cream = "kit/whippedcream", foam = "kit/foamcream";
constexpr sv aftershave = "toi/aftershave", glue = "toi/aftershave_glue";
constexpr sv grease = "toi/grease", exchanged = "toi/grease_exchanged", basin = "toi/basin";

bool known(const std::optional<Selection>& selection) {
    return selection == Selection::base || selection == Selection::replacement;
}

ScriptJob use(sv target, sv action) { return {Kind::use,target,action}; }
ScriptJob approach(sv target) { return {Kind::approach,target,{},0,1}; }

std::string member(const nfh::bnd::Archive& archive, const char* name) {
    if (!archive.contains(name)) throw std::runtime_error("Pie script member absent");
    const auto bytes = archive.read(name);
    return {bytes.begin(),bytes.end()};
}

// Expected authored action identities. Auto timings are resolved from the
// actual XML clips (never sprite counts, graphics pack size or an FPS guess).
struct Binding {
    sv target, name, actorBegin;
    sv objectBegin{};
    std::optional<std::int32_t> literal{};
};
constexpr Binding required[] = {
    {pieKey,"take","take_short"},
    {dirty,"clean","use_mid",{},23},
    {microwave,"put_apple_pie","give_short","ms"},
    {microwave,"cook","wait","cook_no_bing",189},
    {microwave,"take_apple_pie","take_short","open"},
    {cream,"put_cream","whippedcream","inv"},
    {foam,"put_cream","shavingfoam","inv"},
    {neighbor,"eat","eatcake"}, {neighbor,"eat_foam","spit"},
    {aftershave,"take","take_short"}, {glue,"take","take_short"},
    {grease,"take","take_short"}, {exchanged,"take","take_short"},
    {basin,"shave","shave"}, {basin,"shave_glue","stickyaftershave"},
    {basin,"grease_hair","deo"}, {basin,"grow_hair","deohair"},
    {aftershave,"give","give_short"}, {grease,"give","give_short"}
};
} // namespace

std::optional<ScriptTimings> ScriptTimings::bind(const nfh::bnd::Archive& archive) {
    try {
        namespace assets = nfh84::assets;
        const auto local = assets::parseObjectsXml(member(archive,"level_pie/objects.xml"));
        const auto generic = assets::parseAnimsXml(member(archive,"generic/anims.xml"));
        const auto episode = assets::parseAnimsXml(member(archive,"level_pie/anims.xml"));
        const auto tricks = nfh84::config::parseTricks(member(archive,"level_pie/tricks.xml"));
        for (auto key : {dirty,foam,glue,exchanged}) {
            if (std::count_if(tricks.begin(),tricks.end(),
                [&](const auto& t){ return t.name == key; }) != 1) return {};
        }
        for (auto key : {"applepie","microwave","whippedcream","basin"}) {
            const auto* icon = local.object(key);
            if (!icon || icon->kind != assets::DefKind::icon || !icon->gfxKey) return {};
        }
        const auto* actor = local.object(neighbor);
        if (!actor || actor->kind != assets::DefKind::actor || actor->gfxKey != neighbor) return {};
        const auto* repair = local.object(dirty);
        // AddRepairJobs prefers repair over clean. Reject a different branch.
        if (!repair || std::any_of(repair->actions.begin(),repair->actions.end(),
            [](const auto& a){return a.actor == neighbor && a.name == "repair";})) return {};
        ScriptTimings out;
        for (const auto& key : required) {
            const auto* target = local.object(key.target);
            if (!target || (target != actor && target->kind != assets::DefKind::object)) return {};
            const auto* action = target->uniqueAction(key.name,neighbor);
            if (!action || action->actorBegin != key.actorBegin ||
                action->objectBegin.value_or("") != key.objectBegin ||
                action->explicitTicks != key.literal) return {};
            // toi/basin has no gfx or object animation. Never invent a key.
            const std::optional<sv> gfx = target->gfxKey;
            const auto uniqueClip = [&](sv owner, sv anim) {
                return (generic.find(owner,anim) != nullptr) != (episode.find(owner,anim) != nullptr);
            };
            // Literal times bypass the loader's clip-count check, but the
            // diagnostic still needs the required begin clips to exist.
            if (!uniqueClip(*actor->gfxKey,key.actorBegin) ||
                (!key.objectBegin.empty() && key.objectBegin != "inv" &&
                 (!gfx || !uniqueClip(*gfx,key.objectBegin))) ||
                (action->actorAfter && *action->actorAfter != "inv" &&
                 !uniqueClip(*actor->gfxKey,*action->actorAfter)) ||
                (action->objectAfter && *action->objectAfter != "inv" &&
                 (!gfx || !uniqueClip(*gfx,*action->objectAfter)))) return {};
            const auto delay = startup::resolve_live_action_duration(
                *action,*actor->gfxKey,gfx,generic,episode);
            if (!delay) return {};
            out.actions_.push_back({key.target,*action,*delay});
        }
        return out;
    } catch (const std::runtime_error&) {
        return {};
    }
}

const ScriptTimedAction* ScriptTimings::action(sv target, sv name) const noexcept {
    const auto it = std::find_if(actions_.begin(),actions_.end(),[&](const auto& a){
        return a.target == target && a.definition.name == name;
    });
    return it == actions_.end() ? nullptr : &*it;
}

std::optional<ScriptPlan> planScript(const ScriptState& state, const ScriptFacts& facts) {
    if (state.state < 0 || state.state > 13 || state.resume < 0 || state.resume > 13) return {};
    ScriptPlan out;
    out.next = state;
    if (state.state == 13) { // 0x4619ee, not an inferred campaign victory
        out.writesContext80ToOne = true;
        return out;
    }
    out.next.resume = state.state;
    out.next.state = state.state + 1;
    auto& q = out.jobs;
    switch (state.state) {
    case 0:
    case 1:
        out.topic = "applepie";
        q.push_back(approach(pieKey));
        out.next.state = 2;
        break;
    case 2:
        out.sequence = true;
        q.push_back(use(pieKey,"take"));
        break;
    case 3:
        out.topic = "microwave";
        out.immediateMotion = 6;
        q.push_back(approach(microwave));
        break;
    case 4:
        if (!known(facts.microwave)) return {};
        out.sequence = true;
        if (facts.microwave == Selection::replacement) {
            if (!facts.atRepairContact) return {};
            q.push_back({Kind::preReaction});
            q.push_back({Kind::reaction,dirty});
            if (!*facts.atRepairContact) q.push_back({Kind::approach,dirty}); // 0x47aecb: byte 0
            q.push_back(use(dirty,"clean"));
            q.push_back({Kind::replace,dirty,microwave,1});
            q.push_back({Kind::topic,"applepie"});
        }
        q.push_back(use(microwave,"put_apple_pie"));
        q.push_back(use(microwave,"cook"));
        q.push_back(use(microwave,"take_apple_pie"));
        break;
    case 5:
        out.topic = "whippedcream";
        q.push_back(approach(cream));
        break;
    case 6:
        if (!known(facts.cream)) return {};
        out.sequence = true;
        out.immediateMotion = 0;
        if (facts.cream == Selection::replacement) {
            q = {use(foam,"put_cream"),{Kind::preReaction},use(neighbor,"eat_foam"),
                 {Kind::reaction,foam,{},2},{Kind::replace,foam,cream,1}};
        } else {
            q = {use(cream,"put_cream"),use(neighbor,"eat")};
        }
        break;
    case 7:
    case 9:
    case 11:
        // The icon is always basin. The 0x479da0 operand differs.
        out.topic = "basin";
        q.push_back(approach(state.state == 9 ? basin : aftershave));
        break;
    case 8: {
        if (!known(facts.aftershave) || !known(facts.grease)) return {};
        out.sequence = true;
        out.next.glued = facts.aftershave == Selection::replacement;
        out.next.exchanged = facts.grease == Selection::replacement;
        const auto bottle = out.next.glued ? glue : aftershave;
        const auto tin = out.next.exchanged ? exchanged : grease;
        q = {{Kind::remove,bottle},use(bottle,"take"),{Kind::remove,tin},use(tin,"take")};
        break;
    }
    case 10:
        out.sequence = true;
        // These are independent tests of the two flags latched at state 8.
        if (state.glued) q.push_back({Kind::preReaction});
        q.push_back(use(basin,state.glued ? "shave_glue" : "shave"));
        if (state.glued) q.push_back({Kind::reaction,glue,{},2});
        if (state.exchanged) q.push_back({Kind::preReaction});
        q.push_back(use(basin,state.exchanged ? "grow_hair" : "grease_hair"));
        if (state.exchanged) q.push_back({Kind::reaction,exchanged,{},2});
        out.next.glued = out.next.exchanged = false;
        break;
    case 12:
        out.sequence = true;
        q = {use(aftershave,"give"),{Kind::place,aftershave,"toi",1},
             use(grease,"give"),{Kind::place,grease,"toi",1}};
        out.next.state = 1;
        break;
    default:
        return {};
    }
    return out;
}

std::optional<ScriptPlan> planScript(const ScriptState& state, const ScriptFacts& facts,
                                     const ScriptTimings& timings) {
    auto out = planScript(state,facts);
    if (!out) return {};
    for (auto& job : out->jobs) {
        if (job.kind != Kind::use) continue;
        const auto* action = timings.action(job.target,job.action);
        if (!action) return {};
        job.logicDelay = action->logicDelay;
    }
    return out;
}

} // namespace nfh::b84::rebuild::pie
