#include "sofa_profile.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace nfh::b84::rebuild::sofa {
namespace {
using Sum=std::array<std::uint32_t,8>;
using nfh84::peep::fingerprint_detail::sha256;
bool pin(std::string_view bytes,std::size_t length,const Sum& sum) {
    return bytes.size()==length && sha256(bytes)==sum;
}
bool pinned(const RawXml& x) {
    return x.genericAnims.size()==92450 && x.anims.size()==37613 &&
        pin(x.catalog,1042,{0xdc19aef3,0x1250a845,0x27919acb,0xd220a591,0xb91a6e03,0x93096d98,0x2b0fe3cd,0xda889625}) &&
        pin(x.genericObjects,5808,{0x0633da6d,0x81dcebd7,0xe9327a1d,0xc9c33f66,0x583f8102,0x51101f12,0xd9767899,0xde298b23}) &&
        pin(x.genericAnims.substr(0,32000),32000,{0xe8618f31,0xcfb5c871,0x86bb580e,0x1f8176bd,0x8998843b,0x735b30eb,0x93f1cb84,0x2050be02}) &&
        pin(x.genericAnims.substr(32000,32000),32000,{0x4b216c12,0xff08f75c,0x0bf8f824,0x04403755,0x6762f655,0xeed1a45e,0x4ba69fd2,0xf6b04551}) &&
        pin(x.genericAnims.substr(64000),28450,{0x7918be6f,0x065ed345,0xc25b35ad,0x103220d1,0xabf4ac2c,0xe547e05e,0x79e68f96,0x37685e65}) &&
        pin(x.objects,19458,{0x51ad7419,0x30fcbd5a,0x30288a07,0xa7d6271e,0x7bb5b8ae,0x51a31723,0xb5540c2d,0xcf80ea8e}) &&
        pin(x.anims.substr(0,32000),32000,{0xf3e56821,0xa37fe034,0xd4347029,0x8ef1278f,0x4ee792b3,0xffc8e14a,0x3398e29e,0x72dd3e07}) &&
        pin(x.anims.substr(32000),5613,{0xdbbaa442,0xc3c77aa4,0x514c0a20,0x36ace122,0xf728ba8d,0x9b4f63cc,0x5ce82c3e,0x3431e2fa}) &&
        pin(x.layout,4155,{0x0bda0e0e,0xbab431a2,0x862de13d,0x09627d97,0xec247cc2,0x1a7204e5,0x8db71ca7,0x76da07a4}) &&
        pin(x.combine,789,{0xde882c1e,0x64ad879a,0xce429975,0xd96397d6,0x3f5f96ce,0x8f388624,0x8ec67f2b,0x995b6072}) &&
        pin(x.tricks,596,{0x4742a133,0x50de6031,0xa589bed9,0xe0127a62,0x6b63c6c2,0xb043abfc,0x6a81913c,0x2a522e5c}) &&
        pin(x.trigger,212,{0x19a8dddb,0xf1eaaba0,0xda690e07,0xd6ba0b63,0x0edb35bb,0x1ccbad9c,0x70cbb1a4,0xebf3a224});
}
std::optional<Placement> readPlacement(const cfg::Layout& layout,std::string_view name,cfg::Placement::Kind kind) {
    std::optional<Placement> result;
    for(const auto& room:layout.rooms) for(const auto& p:room.placements) if(p.name==name){
        if(p.kind!=kind || result)return std::nullopt;
        const auto initial=cfg::initializeRoomPlacement(p);
        if(!initial.visible || (kind==cfg::Placement::Kind::actor && initial.animation!="ms2"))return std::nullopt;
        result=Placement{room.name,{initial.position.x,initial.position.y},initial.layer};
    }
    return result;
}
bool bindActions(Profile& p,const asset::ObjectIndex& base,const asset::ObjectIndex& local,
                 const asset::AnimationIndex& baseAnims,const asset::AnimationIndex& localAnims) {
    for(const auto* index:{&base,&local}) for(const auto& [target,definition]:index->objects) {
        for(const auto& a:definition.actions){
            if(a.actor!="neighbor" && a.actor!="woody")continue; // other actors are not placed in Sofa
            const auto* actor=local.object(a.actor);
            if(!actor)actor=base.object(a.actor);
            if(!actor || actor->kind!=asset::DefKind::actor || actor->gfxKey!=a.actor)return false;
            const auto gfx=definition.gfxKey ? std::optional<std::string_view>{*definition.gfxKey} : std::nullopt;
            const auto ticks=startup::resolve_live_action_duration(a,*actor->gfxKey,gfx,baseAnims,localAnims);
            if(!ticks)return false;
            const UseKey k{target,a.actor,a.name};
            const auto one=p.actions.find(k);
            if(one!=p.actions.end())return false; // no overlapping action definitions in supplied Sofa
            p.actions.emplace(k,BoundAction{a,*ticks});
        }
    }
    return true;
}
std::optional<DoorLeg> bindLeg(const Profile& p,const asset::ObjectIndex& defs,std::string_view src,
                              std::string_view dst,std::string_view actor){
    const auto geo=motion::resolveAuthoredDoorGeometry(p.layout,defs,src,dst,actor);
    if(!geo.leg)return std::nullopt;
    const auto* enter=p.use(geo.leg->departure.name,actor,"enter");
    const auto* leave=p.use(geo.leg->arrival.name,actor,"leave");
    if(!enter || !leave || !enter->definition.explicitTicks || !leave->definition.explicitTicks ||
       !leave->definition.actorAfter)return std::nullopt;
    return DoorLeg{*geo.leg,enter->duration,leave->duration,*leave->definition.actorAfter};
}
} // namespace

const motion::AuthoredApproach* Profile::neighborContact(std::string_view name) const {
    const auto found=neighborContacts.find(name);
    return found==neighborContacts.end()?nullptr:&found->second;
}

const BoundAction* Profile::use(std::string_view obj,std::string_view actor,std::string_view action) const {
    const auto found=actions.find({std::string(obj),std::string(actor),std::string(action)});
    return found==actions.end()?nullptr:&found->second;
}

std::optional<Profile> bindProvidedProfile(const RawXml& xml){
    if(!pinned(xml))return std::nullopt;
    try {
        Profile p{};
        p.layout=cfg::parseLayout(xml.layout);
        if(p.layout.alias!="level01" || p.layout.rooms.size()!=5 || p.layout.angryTime!=240)return std::nullopt;
        const auto stages=cfg::parseLevelData(xml.catalog);
        const auto stage=std::find_if(stages.begin(),stages.end(),[](const auto& s){return s.id=="level_sofa";});
        if(stage==stages.end() || stage->reachable!=4 || stage->minQuota!=50 || stage->time!=3600)return std::nullopt;
        p.stage=*stage;
        p.tricks=cfg::parseTricks(xml.tricks);
        if(p.tricks.size()!=6)return std::nullopt;
        const auto base=asset::parseObjectsXml(xml.genericObjects);
        const auto local=asset::parseObjectsXml(xml.objects);
        const auto baseAnims=asset::parseAnimsXml(xml.genericAnims);
        const auto localAnims=asset::parseAnimsXml(xml.anims);
        if(!bindActions(p,base,local,baseAnims,localAnims))return std::nullopt;

        const auto initial=readPlacement(p.layout,"woody",cfg::Placement::Kind::actor);
        const auto neighbor=readPlacement(p.layout,"neighbor",cfg::Placement::Kind::actor);
        // Current authored reach helper rejects absent positions v. guessing.
        // Sofa uses omitted zero position widely; apply only established Loader defaults.
        for(auto& room:p.layout.rooms)for(auto& x:room.placements){
            const auto normalized=cfg::initializeRoomPlacement(x);
            if(!x.position)x.position=normalized.position;
        }
        const auto entry=bindLeg(p,local,"fro","anc","woody");
        const auto* start=p.use("woody","woody","start");
        const auto* outdoors=local.object("fro/anc");
        const auto* indoors=local.object("anc/fro");
        if(!initial || !neighbor || !entry || !start || !outdoors || !indoors ||
           outdoors->defaultActions!=std::vector<std::string>{"end"} ||
           indoors->defaultActions!=std::vector<std::string>{"end"} ||
           initial->room!="fro" || initial->anchor!=routing::Point{380,218} ||
           neighbor->room!="lir" || neighbor->anchor!=routing::Point{500,420})return std::nullopt;
        p.startup={*initial,*neighbor,*entry,start->duration,true};
        for(const auto& room:p.layout.rooms)for(const auto& edge:room.edges){
            const auto woody=bindLeg(p,local,room.name,edge.target,"woody");
            if(!woody)return std::nullopt;
            p.woodyDoors.push_back(*woody);
            if(room.name!="fro" && edge.target!="fro"){
                const auto n=bindLeg(p,local,room.name,edge.target,"neighbor");
                if(!n)return std::nullopt;
                p.neighborDoors.push_back(*n);
            }
        }
        if(p.woodyDoors.size()!=10 || p.neighborDoors.size()!=8)return std::nullopt;
        const auto targetContact=[&](std::string_view object){
            return motion::resolveAuthoredApproach(p.layout,local,object,"woody").approach;
        };
        const std::array<std::pair<std::string_view,std::string_view>,4> sources{{
            {"saw","anc/ark"},{"egg","kit/fridge"},{"laxative","toi/firstaid"},{"toiletpaper","toi/paperbracket"},
        }};
        for(std::size_t i=0;i<sources.size();++i){
            const auto& [item,obj]=sources[i];
            const auto contact=targetContact(obj);
            const auto* source=local.object(obj);
            const bool examine=i==3;
            if(!source || !contact || !local.item(item) ||
               source->contents!=std::vector<std::pair<std::string,std::int32_t>>{{std::string(item),1}} ||
               source->flags!=std::vector<std::string>{"container"} ||
               source->defaultActions!=std::vector<std::string>{examine?"examine":"open"} ||
               !p.use(obj,"woody","open") || !p.use(obj,"woody","take"))return std::nullopt;
            p.items[i]={std::string(item),std::string(obj),contact->room,contact->contact,
                examine?CollectionMode::examineContainer:CollectionMode::openContainer};
        }
        // Scope is validated by the exact combine.xml digest above. We retain
        // the five observed mappings without claiming a general recipe parser.
        const std::array<std::tuple<std::string_view,std::string_view,std::string_view,std::string_view>,5> recipes{{
            {"lir/sofa","saw","lir/sofa_broken","saw"},
            {"kit/microwave","egg","kit/microwavedirty","egg"},
            {"kit/beer","laxative","kit/laxativebeer","laxative"},
            {"toi/toilet","toiletpaper","toi/toiletstuffed","toiletpaper"},
            {"lir/tv","","lir/twistedantenna","use"},
        }};
        for(std::size_t i=0;i<recipes.size();++i){
            const auto& [from,item,to,action]=recipes[i];
            const auto contact=targetContact(from);
            const auto* use=p.use(from,"woody",action);
            const auto reward=std::find_if(p.tricks.begin(),p.tricks.end(),[key=to](const auto& x){return x.name==key;});
            if(!contact || !local.object(to) || !use || reward==p.tricks.end() || !reward->quota[0])return std::nullopt;
            p.recipes[i]={std::string(from),std::string(item),std::string(to),std::string(action),
                contact->room,contact->contact,use->duration,*reward->quota[0]};
        }
        // The native replacement record copies the old anchor and room. Only
        // use it as expected geometry; it does not mark the variant present.
        // Resolve each preserved base marker and variant's own hotspot separately.
        auto routeLayout=p.layout;
        for(const auto& recipe:p.recipes) {
            for(auto& room:routeLayout.rooms){
                const auto old=std::find_if(room.placements.begin(),room.placements.end(),
                                           [&](const auto& x){return x.name==recipe.base;});
                if(old==room.placements.end())continue;
                auto variant=*old;
                variant.name=recipe.result;
                room.placements.push_back(std::move(variant));
                break;
            }
            for(const auto* n:{&recipe.base,&recipe.result}){
                const auto contact=motion::resolveAuthoredApproach(routeLayout,local,*n,"neighbor");
                if(!contact.approach || !contact.approach->named_offset ||
                   !p.neighborContacts.emplace(*n,*contact.approach).second)return std::nullopt;
            }
        }
        const auto* def=local.object("neighbor");
        if(!def)return std::nullopt;
        for(std::size_t i=0;i<4;++i){
            const auto motionName="mrwc"+std::to_string(i);
            const auto motion=std::find_if(def->speeds.begin(),def->speeds.end(),
                                           [&](const auto& x){return x.animation==motionName;});
            const auto* anim=localAnims.find("neighbor",motionName);
            if(motion==def->speeds.end() || !motion->speed || !motion->start || !motion->noise ||
               !anim || anim->playback!=asset::Playback::loop)return std::nullopt;
            p.toiletRun[i]=*motion;
        }
        return p;
    } catch(const std::exception&) {
        return std::nullopt;
    }
}
} // namespace nfh::b84::rebuild::sofa
