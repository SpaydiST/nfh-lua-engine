#include "mail_runtime.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>
#include <map>
#include <utility>

namespace {
using namespace nfh84::mail;
using namespace std::string_view_literals;
using Job=jt::ActorJobQueue::Job;
using Step=jt::Step;
using N=NoticeKind;
constexpr jt::EntityId actorId=1;

jt::Name wide(const std::optional<std::string>& s) {
    return s ? jt::Name(std::u16string(s->begin(),s->end())) : std::nullopt;
}
class Fn final : public jt::ActorJob {
public:
    using F=std::function<Step(jt::ActorJobQueue&,jt::TimingHost&)>;
    explicit Fn(F f):fn_(std::move(f)){}
    Step run(jt::ActorJobQueue& q,jt::TimingHost& h) override {return fn_(q,h);}
private:
    F fn_;
};

struct TestScene final : Runtime, jt::TimingHost {
    struct Observed {unsigned frame; Notice notice;};
    std::map<std::string,Record,std::less<>> records;
    std::map<jt::EntityId,jt::Name> animations;
    std::vector<Observed> notices;
    std::vector<std::uint32_t> modes;
    std::optional<Identity> attached;
    const Profile& profile;
    std::string reached;
    bool badApproach=false, refuseShout=false, comboActive=false;
    bool leftInactiveMailbox=false;
    unsigned frame=0;
    int began=0,ended=0;

    explicit TestScene(const Profile& p):profile(p) {
        records.emplace("neighbor",Record{{actorId,0},true});
        records.emplace("kit/candlebox",Record{{2,0},false});
        records.emplace("kit/candlebox_boom",Record{{3,1},true});
        records.emplace("kit/cake",Record{{4,0},true});
        records.emplace("anc/mailbox",Record{{5,0},false});
        records.emplace("anc/mailbox_trap",Record{{6,1},true});
        records.emplace("toi/firstaid",Record{{7,0},true});
    }

    std::optional<Record> observe(std::string_view n) const override {
        const auto it=records.find(n);
        return it==records.end() ? std::nullopt : std::optional{it->second};
    }
    Job makeApproach(const ContactRequest& req) override {
        assert(req.actor==actorId && req.flags==1);
        return std::make_shared<Fn>([this,req,first=true](auto& q,auto& h) mutable {
            if(first) {
                first=false;
                if(attached) {
                    for(const auto& [key,record]:records)
                        if(record.identity==*attached) {
                            const auto* leave=profile.action(key,"leave","neighbor");
                            assert(leave);
                            auto leaveUse=makeUse({actorId,*attached,*leave});
                            assert(leaveUse);
                            leftInactiveMailbox=!record.active;
                            attached.reset();
                            q.queue_and_run_immediately(std::move(leaveUse),h);
                            break;
                        }
                    assert(!attached);
                }
                return Step::running;
            }
            if(!badApproach) reached=req.retainedTarget;
            return Step::complete;
        });
    }
    bool atContact(const ContactRequest& req) const override {return reached==req.retainedTarget;}
    std::shared_ptr<jt::UseTimingJob> makeUse(const UseRequest& req) override {
        assert(req.actor==actorId);
        const auto ent=observe(req.action.target);
        const auto& d=req.action.definition;
        const bool retainedLeave=d.name=="leave" && attached==std::optional<Identity>(req.target);
        assert(ent && (ent->active || retainedLeave) && ent->identity==req.target);
        if(refuseShout && d.name=="shout2") return {};
        if(req.action.target=="kit/candlebox_boom" || req.action.target=="kit/candlebox") assert(reached=="kit/candlebox");
        if(req.action.target=="kit/cake") assert(reached=="kit/cake");
        if(req.action.target=="anc/mailbox_trap" || req.action.target=="anc/mailbox") {
            assert(reached=="anc/mailbox");
            if(d.name!="enter") assert(attached==std::optional<Identity>(req.target));
        }
        if(req.action.target=="toi/firstaid") assert(reached=="toi/firstaid");
        const jt::ResolvedUsePhase phase{{{req.target.id,wide(d.actorBegin),wide(d.actorAfter),
            wide(d.objectBegin),wide(d.objectAfter),{}, {},req.action.logicDelay,0}},{}};
        return std::make_shared<jt::UseTimingJob>(req.actor,0,false,jt::JobTraits{0,2},
            [phase](bool){return phase;});
    }
    Job makeEnter(const UseRequest& req) override {
        auto use=makeUse(req);
        assert(use);
        return std::make_shared<Fn>([this,req,use](auto& q,auto& h) {
            const auto s=use->run(q,h);
            if(s==Step::complete) attached=req.target;
            return s;
        });
    }
    bool entered(const UseRequest& req) const override {return attached==std::optional<Identity>(req.target);}
    bool restore(const RestoreRequest& req) override {
        assert(req.layer==1 && req.actor==actorId);
        auto& outgoing=records.at(std::string(req.outgoing));
        auto& incoming=records.at(std::string(req.incoming));
        assert(outgoing.active && outgoing.identity==req.replaced && !incoming.active && incoming.identity==req.ordinary);
        outgoing.active=false;
        incoming.active=true;
        ++incoming.identity.incarnation;
        return true;
    }
    bool setMotionMode(jt::EntityId id,std::uint32_t mode) override {assert(id==actorId);modes.push_back(mode);return true;}
    std::optional<Combo> combo() const override {return Combo{comboActive,180};}
    void emit(const Notice& n) override {
        notices.push_back({frame,n});
        if(n.kind==N::extendCombo) {
            assert(n.numeric==180);
            comboActive=true;
        }
    }

    jt::Name name(jt::EntityId id) const override {
        for(const auto& [n,r]:records) if(r.identity.id==id) return wide(n);
        return {};
    }
    jt::Name animation(jt::EntityId id) const override {
        const auto it=animations.find(id);
        return it==animations.end() ? jt::Name{} : it->second;
    }
    void set_animation(jt::EntityId id,const jt::Name& a) override {animations[id]=a;}
    void emit_animation(const jt::AnimationActivation&) override {}
    std::optional<jt::EntityId> find_object(const jt::Name&) const override {return {};}
    jt::Point progress_anchor(jt::EntityId) const override {return {};}
    void emit_progress(const jt::ProgressUpdate&) override {}
    void insert_sorted(const jt::Name&,std::int32_t,std::uint32_t) override {assert(false);}
    void remove_first_by_name(const jt::Name&) override {}
    void send_behavior(const jt::Name&,const jt::Name&,const jt::Name&) override {assert(false);}
    void on_use_begin_phase(jt::EntityId) override {++began;}
    void on_use_end_phase(jt::EntityId) override {++ended;}

    unsigned event(N which,std::string_view what={}) const {
        for(const auto& e:notices)
            if(e.notice.kind==which && (what.empty() || e.notice.name==what))return e.frame;
        return 0;
    }
    void update(jt::ActorJobQueue& q) {++frame;q.update(*this);}
};
}

int main(int argc,char** argv) {
    if(argc!=2) return 2;
    const auto p=Profile::bind(nfh::bnd::Archive::open(argv[1]));
    assert(p);
    {
        TestScene scene(*p);
        ReactionScorer scorer(p->allAuthoredTricks());
        jt::ActorJobQueue q;
        auto stock=std::make_shared<StockScript>(*p,actorId,scene,scorer);
        q.push(stock);
        assert(scorer.score().progress==0);
        for(int i=0;i<800 && std::find(scene.modes.begin(),scene.modes.end(),0u)==scene.modes.end();++i)
            scene.update(q);
        assert(stock->fault()==Fault::none && scorer.distinctCount()==2 && scorer.score().progress==48 &&
               scorer.score().dirty);
        const auto candleAward=scene.event(N::award,"kit/candlebox_boom");
        assert(scene.event(N::useCompleted,"take") < scene.event(N::restored,"kit/candlebox") &&
               scene.event(N::restored,"kit/candlebox") < scene.event(N::useCompleted,"celebrate_boom") &&
               scene.event(N::useCompleted,"celebrate_boom") < candleAward &&
               candleAward < scene.event(N::useCompleted,"shout2"));
        const auto mouseAward=scene.event(N::award,"anc/mailbox_trap");
        const auto mouseNested=scene.event(N::useCompleted,"take_trap");
        assert(candleAward < scene.event(N::useCompleted,"search_mailbox") &&
               scene.event(N::useCompleted,"search_mailbox") < mouseAward &&
               mouseAward+17 < mouseNested && mouseNested < scene.event(N::useCompleted,"shout2_extra") &&
               scene.event(N::useCompleted,"shout2_extra") < scene.event(N::restored,"anc/mailbox"));
        assert(scene.modes.size()==2 && scene.modes[0]==2 && scene.modes[1]==0 && scene.leftInactiveMailbox);
    }
    {
        TestScene scene(*p);
        ReactionScorer scorer(p->allAuthoredTricks());
        jt::ActorJobQueue q;
        auto stock=std::make_shared<StockScript>(*p,actorId,scene,scorer);
        q.push(stock);
        bool replaced=false;
        for(int i=0;i<800 && stock->fault()==Fault::none;++i) {
            scene.update(q);
            if(scene.animation(6)==jt::Name{u"search_mailbox"} && !replaced) {
                ++scene.records.at("anc/mailbox_trap").identity.incarnation;
                replaced=true;
            }
        }
        assert(replaced && stock->fault()==Fault::staleReference && scorer.distinctCount()==1 &&
               scene.event(N::award,"anc/mailbox_trap")==0 && scene.event(N::useCompleted,"take_trap")==0 &&
               scene.event(N::restored,"anc/mailbox")==0);
    }
    for (bool refuseShout:{false,true}) {
        TestScene scene(*p);
        scene.badApproach=!refuseShout;
        scene.refuseShout=refuseShout;
        ReactionScorer scorer(p->allAuthoredTricks());
        jt::ActorJobQueue q;
        auto stock=std::make_shared<StockScript>(*p,actorId,scene,scorer);
        q.push(stock);
        for(int i=0;i<800 && stock->fault()==Fault::none;++i) scene.update(q);
        assert(stock->fault()==(refuseShout ? Fault::unresolvedUse : Fault::failedContact));
        assert(scorer.distinctCount()==0 && scorer.score().progress==0 && !scorer.score().dirty);
        if(!refuseShout) assert(scene.began==0);
        else assert(scene.event(N::useCompleted,"celebrate_boom")!=0);
    }
    std::cout << "MAIL_RUNTIME_OK shared_queue=1 earned_reaction_order=1 stale_denied=1 failed_arrival_denied=1\n";
}
