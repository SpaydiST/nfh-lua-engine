#include "classic_container.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "level_config.hpp"

#include <cassert>
#include <iostream>
#include <vector>

using namespace nfh84::classic_container;
namespace cfg = nfh84::config;
namespace asset = nfh84::assets;

namespace {
std::string xml(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto bytes = archive.read(path);
    return {bytes.begin(), bytes.end()};
}
struct Scope {
    Episode episode;
    cfg::Layout layout;
    asset::ObjectIndex local, generic;
    asset::AnimationIndex localClips, genericClips;
    Scope(const nfh::bnd::Archive& bnd, Episode e, const std::string& stem)
        : episode(e), layout(cfg::parseLayout(xml(bnd, stem + "/level.xml"))),
          local(asset::parseObjectsXml(xml(bnd, stem + "/objects.xml"))),
          generic(asset::parseObjectsXml(xml(bnd, "generic/objects.xml"))),
          localClips(asset::parseAnimsXml(xml(bnd, stem + "/anims.xml"))),
          genericClips(asset::parseAnimsXml(xml(bnd, "generic/anims.xml"))) {
        for (auto& room : layout.rooms) for (auto& placement : room.placements)
            if (!placement.position) placement.position = cfg::initializeRoomPlacement(placement).position;
    }
    motion::AuthoredApproach contact(std::string_view target) const {
        const auto look = motion::resolveAuthoredApproach(layout, local, target, "woody");
        assert(look.approach);
        return *look.approach;
    }
    VerifiedDurations durations(const asset::Object& source) const {
        const auto* woody = generic.object("woody");
        assert(woody);
        const auto values = resolveDurations(source, *woody, genericClips, localClips);
        assert(values);
        return *values;
    }
    Binding bind(std::string_view target, const asset::Object* modified = nullptr) const {
        const auto* o = modified ? modified : local.object(target);
        assert(o && generic.object("woody"));
        const auto times = durations(*o);
        const auto result = Binding::bind(episode, contact(target), *o, *generic.object("woody"), times);
        assert(result);
        assert(times.open == 0 && times.surprise == 13 && times.take == (target == "toi/firstaid" ? 14 : 18));
        return *result;
    }
};
class Timing final : public jt::TimingHost {
public:
    jt::Name targetName, woodyPose{u"ms2"}, objectPose{u"ms"};
    int starts = 0, ends = 0;
    jt::Name name(jt::EntityId id) const override { return id == 1 ? jt::Name{u"woody"} : targetName; }
    jt::Name animation(jt::EntityId id) const override { return id == 1 ? woodyPose : objectPose; }
    void set_animation(jt::EntityId id, const jt::Name& a) override { (id == 1 ? woodyPose : objectPose) = a; }
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<jt::EntityId> find_object(const jt::Name&) const override { return {}; }
    jt::Point progress_anchor(jt::EntityId) const override { return {}; }
    void emit_progress(const jt::ProgressUpdate&) override { assert(false); }
    void insert_sorted(const jt::Name&, std::int32_t, std::uint32_t) override { assert(false); }
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&, const jt::Name&, const jt::Name&) override { assert(false); }
    void on_use_begin_phase(jt::EntityId actor) override { assert(actor == 1); ++starts; }
    void on_use_end_phase(jt::EntityId actor) override { assert(actor == 1); ++ends; }
};
struct Run {
    Binding b;
    std::shared_ptr<Ledger> ledger;
    Observation live;
    std::vector<Notice> notices;
    Timing timing;
    jt::ActorJobQueue queue;
    std::shared_ptr<UseJob> job;
    explicit Run(Binding source, std::shared_ptr<Ledger> prior = {})
        : b(std::move(source)), ledger(prior ? prior : std::make_shared<Ledger>(b.episode())),
          live{{1, 21}, {2, 34}, "woody", b.contact().object, b.contact().room, b.contact().room,
               {b.contact().contact.x, b.contact().contact.y}, 0x30u} {
        timing.targetName = std::u16string(live.targetName.begin(), live.targetName.end());
        if (!prior) assert(ledger->seed(b));
    }
    std::shared_ptr<UseJob> make() {
        return UseJob::make(b, ledger, [&] { return std::optional<Observation>{live}; },
                             [&](const Notice& notice) { notices.push_back(notice); });
    }
    void start() {
        job = make();
        assert(job && job->phase() == Phase::queued);
        queue.push(job);
        queue.update(timing);
        assert(job->phase() == Phase::opening && notices.size() == 1 &&
               notices.back().kind == NoticeKind::opened && timing.starts == 1 && timing.ends == 0);
        queue.update(timing);
        assert(job->phase() == Phase::transferReady && timing.ends == 1 && notices.size() == 1);
    }
    void finish(bool empty = false, bool extraStock = false) {
        queue.update(timing);
        assert(job->phase() == (empty ? Phase::surprised : Phase::taking));
        assert(notices.back().kind == (empty ? NoticeKind::surpriseStarted : NoticeKind::takeStarted));
        Stock before{};
        for (std::size_t k = 0; k < before.size(); ++k) before[k] = ledger->held(static_cast<Item>(k));
        const auto duration = b.quietActions()[empty ? 2 : 1].duration;
        for (int i = 0; i < duration; ++i) {
            queue.update(timing);
            assert(timing.ends == 1);
            for (std::size_t k = 0; k < before.size(); ++k)
                assert(ledger->held(static_cast<Item>(k)) == before[k]);
        }
        queue.update(timing);
        assert(timing.ends == 2);
        if (!empty) {
            assert(job->phase() == Phase::finalizing && notices.back().kind == NoticeKind::transfer);
            for (std::size_t k = 0; k < before.size(); ++k) {
                const auto n = b.initialStock()[k] ? 1 : 0;
                assert(notices.back().delta[k] == n);
                assert(ledger->held(static_cast<Item>(k)) == before[k] + n);
            }
            queue.update(timing);
        } else {
            for (std::size_t k = 0; k < before.size(); ++k)
                assert(ledger->held(static_cast<Item>(k)) == before[k]);
            assert(notices.size() == 3);
        }
        assert(job->phase() == Phase::completed && !queue.size() && notices.back().kind == NoticeKind::finalized);
        assert(timing.objectPose == (extraStock ? jt::Name{u"ms"} : jt::Name{u"empty"}));
        assert(!ledger->seed(b));
    }
};

void archiveTests(const nfh::bnd::Archive& archive) {
    assert(!item("none") && !item("Saw") && item("boom") == Item::boom && name(Item::mousetrap) == "mousetrap");
    const Scope sofa(archive, Episode::sofa, "level_sofa");
    const Scope mail(archive, Episode::mail, "level_mail");
    for (const auto* scope : {&sofa, &mail}) {
        auto stock = std::make_shared<Ledger>(scope->episode);
        const auto list = sources(scope->episode);
        assert(list.count == (scope->episode == Episode::sofa ? 4u : 5u));
        for (const auto& descriptor : list) {
            const auto b = scope->bind(descriptor.target);
            assert(descriptor.source == b.source());
            const auto& c = b.contact();
            assert(c.anchor.x == 0 && c.anchor.y == 0);
            const auto paper = b.source() == Source::paperBracket;
            const auto high = b.source() == Source::firstAid || b.source() == Source::soapBracket;
            assert(c.contact.x == (paper ? 530 : high ? 405 : 640));
            assert(c.contact.y == (paper ? 397 : high ? 420 : 390));
            assert(stock->seed(b) && !stock->seed(b));
            Run run(b, stock);
            const bool isEmpty = b.source() == Source::firstAid && scope->episode == Episode::mail;
            run.start();
            assert(run.timing.woodyPose == jt::Name{
                descriptor.defaultLabel == "examine" ? u"ms2" : high ? u"ms3" : u"ms0"});
            run.finish(isEmpty);
            Run reOpened(b, stock);
            reOpened.start();
            reOpened.finish(true);
        }
        assert(stock->held(Item::egg) == 1 && stock->spend(Item::egg) && !stock->spend(Item::egg));
        if (scope->episode == Episode::sofa) {
            assert(stock->held(Item::saw) == 1 && stock->held(Item::laxative) == 1 &&
                   stock->held(Item::boom) == 0 && stock->held(Item::mousetrap) == 0);
        } else {
            assert(stock->held(Item::boom) == 1 && stock->held(Item::marker) == 1 &&
                   stock->held(Item::mousetrap) == 1 && stock->held(Item::laxative) == 0 &&
                   stock->held(Item::saw) == 0);
        }
        assert(stock->held(Item::toiletpaper) == 1 && stock->spend(Item::toiletpaper) &&
               !stock->spend(Item::toiletpaper));
        assert(stock->held(Item::soap) == (scope->episode == Episode::mail ? 1 : 0));
        if (const auto* ground = scope->local.object("toi/groundsoap")) {
            assert(ground->defaultActions == std::vector<std::string>{"look"});
            auto notContainer = scope->contact("toi/firstaid");
            notContainer.object = "toi/groundsoap";
            assert(!Binding::bind(scope->episode, notContainer, *ground, *scope->generic.object("woody"),
                                  {0, 18, 13}));
        }
    }

    auto d = *sofa.local.object("anc/ark");
    d.contents[0].second = 2; // deliberately synthetic stack, not the real archive count
    const auto stack = sofa.bind("anc/ark", &d);
    Run first(stack);
    first.start();
    assert(!first.ledger->spend(Item::saw));
    first.finish(false, true);
    assert(first.ledger->held(Item::saw) == 1 && first.ledger->stock(Source::ark, Item::saw) == 1);
    Run second(stack, first.ledger);
    second.start();
    second.finish();
    assert(second.ledger->held(Item::saw) == 2 && second.ledger->stock(Source::ark, Item::saw) == 0);

    const auto c = sofa.contact("anc/ark");
    const auto& woody = *sofa.generic.object("woody");
    auto invalid = d;
    invalid.contents.emplace_back("egg", 1);
    assert(!Binding::bind(Episode::sofa, c, invalid, woody, {0, 18, 13}));
    invalid = d;
    invalid.contents.emplace_back("saw", 1);
    assert(!Binding::bind(Episode::sofa, c, invalid, woody, {0, 18, 13}));
    assert(!Binding::bind(Episode::mail, c, d, woody, {0, 18, 13}));
    assert(!Binding::bind(Episode::sofa, c, d, woody, {0, -1, 13}));
    assert(!Binding::bind(Episode::sofa, c, d, woody, {0, 0, 13}));
    Ledger wrongStage(Episode::mail);
    assert(!wrongStage.seed(stack));
    Run stale(sofa.bind("anc/ark"));
    stale.live.actorRoom = "kit";
    assert(!stale.make());
    stale.live.actorRoom = "anc";
    stale.live.targetFlags = 0x20;
    assert(!stale.make());
    stale.live.targetFlags = 0x30;
    stale.start();
    stale.queue.update(stale.timing);
    assert(stale.job->phase() == Phase::taking && stale.ledger->held(Item::saw) == 0);
    ++stale.live.target.incarnation;
    for (int i = 0; i < 22; ++i) stale.queue.update(stale.timing);
    assert(stale.job->phase() == Phase::faulted && stale.ledger->held(Item::saw) == 0 &&
           stale.ledger->stock(Source::ark, Item::saw) == 1);
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: test_classic_container /path/to/Build84-Showcase/gamedata.bnd\n";
        return 2;
    }
    try {
        archiveTests(nfh::bnd::Archive::open(argv[1]));
        std::cout << "Classic container: 9 real Sofa/Mail bindings; open, take, empty, stacked and stale paths OK\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
