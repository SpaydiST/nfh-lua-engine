#define LAYERS99_TEST
#define MOD_STORAGE_TEST
#include "Layers99.cpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>
static bool (*volatile layerInstallReference)(BYTE*)=&Layers99::install;

static unsigned checks;
static void check(bool value,const char* message) {
    ++checks;if(!value) { std::cerr<<"FAIL: "<<message<<'\n';std::exit(1); }
}
static void write(const std::wstring& path,const char* bytes) {
    check(ModStorage::ensureDirectory(ModStorage::directory(path)),"fixture parent created");
    std::ofstream output(std::filesystem::path(path),std::ios::binary);output<<bytes;
    check(output.good(),"fixture XML written");
}
static unsigned nativeCalls;
static void* expectedSelf;
static void* expectedMessages;
struct GameString {
    void** vtable;
    unsigned references=1,views=0;
    std::wstring text=L"level_peep";
};
static GameString* expectedPath;
static void __fastcall stringAdd(void* object,void*) { ++static_cast<GameString*>(object)->references; }
static void __fastcall stringDrop(void* object,void*) { --static_cast<GameString*>(object)->references; }
struct StringRange { const wchar_t* first;const wchar_t* last; };
static void __fastcall stringView(void* object,void*,StringRange* range) {
    auto string=static_cast<GameString*>(object);++string->views;
    range->first=string->text.data();range->last=range->first+string->text.size();
}
static void __fastcall stringEnd(void* object,void*) { --static_cast<GameString*>(object)->views; }
static void __fastcall loadProbe(void* self,void*,void* messages,void* path) {
    check(self==expectedSelf&&messages==expectedMessages,"native level load ABI and arguments preserved");
    check(path==expectedPath&&expectedPath->references==1&&expectedPath->views==0,"game String pointer forwarded with balanced references and views");
    expectedPath->text=L"changed_during_native_load";
    check(!Layers99::Render::enabled,"loading screens draw normally");++nativeCalls;
}
int wmain(int argc,wchar_t** argv) {
    using namespace Layers99;
    check(layerInstallReference!=nullptr,"production layer install linked into fixture");
    check(argc==2,"Loader.dll fixture path supplied");
    wchar_t temporary[MAX_PATH]{},unique[MAX_PATH]{};
    check(GetTempPathW(MAX_PATH,temporary)&&GetTempFileNameW(temporary,L"L99",0,unique),"unique fixture directory");
    check(DeleteFileW(unique)!=FALSE,"remove unique placeholder");
    const std::wstring root=unique;
    LevelLayers::rootOverride=root+L"\\data\\modloader";
    LevelLayers::legacyOverride=root+L"\\old-data";
    Render::ready=true;
    const auto peep=LevelLayers::file(L"level_peep");
    check(ModStorage::isFile(peep),"level creates its own 99Layer.xml");
    const char* multiply="<layers><layer id='10' mode='multiply' opacity='0.6'/></layers>";
    write(peep,multiply);
    LevelLayers::activate(L"level_peep",LevelLayers::begin());
    check(Render::enabled&&Render::settings[10].mode==LayerBlend::Mode::Multiply,"first level applies its own settings");
    check(Render::settings[20].mode==LayerBlend::Mode::Normal&&Render::settings[20].opacity==1.0f,"unlisted layers use full Normal");
    auto first=LevelLayers::begin();
    LevelLayers::activate(L"level_bath",first);
    check(!Render::enabled&&Render::settings[10].mode==LayerBlend::Mode::Normal,"new default level does not inherit previous blend");
    const auto bath=LevelLayers::file(L"level_bath");
    write(bath,"<layers><layer id='10' mode='screen' opacity='1'/></layers>");
    LevelLayers::activate(L"level_bath",LevelLayers::begin());
    check(Render::enabled&&Render::settings[10].mode==LayerBlend::Mode::Screen,"Normal first load can enable blending later");
    auto stale=LevelLayers::begin();auto latest=LevelLayers::begin();
    LevelLayers::activate(L"level_bath",latest);LevelLayers::activate(L"level_peep",stale);
    check(Render::settings[10].mode==LayerBlend::Mode::Screen,"late old load cannot overwrite active settings");
    write(bath,"<layers><layer id='100' mode='multiply'/></layers>");
    LevelLayers::activate(L"level_bath",LevelLayers::begin());
    check(!Render::enabled&&Render::settings[10].opacity==1.0f,"invalid config resets to Normal atomically");
    check(!LevelLayers::file(L"../outside").size(),"unsafe level creates no file");
    LevelLayers::activate(L"../outside",LevelLayers::begin());
    check(!Render::enabled&&LevelLayers::current.empty(),"unsafe level clears active level");
    write(LevelLayers::legacyOverride+L"\\level_mail\\99Layer.xml",multiply);
    auto migrated=LevelLayers::file(L"level_mail");
    LayerConfig::Settings settings;std::string error;
    check(LayerConfig::load(migrated.c_str(),settings,error)&&settings[10].mode==LayerBlend::Mode::Multiply,"legacy per-level XML copied without losing settings");
    write(migrated,"<layers/>");
    LevelLayers::file(L"level_mail");
    check(LayerConfig::load(migrated.c_str(),settings,error)&&settings[10].mode==LayerBlend::Mode::Normal,"authored central XML takes precedence over legacy");
    A=HostGuard::exact(argv[1],HostGuard::loaderSha84)?&addr84:&addr78;
    HMODULE loader=LoadLibraryExW(argv[1],nullptr,LOAD_WITH_ALTERED_SEARCH_PATH);
    check(loader!=nullptr,"native Loader.dll loaded without any game entry point");
    auto bytes=reinterpret_cast<BYTE*>(loader);
    std::vector<void*> before(reinterpret_cast<void**>(bytes+A->loaderSlot-8),reinterpret_cast<void**>(bytes+A->loaderSlot-8+0x38));
    check(LevelLayers::install(bytes),"verified native load-level vtable slot installed");
    auto table=reinterpret_cast<void**>(bytes+A->loaderSlot-8);
    for(size_t i=0;i<before.size();++i)check(i==2?table[i]==reinterpret_cast<void*>(&LevelLayers::loadHook):table[i]==before[i],"all other loader vtable slots preserved");
    BYTE object{},messages{};expectedSelf=&object;expectedMessages=&messages;
    LevelLayers::originalLoad=reinterpret_cast<LevelLayers::Load>(&loadProbe);
    void* stringTable[]={reinterpret_cast<void*>(&stringAdd),reinterpret_cast<void*>(&stringDrop),nullptr,
        reinterpret_cast<void*>(&stringView),reinterpret_cast<void*>(&stringEnd)};
    GameString path{stringTable};expectedPath=&path;
    reinterpret_cast<LevelLayers::Load>(table[2])(&object,&messages,&path);
    check(nativeCalls==1&&Render::enabled&&Render::settings[10].mode==LayerBlend::Mode::Multiply,"hook forwards native call before selecting the completed level");
    check(path.references==1&&path.views==0,"view and ref are balanced after hook returns");
    path.text=L"../outside";
    check(LevelLayers::name(&path).empty()&&path.references==1&&path.views==0,"invalid game String is refused with balanced view lifetime");
    FreeLibrary(loader);
    ModStorage::testDocuments=root+L"\\Documents";
    LevelLayers::rootOverride=root+L"\\modloader.bnd";
    const auto archiveMail=LevelLayers::file(L"level_mail");
    check(LayerConfig::load(archiveMail.c_str(),settings,error)&&settings[10].mode==LayerBlend::Mode::Multiply,"archive imports authored legacy data/level layer settings before defaults");
    check(ModResources::exists(LevelLayers::rootOverride,L"level_mail/99Layer.xml"),"migrated layer settings stored inside BND");
    check(!LevelLayers::file(L"level_new").empty()&&ModResources::exists(LevelLayers::rootOverride,L"level_new/99Layer.xml"),"new level default generated inside BND");
    check(ModResources::ensure(LevelLayers::rootOverride,L"Layers99.xml",multiply),"old root-global layer settings archived");
    const auto globalLayer=LevelLayers::file(L"level_inherit_global");
    check(LayerConfig::load(globalLayer.c_str(),settings,error)&&settings[10].mode==LayerBlend::Mode::Multiply,"root-global archived settings seed new per-level XML after loose folder retirement");
    std::filesystem::remove_all(root); // Only the exact unique fixture directory created above.
    std::cout<<checks<<" per-level layer checks passed\n";
}
