#pragma once
#include "../rebuild_assetmap/asset_map.hpp"
#include "../rebuild_loader/level_config.hpp"

#include <algorithm>
#include <array>
#include <set>
#include <string>
#include <string_view>

namespace nfh84::peep {

// These are the six operations implemented by the Peep host. Their bindings
// must agree with the XML; unrelated records need not match a reference pack.
inline std::set<std::string,std::less<>> runtimeRecipes(std::string_view xml) {
    using Node=assets::AttributeNode;
    struct Recipe {std::string_view product,source,item,layer,animation;};
    constexpr std::array<Recipe,6> recipes{{
        {"lir/sofa_fartbag","lir/sofa","fartbag",{},{}},
        {"kit/microwavedirty","kit/microwave","egg",{},{}},
        {"lir/twistedantenna","lir/tv",{},"12",{}},
        {"gey","demon",{},{},{}},
        {"invsg","room2/6cc79edfcdccb61c78965abe7e6f16324ce04eb1",{},"13","msi"},
        {"kit/binoculars_glue","kit/binoculars","superglue",{},{}},
    }};
    try {
        const auto nodes=assets::parseAttributeXml(xml);
        const auto get=[](const Node& n,std::string_view k)->std::string_view {
            const auto v=n.attrs.find(k);return v==n.attrs.end()?std::string_view{}:v->second;
        };
        std::array<unsigned,recipes.size()> present{};
        std::array<bool,recipes.size()> conflicts{};
        for(const auto& n:nodes){
            if(n.tag!="combination")continue;
            for(std::size_t i=0;i<recipes.size();++i){
                const auto& r=recipes[i];
                const auto known=get(n,"name")==r.product;
                unsigned source=0, item=0;
                for(const auto& op:n.children){
                    if(op.tag!="ingredient")continue;
                    const auto name=get(op,"name");
                    if(name==r.source && (!known || get(op,"remove")=="true"))++source;
                    if(!r.item.empty() && name==r.item && (!known || get(op,"remove")=="true"))++item;
                }
                const auto operands=r.item.empty()?1u:2u;
                const bool selects=source && (r.item.empty() || item) && n.children.size()==operands;
                // Do not assume which outcome a competing authored recipe would select.
                if(!known){if(selects)conflicts[i]=true;continue;}
                const auto layer=get(n,"layer");
                ++present[i];
                if(!selects || source!=1 || (!r.item.empty() && item!=1) ||
                   get(n,"trick")!="true" || n.attrs.find("wrong")!=n.attrs.end() ||
                   get(n,"animation")!=r.animation ||
                   (r.layer.empty() ? !layer.empty() && layer!="1" : layer!=r.layer))conflicts[i]=true;
            }
        }
        std::set<std::string,std::less<>> out;
        for(std::size_t i=0;i<recipes.size();++i)
            if(present[i]==1 && !conflicts[i])out.emplace(recipes[i].product);
        return out;
    } catch (const assets::Error&) {return {};}
}

inline bool hasRuntimeReward(const std::vector<config::Trick>& rows,std::string_view product) {
    return std::any_of(rows.begin(),rows.end(),[&](const auto& t){
        return t.name==product && t.quota[0].value_or(0)>0;
    });
}

} // namespace nfh84::peep
