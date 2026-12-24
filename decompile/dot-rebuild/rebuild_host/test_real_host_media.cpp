#include "host_media.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>

#ifdef NDEBUG
#error The media handoff verification requires enabled assertions.
#endif

namespace r=nfh::b84::scene_render;
namespace fs=std::filesystem;
using namespace nfh::rebuild;
using nfh::bnd::MediaStatus;

static void checkHouse(const RunSession& run,const fs::path& root) {
    using Err=r::MediaError;
    for (const auto& [name,error]:std::vector<std::pair<std::string,Err>>{
            {"replacement.pack",Err::none},{"other.pack",Err::member_missing},
            {"damaged.pack",Err::unsupported_payload},{"conflicting.pack",Err::ambiguous_member},
            {"bad-crc.pack",Err::bad_archive_payload}}) {
        const auto host=HostMedia::bind(run,root/"release",root/"images"/name);
        assert(host && host->hasGraphicsArchive() && host->houseLoadAttempts()==1);
        assert(host->houseError()==error && host->hasHouseBackground()==(error==Err::none));
        assert(host->houseMember()=="house/house_level_peep_1.tga");
        // The replacement is intentionally 1x1 with unique-case spelling.
        // A repaint should read the cached sprite, without advancing/cues.
        std::vector<std::uint8_t> pixels(3*3*4,11);
        r::PlaybackDraw pass{false,{1,2},{3,3},{pixels.data(),pixels.size(),0,12},{0,0,3,3}};
        const auto apply=[&](std::optional<r::Alpha> alpha){
            const auto update=host->synchronize(alpha);
            assert(update && *update);
        };
        const auto repaint=[&](bool expectPixel){
            std::fill(pixels.begin(),pixels.end(),11);
            const auto result=host->draw(pass);
            assert(result && *result && result->cues.empty() && host->houseLoadAttempts()==1);
            auto expected=std::vector<std::uint8_t>(pixels.size(),11);
            if(expectPixel){
                expected[28]=0x80; expected[29]=0x40; expected[30]=0x20; expected[31]=255;
            }
            assert(pixels==expected);
        };
        apply(std::nullopt);
        repaint(false);
        apply(r::Alpha::straight);
        repaint(error==Err::none);
        pass.viewport.bottom=2;
        repaint(false);
        pass.viewport.bottom=3;
        repaint(error==Err::none);
    }
    std::cout<<"HOUSE_OVERRIDE_OK case-normalized replacement, missing, damaged, ambiguous, CRC, repaint and clipping\n";
}

static void checkMedia(const RunSession& run,const fs::path& root,r::PlaybackDraw pass,
                       r::PointI origin) {
    // This first bound frame must be visible, not just reported as queued.
    pass.target_adjustment.x-=origin.x;
    pass.target_adjustment.y-=origin.y;
    const auto graphics=root/"images/other.pack", sound=root/"audio/older.zip";
    const auto frame=[](const r::PlaybackPass& draw)->const r::PlaybackFrame& {
        const auto who=std::find_if(draw.frames.begin(),draw.frames.end(),[](const auto& f){return f.instance=="woody";});
        assert(who!=draw.frames.end());
        return *who;
    };
    for(int variant=0;variant<3;++variant){
        auto host=variant==0?HostMedia::bind(run,root/"release"):
            HostMedia::bind(run,root/"ambiguous",graphics,variant==1?sound:root/"audio/bad-crc.bnd");
        assert(host && host->hasGraphicsArchive() && host->hasSoundArchive());
        if(!variant){
            assert(host->graphicsSource().path.filename()=="GFXDATA.BND");
            assert(host->soundSource().path.filename()=="SfxDataHigh.Bnd");
        }
        const auto& archive=*host->graphicsSource().get();
        assert(!archive.contains("woody/w_triumph_0022.tga"));
        assert(archive.media_member("woody/w_triumph_0022.tga")=="woody/W_triumph_0022.tga");
        const auto synced=host->synchronize(r::Alpha::straight);
        assert(synced && *synced);
        const auto first=host->draw(pass);
        assert(first && *first && frame(*first).queued && frame(*first).media==r::MediaError::none);
        assert(frame(*first).member=="woody/w_triumph_0022.tga");
        const auto second=host->draw(pass);
        assert(second && *second && !frame(*second).queued && frame(*second).media==r::MediaError::member_missing);
        const auto third=host->draw(pass);
        assert(third && *third && !frame(*third).queued && frame(*third).media==r::MediaError::unsupported_payload);
        const auto cue=std::find_if(third->cues.begin(),third->cues.end(),[](const auto& c){
            return c.instance=="woody" && c.member=="sfx/wod_step2a.wav";
        });
        assert(cue!=third->cues.end());
        if(variant==2)assert(!cue->pcm && cue->media==r::MediaError::bad_archive_payload);
        else assert(cue->media==r::MediaError::none && cue->pcm && cue->pcm->pcm.frames==3);
        const auto fourth=host->draw(pass);
        assert(fourth && *fourth && frame(*fourth).media==r::MediaError::ambiguous_member && !frame(*fourth).queued);
        const auto fifth=host->draw(pass);
        assert(fifth && *fifth && frame(*fifth).media==r::MediaError::none && frame(*fifth).queued);
    }
    const auto multiple=HostMedia::bind(run,root/"ambiguous");
    assert(multiple && multiple->graphicsSource().status==MediaStatus::ambiguous && !multiple->hasGraphicsArchive());
    const auto broken=HostMedia::bind(run,root/"damaged");
    assert(broken && broken->soundSource().status==MediaStatus::invalid && !broken->soundSource().detail.empty());
    const auto stub=HostMedia::bind(run,root/"stub"), equal=HostMedia::bind(run,root/"equal");
    assert(stub && stub->hasSoundArchive() && stub->soundSource().path.filename()=="sfxdatahigh.bnd");
    assert(equal && equal->hasSoundArchive() && equal->soundSource().path.filename()=="sfxdata.bnd");
    const auto swapped=HostMedia::bind(run,root/"release",sound,graphics);
    assert(swapped && swapped->graphicsSource().status==MediaStatus::wrong_role && swapped->soundSource().status==MediaStatus::wrong_role);
    const auto absent=HostMedia::bind(run,root/"release",root/"none");
    assert(absent && absent->graphicsSource().status==MediaStatus::missing && absent->hasSoundArchive());
    std::cout<<"MEDIA_ARCHIVES_OK mixed-case build/data, explicit renamed packs, TGA and WAV, missing/invalid/CRC/role diagnostics\n";
}

int main(int argc,char** argv){
    if(argc!=2 && argc!=3)return 2;
    RunSession s{std::filesystem::path(argv[1])};
    assert(s.openStage("level_peep")==OpenStage::opened);
    for(unsigned i=0;i<33;++i)s.advanceScene();
    const auto emptyArchiveDir=std::filesystem::current_path()/"no-payload-media";
    assert(std::filesystem::create_directory(emptyArchiveDir));
    auto media=HostMedia::bind(s,emptyArchiveDir);
    assert(media && !media->hasGraphicsArchive() && !media->hasSoundArchive());
    assert(!media->hasHouseBackground() && media->houseLoadAttempts()==0 &&
           media->houseError()==r::MediaError::archive_unavailable);
    const auto activated=media->synchronize(r::Alpha::straight);
    assert(activated && *activated && activated->journal.size()==s.activations().size());
    std::vector<std::uint8_t> pixels(512u*512u*4u,0x3c);
    const r::PlaybackDraw pass{true,{-3200,0},{512,512},{pixels.data(),pixels.size(),0,512*4},{0,0,512,512}};
    const auto rendered=media->draw(pass);
    assert(rendered && *rendered);
    const auto woody=std::find_if(rendered->frames.begin(),rendered->frames.end(),[](const auto& frame){return frame.instance=="woody";});
    assert(woody!=rendered->frames.end() && woody->frame && woody->frame->clip=="start" && woody->frame->index==0);
    assert(woody->member=="woody/w_triumph_0022.tga" && woody->media==r::MediaError::archive_unavailable && !woody->queued);
    assert(std::all_of(pixels.begin(),pixels.end(),[](auto n){return n==0x3c;})); // No substitute pixels.
    auto repaint=pass;repaint.advance=false;
    const auto still=media->draw(repaint);
    assert(still && *still && still->cues.empty());
    const auto unchanged=media->synchronize();
    assert(unchanged && *unchanged && unchanged->journal.empty());
    if(argc==3){
        assert(woody->origin);
        checkHouse(s,argv[2]);
        checkMedia(s,argv[2],pass,*woody->origin);
        assert(pixels[0]==0x80 && pixels[1]==0x40 && pixels[2]==0x20); // format 3: B,G,R,X
    }
    assert(s.openStage("level_sofa")==OpenStage::opened);
    assert(!media->synchronize() && !media->draw(pass)); // no scene bleed on reload
    assert(s.openStage("level_mail")==OpenStage::opened);
    std::string issue;
    auto mail=HostMedia::bind(s,emptyArchiveDir,{},{},&issue);
    if(!mail)std::cerr<<"Mail bind: "<<issue<<'\n';
    assert(mail && issue.empty());
    const auto placed=mail->synchronize(r::Alpha::straight);
    assert(placed && *placed);
    const auto live=mail->draw(pass);
    assert(live && *live && !live->frames.empty());
    assert(std::any_of(live->frames.begin(),live->frames.end(),[](const auto& f){
        return !f.member.empty() && f.media==r::MediaError::archive_unavailable;
    }));
    std::cout<<"REAL_MAIL_MEDIA_HANDOFF_OK live scene uses its own metadata\n";
    std::cout<<"REAL_PEEP_MEDIA_HANDOFF_OK live activation to exact native entry; absent payload leaves pixels unchanged\n";
}
