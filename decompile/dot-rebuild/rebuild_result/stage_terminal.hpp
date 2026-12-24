#pragma once

#include "reaction_scorer.hpp"
#include "../rebuild_tick/world_tick.hpp"

#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace nfh::b84::rebuild {
namespace stage_tick = nfh::b84::rebuild::tick;

// Actual room/flag facts from the two resolved stock actor records. An observed
// null room (or a truly absent native actor) is distinct from an unavailable
// host observation, represented by a null outer optional in evaluate().
struct StageTerminalActor {
    std::optional<std::string_view> room;
    std::uint32_t flags{};
};
struct StageTerminalPresence {
    StageTerminalActor woody, neighbor;
    bool neighborFrozen{}; // actual Neighbor +0x78, not a render/AI guess
};

enum class StageSaveStatus { not_needed, no_profile, no_directory, written, failed };

struct StageGameOverNotice {
    nfh84::rules::Mode mode{};
    bool won{}; // original GameOverAnimMsg payload +4
    std::string_view musicCue; // pending original delivery, not playback
    std::uint32_t frame{}, elapsed{}; // post-actor snapshot, before timer increment
    std::int32_t quota{}, distinctTricks{};
};

struct StageTerminalReport {
    StageGameOverNotice notice;
    std::optional<ApplyWorldResult> profileResult;
    StageSaveStatus save = StageSaveStatus::not_needed;
    std::string saveError;
};

// Connect to WorldTick's BEFORE actor evaluator and its AFTER actor snapshot
// mode-publication callback. Never call it in response to button clicks,
// score awards, render frames or replay-only events.
class StageTerminal {
public:
    using PostGameOver = std::function<void(const StageGameOverNotice&)>;

    // 0x4357b0: set +0x5c and zero +0x58 at world construction, not after
    // animation or first caught check. The original options default is on.
    [[nodiscard]] static std::optional<StageTerminal> begin(stage_tick::WorldTick& world,
                                                           const Level& stage,
                                                           bool timeLimitEnabled = true) {
        if (world.frame()!=0 || world.updates_enabled() || stage.name.empty() || stage.set.empty() ||
            stage.state<LevelState::playable || stage.state>LevelState::perfect ||
            stage.reachable<=0 || stage.minquota<0 ||
            stage.time<0) return {};
        StageTerminal initialized(world,stage);
        world.timers().elapsed=0;
        world.timers().limit=timeLimitEnabled ? static_cast<std::uint32_t>(stage.time) : 0u;
        return initialized;
    }

    std::int32_t evaluate(stage_tick::WorldTick& world,std::int32_t previous,ReactionScorer& scorer,
                          const std::optional<StageTerminalPresence>& pair) {
        if (&world!=owner_ || !world.updates_enabled() || report_ || (previous!=0 && previous!=1))
            return previous;
        const auto mode=static_cast<nfh84::rules::Mode>(world.mode());
        if (mode!=nfh84::rules::Mode::running && mode!=nfh84::rules::Mode::mode1) return previous;

        // A missing host observation must not mean absent/hidden Woody or
        // frozen Neighbor and must not consume the pending dirty check.
        const auto knownRoom=[](const auto& room){return !room || !room->empty();};
        if (!pair || !knownRoom(pair->woody.room) || !knownRoom(pair->neighbor.room)) {
            missingPresence_=true;
            return previous;
        }
        missingPresence_=false;
        const auto& w=pair->woody;
        const auto& n=pair->neighbor;
        // Room handles are canonical within a World; equal strings mean the
        // same exact resolved name, not merely adjacent floor/camera pixels.
        const nfh84::rules::Presence presence{
            w.room ? 1u : 0u,
            n.room ? ((w.room && *w.room==*n.room) ? 1u : 2u) : 0u,
            w.flags,n.flags,pair->neighborFrozen};
        const auto& t=world.timers();
        auto score=scorer.score();
        const auto chosen=nfh84::rules::computeMode(mode,score,std::min(minquota_,100), // mods write 666: only a full score
                                                    scorer.matchesReachable(reachable_),
                                                    {t.elapsed,t.limit},presence);
        if (!score.dirty) scorer.acknowledgeResultCheck();
        const auto native=static_cast<std::int32_t>(chosen);
        if (native>=2 && native<=5) pending_=Pending{world.frame(),native};
        return native;
    }

    // 0x439df3->0x437de0: publish only a candidate actually committed by the
    // same WorldTick after *all* actor jobs performed their current update.
    // The sink receives the enqueue boundary, not the original next-tick
    // consumer. Do not start actor jobs, throw, reenter the WorldTick, or
    // mutate scores/profile before returning.
    bool onModeChanged(const stage_tick::WorldTick& world,std::int32_t mode,const ReactionScorer& scorer,
                       UserData* profile,const std::optional<std::filesystem::path>& profileDirectory = {},
                       const PostGameOver& post = {}) {
        if (&world!=owner_ || report_ || !pending_ || pending_->frame!=world.frame() ||
            pending_->mode!=mode || world.mode()!=mode) return false;
        const auto result=scorer.snapshotForMode(static_cast<nfh84::rules::Mode>(mode));
        const auto& t=world.timers();
        StageGameOverNotice notice{result.mode,result.mode==nfh84::rules::Mode::won,
                                  music(result.mode),world.frame(),t.elapsed,result.score.progress,result.scoreTag};
        report_=StageTerminalReport{notice,{},StageSaveStatus::not_needed,{}};
        pending_.reset();
        if (post) post(notice);
        if (!notice.won) return true;
        if (!profile) {
            report_->save=StageSaveStatus::no_profile;
            return true;
        }
        const auto* level=profile->findLevel(levelId_);
        if (level && (level->set!=setId_ || level->reachable!=reachable_ || level->minquota!=minquota_ || level->time!=catalogTime_)) {
            report_->profileResult=ApplyWorldResult::invalid_level;
            return true;
        }
        report_->profileResult=commitWorldResult(*profile,levelId_,result);
        if (report_->profileResult!=ApplyWorldResult::applied) return true;
        if (!profileDirectory) {
            report_->save=StageSaveStatus::no_directory;
            return true;
        }
        try {
            // Rebuilt container, isolated from the original profile. On-disk
            // atomic replacement may complete here; native stores its writer
            // stream in World+0x20, whose handle lifetime is different.
            profile->save(*profileDirectory);
            report_->save=StageSaveStatus::written;
        } catch (const std::exception& e) {
            report_->save=StageSaveStatus::failed;
            report_->saveError=e.what();
        }
        return true;
    }

    std::string_view levelId() const noexcept { return levelId_; }
    bool missingPresence() const noexcept { return missingPresence_; }
    const std::optional<StageTerminalReport>& report() const noexcept { return report_; }

private:
    struct Pending { std::uint32_t frame; std::int32_t mode; };
    explicit StageTerminal(const stage_tick::WorldTick& owner,const Level& stage)
        :owner_(&owner),levelId_(stage.name),setId_(stage.set),reachable_(stage.reachable),minquota_(stage.minquota),catalogTime_(stage.time) {}

    static std::string_view music(nfh84::rules::Mode mode) noexcept {
        using nfh84::rules::Mode;
        switch (mode) {
        case Mode::won: return "music/jingle_success_normal.mp3";
        case Mode::caught: return "music/jingle_caught.mp3";
        case Mode::mode2:
        case Mode::timeout: return "music/jingle_failed.mp3";
        default: return {};
        }
    }

    const stage_tick::WorldTick* owner_;
    std::string levelId_,setId_;
    std::int32_t reachable_,minquota_,catalogTime_;
    bool missingPresence_=false;
    std::optional<Pending> pending_;
    std::optional<StageTerminalReport> report_;
};
} // namespace nfh::b84::rebuild
