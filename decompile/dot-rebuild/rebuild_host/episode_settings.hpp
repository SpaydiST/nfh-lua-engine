#pragma once

#include <algorithm>
#include <optional>

namespace nfh::rebuild::ui {
// Supported subset of GameOptions. E:40a8d1..40a911 defaults.
// File I/O is separate from preview and commit.
struct Preferences {
    bool timeLimit=true;
    bool coloredCursors=true;
    bool masterMute=false;
    bool musicMute=false;
    int masterVolume=96;
    int musicVolume=64;
    bool trickCamera=false; // XML and GameOptions +4: autoscroll
};

class Settings {
    Preferences current_;
    std::optional<Preferences> draft_;
public:
    void initialize(Preferences p) noexcept {if(!draft_)current_=p;}
    const Preferences& committed() const noexcept {return current_;}
    Preferences preview() const noexcept {return draft_.value_or(current_);}
    bool editing() const noexcept {return draft_.has_value();}
    bool begin() noexcept {
        if(draft_)return false;
        draft_=current_;
        return true;
    }
    void toggleMasterMute() noexcept {
        // F7 outside a dialog operates the same committed value.
        auto& value=draft_?*draft_:current_;
        value.masterMute=!value.masterMute;
    }
    bool toggleMusicMute() noexcept {
        if(!draft_)return false;
        draft_->musicMute=!draft_->musicMute;
        return true;
    }
    bool adjustVolume(bool music,int percent) noexcept {
        if(!draft_)return false;
        auto& value=music?draft_->musicVolume:draft_->masterVolume;
        auto& mute=music?draft_->musicMute:draft_->masterMute;
        percent=std::clamp(percent,0,100);
        if(value==percent && !mute)return false;
        value=percent;
        mute=false; // G:10020043 and 100200e1 clear the paired mute.
        return true;
    }
    bool toggleTimeLimit() noexcept {
        if(!draft_)return false;
        draft_->timeLimit=!draft_->timeLimit;
        return true;
    }
    bool toggleColoredCursors() noexcept {
        if(!draft_)return false;
        draft_->coloredCursors=!draft_->coloredCursors;
        return true;
    }
    bool toggleTrickCamera() noexcept {
        if(!draft_)return false;
        draft_->trickCamera=!draft_->trickCamera;
        return true;
    }
    bool apply() noexcept {
        if(!draft_)return false;
        current_=*draft_;
        draft_.reset();
        return true;
    }
    void cancel() noexcept {draft_.reset();}
};
} // namespace nfh::rebuild::ui
