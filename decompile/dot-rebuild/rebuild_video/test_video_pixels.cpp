#include "video_pixels.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <vector>

using namespace nfh::b84::raster;
using Byte = std::uint8_t;
using Bytes = std::vector<Byte>;

#define CHECK(x) do { if (!(x)) {     std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x);     std::abort(); } } while (false)

ReadRows src(const Bytes& p, std::size_t first = 0, std::ptrdiff_t pitch = 0) {
    return {p.data(), p.size(), first, pitch};
}
WriteRows dst(Bytes& p, std::size_t first = 0, std::ptrdiff_t pitch = 0) {
    return {p.data(), p.size(), first, pitch};
}

unsigned le16(const Bytes& b, std::size_t i) {
    return b[i] | unsigned(b[i+1]) << 8;
}
std::uint32_t le32(const Bytes& b, std::size_t i) {
    return le16(b,i) | std::uint32_t(le16(b,i+2)) << 16;
}

void format_tables() {
    struct Mask { std::uint32_t red, green, blue, alpha; };
    constexpr Mask rgba[] = {
        {0xff0000u,0xff00u,0xffu,0xff000000u}, {0xffu,0xff00u,0xff0000u,0xff000000u},
        {0xff0000u,0xff00u,0xffu,0}, {0xffu,0xff00u,0xff0000u,0},
        {0xf800u,0x7e0u,0x1fu,0xff0000u}, {0xf800u,0x7e0u,0x1fu,0},
        {0x7c00u,0x3e0u,0x1fu,0x8000u}, {0x7c00u,0x3e0u,0x1fu,0},
        {0xf00u,0xf0u,0xfu,0xf000u}, {0xf00u,0xf0u,0xfu,0},
        {0,0,0,0xff00u},{0,0,0,0xff00u},{0,0,0,0},{0,0,0,0},
        {0xe0u,0x1cu,3,0},{0x30u,0xcu,3,0xc0u},{0,0,0,0xffu}
    };
    constexpr unsigned bpp[] = {4,4,4,4,4,2,2,2,2,2,2,2,1,1,1,1,1};
    for (unsigned f=1; f<=17; ++f) {
        const auto p = pixel_layout(Format(f));
        const auto& m = rgba[f-1];
        CHECK(p && p->bytes == bpp[f-1]);
        CHECK(p->red == m.red && p->green == m.green && p->blue == m.blue && p->alpha == m.alpha);
        for (unsigned w=0; w<=17; ++w) {
            for (unsigned h=0; h<=3; ++h) {
                const auto l = software_layout(Format(f),w,h);
                CHECK(l && l->first_pixel == 3*bpp[f-1]);
                CHECK(l->pitch == 8*((bpp[f-1]*(w+3)+7)/8));
                CHECK(l->allocation_size == l->first_pixel+l->pitch*h);
            }
        }
    }
    CHECK(!pixel_layout(Format(0)) && !pixel_layout(Format(18)) && !pixel_layout(Format(255)));
    CHECK(!software_layout(Format::x8r8g8b8,1,INT32_MAX));
    CHECK(!software_layout(Format::x8r8g8b8,INT32_MAX,1));
    CHECK(!software_layout(Format(18),1,1));
    CHECK(!software_layout(Format::a8,1,std::numeric_limits<std::size_t>::max()));
}

void present_copy() {
    for (unsigned f=1; f<=17; ++f) {
        const auto p = pixel_layout(Format(f));
        for (std::size_t w=1; w<=12; ++w) {
            const auto body = w*p->bytes;
            const auto step = body+7;
            for (bool reverse_input : {false,true}) for (bool reverse_output : {false,true}) {
                Bytes a(3*step+4,0xee), b(3*step+4,0xcd), want=b;
                for (std::size_t y=0;y<3;++y) for (std::size_t x=0;x<body;++x) {
                    const auto value=static_cast<Byte>(11*y+3*x);
                    a[1+(reverse_input?2-y:y)*step+x]=value;
                    want[2+(reverse_output?2-y:y)*step+x]=value;
                }
                const auto pitch=static_cast<std::ptrdiff_t>(step);
                CHECK(copy_rows(Format(f),w,3,src(a,reverse_input?1+2*step:1,reverse_input?-pitch:pitch),
                                dst(b,reverse_output?2+2*step:2,reverse_output?-pitch:pitch)));
                CHECK(b==want);
            }
        }
    }
}

void split_and_pack() {
    Bytes packed{
        0x11,0x22,0x33,0xe1,0x44,0x55,0x66,0xe2,0xee,
        0xaa,0xbb,0xcc,0xe3,0x77,0x88,0x99,0xe4,0xee
    };
    Bytes out(18,0xed);
    CHECK(split_a8r5g6b5(2,2,src(packed,0,9),dst(out,6,-5),dst(out,12,3)));
    CHECK((out==Bytes{0xed,0xaa,0xbb,0x77,0x88,0xed,0x11,0x22,0x44,0x55,0xed,0xed,0x33,0x66,0xed,0xcc,0x99,0xed}));
    Bytes dib(34,0xed);
    CHECK(xrgb_to_bgr24(2,2,src(packed,9,-9),dst(dib,13,-8)));
    const Bytes want{0xed,0xed,0xed,0xed,0xed,0x11,0x22,0x33,0x44,0x55,0x66,0xed,0xed,
                     0xaa,0xbb,0xcc,0x77,0x88,0x99};
    CHECK(std::equal(want.begin(),want.end(),dib.begin()));
    CHECK(std::all_of(dib.begin()+19,dib.end(),[](auto n) {return n==0xed;}));
    for (std::size_t w=1;w<=18;++w) {
        Bytes pix(w*4), triplet(w*3+1, 0xee);
        for (std::size_t i=0;i<pix.size();++i) pix[i]=static_cast<Byte>(i);
        CHECK(xrgb_to_bgr24(w,1,src(pix),dst(triplet)));
        for (std::size_t x=0;x<w;++x)
            for (std::size_t j=0;j<3;++j) CHECK(triplet[x*3+j]==pix[x*4+j]);
        CHECK(triplet.back()==0xee);
    }
    for (unsigned nibble=0;nibble<16;++nibble) {
        Bytes argb{0x30,static_cast<Byte>((nibble<<4)|0x0d),0xf0,0x82}, mask(3,0xed);
        CHECK(a4r4g4b4_to_a8(2,1,src(argb),dst(mask)));
        CHECK(mask[0]==nibble*16 && mask[1]==0x80 && mask[2]==0xed);
    }
}

void masks_and_round_trip() {
    // Includes every 565 value in both positions of the original packed
    // two-pixel loop: row one in ascending order, row two displaced by one.
    constexpr std::size_t n=65536;
    Bytes rgb565(n*4), xrgb(n*8,0xee), back(n*4,0xdd);
    for (std::size_t y=0;y<2;++y) for (std::size_t i=0;i<n;++i) {
        const auto pixel=(i+y)&65535u;
        rgb565[(y*n+i)*2]=static_cast<Byte>(pixel);
        rgb565[(y*n+i)*2+1]=static_cast<Byte>(pixel>>8);
    }
    CHECK(convert_565(Format::r5g6b5,Format::x8r8g8b8,n,2,src(rgb565,0,n*2),dst(xrgb,0,n*4)));
    // Independent literal oracle of both decompiled expressions in 0x418690.
    for (std::size_t i=0;i<2*n;i+=2) {
        const auto v=le32(rgb565,i*2);
        const auto first=(((v & 0xf800u) << 3 | (v & 0x7e0u)) << 2 | (v & 31u)) << 3;
        const auto second=(((v >> 2 & 0x7c000u) | (v & 0x7e00000u)) >> 3 | (v & 0xf80000ffu)) >> 8;
        CHECK(le32(xrgb,i*4)==first);
        CHECK(le32(xrgb,(i+1)*4)==second);
        xrgb[i*4+3]=0x9e;
        xrgb[(i+1)*4+3]=0xa1;
    }
    CHECK(convert_565(Format::x8r8g8b8,Format::r5g6b5,n,2,src(xrgb,0,n*4),dst(back,0,n*2)));
    CHECK(rgb565==back);

    // Check variation in bits discarded by the format-3 -> format-6 cast.
    Bytes input(65537*4), output(65537*2+1,0xee);
    std::uint32_t state=0x8e557e74u;
    for (std::size_t x=0;x<input.size()/4;++x) {
        state=state*1664525u+1013904223u;
        for (unsigned b=0;b<4;++b) input[x*4+b]=static_cast<Byte>(state>>(b*8));
    }
    CHECK(convert_565(Format::x8r8g8b8,Format::r5g6b5,65537,1,src(input),dst(output)));
    for (std::size_t x=0;x<input.size()/4;++x) {
        const std::uint32_t p=le32(input,x*4)&0xf8fcf8u;
        const unsigned g=(p>>8)&255u;
        const unsigned hi=(g>>5)|(p>>16);
        const unsigned lo=(((g>>2)<<8)|(p&255u))>>3;
        CHECK(le16(output,x*2)==((hi<<8)|(lo&255u)));
    }
    CHECK(output.back()==0xee);
    Bytes odd_in{0xff,0xff,0,0,0x1f,0}, odd_out(13,0xed);
    CHECK(convert_565(Format::r5g6b5,Format::x8r8g8b8,3,1,src(odd_in),dst(odd_out)));
    CHECK((odd_out==Bytes{0xf8,0xfc,0xf8,0,0,0,0,0,0xf8,0,0,0,0xed}));
}

void invalid_input() {
    Bytes in(64,0x78), out(64,0xee);
    const Bytes clean=out;
    constexpr auto f=Format::x8r8g8b8;
    const auto lim=std::numeric_limits<std::size_t>::max();
    const auto min_pitch=std::numeric_limits<std::ptrdiff_t>::min();
    CHECK(copy_rows(f,0,7,{nullptr,0,0,0},{nullptr,0,0,0}));
    CHECK(copy_rows(f,7,0,{nullptr,0,0,0},{nullptr,0,0,0}));
    CHECK(!copy_rows(Format(18),0,0,src(in),dst(out)));
    CHECK(!copy_rows(f,2,3,src(in,1,7),dst(out,1,8)));
    CHECK(!copy_rows(f,2,3,src(in,1,0),dst(out,1,8)));
    CHECK(!copy_rows(f,2,3,src(in,1,8),dst(out,1,-8)));
    CHECK(!copy_rows(f,2,3,src(in,60,8),dst(out,1,8)));
    CHECK(!copy_rows(f,2,3,src(in,61,-8),dst(out,1,8)));
    CHECK(!copy_rows(f,1,2,src(in,1,min_pitch),dst(out,1,8)));
    CHECK(!copy_rows(f,1,2,src(in,0,std::numeric_limits<std::ptrdiff_t>::max()),dst(out,1,8)));
    CHECK(!copy_rows(f,lim,1,src(in),dst(out)));
    CHECK(!copy_rows(f,1,lim,src(in,0,4),dst(out,0,4)));
    CHECK(!copy_rows(f,3,2,src(in,0,16),dst(in,4,12)));
    CHECK(!split_a8r5g6b5(2,2,src(in,0,8),dst(out,0,4),dst(out,2,2)));
    CHECK(!split_a8r5g6b5(2,2,src(in,0,8),dst(out,0,4),dst(out,64,2)));
    CHECK(!convert_565(Format::a8r8g8b8,Format::r5g6b5,2,2,src(in,0,8),dst(out,0,4)));
    CHECK(out==clean && in==Bytes(64,0x78));
    // Non-overlapping ranges inside one allocation are valid.
    CHECK(copy_rows(f,3,1,src(in),dst(in,24)));
}


void opaque_1555_normalization() {
    constexpr unsigned n=65536;
    Bytes source(2*n), out(4*n+1, 0xee);
    for (unsigned i=0;i<n;++i) {
        source[2*i]=static_cast<Byte>(i);
        source[2*i+1]=static_cast<Byte>(i>>8);
    }
    CHECK(x1r5g5b5_to_xrgb(n,1,src(source),dst(out)));
    for (unsigned i=0;i<n;++i) {
        const auto src_word=le16(source,2*i);
        const auto r=(src_word & 0x7c00u)<<3;
        const auto native=((((src_word & 0x03e0u)|r)<<3)|(src_word & 0x1fu))<<3;
        CHECK(le32(out,4*i)==native);
    }
    CHECK(out.back()==0xee);
}

void reconstructed_painters() {
    constexpr Extent s{8,5}, d{13,11};
    constexpr unsigned src_pitch=34, dst_pitch=59;
    Bytes image(src_pitch*s.height+8, 0x07);
    for (unsigned i=0;i<image.size();++i) image[i]=static_cast<Byte>(i*31+171);
    for (bool src_down : {false,true}) for (bool dst_down : {false,true}) {
        for (int sy=-6; sy<13; ++sy) for (int sx=-9; sx<15; ++sx) {
            for (const RectI clip : {RectI{0,0,13,11},RectI{1,2,7,9},RectI{12,10,13,11},
                                     RectI{1,2,1,6},RectI{-3,-2,18,14},RectI{7,9,1,2}}) {
                Bytes screen(dst_pitch*d.height+8,0x52), oracle=screen;
                for (int y=0;y<d.height;++y) for (int x=0;x<d.width;++x) {
                    const auto from_x=x-sx, from_y=y-sy;
                    if (x<clip.left || x>=clip.right || y<clip.top || y>=clip.bottom ||
                        from_x<0 || from_x>=s.width || from_y<0 || from_y>=s.height) continue;
                    const auto i=3+(src_down?s.height-1-from_y:from_y)*src_pitch+4*from_x;
                    const auto o=5+(dst_down?d.height-1-y:y)*dst_pitch+4*x;
                    for (unsigned b=0;b<4;++b) oracle[o+b]=image[i+b];
                }
                const auto sp=static_cast<std::ptrdiff_t>(src_pitch);
                const auto dp=static_cast<std::ptrdiff_t>(dst_pitch);
                CHECK(paint_opaque_xrgb(s,{sx,sy},clip,src(image,3+(src_down?(s.height-1)*src_pitch:0),
                                                          src_down?-sp:sp),
                                        d,dst(screen,5+(dst_down?(d.height-1)*dst_pitch:0),dst_down?-dp:dp)));
                CHECK(screen==oracle);
            }
        }
        for (const auto f : {Format::a8r8g8b8, Format::x8r8g8b8}) {
            Bytes screen(dst_pitch*d.height+8,0xee), oracle=screen;
            for (int y=3;y<9;++y) for (int x=2;x<11;++x) {
                const auto o=3+(dst_down?d.height-1-y:y)*dst_pitch+4*x;
                oracle[o]=0x27; oracle[o+1]=0x5c; oracle[o+2]=0xbf; oracle[o+3]=0xff;
            }
            const auto dp=static_cast<std::ptrdiff_t>(dst_pitch);
            CHECK(paint_solid_32(f,{0xbf,0x5c,0x27},{2,3,11,9},
                                 d,dst(screen,3+(dst_down?(d.height-1)*dst_pitch:0),dst_down?-dp:dp)));
            CHECK(screen==oracle);
        }
    }
    Bytes rejected(64,0x33);
    const auto pristine=rejected;
    CHECK(!paint_opaque_xrgb(s,{0,0},{0,0,1,1},src(image,3,src_pitch),d,dst(rejected,0,dst_pitch)));
    CHECK(!paint_opaque_xrgb(s,{INT32_MAX,0},{0,0,1,1},src(image,3,src_pitch),d,dst(rejected)));
    CHECK(!paint_opaque_xrgb({4,4},{0,0},{0,0,2,2},src(rejected,0,16),{4,4},dst(rejected,0,16)));
    CHECK(!paint_solid_32(Format::r5g6b5,{0,0,0},{0,0,1,1},{4,4},dst(rejected,0,16)));
    CHECK(!paint_solid_32(Format::x8r8g8b8,{0,0,0},{0,0,6,6},d,dst(rejected,0,dst_pitch)));
    CHECK(!paint_solid_32(Format::x8r8g8b8,{0,0,0},{-1,0,2,2},{4,4},dst(rejected,0,16)));
    CHECK(paint_opaque_xrgb(s,{50,50},{0,0,1,1},src(image),d,dst(rejected)));
    CHECK(pristine==rejected);
}

int main() {
    opaque_1555_normalization();
    reconstructed_painters();
    format_tables();
    present_copy();
    split_and_pack();
    masks_and_round_trip();
    invalid_input();
    std::puts("Build 84 raster: 17 formats, all 65536 XRGB1555 values, pitched rows, all 65536 RGB565 values in both pair positions, odd rows, checked spans, 10,944 opaque painter cases: OK");
}
