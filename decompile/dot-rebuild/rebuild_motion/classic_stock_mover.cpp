#include "classic_stock_mover.hpp"

#include "../rebuild_start/live_action_duration.hpp"

#include <array>
#include <map>
#include <utility>
#include <vector>

namespace nfh::b84::motion {
namespace config = nfh84::config;
namespace assets = nfh84::assets;
namespace {

constexpr std::string_view neighbor = "neighbor";
constexpr std::string_view neighborOut = "neighbor_out";
using Variant = std::pair<std::string_view,std::string_view>; // variant key, authored base key
constexpr Variant sofaVariants[] = {
    {"lir/sofa_broken","lir/sofa"}, {"lir/twistedantenna","lir/tv"},
    {"toi/toiletstuffed","toi/toilet"}, {"kit/microwavedirty","kit/microwave"},
    {"kit/laxativebeer","kit/beer"},
};
constexpr Variant mailVariants[] = {
    {"anc/mailbox_trap","anc/mailbox"}, {"anc/mum_smeared","anc/mum"},
    {"toi/toiletstuffed","toi/toilet"}, {"kit/microwavedirty","kit/microwave"},
    {"kit/candlebox_boom","kit/candlebox"},
};
// level_pie/combine.xml. These retain their own live anchor after replacement;
// the corresponding base markers are still used by the native approach jobs.
constexpr Variant pieVariants[] = {
    {"kit/foamcream","kit/whippedcream"}, {"anc/mum_smeared","anc/mum"},
    {"toi/toiletstuffed","toi/toilet"}, {"kit/microwavedirty","kit/microwave"},
    {"toi/grease_exchanged","toi/grease"}, {"toi/aftershave_glue","toi/aftershave"},
};
constexpr std::array<std::string_view,4> pieWalk{"piewalk0","piewalk1","piewalk2","piewalk3"};

std::string read(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes = archive.read(path);
    return {bytes.begin(), bytes.end()};
}

nt::Name name(std::string_view s) {
    for (unsigned char c : s) if (c == 0 || c >= 128) return std::nullopt;
    return std::u16string(s.begin(),s.end());
}

routing::Point add(routing::Point a, routing::Point b) noexcept {
    return {nt::signed_bits(std::uint32_t(a.x) + std::uint32_t(b.x)),
            nt::signed_bits(std::uint32_t(a.y) + std::uint32_t(b.y))};
}

std::optional<routing::Point> namedOffset(const assets::Object& o, std::string_view key) {
    std::optional<routing::Point> found;
    for (const auto& h : o.hotspots) {
        if (h.name != key) continue;
        if (found || !h.offset) return std::nullopt;
        found = routing::Point{h.offset->x, h.offset->y};
    }
    return found;
}

// Loader opens generic before level (0x100048d9..0x10004901). Duplicate
// Create reuses the actor, and SetSpeed stores independently by name
// (0x43ee80 -> 0x447520). Here the two speed-name sets do not overlap.
template<std::size_t N>
bool addSpeeds(const assets::Object* source, const std::array<std::string_view,N>& keys,
                SpeedTable& dest) {
    if (!source || source->kind != assets::DefKind::actor ||
        source->gfxKey != neighbor || source->speeds.size() != keys.size()) return false;
    for (auto key : keys) {
        const assets::AnimationSpeedDef* row = nullptr;
        for (const auto& e : source->speeds) if (e.animation == key) {
            if (row) return false;
            row = &e;
        }
        if (!row || !row->speed || *row->speed <= 0 || !row->start || *row->start < 0 ||
            row->noise != 0 || dest.lookup(key)) return false;
        dest.set(row->animation,{*row->speed,*row->start,*row->noise});
    }
    return true;
}

std::optional<nt::ResolvedAction> ordinaryDoorAction(const assets::Object& o,
                                                     std::string_view key) {
    const auto* a = o.uniqueAction(key,neighbor);
    const bool enter = key == "enter";
    if (!a || !a->explicitTicks || *a->explicitTicks <= 0 ||
        a->actorBegin != "inv" || a->objectBegin != (enter ? "neighbor_enter" : "neighbor_leave") ||
        a->objectAfter != "ms" || a->noise != 0 || a->behavior || a->behaviorActor ||
        a->hasAlwaysAttribute || (enter ? a->actorAfter.has_value() :
        (a->actorAfter != "ms1" && a->actorAfter != "ms3"))) return std::nullopt;
    nt::ResolvedAction value{};
    value.actor_begin = u"inv";
    if (a->actorAfter) value.actor_after = name(*a->actorAfter);
    value.object_begin = name(*a->objectBegin);
    value.object_after = u"ms";
    value.duration = *a->explicitTicks;
    return value;
}

// Any poses and length the level gives its doors.
std::optional<nt::ResolvedAction> plainDoorAction(const assets::Object& o, std::string_view key) {
    const auto* a = o.uniqueAction(key,neighbor);
    if (!a || !a->explicitTicks || *a->explicitTicks < 0 || a->behavior || a->behaviorActor) return std::nullopt;
    const auto pose = [](const std::optional<std::string>& s) { return s ? name(*s) : nt::Name{}; };
    nt::ResolvedAction value{};
    value.actor_begin = pose(a->actorBegin);
    value.actor_after = pose(a->actorAfter);
    value.object_begin = pose(a->objectBegin);
    value.object_after = pose(a->objectAfter);
    value.duration = *a->explicitTicks;
    value.sorted_key = a->noise.value_or(0);
    return value;
}

struct Leg {
    AuthoredDoorLeg geometry;
    nt::ResolvedAction enter, leave;
};
struct TargetShape {
    std::string room;
    std::optional<routing::Point> authoredAnchor, contact, exit;
    bool enter = false, leave = false;
    std::string base;
};

} // namespace

struct ClassicStockMover::State {
    routing::RoomGraph graph;
    std::vector<RoomWalkPath> paths;
    std::map<std::string,std::string,std::less<>> doorRooms;
    std::map<std::pair<std::size_t,std::size_t>,Leg> legs;
    std::map<std::string,TargetShape,std::less<>> targets;
    SpeedTable speeds;
    Actor actor;
    StockNeighborPhase phase = StockNeighborPhase::idle;
    StockNeighborFailure failure = StockNeighborFailure::none;
    std::optional<routing::Point> target;
    bool pending = false;
    std::weak_ptr<ClassicStockApproachJob> current;
    bool general = false;
};

std::optional<ClassicStockMover> ClassicStockMover::bind(
    const nfh::bnd::Archive& archive, std::string_view stage) {
    const bool sofa = stage == "level_sofa";
    const bool pie = stage == "level_pie";
    if (!sofa && !pie && stage != "level_mail") return std::nullopt;
    try {
        const auto prefix = std::string(stage) + "/";
        const auto common = assets::parseObjectsXml(read(archive,"generic/objects.xml"));
        const auto episode = assets::parseObjectsXml(read(archive,prefix+"objects.xml"));
        const auto layout = config::parseLayout(read(archive,prefix+"level.xml"));
        if (layout.alias != "level01") return std::nullopt;

        auto s = std::make_shared<State>();
        if (!addSpeeds(common.object(neighbor),
                std::array<std::string_view,8>{"mg0","mg1","mg2","mg3","mr0","mr1","mr2","mr3"},s->speeds))
            return std::nullopt;
        const auto* localActor = episode.object(neighbor);
        if (pie) {
            if (!addSpeeds(localActor,pieWalk,s->speeds)) return std::nullopt;
            const auto clips = assets::parseAnimsXml(read(archive,prefix+"anims.xml"));
            for (const auto key : pieWalk) {
                const auto* clip = clips.find(neighbor,key);
                if (!clip || clip->playback != assets::Playback::loop || clip->frames.empty())
                    return std::nullopt;
                for (const auto& frame : clip->frames)
                    if (!frame.gfx || frame.gfx->empty()) return std::nullopt;
            }
        } else if (sofa) {
            if (!addSpeeds(localActor,std::array<std::string_view,4>{"mrwc0","mrwc1","mrwc2","mrwc3"},s->speeds))
                return std::nullopt;
        } else if (!addSpeeds(localActor,std::array<std::string_view,0>{},s->speeds)) return std::nullopt;

        const auto addTarget = [&](std::string_view key, std::string_view room,
                                   std::optional<routing::Point> authored, std::string_view base) {
            const auto* def = episode.object(key);
            if (!def || common.object(key) || def->kind != assets::DefKind::object) return false;
            const auto point = namedOffset(*def,neighbor);
            if (!point) return false;
            return s->targets.emplace(std::string(key),TargetShape{std::string(room),authored,
                point,namedOffset(*def,neighborOut),def->uniqueAction("enter",neighbor)!=nullptr,
                def->uniqueAction("leave",neighbor)!=nullptr,std::string(base)}).second;
        };
        bool actorFound = false;
        for (const auto& room : layout.rooms) {
            if (s->graph.findRoom(room.name)) return std::nullopt;
            const auto roomId = s->graph.addRoom(room.name);
            s->paths.push_back({{room.path1.x,room.path1.y},{room.path2.x,room.path2.y}});
            for (const auto& p : room.placements) {
                const auto initial = config::initializeRoomPlacement(p);
                const routing::Point anchor{initial.position.x,initial.position.y};
                if (p.name == neighbor) {
                    if (actorFound || p.kind != config::Placement::Kind::actor || !p.position ||
                        room.name != (sofa ? "lir" : "kit") || !initial.visible ||
                        initial.layer != 4 || initial.animation != "ms2") return std::nullopt;
                    actorFound = true;
                    s->actor = {{std::string(neighbor),roomId,anchor},MoveMode::normal,initial.animation,false};
                } else if (p.kind == config::Placement::Kind::object) {
                    const auto* object = episode.object(p.name);
                    if (object && namedOffset(*object,neighbor) && !addTarget(p.name,room.name,anchor,p.name))
                        return std::nullopt;
                }
            }
        }
        if (!actorFound) return std::nullopt;
        const auto addVariant = [&](const Variant& v) {
            const auto base = s->targets.find(v.second);
            return base != s->targets.end() && addTarget(v.first,base->second.room,std::nullopt,v.second);
        };
        if (sofa) {
            for (const auto& variant : sofaVariants) if (!addVariant(variant)) return std::nullopt;
        } else {
            if (pie) {
                for (const auto key : {"kit/applepie","kit/microwave","kit/whippedcream"}) {
                    const auto marker = s->targets.find(key);
                    if (marker == s->targets.end() || marker->second.room != "kit") return std::nullopt;
                }
                for (const auto& variant : pieVariants) if (!addVariant(variant)) return std::nullopt;
            } else {
                for (const auto& variant : mailVariants) if (!addVariant(variant)) return std::nullopt;
            }
            // Room-targeted soap combinations produce a positioned live object,
            // not a retained scene record; the host supplies the exact anchor.
            if (!addTarget("kit/groundsoap","kit",std::nullopt,"kit/groundsoap") ||
                !addTarget("toi/groundsoap","toi",std::nullopt,"toi/groundsoap")) return std::nullopt;
        }

        for (const auto& room : layout.rooms) for (const auto& link : room.edges) {
            const auto from = s->graph.findRoom(room.name), to = s->graph.findRoom(link.target);
            if (!to || *to == *from) return std::nullopt;
            // FRO is a leaf accessible to Woody. Neither side declares stock
            // neighbor actions/markers, so this bounded mover doesn't use it.
            if ((room.name=="fro" && link.target=="anc" && link.doorIn=="fro/anc" && link.doorOut=="anc/fro") ||
                (room.name=="anc" && link.target=="fro" && link.doorIn=="anc/fro" && link.doorOut=="fro/anc"))
                continue;
            const auto geometry = resolveAuthoredDoorGeometry(layout,episode,room.name,link.target,neighbor);
            if (!geometry.leg || geometry.leg->departure.name != link.doorIn ||
                geometry.leg->arrival.name != link.doorOut) return std::nullopt;
            const auto indexDoor = [&](const AuthoredDoorEndpoint& endpoint) {
                const auto [it,inserted] = s->doorRooms.emplace(endpoint.name,endpoint.room);
                if (!inserted && it->second != endpoint.room) return std::optional<routing::DoorId>{};
                auto id = s->graph.findDoor(endpoint.name);
                if (!id) {
                    id = s->graph.addDoor(endpoint.name,endpoint.anchor,0);
                    const auto* def = episode.object(endpoint.name);
                    s->graph.setHotspot(*id,std::string(neighbor),*namedOffset(*def,neighbor));
                    s->graph.setHotspot(*id,std::string(neighborOut),*namedOffset(*def,neighborOut));
                }
                return id;
            };
            const auto a = indexDoor(geometry.leg->departure), b = indexDoor(geometry.leg->arrival);
            const auto* open = episode.object(link.doorIn);
            const auto* close = episode.object(link.doorOut);
            if (!a || !b || !open || !close || common.object(link.doorIn) || common.object(link.doorOut))
                return std::nullopt;
            const auto enter = ordinaryDoorAction(*open,"enter"), leave = ordinaryDoorAction(*close,"leave");
            if (!enter || !leave ||
                !s->legs.emplace(std::make_pair(from->value,to->value),Leg{*geometry.leg,*enter,*leave}).second)
                return std::nullopt;
            s->graph.addLink(*from,{*to,*a,*b,nt::signed_bits(link.cost)});
        }
        if (s->legs.size()!=8 || s->doorRooms.size()!=8) return std::nullopt;
        return ClassicStockMover(std::move(s));
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<ClassicStockMover> ClassicStockMover::bindGeneral(
    const nfh::bnd::Archive& archive, std::string_view stage, std::string* why) {
    const auto refuse = [&](std::string text) {
        if (why) *why = std::move(text);
        return std::optional<ClassicStockMover>{};
    };
    try {
        const auto prefix = std::string(stage) + "/";
        auto definitions = assets::overlay(assets::parseObjectsXml(read(archive,"generic/objects.xml")),
                                           assets::parseObjectsXml(read(archive,prefix+"objects.xml")));
        rebuild::startup::resolve_door_ticks(definitions,[&] {
            return std::pair{assets::parseAnimsXml(read(archive,"generic/anims.xml")),
                             assets::parseAnimsXml(read(archive,prefix+"anims.xml"))};
        });
        const auto& episode = definitions;
        auto layout = config::parseLayout(read(archive,prefix+"level.xml"));
        config::dropRepeatedPlacements(layout);
        config::fillPositions(layout);
        auto s = std::make_shared<State>();
        s->general = true;
        if (const auto* def = episode.object(neighbor))
            for (const auto& row : def->speeds) if (row.speed && *row.speed > 0)
                s->speeds.set(row.animation,{*row.speed,row.start.value_or(0),row.noise.value_or(0)});
        if (!s->speeds.lookup("mg1") || !s->speeds.lookup("mg3")) return refuse("neighbor has no walking speeds");
        for (const auto& [key,def] : episode.objects) {
            if (key == neighbor || (def.kind != assets::DefKind::object && def.kind != assets::DefKind::actor)) continue;
            // GLObject::getHotspotPosition falls back to the anchor itself.
            s->targets.insert_or_assign(key,TargetShape{{},std::nullopt,
                namedOffset(def,neighbor).value_or(routing::Point{0,0}),namedOffset(def,neighborOut),
                def.uniqueAction("enter",neighbor)!=nullptr,def.uniqueAction("leave",neighbor)!=nullptr,key});
        }
        bool actorFound = false;
        for (const auto& room : layout.rooms) {
            if (s->graph.findRoom(room.name)) return refuse("room listed twice: "+room.name);
            const auto roomId = s->graph.addRoom(room.name);
            s->paths.push_back({{room.path1.x,room.path1.y},{room.path2.x,room.path2.y}});
            for (const auto& p : room.placements) {
                if (p.name != neighbor) continue;
                const auto initial = config::initializeRoomPlacement(p);
                if (actorFound || !initial.visible) return refuse("neighbor is hidden or placed twice");
                actorFound = true;
                s->actor = {{std::string(neighbor),roomId,{initial.position.x,initial.position.y}},
                            MoveMode::normal,initial.animation,false};
            }
        }
        // A lesson may have no neighbor (the first one, and more in mods): he is in no room and never moves.
        if (!actorFound && stage.substr(0,9) != "tutorial_") return refuse("neighbor is not placed in level.xml");
        if (!actorFound) s->actor = {{std::string(neighbor),{},{}},MoveMode::normal,"ms2",false};
        for (const auto& room : layout.rooms) for (const auto& link : room.edges) {
            const auto from = s->graph.findRoom(room.name), to = s->graph.findRoom(link.target);
            const auto edge = room.name+" -> "+link.target;
            if (!to || *to == *from) continue;
            const auto* open = episode.object(link.doorIn);
            const auto* close = episode.object(link.doorOut);
            // A door without neighbor actions is Woody's alone (the front door).
            if (!open || !close || !open->uniqueAction("enter",neighbor) || !close->uniqueAction("leave",neighbor))
                continue;
            const auto geometry = resolveAuthoredDoorGeometry(layout,episode,room.name,link.target,neighbor);
            // A door that is not placed in its room can not be walked through.
            if (!geometry.leg || geometry.leg->departure.name != link.doorIn ||
                geometry.leg->arrival.name != link.doorOut) continue;
            const auto indexDoor = [&](const AuthoredDoorEndpoint& endpoint) {
                const auto [it,inserted] = s->doorRooms.emplace(endpoint.name,endpoint.room);
                if (!inserted && it->second != endpoint.room) return std::optional<routing::DoorId>{};
                auto id = s->graph.findDoor(endpoint.name);
                if (!id) {
                    id = s->graph.addDoor(endpoint.name,endpoint.anchor,0);
                    const auto* def = episode.object(endpoint.name);
                    s->graph.setHotspot(*id,std::string(neighbor),*namedOffset(*def,neighbor));
                    s->graph.setHotspot(*id,std::string(neighborOut),*namedOffset(*def,neighborOut));
                }
                return id;
            };
            const auto a = indexDoor(geometry.leg->departure), b = indexDoor(geometry.leg->arrival);
            const auto enter = plainDoorAction(*open,"enter"), leave = plainDoorAction(*close,"leave");
            if (!a || !b || !enter || !leave) return refuse("unsupported door actions "+edge);
            if (!s->legs.emplace(std::make_pair(from->value,to->value),Leg{*geometry.leg,*enter,*leave}).second) continue;
            s->graph.addLink(*from,{*to,*a,*b,nt::signed_bits(link.cost)});
        }
        return ClassicStockMover(std::move(s));
    } catch (const std::exception& e) {
        return refuse(e.what());
    }
}

bool ClassicStockMover::leaveAt(const ClassicStockTarget& used) {
    auto& s = *state_;
    const auto subject = s.targets.find(used.name);
    if (!s.general || s.pending || subject == s.targets.end() || snapshot().room != used.room) return false;
    if (subject->second.exit) s.actor.location.position = add(used.anchor,*subject->second.exit);
    return true;
}

bool ClassicStockMover::relocate(std::string_view room, routing::Point position) {
    auto& s = *state_;
    const auto id = s.graph.findRoom(room);
    if (!s.general || s.pending || !id) return false;
    s.actor.location.room = *id;
    s.actor.location.position = position;
    return true;
}

StockNeighborSnapshot ClassicStockMover::snapshot() const {
    const auto& s = *state_;
    const auto room = s.actor.location.room;
    return {room.value < s.graph.roomCount() ? std::optional{s.graph.room(room).name} : std::nullopt,
            s.actor.location.position, s.actor.animation.empty() ? std::nullopt : name(s.actor.animation),
            s.phase,s.failure,s.target,s.actor.mode};
}

bool ClassicStockMover::setScheduledPose(const nt::Name& pose) {
    if (pose) for (const auto c : *pose) if (c==0 || c>=128) return false;
    state_->actor.animation = pose ? std::string(pose->begin(),pose->end()) : std::string{};
    return true;
}

bool ClassicStockMover::setNativeMotionMode(std::uint32_t mode) noexcept {
    auto& s = *state_;
    if (s.pending || s.actor.location.room.value >= s.graph.roomCount()) return false;
    if (mode == 0) s.actor.mode = MoveMode::normal;
    else if (mode == 2) s.actor.mode = MoveMode::mr;
    else if (mode == 3 && s.speeds.lookup("mrwc0")) s.actor.mode = MoveMode::mrwc;
    // Level_Pie::run writes 6 at 0x461af4 and 0 at 0x461f26.
    // Only the two KIT approaches are evidenced in this carrying interval.
    // An authored route names its own mode, so there the speed row decides.
    else if (s.general && mode == 1) s.actor.mode = MoveMode::sneak;
    else if (s.general && mode == 4 && s.speeds.lookup("mgbowling1")) s.actor.mode = MoveMode::bowling;
    else if (s.general && mode == 5 && s.speeds.lookup("skate1")) s.actor.mode = MoveMode::skate;
    else if (s.general && mode == 6 && s.speeds.lookup(pieWalk[0])) s.actor.mode = MoveMode::piewalk;
    else if (mode == 6 && s.speeds.lookup(pieWalk[0]) &&
             s.graph.room(s.actor.location.room).name == "kit") s.actor.mode = MoveMode::piewalk;
    else return false;
    return true;
}

std::optional<AnimationSpeed> ClassicStockMover::authoredSpeed(std::string_view key) const {
    return state_->speeds.lookup(key);
}

std::optional<AuthoredApproach> ClassicStockMover::liveContact(const ClassicStockTarget& target) const {
    const auto m = state_->targets.find(target.name);
    if (m == state_->targets.end() || (!state_->general && m->second.room != target.room) || !m->second.contact) return std::nullopt;
    return AuthoredApproach{target.name,target.room,target.anchor,m->second.contact,
                            add(target.anchor,*m->second.contact)};
}

std::optional<AuthoredApproach> ClassicStockMover::authoredContact(std::string_view target) const {
    const auto m = state_->targets.find(target);
    if (m == state_->targets.end() || !m->second.authoredAnchor) return std::nullopt;
    return liveContact({m->first,m->second.room,*m->second.authoredAnchor});
}

std::optional<StockNeighborGoal> ClassicStockMover::goToObjectX(const ClassicStockTarget& target) const {
    const auto now = snapshot();
    const auto point = liveContact(target);
    if (!point || now.room != target.room || state_->pending) return std::nullopt;
    return StockNeighborGoal{target.room,routing::Point{point->contact.x,now.position.y}};
}

std::optional<AuthoredDoorLeg> ClassicStockMover::authoredLeg(std::string_view from, std::string_view to) const {
    const auto a = state_->graph.findRoom(from), b = state_->graph.findRoom(to);
    if (!a || !b) return std::nullopt;
    const auto m = state_->legs.find({a->value,b->value});
    if (m == state_->legs.end()) return std::nullopt;
    return m->second.geometry;
}

bool ClassicStockMover::canEnter(const AuthoredApproach& marker, const ClassicStockTarget& selected) const {
    const auto now = snapshot();
    if (state_->pending || now.room != selected.room || now.room != marker.room || now.position != marker.contact)
        return false;
    const auto reached = liveContact({marker.object,marker.room,marker.anchor});
    if (!reached || reached->contact != marker.contact || reached->named_offset != marker.named_offset ||
        !liveContact(selected)) return false;
    const auto& target = state_->targets.at(selected.name);
    // Same exact live record or native fallback from retained base. A caller
    // must not present different anchors for an allegedly identical record.
    return target.enter && ((marker.object==selected.name && marker.anchor==selected.anchor) ||
                            (target.base!=selected.name && marker.object==target.base));
}

bool ClassicStockMover::applyLeave(const ClassicStockTarget& used) {
    return applyLeave(used,used);
}

bool ClassicStockMover::applyLeave(const ClassicStockTarget& engaged, const ClassicStockTarget& leaveTarget) {
    auto& s = *state_;
    const auto now = snapshot();
    const auto current = s.targets.find(engaged.name);
    const auto subject = s.targets.find(leaveTarget.name);
    if (s.pending || now.room != engaged.room || now.room != leaveTarget.room ||
        current == s.targets.end() || subject == s.targets.end() ||
        current->second.room != engaged.room || subject->second.room != leaveTarget.room ||
        !current->second.enter || !subject->second.leave || !subject->second.exit) return false;
    if (engaged.name == leaveTarget.name) {
        if (engaged.anchor != leaveTarget.anchor) return false;
    } else {
        // The modeled explicit exception is Sofa's laxative child: built
        // against the base seat even while the actor occupies the broken one.
        if (engaged.name!="lir/sofa_broken" || leaveTarget.name!="lir/sofa") return false;
    }
    s.actor.location.position = add(leaveTarget.anchor,*subject->second.exit);
    return true;
}

class ClassicStockApproachJob final : public nt::ActorJob {
public:
    ClassicStockApproachJob(std::shared_ptr<ClassicStockMover::State> s, StockNeighborGoal goal,
        nt::EntityId actor, NeighborDoorFlags flags, NeighborDoorLeaseProvider reserve)
        : ActorJob({1,1}), s_(std::move(s)), goal_(std::move(goal)), actor_(actor),
          flags_(std::move(flags)), reserve_(std::move(reserve)) {}
    ~ClassicStockApproachJob() override {
        if (!finished_) finish(StockNeighborFailure::abandoned);
    }

    bool interruptLocalWalk() noexcept {
        if (finished_ || !planned_ || !walk_ || lease_ || !s_->pending ||
            s_->phase != StockNeighborPhase::walking || s_->failure != StockNeighborFailure::none ||
            s_->actor.location.room.value >= s_->graph.roomCount()) return false;
        // An accepted behavior is neither an arrival nor an abandoned job.
        // Leave the actual position, motion class and animation intact.
        finished_ = true;
        s_->pending = false;
        s_->target.reset();
        s_->phase = StockNeighborPhase::idle;
        return true;
    }

    nt::Step run(nt::ActorJobQueue& q, nt::TimingHost& host) override {
        if (finished_) return nt::Step::complete;
        if (host.name(actor_) != u"neighbor")
            return finish(StockNeighborFailure::pose_mismatch);
        if (!planned_) {
            const auto outcome = plan();
            if (outcome != StockNeighborFailure::none) return finish(outcome);
            planned_ = true;
        }
        if (lease_) {
            const auto& geometry = legs_[leg_]->geometry;
            const auto expected = legs_[leg_]->leave.actor_after;
            if (host.animation(actor_) != expected || host.name(lease_->departure) != name(geometry.departure.name) ||
                host.name(lease_->arrival) != name(geometry.arrival.name))
                return finish(StockNeighborFailure::pose_mismatch);
            s_->actor.animation.assign(expected->begin(),expected->end());
            s_->actor.location.room = *s_->graph.findRoom(geometry.arrival.room);
            lease_.reset();
            ++leg_;
            walk_.reset();
        }
        const auto* leg = leg_ < legs_.size() ? legs_[leg_] : nullptr;
        const auto contact = leg ? std::optional{leg->geometry.departure.approach} : goal_.contact;
        if (!contact) return finish(StockNeighborFailure::none);
        s_->target = contact;
        if (!walk_) walk_ = WalkStep{*contact};
        if (s_->actor.location.position != *contact) {
            s_->phase = StockNeighborPhase::walking;
            const auto before = s_->actor.animation;
            const auto update = tickWalkStep(s_->actor,*walk_,s_->paths.at(s_->actor.location.room.value),s_->speeds);
            if (update.status == StepStatus::missing_speed || update.status == StepStatus::invalid_mode)
                return finish(StockNeighborFailure::missing_speed);
            s_->actor.animation = before;
            for (const auto& event : {update.move_animation,update.idle_animation}) if (event) {
                nt::play_animation_if_changed(host,actor_,name(event->name),event->frame);
                s_->actor.animation = event->name;
            }
            if (update.status != StepStatus::arrived) return nt::Step::running;
        }
        if (!leg) return finish(StockNeighborFailure::none);
        const auto& a = leg->geometry.departure;
        const auto& b = leg->geometry.arrival;
        if (!active(a) || !active(b)) return finish(StockNeighborFailure::unavailable_door);
        auto lease = reserve_(leg->geometry,actor_);
        if (!lease) {
            s_->phase = StockNeighborPhase::waiting_for_door;
            // 0x4748fc pushes frame 0, then global 0x51963c ("ms3",
            // initialized at 0x4a74b0). Native busy is departure-only.
            // The host may also deny a lease conservatively for other reasons.
            const auto departure = flags_(a.name,a.room);
            if (departure && (*departure & 0x08u)) {
                nt::play_animation_if_changed(host,actor_,u"ms3",0);
                s_->actor.animation = "ms3";
            }
            return nt::Step::running;
        }
        if (!lease->reservation || !lease->departure || !lease->arrival || lease->departure == lease->arrival ||
            lease->departure == actor_ || lease->arrival == actor_ ||
            host.name(lease->departure) != name(a.name) || host.name(lease->arrival) != name(b.name))
            return finish(StockNeighborFailure::invalid_lease);
        nt::ResolvedUsePhase phase{{leg->enter,leg->leave},{}};
        phase.entries[0].object = lease->departure;
        phase.entries[1].object = lease->arrival;
        auto use = std::make_shared<nt::UseTimingJob>(actor_,0,false,nt::JobTraits{1,2},
            [phase=std::move(phase)](bool){return phase;});
        lease_ = std::move(lease);
        s_->actor.location.room = {};
        s_->actor.location.position = b.exit;
        s_->phase = StockNeighborPhase::roomless;
        s_->target.reset();
        q.queue_and_run_immediately(std::move(use),host);
        // Keep the readable actor pose correct even if the caller's TimingHost
        // owns separate animation storage and doesn't forward door updates.
        const auto pose = host.animation(actor_);
        if (pose) s_->actor.animation.assign(pose->begin(),pose->end());
        return nt::Step::running;
    }

private:
    bool active(const AuthoredDoorEndpoint& endpoint) const {
        const auto state = flags_(endpoint.name,endpoint.room);
        return state && (*state & routing::routing_door_mask) != 0;
    }

    StockNeighborFailure plan() {
        const auto dest = s_->graph.findRoom(goal_.room);
        if (!dest || s_->actor.location.room.value >= s_->graph.roomCount()) return StockNeighborFailure::no_route;
        if (s_->actor.location.room == *dest) return StockNeighborFailure::none;
        if (!flags_ || !reserve_) return StockNeighborFailure::unavailable_door;
        auto graph = s_->graph;
        for (const auto& [key,room] : s_->doorRooms) {
            const auto state = flags_(key,room);
            if (!state) return StockNeighborFailure::unavailable_door;
            graph.setDoorFlags(*graph.findDoor(key),*state);
        }
        const auto route = planWalk(graph,s_->actor,{*dest,goal_.contact});
        if (route.status != routing::RouteStatus::found || route.rooms.size() < 2)
            return StockNeighborFailure::no_route;
        for (std::size_t i=1;i<route.rooms.size();++i) {
            const auto leg = s_->legs.find({route.rooms[i-1].value,route.rooms[i].value});
            if (leg == s_->legs.end() || !active(leg->second.geometry.departure) ||
                !active(leg->second.geometry.arrival)) return StockNeighborFailure::unavailable_door;
            legs_.push_back(&leg->second);
        }
        return StockNeighborFailure::none;
    }

    nt::Step finish(StockNeighborFailure failure) noexcept {
        finished_ = true;
        lease_.reset();
        s_->pending = false;
        s_->target.reset();
        s_->failure = failure;
        s_->phase = failure == StockNeighborFailure::none ? StockNeighborPhase::arrived : StockNeighborPhase::failed;
        return nt::Step::complete;
    }

    std::shared_ptr<ClassicStockMover::State> s_;
    StockNeighborGoal goal_;
    nt::EntityId actor_;
    NeighborDoorFlags flags_;
    NeighborDoorLeaseProvider reserve_;
    std::vector<const Leg*> legs_;
    std::optional<WalkStep> walk_;
    std::optional<NeighborDoorLease> lease_;
    std::size_t leg_=0;
    bool planned_=false, finished_=false;
};

nt::ActorJobQueue::Job ClassicStockMover::makeApproach(StockNeighborGoal goal, nt::EntityId actor,
    NeighborDoorFlags flags, NeighborDoorLeaseProvider reserve) {
    if (state_->pending || !actor || state_->actor.location.room.value >= state_->graph.roomCount()) return {};
    if (!state_->general && state_->actor.mode == MoveMode::piewalk && (goal.room != "kit" || !goal.contact)) return {};
    auto job = std::make_shared<ClassicStockApproachJob>(state_,std::move(goal),actor,std::move(flags),std::move(reserve));
    state_->current = job;
    state_->pending = true;
    state_->phase = StockNeighborPhase::queued;
    state_->failure = StockNeighborFailure::none;
    return job;
}

bool ClassicStockMover::interruptLocalWalk(const nt::ActorJobQueue::Job& current) noexcept {
    const auto active = state_->current.lock();
    return active && active == current && active->interruptLocalWalk();
}

} // namespace nfh::b84::motion
