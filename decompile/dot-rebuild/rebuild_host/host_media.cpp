#include "host_media.hpp"
#include "diagnostic_pick_order.hpp"
#include <algorithm>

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
        host->graphics_=bnd::open_media(bnd::MediaRole::graphics,data,graphicsOverride);
        host->sound_=bnd::open_media(bnd::MediaRole::sound,data,soundOverride);
        host->bindHouse(run.data().active()->layout);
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
    if(!placement.visible || placement.layer!=0 || placement.animation!="ms")return;
    const auto& catalog=playback_.catalog();
    if(!catalog.is_static_loop("house",placement.animation))return;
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

std::optional<scene_media::PlaybackUpdate> HostMedia::synchronize(std::optional<scene_media::Alpha> alpha){
    if(run_.sceneSerial()!=scene_)return std::nullopt;
    auto records=run_.drawRecords();
    const auto& journal=run_.activations();
    if(records.empty() || next_>journal.size())return std::nullopt;
    orderRankedDrawRecords(records);
    std::vector<scene_media::PlaybackSubject> subjects;
    subjects.reserve(records.size());
    for(const auto& record:records){
        const auto p=record.point;
        subjects.push_back({record.name,record.name,record.active,
            record.room?scene_media::Residence::room:scene_media::Residence::roomless,
            record.room.value_or(std::string{}),p?std::optional{scene_media::PointI{p->x,p->y}}:std::nullopt,
            record.layer,std::nullopt,alpha,record.incarnation});
    }
    std::vector<scene_media::PlaybackActivation> input;
    input.reserve(journal.size()-next_);
    for(std::size_t i=next_;i<journal.size();++i){
        const auto& packet=journal[i].packet;
        if(!packet.object)return std::nullopt;
        const auto name=ascii(*packet.object);
        const auto animation=packet.animation?ascii(*packet.animation):std::nullopt;
        if(!name || (packet.animation && !animation))return std::nullopt;
        input.push_back({*name,*name,animation,packet.frame,journal[i].incarnation});
    }
    auto applied=playback_.update(std::move(subjects),input);
    if(applied){
        next_=journal.size();
        houseAlpha_=alpha;
    }
    return applied;
}

HostMedia::PointerTarget HostMedia::pointerTarget(scene_media::PointI roomLocal) const {
    using Status=PointerTarget::Status;
    if(run_.sceneSerial()!=scene_)return {Status::unavailable,{}};
    const auto* room=run_.data().observedRoom();
    if(!room)return {Status::unavailable,{}};
    PointerTarget best{Status::none,{}};
    std::int32_t layer=0;
    std::optional<std::uint64_t> first;
    for(const auto& record:run_.drawRecords()) {
        if(record.room!=room->name || !record.point || !record.animation || !record.layer || *record.layer<layer)
            continue;
        const auto clip=ascii(*record.animation);
        if(!clip)continue;
        const scene_media::DrawSubject subject{record.name,record.active,scene_media::Residence::room,
            room->name,scene_media::PointI{record.point->x,record.point->y},record.layer};
        if(!playback_.catalog().hit_region(subject,*clip,roomLocal))continue;
        const auto rank=record.gfxOrder;
        if(*record.layer==layer){
            // An unproven same-layer registration or a duplicate rank cannot
            // be resolved using the registry's by-name order.
            if(!first || !rank || *first==*rank) {
                first.reset();
                best={Status::ambiguous,{}};
            } else if(*rank<*first) {
                first=rank;
                best={Status::object,record.name};
            }
        } else {
            layer=*record.layer;
            first=rank;
            best={Status::object,record.name};
        }
    }
    if(best.status==Status::none)for(const auto& floor:room->floors) {
        if(roomLocal.x<floor.offset.x || roomLocal.y<floor.offset.y ||
           roomLocal.x>std::int64_t{floor.offset.x}+floor.size.x ||
           roomLocal.y>std::int64_t{floor.offset.y}+floor.size.y)continue;
        if(!floor.wall.value_or(false))return {Status::floor,{}};
        break; // First inclusive region wins; a wall is not a floor walk.
    }
    return best;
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
