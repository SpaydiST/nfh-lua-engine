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
