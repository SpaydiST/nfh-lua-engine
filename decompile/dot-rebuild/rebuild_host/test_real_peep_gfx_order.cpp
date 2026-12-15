#include "peep_scene_records.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <iostream>
#include <cassert>
#include <set>
#ifdef NDEBUG
#error Registry assertions must be enabled.
#endif
int main(int argc,char** argv) {
    if(argc!=2)return 2;
    using namespace nfh::rebuild;
    using R=PeepSceneRecords;
    auto arc=nfh::bnd::Archive::open(std::filesystem::path(argv[1])/"gamedata.bnd");
    auto xml=[&](auto n){auto v=arc.read(n);return std::string(v.begin(),v.end());};
    auto generic=nfh84::assets::parseObjectsXml(xml("generic/objects.xml"));
    auto ep=nfh84::assets::parseObjectsXml(xml("level_peep/objects.xml"));
    auto layout=nfh84::config::parseLayout(xml("level_peep/level.xml"));
    auto scene=R::build(layout,generic,ep);
    assert(scene);
    std::uint64_t rank=0;
    for(const auto& room:layout.rooms)for(const auto& p:room.placements){
        auto r=scene->find(p.name);
        if(p.kind==nfh84::config::Placement::Kind::actor){assert(!r || !r->gfxOrder);continue;}
        // A nested marker inside the light1 definition, not an ordinary
        // top-level placement binding in this profile.
        if(p.name=="room4/stuk_point"){assert(!r);continue;}
        assert(r && r->gfxOrder==++rank);
        const auto old=*r;
        assert(scene->setPose(r->id,u"test") && r->gfxOrder==old.gfxOrder);
    }
    assert(rank==22);
    const auto initial=rank;
    auto active=[&]{std::set<std::uint64_t> seen;for(const auto& r:scene->snapshot()){
        if(!r.active || r.name=="neighbor")assert(!r.gfxOrder);
        else assert(r.gfxOrder && seen.insert(*r.gfxOrder).second);
    }};
    active();
    for(auto trap:{R::Trap::sofa,R::Trap::antenna,R::Trap::microwave,R::Trap::sofa,R::Trap::binoculars}){
        auto base=scene->find(trap==R::Trap::sofa?"lir/sofa":trap==R::Trap::antenna?"lir/tv":trap==R::Trap::microwave?"kit/microwave":"kit/binoculars");
        auto alt=scene->find(R::variantName(trap));
        assert(base && alt && base->room && base->point && !alt->gfxOrder);
        assert(!scene->placeVariant(trap,"invalid",*base->point));
        assert(scene->placeVariant(trap,*base->room,*base->point));
        assert(!scene->placeVariant(trap,*base->room,*base->point));
        assert(!base->gfxOrder && alt->gfxOrder==++rank);
        active();
        if(trap==R::Trap::binoculars) {
            assert(!scene->retireGlue(alt->id,alt->incarnation+1));
            assert(scene->retireGlue(alt->id,alt->incarnation));
            assert(!alt->gfxOrder);
        } else {
            assert(!scene->restoreVariant(trap,base->id,base->incarnation+1,alt->id,alt->incarnation,u"ms",1));
            assert(scene->restoreVariant(trap,base->id,base->incarnation,alt->id,alt->incarnation,u"ms",1));
            assert(base->gfxOrder==++rank && !alt->gfxOrder);
        }
        active();
    }
    assert(rank==31);
    std::cout << "PEEP_RANK_OK initial="<<initial<<" final="<<rank<<" pose+reinsert+retirement+stale passed\n";
}
