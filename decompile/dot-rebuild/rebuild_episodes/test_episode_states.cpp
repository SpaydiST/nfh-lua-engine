#include "episode_states.hpp"

#include <array>
#include <cassert>
#include <string_view>

using namespace nfh84::episodes;

static void peepNormalAndFartbag() {
    Peep peep;
    PeepFacts facts;
    assert(runOnce(peep).branch == "sofa_entry");
    assert(peep.state == 2 && peep.resume == 0 && peep.sitIndex == 0);

    const auto missing = runOnce(peep);
    assert(missing.status == Status::missingObservation && missing.branch == "fartbagSofa");
    assert(peep.state == 2 && peep.resume == 0 && peep.sitIndex == 0);

    facts.fartbagSofa = false;
    constexpr std::array<std::string_view, 5> actions{
        "sit", "sit_remo", "sit", "sit_remo", "sit"
    };
    for (unsigned i = 0; i < actions.size(); ++i) {
        const auto step = runOnce(peep, facts);
        assert(step.selectedActions[0] == actions[i]);
        assert(!step.nestedReaction);
        assert(peep.sitIndex == i + 1);
        assert(peep.state == (i == 4 ? 3u : 2u));
        assert(peep.resume == (i == 4 ? 2u : 0u));
    }
    restoreForSharedBehavior(peep);
    assert(peep.state == 2 && peep.sitIndex == 5);
    facts.fartbagSofa = true;
    const auto step = runOnce(peep, facts);
    assert(step.branch == "fartbag" && step.selectedActions[0] == "surprise");
    assert(step.nestedReaction && step.nestedReaction->trick == "lir/sofa_fartbag");
    assert(step.nestedReaction->leaveTarget == "lir/sofa_fartbag" && !step.nestedReaction->followupUse);
    assert(peep.state == 1 && peep.resume == 2 && peep.sitIndex == 5);
    runOnce(peep);
    assert(peep.state == 2 && peep.resume == 1 && peep.sitIndex == 0);
}

static void peepBinocularsAndAntenna() {
    Peep peep{3, 2, 5};
    PeepFacts facts;
    assert(runOnce(peep).branch == "approach_binoculars_route");
    assert(runOnce(peep).branch == "gluedBinoculars");
    facts.gluedBinoculars = false;
    assert(runOnce(peep, facts).branch == "normalBinoculars");
    assert(peep.state == 4 && peep.resume == 3);
    facts.normalBinoculars = true;
    assert(runOnce(peep, facts).selectedActions[0] == "peep");
    assert(peep.state == 5 && peep.resume == 4);

    restoreForSharedBehavior(peep);
    facts.normalBinoculars = false;
    assert(runOnce(peep, facts).selectedActions[0] == "peep_no_binoculars");
    restoreForSharedBehavior(peep);
    facts.normalBinoculars.reset();
    facts.gluedBinoculars = true;
    assert(runOnce(peep, facts).selectedActions[0] == "peep_glue");
    assert(runOnce(peep).branch == "return_toward_sofa");

    facts.twistedAntenna = true;
    assert(runOnce(peep, facts).selectedActions[0] == "discover3");
    assert(peep.state == 7 && peep.resume == 6);
    runOnce(peep);
    assert(peep.state == 8 && peep.resume == 7);
    runOnce(peep);
    assert(peep.state == 1 && peep.resume == 8);

    peep.state = 6;
    facts.twistedAntenna = false;
    assert(runOnce(peep, facts).branch == "antenna_normal");
    assert(peep.state == 1 && peep.resume == 6);
    peep.state = 9;
    assert(runOnce(peep).writesContext80ToOne && peep.state == 9 && peep.resume == 6);
    peep.state = 10;
    assert(runOnce(peep).status == Status::outsideModel && peep.state == 10);
}

static void mailPaths() {
    Mail mail;
    MailFacts facts;
    runOnce(mail);
    assert(mail.state == 2 && mail.resume == 0);
    assert(runOnce(mail).status == Status::missingObservation);
    facts.boomCandlebox = false;
    assert(runOnce(mail, facts).branch == "take_candle");
    runOnce(mail);
    assert(runOnce(mail).selectedActions[3] == "take_candle");
    runOnce(mail);
    facts.trappedMailbox = false;
    assert(runOnce(mail, facts).selectedActions[2] == "return_mail");
    assert(mail.state == 1 && mail.resume == 6);

    runOnce(mail);
    facts.boomCandlebox = true;
    assert(runOnce(mail, facts).branch == "take_boom_candle" && mail.takesBoomCandle);
    runOnce(mail);
    assert(runOnce(mail).selectedActions[2] == "celebrate_boom");
    assert(!mail.takesBoomCandle && mail.didBoomCelebration);
    restoreForSharedBehavior(mail);
    assert(mail.state == 4 && mail.didBoomCelebration);
    assert(runOnce(mail).selectedActions[0] == "put_candle_dead");
    runOnce(mail);
    assert(runOnce(mail).branch == "trappedMailbox");
    facts.trappedMailbox = true;
    assert(runOnce(mail, facts).branch == "trapped_mailbox");
    assert(mail.state == 7 && mail.resume == 6);
    assert(runOnce(mail).actorField38 == 2);
    const auto aid = runOnce(mail);
    assert(aid.actorField38 == 0 && aid.selectedActions[1] == "put_plaster");
    assert(mail.state == 1 && mail.resume == 8);
    mail.state = 9;
    assert(runOnce(mail).writesContext80ToOne && mail.state == 9);
}

static void sofaPaths() {
    Sofa sofa;
    SofaFacts facts;
    assert(runOnce(sofa).status == Status::missingObservation);
    facts.brokenSofa = false;
    runOnce(sofa, facts);
    assert(sofa.state == 1 && sofa.resume == 0 && sofa.intactVisits == 1);
    constexpr std::array<std::string_view, 5> actions{"sit_beer", "sit_remo", "sit", "sit", "sit_beer"};
    for (const auto action : actions) assert(runOnce(sofa).selectedActions[0] == action);
    assert(sofa.state == 2 && sofa.resume == 1);
    runOnce(sofa);
    facts.laxativeBeer = true;
    assert(runOnce(sofa, facts).branch == "take_laxative_beer");
    runOnce(sofa);
    assert(sofa.state == 5 && sofa.resume == 4);

    facts.twistedAntenna = false;
    assert(runOnce(sofa, facts).branch == "sofa_entry");
    assert(sofa.resume == 5 && sofa.state == 1 && sofa.intactVisits == 2 && sofa.sitIndex == 0);
    assert(runOnce(sofa).selectedActions[0] == "sit_beer");
    assert(sofa.state == 7 && sofa.resume == 1 && sofa.sitIndex == 0);
    const auto reaction = runOnce(sofa);
    assert(reaction.selectedActions[0] == "surprise" && reaction.selectedActions[1].empty());
    assert(reaction.nestedReaction && reaction.nestedReaction->trick == "kit/laxativebeer");
    assert(reaction.nestedReaction->leaveTarget == "lir/sofa");
    assert(reaction.nestedReaction->followupUse && reaction.nestedReaction->followupUse->target == "neighbor");
    assert(reaction.nestedReaction->followupUse->action == "spit");
    assert(sofa.state == 10 && sofa.resume == 7);
    assert(runOnce(sofa).actorField38 == 3);
    assert(runOnce(sofa).status == Status::missingObservation && sofa.state == 11);
    facts.hasToiletPaper = false;
    const auto toilet = runOnce(sofa, facts);
    assert(toilet.selectedActions[0] == "shit_without_paper" && toilet.actorField38 == 0);
    assert(sofa.state == 12 && sofa.resume == 12);
    restoreForSharedBehavior(sofa);
    assert(sofa.state == 12);
    facts.stuffedToilet = true;
    assert(runOnce(sofa, facts).branch == "toilet_stuffed" && sofa.resume == 12);
    assert(runOnce(sofa).branch == "stuffed_toilet_47d9e0" && sofa.state == 2 && sofa.resume == 13);

    sofa.state = 11;
    facts.hasToiletPaper = true;
    assert(runOnce(sofa, facts).selectedActions[1] == "grabpaper");
    facts.stuffedToilet = false;
    assert(runOnce(sofa, facts).branch == "toilet_normal" && sofa.state == 2);

    sofa.state = 5;
    facts.twistedAntenna = true;
    facts.brokenSofa.reset();
    assert(runOnce(sofa, facts).selectedActions[0] == "discover3");
    runOnce(sofa);
    runOnce(sofa);
    assert(sofa.state == 6 && sofa.resume == 9);
    facts.brokenSofa = true;
    runOnce(sofa, facts);
    assert(sofa.state == 14 && sofa.resume == 6 && sofa.intactVisits == 2);
    runOnce(sofa);
    assert(sofa.state == 6 && sofa.resume == 14);
    sofa.state = 15;
    assert(runOnce(sofa).status == Status::outsideModel && sofa.state == 15);
    sofa.state = 16;
    assert(runOnce(sofa).writesContext80ToOne && sofa.state == 16);
}

int main() {
    peepNormalAndFartbag();
    peepBinocularsAndAntenna();
    mailPaths();
    sofaPaths();
}
