#include "showcase_campaign.hpp"

#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"

#include <algorithm>
#include <array>
#include <vector>
#include <utility>

namespace nfh::b84::rebuild {
namespace {
constexpr std::array<std::string_view,3> showcaseKeys{"level_peep","level_sofa","level_mail"};

std::string member(const nfh::bnd::Archive& archive,const std::string& path) {
    const auto bytes=archive.read(path);
    return {bytes.begin(),bytes.end()};
}
}

ShowcaseCampaign::ShowcaseCampaign(UserData profile,AuthoredMap authored,
        std::optional<std::filesystem::path> directory)
    : profile_(std::move(profile)),authored_(std::move(authored)),rebuiltProfileDirectory_(std::move(directory)) {}

ShowcaseCampaign ShowcaseCampaign::fromArchive(const nfh::bnd::Archive& archive,
        std::optional<std::filesystem::path> rebuiltProfileDirectory) {
    UserData profile(nfh::rebuild::readCampaignCatalog(member(archive,"leveldata.xml")));
    AuthoredMap authored;
    const auto catalog=nfh::rebuild::readCampaignCatalog(member(archive,"leveldata.xml"));
    std::vector<std::string> keys(showcaseKeys.begin(),showcaseKeys.end());
    // leveldata.xml decides whether the remaining classic levels exist.
    for (const auto& level : catalog.levels)
        if (level.name.rfind("level_",0)==0 && archive.contains(level.name + "/tricks.xml") &&
            std::find(keys.begin(),keys.end(),level.name)==keys.end()) keys.push_back(level.name);
    for (const auto& id : keys) {
        if (!profile.findLevel(id)) throw UserDataError("Missing Showcase catalog key: " + id);
        auto layout=nfh84::config::parseLayout(member(archive,id + "/level.xml"));
        auto tricks=nfh84::config::parseTricks(member(archive,id + "/tricks.xml"));
        // Construct once to reject duplicate trick keys before opening a run.
        const ReactionScorer checked(tricks);
        (void)checked;
        authored.emplace(id,Authored{std::move(layout),std::move(tricks)});
    }
    if (rebuiltProfileDirectory) {
        std::error_code error;
        const auto status=std::filesystem::symlink_status(*rebuiltProfileDirectory,error);
        if (error || !std::filesystem::is_directory(status))
            throw UserDataError("Expected an existing rebuilt profile directory");
        profile.load(*rebuiltProfileDirectory);
    }
    return ShowcaseCampaign(std::move(profile),std::move(authored),std::move(rebuiltProfileDirectory));
}

ShowcaseStageAccess ShowcaseCampaign::availability(std::string_view stage) const noexcept {
    const auto* level=profile_.findLevel(stage);
    if (!level) return ShowcaseStageAccess::unknown_catalog_key;
    if (authored_.find(stage)==authored_.end()) return ShowcaseStageAccess::unsupported_stage;
    const auto* set=profile_.findSet(level->set);
    if (!set || set->state<SetState::playable || set->state>SetState::gold)
        return ShowcaseStageAccess::locked_set;
    if (level->state<LevelState::playable || level->state>LevelState::perfect)
        return ShowcaseStageAccess::locked_stage;
    return ShowcaseStageAccess::available;
}

const nfh84::config::Layout* ShowcaseCampaign::layout(std::string_view stage) const noexcept {
    const auto i=authored_.find(stage);
    return i==authored_.end() ? nullptr : &i->second.layout;
}

bool ShowcaseCampaign::begin(stage_tick::WorldTick& world,std::string_view stage,bool timeLimitEnabled) {
    if (active_ || world.frame()!=0 || world.updates_enabled() ||
        availability(stage)!=ShowcaseStageAccess::available) return false;
    const auto* level=profile_.findLevel(stage);
    auto fresh=std::make_unique<Active>(Active{&world,ReactionScorer(authored_.find(stage)->second.tricks),{}});
    fresh->terminal=StageTerminal::begin(world,*level,timeLimitEnabled);
    if (!fresh->terminal) return false;
    active_=std::move(fresh);
    return true;
}

bool ShowcaseCampaign::end(const stage_tick::WorldTick& world) noexcept {
    if (!active_ || active_->world!=&world) return false;
    active_.reset();
    return true;
}

std::string_view ShowcaseCampaign::activeStage() const noexcept {
    return active_ ? active_->terminal->levelId() : std::string_view{};
}

ReactionScorer* ShowcaseCampaign::scorer(const stage_tick::WorldTick& world) noexcept {
    return active_ && active_->world==&world ? &active_->scorer : nullptr;
}

const StageTerminalReport* ShowcaseCampaign::report() const noexcept {
    if (!active_) return nullptr;
    const auto& result=active_->terminal->report();
    return result ? &*result : nullptr;
}

bool ShowcaseCampaign::missingPresence() const noexcept {
    return active_ && active_->terminal->missingPresence();
}

std::int32_t ShowcaseCampaign::evaluate(stage_tick::WorldTick& world,std::int32_t previous,
        const std::optional<StageTerminalPresence>& pair) {
    return active_ ? active_->terminal->evaluate(world,previous,active_->scorer,pair) : previous;
}

bool ShowcaseCampaign::onModeChanged(const stage_tick::WorldTick& world,std::int32_t mode,
        const StageTerminal::PostGameOver& post) {
    return active_ && active_->terminal->onModeChanged(world,mode,active_->scorer,&profile_,rebuiltProfileDirectory_,post);
}
} // namespace nfh::b84::rebuild
