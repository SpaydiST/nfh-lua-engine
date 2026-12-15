#include "episode_states.hpp"

namespace nfh84::episodes {
namespace {
using U32 = std::uint32_t;
using Actions = std::array<std::string_view, 4>;

constexpr Tick report(std::string_view branch, Actions actions = {}) noexcept {
    return {Status::modeled, branch, actions};
}
constexpr Tick need(std::string_view fact) noexcept {
    return {Status::missingObservation, fact};
}
constexpr Tick outside() noexcept {
    return {Status::outsideModel, {}};
}
template <typename Episode>
constexpr void jump(Episode& episode, U32 next) noexcept {
    episode.resume = episode.state;
    episode.state = next;
}
// The original increments a DWORD and compares the resulting bits as signed.
constexpr bool signedBelowFive(U32 bits) noexcept {
    return bits < 5u || (bits & 0x80000000u) != 0u;
}
} // namespace

// Level_Peep.cpp:51–62 and 110–349 (0x4707e0, 0x470860).
Tick runOnce(Peep& s, const PeepFacts& f) noexcept {
    switch (s.state) {
    case 0:
    case 1:
        s.sitIndex = 0;
        jump(s, 2);
        return report("sofa_entry");
    case 2: {
        if (!f.fartbagSofa) return need("fartbagSofa");
        if (*f.fartbagSofa) {
            jump(s, 1);
            auto out = report("fartbag", {"surprise"});
            // 0x470a48 constructs LeaveJob; 0x470a7f forwards it as the reaction child.
            out.nestedReaction = NestedReaction{"lir/sofa_fartbag", "lir/sofa_fartbag"};
            return out;
        }
        const auto oldIndex = s.sitIndex++;
        if (!signedBelowFive(s.sitIndex)) jump(s, 3);
        return report("sofa_sit", {oldIndex == 1 || oldIndex == 3 ? "sit_remo" : "sit"});
    }
    case 3:
        // Both object-existence branches queue the same 0x44ac80 helper
        // and choose state 4. We model neither object lookup nor that job.
        jump(s, 4);
        return report("approach_binoculars_route");
    case 4:
        if (!f.gluedBinoculars) return need("gluedBinoculars");
        if (*f.gluedBinoculars) {
            jump(s, 5);
            return report("glued_binoculars", {"peep_glue"});
        }
        if (!f.normalBinoculars) return need("normalBinoculars");
        jump(s, 5);
        return *f.normalBinoculars ? report("normal_binoculars", {"peep"})
                                   : report("window", {"peep_no_binoculars"});
    case 5:
        jump(s, 6);
        return report("return_toward_sofa");
    case 6:
        if (!f.twistedAntenna) return need("twistedAntenna");
        if (*f.twistedAntenna) {
            jump(s, 7);
            return report("twisted_antenna", {"discover3"});
        }
        jump(s, 1);
        return report("antenna_normal");
    case 7:
        jump(s, 8);
        return report("shout_route");
    case 8:
        jump(s, 1);
        return report("after_shout_47dc70");
    case 9: {
        auto out = report("context_flag");
        out.writesContext80ToOne = true;
        return out;
    }
    default:
        return outside();
    }
}

// Level_Mail.cpp:95–314 (0x45e770).
Tick runOnce(Mail& s, const MailFacts& f) noexcept {
    switch (s.state) {
    case 0:
    case 1:
        jump(s, 2);
        return report("candle_route");
    case 2:
        if (!f.boomCandlebox) return need("boomCandlebox");
        s.takesBoomCandle = *f.boomCandlebox;
        jump(s, 3);
        return report(s.takesBoomCandle ? "take_boom_candle" : "take_candle", {"take"});
    case 3:
        jump(s, 4);
        return report("cake_route");
    case 4:
        jump(s, 5);
        if (s.didBoomCelebration)
            return report("cake_after_boom", {"put_candle_dead", "light_candle_dead", "celebrate", "take_candle_dead"});
        if (s.takesBoomCandle) {
            s.takesBoomCandle = false;
            s.didBoomCelebration = true;
            return report("cake_boom", {"put_tnt", "light_tnt", "celebrate_boom"});
        }
        return report("cake_normal", {"put_candle", "light_candle", "celebrate", "take_candle"});
    case 5:
        jump(s, 6);
        return report("mail_route");
    case 6:
        if (!f.trappedMailbox) return need("trappedMailbox");
        if (*f.trappedMailbox) {
            jump(s, 7);
            return report("trapped_mailbox", {"search_mailbox"});
        }
        jump(s, 1);
        return report("normal_mailbox", {"search_mailbox", "read_mail", "return_mail"});
    case 7: {
        jump(s, 8);
        auto out = report("first_aid_route");
        out.actorField38 = 2;
        return out;
    }
    case 8: {
        jump(s, 1);
        auto out = report("first_aid_use", {"take3", "put_plaster"});
        out.actorField38 = 0;
        return out;
    }
    case 9: {
        auto out = report("context_flag");
        out.writesContext80ToOne = true;
        return out;
    }
    default:
        return outside();
    }
}

// Level_Sofa.cpp:111–163 and 224–477 (0x46f4c0, 0x46f650).
Tick runOnce(Sofa& s, const SofaFacts& f) noexcept {
    switch (s.state) {
    case 5:
        if (!f.twistedAntenna) return need("twistedAntenna");
        if (*f.twistedAntenna) {
            jump(s, 8);
            return report("twisted_antenna", {"discover3"});
        }
        // goto shared case 0 body, without changing the state value first.
        [[fallthrough]];
    case 0:
    case 6:
        if (!f.brokenSofa) return need("brokenSofa");
        if (*f.brokenSofa) {
            jump(s, 14);
            return report("detect_broken_sofa");
        }
        s.sitIndex = 0;
        ++s.intactVisits;
        jump(s, 1);
        return report("sofa_entry");
    case 1: {
        const auto i = s.sitIndex;
        const auto action = i == 0 || i == 4 ? "sit_beer" : i == 1 ? "sit_remo" : "sit";
        if (s.tookLaxativeBeer && i == 0) jump(s, 7);
        else if (!signedBelowFive(++s.sitIndex)) jump(s, 2);
        return report("sofa_sit", {action});
    }
    case 2:
        jump(s, 3);
        return report("beer_route");
    case 3:
        if (!f.laxativeBeer) return need("laxativeBeer");
        s.tookLaxativeBeer = *f.laxativeBeer;
        jump(s, 4);
        return report(s.tookLaxativeBeer ? "take_laxative_beer" : "take_beer", {"take"});
    case 4:
        jump(s, 5);
        return report("return_toward_sofa");
    case 7: {
        jump(s, 10);
        auto out = report("laxative_reaction", {"surprise"});
        // 0x46fda3 passes the leave/spit sequence to the reaction factory.
        // 0x46fdbf appends the reaction (not the sequence directly) to the parent.
        out.nestedReaction = NestedReaction{"kit/laxativebeer", "lir/sofa", UseAction{"neighbor", "spit"}};
        return out;
    }
    case 8:
        jump(s, 9);
        return report("shout_route");
    case 9:
        jump(s, 6);
        return report("after_shout_47dc70");
    case 10: {
        jump(s, 11);
        auto out = report("toilet_route");
        out.actorField38 = 3;
        return out;
    }
    case 11: {
        if (!f.hasToiletPaper) return need("hasToiletPaper");
        s.state = s.resume = 12; // Explicit (12,12) setter, not (12,11).
        auto out = *f.hasToiletPaper
            ? report("toilet_with_paper", {"shit_with_paper", "grabpaper"})
            : report("toilet_without_paper", {"shit_without_paper"});
        out.actorField38 = 0;
        return out;
    }
    case 12:
        if (!f.stuffedToilet) return need("stuffedToilet");
        jump(s, *f.stuffedToilet ? 13 : 2);
        return report(*f.stuffedToilet ? "toilet_stuffed" : "toilet_normal");
    case 13:
        jump(s, 2);
        return report("stuffed_toilet_47d9e0");
    case 14:
        jump(s, 6);
        return report("broken_sofa_reaction");
    case 15:
        // No case: the default cleanup branch has no modeled effect.
        return outside();
    case 16: {
        auto out = report("context_flag");
        out.writesContext80ToOne = true;
        return out;
    }
    default:
        return outside();
    }
}

} // namespace nfh84::episodes
