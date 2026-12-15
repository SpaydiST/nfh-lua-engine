#pragma once

#include "script_queue.hpp"
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_peep/recipe_fingerprint.hpp"

#include <array>
#include <string_view>

namespace nfh::b84::rebuild {

// For the exact generic/trigger.xml in the provided release. Shared across
// the confirmed stock scene adapters; this is registration, not a handler.
inline bool attachGenericNoiseWatches(ScriptQueue& queue,std::string_view xml) {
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
    ScriptQueue checked;
    checked.watch_sorted(u"alarm",u"neighbor",u"neighbor",2,house|always);
    checked.watch_sorted(u"wakeup",u"dog",u"dog",1,room|always);
    checked.watch_sorted(u"wakeup",u"chili",u"chili",1,room|always);
    queue=std::move(checked);
    return true;
}

// The live host registers the implemented predicates the pack actually
// declares. Missing/unknown noise rules are not fabricated.
inline bool attachAuthoredGenericNoiseWatches(ScriptQueue& queue,std::string_view xml) {
    if(!queue.watches().empty() || !queue.sorted().empty() || !queue.pending().empty())return false;
    if(xml.empty())return true; // optional file absent
    using Node=nfh84::assets::AttributeNode;
    const auto get=[](const Node& n,std::string_view key)->std::string_view {
        const auto it=n.attrs.find(key);return it==n.attrs.end()?std::string_view{}:it->second;
    };
    ScriptQueue checked;
    try {
        const auto roots=nfh84::assets::parseAttributeXml(xml);
        if(roots.size()!=1 || roots.front().tag!="triggers")return false;
        for(const auto& actor:roots.front().children)if(actor.tag=="actor"){
            const auto name=get(actor,"name");
            for(const auto& behavior:actor.children)if(behavior.tag=="behavior"){
                const auto message=get(behavior,"name");
                for(const auto& t:behavior.children)if(t.tag=="trigger" && get(t,"type")=="always"){
                    if(t.attrs.size()!=3 || !t.children.empty())continue;
                    if(name=="neighbor" && message=="alarm" && get(t,"position")=="house" && get(t,"noise")=="2")
                        checked.watch_sorted(u"alarm",u"neighbor",u"neighbor",2,0x2004u);
                    if((name=="dog" || name=="chili") && message=="wakeup" &&
                       get(t,"position")=="room" && get(t,"noise")=="1"){
                        auto key=name=="dog"?Name{u"dog"}:Name{u"chili"};
                        checked.watch_sorted(u"wakeup",key,key,1,0x2001u);
                    }
                }
            }
        }
    } catch (const nfh84::assets::Error&) {return false;}
    queue=std::move(checked);
    return true;
}

} // namespace nfh::b84::rebuild
