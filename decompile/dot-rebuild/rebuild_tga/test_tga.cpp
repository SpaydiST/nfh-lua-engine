#include "tga.hpp"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <string>

using namespace nfh::b84::tga;

#define CHECK(x) do { if (!(x)) { std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #x); std::abort(); } } while (false)

void le16(Bytes& a, std::size_t i, unsigned v) {
    a[i] = static_cast<std::uint8_t>(v & 255u);
    a[i+1] = static_cast<std::uint8_t>(v >> 8);
}

Bytes hdr(unsigned width, unsigned height, unsigned type, unsigned depth, unsigned desc,
          unsigned id_length = 0) {
    Bytes out(18+id_length,0);
    out[0] = static_cast<std::uint8_t>(id_length);
    out[2] = static_cast<std::uint8_t>(type);
    le16(out,8,1051); // Absolute screen X/Y not needed in a cropped texture.
    le16(out,10,9041);
    le16(out,12,width);
    le16(out,14,height);
    out[16] = static_cast<std::uint8_t>(depth);
    out[17] = static_cast<std::uint8_t>(desc);
    for (unsigned i=0;i<id_length;++i) out[18+i]=static_cast<std::uint8_t>(0xe4u+i);
    return out;
}

void footer(Bytes& out, std::uint32_t extension, std::uint32_t developer) {
    for (auto off : {extension,developer})
        for (unsigned i=0;i<4;++i) out.push_back(static_cast<std::uint8_t>(off>>(8*i)));
    const std::string mark="TRUEVISION-XFILE.";
    out.insert(out.end(),mark.begin(),mark.end());
    out.push_back(0);
}

void expect(const Bytes& file, unsigned width, unsigned height, const Bytes& rgba) {
    const auto r=decode(file);
    if (!r) std::fprintf(stderr,"Decode failed: %s\n",error_message(r.error));
    CHECK(r && r.error==Error::none && r.image.width==width && r.image.height==height);
    CHECK(r.image.rgba==rgba);
}

void reject(const Bytes& file, Error e, DecodeOptions options = {}) {
    const auto r=decode(file,options);
    CHECK(!r && r.error==e);
    CHECK(r.image.width==0 && r.image.height==0 && r.image.rgba.empty());
}

void raw_and_origins() {
    constexpr unsigned width=2,height=2;
    constexpr std::array<std::array<std::uint8_t,4>,4> logical{{
        {{10,20,30,0}},{{40,50,60,85}},{{70,80,90,170}},{{100,110,120,255}}
    }};
    for (unsigned depth : {24u,32u}) {
        for (unsigned origin : {0u,0x10u,0x20u,0x30u}) {
            for (unsigned attr : {0u,8u}) {
                if (depth==24 && attr==8) continue;
                auto bytes=hdr(width,height,2,depth,origin|attr,3);
                Bytes rgba;
                for (auto p : logical) {
                    if (depth==24) p[3]=0xff;
                    rgba.insert(rgba.end(),p.begin(),p.end());
                }
                std::array<unsigned,4> order{};
                switch (origin) {
                    case 0x00: order={{2,3,0,1}}; break;
                    case 0x10: order={{3,2,1,0}}; break;
                    case 0x20: order={{0,1,2,3}}; break;
                    case 0x30: order={{1,0,3,2}}; break;
                }
                for (auto i : order) {
                    bytes.push_back(logical[i][2]);
                    bytes.push_back(logical[i][1]);
                    bytes.push_back(logical[i][0]);
                    if (depth==32) bytes.push_back(logical[i][3]);
                }
                expect(bytes,width,height,rgba);
            }
        }
    }
}

void encoded() {
    auto t=hdr(3,2,10,32,8); // bottom-left, first run intentionally crosses rows.
    t.insert(t.end(),{0x83,0x35,0x20,0x11,0x08, 0x01,0x22,0x44,0x66,0x88,0x33,0x55,0x77,0x99});
    expect(t,3,2,{0x11,0x20,0x35,0x08,0x66,0x44,0x22,0x88,0x77,0x55,0x33,0x99,
                  0x11,0x20,0x35,0x08,0x11,0x20,0x35,0x08,0x11,0x20,0x35,0x08});
    auto big=hdr(257,1,10,24,0x30,255); // right origin, 128 repeat and 128 raw.
    big.insert(big.end(),{0xff,30,20,10,0x7f});
    Bytes expected;
    expected.insert(expected.end(),{99,70,50,255});
    for (unsigned i=0;i<128;++i) {
        const auto v=static_cast<std::uint8_t>(i);
        big.insert(big.end(),{v,64,126});
    }
    for (unsigned i=128;i!=0;--i) expected.insert(expected.end(),{126,64,static_cast<std::uint8_t>(i-1),255});
    for (unsigned i=0;i<128;++i) expected.insert(expected.end(),{10,20,30,255});
    big.insert(big.end(),{0,50,70,99});
    expect(big,257,1,expected);
}

void build84_special() {
    // All five-/six-bit channel bits, including the native zero-filled low bits.
    auto data=hdr(4,1,2,24,0x28);
    data.insert(data.end(),{0x00,0xf8,0x11, 0xe0,0x07,0x22, 0x1f,0x00,0x33, 0xff,0xff,0x44});
    expect(data,4,1,{248,0,0,0x11, 0,252,0,0x22, 0,0,248,0x33, 248,252,248,0x44});
    reject(data,Error::unsupported_pixel_format,{1024,false});
    data=hdr(3,1,10,24,0x38);
    data.insert(data.end(),{0x81,0xea,0x8c,0x55,0x00,0x20,0x00,0x08});
    expect(data,3,1,{0,4,0,0x08,136,156,80,0x55,136,156,80,0x55});
}

void append_masks(Bytes& file, bool argb4444) {
    // Same directory shape as the Build 84 writer, independent synthetic pixels.
    const auto offset=static_cast<std::uint32_t>(file.size());
    file.insert(file.end(),{1,0,0,0x10});
    const auto put32=[&](std::uint32_t word) {
        for (unsigned i=0;i<32;i+=8) file.push_back(static_cast<std::uint8_t>(word>>i));
    };
    put32(offset+12);
    put32(16);
    if (argb4444) {
        for (unsigned word : {0xf000,0x0f00,0x00f0,0x000f}) put32(word);
    } else {
        for (unsigned word : {0,0xf800,0x07e0,0x001f}) put32(word);
    }
    footer(file,0,offset);
}

void build84_16bit() {
    auto a=hdr(4,1,2,16,0x24);
    a.insert(a.end(),{0x34,0x12,0xff,0xff,0xed,0x0f,0x00,0xf0});
    const Bytes colors{32,48,64,16, 240,240,240,240, 240,224,208,0, 0,0,0,240};
    expect(a,4,1,colors);
    append_masks(a,true);
    expect(a,4,1,colors);
    reject(a,Error::pixel_limit,{3});
    reject(a,Error::unsupported_pixel_format,{1024,true,false});

    auto b=hdr(4,1,2,16,0x20,3);
    b.insert(b.end(),{0x00,0xf8,0xe0,0x07,0x1f,0x00,0xff,0xff});
    reject(b,Error::unsupported_pixel_format); // 16-bit, no alpha does not imply 565.
    const auto dir=b.size();
    append_masks(b,false);
    expect(b,4,1,{248,0,0,255, 0,252,0,255, 0,0,248,255, 248,252,248,255});
    reject(b,Error::unsupported_pixel_format,{1024,true,false});
    auto broken=b;
    broken[dir+12]=1; // mismatched alpha mask
    reject(broken,Error::unsupported_pixel_format);
    broken=b;
    broken[dir+2]=1; // unrelated vendor tag
    reject(broken,Error::unsupported_pixel_format);
    broken=b;
    broken[dir+8]=15; // wrong mask length
    reject(broken,Error::invalid_footer);
    broken=b;
    le16(broken,dir,0xffff);
    reject(broken,Error::invalid_footer);
    for (unsigned off : {0u,static_cast<unsigned>(dir),static_cast<unsigned>(dir+13),0xffffu}) {
        broken=b;
        le16(broken,dir+4,off);
        reject(broken,Error::invalid_footer);
    }
    broken=b;
    le16(broken,12,5); // missing a pixel; must not read the directory as pixels
    reject(broken,Error::truncated);
    broken=b;
    le16(broken,broken.size()-22,static_cast<unsigned>(broken.size()-27));
    reject(broken,Error::invalid_footer);

    // The mask block can precede its directory. Do not let a truncated
    // image borrow the first bytes of the earlier block in that case.
    auto reordered=b;
    std::rotate(reordered.begin()+dir,reordered.begin()+dir+12,reordered.begin()+dir+28);
    le16(reordered,dir+16+4,static_cast<unsigned>(dir));
    le16(reordered,reordered.size()-22,static_cast<unsigned>(dir+16));
    expect(reordered,4,1,decode(b).image.rgba);
    le16(reordered,12,5);
    reject(reordered,Error::truncated);

    auto r=hdr(2,2,10,16,0x14,1); // bottom right, run packet crossing the row
    r.insert(r.end(),{0x82,0x21,0x43,0x00,0x78,0x56});
    expect(r,2,2,{96,112,128,80, 48,32,16,64, 48,32,16,64, 48,32,16,64});
    r.pop_back();
    reject(r,Error::truncated);
    r[19]=0x84;
    reject(r,Error::invalid_packet);
    r=hdr(2,1,10,16,0x20);
    r.insert(r.end(),{0x81,0x00,0xf8});
    append_masks(r,false);
    expect(r,2,1,{248,0,0,255, 248,0,0,255});
}

void all_packed_words() {
    for (bool alpha : {true,false}) {
        auto file=hdr(256,256,2,16,alpha?0x24:0x20);
        Bytes expected;
        file.resize(18+256*256*2);
        expected.reserve(256*256*4);
        for (unsigned word=0;word<65536;++word) {
            le16(file,18+word*2,word);
            // Independent oracle, using the native mask widths as digit bases.
            if (alpha) {
                for (auto radix : {256u,16u,1u,4096u})
                    expected.push_back(static_cast<std::uint8_t>(word/radix%16*16));
            } else {
                expected.push_back(static_cast<std::uint8_t>(word/2048*8));
                expected.push_back(static_cast<std::uint8_t>(word/32%64*4));
                expected.push_back(static_cast<std::uint8_t>(word%32*8));
                expected.push_back(255);
            }
        }
        append_masks(file,alpha);
        expect(file,256,256,expected);
    }
}

void malformed_and_bounds() {
    reject({},Error::truncated);
    reject(Bytes(17,0),Error::truncated);
    reject(hdr(1,1,2,24,0x20),Error::truncated);
    auto x=hdr(1,1,10,32,0x20);
    x.push_back(0x81);
    reject(x,Error::invalid_packet);
    x.back()=0x80;
    x.insert(x.end(),{0,1,2});
    reject(x,Error::truncated);
    x.back()=2;
    x[18]=0;
    reject(x,Error::truncated);
    x=hdr(2,2,10,24,0);
    x.insert(x.end(),{0x82,1,2,3});
    reject(x,Error::truncated);
    x=hdr(1,1,2,24,0,2);
    x.resize(19);
    reject(x,Error::truncated);
    reject(hdr(1,1,1,24,0),Error::unsupported_type);
    reject(hdr(1,1,11,24,0),Error::unsupported_type);
    reject(hdr(1,1,2,24,0x80),Error::unsupported_interleave);
    reject(hdr(1,1,2,24,0x40),Error::unsupported_interleave);
    reject(hdr(1,1,2,16,0),Error::unsupported_pixel_format);
    reject(hdr(1,1,2,32,1),Error::unsupported_pixel_format);
    reject(hdr(1,1,2,24,1),Error::unsupported_pixel_format);
    reject(hdr(0,1,2,24,0),Error::invalid_dimensions);
    reject(hdr(1,0,2,24,0),Error::invalid_dimensions);
    reject(hdr(65535,65535,10,32,0),Error::pixel_limit);
    reject(hdr(2,2,2,32,0),Error::pixel_limit,{3,true});
    reject(hdr(1,1,2,32,0),Error::pixel_limit,{0,true});

    x=hdr(1,1,2,32,0x20);
    x[1]=1;
    reject(x,Error::unsupported_color_map);
    x[1]=0;
    footer(x,0,0);
    reject(x,Error::truncated);

    x=hdr(1,1,2,24,0x20);
    x.insert(x.end(),{4,5,6});
    footer(x,1,0);
    reject(x,Error::invalid_footer);
    x=hdr(1,1,2,24,0x20);
    x.insert(x.end(),{4,5,6});
    footer(x,0,0xffffffffu);
    reject(x,Error::invalid_footer);
    x=hdr(1,1,2,24,0x20);
    x.insert(x.end(),{4,5,6,0xff});
    footer(x,20,0);
    reject(x,Error::truncated);
    x=hdr(1,1,2,24,0x20);
    x.insert(x.end(),{4,5,6,0xff});
    footer(x,0,21);
    expect(x,1,1,{6,5,4,255});
    for (std::size_t n=0;n<21;++n) {
        auto copy=x;
        copy.resize(n);
        reject(copy,Error::truncated);
    }
}

void generated_cross_checks() {
    std::uint32_t state=0x33333333u;
    const auto next=[&] {state=1664525u*state+1013904223u; return state>>16;};
    using Px=std::array<std::uint8_t,4>;
    for (unsigned z=0;z<512;++z) {
        const unsigned w=next()%17+1,h=next()%19+1,depth=z%2?32:24;
        const unsigned origin=(next()%4)<<4;
        const auto desc=origin|(depth==32?8:0);
        auto file=hdr(w,h,10,depth,desc,3);
        auto raw=hdr(w,h,2,depth,desc,0);
        std::vector<Px> stream;
        for (unsigned total=w*h;stream.size()<total;) {
            const bool run=(next()%2)==0;
            const auto span=std::min<unsigned>(total-static_cast<unsigned>(stream.size()),(next()%128)+1);
            file.push_back(static_cast<std::uint8_t>((run?0x80:0)|(span-1)));
            Px v{};
            for (unsigned i=0;i<span;++i) {
                if (!run || i==0) {
                    for (auto& ch : v) ch=static_cast<std::uint8_t>(next());
                    file.insert(file.end(),v.begin(),v.begin()+depth/8);
                }
                raw.insert(raw.end(),v.begin(),v.begin()+depth/8);
                stream.push_back(v);
            }
        }
        Bytes want;
        for (unsigned y=0;y<h;++y) for (unsigned x=0;x<w;++x) {
            const unsigned dataRow=origin&0x20?y:h-1-y;
            const unsigned dataColumn=origin&0x10?w-1-x:x;
            const auto& p=stream[dataRow*w+dataColumn];
            want.insert(want.end(),{p[2],p[1],p[0],static_cast<std::uint8_t>(depth==32?p[3]:255u)});
        }
        expect(file,w,h,want);
        expect(raw,w,h,want);
        file.pop_back();
        reject(file,Error::truncated);
    }
}

int main() {
    raw_and_origins();
    encoded();
    build84_special();
    build84_16bit();
    all_packed_words();
    malformed_and_bounds();
    generated_cross_checks();
    std::puts("Build 84 TGA: 512 generated scenes, raw and RLE/origin/alpha, native ARGB4444/RGB565/RGB565+A8, malformed streams: OK");
}
