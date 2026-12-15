#include "sofa_neighbor_plan.hpp"

#include <algorithm>
#include <utility>

namespace nfh::b84::rebuild::sofa {
namespace {
using namespace std::literals;
using episodes::Status;
constexpr auto sofaBase="lir/sofa"sv, sofaBroken="lir/sofa_broken"sv;
constexpr auto beerBase="kit/beer"sv, beerLaxative="kit/laxativebeer"sv;
constexpr auto tvBase="lir/tv"sv, tvTwisted="lir/twistedantenna"sv;
constexpr auto toiletBase="toi/toilet"sv, toiletStuffed="toi/toiletstuffed"sv;
constexpr auto microwaveBase="kit/microwave"sv, microwaveDirty="kit/microwavedirty"sv;
constexpr auto neighbor="neighbor"sv;
using Jobs=std::vector<Job>;

std::optional<bool> alternative(const std::optional<Selection> s) {
    return s ? std::optional<bool>{s==Selection::replacement} : std::nullopt;
}
std::string_view selected(const std::optional<Selection> s, std::string_view base, std::string_view other) {
    return s==Selection::replacement ? other : base;
}
NeighborPlan missing(const episodes::Sofa& state, std::string_view name) {
    return {Status::missingObservation,state,name};
}
NeighborPlan invalid(const episodes::Sofa& state, std::string_view name) {
    return {Status::outsideModel,state,name};
}
Job seq(Jobs children) {
    auto j=Job{JobKind::sequence};
    j.children=std::move(children);
    return j;
}
Job use(std::string_view target, std::string_view action) { return {JobKind::use,target,action}; }
Job react(std::string_view trick, ReactionFactory factory, std::uint32_t selector=0,
          std::uint32_t flags=0, Jobs children={}) {
    return {JobKind::reaction,trick,{},0,selector,flags,factory,std::move(children)};
}
void appendRepair(const Profile& profile, Jobs& queue, bool atContact,
                  std::string_view variant, std::string_view base) {
    // 0x47ae70 snapshots contact and prefers repair to clean.
    if(!atContact)queue.push_back({JobKind::approach,variant});
    if(profile.use(variant,neighbor,"repair"))queue.push_back(use(variant,"repair"));
    else if(profile.use(variant,neighbor,"clean"))queue.push_back(use(variant,"clean"));
    queue.push_back({JobKind::replace,variant,base,1});
}
bool checkJob(const Profile& p, const Job& j){
    switch(j.kind){
    case JobKind::use:
        if(!p.use(j.target,neighbor,j.actionOrReplacement))return false;
        break;
    case JobKind::enterWithFallback:
        if(!p.use(j.target,neighbor,"enter") || !p.use(j.actionOrReplacement,neighbor,"enter"))return false;
        break;
    case JobKind::leave:
        if(!p.use(j.target,neighbor,"leave"))return false;
        break;
    case JobKind::reaction:
        if(std::none_of(p.tricks.begin(),p.tricks.end(),[&](const auto& t){return t.name==j.target;}))return false;
        break;
    default:
        break;
    }
    return std::all_of(j.children.begin(),j.children.end(),[&](const auto& c){return checkJob(p,c);});
}
NeighborPlan validate(const Profile& p,const episodes::Sofa& s,NeighborPlan candidate){
    if(!std::all_of(candidate.jobs.begin(),candidate.jobs.end(),[&](const auto& j){return checkJob(p,j);}))
        return invalid(s,"missingBoundActionOrTrick");
    return candidate;
}
} // namespace

NeighborPlan planNext(const Profile& p,const episodes::Sofa& state,const NeighborFacts& f) {
    NeighborPlan out{Status::modeled,state};
    episodes::SofaFacts observations{alternative(f.sofa),alternative(f.beer),alternative(f.tv),
                                    f.paperBracketCount ? std::optional<bool>{*f.paperBracketCount>0} : std::nullopt,
                                    alternative(f.toilet)};
    const auto tick=episodes::runOnce(out.next,observations);
    if(tick.status==Status::missingObservation)return missing(state,tick.branch);
    if(tick.status!=Status::modeled)return invalid(state,tick.branch);
    out.branch=tick.branch;
    out.immediateMotion=tick.actorField38;
    out.writesContext80ToOne=tick.writesContext80ToOne;
    switch(state.state){
    case 5:
        if(f.tv==Selection::replacement){
            out.jobs={use(neighbor,"discover3")};
            break;
        }
        [[fallthrough]];
    case 0:
    case 6:
        out.topic="sofa";
        // Approach is anchored to the base marker even when Enter selects fallback.
        out.jobs={{JobKind::approach,sofaBase,{},1,0,0,ReactionFactory::none,
                   {{JobKind::enterWithFallback,sofaBase,sofaBroken}}}};
        break;
    case 1:
        if(!f.sofa)return missing(state,"sofaActionTarget");
        out.jobs={use(selected(f.sofa,sofaBase,sofaBroken),tick.selectedActions[0])};
        break;
    case 2:
        out.topic="beer";
        out.jobs={{JobKind::approach,beerBase,{},1}};
        break;
    case 3:
        out.jobs={seq({use(selected(f.beer,beerBase,beerLaxative),"take")})};
        break;
    case 4:
        out.topic="sofa";
        out.jobs={{JobKind::walkToRoom,"lir"}};
        break;
    case 7:
        if(!f.sofa)return missing(state,"sofaActionTarget");
        out.jobs={seq({{JobKind::preReaction},
                      use(selected(f.sofa,sofaBase,sofaBroken),"surprise"),
                      react(beerLaxative,ReactionFactory::laxativeChild,0,3,
                            {seq({{JobKind::leave,sofaBase},use(neighbor,"spit")})})})};
        break;
    case 8:
        out.topic="shout";
        out.jobs={seq({{JobKind::setMotion,{},{},2},
                       {JobKind::approach,tvTwisted,{},1},{JobKind::setMotion,{},{},0}})};
        break;
    case 9: {
        if(!f.atRepairContact)return missing(state,"atRepairContact");
        Jobs q{{JobKind::preReaction},react(tvTwisted,ReactionFactory::common)};
        appendRepair(p,q,*f.atRepairContact,tvTwisted,tvBase);
        out.jobs={seq(std::move(q))};
        break;
    }
    case 10:
        out.topic="toilet";
        // Actual helper has an approach with an Enter continuation.
        out.jobs={{JobKind::approach,toiletBase,{},1,0,0,ReactionFactory::none,
                   {{JobKind::enterWithFallback,toiletBase,toiletStuffed}}}};
        break;
    case 11:{
        if(!f.toilet)return missing(state,"toiletActionTarget");
        const auto target=selected(f.toilet,toiletBase,toiletStuffed);
        if(*f.paperBracketCount>0){
            out.jobs={seq({use(target,"shit_with_paper"),use(target,"grabpaper"),{JobKind::dirty}})};
        }else{
            out.jobs={seq({{JobKind::preReaction},use(target,"shit_without_paper"),
                            react("toiletpaper",ReactionFactory::explicitChild,2,2,{use(target,"nopaper")})})};
        }
        break;
    }
    case 12:
        out.jobs={{JobKind::leave,selected(f.toilet,toiletBase,toiletStuffed)}};
        break;
    case 13:{
        if(!f.atBaseToilet)return missing(state,"atBaseToilet");
        if(!f.atRepairContact)return missing(state,"atRepairContact");
        Jobs q{{JobKind::preReaction}};
        if(!*f.atBaseToilet){
            if(!f.motionClass)return missing(state,"motionClass");
            q.push_back({JobKind::goToObjectX,toiletStuffed});
            q.push_back(use(neighbor,*f.motionClass==1?"doubletake1":"doubletake3"));
        }
        q.push_back(react(toiletStuffed,ReactionFactory::common));
        appendRepair(p,q,*f.atRepairContact,toiletStuffed,toiletBase);
        out.jobs={seq(std::move(q))};
        break;
    }
    case 14:{
        if(!f.atRepairContact)return missing(state,"atRepairContact");
        Jobs q{{JobKind::preReaction},react(sofaBroken,ReactionFactory::explicitChild,0,2,{use(sofaBroken,"fall")})};
        appendRepair(p,q,*f.atRepairContact,sofaBroken,sofaBase);
        out.jobs={seq(std::move(q))};
        break;
    }
    case 16:
        break;
    default:
        return invalid(state,"unmappedSwitchCase");
    }
    return validate(p,state,std::move(out));
}

NeighborPlan planAcceptedMicrowaveTrigger(const Profile& p,const episodes::Sofa& state,const NeighborFacts& f) {
    if(!f.motionClass)return missing(state,"motionClass");
    if(!f.atRepairContact)return missing(state,"atRepairContact");
    NeighborPlan out{Status::modeled,state,"dirty_microwave"};
    episodes::restoreForSharedBehavior(out.next);
    Jobs q{{JobKind::preReaction},{JobKind::goToObjectX,microwaveDirty},
           use(neighbor,*f.motionClass==1?"doubletake1":"doubletake3"),react(microwaveDirty,ReactionFactory::common)};
    appendRepair(p,q,*f.atRepairContact,microwaveDirty,microwaveBase);
    out.jobs={seq(std::move(q))};
    return validate(p,state,std::move(out));
}
} // namespace nfh::b84::rebuild::sofa
