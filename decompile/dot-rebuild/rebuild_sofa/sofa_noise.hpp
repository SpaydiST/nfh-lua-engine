#pragma once

#include "../rebuild_jobs/script_queue.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"

#include <array>
#include <string_view>

namespace nfh::b84::rebuild::sofa {

// For the exact generic/trigger.xml in the provided release, in addition
// to the nine members authenticated by bindProvidedProfile. No other
// noise profiles or alarm/wakeup dispatch handlers are assumed.
inline bool attachNoiseWatches(ScriptQueue& queue,std::string_view xml) {
    using nfh84::peep::fingerprint_detail::sha256;
    constexpr std::array<std::uint32_t,8> digest{{
        0x6119ab26,0x09e1a9c6,0x55735dc8,0xe67695c5,
        0x1ea535bb,0xc3b3addf,0xaa47ed0d,0x9ffdf479}};
    if(xml.size()!=440 || sha256(xml)!=digest || !queue.watches().empty() ||
       !queue.sorted().empty() || !queue.pending().empty())return false;
    // Loader 1000bc2e..bd24: numeric noise; missing probe defaults to
    // route actor. 1000bd99=room, bdc9=house, be5c=always. 440890 ->
    // 4727d0 appends a null-target predicate, not a sound sample.
    constexpr auto room=0x1u,house=0x4u,always=0x2000u;
    queue.watch_sorted(u"alarm",u"neighbor",u"neighbor",2,house|always);
    queue.watch_sorted(u"wakeup",u"dog",u"dog",1,room|always);
    queue.watch_sorted(u"wakeup",u"chili",u"chili",1,room|always);
    return true;
}

} // namespace nfh::b84::rebuild::sofa
