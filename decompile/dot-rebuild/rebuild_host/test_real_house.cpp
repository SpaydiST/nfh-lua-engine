#include "diagnostic_pointer.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <filesystem>
#include <iostream>

#ifdef NDEBUG
#error House verification requires assertions.
#endif

namespace {
using namespace nfh::rebuild;
namespace r=nfh::b84::scene_render;
namespace fs=std::filesystem;
constexpr auto width=96,height=64;
constexpr std::uint8_t sentinel=0x5b;
using Pixels=std::array<std::uint8_t,width*height*4>;
struct Case {const char* stage;const char* member;const char* room;const char* object;r::PointI probe;int intro,width,height;};
constexpr Case cases[]{
    {"level_peep","house/house_level_peep_1.tga","room3","room3/room2",{250,330},33,3526,1966},
    {"level_mail","house/house14.tga","anc","anc/ark",{660,340},56,1428,736},
    {"level_sofa","house/house01.tga","lir","lir/sofa",{440,330},56,1428,736},
};

r::PlaybackPass paint(HostMedia& h,Pixels& pixels,r::PointI topLeft,r::RectI clip={0,0,width,height}) {
    pixels.fill(sentinel);
    const auto pass=h.draw({false,{-topLeft.x,-topLeft.y},{width,height},
                                  {pixels.data(),pixels.size(),0,width*4},clip});
    assert(pass && *pass && pass->cues.empty());
    return *pass;
}
void realStage(RunSession& s,const fs::path& data,const Case& c){
    assert(s.openStage(c.stage)==OpenStage::opened);
    for(int i=0;i<c.intro;++i)s.advanceScene();
    assert(s.inspectRoom(c.room));
    auto host=HostMedia::bind(s,data);
    assert(host && host->hasHouseBackground() && host->houseLoadAttempts()==1 && host->houseMember()==c.member);
    assert(host->houseError()==r::MediaError::none);
    const auto synced=host->synchronize(r::Alpha::straight);
    assert(synced && *synced);
    const auto* room=s.data().observedRoom();
    assert(room && room->name==c.room);
    const r::PointI topLeft{room->offset.x+c.probe.x-width/2,room->offset.y+c.probe.y-height/2};
    auto decoded=nfh::b84::tga::decode(host->graphicsSource().get()->read(c.member));
    assert(decoded && decoded.image.width==c.width && decoded.image.height==c.height);
    const auto& image=decoded.image;
    Pixels pixels,again;
    constexpr r::RectI clip{5,7,width-8,height-9};
    paint(*host,pixels,topLeft,clip);
    auto exact=0;
    for(int y=0;y<height;++y)for(int x=0;x<width;++x){
        const auto dest=(y*width+x)*4;
        if(x<clip.left || x>=clip.right || y<clip.top || y>=clip.bottom){
            for(int j=0;j<4;++j)assert(pixels[dest+j]==sentinel);
            continue;
        }
        const auto source=((y+topLeft.y)*image.width+x+topLeft.x)*4;
        assert(source>=0 && static_cast<std::size_t>(source+3)<image.rgba.size());
        if(image.rgba[source+3]==255 && pixels[dest]==image.rgba[source+2] &&
           pixels[dest+1]==image.rgba[source+1] && pixels[dest+2]==image.rgba[source] &&
           (pixels[dest]!=sentinel || pixels[dest+1]!=sentinel || pixels[dest+2]!=sentinel))++exact;
    }
    assert(exact>300);
    paint(*host,again,topLeft,clip);
    assert(again==pixels && host->houseLoadAttempts()==1);
    auto hit=host->pointerTarget({topLeft.x+width/2-room->offset.x,topLeft.y+height/2-room->offset.y});
    assert(hit.status==HostMedia::PointerTarget::Status::object && hit.object==c.object);
    std::cout<<"HOUSE_PIXELS "<<c.stage<<" exact_bgr="<<exact<<" pointer="<<hit.object<<" decodes=1\n";
}

void variants(RunSession& s,const fs::path& data,const fs::path& dir){
    assert(s.openStage("level_mail")==OpenStage::opened);
    for(int i=0;i<56;++i)s.advanceScene();
    Pixels pixels;
    struct Variant {const char* name;r::MediaError error;std::size_t reads;};
    const Variant files[]{
        {"compatible.pack",r::MediaError::none,1},
        {"no-house.pack",r::MediaError::member_missing,1},
        {"bad-tga.pack",r::MediaError::unsupported_payload,1},
        {"unavailable.pack",r::MediaError::archive_unavailable,0},
    };
    for(const auto& v:files){
        auto h=HostMedia::bind(s,data,dir/v.name);
        assert(h && h->houseError()==v.error && h->houseMember()=="house/house14.tga");
        const auto synced=h->synchronize(r::Alpha::straight);
        assert(synced && *synced);
        paint(*h,pixels,{});
        assert(h->houseLoadAttempts()==v.reads);
        if(v.error==r::MediaError::none)assert(h->hasHouseBackground() && pixels[0]==0xd1 && pixels[1]==0x61 && pixels[2]==0x11);
        else assert(!h->hasHouseBackground() && std::all_of(pixels.begin(),pixels.end(),[](auto n){return n==sentinel;}));
        const auto hit=h->pointerTarget({660,340});
        assert(hit.status==HostMedia::PointerTarget::Status::object && hit.object=="anc/ark");
    }
    std::cout<<"HOUSE_VARIANTS_OK renamed case-folded member; missing member, bad TGA, absent archive\n";
}
}

int main(int argc,char** argv){
    if(argc!=3)return 2;
    const fs::path data(argv[1]);
    RunSession s(data,true);
    for(const auto& c:cases)realStage(s,data,c);
    variants(s,data,argv[2]);
}
