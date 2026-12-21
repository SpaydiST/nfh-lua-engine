#include "world_pointer.hpp"
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error Single-use regressions require assertions.
#endif

using namespace nfh::rebuild;
using Pos=nfh::b84::routing::Point;
namespace render=nfh::b84::scene_render;

static void check(const std::filesystem::path& data,bool overlay){
    // Identifiers and points belong to the supplied Peep pack, not a
    // statement that unmodified retail Peep contains either combination.
    const std::string source=overlay?"room2/6cc79edfcdccb61c78965abe7e6f16324ce04eb1":"demon";
    const std::string product=overlay?"invsg":"gey";
    const std::string room=overlay?"room2":"ancy";
    const auto pixel=overlay?scene_media::PointI{3174,258}:scene_media::PointI{927,576};
    const Pos origin{0,0};
    const auto contact=overlay?Pos{417,395}:Pos{525,412};
    RunSession s(data,true);
    assert(s.openStage("level_peep")==OpenStage::opened);
    auto media=HostMedia::bind(s,data);
    assert(media && media->hasGraphicsArchive() && media->hasSoundArchive());
    const auto tick=[&]{s.advanceScene();assert(!s.terminalReport());};
    for(unsigned n=0;n<33;++n)tick();
    const auto hit=media->worldPointerTarget(pixel);
    assert(hit.status==HostMedia::WorldTarget::Status::object && hit.object==source && hit.room==room);
    const auto row=diagnosticRemoteClickAction(s,room,source);
    assert(row && row->kind==DiagnosticActionKind::singleUse && row->item.empty());
    assert(!matchClickAction(DiagnosticActionQuery::collect(s,room),source,"egg"));
    assert(!diagnosticRemoteClickAction(s,room,product));
    assert(!diagnosticClickAction(s,source));
    assert(dispatchWorldPointer(s,*media,pixel).result==DiagnosticPointerResult::action);
    assert(s.doorCommandPending());
    for(unsigned n=0;n<800 && !s.combineCommandPending();++n)tick();
    assert(s.combineCommandPending() && s.actor() && s.actor()->room()==room);
    for(unsigned n=0;n<100 && s.combineCommandPending();++n){
        assert(s.activePeepObject(source)==true && s.activePeepObject(product)==false);
        tick();
    }
    assert(!s.combineCommandPending() && s.activePeepObject(source)==false && s.activePeepObject(product)==true);
    assert(s.actor()->actor()->location.position==contact && diagnosticItems(s).empty());
    assert(!s.stockNeighbor()->points && !s.stockNeighbor()->count);
    const auto committed=s.trace().back();
    const auto started=std::find_if(s.trace().begin(),s.trace().end(),[](const auto& t){
        return t.kind==TraceKind::combine_started;
    });
    assert(started!=s.trace().end() && started->position==contact);
    // Eleven authored ticks, then the parent continuation commits.
    assert(committed.frame-started->frame==12);
    assert(committed.kind==TraceKind::combine_committed && committed.position==origin);
    const auto records=s.drawRecords();
    const auto placed=std::find_if(records.begin(),records.end(),[&](const auto& r){return r.name==product;});
    assert(placed!=records.end() && placed->room==room && placed->point==origin && placed->incarnation==1);
    assert(placed->gfxOrder && placed->layer==(overlay?3:1) && placed->animation==(overlay?u"msi":u"ms"));
    std::vector<std::u16string> poses;
    bool use=false,smile=false;
    for(const auto& a:s.activations()){
        if(a.packet.object==u"woody"){
            if(a.logicFrame==started->frame && a.packet.animation==u"use_mid")use=true;
            if(a.logicFrame==committed.frame && a.packet.animation==u"smile")smile=true;
        }
        if(a.packet.object==PeepSceneRecords::toName(product)){
            assert(a.logicFrame==committed.frame && a.packet.frame==0 && a.incarnation==1 && a.packet.animation);
            poses.push_back(*a.packet.animation);
        }
    }
    assert(use && smile && poses.size()==(overlay?2:1) && poses.front()==u"ms" && poses.back()==placed->animation);
    assert(!dispatchDiagnosticAction(s,*row));
    assert(!diagnosticClickAction(s,source) && !diagnosticClickAction(s,product));
    assert(media->worldPointerTarget(pixel).object!=source);
    // The center of the ancy region overlaps an earlier same-layer door.
    const auto productPixel=overlay?scene_media::PointI{3007,181}:scene_media::PointI{548,563};
    assert(media->worldPointerTarget(productPixel).object==product);
    assert(std::any_of(s.soundRequests().begin(),s.soundRequests().end(),[&](const auto& r){
        return r.logicFrame==committed.frame && r.event==0u;
    }));
    if(overlay){
        const auto frozen=media->synchronize(render::Alpha::straight);
        assert(frozen && *frozen);
        std::vector<std::uint8_t> pixels(512u*512u*4u,24);
        const render::PlaybackDraw pass{true,{0,0},{512,512},{pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
        const auto drawn=media->draw(pass);
        assert(drawn && *drawn);
        const auto sprite=std::find_if(drawn->frames.begin(),drawn->frames.end(),[&](const auto& f){return f.instance==product;});
        assert(sprite!=drawn->frames.end() && sprite->frame && sprite->frame->clip=="msi" && sprite->queued &&
               sprite->member==source+"/overlay.tga" && sprite->media==render::MediaError::none);
    }
    assert(s.openStage("level_peep")==OpenStage::opened);
    assert(s.activePeepObject(source)==true && s.activePeepObject(product)==false);
}
int main(int argc,char** argv){
    if(argc!=2)return 2;
    check(argv[1],true);
    check(argv[1],false);
    std::cout<<"PEEP_SINGLEUSE_OK two no-item recipes; authored contacts, zero result offsets, layers, msi release overlay\n";
}
