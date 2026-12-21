#include "showcase_campaign.hpp"
#include "../rebuild_bnd/bnd.hpp"
#include "../rebuild_integration/campaign_catalog.hpp"

#include <array>
#include <chrono>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace {
namespace rp=nfh::b84::rebuild;
namespace tk=rp::stage_tick;
namespace jobs=rp::timing;
namespace cfg=nfh84::config;
namespace fs=std::filesystem;
using nfh84::rules::Mode;

void require(bool ok,const char* expression,int line) {
    if (!ok) throw std::runtime_error(std::to_string(line) + ": " + expression);
}
#define CHECK(...) require(static_cast<bool>(__VA_ARGS__),#__VA_ARGS__,__LINE__)

class Scratch final {
public:
    Scratch() {
        const auto token=std::chrono::steady_clock::now().time_since_epoch().count();
        for (unsigned i=0;i<32;++i) {
            path=fs::temp_directory_path()/("nfh84-showcase-campaign-"+std::to_string(token)+"-"+std::to_string(i));
            if (fs::create_directory(path)) return;
        }
        throw std::runtime_error("Cannot create isolated campaign test directory");
    }
    ~Scratch() { std::error_code ec;fs::remove_all(path,ec); }
    Scratch(const Scratch&)=delete;
    Scratch& operator=(const Scratch&)=delete;
    fs::path path;
};

void write(const fs::path& path,std::string_view text) {
    std::ofstream out(path,std::ios::binary);
    out.write(text.data(),static_cast<std::streamsize>(text.size()));
    out.close();
    CHECK(out);
}
std::string read(const fs::path& path) {
    std::ifstream in(path,std::ios::binary);
    CHECK(in);
    return {std::istreambuf_iterator<char>(in),std::istreambuf_iterator<char>()};
}

class ReactionComplete final : public jobs::ActorJob {
public:
    explicit ReactionComplete(std::function<void()> finish):finish_(std::move(finish)) {}
    jobs::Step run(jobs::ActorJobQueue&,jobs::TimingHost&) override { finish_(); return jobs::Step::complete; }
private:
    std::function<void()> finish_;
};

class Fixture final : public tk::TickHost {
public:
    explicit Fixture(rp::ShowcaseCampaign& campaign):campaign_(campaign) {}
    std::optional<rp::StageTerminalPresence> pair=rp::StageTerminalPresence{{"fro",0x20},{"lir",0x20},false};
    std::function<void(const rp::StageGameOverNotice&)> notice;
    tk::WorldTick world;
    std::size_t notices{};

    std::int32_t evaluate_terminal_mode(tk::WorldTick& w,std::int32_t previous) override {
        return campaign_.evaluate(w,previous,pair);
    }
    void on_terminal_mode_changed(tk::WorldTick& w,std::int32_t mode) override {
        CHECK(campaign_.onModeChanged(w,mode,[&](const auto& value) {
            ++notices;
            if (notice) notice(value);
        }));
    }
    jobs::Name name(jobs::EntityId) const override { return {}; }
    jobs::Name animation(jobs::EntityId) const override { return {}; }
    void set_animation(jobs::EntityId,const jobs::Name&) override {}
    void emit_animation(const jobs::AnimationActivation&) override {}
    std::optional<rp::GateObject> find_object(const jobs::Name&) const override { return {}; }
    std::optional<rp::RoomId> find_room(const jobs::Name&) const override { return {}; }
    std::int32_t hotspot_x(const rp::GateObject&,const jobs::Name&) const override { return 0; }
    jobs::Point progress_anchor(jobs::EntityId) const override { return {}; }
    void emit_progress(const jobs::ProgressUpdate&) override {}
    bool route_behavior(tk::WorldTick&,jobs::EntityId,const jobs::Name&,const jobs::Name&,std::uint32_t) override { return false; }
private:
    rp::ShowcaseCampaign& campaign_;
};

using Trick=std::pair<std::string_view,std::int32_t>;
struct ShowcaseCase {
    std::string_view key, alias;
    std::array<Trick,4> trips;
    std::int32_t quota;
    rp::LevelState rank;
    bool neighborFirst;
};
constexpr ShowcaseCase peep{"level_peep","level13",{{{"kit/binoculars_glue",30},{"lir/sofa_fartbag",25},
    {"lir/twistedantenna",20},{"kit/microwavedirty",16}}},91,rp::LevelState::perfect,true};
constexpr ShowcaseCase sofa{"level_sofa","level01",{{{"kit/microwavedirty",10},{"toi/toiletstuffed",10},
    {"kit/laxativebeer",18},{"lir/sofa_broken",25}}},63,rp::LevelState::finished,false};
constexpr ShowcaseCase mail{"level_mail","level01",{{{"anc/mum_smeared",10},{"kit/microwavedirty",10},
    {"anc/mailbox_trap",20},{"kit/candlebox_boom",25}}},65,rp::LevelState::finished,false};

const rp::Level& level(const rp::ShowcaseCampaign& campaign,std::string_view id) {
    for (const auto& l : campaign.catalog().levels) if (l.name==id) return l;
    throw std::logic_error("Missing campaign level");
}
rp::SetState group(const rp::ShowcaseCampaign& campaign,std::string_view id) {
    for (const auto& s : campaign.catalog().sets) if (s.name==id) return s.state;
    throw std::logic_error("Missing campaign group");
}

// Component driver: observation events are fixtures, not a gameplay replay.
// Real archive determines trick values, time, target, reachable, and order of
// stock actor records relevant to these callbacks.
void finish(rp::ShowcaseCampaign& campaign,const ShowcaseCase& item,const fs::path& dir,
            bool combo=false,bool caught=false,bool belowBest=false) {
    Fixture h(campaign);
    const auto oldLevel=level(campaign,item.key);
    const auto* layout=campaign.layout(item.key);
    CHECK(layout && layout->alias==item.alias);
    CHECK(campaign.begin(h.world,item.key));
    CHECK(h.world.timers().limit==3600 && h.world.timers().elapsed==0);
    CHECK(campaign.activeStage()==item.key && campaign.report()==nullptr);
    auto* scorer=campaign.scorer(h.world);
    CHECK(scorer && scorer->distinctCount()==0 && scorer->score().progress==0);
    tk::WorldTick unrelated;
    unrelated.timers().elapsed=7;
    CHECK(!campaign.scorer(unrelated) && !campaign.end(unrelated));
    CHECK(!campaign.begin(unrelated,"level_mail") && unrelated.timers().elapsed==7);
    CHECK(!campaign.onModeChanged(unrelated,5));
    CHECK(!campaign.onModeChanged(h.world,5));

    auto masks=std::array<bool,2>{};
    bool foundAny=false;
    for (const auto& room : layout->rooms) for (const auto& p : room.placements) {
        if (p.kind!=cfg::Placement::Kind::actor || (p.name!="neighbor" && p.name!="woody")) continue;
        const bool n=p.name=="neighbor";
        CHECK(!masks[n]); masks[n]=true;
        if (!foundAny) CHECK(n==item.neighborFirst);
        foundAny=true;
        auto a=std::make_shared<tk::TickActor>(n?1:2);
        if (n) {
            a->jobs.push(std::make_shared<ReactionComplete>([&]{
                // First three completed reactions were observed earlier. The
                // last arrives inside the current actor job/update boundary.
                const auto award=scorer->recordReaction({item.trips[3].first,false});
                CHECK(award && award->base==item.trips[3].second);
                scorer->markResultDirty();
            }));
        }
        h.world.append_actor(a);
    }
    CHECK(masks[0] && masks[1]);
    for (std::size_t i=0;i<3;++i) {
        const auto result=scorer->recordReaction({item.trips[i].first,combo && i==0});
        CHECK(result && result->base==item.trips[i].second && result->first);
    }
    CHECK(scorer->distinctCount()==3);
    if (caught) h.pair->neighbor.room=h.pair->woody.room; // terminal observation at first actor
    const auto previousDisk=fs::exists(dir/rp::UserData::filename) ? read(dir/rp::UserData::filename) : std::string{};
    h.notice=[&](const auto& event) {
        CHECK(event.mode==(caught?Mode::caught:Mode::won));
        CHECK(event.won==!caught && event.distinctTricks==4);
        CHECK(event.quota==item.quota+(combo?3:0));
        CHECK(event.elapsed==((caught || item.neighborFirst)?0u:1u));
        CHECK(event.frame==((caught || item.neighborFirst)?1u:2u));
        CHECK(level(campaign,item.key).quota==oldLevel.quota);
        if (previousDisk.empty()) CHECK(!fs::exists(dir/rp::UserData::filename));
        else CHECK(read(dir/rp::UserData::filename)==previousDisk);
    };
    CHECK(h.world.mark_level_ready(h));
    h.world.advance(h);
    if (!caught && !item.neighborFirst) {
        CHECK(h.world.mode()==0 && h.notices==0 && scorer->score().dirty);
        h.world.advance(h);
    }
    CHECK(h.notices==1 && campaign.report());
    const auto* report=campaign.report();
    if (caught || belowBest) {
        CHECK(report->save==rp::StageSaveStatus::not_needed);
        CHECK(level(campaign,item.key).quota==oldLevel.quota && level(campaign,item.key).state==oldLevel.state);
        if (caught) CHECK(!report->profileResult);
        else CHECK(report->profileResult==rp::ApplyWorldResult::below_best);
        if (previousDisk.empty()) CHECK(!fs::exists(dir/rp::UserData::filename));
        else CHECK(read(dir/rp::UserData::filename)==previousDisk);
    } else {
        CHECK(report->save==rp::StageSaveStatus::written && report->profileResult==rp::ApplyWorldResult::applied);
        const auto l=level(campaign,item.key);
        CHECK(l.state==item.rank && l.quota==item.quota+(combo?3:0) && l.score==4);
    }
    CHECK(!campaign.onModeChanged(h.world,h.world.mode()));
    CHECK(campaign.end(h.world) && !campaign.report() && campaign.activeStage().empty());
}

void verify(const fs::path& path) {
    const auto archive=nfh::bnd::Archive::open(path);
    const Scratch temp;
    const auto originalName=temp.path/"userdata.ngh";
    write(originalName,"original must remain isolated");
    auto campaign=rp::ShowcaseCampaign::fromArchive(archive,temp.path);
    using Access=rp::ShowcaseStageAccess;
    CHECK(campaign.catalog().levels.size()==3 && campaign.catalog().sets.size()==4);
    for (const auto id : {peep.key,sofa.key,mail.key}) {
        const auto& l=level(campaign,id);
        CHECK(l.name==id && l.set=="set01" && l.state==rp::LevelState::playable);
        CHECK(l.reachable==4 && l.minquota==50 && l.time==3600);
        CHECK(campaign.availability(id)==Access::available);
    }
    CHECK(archive.contains("tutorial_1/level.xml"));
    for (const auto id : {"tutorial_1","level_barbecue","level01","level13","LEVEL_PEEP","set02"}) {
        tk::WorldTick unknown;
        unknown.timers().limit=123;
        CHECK(campaign.availability(id)==Access::unknown_catalog_key && !campaign.layout(id));
        CHECK(!campaign.begin(unknown,id) && unknown.timers().limit==123);
    }
    // Mail can open first; a synthetic catch does not create even the rebuilt save.
    tk::WorldTick neverReady;
    CHECK(campaign.begin(neverReady,mail.key,false) && neverReady.timers().limit==0);
    CHECK(campaign.end(neverReady) && !fs::exists(temp.path/rp::UserData::filename));
    finish(campaign,mail,temp.path,false,true);
    CHECK(!fs::exists(temp.path/rp::UserData::filename));
    finish(campaign,mail,temp.path);
    CHECK(group(campaign,"set02")==rp::SetState::locked);
    finish(campaign,peep,temp.path,true);
    CHECK(group(campaign,"set02")==rp::SetState::playable && group(campaign,"set03")==rp::SetState::locked);
    finish(campaign,sofa,temp.path);
    CHECK(group(campaign,"set01")==rp::SetState::bronze);
    CHECK(group(campaign,"set02")==rp::SetState::gold && group(campaign,"set03")==rp::SetState::playable);
    finish(campaign,peep,temp.path,false,false,true); // 91 does not replace previous 94
    finish(campaign,mail,temp.path,false,true); // losing replay preserves finished rank and bytes
    auto restart=rp::ShowcaseCampaign::fromArchive(archive,temp.path);
    CHECK(level(restart,peep.key).quota==94 && level(restart,peep.key).state==rp::LevelState::perfect);
    CHECK(level(restart,sofa.key).quota==63 && level(restart,sofa.key).state==rp::LevelState::finished);
    CHECK(level(restart,mail.key).quota==65 && level(restart,mail.key).state==rp::LevelState::finished);
    for (const auto id : {peep.key,sofa.key,mail.key}) CHECK(restart.availability(id)==Access::available);
    CHECK(read(originalName)=="original must remain isolated");

    // Real archive baseline is all playable; test both overlay lock cases by
    // constructing rebuilt profile XML only in this isolated temp directory.
    const auto bytes=archive.read("leveldata.xml");
    rp::UserData overrides(nfh::rebuild::readCampaignCatalog(std::string(bytes.begin(),bytes.end())));
    overrides.readXml("<userdata schema='1'><levelset name='set01' state='locked'/><level name='level_sofa' state='finished' score='4' quota='63'/></userdata>");
    overrides.save(temp.path);
    auto locked=rp::ShowcaseCampaign::fromArchive(archive,temp.path);
    CHECK(locked.availability(sofa.key)==Access::locked_set && level(locked,sofa.key).state==rp::LevelState::finished);
    CHECK(!locked.begin(neverReady,sofa.key));
    overrides.readXml("<userdata schema='1'><level name='level_sofa' state='locked' score='0' quota='0'/></userdata>");
    overrides.save(temp.path);
    auto partial=rp::ShowcaseCampaign::fromArchive(archive,temp.path);
    CHECK(partial.availability(sofa.key)==Access::locked_stage && !partial.begin(neverReady,sofa.key));
    CHECK(partial.availability(mail.key)==Access::available);
    write(temp.path/rp::UserData::filename,"malformed rebuilt profile");
    try {
        (void)rp::ShowcaseCampaign::fromArchive(archive,temp.path);
        throw std::logic_error("malformed profile should reject");
    } catch (const rp::UserDataError&) {}
    CHECK(read(temp.path/rp::UserData::filename)=="malformed rebuilt profile");
    CHECK(read(originalName)=="original must remain isolated");
}
}

int main(int argc,char** argv) {
    if (argc!=2) {std::cerr<<"Usage: nfh84_showcase_campaign_test /path/to/Showcase/gamedata.bnd\n";return 2;}
    try {
        verify(argv[1]);
        std::cout<<"SHOWCASE_CAMPAIGN_OK archive_keys=3 actor_order=3 save_reopen overlay_lock no_native_save; component only\n";
        return 0;
    } catch (const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
}
