#include "stock_peep_neighbor.hpp"
#include "speed_assets.hpp"

#include <array>
#include <map>
#include <utility>
#include <vector>

namespace nfh::b84::motion {
namespace assets = nfh84::assets;
namespace config = nfh84::config;
namespace {

constexpr std::string_view neighbor = "neighbor";

std::optional<std::u16string> ascii(std::string_view source) {
    std::u16string text;
    for (unsigned char c : source) {
        if (c == 0 || c >= 128) return std::nullopt;
        text.push_back(static_cast<char16_t>(c));
    }
    return text;
}

std::optional<std::string> ascii(const nt::Name& source) {
    std::string text;
    if (source) for (char16_t c : *source) {
        if (c == 0 || c >= 128) return std::nullopt;
        text.push_back(static_cast<char>(c));
    }
    return text;
}

std::optional<SpeedTable> scopedNeighborSpeed(const assets::ObjectIndex& generic,
                                               const assets::ObjectIndex& episode) {
    const auto* defaults = generic.object(neighbor);
    const auto* specific = episode.object(neighbor);
    if (!defaults || !specific || defaults->kind != assets::DefKind::actor ||
        specific->kind != assets::DefKind::actor || defaults->gfxKey != "neighbor" ||
        specific->gfxKey != "neighbor") return std::nullopt;
    // Both live scopes emit these definitions. Their equal values make the
    // binding invariant to override order, so no general merge is assumed.
    std::map<std::string, const assets::AnimationSpeedDef*, std::less<>> a, b;
    for (const auto& entry : defaults->speeds) if (!a.emplace(entry.animation, &entry).second) return std::nullopt;
    for (const auto& entry : specific->speeds) if (!b.emplace(entry.animation, &entry).second) return std::nullopt;
    constexpr std::array<std::string_view,8> codes{"mg0","mg1","mg2","mg3","mr0","mr1","mr2","mr3"};
    if (a.size() != codes.size() || b.size() != codes.size()) return std::nullopt;
    SpeedTable result;
    for (const auto key : codes) {
        const auto first = a.find(key), second = b.find(key);
        if (first == a.end() || second == b.end()) return std::nullopt;
        const auto& x = *first->second;
        const auto& y = *second->second;
        if (!x.speed || !x.start || !x.noise || *x.speed <= 0 || *x.start < 0 || *x.noise != 0 ||
            x.speed != y.speed || x.start != y.start || x.noise != y.noise) return std::nullopt;
        result.set(x.animation, {*x.speed, *x.start, *x.noise});
    }
    return result;
}

std::optional<nt::ResolvedAction> action(const assets::ActionDef& a) {
    if (!a.explicitTicks || *a.explicitTicks < 0 || a.noise != 0 || a.behavior ||
        a.behaviorActor || a.hasAlwaysAttribute || !a.actorBegin || !a.objectBegin || !a.objectAfter)
        return std::nullopt;
    nt::ResolvedAction result;
    result.duration = *a.explicitTicks;
    const auto copy = [](const std::optional<std::string>& s, nt::Name& out) {
        if (!s) return true;
        out = ascii(std::string_view(*s));
        return out.has_value();
    };
    if (!copy(a.actorBegin, result.actor_begin) || !copy(a.actorAfter, result.actor_after) ||
        !copy(a.objectBegin, result.object_begin) || !copy(a.objectAfter, result.object_after)) return std::nullopt;
    return result;
}

struct BoundLeg {
    AuthoredDoorLeg geometry;
    routing::RoomId from, to;
    nt::ResolvedAction enter, leave;
};

} // namespace

struct StockPeepNeighbor::State {
    config::Layout layout;
    assets::ObjectIndex episode;
    routing::RoomGraph graph;
    std::map<std::string, std::string, std::less<>> doorRooms;
    std::vector<RoomWalkPath> paths;
    SpeedTable speeds;
    Actor actor;
    StockNeighborPhase phase = StockNeighborPhase::idle;
    StockNeighborFailure failure = StockNeighborFailure::none;
    std::optional<routing::Point> target;
    bool pending = false;
};

std::optional<StockPeepNeighbor> StockPeepNeighbor::bind(const config::Layout& layout,
    const assets::ObjectIndex& generic, const assets::ObjectIndex& episode) {
    if (layout.alias != "level13") return std::nullopt;
    auto speeds = scopedNeighborSpeed(generic, episode);
    if (!speeds) return std::nullopt;
    auto s = std::make_shared<State>();
    s->layout = layout;
    s->episode = episode;
    s->speeds = std::move(*speeds);
    bool actorFound = false;
    for (const auto& room : layout.rooms) {
        if (s->graph.findRoom(room.name)) return std::nullopt;
        const auto roomId = s->graph.addRoom(room.name);
        s->paths.push_back({{room.path1.x,room.path1.y}, {room.path2.x,room.path2.y}});
        for (const auto& p : room.placements) {
            if (p.name == neighbor) {
                if (actorFound || p.kind != config::Placement::Kind::actor || !p.position || room.name != "lir")
                    return std::nullopt;
                const auto initial = config::initializeRoomPlacement(p);
                if (!initial.visible || initial.animation != "ms2") return std::nullopt;
                actorFound = true;
                s->actor = {{std::string(neighbor), roomId, {initial.position.x, initial.position.y}},
                            MoveMode::normal, initial.animation, false};
            }
            if (p.kind != config::Placement::Kind::door) continue;
            const auto* definition = episode.object(p.name);
            if (!definition || generic.object(p.name)) return std::nullopt;
            const auto point = resolveAuthoredApproach(layout, episode, p.name, neighbor);
            const auto exit = resolveAuthoredApproach(layout, episode, p.name, "neighbor_out");
            if (!point.approach || !exit.approach || point.approach->room != room.name ||
                !s->doorRooms.emplace(p.name, room.name).second) return std::nullopt;
            const auto id = s->graph.addDoor(p.name, point.approach->anchor, 0);
            if (point.approach->named_offset) s->graph.setHotspot(id, std::string(neighbor), *point.approach->named_offset);
            if (exit.approach->named_offset) s->graph.setHotspot(id, "neighbor_out", *exit.approach->named_offset);
        }
    }
    if (!actorFound) return std::nullopt;
    for (const auto& room : layout.rooms) for (const auto& e : room.edges) {
        const auto a = s->graph.findDoor(e.doorIn), b = s->graph.findDoor(e.doorOut);
        const auto origin = s->graph.findRoom(room.name), dest = s->graph.findRoom(e.target);
        if (!dest) return std::nullopt;
        // A neighbor XML edge whose named door was never placed is not an
        // active cross-room edge. Never borrow another endpoint with that prefix.
        if (!a || !b) continue;
        if (s->doorRooms.at(e.doorIn) != room.name || s->doorRooms.at(e.doorOut) != e.target)
            return std::nullopt;
        s->graph.addLink(*origin, {*dest, *a, *b, nt::signed_bits(e.cost)});
    }
    return StockPeepNeighbor(std::move(s));
}

StockNeighborSnapshot StockPeepNeighbor::snapshot() const {
    const auto& s = *state_;
    std::optional<std::string> room;
    if (s.actor.location.room.value < s.graph.roomCount()) room = s.graph.room(s.actor.location.room).name;
    return {std::move(room), s.actor.location.position,
            s.actor.animation.empty() ? std::nullopt : ascii(std::string_view(s.actor.animation)),
            s.phase, s.failure, s.target, s.actor.mode};
}

bool StockPeepNeighbor::setScheduledPose(const nt::Name& pose) {
    const auto parsed = ascii(pose);
    if (!parsed) return false;
    state_->actor.animation = *parsed;
    return true;
}

bool StockPeepNeighbor::applySofaLeave(std::string_view target, routing::Point expectedActorPosition,
                                        routing::Point observedObjectAnchor) {
    auto& s = *state_;
    constexpr std::string_view normal = "lir/sofa", replacement = "lir/sofa_fartbag";
    const auto lir = s.graph.findRoom("lir");
    if (s.pending || !lir || s.actor.location.room != *lir ||
        s.actor.location.position != expectedActorPosition ||
        (target != normal && target != replacement)) return false;
    const auto marker = authoredContact(normal);
    if (!marker || marker->room != "lir" || marker->contact != expectedActorPosition ||
        observedObjectAnchor != (target == normal ? marker->anchor : routing::Point{0,0})) return false;
    const auto* definition = s.episode.object(target);
    if (!definition || definition->kind != assets::DefKind::object ||
        !definition->uniqueAction("leave", neighbor)) return false;
    const assets::HotspotOffset* out = nullptr;
    for (const auto& hotspot : definition->hotspots) if (hotspot.name == "neighbor_out") {
        if (out || !hotspot.offset) return false;
        out = &*hotspot.offset;
    }
    if (!out) return false;
    // 0x473bf6 gets the named `neighbor_out` point and 0x473c4a writes it
    // before immediately queueing `leave` at 0x473c9f. It does not set a room.
    s.actor.location.position = {
        nt::signed_bits(std::uint32_t(observedObjectAnchor.x) + std::uint32_t(out->x)),
        nt::signed_bits(std::uint32_t(observedObjectAnchor.y) + std::uint32_t(out->y))};
    return true;
}

bool StockPeepNeighbor::setNativeMotionMode(std::uint32_t mode) noexcept {
    auto& s = *state_;
    if (s.pending || s.actor.location.room.value >= s.graph.roomCount()) return false;
    if (mode == 0) s.actor.mode = MoveMode::normal;
    else if (mode == 2) s.actor.mode = MoveMode::mr;
    else return false;
    return true;
}

std::optional<AuthoredApproach> StockPeepNeighbor::authoredContact(std::string_view name) const {
    auto contact = resolveAuthoredApproach(state_->layout, state_->episode, name, neighbor).approach;
    if (!contact || !contact->named_offset) return std::nullopt;
    return contact;
}

class StockNeighborApproachJob final : public nt::ActorJob {
public:
    StockNeighborApproachJob(std::shared_ptr<StockPeepNeighbor::State> state, StockNeighborGoal goal,
        nt::EntityId actor, NeighborDoorFlags flags, NeighborDoorLeaseProvider reserve)
        : ActorJob({1,1}), state_(std::move(state)), goal_(std::move(goal)), actor_(actor),
          flags_(std::move(flags)), reserve_(std::move(reserve)) {}
    ~StockNeighborApproachJob() override {
        if (!done_) finish(StockNeighborFailure::abandoned);
    }

    nt::Step run(nt::ActorJobQueue& q, nt::TimingHost& host) override {
        if (done_) return nt::Step::complete;
        if (!planned_) {
            if (const auto error = plan(); error != StockNeighborFailure::none) return finish(error);
            planned_ = true;
        }
        auto& s = *state_;
        if (lease_) {
            const auto& leg = legs_[leg_];
            if (host.animation(actor_) != leg.leave.actor_after) return finish(StockNeighborFailure::pose_mismatch);
            s.actor.animation = *ascii(leg.leave.actor_after);
            s.actor.location.room = leg.to;
            lease_.reset();
            ++leg_;
            walk_.reset();
        }
        const auto inDoorLeg = leg_ < legs_.size();
        const auto contact = inDoorLeg ? std::optional<routing::Point>(legs_[leg_].geometry.departure.approach)
                                       : goal_.contact;
        if (!contact) return finish(StockNeighborFailure::none);
        if (!walk_) walk_ = WalkStep{*contact};
        s.target = contact;
        if (s.actor.location.position != *contact) {
            s.phase = StockNeighborPhase::walking;
            const auto before = s.actor.animation;
            const auto motion = tickWalkStep(s.actor, *walk_, s.paths.at(s.actor.location.room.value), s.speeds);
            if (motion.status == StepStatus::missing_speed || motion.status == StepStatus::invalid_mode)
                return finish(StockNeighborFailure::missing_speed);
            // TimingHost may read the same actor. Preserve pre-event animation
            // until the host receives the activation, in the order emitted.
            s.actor.animation = before;
            for (const auto& event : {motion.move_animation, motion.idle_animation}) if (event) {
                nt::play_animation_if_changed(host, actor_, ascii(event->name), event->frame);
                s.actor.animation = event->name;
            }
            if (motion.status != StepStatus::arrived) return nt::Step::running;
        }
        if (!inDoorLeg) return finish(StockNeighborFailure::none);
        auto& leg = legs_[leg_];
        if (s.actor.location.room != leg.from || !flags_ || !reserve_ ||
            !active(leg.geometry.departure) || !active(leg.geometry.arrival))
            return finish(StockNeighborFailure::unavailable_door);
        auto leased = reserve_(leg.geometry, actor_);
        if (!leased) {
            s.phase = StockNeighborPhase::waiting_for_door;
            // As for ClassicStockMover, only departure busy (0x47471d)
            // requests ms3. A conservative arrival-side refusal does not.
            const auto& departure = leg.geometry.departure;
            const auto state = flags_(departure.name,departure.room);
            if (state && (*state & 0x08u)) {
                nt::play_animation_if_changed(host,actor_,u"ms3",0);
                s.actor.animation = "ms3";
            }
            return nt::Step::running;
        }
        if (!leased->reservation || leased->departure == 0 || leased->arrival == 0 ||
            leased->departure == leased->arrival || leased->departure == actor_ || leased->arrival == actor_)
            return finish(StockNeighborFailure::invalid_lease);
        auto pair = nt::ResolvedUsePhase{{leg.enter, leg.leave}, {}};
        pair.entries[0].object = leased->departure;
        pair.entries[1].object = leased->arrival;
        const auto use = std::make_shared<nt::UseTimingJob>(actor_, 0, false, nt::JobTraits{1,2},
            [pair=std::move(pair)](bool) { return pair; });
        lease_ = std::move(leased);
        // B84 enters a genuine roomless phase; it writes the destination-side
        // actor_out coordinate before beginning the paired action (0x4741e0).
        s.actor.location.room = {};
        s.actor.location.position = leg.geometry.arrival.exit;
        s.phase = StockNeighborPhase::roomless;
        s.target.reset();
        q.queue_and_run_immediately(use, host);
        return nt::Step::running;
    }

private:
    bool active(const AuthoredDoorEndpoint& door) const {
        const auto result = flags_(door.name, door.room);
        return result && (*result & routing::routing_door_mask) != 0;
    }

    StockNeighborFailure plan() {
        auto& s = *state_;
        const auto dest = s.graph.findRoom(goal_.room);
        if (!dest || s.actor.location.room.value >= s.graph.roomCount()) return StockNeighborFailure::no_route;
        if (s.actor.location.room == *dest) return StockNeighborFailure::none;
        if (!flags_ || !reserve_) return StockNeighborFailure::unavailable_door;
        auto graph = s.graph;
        for (const auto& [door, room] : s.doorRooms) {
            const auto state = flags_(door,room);
            if (!state) return StockNeighborFailure::unavailable_door;
            graph.setDoorFlags(*graph.findDoor(door), *state);
        }
        const auto plan = planWalk(graph, s.actor, {*dest, goal_.contact});
        if (plan.status != routing::RouteStatus::found || plan.rooms.size() < 2) return StockNeighborFailure::no_route;
        for (std::size_t i = 1; i < plan.rooms.size(); ++i) {
            const auto from = plan.rooms[i-1], to = plan.rooms[i];
            const auto geometry = resolveAuthoredDoorGeometry(s.layout, s.episode, graph.room(from).name,
                                                               graph.room(to).name, neighbor);
            if (!geometry.leg || !active(geometry.leg->departure) || !active(geometry.leg->arrival))
                return StockNeighborFailure::unavailable_door;
            const auto* a = s.episode.object(geometry.leg->departure.name);
            const auto* b = s.episode.object(geometry.leg->arrival.name);
            const auto* enter = a ? a->uniqueAction("enter", neighbor) : nullptr;
            const auto* leave = b ? b->uniqueAction("leave", neighbor) : nullptr;
            const auto open = enter ? action(*enter) : std::nullopt;
            const auto close = leave ? action(*leave) : std::nullopt;
            if (!open || !close || !close->actor_after) return StockNeighborFailure::unavailable_door;
            legs_.push_back({*geometry.leg, from, to, *open, *close});
        }
        return StockNeighborFailure::none;
    }

    nt::Step finish(StockNeighborFailure error) noexcept {
        done_ = true;
        lease_.reset();
        state_->pending = false;
        state_->target.reset();
        state_->failure = error;
        state_->phase = error == StockNeighborFailure::none ? StockNeighborPhase::arrived : StockNeighborPhase::failed;
        return nt::Step::complete;
    }

    std::shared_ptr<StockPeepNeighbor::State> state_;
    StockNeighborGoal goal_;
    nt::EntityId actor_;
    NeighborDoorFlags flags_;
    NeighborDoorLeaseProvider reserve_;
    std::vector<BoundLeg> legs_;
    std::optional<WalkStep> walk_;
    std::optional<NeighborDoorLease> lease_;
    std::size_t leg_ = 0;
    bool planned_ = false, done_ = false;
};

nt::ActorJobQueue::Job StockPeepNeighbor::makeApproach(StockNeighborGoal goal, nt::EntityId actor,
    NeighborDoorFlags flags, NeighborDoorLeaseProvider reserve) {
    if (state_->pending || actor == 0 || state_->actor.location.room.value >= state_->graph.roomCount()) return {};
    auto job = std::make_shared<StockNeighborApproachJob>(state_, std::move(goal), actor, std::move(flags),
                                                        std::move(reserve));
    state_->pending = true;
    state_->phase = StockNeighborPhase::queued;
    state_->failure = StockNeighborFailure::none;
    return job;
}

} // namespace nfh::b84::motion
