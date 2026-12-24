#include "scene_bindings.hpp"
#include <set>
#include <stdexcept>

namespace nfh::rebuild {
namespace {
std::string text(const bnd::Bytes& data){return {data.begin(),data.end()};}
std::optional<std::string> optional(const bnd::Archive& archive,const std::string& entry) {
    try{return text(archive.read(entry));}
    catch(const std::out_of_range&){return std::nullopt;}
}
}
SceneBindings::SceneBindings(const bnd::Archive& archive,const std::string& stage) {
    if(stage.empty()||stage.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_")!=std::string::npos)
        throw std::invalid_argument("invalid stage id for resource scope");
    const std::set<std::string> scopes{"generic",stage};
    for(const auto& scope:scopes) {
        if(auto bytes=optional(archive,scope+"/objects.xml"))
            definitions_.push_back(nfh84::assets::parseObjectsXml(*bytes));
        if(auto bytes=optional(archive,scope+"/anims.xml"))
            animations_.push_back(nfh84::assets::parseAnimsXml(*bytes));
    }
    // Piano's objects.xml only adds an action to the generic Woody. The game
    // keeps one table per actor, so he stays one full definition here too.
    if(definitions_.size()==2){
        auto& common=definitions_[0].objects;
        auto& level=definitions_[1].objects;
        const auto base=common.find("woody"),extra=level.find("woody");
        if(base!=common.end() && extra!=level.end() && base->second.gfxKey==extra->second.gfxKey && extra->second.speeds.empty()){
            auto& all=base->second.actions;
            // The lessons give him a shorter "lookat" in place of the common one.
            all.erase(std::remove_if(all.begin(),all.end(),[&](const auto& old){
                return std::any_of(extra->second.actions.begin(),extra->second.actions.end(),
                    [&](const auto& own){return own.name==old.name && own.actor==old.actor;});
            }),all.end());
            all.insert(all.end(),extra->second.actions.begin(),extra->second.actions.end());
            level.erase(extra);
        }
    }
}
std::optional<std::string> SceneBindings::inventoryImage(std::string_view key,nfh84::assets::State state) const {
    std::optional<std::string> path;
    for(const auto& index:definitions_) {
        if(const auto* item=index.item(key)) {
            const auto* img=item->image(state);
            if(!img || (path && *path!=*img))return std::nullopt;
            path=*img;
        }
    }
    return path;
}
std::optional<std::string> SceneBindings::frame(std::string_view object,std::string_view animation,std::size_t index) const {
    std::optional<std::string_view> key;
    for(const auto& entry:definitions_) {
        if(const auto* definition=entry.object(object)) {
            if(!definition->gfxKey)return std::nullopt;
            if(key && *key!=*definition->gfxKey)return std::nullopt;
            key=*definition->gfxKey;
        }
    }
    if(!key)return std::nullopt;
    std::optional<std::string> entry;
    for(const auto& scope:animations_) {
        if(const auto* anim=scope.find(*key,animation)) {
            if(index>=anim->frames.size()||!anim->frames[index].gfx)return std::nullopt;
            if(entry&&*entry!=*anim->frames[index].gfx)return std::nullopt;
            entry=anim->frames[index].gfx;
        }
    }
    // Build 84 commonly gives a bare filename under a declared graphics
    // object. Keep already-qualified catalog paths literal; never search by
    // basename or infer a directory from the actor's runtime instance name.
    if(entry && entry->find('/')==std::string::npos){
        if(key->empty() || key->size()+1+entry->size()>255)return std::nullopt;
        auto scoped=std::string(*key)+"/"+*entry;
        const nfh84::assets::ArchiveNames exact{scoped};
        if(!nfh84::assets::exactArchiveSprite(scoped,exact))return std::nullopt;
        return scoped;
    }
    return entry;
}
}
