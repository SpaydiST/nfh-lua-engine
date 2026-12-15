#include "animation_clock.hpp"
#include "scene_metadata_scan.hpp"

#include <algorithm>
#include <limits>
#include <utility>

namespace nfh::b84::scene_render {
namespace {
namespace asset = nfh84::assets;
using namespace metadata_detail;
bool sfx_name(std::string_view s) {
    if (s.size()<=8 || s.size()>260 || s.substr(0,4)!="sfx/" || s.substr(s.size()-4)!=".wav")
        return false;
    return std::all_of(s.begin()+4,s.end()-4,[](char c){ return letter(c) || digit(c) || c=='_' || c=='-'; });
}

} // namespace

AnimationMedia AnimationMedia::parse(std::string_view bytes) {
    AnimationMedia media;
    media.animations_=asset::parseAnimsXml(bytes);
    scan_xml(bytes,[&](const std::vector<Tag>& path){
        if (path.size()<3 || path[0].name!="all_objects" ||
            path[1].name!="object" || path[2].name!="animation") return;
        const auto& object=required(path[1],"name");
        const auto& clip=required(path[2],"name");
        if (path.size()==3) {
            if (!media.sounds_[object].emplace(clip,Sounds{}).second) reject("duplicate cue track");
        } else if (path.size()==4 && path[3].name=="frame") {
            auto& target=media.sounds_.at(object).at(clip);
            const auto* cue=path[3].get("sfx");
            if (cue && !sfx_name(*cue)) reject("invalid relative WAV operand");
            target.push_back(cue ? std::optional{*cue} : std::nullopt);
        }
    });
    for (const auto& [gfx,clips]:media.animations_.objects) for (const auto& [name,anim]:clips) {
        const auto* sfx=media.sounds(gfx,name);
        if (!sfx || sfx->size()!=anim.frames.size()) reject("unmatched indexed cue frames");
    }
    return media;
}

const AnimationMedia::Sounds* AnimationMedia::sounds(std::string_view gfx,std::string_view clip) const noexcept {
    const auto at=sounds_.find(gfx);
    if (at==sounds_.end()) return nullptr;
    const auto track=at->second.find(clip);
    return track==at->second.end()?nullptr:&track->second;
}

asset::ArchiveNames parse_sound_filenames(std::string_view bytes) {
    asset::ArchiveNames out;
    bool saw_root=false;
    scan_xml(bytes,[&](const std::vector<Tag>& path){
        if (path.size()==1) {
            if (saw_root || path[0].name!="sfxdata") reject("expected a single sfxdata root");
            saw_root=true;
        } else if (path.size()==2 && path[1].name=="sfx") {
            const auto& name=required(path[1],"file");
            if (!sfx_name(name)) reject("invalid sfxdata WAV filename");
            out.insert(name);
        } else reject("unsupported sfxdata element");
    });
    if (!saw_root) reject("missing sfxdata root");
    return out;
}

void AnimationClock::clear() noexcept {
    track_=nullptr; sounds_=nullptr; cursor_=-1;
}

ActivationError AnimationClock::activate(const AnimationMedia& media,std::string_view gfx,
                                          std::string_view clip,std::int32_t first) noexcept {
    clear();
    const auto* track=media.animations().find(gfx,clip);
    if (!track) return ActivationError::no_animation;
    if (track->frames.size()>static_cast<std::size_t>(std::numeric_limits<std::int32_t>::max()))
        return ActivationError::too_many_frames;
    track_=track;
    sounds_=media.sounds(gfx,clip);
    // Native stores a pre-advance cursor. This range check is equivalent to
    // the native subtract-then-signed-clamp even for INT32_MIN.
    if (first>0 && static_cast<std::size_t>(first)<track_->frames.size()) cursor_=first-1;
    return ActivationError::none;
}

ActivationError AnimationClock::activate_object(const AnimationMedia& media,const asset::ObjectIndex& defs,
        std::string_view object,std::optional<std::string_view> clip,std::int32_t first) noexcept {
    if (!clip) { clear(); return ActivationError::none; }
    const auto* def=defs.object(object);
    if (!def) { clear(); return ActivationError::no_object; }
    if (!def->gfxKey) { clear(); return ActivationError::no_gfx_object; }
    return activate(media,*def->gfxKey,*clip,first);
}

AnimationSample AnimationClock::current() const noexcept {
    if (!track_ || cursor_<0) return {};
    const auto index=static_cast<std::size_t>(cursor_);
    const auto& image=track_->frames[index].gfx;
    return {index,image?std::optional<std::string_view>{*image}:std::nullopt,{},false};
}

AnimationSample AnimationClock::render_pass(bool advance) noexcept {
    if (!advance || !track_ || track_->frames.empty()) return current();
    const auto count=static_cast<std::int32_t>(track_->frames.size());
    const auto next=cursor_+1;
    if (next>=count && track_->playback==asset::Playback::oneshot) return current();
    cursor_=next>=count ? 0 : next;
    auto out=current();
    out.progressed=true;
    if (sounds_) {
        const auto& cue=(*sounds_)[*out.index];
        if (cue) out.cue=*cue;
    }
    return out;
}
} // namespace nfh::b84::scene_render
