#include "classic_stock_mover.hpp"
#include "../rebuild_host/live_doors.hpp"

#include <iostream>
#include <map>
#include <stdexcept>
#include <vector>

namespace m = nfh::b84::motion;
namespace t = nfh::b84::rebuild::timing;
namespace cfg = nfh84::config;
using m::Point;

#define CHECK(...) do { if (!(__VA_ARGS__)) throw std::runtime_error(std::string("failed: ") + #__VA_ARGS__); } while (false)

static std::string read(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto b = archive.read(path);
    return {b.begin(),b.end()};
}

class Host final : public t::TimingHost {
public:
    explicit Host(m::ClassicStockMover& mover, const cfg::Layout& layout)
        : mover_(mover), doors_(*nfh::rebuild::LiveDoors::load(layout)) {
        for (const auto& r : layout.rooms) for (const auto& p : r.placements) if (p.kind == cfg::Placement::Kind::door) {
            const auto id = static_cast<t::EntityId>(ids_.size()) + 100;
            ids_[p.name] = id;
            names_[id] = std::u16string(p.name.begin(),p.name.end());
        }
    }

    static constexpr t::EntityId actor = 4;
    t::Name name(t::EntityId id) const override {
        if (id == actor) return u"neighbor";
        const auto i = names_.find(id);
        return i==names_.end() ? std::nullopt : i->second;
    }
    t::Name animation(t::EntityId id) const override {
        if (id == actor) return mover_.snapshot().animation;
        const auto i = clips_.find(id);
        return i==clips_.end() ? std::nullopt : i->second;
    }
    void set_animation(t::EntityId id, const t::Name& a) override {
        if (id == actor) CHECK(mover_.setScheduledPose(a));
        else clips_[id] = a;
    }
    void emit_animation(const t::AnimationActivation& a) override {
        if (a.object==u"neighbor") poses.push_back(a.animation);
    }
    std::optional<t::EntityId> find_object(const t::Name&) const override { return std::nullopt; }
    t::Point progress_anchor(t::EntityId) const override { return {}; }
    void emit_progress(const t::ProgressUpdate&) override { CHECK(false); }
    void insert_sorted(const t::Name&,std::int32_t,std::uint32_t) override { CHECK(false); }
    void remove_first_by_name(const t::Name&) override {}
    void send_behavior(const t::Name&,const t::Name&,const t::Name&) override { CHECK(false); }
    void on_use_begin_phase(t::EntityId a) override {
        const auto now = mover_.snapshot();
        CHECK(a==actor && !now.room && now.phase==m::StockNeighborPhase::roomless);
        exits.push_back(now.position);
        begin.push_back(tick_);
    }
    void on_use_end_phase(t::EntityId a) override {
        CHECK(a==actor && !mover_.snapshot().room);
        end.push_back(tick_);
    }
    std::optional<std::uint32_t> flags(std::string_view door,std::string_view room) {
        if (door==unknown) return std::nullopt;
        if (door==disabled) return 0u;
        return doors_.flags(door,room);
    }
    auto flagRead() {
        return [this](auto d,auto r){return flags(d,r);};
    }
    auto reserve() {
        return [this](const m::AuthoredDoorLeg& l,t::EntityId a) -> std::optional<m::NeighborDoorLease> {
            const auto dep=l.departure.name, arr=l.arrival.name;
            if (!doors_.reserve(dep,arr,a)) return std::nullopt;
            legs.emplace_back(dep,arr);
            return m::NeighborDoorLease{ids_.at(dep),ids_.at(arr),
                std::shared_ptr<void>(this,[this,dep,arr,a](void*) {
                    if (!doors_.release(dep,arr,a)) badRelease=true;
                    ++releases;
                })};
        };
    }
    void push(t::ActorJobQueue& q,m::StockNeighborGoal goal) {
        auto job=mover_.makeApproach(std::move(goal),actor,flagRead(),reserve());
        CHECK(job);
        q.push(std::move(job));
    }
    void tick(t::ActorJobQueue& q) { ++tick_; q.update(*this); }
    void drain(t::ActorJobQueue& q) {
        for (unsigned i=0;q.size() && i<1200;++i) tick(q);
        CHECK(!q.size());
    }

    m::ClassicStockMover& mover_;
    nfh::rebuild::LiveDoors doors_;
    std::map<std::string,t::EntityId> ids_;
    std::map<t::EntityId,t::Name> names_,clips_;
    std::vector<t::Name> poses;
    std::vector<Point> exits;
    std::vector<unsigned> begin,end;
    std::vector<std::pair<std::string,std::string>> legs;
    std::string unknown,disabled;
    unsigned tick_=0,releases=0;
    bool badRelease=false;
};

static void sofa(const nfh::bnd::Archive& archive) {
    auto stock=m::ClassicStockMover::bind(archive,"level_sofa");
    CHECK(stock && stock->snapshot().room=="lir" && stock->snapshot().position==Point{500,420});
    CHECK(stock->snapshot().animation==u"ms2" && stock->snapshot().mode==m::MoveMode::normal);
    CHECK(stock->authoredSpeed("mg3")->speed==8 && stock->authoredSpeed("mr3")->speed==18 &&
          stock->authoredSpeed("mrwc3")->start==12 && stock->authoredSpeed("mrwc2")->speed==9 &&
          !stock->authoredSpeed("sn0"));
    CHECK(!stock->authoredLeg("anc","fro") && !stock->authoredLeg("fro","anc"));
    const auto seat=stock->authoredContact("lir/sofa"), beer=stock->authoredContact("kit/beer");
    const auto toilet=stock->authoredContact("toi/toilet");
    CHECK(seat && seat->anchor==Point{0,0} && seat->contact==Point{335,410});
    CHECK(beer && beer->contact==Point{550,395} && toilet && toilet->contact==Point{505,397});
    const auto broken=m::ClassicStockTarget{"lir/sofa_broken","lir",{0,0}};
    const auto base=m::ClassicStockTarget{"lir/sofa","lir",{0,0}};
    CHECK(!stock->authoredContact(broken.name) && stock->liveContact(broken)->contact==Point{335,420});
    CHECK(!stock->liveContact({broken.name,"kit",{0,0}}));
    CHECK(!stock->canEnter(*seat,broken));

    const auto layout=cfg::parseLayout(read(archive,"level_sofa/level.xml"));
    Host host(*stock,layout);
    t::ActorJobQueue q;
    host.push(q,{seat->room,seat->contact});
    CHECK(!stock->setNativeMotionMode(3) && !stock->applyLeave(broken));
    host.tick(q);
    CHECK(stock->snapshot().position==Point{492,420} && host.poses.back()==u"mg3");
    host.drain(q);
    CHECK(stock->canEnter(*seat,base) && stock->canEnter(*seat,broken));
    CHECK(!stock->canEnter(*seat,{"toi/toilet","toi",{0,0}}));
    auto forged=*seat;
    forged.anchor.x+=1;
    CHECK(!stock->canEnter(forged,broken));
    CHECK(stock->snapshot().position==Point{335,410}); // successful entry check never writes XY
    const auto goX=stock->goToObjectX({"lir/twistedantenna","lir",{60,0}});
    CHECK(goX && goX->contact==Point{260,410});
    CHECK(!stock->goToObjectX({"kit/microwavedirty","kit",{0,0}}));
    const auto beforeLeave=stock->snapshot().animation;
    CHECK(!stock->applyLeave({"lir/sofa_broken","kit",{0,0}}));
    CHECK(!stock->applyLeave({"lir/tv","lir",{0,0}}));
    CHECK(!stock->applyLeave(base,broken));
    CHECK(stock->applyLeave(broken,base) && stock->snapshot().position==Point{335,410});
    CHECK(stock->applyLeave(broken) && stock->snapshot().position==Point{335,420});
    CHECK(stock->snapshot().animation==beforeLeave && stock->snapshot().room=="lir");

    CHECK(stock->setNativeMotionMode(3) && !stock->setNativeMotionMode(1));
    host.push(q,{seat->room,seat->contact});
    host.tick(q);
    CHECK(stock->snapshot().mode==m::MoveMode::mrwc && stock->snapshot().position==Point{335,411});
    CHECK(host.poses.back()==u"mrwc0");
    host.drain(q);
    CHECK(stock->setNativeMotionMode(2) && stock->snapshot().mode==m::MoveMode::mr);
    host.push(q,{"lir",Point{335,420}});
    host.tick(q);
    CHECK(stock->snapshot().position==Point{335,419} && host.poses.back()==u"mr2");
    host.drain(q);
    CHECK(stock->setNativeMotionMode(0));

    // Busy is not graph inactivity: native-reachable route waits at its
    // ordinary authored approach until the host's reservation is released.
    CHECK(host.doors_.reserve("lir/kit","kit/lir",99));
    host.push(q,{beer->room,beer->contact});
    for (unsigned i=0;i<100 && stock->snapshot().phase!=m::StockNeighborPhase::waiting_for_door;++i)
        host.tick(q);
    CHECK(stock->snapshot().phase==m::StockNeighborPhase::waiting_for_door);
    CHECK(!stock->interruptLocalWalk(q.head()));
    CHECK(stock->snapshot().room=="lir" && stock->snapshot().position==Point{763,420} && host.legs.empty());
    CHECK(stock->snapshot().animation==u"ms3");
    CHECK(host.doors_.release("lir/kit","kit/lir",99));
    const auto pendingDoor=q.head();
    host.tick(q);
    CHECK(stock->snapshot().phase==m::StockNeighborPhase::roomless && !stock->snapshot().room);
    CHECK(!stock->interruptLocalWalk(pendingDoor) && !stock->interruptLocalWalk(q.head()));
    CHECK(stock->snapshot().position==Point{279,420} && stock->snapshot().animation==u"inv");
    CHECK(host.doors_.busy("lir/kit") && host.doors_.busy("kit/lir"));
    CHECK(!stock->setNativeMotionMode(0) && !stock->applyLeave(broken));
    host.drain(q);
    CHECK(!host.doors_.busy("lir/kit") && !host.doors_.busy("kit/lir"));
    CHECK(stock->snapshot().room=="kit" && stock->snapshot().position==beer->contact);
    CHECK(host.end.size()==1 && host.end[0]-host.begin[0]==20);

    host.push(q,{"lir",{}});
    host.drain(q);
    CHECK(stock->snapshot().room=="lir" && stock->snapshot().position==Point{763,420});

    CHECK(stock->setNativeMotionMode(3));
    host.push(q,{toilet->room,toilet->contact});
    host.drain(q);
    CHECK(stock->snapshot().room=="toi" && stock->snapshot().position==toilet->contact);
    CHECK(host.legs.size()==4 && host.legs[2].first=="lir/anc" && host.legs[3].first=="anc/toi");
    CHECK(host.exits==std::vector<Point>({{279,420},{763,420},{150,370},{551,420}}));
    CHECK(host.releases==4 && !host.badRelease);
    const auto stuffed=m::ClassicStockTarget{"toi/toiletstuffed","toi",{0,0}};
    CHECK(stock->canEnter(*toilet,stuffed) && stock->applyLeave(stuffed));
    CHECK(stock->snapshot().position==Point{505,397} && stock->snapshot().room=="toi");
}

static void mail(const nfh::bnd::Archive& archive) {
    auto stock=m::ClassicStockMover::bind(archive,"level_mail");
    CHECK(stock && stock->snapshot().room=="kit" && stock->snapshot().position==Point{400,420});
    CHECK(stock->snapshot().animation==u"ms2" && !stock->setNativeMotionMode(3));
    CHECK(stock->authoredSpeed("mr3")->speed==18 && !stock->authoredSpeed("mrwc3"));
    const auto mailbox=stock->authoredContact("anc/mailbox");
    CHECK(mailbox && mailbox->anchor==Point{0,0} && mailbox->contact==Point{820,410});
    CHECK(!stock->authoredContact("anc/mailbox_trap") && !stock->authoredContact("lir/sofa"));
    const auto dirty=m::ClassicStockTarget{"anc/mailbox_trap","anc",{0,0}};
    CHECK(stock->liveContact(dirty)->contact==Point{820,410});
    CHECK(stock->liveContact({"kit/groundsoap","kit",{512,400}})->contact==Point{512,406});
    const auto layout=cfg::parseLayout(read(archive,"level_mail/level.xml"));
    Host host(*stock,layout);
    t::ActorJobQueue q;
    {
        // A cookie from a different mover must not cancel our active walk;
        // an old leaf must not cancel or clear its replacement either.
        auto other=m::ClassicStockMover::bind(archive,"level_mail");
        CHECK(other);
        Host otherHost(*other,layout);
        t::ActorJobQueue local;
        const m::StockNeighborGoal goal{"kit",Point{298,395}};
        otherHost.push(local,goal);
        auto walk=local.head();
        CHECK(!other->interruptLocalWalk(walk));
        otherHost.tick(local);
        const auto before=other->snapshot();
        CHECK(before.phase==m::StockNeighborPhase::walking);
        CHECK(!stock->interruptLocalWalk(walk) && !other->interruptLocalWalk({}));
        CHECK(other->interruptLocalWalk(walk) && !other->interruptLocalWalk(walk));
        const auto now=other->snapshot();
        CHECK(now.phase==m::StockNeighborPhase::idle && now.failure==m::StockNeighborFailure::none);
        CHECK(now.position==before.position && now.room==before.room &&
              now.animation==before.animation && !now.target && now.mode==before.mode);
        otherHost.drain(local);
        otherHost.push(local,goal);
        otherHost.tick(local);
        CHECK(!other->interruptLocalWalk(walk));
        walk.reset();
        CHECK(other->snapshot().phase==m::StockNeighborPhase::walking);
        auto done=local.head();
        otherHost.drain(local);
        CHECK(other->snapshot().phase==m::StockNeighborPhase::arrived && !other->interruptLocalWalk(done));
        { t::ActorJobQueue abandoned;otherHost.push(abandoned,{"kit",Point{400,420}});otherHost.tick(abandoned); }
        CHECK(other->snapshot().failure==m::StockNeighborFailure::abandoned);
    }
    host.unknown="kit/anc";
    host.push(q,{mailbox->room,mailbox->contact});
    host.drain(q);
    CHECK(stock->snapshot().failure==m::StockNeighborFailure::unavailable_door &&
          stock->snapshot().position==Point{400,420} && host.legs.empty());
    host.unknown.clear();
    host.disabled="kit/anc";
    host.push(q,{mailbox->room,mailbox->contact});
    host.drain(q);
    CHECK(stock->snapshot().room=="anc" && stock->snapshot().position==mailbox->contact);
    CHECK(host.legs.size()==2 && host.legs[0].first=="kit/lir" && host.legs[1].first=="lir/anc");
    CHECK(host.exits==std::vector<Point>({{763,420},{150,370}}));
    CHECK(stock->canEnter(*mailbox,dirty));
    auto dirtyPoint=stock->liveContact(dirty);
    CHECK(dirtyPoint && stock->canEnter(*dirtyPoint,dirty));
    CHECK(stock->applyLeave(dirty) && stock->snapshot().room=="anc" &&
          stock->snapshot().position==Point{820,410});

    host.disabled.clear();
    host.push(q,{"kit",{}});
    host.drain(q);
    CHECK(stock->snapshot().room=="kit" && stock->snapshot().position==Point{458,367} &&
          stock->snapshot().animation==u"ms3");
    CHECK(host.legs.size()==3 && host.legs[2].first=="anc/kit" && host.exits.back()==Point{458,367});
    CHECK(host.end.back()-host.begin.back()==23);
    CHECK(host.releases==3 && !host.badRelease);
}

int main(int argc,char** argv) {
    try {
        CHECK(argc==2);
        const auto archive=nfh::bnd::Archive::open(argv[1]);
        CHECK(!m::ClassicStockMover::bind(archive,"level_peep"));
        sofa(archive);
        mail(archive);
        std::cout << "Classic stock neighbor: authentic Sofa/Mail modes, markers and entry/exit; "
                     "7 live-gated paired doors, waits, roomless coordinates and reroute\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
