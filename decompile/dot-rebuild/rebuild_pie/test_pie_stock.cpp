#include "pie_stock.hpp"

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <stdexcept>

namespace {
using namespace nfh84::classic_container;
namespace fs = std::filesystem;
using nfh84::pie::PieStock;
using sv = std::string_view;

#define CHECK(x) do { if (!(x)) throw std::runtime_error(std::string("Pie stock: ") + #x); } while (false)

// Exercise the actual nested timing jobs, not an inventory-only shortcut.
struct Timing final : jt::TimingHost {
    jt::Name target, pose = u"ms2", objectPose = u"ms";
    int started = 0, ended = 0;
    jt::Name name(jt::EntityId id) const override { return id == 1 ? jt::Name{u"woody"} : target; }
    jt::Name animation(jt::EntityId id) const override { return id == 1 ? pose : objectPose; }
    void set_animation(jt::EntityId id, const jt::Name& a) override { (id == 1 ? pose : objectPose) = a; }
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<jt::EntityId> find_object(const jt::Name&) const override { return {}; }
    jt::Point progress_anchor(jt::EntityId) const override { return {}; }
    void emit_progress(const jt::ProgressUpdate&) override { CHECK(false); }
    void insert_sorted(const jt::Name&, std::int32_t, std::uint32_t) override { CHECK(false); }
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&, const jt::Name&, const jt::Name&) override { CHECK(false); }
    void on_use_begin_phase(jt::EntityId actor) override { CHECK(actor == 1); ++started; }
    void on_use_end_phase(jt::EntityId actor) override { CHECK(actor == 1); ++ended; }
};

void take(const Binding& b, const std::shared_ptr<Ledger>& ledger, bool empty) {
    const auto& c = b.contact();
    Observation live{{1, 21}, {2, 34}, "woody", c.object, c.room, c.room, {c.contact.x, c.contact.y}, 0x30u};
    Timing timing;
    timing.target = std::u16string(c.object.begin(), c.object.end());
    jt::ActorJobQueue queue;
    std::vector<Notice> notices;
    auto job = UseJob::make(b, ledger, [&] { return live; }, [&](const Notice& n) { notices.push_back(n); });
    CHECK(job);
    queue.push(job);
    for (int tick = 0; tick < 50 && queue.size(); ++tick) queue.update(timing);
    CHECK(!queue.size() && job->phase() == Phase::completed && timing.started == 2 && timing.ended == 2);
    CHECK(timing.objectPose == jt::Name{u"empty"});
    CHECK(notices.size() == (empty ? 3u : 4u) && notices.front().kind == NoticeKind::opened &&
          notices.back().kind == NoticeKind::finalized);
    CHECK(notices[1].kind == (empty ? NoticeKind::surpriseStarted : NoticeKind::takeStarted));
    if (!empty) CHECK(notices[2].kind == NoticeKind::transfer && notices[2].delta == b.initialStock());
    CHECK(!ledger->seed(b));
}

void verify(const nfh::bnd::Archive& archive) {
    const auto pie = PieStock::bind(archive);
    CHECK(pie && pie->containers().size() == 5 && pie->recipes().size() == 8);
    auto stock = std::make_shared<Ledger>(Episode::pie);
    Ledger other(Episode::mail);
    for (const auto& b : pie->containers()) {
        CHECK(b.episode() == Episode::pie && !other.seed(b) && stock->seed(b));
        CHECK(b.quietActions()[0].duration == 0 && b.quietActions()[2].duration == 13);
        CHECK(b.quietActions()[1].duration == (b.source() == Source::firstAid ? 14 : 18));
    }
    const std::pair<Source, Item> pairs[] = {
        {Source::ark, Item::marker}, {Source::ark, Item::superglue},
        {Source::firstAid, Item::hairrestorer}, {Source::firstAid, Item::shavingfoam},
        {Source::fridge, Item::egg}, {Source::paperBracket, Item::toiletpaper}, {Source::soapBracket, Item::soap}
    };
    for (const auto& b : pie->containers()) {
        for (std::size_t k = 0; k < b.initialStock().size(); ++k) {
            const auto key = static_cast<Item>(k);
            const auto expected = std::count(std::begin(pairs), std::end(pairs), std::make_pair(b.source(), key));
            CHECK(item(name(key)) == key && stock->stock(b.source(), key) == expected);
        }
        take(b, stock, false);
        take(b, stock, true);
    }
    for (const auto& p : pairs) CHECK(stock->stock(p.first, p.second) == 0 && stock->held(p.second) == 1);
    for (auto k : { Item::saw, Item::boom, Item::laxative, Item::mousetrap }) CHECK(stock->held(k) == 0);
    const auto check = [&](sv source, sv item, sv result, int quota, std::optional<int> delay) {
        const auto* rule = pie->recipe(source, item);
        CHECK(rule && rule->product == result && rule->removeIngredient && rule->quota == quota &&
              rule->logicDelay == delay && rule->removeSource == (item != "soap"));
    };
    check("kit/whippedcream", "shavingfoam", "kit/foamcream", 15, 11);
    check("toi/grease", "hairrestorer", "toi/grease_exchanged", 15, 11);
    check("toi/aftershave", "superglue", "toi/aftershave_glue", 20, 11);
    check("kit/microwave", "egg", "kit/microwavedirty", 8, 24);
    check("anc/mum", "marker", "anc/mum_smeared", 8, 23);
    check("toi/toilet", "toiletpaper", "toi/toiletstuffed", 8, 23);
    check("kit", "soap", "kit/groundsoap", 8, {});
    check("toi", "soap", "toi/groundsoap", 8, {});
    CHECK(!pie->recipe("toi/grease", "superglue") && !pie->recipe("kit/applepie", "shavingfoam"));
    CHECK(!pie->recipe("kit/candlebox", "boom") && !pie->recipe("anc/mailbox", "mousetrap"));
    CHECK(!pie->recipe("toi/soapbracket", "soap") && !pie->recipe("toi/groundsoap", "soap"));
    CHECK(!pie->wrongSoap("kit") && !pie->wrongSoap("toi") && !pie->wrongSoap("fro"));
    for (auto room : {"anc", "lir"}) CHECK(pie->wrongSoap(room) && !pie->recipe(room, "soap"));
    int attempted=0;
    CHECK(!stock->spendIf(Item::superglue,[&]{
        ++attempted;
        CHECK(!stock->spend(Item::superglue));
        CHECK(!stock->spendIf(Item::superglue,[&]{++attempted;return true;}));
        return false;
    }));
    CHECK(attempted==1 && stock->held(Item::superglue)==1);
    CHECK(stock->spendIf(Item::superglue,[&]{++attempted;return true;}));
    CHECK(!stock->spendIf(Item::superglue,[&]{++attempted;return true;}));
    CHECK(attempted==2 && !stock->held(Item::superglue));
    CHECK(stock->spend(Item::soap) && !stock->spend(Item::soap));
}
} // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: test_pie_stock DATA_OR_GAMEDATA.BND [invalid-gamedata.bnd ...]\n";
        return 2;
    }
    try {
        fs::path path(argv[1]);
        if (fs::is_directory(path)) path /= "gamedata.bnd";
        verify(nfh::bnd::Archive::open(path));
        for (int i = 2; i < argc; ++i) CHECK(!PieStock::bind(nfh::bnd::Archive::open(argv[i])));
        std::cout << "Pie: 5 stock jobs + 5 empty reopens, 7 distinct units, 8 authored recipes, "
                     "2 non-consuming wrong soap rows; rejected " << argc - 2 << " altered profiles\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
