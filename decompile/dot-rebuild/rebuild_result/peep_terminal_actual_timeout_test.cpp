#include "../rebuild_host/run_session.hpp"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
namespace fs=std::filesystem;
namespace host=nfh::rebuild;
namespace r=nfh::b84::rebuild;
namespace rules=nfh84::rules;

void require(bool ok,const char* expression,int line) {
    if (!ok) throw std::runtime_error(std::to_string(line)+": "+expression);
}
#define CHECK(...) require((__VA_ARGS__),#__VA_ARGS__,__LINE__)

class TestProfile {
public:
    TestProfile() {
        const auto token=std::chrono::steady_clock::now().time_since_epoch().count();
        for(unsigned i=0;i!=32;++i) {
            path=fs::temp_directory_path()/("nfh84-live-timeout-"+std::to_string(token)+"-"+std::to_string(i));
            if(fs::create_directory(path))return;
        }
        throw std::runtime_error("could not create isolated test profile directory");
    }
    ~TestProfile() {std::error_code ec;fs::remove_all(path,ec);}
    TestProfile(const TestProfile&)=delete;
    TestProfile& operator=(const TestProfile&)=delete;
    fs::path path;
};
}

int main(int argc,char** argv) {
    if(argc!=2)return 2;
    try {
        TestProfile profile;
        const auto old=profile.path/"userdata.ngh";
        {std::ofstream marker(old);marker<<"original-profile-sentinel";}
        host::RunSession play(fs::path(argv[1]),true,profile.path);
        CHECK(play.openStage("level_peep")==host::OpenStage::opened);
        // No debug interactions: Woody remains at his real safe spawn in
        // room3; only normal actor timelines and the world clock advance.
        for(unsigned i=0;i<3601 && !play.terminalReport();++i)play.advanceScene();
        CHECK(play.sceneFrame()==3601 && !play.terminalReport());
        CHECK(play.actor() && play.actor()->room()=="room3");
        CHECK(play.stockNeighbor() && play.stockNeighbor()->count==0 && play.stockNeighbor()->points==0);
        play.advanceScene();
        const auto* report=play.terminalReport();
        CHECK(report && report->notice.mode==rules::Mode::timeout && !report->notice.won);
        CHECK(report->notice.elapsed==3601 && report->notice.frame==3602);
        CHECK(report->notice.quota==0 && report->notice.distinctTricks==0 && !report->profileResult);
        CHECK(report->save==r::PeepSaveStatus::not_needed && !fs::exists(profile.path/r::UserData::filename));
        CHECK(!play.advanceScene() && play.sceneFrame()==3602 && !play.clickWalk({400,420}));
        std::ifstream marker(old);
        std::string text; marker>>text;
        CHECK(text=="original-profile-sentinel");
        marker.close();
        // Reload actual same level unfreezes the host and restores fresh
        // actor placement without writing a profile entry for the loss.
        CHECK(play.openStage("level_peep")==host::OpenStage::opened);
        CHECK(!play.terminalReport() && play.sceneFrame()==0);
        play.advanceScene();
        CHECK(play.sceneFrame()==1 && !play.terminalReport());
        // A corrupt rebuilt save is rejected by enforced host open, not
        // silently overwritten by activating a new profile.
        const auto rebuilt=profile.path/r::UserData::filename;
        {std::ofstream bad(rebuilt);bad<<"malformed-rebuilt-save";}
        CHECK(play.openStage("level_peep")==host::OpenStage::invalid_resources);
        std::ifstream corrupt(rebuilt);
        corrupt>>text;
        CHECK(text=="malformed-rebuilt-save");
        std::cout<<"REAL_PEEP_STRICT_TIMEOUT_OK clock=3601 frame=3602 on real spawn, no save on timeout, restart, corrupt save untouched\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr<<e.what()<<'\n';
        return 1;
    }
}
