#include "classic_scene_registry.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Classic order test requires assertions.
#endif

namespace {
void placementLayers() {
    using namespace nfh::rebuild;
    using Point=nfh::b84::routing::Point;
    // OffsetFix is a useful differential fixture, NOT the stock policy.
    // Initial placement can omit layer; an explicit zero on replacement
    // is not a request to inherit the source layer or its coordinates.
    const auto layout=nfh84::config::parseLayout(
        "<level name='sample' size='20/20' angrytime='1'>"
        "<room name='x' offset='0/0' path1='1/2' path2='3/4'>"
        "<object name='back'/><object name='base' position='135/-37' layer='2'/>"
        "</room></level>");
    const auto local=nfh84::assets::parseObjectsXml(
        "<object name='back' gfx='bg'/><object name='base' gfx='base'/><object name='variant' gfx='other'/>");
    auto registry=ClassicSceneRegistry::build(layout,{},local);
    assert(registry);
    const auto* back=registry->find("back");
    const auto* base=registry->find("base");
    const auto* variant=registry->find("variant");
    assert(back && back->active && back->layer==0 && back->gfxOrder==1);
    assert(base && base->layer==2 && base->gfxOrder==2 && variant && !variant->active);
    assert(registry->replace(base->id,0,variant->id,0,Point{0,0},0,u"ms"));
    assert((variant->active && variant->layer==0 && variant->point==Point{0,0} && variant->gfxOrder==3));
    assert((!base->active && base->point==Point{135,-37} && !base->gfxOrder));
    // The existing restore route reactivates the saved destination marker.
    assert(registry->replace(variant->id,1,base->id,0,std::nullopt,1,u"ms"));
    assert((base->active && base->layer==1 && base->point==Point{135,-37} && base->gfxOrder==4));
    assert(!variant->active && !variant->gfxOrder);
    std::cout<<"PLACEMENT_LAYERS_OK omitted=0 explicit=0 marker=135/-37 restore=1\n";
}
}

int main(int argc,char** argv){
    if(argc!=2)return 2;
    placementLayers();
    const auto archive=nfh::bnd::Archive::open(std::filesystem::path(argv[1])/"gamedata.bnd");
    const auto xml=[&](const std::string& path){
        const auto bytes=archive.read(path);
        return std::string(bytes.begin(),bytes.end());
    };
    using namespace nfh::rebuild;
    using namespace nfh84::config;
    const auto generic=nfh84::assets::parseObjectsXml(xml("generic/objects.xml"));
    for(const std::string stage:{"level_mail","level_sofa"}){
        auto layout=parseLayout(xml(stage+"/level.xml"));
        const auto local=nfh84::assets::parseObjectsXml(xml(stage+"/objects.xml"));
        auto registry=ClassicSceneRegistry::build(layout,generic,local);
        assert(registry);
        std::uint64_t last=0;
        for(const auto& room:layout.rooms)for(const auto& p:room.placements){
            const auto* row=registry->find(p.name);
            if(p.kind==Placement::Kind::actor){assert(!row || !row->gfxOrder);continue;}
            assert(row && row->active && row->gfxOrder==++last);
            assert(registry->setPose(row->id,u"ms") && row->gfxOrder==last);
        }
        for(const auto& row:registry->snapshot())if(!row.active)assert(!row.gfxOrder);
        const auto replace=[&](std::string_view from,std::string_view to,int layer,bool restore){
            const auto* src=registry->find(from);
            const auto* dest=registry->find(to);
            assert(src && dest && src->active && src->gfxOrder && !dest->active && !dest->gfxOrder);
            const auto old=src->gfxOrder;
            assert(!registry->replace(src->id,src->incarnation+1,dest->id,dest->incarnation,src->point,layer,u"ms"));
            assert(src->gfxOrder==old && !dest->gfxOrder);
            assert(registry->replace(src->id,src->incarnation,dest->id,dest->incarnation,
                                     restore?std::nullopt:src->point,layer,u"ms"));
            assert(!src->gfxOrder && !src->active && dest->active && dest->gfxOrder==++last);
        };
        const auto rank=[&](std::string_view name){return registry->find(name)->gfxOrder.value();};
        if(stage=="level_mail"){
            assert(rank("anc/mailbox")<rank("anc/fro"));
            assert(rank("kit/microwave")<rank("kit/candlebox"));
            replace("kit/microwave","kit/microwavedirty",2,false);
            replace("kit/candlebox","kit/candlebox_boom",1,false);
            replace("kit/microwavedirty","kit/microwave",1,true);
            assert(rank("kit/candlebox_boom")<rank("kit/microwave"));
            replace("kit/candlebox_boom","kit/candlebox",1,true);
            assert(rank("kit/microwave")<rank("kit/candlebox"));
            assert(registry->find("kit/microwave")->incarnation==registry->find("kit/candlebox")->incarnation);
        } else {
            replace("kit/microwave","kit/microwavedirty",1,false);
            replace("kit/microwavedirty","kit/microwave",1,true);
        }
        // Keep unknown graphics and special layers unranked, not invalid game markers.
        for(auto& room:layout.rooms)for(auto& p:room.placements){
            if(p.name=="kit/microwave")p.visible=false;
            if(p.name=="anc/ark")p.layer=6;
        }
        auto incomplete=local;
        incomplete.objects.at("kit/fridge").gfxKey.reset();
        const auto other=ClassicSceneRegistry::build(layout,generic,incomplete);
        assert(other);
        for(const auto* name:{"kit/microwave","anc/ark","kit/fridge"})assert(!other->find(name)->gfxOrder);
        std::cout<<"CLASSIC_ORDER_OK "<<stage<<" last="<<last<<'\n';
    }
    {
        const auto layout=parseLayout(xml("level_pie/level.xml"));
        const auto local=nfh84::assets::parseObjectsXml(xml("level_pie/objects.xml"));
        auto registry=ClassicSceneRegistry::build(layout,generic,local);
        assert(registry);
        std::uint64_t last=0;
        for(const auto& row:registry->snapshot())last=std::max(last,row.gfxOrder.value_or(0));
        const auto* aftershave=registry->find("toi/aftershave");
        const auto* grease=registry->find("toi/grease");
        assert(aftershave && grease && aftershave->active && grease->active);
        const auto anchor=aftershave->point;
        const auto start=aftershave->incarnation;
        assert(anchor && aftershave->room=="toi" && aftershave->gfxOrder && grease->gfxOrder);
        assert(!registry->remove(aftershave->id,start+1));
        assert(registry->remove(aftershave->id,start));
        assert(!registry->remove(aftershave->id,start));
        assert(!aftershave->active && !aftershave->gfxOrder && aftershave->point==anchor &&
               aftershave->room=="toi" && aftershave->incarnation==start);
        assert(!registry->place(aftershave->id,start,"kit",1));
        assert(!registry->place(aftershave->id,start,"toi",5));
        assert(!registry->place(aftershave->id,start+1,"toi",1));
        assert(registry->setPose(aftershave->id,u"inv"));
        assert(registry->place(aftershave->id,start,"toi",1));
        assert(!registry->place(aftershave->id,start+1,"toi",1));
        assert(!registry->remove(aftershave->id,start));
        assert(aftershave->active && aftershave->animation==u"ms" && aftershave->incarnation==start+1 &&
               aftershave->point==anchor && aftershave->layer==1 && aftershave->gfxOrder==last+1);
        assert(registry->remove(grease->id,grease->incarnation));
        assert(registry->place(grease->id,grease->incarnation,"toi",1));
        assert(grease->gfxOrder==last+2);
        for(const auto* name:{"neighbor","kit/anc"}){
            const auto* row=registry->find(name);
            assert(row && row->active && !registry->remove(row->id,row->incarnation));
            assert(!registry->place(row->id,row->incarnation,"kit",1));
        }
        std::cout<<"CLASSIC_ORDER_OK level_pie last="<<last+2<<'\n';
    }
}
