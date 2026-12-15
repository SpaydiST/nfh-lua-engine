#pragma once
#include "background_music.hpp"
#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

namespace nfh::b84::audio {

// UI-thread policy. A Voice owns one live sample and reports device completion
// (not a duration guessed from MP3 frames or from the simulation clock).
enum class OutputMode { muted, suspended, awaitingFirstTick, running };

template<class Voice>
class SceneOutput {
    using Pcm=std::shared_ptr<const scene_render::PcmCue>;
    std::vector<std::unique_ptr<Voice>> effects_;
    std::unique_ptr<Voice> jingle_;
    bool jinglePaused_=false;
public:
    void stop() {
        effects_.clear();
        jingle_.reset();
        jinglePaused_=false;
    }
    void retire() {
        effects_.erase(std::remove_if(effects_.begin(),effects_.end(),
            [](const auto& voice){return voice->done();}),effects_.end());
        if(jingle_ && jingle_->done()){
            jingle_.reset();
            jinglePaused_=false;
        }
    }
    bool play(Pcm pcm) {
        if(!pcm)return false;
        retire();
        if(effects_.size()>=8)return false;
        auto voice=std::make_unique<Voice>();
        if(!voice->play(std::move(pcm)))return false;
        effects_.push_back(std::move(voice));
        return true;
    }
    bool play(const EventHit& hit) {
        if(!hit.music)return play(hit.pcm);
        if(!hit.pcm)return false;
        // Host policy: one musical one-shot, independent of the effects limit.
        // Replace an active cue only if its successor was accepted by the device.
        auto next=std::make_unique<Voice>();
        if(!next->play(hit.pcm))return false;
        jingle_=std::move(next);
        jinglePaused_=false;
        return true;
    }
    void sync(BackgroundMusic& background,OutputMode mode) {
        retire();
        if(mode==OutputMode::muted)stop(); // never replay a muted cue
        const bool suspended=mode==OutputMode::suspended;
        if(suspended)effects_.clear();
        if(jingle_ && suspended!=jinglePaused_){
            // A failed pause/resume retires the device; it cannot strand the bed.
            if(!jingle_->setPaused(suspended))jingle_.reset();
            jinglePaused_=jingle_ && suspended;
        }
        // CustomLoading/LoadingMusic.h:192-194 leaves a pending background
        // disabled until the jingle completes. Poll owned voices rather than
        // firing a callback that can outlive an old scene or unmute a pause.
        if(mode==OutputMode::running && !jingle_)(void)background.resume();
        else (void)background.pause();
    }
};
} // namespace nfh::b84::audio
