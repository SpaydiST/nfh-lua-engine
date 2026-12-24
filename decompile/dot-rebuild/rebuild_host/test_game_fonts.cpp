#include "game_fonts.hpp"
#include <cassert>
#include <fstream>
#include <iostream>

#ifdef NDEBUG
#error Run the font resource tests with assertions enabled.
#endif
int main(int argc,char** argv){
    namespace fs=std::filesystem;
    namespace fonts=nfh::rebuild::font;
    if(argc!=3){std::cerr<<"Usage: test_game_fonts gamedata.bnd empty-sandbox-dir\n";return 2;}
    const fs::path s=argv[2];
    if(!fs::is_directory(s)||!fs::is_empty(s)){std::cerr<<"Use a clean fixture directory\n";return 2;}
    const auto game=nfh::bnd::Archive::open(argv[1]);
    const auto manifest=fonts::read(game);
    const std::vector<std::string> expected{"acmesa.ttf","acmesai.ttf","acmesab.ttf","bluehigh.ttf","bluehigc.ttf"};
    assert(manifest.charset==0 && manifest.installs==expected);
    for(const auto& name:expected)assert(!fonts::locate(s,name));
    const auto changed=fonts::parse(
        "<fonts><locale charset='222'/><install file='A.TTF'/><install file='a.ttf'/>"
        "<install file='C:bad.ttf'/><install file='../bad.ttf'/><install file='bad.ttf.exe'/>"
        "<install file='foo/bar.ttf'/><install file='COM1.ttf'/><install file='Null.ttf'/></fonts>");
    assert(changed.charset==222 && changed.installs==std::vector<std::string>({"A.TTF","Null.ttf"}));
    assert(!fonts::leaf("nul.TTF") && !fonts::leaf("LPT7.ttf") && !fonts::leaf("//host/a.ttf"));
    // Names seen in fan mods, and what must stay out.
    for(const auto* name:{"AA Magnum.ttf","L.G.ttf","caesardressingcyrillic.otf","11788.ttf"})assert(fonts::leaf(name));
    for(const auto* name:{"..ttf","a..ttf","a .ttf"," a.ttf","com1.x.ttf","nul .ttf","a.fon","a/b.otf",".ttf"})assert(!fonts::leaf(name));
    {
        // One table: family for Windows and Mac, and a style name that stays as it is.
        std::vector<std::uint8_t> font(28);
        font[5]=1;font[12]='n';font[13]='a';font[14]='m';font[15]='e';font[23]=28;
        const auto add=[&](std::initializer_list<int> v){for(int b:v)font.push_back(static_cast<std::uint8_t>(b));};
        add({0,0,0,3,0,42});
        add({0,3,0,1,4,9,0,1,0,4,0,0, 0,1,0,0,0,0,0,1,0,2,0,4, 0,3,0,1,4,9,0,2,0,2,0,6});
        add({0,'A',0,'B','A','B',0,'S'});
        assert(fonts::makePrivate(font)==std::set<std::u16string>{u"~b"});
        assert(font[71]=='~' && font[73]=='B' && font[74]=='~' && font[77]=='S');
        auto cut=font;cut.resize(72);(void)fonts::makePrivate(cut);
        std::vector<std::uint8_t> none(3);assert(fonts::makePrivate(none).empty());
    }
    assert(!fonts::parse("<fonts><locale charset='256'/></fonts>").charset);
    assert(!fonts::parse("<fonts><locale charset='foo'/><locale charset='1'/></fonts>").charset);
    bool wrongRoot=false;
    try{(void)fonts::parse("<bad/>");}catch(const std::runtime_error&){wrongRoot=true;}
    assert(wrongRoot);
    // Stand-in bytes: only the Windows registration boundary validates font data.
    {std::ofstream f(s/"acmesa.ttf",std::ios::binary);f.write("0123456789ab",12);}
    {std::ofstream f(s/"bluehigh.ttf",std::ios::binary);f.write("123",3);}
    fs::create_directory(s/"acmesab.ttf");
    fs::create_directory(s/"outside");
    {std::ofstream f(s/"outside/acmesai.ttf",std::ios::binary);f.write("0123456789ab",12);}
    std::error_code ec;
    fs::create_symlink(s/"outside/acmesai.ttf",s/"acmesai.ttf",ec);
    assert(fonts::locate(s,"acmesa.ttf")==fs::canonical(s/"acmesa.ttf"));
    for(const auto* name:{"../acmesa.ttf","acmesai.ttf","acmesab.ttf","bluehigh.ttf","outside/acmesai.ttf"})
        assert(!fonts::locate(s,name));
    std::cout<<"FONT_MANIFEST_OK 5 authored Build 84 names, charset 0, confined data directory, missing-file fallback\n";
}
