#define NOMINMAX
#include "ModStorage.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>

static unsigned checks;
static void check(bool value,const char* message) {
    ++checks;if(!value) { std::cerr<<message<<'\n';std::exit(1); }
}
static std::string read(const std::wstring& file) {
    std::ifstream input(std::filesystem::path(file),std::ios::binary);
    return {std::istreambuf_iterator<char>(input),std::istreambuf_iterator<char>()};
}
int main() {
    check(ModStorage::legacyRoot(L"C:\\Games\\Test\\bin\\game.exe")==L"C:\\Games\\Test\\data\\modloader","bin uses the game data root");
    check(ModStorage::legacyRoot(L"C:\\Games\\Test\\BIN\\game.exe")==L"C:\\Games\\Test\\data\\modloader","bin name is case insensitive");
    check(ModStorage::legacyRoot(L"C:\\Games\\Test\\game.exe")==L"C:\\Games\\Test\\data\\modloader","generic EXE supports a sibling data folder");
    check(ModStorage::dataRoot(L"C:\\Games\\Test\\bin84\\game.exe")==L"C:\\Games\\Test\\data","bin84 shares the data folder beside it");
    check(ModStorage::dataRoot(L"C:\\Games\\Test\\Bin_2\\game.exe")==L"C:\\Games\\Test\\data","bin_2 shares the data folder beside it");
    check(ModStorage::dataRoot(L"C:\\Games\\Test\\binary\\game.exe")==L"C:\\Games\\Test\\binary\\data","other names keep a sibling data folder");
    for(const auto& name:{L"level_peep",L"level_DIY",L"custom-42"})check(ModStorage::levelName(name),"valid level identifier");
    for(const auto& name:{L"",L"..",L"../outside",L"CON",L"com1",L"LPT0",L"nul",L"level/peep"})check(!ModStorage::levelName(name),"unsafe level identifier refused");
    wchar_t temporary[MAX_PATH]{},unique[MAX_PATH]{};
    check(GetTempPathW(MAX_PATH,temporary)&&GetTempFileNameW(temporary,L"MDS",0,unique),"unique temp path");
    check(DeleteFileW(unique)!=FALSE,"remove only the generated temp file");
    const std::wstring root=unique,oldFile=root+L"\\old\\file.xml",newFile=root+L"\\data\\modloader\\level_peep\\99Layer.xml";
    check(ModStorage::createOnce(oldFile,"original"),"create nested original");
    check(ModStorage::migrateFile(oldFile,newFile),"migrate to central folder");
    check(read(newFile)=="original"&&read(oldFile)=="original","migration preserves exact source and target bytes");
    check(ModStorage::createOnce(newFile,"different")&&read(newFile)=="original","default generation preserves custom files");
    const auto alternate=root+L"\\other.xml";
    check(ModStorage::createOnce(alternate,"other")&&ModStorage::migrateFile(alternate,newFile)&&read(newFile)=="original","new destination wins over legacy data");
    check(!ModStorage::ensureDirectory(oldFile+L"\\child"),"a file cannot become a directory");
    check(!ModStorage::migrateFile(oldFile,oldFile+L"\\child"),"blocked destination fails safely");
    check(ModStorage::ensureDirectory(root+L"\\bin84\\data"),"create own data folder");
    check(ModStorage::dataRoot(root+L"\\bin84\\game.exe")==root+L"\\bin84\\data","bin84 with its own data folder keeps it");
    std::filesystem::remove_all(root); // Exact directory created above, never derived from user data.
    std::cout<<checks<<" storage checks passed\n";
}
