#include "resource_cursors.hpp"
#include <cassert>
#include <iostream>

int main(int argc,char** argv){
    namespace fs=std::filesystem;
    using namespace nfh::rebuild::cursor;
    using nfh84::peep::fingerprint_detail::sha256;
    using nfh84::peep::fingerprint_detail::sha256Bounded;
    if(argc!=2)return 2;
    const auto data=fs::path(argv[1]);
    const auto bank=adjacentResources(data);
    assert(bank);
    assert(!adjacentResources(data/"not-a-data-directory"));
    const std::array<std::uint32_t,8> abc{{0xba7816bf,0x8f01cfea,0x414140de,0x5dae2223,
        0xb00361a3,0x96177a9c,0xb410ff61,0xf20015ad}};
    assert(sha256("abc")==abc && sha256Bounded<stockImageSize>("abc")==abc);
    const std::array<std::uint32_t,8> absent{};
    assert(sha256(std::string(32769,'a'))==absent);
    std::ifstream in(fs::canonical(data).parent_path()/"game.exe",std::ios::binary);
    std::string bytes(stockImageSize,'\0');
    assert(in.read(bytes.data(),static_cast<std::streamsize>(bytes.size())));
    assert(!verifiedResources(std::string_view(bytes).substr(1)));
    bytes[0x114a98]^=1; // damaged cursor
    assert(!verifiedResources(bytes));
    bytes[0x114a98]^=1;
    bytes.back()^=1; // unchanged resources but still not the verified image
    assert(!verifiedResources(bytes));
    constexpr std::array<unsigned,13> x{{15,3,0,0,0,0,1,1,1,1,1,0,16}};
    constexpr std::array<unsigned,13> y{{25,4,0,0,0,0,1,1,3,1,1,0,16}};
    // Independent resource signatures, not image payloads.
    constexpr std::array<unsigned,13> signatures{{0x6938c41a,0x908182e5,0x257dedd1,
        0x3842fa35,0x690c04e9,0xd98d602b,0xd1517b97,0x7fa00d4f,0x7d1fe3b9,0xeeb8639b,
        0x27c9fb90,0x0f25c6f8,0x35ea5931}};
    std::array<unsigned,entries.size()> color{};
    std::array<unsigned,entries.size()+1> mono{};
    for(std::size_t i=0;i<bank->size();++i) {
        const auto& b=(*bank)[i].bytes;
        assert(b[0]==x[i] && !b[1] && b[2]==y[i] && !b[3]);
        assert(b[4]==40 && b[8]==32 && b[12]==64 && b[16]==1 && b[18]==1);
        mono[i]=sha256({reinterpret_cast<const char*>(b.data()),b.size()})[0];
        assert(mono[i]==signatures[i]);
        if(i<color.size())color[i]=static_cast<unsigned>(i)+1;
        const auto shape=static_cast<Shape>(i);
        assert(bankImage(shape,false,color,mono)==signatures[i]);
        assert(bankImage(shape,true,color,mono)==(shape==Shape::wait?signatures[i]:color[i]));
    }
    assert(!bankImage(static_cast<Shape>(99),false,color,mono));
    std::cout<<"CURSOR_BANK_OK 12 original cursor signatures + wait, hotspots, selection, "
               "missing/modified/truncated image rejected, SHA-256 checks\n";
}
