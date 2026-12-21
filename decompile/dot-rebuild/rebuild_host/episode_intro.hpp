#pragma once
#include "diagnostic_viewport.hpp"
#include <algorithm>
#include <cstdint>

namespace nfh::rebuild::ui {
// GFXEngine 10011ff0 / 10001ec0. Relative motion, not frame-rate easing.
// All script-space extents below are validated by Screen::picture first.
struct EpisodeIntro {
    using Position=DiagnosticViewport::Point;
    Position publisher, presents, logo, in, title;
    static constexpr std::uint32_t duration=8000;
    static EpisodeIntro sample(std::uint32_t ms,int publisherWidth,int publisherHeight,
                               int logoWidth,int logoHeight) noexcept {
        const auto axis=[ms](int a,int b,std::uint32_t begin) {
            if(ms<=begin)return a;
            const auto dt=static_cast<int>(std::min(ms-begin,500u));
            return a+(b-a)*dt/500; // signed truncation, including negative deltas
        };
        const int center=(800-logoWidth)/2;
        return {{(800-publisherWidth)/2,axis(50,-publisherHeight-50,2500)},
                {0,axis(publisherHeight+50,-50,2500)},
                {axis(-logoWidth,center,2500),axis(100,-logoHeight,7500)},
                {ms<7000?axis(800,0,5000):axis(0,-800,7000),300},
                {ms<7000?axis(-800,0,5000):axis(0,800,7000),350}};
    }
    // G:10011f20 only receives a keyboard event of type 1 here.
    static bool skipKey(std::uint32_t code) noexcept {
        switch(code){
        case 9:case 0x12:case 0x11:case 0xa2:case 0xa3:case 0xa0:case 0xa1:
        case 0x10:case 0x5b:case 0x5c:case 0x14:case 0xa4:case 0xa5:case 0x90:
            return false;
        default:return true;
        }
    }
    static bool skipMouse(unsigned down,unsigned changed) noexcept {
        return !(down&1u) && (changed&1u); // G:10011fc0, E:412ad0: L release
    }
};

// Opening zero-delta score packet only. G:1000fab0 consumes the queue
// once per GUI update, not per World tick or WM_PAINT. Mode 1 starts the
// trick-count blink; mode 6 releases mode 2 strictly after start+1000;
// mode 2 writes the numeric quota on the following pass.
struct IntroScore {
    enum class Phase { begin, blink, quotaPending, visible };
    Phase phase=Phase::begin;
    std::uint32_t lastToggle=0;
    bool showTricks=true;
    void update(std::uint32_t started,std::uint32_t now) noexcept {
        if(phase==Phase::visible)return;
        if(phase==Phase::quotaPending){
            phase=Phase::visible;
            showTricks=true;
            return;
        }
        // G:100091f0 and 100092a0: the widget starts visible with its
        // own stamp of zero. Late draws toggle once, never catch up.
        phase=now>started+1000u?Phase::quotaPending:Phase::blink;
        if(now>lastToggle+167u){
            lastToggle=now;
            showTricks=!showTricks;
        }
    }
};

// The loader's 250 ms completion hold (G:1002c207) stays responsive. Only
// a finished bind may transition from the progress screen to the title.
struct IntroClock {
    enum class Phase { analyse, loading, complete, presenting };
    Phase phase=Phase::analyse;
    std::uint64_t serial=0;
    std::uint32_t started=0,elapsed=0;
    bool sent=false;
    IntroScore score{};
    void loaded(std::uint64_t scene,std::uint32_t now) noexcept {
        *this={Phase::complete,scene,now,0,false};
    }
    bool readyToPresent(std::uint32_t now) const noexcept {
        return phase==Phase::complete && now-started>=250u;
    }
    void present(std::uint32_t now) noexcept {
        phase=Phase::presenting;started=now;elapsed=0;score={};
    }
    bool acknowledge(std::uint64_t scene,std::uint32_t now,bool skip) noexcept {
        if(phase!=Phase::presenting || serial!=scene || sent)return false;
        elapsed=std::min(now-started,EpisodeIntro::duration);
        score.update(started,now);
        // Keep the native strict unsigned deadline (G:10011ebe/10011ec1).
        if(!skip && now<=started+EpisodeIntro::duration)return false;
        sent=true;
        return true;
    }
};
} // namespace nfh::rebuild::ui
