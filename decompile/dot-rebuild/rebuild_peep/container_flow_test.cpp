#include "container_flow.hpp"

#include <cassert>

using namespace nfh84::peep;
using namespace nfh84::peep::ark;
namespace {
constexpr Access canUse{true, true, true, true};
constexpr Contents initial{{1, 1, 1}}, none{};
constexpr std::array<std::string_view, 3> names{"egg", "fartbag", "superglue"};

void testAccess() {
    Flow disabled;
    assert(disabled.requestUse(canUse).status == ark::Status::unsupported);
    Flow f(RecipeSet::providedArchive);
    assert(f.requestUse({}).status == ark::Status::waiting && f.phase() == Phase::idle);
    assert(f.requestUse({false, true, true, true}).status == ark::Status::rejected);
    assert(f.requestUse({true, false, true, true}).status == ark::Status::rejected);
    assert(f.requestUse({true, true, false, std::nullopt}).status == ark::Status::deferred);
    assert(f.requestUse({true, true, true, false}).status == ark::Status::deferred);
    const auto request = f.requestUse(canUse);
    assert(request.count == 1 && request.events[0].kind == ark::Kind::approach);
    assert(request.events[0].target == "anc/ark" && request.events[0].actor == "woody");
    assert(f.requestUse(canUse).status == ark::Status::rejected);
    assert(f.advance(Signal::openFinished, initial).status == ark::Status::rejected);
    const auto cancellation = f.advance(Signal::cancel);
    assert(cancellation.count == 0 && cancellation.phase == Phase::idle);
}

void testOpenTakeAndInventory() {
    Flow f(RecipeSet::providedArchive);
    f.requestUse(canUse);
    const auto open = f.advance(Signal::approachFinished);
    assert(open.count == 1 && open.events[0].actionOrItem == "open");
    assert(open.events[0].target == "anc/ark" && open.events[0].actor == "woody");
    assert(f.advance(Signal::openFinished).status == ark::Status::waiting);
    assert(f.advance(Signal::openFinished, Contents{{1, 1, 1}, true}).status == ark::Status::unsupported);
    const auto take = f.advance(Signal::openFinished, initial);
    assert(take.events[0].actionOrItem == "take" && take.count == 1);
    assert(f.advance(Signal::takeFinished).status == ark::Status::waiting);
    const auto at = f.advance(Signal::takeFinished, initial);
    assert(at.phase == Phase::finalizing && at.count == 6);
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto a = at.events[2 * i], b = at.events[2 * i + 1];
        assert(a.kind == ark::Kind::inventoryDelta && b.kind == ark::Kind::inventoryDelta);
        assert(a.target == "woody" && b.target == "anc/ark");
        assert(a.actionOrItem == names[i] && b.actionOrItem == names[i] && a.amount == 1 && b.amount == -1);
    }
    assert(f.advance(Signal::takeFinished, initial).status == ark::Status::rejected);
    const auto end = f.advance(Signal::parentFinishes, none);
    assert(end.status == ark::Status::completed && end.phase == Phase::idle && end.count == 1);
    assert(end.events[0].kind == ark::Kind::animation && end.events[0].actionOrItem == "empty");
}

void testEmptyAndChangedContents() {
    Flow f(RecipeSet::providedArchive);
    f.requestUse(canUse);
    f.advance(Signal::approachFinished);
    const auto surprise = f.advance(Signal::openFinished, none);
    assert(surprise.phase == Phase::surprised && surprise.events[0].actionOrItem == "surprise");
    assert(surprise.events[0].target == "woody");
    assert(f.advance(Signal::takeFinished, none).status == ark::Status::rejected);
    assert(f.advance(Signal::surpriseFinished).count == 0);
    assert(f.advance(Signal::parentFinishes, none).events[0].actionOrItem == "empty");
    f.requestUse(canUse);
    f.advance(Signal::approachFinished);
    f.advance(Signal::openFinished, initial);
    const auto take = f.advance(Signal::takeFinished, Contents{{0, 0, 3}});
    assert(take.count == 2 && take.events[0].actionOrItem == "superglue" && take.events[0].amount == 1);
    assert(f.advance(Signal::parentFinishes, Contents{{0, 0, 2}}).events[0].actionOrItem == "ms");
    f.requestUse(canUse);
    f.advance(Signal::approachFinished);
    f.advance(Signal::openFinished, initial);
    assert(f.advance(Signal::takeFinished, none).count == 0);
}

struct Ledger {
    Contents arkContents = initial; // Raw archive contents; Woody starts without these items.
    Contents held{};

    void apply(const ark::Result& batch) {
        for (const auto& event : batch) {
            if (event.kind != ark::Kind::inventoryDelta) continue;
            auto& destination = event.target == "woody" ? held : arkContents;
            assert((event.target == "woody" && event.amount == 1) ||
                   (event.target == "anc/ark" && event.amount == -1));
            destination.amounts[index(event.actionOrItem)] += event.amount;
            assert(destination.amounts[index(event.actionOrItem)] >= 0);
        }
    }

    void apply(const nfh84::peep::Result& batch) {
        for (const auto& event : batch) {
            if (event.kind != nfh84::peep::Kind::inventoryDelta) continue;
            assert(event.action == "woody" && event.value == "-1");
            auto& amount = held.amounts[index(event.target)];
            assert(amount > 0);
            --amount;
        }
    }

    void observeHeldItems(Adapter& episode) const {
        for (const auto item : {"fartbag", "superglue"})
            assert(episode.handle({item, held.amounts[index(item)] > 0 ? "present" : "absent"}).status ==
                   nfh84::peep::Status::observed);
    }

private:
    static std::size_t index(std::string_view item) {
        std::size_t i = 0;
        while (i < names.size() && names[i] != item) ++i;
        assert(i < names.size());
        return i;
    }
};

void testContainerEarnsAndDoesNotRefillInventory() {
    using EpisodeStatus = nfh84::peep::Status;
    Adapter episode({4, 3, 5}, RecipeSet::providedArchive);
    episode.handle({"kit/binoculars", "present"});
    episode.handle({"kit/binoculars_glue", "absent"});
    episode.handle({"lir/sofa", "variant", "lir/sofa"});
    constexpr InputEvent bins{"kit/binoculars", "combine", "superglue"};
    constexpr InputEvent sofa{"lir/sofa", "combine", "fartbag"};
    Ledger ledger;
    ledger.observeHeldItems(episode);
    assert(episode.handle(bins).status == EpisodeStatus::rejected);
    assert(episode.handle(sofa).status == EpisodeStatus::rejected);

    Flow ark(RecipeSet::providedArchive);
    // A real click can await route/re-try, never granting items at ingress.
    assert(ark.requestUse({true, true, true, false}).status == ark::Status::deferred);
    const auto begin = [&] {
        const auto ingress = ark.requestUse(canUse);
        assert(ingress.count == 1 && ingress.events[0].kind == ark::Kind::approach);
        const auto open = ark.advance(Signal::approachFinished);
        assert(open.count == 1 && open.events[0].kind == ark::Kind::use && open.events[0].actionOrItem == "open");
        assert(ark.requestUse(canUse).status == ark::Status::rejected);
    };
    const auto finish = [&] {
        const auto end = ark.advance(Signal::parentFinishes, ledger.arkContents);
        assert(end.status == ark::Status::completed && end.count == 1);
        assert(end.events[0].kind == ark::Kind::animation && end.events[0].actionOrItem == "empty");
    };
    begin();
    const auto take = ark.advance(Signal::openFinished, ledger.arkContents);
    assert(take.count == 1 && take.events[0].kind == ark::Kind::use && take.events[0].actionOrItem == "take");
    const auto transfer = ark.advance(Signal::takeFinished, ledger.arkContents);
    assert(transfer.count == 6);
    // The projected output alone is not stock in Woody's inventory.
    assert(episode.handle(bins).status == EpisodeStatus::rejected);
    assert(ledger.held.amounts == none.amounts && ledger.arkContents.amounts == initial.amounts);
    ledger.apply(transfer);
    ledger.observeHeldItems(episode);
    assert(ledger.held.amounts == initial.amounts && ledger.arkContents.amounts == none.amounts);
    finish();

    assert(episode.handle(bins).status == EpisodeStatus::interaction);
    assert(episode.handle({bins.target, "approach-ready", bins.value}).events[0].action == "superglue");
    ledger.apply(episode.handle({bins.target, "action-finished", bins.value}));
    ledger.observeHeldItems(episode);
    assert((ledger.held.amounts == Contents{{1, 1, 0}}.amounts));
    assert(episode.handle({"script", "step"}).events[2].action == "peep_glue");

    // Reopen the very same world object from the now-empty live ledger.
    // No resetting Contents per interaction and no reseeding the spent glue.
    begin();
    const auto surprise = ark.advance(Signal::openFinished, ledger.arkContents);
    assert(surprise.count == 1 && surprise.events[0].kind == ark::Kind::use);
    assert(surprise.events[0].target == "woody" && surprise.events[0].actionOrItem == "surprise");
    assert(ark.advance(Signal::takeFinished, ledger.arkContents).status == ark::Status::rejected);
    const auto surprised = ark.advance(Signal::surpriseFinished);
    assert(surprised.status == ark::Status::advanced && surprised.count == 0);
    finish();
    ledger.observeHeldItems(episode);
    assert((ledger.held.amounts == Contents{{1, 1, 0}}.amounts));
    assert(ledger.arkContents.amounts == none.amounts);

    assert(episode.handle(sofa).status == EpisodeStatus::interaction);
    assert(episode.handle({sofa.target, "approach-ready", sofa.value}).events[0].action == "fartbag");
    ledger.apply(episode.handle({sofa.target, "action-finished", sofa.value}));
    ledger.observeHeldItems(episode);
    assert((ledger.held.amounts == Contents{{1, 0, 0}}.amounts));
}
} // namespace

int main() {
    testAccess();
    testOpenTakeAndInventory();
    testEmptyAndChangedContents();
    testContainerEarnsAndDoesNotRefillInventory();
}
