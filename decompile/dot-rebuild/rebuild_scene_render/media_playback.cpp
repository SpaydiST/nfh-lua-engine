#include "media_playback.hpp"

#include <algorithm>
#include <array>
#include <limits>
#include <new>
#include <stdexcept>
#include <utility>

namespace nfh::b84::scene_render {
namespace {
bool identifier(std::string_view text) noexcept {
    return !text.empty() && text.size()<=1024 &&
           text.find('\0')==std::string_view::npos;
}
DrawSubject borrowed(const PlaybackSubject& live) noexcept {
    return {live.object,live.active,live.residence,live.room,live.anchor,live.layer};
}
bool valid(const PlaybackSubject& live) noexcept {
    const auto a=live.alpha;
    return identifier(live.instance) && identifier(live.object) &&
           (live.residence==Residence::global || live.residence==Residence::roomless ||
               (live.residence==Residence::room && identifier(live.room))) &&
           (!a || *a==Alpha::opaque || *a==Alpha::straight || *a==Alpha::premultiplied);
}
bool matches(const PlaybackSubject& left,const PlaybackSubject& right) noexcept {
    return left.object==right.object && left.incarnation==right.incarnation;
}
struct TextureResult {
    ResourceState status = ResourceState::limited;
    MediaError media = MediaError::none;
    tga::Error format = tga::Error::none;
    // A pass can still sample a texture just evicted by a later sprite.
    std::shared_ptr<const tga::Image> pixels;
};
struct CueResult {
    ResourceState status = ResourceState::limited;
    MediaError media = MediaError::none;
    std::shared_ptr<const PcmCue> pcm;
};
PlaybackPass failed(Error error) {return {error,{},{}};}
} // namespace

MediaPlayback::MediaPlayback(SceneDrawCatalog catalog,
            nfh84::assets::ArchiveNames sounds,PlaybackLimits limits)
    :catalog_(std::move(catalog)),sounds_(std::move(sounds)),limits_(limits) {}

std::optional<PointI> MediaPlayback::text_origin(std::string_view instance,PointI adjustment) const noexcept {
    const auto it=indices_.find(instance);
    if(it==indices_.end())return {};
    return catalog_.text_origin(borrowed(entries_[it->second].live),adjustment);
}

void MediaPlayback::cacheTexturesFrom(const bnd::Archive* mounted,std::size_t maxPixels,
                                      std::size_t maxMembers) noexcept {
    cachedTextures_.clear();
    cachedPixels_=textureHits_=textureClock_=0;
    mountedGraphics_=maxPixels && maxMembers?mounted:nullptr;
    maxTexturePixels_=maxPixels;
    maxTextureMembers_=maxMembers;
}

void MediaPlayback::rememberTexture(const std::string& member,
                                 const std::shared_ptr<const tga::Image>& pixels) noexcept {
    const auto size=pixels->rgba.size()/4u;
    if (size>maxTexturePixels_) return;
    try {
        while (!cachedTextures_.empty() &&
               (cachedTextures_.size()>=maxTextureMembers_ || cachedPixels_>maxTexturePixels_-size)) {
            const auto prior=std::min_element(cachedTextures_.begin(),cachedTextures_.end(),
                [](const auto& a,const auto& b){return a.second.used<b.second.used;});
            cachedPixels_-=prior->second.pixels->rgba.size()/4u;
            cachedTextures_.erase(prior);
        }
        if (cachedTextures_.try_emplace(member,CachedTexture{pixels,++textureClock_}).second)
            cachedPixels_+=size;
    } catch (const std::bad_alloc&) {
        // Cache insertion is optional; the current pass owns its texture.
    } catch (const std::length_error&) {}
}

PlaybackUpdate MediaPlayback::update(std::vector<PlaybackSubject> snapshot,
                                  const std::vector<PlaybackActivation>& journal) {
    if (snapshot.size()>limits_.max_subjects || journal.size()>limits_.max_journal)
        return {SnapshotError::limit,{}};
    try {
        std::vector<Entry> next;
        std::map<std::string,std::size_t,std::less<>> index;
        next.reserve(snapshot.size());
        for (auto& s:snapshot) {
            if (!valid(s)) return {SnapshotError::invalid_subject,{}};
            if (!index.emplace(s.instance,next.size()).second)
                return {SnapshotError::duplicate_instance,{}};
            const auto prior=indices_.find(s.instance);
            DrawableClock cursor;
            if (prior!=indices_.end() && matches(s,entries_[prior->second].live))
                cursor=entries_[prior->second].clock;
            next.push_back({std::move(s),std::move(cursor)});
        }
        PlaybackUpdate result{SnapshotError::none,{}};
        result.journal.reserve(journal.size());
        for (const auto& event: journal) {
            if (!identifier(event.instance) || !identifier(event.object) ||
                (event.clip && !identifier(*event.clip))) {
                result.journal.push_back({JournalStatus::invalid_packet});
                continue;
            }
            const auto found=index.find(event.instance);
            if (found==index.end()) {
                result.journal.push_back({JournalStatus::orphaned});
                continue;
            }
            auto& target=next[found->second];
            if (target.live.object!=event.object || target.live.incarnation!=event.incarnation) {
                result.journal.push_back({JournalStatus::stale});
                continue;
            }
            const auto selected=target.clock.activate(catalog_,event.object,
                event.clip?std::optional<std::string_view>(*event.clip):std::nullopt,
                event.first,event.reverse_door_enter);
            result.journal.push_back({selected==SelectionError::none?JournalStatus::applied:
                                      JournalStatus::unresolved_selection,selected});
        }
        entries_.swap(next);
        indices_.swap(index);
        return result;
    } catch (const std::bad_alloc&) {
        return {SnapshotError::allocation,{}};
    } catch (const std::length_error&) {
        return {SnapshotError::limit,{}};
    }
}

PlaybackPass MediaPlayback::render(const PlaybackDraw& request,
                          const bnd::Archive* graphics,const bnd::Archive* sound,
                          std::optional<PlaybackBackdrop> backdrop) {
    // Preflight target bounds/rows even for a missing-media/empty frame.
    const auto target=compose({}, {}, request.target,request.target_rows,request.viewport,limits_.compose);
    if (target!=Error::none) return failed(target);
    try {
        PlaybackPass result{Error::none,{},{}};
        result.frames.reserve(entries_.size());
        std::vector<DrawableClock> next;
        next.reserve(entries_.size());
        std::array<std::vector<std::size_t>,5> buckets;
        for (const auto& entry:entries_) {
            PlaybackFrame record{};
            record.instance=entry.live.instance;
            record.incarnation=entry.live.incarnation;
            record.binding=catalog_.subject_status(borrowed(entry.live));
            if (record.binding==DrawBindError::none)
                buckets[static_cast<std::size_t>(*entry.live.layer)].push_back(next.size());
            result.frames.push_back(std::move(record));
            next.push_back(entry.clock);
        }

        // Storage for this pass only. Map node storage stays stable as
        // new resources arrive. Multiple placements may share image bytes.
        std::map<std::string,TextureResult,std::less<>> textures;
        std::map<std::string,CueResult,std::less<>> sounds;
        std::size_t remaining_pixels=limits_.max_decoded_pixels;
        std::size_t remaining_pcm=limits_.max_pcm_bytes;
        std::vector<Sprite> sprites;
        std::vector<Draw> draws;
        if(backdrop) {
            const auto x=std::int64_t{backdrop->world_origin.x}+request.target_adjustment.x;
            const auto y=std::int64_t{backdrop->world_origin.y}+request.target_adjustment.y;
            constexpr auto lo=std::numeric_limits<std::int32_t>::min();
            constexpr auto hi=std::numeric_limits<std::int32_t>::max();
            // Outside the signed coordinate domain a valid source cannot
            // intersect the target. Avoid wrapping when the camera pans.
            if(x>=lo && x<=hi && y>=lo && y<=hi) {
                sprites.push_back(backdrop->sprite);
                draws.push_back({0,Bucket::zero,{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)}});
            }
        }
        for (const auto& bucket:buckets) for (const auto i:bucket) {
            const auto& live=entries_[i].live;
            auto& out=result.frames[i];
            auto sample=next[i].render_pass(request.advance);
            if (!sample.frame) {
                out.binding=DrawBindError::no_frame;
                continue;
            }
            out.frame=std::move(sample.frame);
            out.progressed=sample.progressed;
            if (sample.cue) {
                auto p=sounds.find(*sample.cue);
                if (p==sounds.end() && sounds.size()<limits_.max_unique_cues) {
                    CueResult loaded;
                    if (remaining_pcm || !sound) {
                        auto candidate=load_scene_cue(*sample.cue,sounds_,sound);
                        loaded.status=ResourceState::attempted;
                        loaded.media=candidate.error;
                        if (candidate.cue && candidate.cue->bytes.size()>remaining_pcm)
                            loaded.status=ResourceState::limited;
                        else if (candidate.cue) {
                            remaining_pcm-=candidate.cue->bytes.size();
                            loaded.pcm=std::make_shared<const PcmCue>(std::move(*candidate.cue));
                        }
                    }
                    p=sounds.emplace(std::string(*sample.cue),std::move(loaded)).first;
                }
                const CueResult empty;
                const auto& cue=p!=sounds.end()?p->second:empty;
                result.cues.push_back({live.instance,*out.frame,std::string(*sample.cue),
                                       cue.status,cue.media,cue.pcm,live.incarnation});
            }
            const auto plan=catalog_.plan(borrowed(live),*out.frame,request.target_adjustment);
            out.binding=plan.error;
            if (!plan) continue;
            out.member=plan.value->member;
            out.origin=plan.value->origin;
            if (!live.alpha) {out.resource=ResourceState::missing_alpha_policy;continue;}
            auto p=textures.find(out.member);
            if (p==textures.end() && textures.size()<limits_.max_unique_textures) {
                TextureResult loaded;
                if (remaining_pixels || !graphics) {
                    const bool cache=graphics && graphics==mountedGraphics_;
                    const auto hit=cache?cachedTextures_.find(out.member):cachedTextures_.end();
                    if (hit!=cachedTextures_.end()) {
                        ++textureHits_;
                        hit->second.used=++textureClock_;
                        const auto size=hit->second.pixels->rgba.size()/4u;
                        if (size<=remaining_pixels) {
                            loaded.pixels=hit->second.pixels;
                            loaded.status=ResourceState::attempted;
                        } else {
                            loaded.media=MediaError::unsupported_payload;
                            loaded.format=tga::Error::pixel_limit;
                        }
                    } else {
                        auto options=limits_.texture;
                        options.max_pixels=std::min(options.max_pixels,remaining_pixels);
                        auto decoded=load_world_texture(*plan.value,graphics,*live.alpha,options);
                        loaded.status=decoded.format_error==tga::Error::pixel_limit?
                                      ResourceState::limited:ResourceState::attempted;
                        loaded.media=decoded.error;
                        loaded.format=decoded.format_error;
                        if (decoded.texture) {
                            loaded.pixels=std::make_shared<const tga::Image>(std::move(decoded.texture->pixels));
                            if (cache) rememberTexture(out.member,loaded.pixels);
                        }
                    }
                    // Warm hits still consume the same per-pass resource
                    // budget as a decode; never paint more content on a hit.
                    if (loaded.pixels) remaining_pixels-=loaded.pixels->rgba.size()/4u;
                }
                p=textures.emplace(out.member,std::move(loaded)).first;
            }
            if (p==textures.end()) {out.resource=ResourceState::limited;continue;}
            const auto& texture=p->second;
            out.resource=texture.status;
            out.media=texture.media;
            out.format=texture.format;
            if (!texture.pixels) continue;
            const auto& image=*texture.pixels;
            // Decoded bytes alone are shared, never alpha, clip or positioning.
            draws.push_back({sprites.size(),static_cast<Bucket>(*live.layer),*out.origin,live.clip});
            sprites.push_back({{image.width,image.height},image.rgba.data(),image.rgba.size(),*live.alpha});
            out.queued=true;
        }
        const auto status=compose(sprites,draws,request.target,request.target_rows,request.viewport,limits_.compose);
        if (status!=Error::none) return failed(status);
        for (std::size_t i=0;i<entries_.size();++i) entries_[i].clock=std::move(next[i]);
        return result;
    } catch (const std::bad_alloc&) {
        return failed(Error::allocation);
    } catch (const std::length_error&) {
        return failed(Error::limit);
    }
}
} // namespace nfh::b84::scene_render
