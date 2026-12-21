#include "mail_profile.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string>

namespace nfh84::mail {
namespace {
using sv = std::string_view;
using Digest = std::array<std::uint32_t,8>;
using peep::fingerprint_detail::sha256;
constexpr sv episode = "level_mail";
constexpr sv player = "woody", stock = "neighbor";
constexpr sv candle = "kit/candlebox", boom = "kit/candlebox_boom", cake = "kit/cake";
constexpr sv mailbox = "anc/mailbox", trapped = "anc/mailbox_trap", aid = "toi/firstaid";
constexpr std::array<Recipe,5> recipes{{
    {candle,"boom",boom,"kit","anc/ark",{},25,Evaluation::stockCandle},
    {mailbox,"mousetrap",trapped,"anc","anc/ark",{},20,Evaluation::stockMailbox},
    {"anc/mum","marker","anc/mum_smeared","anc","anc/ark",{},10,Evaluation::sharedOnceNear},
    {"kit/microwave","egg","kit/microwavedirty","kit","kit/fridge",2,10,Evaluation::sharedOnceNear},
    {"toi/toilet","toiletpaper","toi/toiletstuffed","toi","toi/paperbracket",{},10,Evaluation::producerOnly},
}};
// Covered by the exact combine and layout fingerprints below.
constexpr std::array<FloorSoap,2> soap{{
    {"kit","kit/groundsoap",{347,410},1},{"toi","toi/groundsoap",{496,420},1},
}};

std::string member(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes=archive.read(path);
    return {bytes.begin(),bytes.end()};
}
bool exact(sv source, std::size_t size, const Digest& digest) noexcept {
    return source.size()==size && sha256(source)==digest;
}

std::optional<Spawn> placement(const config::Layout& layout, sv name) {
    std::optional<Spawn> out;
    for (const auto& room:layout.rooms)
        for (const auto& item:room.placements)
            if (item.kind==config::Placement::Kind::actor && item.name==name) {
                if (out || !item.position) return std::nullopt;
                out=Spawn{room.name,config::initializeRoomPlacement(item)};
            }
    return out;
}

struct Binding {
    sv target, action, actor;
    std::int32_t expectedDelay;
};
// Delay is the native AddActionMsg field. UseJob queues and resumes, even for
// a literal 0; this is not a wall-clock duration or a synthetic sleep.
constexpr Binding bindings[]{
    {player,"start",player,8},{player,"surprise",player,13},{player,"declinetext",player,120},
    {player,"laydown",player,3},{"toi/toilet","toiletpaper",player,23},
    {"fro/anc","enter",player,18},{"fro/anc","leave",player,23},
    {"anc/fro","enter",player,18},{"anc/fro","leave",player,23},
    {"anc/ark","open",player,0},{"anc/ark","take",player,18},{"anc/ark","close",player,0},
    {"kit/fridge","open",player,0},{"kit/fridge","take",player,18},{"kit/fridge","close",player,0},
    {"toi/paperbracket","open",player,0},{"toi/paperbracket","take",player,18},{"toi/paperbracket","close",player,0},
    {"toi/soapbracket","open",player,0},{"toi/soapbracket","take",player,18},{"toi/soapbracket","close",player,0},
    {candle,"boom",player,11},{mailbox,"mousetrap",player,16},
    {"anc/mum","marker",player,23},{"kit/microwave","egg",player,23},
    {candle,"take",stock,15},{boom,"take",stock,15},
    {cake,"put_candle",stock,3},{cake,"light_candle",stock,3},
    {cake,"celebrate",stock,56},{cake,"take_candle",stock,3},
    {cake,"put_tnt",stock,3},{cake,"light_tnt",stock,3},{cake,"celebrate_boom",stock,32},
    {cake,"put_candle_dead",stock,3},{cake,"light_candle_dead",stock,3},{cake,"take_candle_dead",stock,3},
    {mailbox,"enter",stock,2},{mailbox,"search_mailbox",stock,14},{mailbox,"read_mail",stock,39},
    {mailbox,"return_mail",stock,5},{mailbox,"leave",stock,2},
    {trapped,"enter",stock,2},{trapped,"search_mailbox",stock,14},{trapped,"take_trap",stock,17},
    {trapped,"leave",stock,0},
    {aid,"take3",stock,2},{aid,"put_plaster",stock,23},
    {"anc/mum_smeared","clean",stock,23},{"kit/microwavedirty","clean",stock,23},
    {stock,"doubletake1",stock,14},{stock,"doubletake3",stock,14},
    {stock,"slip1",stock,30},{stock,"slip3",stock,30},
    {"toi/toiletstuffed","clean",stock,47},
    {stock,"shout0",stock,25},{stock,"shout0_medium",stock,44},{stock,"shout2",stock,25},{stock,"shout2_extra",stock,91},
};
}

std::optional<Profile> Profile::bind(const nfh::bnd::Archive& archive) {
    try {
        const auto stageBytes=member(archive,"leveldata.xml");
        const auto levelBytes=member(archive,"level_mail/level.xml");
        const auto combineBytes=member(archive,"level_mail/combine.xml");
        const auto triggerBytes=member(archive,"level_mail/trigger.xml");
        const auto tricksBytes=member(archive,"level_mail/tricks.xml");
        const auto localObjects=member(archive,"level_mail/objects.xml");
        const auto localAnims=member(archive,"level_mail/anims.xml");
        const auto genericObjects=member(archive,"generic/objects.xml");
        const auto genericAnims=member(archive,"generic/anims.xml");
        if (!exact(stageBytes,1042,{{0xdc19aef3,0x1250a845,0x27919acb,0xd220a591,0xb91a6e03,0x93096d98,0x2b0fe3cd,0xda889625}}) ||
            !exact(levelBytes,4285,{{0xb39a8543,0xe70c0017,0x653f1ead,0xeb44a6b1,0xeef075e8,0x9e628dc9,0xa02f8a2f,0x3c8d6a86}}) ||
            !exact(combineBytes,1454,{{0x56ea7b55,0x5cece7fd,0xfba8a801,0x24b62b5a,0x143713e4,0xfbab72d7,0xa1df6c35,0x0198ca1e}}) ||
            !exact(triggerBytes,692,{{0xfee749fd,0xea4e9838,0x2e94e88f,0xf820a1c5,0x10855b0d,0xcafdd7d5,0x84baaf91,0x42020ed7}}) ||
            !exact(tricksBytes,676,{{0x07a14413,0xbec86f6b,0xd9a7b76b,0x3c02fb22,0xe39b93ee,0x7ac4683f,0xcf5dbd88,0x831e3ca3}}) ||
            !exact(localObjects,20510,{{0xc2a578ce,0xbcefeaaa,0xfd246813,0x2c8ffcb8,0xf1a348a8,0x78034c7b,0x708368c7,0xae72d809}}) ||
            !exact(localAnims,18768,{{0x284092c3,0x6d5f98d7,0x58353c8d,0x7ecd9477,0x0795fd90,0xe5c7d4a0,0xf1a17563,0x41dfb940}}) ||
            !exact(genericObjects,5808,{{0x0633da6d,0x81dcebd7,0xe9327a1d,0xc9c33f66,0x583f8102,0x51101f12,0xd9767899,0xde298b23}}) ||
            genericAnims.size()!=92450 ||
            !exact(sv(genericAnims).substr(0,32000),32000,{{0xe8618f31,0xcfb5c871,0x86bb580e,0x1f8176bd,0x8998843b,0x735b30eb,0x93f1cb84,0x2050be02}}) ||
            !exact(sv(genericAnims).substr(32000,32000),32000,{{0x4b216c12,0xff08f75c,0x0bf8f824,0x04403755,0x6762f655,0xeed1a45e,0x4ba69fd2,0xf6b04551}}) ||
            !exact(sv(genericAnims).substr(64000),28450,{{0x7918be6f,0x065ed345,0xc25b35ad,0x103220d1,0xabf4ac2c,0xe547e05e,0x79e68f96,0x37685e65}})) return {};

        Profile out;
        const auto stages=config::parseLevelData(stageBytes);
        const auto stage=std::find_if(stages.begin(),stages.end(),[](const auto& s){return s.id==episode;});
        if(stage==stages.end() || stage->reachable!=4 || stage->minQuota!=50 || stage->time!=3600) return {};
        out.stage_=*stage;
        out.layout_=config::parseLayout(levelBytes);
        if(out.layout_.alias!="level01" || out.layout_.angryTime!=180 || out.layout_.rooms.size()!=5) return {};
        auto woody=placement(out.layout_,player), neighbor=placement(out.layout_,stock);
        if(!woody || !neighbor || woody->room!="fro" || neighbor->room!="kit") return {};
        out.woody_=std::move(*woody);
        out.neighbor_=std::move(*neighbor);
        out.tricks_=config::parseTricks(tricksBytes);
        if(out.tricks_.size()!=7) return {};

        const auto local=assets::parseObjectsXml(localObjects);
        const auto generic=assets::parseObjectsXml(genericObjects);
        const auto anims=assets::parseAnimsXml(genericAnims);
        const auto extraAnims=assets::parseAnimsXml(localAnims);
        out.containers_={{{"anc/ark","anc",{}},{"kit/fridge","kit",{}},
                          {"toi/paperbracket","toi",{}},{"toi/soapbracket","toi",{}}}};
        for (auto& container:out.containers_) {
            const auto* def=local.object(container.target);
            if(!def || std::count(def->flags.begin(),def->flags.end(),"container")!=1) return {};
            container.contents=def->contents;
        }
        for (const auto& recipe:recipes) {
            const auto first=std::find_if(out.tricks_.begin(),out.tricks_.end(),[&](const auto& t){return t.name==recipe.product;});
            const auto supply=std::find_if(out.containers_.begin(),out.containers_.end(),[&](const auto& c){return c.target==recipe.container;});
            if (first==out.tricks_.end() || first->quota[0]!=recipe.quota ||
                !local.item(recipe.ingredient) || !local.object(recipe.source) || !local.object(recipe.product) ||
                supply==out.containers_.end() || std::none_of(supply->contents.begin(),supply->contents.end(),
                    [&](const auto& value){return value.first==recipe.ingredient && value.second==1;})) return {};
        }
        for(const auto& floor:soap){
            const auto* def=local.object(floor.product);
            const auto* clip=def && def->gfxKey?extraAnims.find(*def->gfxKey,"ms"):nullptr;
            const auto r=std::find_if(out.layout_.rooms.begin(),out.layout_.rooms.end(),
                [&](const auto& row){return row.name==floor.room;});
            if(!clip || clip->frames.empty() || !local.item("soap") || r==out.layout_.rooms.end() ||
               std::count_if(r->floors.begin(),r->floors.end(),[&](const auto& f){
                    return !f.wall.value_or(false) && f.hotspot && f.hotspot->x==floor.hotspot.x && f.hotspot->y==floor.hotspot.y;
               })!=1)return {};
        }
        for (const auto& key:bindings) {
            const auto* localTarget=local.object(key.target);
            const auto* genericTarget=generic.object(key.target);
            const auto* target=localTarget ? localTarget : genericTarget;
            const auto* actor=local.object(key.actor) ? local.object(key.actor) : generic.object(key.actor);
            // The Mail neighbor fragment supplies animations but its self
            // actions come from the earlier generic actor definition.
            const auto* use=target ? target->uniqueAction(key.action,key.actor) : nullptr;
            if (!use && key.target==stock && genericTarget)
                use=genericTarget->uniqueAction(key.action,key.actor);
            if (!use || !target || !target->gfxKey || !actor || !actor->gfxKey) return {};
            const auto delay=nfh::b84::rebuild::startup::resolve_live_action_duration(
                *use,*actor->gfxKey,*target->gfxKey,anims,extraAnims);
            if(!delay || *delay!=key.expectedDelay) return {};
            out.actions_.push_back({key.target,*use,*delay});
        }
        return out;
    } catch (const std::runtime_error&) {
        return {};
    }
}

const std::array<Recipe,5>& Profile::supportedRecipes() const noexcept { return recipes; }
const Recipe* Profile::recipe(sv source, sv item) const noexcept {
    const auto it=std::find_if(recipes.begin(),recipes.end(),[&](const auto& r){return r.source==source && r.ingredient==item;});
    return it==recipes.end() ? nullptr : &*it;
}
const FloorSoap* Profile::floorSoap(sv room) const noexcept {
    const auto it=std::find_if(soap.begin(),soap.end(),[&](const auto& r){return r.room==room;});
    return it==soap.end()?nullptr:&*it;
}
sv Profile::wrongFloorKey(sv room,sv item) const noexcept {
    // The pinned combine.xml has exactly these two wrong=true rows. Both
    // operands have remove=false. kit and toi are successful recipes instead.
    if(item=="soap" && (room=="anc" || room=="lir"))return "wrong_soap";
    return {};
}
const TimedAction* Profile::action(sv target, sv actionName, sv actor) const noexcept {
    const auto it=std::find_if(actions_.begin(),actions_.end(),[&](const auto& use) {
        return use.target==target && use.definition.name==actionName && use.definition.actor==actor;
    });
    return it==actions_.end() ? nullptr : &*it;
}

std::optional<StockPlan> plan(const Profile& profile, episodes::Mail state, const Observations& obs) {
    const auto observation=[](std::optional<Variant> v)->std::optional<bool>{
        return v ? std::optional<bool>(*v==Variant::replacement) : std::nullopt;
    };
    auto next=state;
    const auto tick=episodes::runOnce(next,{observation(obs.candlebox),observation(obs.mailbox)});
    if(tick.status!=episodes::Status::modeled) return {};
    StockPlan out{next,{},tick.actorField38,tick.writesContext80ToOne,{}};
    const auto use=[&](sv obj, sv name, StepKind kind=StepKind::use) {
        const auto* def=profile.action(obj,name,stock);
        if(!def) return false;
        out.children.push_back({kind,obj,name,def->logicDelay,{},0});
        return true;
    };
    const auto approach=[&](sv target,sv topic) {
        out.topic=topic;
        out.children.push_back({StepKind::approach,target,{}, {}, {},1});
    };
    const auto prelude=[&]{out.children.push_back({StepKind::prelude,{}, {}, {}, {},0});};
    const auto restore=[&](sv outgoing,sv incoming){
        out.children.push_back({StepKind::restore,outgoing,incoming,{},1,0});
    };
    switch(state.state) {
    case 0:
    case 1:
        approach(candle,"candle");
        break;
    case 2:
        if(!use(next.takesBoomCandle ? boom : candle,"take")) return {};
        if(next.takesBoomCandle) restore(boom,candle);
        break;
    case 3:
        approach(cake,"cake");
        break;
    case 4:
        if(tick.branch=="cake_boom") prelude();
        for(const auto name:tick.selectedActions)
            if(!name.empty() && !use(cake,name)) return {};
        if(tick.branch=="cake_boom")
            out.children.push_back({StepKind::reaction,boom,{}, {},2,0});
        break;
    case 5:
        approach(mailbox,"mail");
        break;
    case 6:
        if(tick.branch=="trapped_mailbox") {
            prelude();
            if(!use(trapped,"enter",StepKind::enter) || !use(trapped,"search_mailbox") ||
               !use(trapped,"take_trap",StepKind::reaction)) return {};
            auto& reaction=out.children.back();
            reaction.selectorOrLayer=2;
            restore(trapped,mailbox);
        } else {
            if(!use(mailbox,"enter",StepKind::enter) || !use(mailbox,"search_mailbox") ||
               !use(mailbox,"read_mail") || !use(mailbox,"return_mail")) return {};
        }
        break;
    case 7:
        approach(aid,"first_aid");
        break;
    case 8:
        if(!use(aid,"take3") || !use(aid,"put_plaster")) return {};
        break;
    case 9:
        break;
    default:
        return {};
    }
    return out;
}
} // namespace nfh84::mail
