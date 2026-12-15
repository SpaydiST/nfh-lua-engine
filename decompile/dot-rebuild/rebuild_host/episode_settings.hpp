#pragma once

#include <optional>

namespace nfh::rebuild::ui {
// Process-local subset of gameoptions.ingame.timelimit and sfx.mastermute.
// Never reads or writes a profile or the game's gameoptions.xml.
struct Preferences {
    bool timeLimit=true;
    bool masterMute=false;
};

class Settings {
    Preferences current_;
    std::optional<Preferences> draft_;
public:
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
    bool toggleTimeLimit() noexcept {
        if(!draft_)return false;
        draft_->timeLimit=!draft_->timeLimit;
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
