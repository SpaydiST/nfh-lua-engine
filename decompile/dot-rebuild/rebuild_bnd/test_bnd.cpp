#include "bnd.hpp"
#include "media_archives.hpp"
#include <cassert>
#include <stdexcept>
#include <string>

using nfh::bnd::Archive;
std::string str(const nfh::bnd::Bytes& b) { return {b.begin(), b.end()}; }
void windows_members(const std::filesystem::path& root) {
    using namespace nfh::bnd;
    const auto file=root/"windows.bnd";
    assert(Archive::open(file).media_member("room/desk.tga").empty());
    const auto mounted=open_media(MediaRole::graphics,{},file);
    assert(mounted.get());
    const auto& archive=*mounted.get();
    assert(!archive.contains("room/desk.tga"));
    try { (void)archive.read("room/desk.tga"); assert(false); }
    catch (const std::out_of_range&) {}
    assert(str(archive.read(archive.media_member("room/desk.tga")))=="art");
    assert(str(archive.read(archive.media_member("sfx/cue.wav")))=="sound");
    assert(str(archive.read(archive.media_member("room/exact.tga")))=="preferred");
    assert(str(archive.read(archive.media_member("Room\\Exact.tga")))=="other");
    for (const auto* key:{"desk.tga","wrong/desk.tga","room/extra.tga","file.tga"})
        assert(archive.media_member(key).empty());
    try { (void)archive.media_member("room/ambig.tga"); assert(false); }
    catch (const AmbiguousMediaMember&) {}
}
void streamed(const std::filesystem::path& root) {
    for (const std::string mode:{"plain.bnd","signature-crc.bnd"}) {
        const auto expected=Archive::open(root/mode).read("entry");
        assert(expected.size()==4);
        assert(Archive::open(root/("unsigned-"+mode)).read("entry")==expected);
        for (const auto* prefix:{"crc-","length-","compressed-","missing-","partial-",
                                "local-crc-","local-length-","local-compressed-"}) {
            const auto archive=Archive::open(root/(prefix+mode));
            try { (void)archive.read("entry"); assert(false); }
            catch (const std::runtime_error&) {}
        }
    }
}
int main(int argc,char** argv) {
    if (argc!=5) return 2;
    const auto normal=Archive::open(argv[1]);
    assert(normal.count()==3);
    assert(str(normal.read("scripts/init.lua"))=="return 42\n");
    assert(str(normal.read("levels/peep/level.xml"))=="<level/>");
    assert(normal.read("empty.bin").empty());
    const auto descriptor=Archive::open(argv[2]);
    assert(str(descriptor.read("scripts/init.lua"))=="return 42\n");
    try { (void)normal.read("scripts/INIT.lua"); return 3; } catch (const std::out_of_range&) {}
    try { (void)Archive::open(argv[3]).read("scripts/init.lua"); return 4; } catch (const std::runtime_error&) {}
    try { (void)Archive::open(argv[4]); return 5; } catch (const std::runtime_error&) {}
    // The standalone Windows diagnostic embeds only the original four
    // fixtures. test_fixtures.py supplies this extra suite beside them.
    const auto root=std::filesystem::path(argv[2]).parent_path()/"media-probes";
    if (std::filesystem::is_directory(root)) {
        streamed(root);
        windows_members(root);
    }
}
