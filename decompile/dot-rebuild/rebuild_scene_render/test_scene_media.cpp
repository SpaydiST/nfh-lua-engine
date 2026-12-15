#include "scene_media.hpp"

#include <cstdio>
#include <cstdlib>

using namespace nfh::b84::scene_render;
namespace a = nfh84::assets;
namespace d = nfh::b84::tga;
namespace bnd = nfh::bnd;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#x); std::abort(); } } while(false)

int main(int argc,char** argv) {
    if (argc!=3) return 2;
    const auto archive=bnd::Archive::open(argv[1]);
    const auto bad_archive=bnd::Archive::open(argv[2]);
    const BoundFrame missing{{},FrameError::no_frame};
    const BoundFrame desired{FrameBinding{"door","A.tga",{0,0},OffsetScope::primary},FrameError::none};
    const BoundFrame off_path{FrameBinding{"door","../A.tga",{0,0},OffsetScope::primary},FrameError::none};
    const BoundFrame absent{FrameBinding{"door","a.tga",{0,0},OffsetScope::primary},FrameError::none};
    const BoundFrame invalid_tga{FrameBinding{"door","B.tga",{0,0},OffsetScope::primary},FrameError::none};

    CHECK(load_scene_texture(missing,&archive,{0,0},2,Alpha::opaque).error==MediaError::no_metadata);
    CHECK(load_scene_texture(missing,&archive,{0,0},2,Alpha::opaque).frame_error==FrameError::no_frame);
    CHECK(load_scene_texture(desired,&archive,{0,0},5,Alpha::opaque).error==MediaError::invalid_layer);
    CHECK(load_scene_texture(off_path,&archive,{0,0},2,Alpha::opaque).error==MediaError::invalid_reference);
    CHECK(load_scene_texture(desired,nullptr,{0,0},2,Alpha::opaque).error==MediaError::archive_unavailable);
    CHECK(load_scene_texture(absent,&archive,{0,0},2,Alpha::opaque).error==MediaError::member_missing);
    CHECK(load_scene_texture(desired,&bad_archive,{0,0},2,Alpha::opaque).error==MediaError::bad_archive_payload);
    const auto bad_image=load_scene_texture(invalid_tga,&archive,{0,0},2,Alpha::opaque);
    CHECK(!bad_image.texture && bad_image.error==MediaError::unsupported_payload && bad_image.format_error==d::Error::truncated);
    const auto good_image=load_scene_texture(desired,&archive,{0,0},2,Alpha::opaque);
    CHECK(good_image.texture && good_image.error==MediaError::none);
    CHECK((good_image.texture->pixels.rgba==d::Bytes{24,42,255,255}));

    const a::ArchiveNames registered{"sfx/cue.wav","sfx/missing.wav","sfx/unsupported.wav","../cue.wav"};
    CHECK(load_scene_cue("install",registered,&archive).error==MediaError::invalid_reference);
    CHECK(load_scene_cue("../cue.wav",registered,&archive).error==MediaError::invalid_reference);
    CHECK(load_scene_cue("sfx/Cue.wav",registered,&archive).error==MediaError::invalid_reference);
    CHECK(load_scene_cue("sfx/cue.wav",registered,nullptr).error==MediaError::archive_unavailable);
    CHECK(load_scene_cue("sfx/missing.wav",registered,&archive).error==MediaError::member_missing);
    CHECK(load_scene_cue("sfx/cue.wav",registered,&bad_archive).error==MediaError::bad_archive_payload);
    CHECK(load_scene_cue("sfx/unsupported.wav",registered,&archive).error==MediaError::unsupported_payload);
    const auto sound=load_scene_cue("sfx/cue.wav",registered,&archive);
    CHECK(sound.cue && sound.error==MediaError::none && sound.cue->pcm.channels==1);
    CHECK(sound.cue->pcm.frames==3 && sound.cue->pcm.sample_offset==44);
    CHECK(sound.cue->pcm.bits==8 && sound.cue->pcm.frames_per_second==8000);
    CHECK(sound.cue->bytes[sound.cue->pcm.sample_offset]==123);
    std::puts("Scene media: synthetic exact TGA/WAVE, case/path/registration checks, absent and corrupt/unsupported payloads: OK");
}
