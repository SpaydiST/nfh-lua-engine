#include "pie_stock.hpp"
#include "../rebuild_scene_render/scene_metadata_scan.hpp"
#include "../rebuild_start/live_action_duration.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>

namespace nfh84::pie {
namespace {
namespace cc = classic_container;
namespace meta = nfh::b84::scene_render::metadata_detail;
namespace startup = nfh::b84::rebuild::startup;
using Source = cc::Source;
using sv = std::string_view;

// In original level_pie/combine.xml order. Both room rows draw from the
// *same* soap unit; a successful combination is not a fresh item grant.
constexpr std::array<PieRecipe, 8> rules{{
    {"kit/whippedcream", "shavingfoam", "kit/foamcream", "kit", Source::firstAid, true, true, 15, 11},
    {"anc/mum", "marker", "anc/mum_smeared", "anc", Source::ark, true, true, 8, 23},
    {"toi/toilet", "toiletpaper", "toi/toiletstuffed", "toi", Source::paperBracket, true, true, 8, 23},
    {"kit/microwave", "egg", "kit/microwavedirty", "kit", Source::fridge, true, true, 8, 24},
    {"toi", "soap", "toi/groundsoap", "toi", Source::soapBracket, false, true, 8, {}},
    {"toi/grease", "hairrestorer", "toi/grease_exchanged", "toi", Source::firstAid, true, true, 15, 11},
    {"kit", "soap", "kit/groundsoap", "kit", Source::soapBracket, false, true, 8, {}},
    {"toi/aftershave", "superglue", "toi/aftershave_glue", "toi", Source::ark, true, true, 20, 11},
}};
constexpr std::array<sv, 2> wrongRooms{{"anc", "lir"}};

std::string member(const nfh::bnd::Archive& archive, const std::string& path) {
    const auto raw = archive.read(path);
    return {raw.begin(), raw.end()};
}

// The original document consists of multiple top-level fragments, not a
// single root. Require exactly two ordered operands (including remove=),
// not just the presence of the output name somewhere in the member.
bool combinations(sv bytes) {
    std::size_t row = 0, operands = 0;
    meta::scan_xml(bytes, [&](const std::vector<meta::Tag>& path) {
        const auto& tag = path.back();
        if (tag.attributes.size() != 2) meta::reject("Pie: unexpected attributes");
        const auto& name = meta::required(tag, "name");
        if (path.size() == 1) {
            if (tag.name != "combination" || (row && operands != 2) ||
                row >= rules.size() + wrongRooms.size()) meta::reject("Pie: invalid combination");
            const bool wrong = row >= rules.size();
            if (name != (wrong ? sv("wrong_soap") : rules[row].product) ||
                meta::required(tag, wrong ? "wrong" : "trick") != "true")
                meta::reject("Pie: unknown combination");
            ++row;
            operands = 0;
            return;
        }
        if (path.size() != 2 || tag.name != "ingredient" || !row || operands >= 2)
            meta::reject("Pie: invalid ingredient");
        const auto index = row - 1;
        const bool wrong = index >= rules.size();
        const auto key = wrong ? (operands ? sv("soap") : wrongRooms[index - rules.size()])
                               : (operands ? rules[index].ingredient : rules[index].source);
        const bool remove = !wrong && (operands ? rules[index].removeIngredient : rules[index].removeSource);
        if (name != key || meta::required(tag, "remove") != (remove ? "true" : "false"))
            meta::reject("Pie: incorrect ingredient");
        ++operands;
    });
    return row == rules.size() + wrongRooms.size() && operands == 2;
}

bool isContainer(const assets::Object& object) {
    return std::find(object.flags.begin(), object.flags.end(), "container") != object.flags.end();
}

} // namespace

const PieRecipe* PieStock::verifiedInstaller(sv xml,sv product) {
    const auto candidate=std::find_if(rules.begin(), rules.end(),
        [&](const auto& r){return r.product==product;});
    if(candidate==rules.end() || !candidate->logicDelay || !candidate->removeSource ||
       !candidate->removeIngredient)return nullptr;
    // The target must have exactly one two-input rule with the authored
    // order and removals. A second output claiming this pair is ambiguous,
    // even if its own metadata is malformed or the operands are reversed.
    bool selected=false, found=false, source=false, item=false;
    unsigned operands=0;
    try {
        meta::scan_xml(xml,[&](const std::vector<meta::Tag>& path){
            const auto& tag=path.back();
            const auto* name=tag.get("name");
            if(path.size()==1){
                if(selected && operands!=2)meta::reject("Pie: incomplete recipe");
                selected=name && *name==product;
                operands=0;
                source=item=false;
                if(!selected)return;
                if(found || tag.name!="combination" || tag.attributes.size()!=2 ||
                   meta::required(tag,"trick")!="true")meta::reject("Pie: ambiguous installer");
                found=true;
                return;
            }
            if(!selected){
                if(path.size()==2 && name && tag.name=="ingredient"){
                    source|=*name==candidate->source;
                    item|=*name==candidate->ingredient;
                    if(source && item)meta::reject("Pie: competing ingredient pair");
                }
                return;
            }
            if(path.size()!=2 || tag.name!="ingredient" || tag.attributes.size()!=2 ||
               operands>=2 || !name || *name!=(operands?candidate->ingredient:candidate->source) ||
               meta::required(tag,"remove")!="true")meta::reject("Pie: malformed installer");
            ++operands;
        });
        return found && (!selected || operands==2)?&*candidate:nullptr;
    } catch (const std::runtime_error&) {
        return nullptr;
    }
}

std::optional<PieStock> PieStock::bind(const nfh::bnd::Archive& archive) {
    try {
        if (!combinations(member(archive, "level_pie/combine.xml"))) return {};
        const auto tricks = config::parseTricks(member(archive, "level_pie/tricks.xml"));
        const auto local = assets::parseObjectsXml(member(archive, "level_pie/objects.xml"));
        const auto generic = assets::parseObjectsXml(member(archive, "generic/objects.xml"));
        const auto clips = assets::parseAnimsXml(member(archive, "level_pie/anims.xml"));
        const auto base = assets::parseAnimsXml(member(archive, "generic/anims.xml"));
        auto layout = config::parseLayout(member(archive, "level_pie/level.xml"));
        for (auto& room : layout.rooms)
            for (auto& p : room.placements)
                if (!p.position) p.position = config::initializeRoomPlacement(p).position;
        const auto* woody = generic.object("woody");
        if (!woody || local.object("woody") || tricks.size() != rules.size() || local.inventory.size() != 7)
            return {};
        std::size_t count = 0;
        for (const auto& entry : local.objects) {
            if (isContainer(entry.second)) ++count;
            else if (!entry.second.contents.empty()) return {};
        }
        if (count != cc::sources(cc::Episode::pie).count) return {};
        PieStock out;
        for (const auto& desc : cc::sources(cc::Episode::pie)) {
            const auto* source = local.object(desc.target);
            const auto reach = cc::motion::resolveAuthoredApproach(layout, local, desc.target, "woody");
            if (!source || !reach.approach) return {};
            const auto durations = cc::resolveDurations(*source, *woody, base, clips);
            if (!durations) return {};
            const auto binding = cc::Binding::bind(cc::Episode::pie, *reach.approach, *source, *woody, *durations);
            if (!binding) return {};
            out.sources_.push_back(*binding);
        }
        for (const auto& rule : rules) {
            const auto trick = std::find_if(tricks.begin(), tricks.end(),
                [&](const auto& t) { return t.name == rule.product; });
            const auto key = cc::item(rule.ingredient);
            const auto* result = local.object(rule.product);
            const auto owner = std::find_if(out.sources_.begin(), out.sources_.end(),
                [&](const auto& b) { return b.source() == rule.container; });
            if (trick == tricks.end() || trick->quota[0] != rule.quota || trick->quota[1] != 0 ||
                trick->quota[2] != 0 || trick->quota[3] != 0 || !result ||
                result->kind != assets::DefKind::object || isContainer(*result) ||
                !local.item(rule.ingredient) || !key || owner == out.sources_.end() ||
                owner->initialStock()[static_cast<std::size_t>(*key)] != 1) return {};
            if (!rule.logicDelay) {
                if (std::none_of(layout.rooms.begin(), layout.rooms.end(), [&](const auto& room) {
                        return room.name == rule.source && !room.floors.empty();
                    })) return {};
                continue;
            }
            const auto* src = local.object(rule.source);
            const auto reach = cc::motion::resolveAuthoredApproach(layout, local, rule.source, "woody");
            if (!src || src->kind != assets::DefKind::object || !src->gfxKey || isContainer(*src) ||
                !reach.approach || !reach.approach->named_offset || reach.approach->room != rule.room) return {};
            const auto* action = src->uniqueAction(rule.ingredient, "woody");
            if (!action || startup::resolve_live_action_duration(*action, "woody", *src->gfxKey,
                                                                 base, clips) != rule.logicDelay) return {};
        }
        return out;
    } catch (const std::runtime_error&) {
        return {};
    }
}

const std::array<PieRecipe, 8>& PieStock::recipes() const noexcept { return rules; }

const PieRecipe* PieStock::recipe(sv source, sv ingredient) const noexcept {
    for (const auto& row : rules)
        if (row.source == source && row.ingredient == ingredient) return &row;
    return nullptr;
}

bool PieStock::wrongSoap(sv room) const noexcept {
    return std::find(wrongRooms.begin(), wrongRooms.end(), room) != wrongRooms.end();
}

} // namespace nfh84::pie
