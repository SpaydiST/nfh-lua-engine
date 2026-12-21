// Compare the user-supplied media with test_streamed_media.py's temporary
// Windows repack. Never embed filenames, counts or reference checksums.
#include "media_archives.hpp"
#include "../rebuild_audio/pcm_wave.hpp"
#include "../rebuild_tga/tga.hpp"
#include <iostream>

namespace {
void compare(nfh::bnd::MediaRole role, const std::filesystem::path& original,
             const std::filesystem::path& repack) {
    using namespace nfh::bnd;
    const auto source=open_media(role,{},original);
    const auto other=open_media(role,{},repack);
    if (!source.get()) throw std::runtime_error(source.detail);
    if (!other.get()) throw std::runtime_error(other.detail);
    std::size_t checked=0, aliases=0, decoded=0;
    for (const auto& name:source.get()->names()) {
        if (name.back()=='/' || name.back()=='\\') continue;
        const auto key=other.get()->media_member(name);
        if (key.empty()) throw std::runtime_error("missing repacked member: "+name);
        const auto bytes=other.get()->read(key);
        if (source.get()->read(name)!=bytes) throw std::runtime_error("different bytes: "+name);
        ++checked;
        if (key!=name) ++aliases;
        if (name.size()<4) continue;
        const auto ext=std::string_view(name).substr(name.size()-4);
        if (role==MediaRole::graphics && media_detail::same_ascii(ext,".tga")) {
            if (!nfh::b84::tga::decode(bytes)) throw std::runtime_error("bad texture: "+name);
            ++decoded;
        } else if (role==MediaRole::sound && media_detail::same_ascii(ext,".wav")) {
            (void)nfh::b84::audio::inspect_pcm(bytes);
            ++decoded;
        }
    }
    if (!decoded || !aliases || other.get()->count()!=checked)
        throw std::runtime_error("missing media, no aliases exercised or mismatched count");
    std::cout<<"STREAMED_MEDIA_OK "<<original.filename()<<" same_bytes="<<checked
             <<" alias_reads="<<aliases<<" "<<(role==MediaRole::graphics?"TGA":"PCM")
             <<"="<<decoded<<" crc_only="<<(checked-decoded)<<'\n';
}
}

int main(int argc, char** argv) {
    if (argc!=4) return 2;
    try {
        const std::string role=argv[1];
        if (role!="graphics" && role!="sound") return 2;
        compare(role=="graphics" ? nfh::bnd::MediaRole::graphics : nfh::bnd::MediaRole::sound,
                argv[2],argv[3]);
    } catch (const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
