#include "scene_render.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

using namespace nfh::b84::scene_render;
using Byte = std::uint8_t;
using Bytes = std::vector<Byte>;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); std::abort(); } } while (false)

Sprite sprite(const Bytes& pixels, Extent dimensions, Alpha alpha) {
    return {dimensions,pixels.data(),pixels.size(),alpha};
}

nfh::b84::raster::WriteRows target(Bytes& p, std::size_t first = 0, std::ptrdiff_t pitch = 0) {
    return {p.data(),p.size(),first,pitch};
}

void order_and_clipping() {
    // All depths out of order. Same bucket keeps the sequence even though
    // asset indices are intentionally in the reverse order.
    Bytes red{200,0,0,1}, green{0,180,0,2}, blue{0,0,160,3}, yellow{150,120,0,9};
    std::vector<Sprite> s{sprite(green,{1,1},Alpha::opaque),sprite(red,{1,1},Alpha::opaque),
                          sprite(blue,{1,1},Alpha::opaque),sprite(yellow,{1,1},Alpha::opaque)};
    std::vector<Draw> d{{1,Bucket::three,{0,0}},{2,Bucket::one,{0,0}},{0,Bucket::three,{0,0}},
                        {3,Bucket::zero,{0,0}}};
    Bytes o(4,0x52);
    CHECK(compose(s,d,{1,1},target(o),{0,0,1,1})==Error::none);
    CHECK((o==Bytes{0,180,0,0xff}));
    std::swap(d[0],d[2]);
    CHECK(compose(s,d,{1,1},target(o),{0,0,1,1})==Error::none);
    CHECK((o==Bytes{0,0,200,0xff}));
    d[1].bucket=Bucket::four;
    CHECK(compose(s,d,{1,1},target(o),{0,0,1,1})==Error::none);
    CHECK((o==Bytes{160,0,0,0xff}));

    Bytes image{
        1,2,3,7, 4,5,6,8, 7,8,9,10, 10,11,12,11,
        20,21,22,12, 23,24,25,13, 26,27,28,14, 29,30,31,15,
        40,41,42,16, 43,44,45,17, 46,47,48,18, 49,50,51,19
    };
    Bytes out(39,0x52), want=out;
    // Negative pitch, cropped source columns, per-item and global clip.
    auto set = [&](std::size_t at, std::array<Byte,4> sample) {
        std::copy(sample.begin(),sample.end(),want.begin()+static_cast<std::ptrdiff_t>(at));
    };
    CHECK(compose({sprite(image,{4,3},Alpha::opaque)},
                  {{0,Bucket::two,{-1,-1},RectI{1,0,2,3}}},
                  {2,3},target(out,22,-11),{0,1,2,3})==Error::none);
    // y=1,2 in target means source rows 2,3; the second row is off sprite.
    // The test above must not overwrite padding or the viewport's y=0.
    set(15,{48,47,46,255}); // y=1 starts at offset 11.
    CHECK(out==want);

    const auto pristine=out;
    CHECK(compose({sprite(image,{4,3},Alpha::opaque)},
                  {{0,Bucket::two,{INT32_MIN,INT32_MIN}},
                   {0,Bucket::three,{INT32_MAX,INT32_MAX}}},
                  {2,3},target(out,22,-11),{INT32_MIN,INT32_MIN,INT32_MAX,INT32_MAX})==Error::none);
    CHECK(out==pristine);
}

void alpha_adapter_and_exact_native_arithmetic() {
    constexpr unsigned width=256;
    Bytes straight(width*4), premult(width*4), a(width*4), b(width*4), want(width*4);
    for (unsigned i=0;i<width;++i) {
        auto* raw=straight.data()+i*4;
        auto* mul=premult.data()+i*4;
        raw[0]=255; raw[1]=65; raw[2]=129; raw[3]=static_cast<Byte>(i);
        mul[3]=raw[3];
        for (unsigned c=0;c<3;++c) mul[c]=static_cast<Byte>((raw[c]*i+127u)/255u);
        auto* dst=a.data()+i*4;
        dst[0]=220; dst[1]=187; dst[2]=116; dst[3]=0x6f;
        for (unsigned c=0;c<3;++c)
            want[i*4+c]=static_cast<Byte>(mul[2-c]+((256u-i)*dst[c])/256u);
        want[i*4+3]=static_cast<Byte>(i); // X byte is not composited opacity.
    }
    b=a;
    const Extent dim{static_cast<std::int32_t>(width),1};
    const RectI clip{0,0,static_cast<std::int32_t>(width),1};
    CHECK(compose({sprite(straight,dim,Alpha::straight)},{{0,Bucket::zero,{0,0}}},
                  dim,target(a),clip)==Error::none);
    CHECK(compose({sprite(premult,dim,Alpha::premultiplied)},{{0,Bucket::zero,{0,0}}},
                  dim,target(b),clip)==Error::none);
    CHECK(a==want && b==want);
    CHECK((Bytes(a.begin(),a.begin()+4)==Bytes{220,187,116,0}));
    CHECK((Bytes(a.end()-4,a.end())==Bytes{129,65,255,255}));
}

void validation_is_atomic() {
    Bytes raw{255,0,0,0};
    std::vector<Sprite> atlas{sprite(raw,{1,1},Alpha::opaque),sprite(raw,{1,1},Alpha::premultiplied)};
    Bytes output(20,0x69), clean=output;
    const Extent dim{2,2};
    const RectI clip{0,0,2,2};
    const Draw good{0,Bucket::zero,{0,0}};
    CHECK(compose(atlas,{good,{1,Bucket::four,{1,1}}},
                  dim,target(output,0,10),clip)==Error::bad_alpha);
    CHECK(compose(atlas,{good,{3,Bucket::four,{1,1}}},
                  dim,target(output,0,10),clip)==Error::bad_sprite);
    CHECK(compose(atlas,{good,{0,static_cast<Bucket>(5),{1,1}}},
                  dim,target(output,0,10),clip)==Error::bad_bucket);
    CHECK(compose(atlas,{good},dim,target(output,0,7),clip)==Error::bad_target);
    CHECK(compose(atlas,{good},dim,target(output,1,-10),clip)==Error::bad_target);
    CHECK(compose(atlas,{good},dim,target(output,0,std::numeric_limits<std::ptrdiff_t>::min()),clip)==Error::bad_target);
    CHECK(compose(atlas,{good},dim,target(output,0,10),clip,{3,20,20})==Error::limit);
    CHECK(compose(atlas,{good},dim,target(output,0,10),clip,{4,0,20})==Error::limit);
    CHECK(compose(atlas,{good,good},dim,target(output,0,10),clip,{4,2,1})==Error::limit);
    CHECK(compose({sprite(output,{1,1},Alpha::opaque)},{good},
                  dim,target(output,0,10),clip)==Error::aliasing);
    CHECK(output==clean);
    CHECK(compose(atlas,{good,{1,Bucket::four,{55,55}}},
                  dim,target(output,0,10),clip)==Error::none); // Off-screen is safe and not normalized.
    CHECK(output[0]==0 && output[1]==0 && output[2]==255 && output[3]==255);
}

void seeded_composition() {
    std::uint32_t state=0x9dae0fd3u;
    const auto next=[&] {state=1664525u*state+1013904223u; return (state>>16)&65535u;};
    constexpr Extent extent{8,8};
    for (unsigned k=0;k<256;++k) {
        constexpr std::array<Extent,3> shapes{{{5,3},{4,4},{3,6}}};
        const std::array<Alpha,3> alpha{{Alpha::opaque,Alpha::straight,Alpha::premultiplied}};
        std::array<Bytes,3> source;
        std::vector<Sprite> atlas;
        for (unsigned j=0;j<3;++j) {
            source[j].resize(4u*static_cast<unsigned>(shapes[j].width*shapes[j].height));
            for (std::size_t p=0;p<source[j].size();p+=4) {
                auto* v=source[j].data()+p;
                v[3]=static_cast<Byte>(next());
                for (unsigned c=0;c<3;++c)
                    v[c]=static_cast<Byte>(next()%(j==2?unsigned{v[3]}+1u:256u));
            }
            atlas.push_back(sprite(source[j],shapes[j],alpha[j]));
        }
        const int pitch=35,base=(k%2==0?7*pitch:0)+1;
        const int signed_pitch=k%2==0?-pitch:pitch;
        Bytes got(8*pitch,0x61), want=got;
        for (auto& byte : got) byte=static_cast<Byte>(next());
        want=got;
        std::vector<Draw> draws;
        for (unsigned i=0;i<9;++i) {
            const auto idx=next()%3;
            const auto bucket=static_cast<Bucket>(next()%5);
            const int x=static_cast<int>(next()%14)-5;
            const int y=static_cast<int>(next()%14)-5;
            std::optional<RectI> clip;
            if (i%2==0) clip=RectI{1,2,6,7};
            draws.push_back(Draw{idx,bucket,{x,y},clip});
        }
        const RectI viewport{1,0,7,7};
        for (unsigned buck=0;buck<5;++buck) {
            for (const auto& d : draws) {
                if (static_cast<unsigned>(d.bucket)!=buck) continue;
                const auto e=shapes[d.sprite];
                const auto am=alpha[d.sprite];
                const auto& text=source[d.sprite];
                for (int y=0;y<extent.height;++y) for (int x=0;x<extent.width;++x) {
                    const auto sx=x-d.position.x,sy=y-d.position.y;
                    if (sx<0 || sx>=e.width || sy<0 || sy>=e.height ||
                        x<viewport.left || x>=viewport.right || y<viewport.top || y>=viewport.bottom) continue;
                    if (d.clip && (x<d.clip->left || x>=d.clip->right ||
                                   y<d.clip->top || y>=d.clip->bottom)) continue;
                    const auto* in=text.data()+4*(sy*e.width+sx);
                    auto* out=want.data()+(base+y*signed_pitch+x*4);
                    const unsigned input_alpha=am==Alpha::opaque?255u:in[3];
                    for (unsigned q=0;q<3;++q) {
                        auto color=unsigned{in[2-q]};
                        if (am==Alpha::straight) color=(color*input_alpha+127u)/255u;
                        out[q]=static_cast<Byte>(color+((256u-input_alpha)*out[q])/256u);
                    }
                    out[3]=static_cast<Byte>(input_alpha);
                }
            }
        }
        CHECK(compose(atlas,draws,extent,target(got,static_cast<std::size_t>(base),signed_pitch),viewport)==Error::none);
        CHECK(got==want);
    }
}

int main() {
    order_and_clipping();
    alpha_adapter_and_exact_native_arithmetic();
    validation_is_atomic();
    seeded_composition();
    std::puts("Build 84 scene render: five layer buckets, explicit alpha, signed pitch/clipping, 256 independent framebuffer fixtures: OK");
}
