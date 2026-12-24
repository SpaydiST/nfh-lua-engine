#include "host_media.hpp"
#include "diagnostic_pick_order.hpp"
#include <algorithm>
#include <limits>

namespace nfh::rebuild {
namespace {
std::string bytes(const bnd::Archive& archive,const std::string& entry){
    const auto raw=archive.read(entry);return {raw.begin(),raw.end()};
}
std::optional<std::string> ascii(const std::u16string& s){
    if(std::any_of(s.begin(),s.end(),[](char16_t code){return code>=128;}))return std::nullopt;
    return std::string(s.begin(),s.end());
}
}

std::unique_ptr<HostMedia> HostMedia::bind(const RunSession& run,const std::filesystem::path& data,
        const std::filesystem::path& graphicsOverride,const std::filesystem::path& soundOverride,
        std::string* bindError){
    if(bindError)bindError->clear();
    if(!run.data().active() || run.drawRecords().empty()){
        if(bindError)*bindError="no live scene records";
        return {};
    }
    try {
        const auto& arc=run.data().levelData();
        const auto scope=run.data().activeId()+"/";
        const auto a=bytes(arc,"generic/objects.xml"), b=bytes(arc,"generic/anims.xml"), c=bytes(arc,"generic/gfxdata.xml");
        const auto d=bytes(arc,scope+"objects.xml"), e=bytes(arc,scope+"anims.xml"), f=bytes(arc,scope+"gfxdata.xml");
        auto catalog=scene_media::SceneDrawCatalog::parse(run.data().active()->layout,{a,b,c},{d,e,f});
        auto names=scene_media::parse_sound_filenames(bytes(arc,"generic/sfxdata.xml"));
        const auto extra=scene_media::parse_sound_filenames(bytes(arc,scope+"sfxdata.xml"));
        names.insert(extra.begin(),extra.end());
        auto host=std::unique_ptr<HostMedia>(new HostMedia(run,std::move(catalog),std::move(names)));
        // Loader.dll 10009c6e/1000a355: bit 2 is a logical door,
        // not an animation name or a guessed object-name prefix.
        for(const auto* scopeXml:{&a,&d}){
            const auto objects=nfh84::assets::parseObjectsXml(*scopeXml);
            for(const auto& [key,def]:objects.objects)
                if(def.kind==nfh84::assets::DefKind::door)host->doors_.insert(key);
        }
        host->graphics_=bnd::open_media(bnd::MediaRole::graphics,data,graphicsOverride);
        host->playback_.cacheTexturesFrom(host->graphics_.get());
        host->sound_=bnd::open_media(bnd::MediaRole::sound,data,soundOverride);
        host->bindHouse(run.data().active()->layout);
        host->bindScenery(run.data().active()->layout);
        return host;
    } catch(const std::exception& error) {
        if(bindError)*bindError=error.what();
        return {};
    }
}

void HostMedia::bindHouse(const nfh84::config::Layout& layout) {
    // Only the verified pre-room layer-zero placement can be static. Do
    // not infer a backdrop from the filename, room bounds or declared level
    // size (the Peep bitmap is significantly taller than the latter).
    if(!layout.globalHouse)return;
    const auto placement=nfh84::config::initializeRoomPlacement(*layout.globalHouse);
    if(!placement.visible || placement.layer!=0)return;
    const auto& catalog=playback_.catalog();
    if(!catalog.is_static_loop("house",placement.animation)){
        // A house that moves (rain in the window, flicker) plays its clip.
        animatedHouse_=graphics_.get() && catalog.plan({"house",true,scene_media::Residence::global,{},
            scene_media::PointI{placement.position.x,placement.position.y},0},{"house",placement.animation,0},{0,0});
        scenery_.insert(scenery_.begin(),{"house","house",true,scene_media::Residence::global,{},
            scene_media::PointI{placement.position.x,placement.position.y},0});
        sceneryStart_.push_back({"house","house",placement.animation});
        return;
    }
    const scene_media::DrawSubject subject{"house",true,scene_media::Residence::global,{},
        scene_media::PointI{placement.position.x,placement.position.y},0};
    const auto plan=catalog.plan(subject,{"house",placement.animation,0},{0,0});
    if(!plan)return;
    houseMember_=plan.value->member;
    if(!graphics_.get()){
        house_.error=scene_media::MediaError::archive_unavailable;
        return;
    }
    ++houseLoadAttempts_;
    // Straight is only a placeholder here: loading doesn't alter the RGBA
    // bytes, and synchronize() selects the actual policy at draw time.
    house_=scene_media::load_world_texture(*plan.value,graphics_.get(),scene_media::Alpha::straight);
}

void HostMedia::bindScenery(const nfh84::config::Layout& layout) {
    std::set<std::string> seen;
    for(const auto& item:layout.scenery){
        const auto placed=nfh84::config::initializeRoomPlacement(item);
        // A name from a room keeps its room: there is one object per name.
        const bool roomed=std::any_of(layout.rooms.begin(),layout.rooms.end(),[&](const auto& room){
            return std::any_of(room.placements.begin(),room.placements.end(),[&](const auto& p){return p.name==item.name;});});
        if(roomed || !placed.visible || placed.layer<0 || placed.layer>4 || !seen.insert(item.name).second)continue;
        scenery_.push_back({item.name,item.name,true,scene_media::Residence::global,{},
            scene_media::PointI{placed.position.x,placed.position.y},placed.layer});
        sceneryStart_.push_back({item.name,item.name,placed.animation});
    }
}

std::optional<scene_media::PlaybackUpdate> HostMedia::synchronize(std::optional<scene_media::Alpha> alpha){
    if(run_.sceneSerial()!=scene_)return std::nullopt;
    auto records=run_.drawRecords();
    const auto& journal=run_.activations();
    const auto dropped=run_.activationsDropped();
    if(records.empty() || next_>dropped+journal.size())return std::nullopt;
    const auto unread=next_>dropped?next_-dropped:0;
    orderRankedDrawRecords(records);
    std::vector<scene_media::PlaybackSubject> subjects;
    subjects.reserve(records.size()+scenery_.size());
    // A placement outside the rooms is one object with its record: it stays
    // global while the record has no room, and the record says if it is there.
    std::set<std::string,std::less<>> global;
    for(const auto& item:scenery_){
        const auto own=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.name==item.instance;});
        if(own!=records.end() && own->room)continue;
        global.insert(item.instance);
        subjects.push_back(item);
        subjects.back().alpha=alpha;
        if(own!=records.end()){
            subjects.back().active=own->active;
            subjects.back().incarnation=own->incarnation;
        }
    }
    for(const auto& record:records){
        if(global.count(record.name))continue;
        const auto p=record.point;
        subjects.push_back({record.name,record.name,record.active,
            record.room?scene_media::Residence::room:scene_media::Residence::roomless,
            record.room.value_or(std::string{}),p?std::optional{scene_media::PointI{p->x,p->y}}:std::nullopt,
            record.layer,std::nullopt,alpha,record.incarnation});
    }
    std::vector<scene_media::PlaybackActivation> input;
    input.reserve(journal.size()-unread+sceneryStart_.size());
    input.insert(input.end(),sceneryStart_.begin(),sceneryStart_.end());
    for(std::size_t i=unread;i<journal.size();++i){
        const auto& packet=journal[i].packet;
        if(!packet.object)return std::nullopt;
        const auto name=ascii(*packet.object);
        const auto animation=packet.animation?ascii(*packet.animation):std::nullopt;
        if(!name || (packet.animation && !animation))return std::nullopt;
        input.push_back({*name,*name,animation,packet.frame,journal[i].incarnation,
                         journal[i].reverseDoorEnter});
    }
    auto applied=playback_.update(std::move(subjects),input);
    if(applied){
        next_=dropped+journal.size();
        sceneryStart_.clear();
        houseAlpha_=alpha;
    }
    return applied;
}

namespace {
using Room=nfh84::config::Room;
using Floor=nfh84::config::Floor;
using Point=scene_media::PointI;
std::optional<Point> roomLocalPoint(const Room& room,Point world) noexcept {
    const auto x=std::int64_t{world.x}-room.offset.x;
    const auto y=std::int64_t{world.y}-room.offset.y;
    using Range=std::numeric_limits<std::int32_t>;
    if(x<(Range::min)() || x>(Range::max)() || y<(Range::min)() || y>(Range::max)())return {};
    return Point{static_cast<std::int32_t>(x),static_cast<std::int32_t>(y)};
}
const Floor* regionAt(const Room& room,Point local) noexcept {
    for(const auto& floor:room.floors)
        if(local.x>=floor.offset.x && local.y>=floor.offset.y &&
           local.x<=std::int64_t{floor.offset.x}+floor.size.x &&
           local.y<=std::int64_t{floor.offset.y}+floor.size.y)return &floor;
    return nullptr;
}
}

HostMedia::WorldTarget HostMedia::pickObject(Point point,const Room* restrictRoom) const {
    // GFX 10025910: one registration order across the whole scene.
    // Only the diagnostic picker supplies an isolated room and a local point.
    using Status=WorldTarget::Status;
    const auto& rooms=run_.data().active()->layout.rooms;
    WorldTarget best{Status::none};
    std::int32_t layer=0;
    std::optional<std::uint64_t> first;
    for(const auto& record:run_.drawRecords()){
        if(!record.active || !record.room || !record.point || !record.animation ||
           !record.layer || *record.layer<layer)continue;
        Point local=point;
        if(restrictRoom){
            if(*record.room!=restrictRoom->name)continue;
        }else{
            const auto it=std::find_if(rooms.begin(),rooms.end(),[&](const auto& r){return *record.room==r.name;});
            if(it==rooms.end())continue;
            const auto p=roomLocalPoint(*it,point);
            if(!p)continue;
            local=*p;
        }
        const auto clip=ascii(*record.animation);
        if(!clip)continue;
        const scene_media::DrawSubject subject{record.name,true,scene_media::Residence::room,
            *record.room,Point{record.point->x,record.point->y},record.layer};
        if(!playback_.catalog().hit_region(subject,*clip,local))continue;
        const auto rank=record.gfxOrder;
        if(*record.layer==layer){
            if(!first || !rank || *first==*rank){
                first.reset();
                best={Status::ambiguous};
                continue;
            }
            if(*rank>*first)continue;
        }
        layer=*record.layer;
        first=rank;
        best={Status::object,*record.room,record.name,local,{},record.incarnation};
    }
    return best;
}

HostMedia::WorldTarget HostMedia::worldPointerTarget(Point world,bool hasHeld) const {
    using Status=WorldTarget::Status;
    const auto* stage=run_.data().active();
    const auto actorRoom=run_.worldPointerRoom();
    if(!boundTo(run_) || !stage || (actorRoom.empty() && !run_.inDoorPair()) || run_.startupPending() ||
       run_.terminalReport() || run_.episodeIntroPending())return {};
    if(world.x<0 || world.y<0 || world.x>=stage->layout.size.x || world.y>=stage->layout.size.y)
        return {Status::none};
    auto hit=pickObject(world,nullptr);
    if(hit.status==Status::ambiguous)return hit;
    // 4070a2..40719a: a remote door does not dispatch its use without
    // an item. Keep its parent room even if another region lies below it.
    if(hit.status==Status::object &&
       (hit.room==actorRoom || hasHeld || !doors_.count(hit.object)))return hit;
    for(const auto& room:stage->layout.rooms){
        const auto local=roomLocalPoint(room,world);
        if(!local)continue;
        const auto* region=regionAt(room,*local);
        if(!region)continue;
        // GFX 10025890: first inclusive region wins across room boundaries.
        const bool parent=hit.status==Status::object;
        WorldTarget out{Status::none,parent?hit.room:room.name,{},parent?hit.local:*local};
        if(!region->wall.value_or(false)){
            out.status=Status::floor;
            if(region->hotspot)out.hotspot={region->hotspot->x,region->hotspot->y};
        }else if(hasHeld)out.status=Status::illegal;
        else if(out.room!=actorRoom)out.status=Status::roomGoto;
        return out;
    }
    return {Status::none};
}

HostMedia::PointerTarget HostMedia::pointerTarget(Point roomLocal) const {
    using Status=PointerTarget::Status;
    const auto* room=run_.data().observedRoom();
    if(!boundTo(run_) || !run_.data().active() || !room)return {Status::unavailable,{}};
    const auto hit=pickObject(roomLocal,room);
    if(hit.status==WorldTarget::Status::object)return {Status::object,hit.object};
    if(hit.status==WorldTarget::Status::ambiguous)return {Status::ambiguous,{}};
    const auto* region=regionAt(*room,roomLocal);
    if(region && !region->wall.value_or(false))return {Status::floor,{}};
    return {Status::none,{}};
}

std::optional<scene_media::PlaybackPass> HostMedia::draw(const scene_media::PlaybackDraw& request){
    if(run_.sceneSerial()!=scene_)return std::nullopt;
    std::optional<scene_media::PlaybackBackdrop> backdrop;
    if(houseAlpha_ && house_.texture){
        backdrop=scene_media::PlaybackBackdrop{house_.texture->sprite(),house_.texture->origin};
        backdrop->sprite.alpha=*houseAlpha_;
    }
    return playback_.render(request,graphics_.get(),sound_.get(),backdrop);
}
}
