#include "UserData.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"

#include <filesystem>
#include <iostream>
#include <string>

namespace {
int importProfile(const std::filesystem::path& data, const std::filesystem::path& original,
                  const std::filesystem::path& separateOutput) {
    try {
        const auto catalogBytes=nfh::bnd::Archive::open(data/"gamedata.bnd").read("leveldata.xml");
        const std::string nativeCatalog(catalogBytes.begin(),catalogBytes.end());
        const auto catalog=nfh::rebuild::readCampaignCatalog(nativeCatalog);
        nfh::b84::rebuild::UserData profile(catalog);
        profile.importBuild84Profile(original,separateOutput);
        std::cout<<"Imported into userdata.rebuild.xml. The original profile was not changed.\n";
        return 0;
    } catch(const std::exception& e) {
        std::cerr<<"No import: "<<e.what()<<'\n';
        return 1;
    }
}
}
#ifdef _WIN32
int wmain(int argc,wchar_t* argv[]) {
#else
int main(int argc,char* argv[]) {
#endif
    if(argc!=4){
        std::cerr<<"Usage: nfh84_import_profile DATA_DIRECTORY ORIGINAL_NGH REBUILT_PROFILE_DIRECTORY\n"
                 <<"Use an existing, separate destination directory without a rebuilt save.\n";
        return 2;
    }
    return importProfile(argv[1],argv[2],argv[3]);
}
