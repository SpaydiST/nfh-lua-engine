#include "diagnostic_actions.hpp"
#include <cassert>
#include <filesystem>
#include <iostream>
#include <set>

#ifdef NDEBUG
#error Menu verification needs assertions.
#endif

namespace {
using namespace nfh::rebuild;
using Kind=DiagnosticActionKind;
using Path=std::filesystem::path;

// The Win32 popup selects a row and advances via the ordinary session tick.
// No direct door, item, inventory, actor or result changes in these replays.
struct Menu {
    RunSession s;
    explicit Menu(const Path& data,const std::string& stage) : s(data,true) {
        assert(diagnosticActions(s).empty());
        open(stage);
    }
    void open(const std::string& stage) {
        assert(s.openStage(stage)==OpenStage::opened);
        assert(s.startupPending() && diagnosticActions(s).empty());
        until(stage=="level_peep"?33:56);
        assert(!s.startupPending() && diagnosticInventory(s)=="Inventory: empty");
    }
    void until(unsigned frame) {
        while(s.sceneFrame()<frame)tick();
        assert(s.sceneFrame()==frame);
    }
    void tick() {
        const auto f=s.sceneFrame();
        assert(!s.terminalReport());
        s.advanceScene();
        assert(s.sceneFrame()==f+1);
    }
    std::optional<DiagnosticAction> find(Kind kind,std::string_view target,std::string_view item={}) const {
        const auto trace=s.trace().size();
        const auto f=s.sceneFrame();
        std::optional<DiagnosticAction> match;
        std::set<std::string> labels;
        for(const auto& row:diagnosticActions(s)) {
            assert(row.room==s.actor()->room() && row.stage==s.data().activeId());
            assert(!row.label.empty() && labels.insert(row.label).second);
            if(row.kind==Kind::combine)assert(!row.item.empty() && s.heldItem(row.item)>0);
            if(row.kind==kind && row.target==target && row.item==item) {
                assert(!match);
                match=row;
            }
        }
        assert(trace==s.trace().size() && f==s.sceneFrame());
        return match;
    }
    void choose(Kind kind,std::string_view target,std::string_view item={}) {
        const auto row=find(kind,target,item);
        if(!row) {
            std::cerr<<s.data().activeId()<<" frame "<<s.sceneFrame()<<" room "<<s.actor()->room()
                     <<" missing "<<target<<" "<<item<<"; "<<diagnosticInventory(s)<<"\n";
            for(const auto& a:diagnosticActions(s))std::cerr<<"  "<<a.label<<"\n";
        }
        assert(row && dispatchDiagnosticAction(s,*row));
        assert(diagnosticActions(s).empty() && !dispatchDiagnosticAction(s,*row));
        const auto pending=[&] {
            return s.doorCommandPending() || s.arkCommandPending() || s.hideCommandPending() ||
                   s.combineCommandPending() || (s.actor() && s.actor()->target().has_value());
        };
        assert(pending());
        for(unsigned n=0;n<800 && pending();++n)tick();
        assert(!pending() && !s.terminalReport() && !dispatchDiagnosticAction(s,*row));
        if(kind==Kind::route)assert(s.actor()->room()==row->destination);
        if(kind==Kind::take || kind==Kind::combine || kind==Kind::antenna)assert(!find(kind,target,item));
    }
    void travel(std::string_view destination) {
        for(const auto& row:diagnosticActions(s))if(row.kind==Kind::route && row.destination==destination) {
            choose(Kind::route,row.target);
            return;
        }
        std::cerr<<"Missing route to "<<destination<<" at frame "<<s.sceneFrame()<<"\n";
        for(const auto& a:diagnosticActions(s))std::cerr<<"  "<<a.label<<"\n";
        assert(false);
    }
    void win(unsigned frame,int quota) {
        until(frame);
        const auto* report=s.terminalReport();
        assert(report && report->notice.won && report->notice.frame==frame && report->notice.quota==quota &&
               report->notice.distinctTricks==4 && diagnosticActions(s).empty());
        std::cout<<"ACTIONS_WIN "<<s.data().activeId()<<" frame="<<frame<<" quota="<<quota<<" tricks=4\n";
    }
};

void peep(const Path& data) {
    Menu m(data,"level_peep");
    m.choose(Kind::route,"room3/room2");m.choose(Kind::route,"room2/room1");
    assert(!m.find(Kind::combine,"kit/binoculars","superglue"));
    m.choose(Kind::route,"room1/room4");m.choose(Kind::route,"fro/anc");
    m.choose(Kind::take,"anc/ark");
    assert(m.s.sceneFrame()==347 && diagnosticInventory(m.s)=="Inventory: egg, fartbag, superglue");
    assert(!m.find(Kind::combine,"lir/sofa","fartbag"));
    while(m.s.sceneFrame()<1000 && m.s.stockNeighbor()->actor.room!="room1")m.tick();
    m.choose(Kind::route,"anc/lir");m.choose(Kind::combine,"lir/sofa","fartbag");
    m.choose(Kind::antenna,"lir/tv");m.choose(Kind::route,"lir/anc");
    // Authored room route despite the default object action being 'end'.
    m.choose(Kind::route,"anc/fro");assert(m.s.sceneFrame()==573);
    m.choose(Kind::approach,"room4/room1");
    m.until(786);assert(m.s.stockNeighbor()->actor.room=="lir");
    m.choose(Kind::route,"room4/room1");m.choose(Kind::route,"room1/kit");
    m.choose(Kind::combine,"kit/microwave","egg");m.choose(Kind::route,"kit/room1");
    m.choose(Kind::combine,"kit/binoculars","superglue");m.choose(Kind::route,"room1/room2");
    assert(m.s.sceneFrame()==1087 && diagnosticInventory(m.s)=="Inventory: empty");
    m.win(1697,97);
}

void playMail(const Path& data) {
    Menu m(data,"level_mail");
    assert(!m.find(Kind::combine,"anc/mum","marker"));
    const auto old=m.find(Kind::take,"anc/ark");
    assert(old);
    m.tick();assert(!dispatchDiagnosticAction(m.s,*old));
    m.open("level_mail");
    assert(m.s.sceneFrame()==old->frame && !dispatchDiagnosticAction(m.s,*old));
    assert(m.s.inspectRoom("kit") && diagnosticActions(m.s).empty() && m.s.inspectRoom("anc"));
    m.choose(Kind::take,"anc/ark");
    assert(diagnosticInventory(m.s)=="Inventory: boom, marker, mousetrap");
    const auto row=m.find(Kind::combine,"anc/mailbox","mousetrap");
    assert(row);
    auto forged=*row;forged.item="marker";
    assert(!dispatchDiagnosticAction(m.s,forged));
    m.choose(Kind::combine,"anc/mailbox","mousetrap");m.choose(Kind::combine,"anc/mum","marker");
    m.choose(Kind::hide,"anc/wardrobe");
    assert(diagnosticActions(m.s).size()==1 && m.find(Kind::leave,"anc/wardrobe"));
    m.until(513);m.choose(Kind::leave,"anc/wardrobe");m.travel("kit");
    assert(!m.find(Kind::combine,"kit/microwave","egg"));
    m.choose(Kind::take,"kit/fridge");m.choose(Kind::combine,"kit/microwave","egg");
    m.choose(Kind::combine,"kit/candlebox","boom");m.travel("lir");
    m.win(1079,71);
}

void sofa(const Path& data) {
    Menu m(data,"level_sofa");
    m.travel("toi");m.choose(Kind::take,"toi/firstaid");m.choose(Kind::take,"toi/paperbracket");
    m.choose(Kind::combine,"toi/toilet","toiletpaper");
    m.travel("anc");m.travel("lir");
    assert(!m.find(Kind::combine,"lir/sofa","saw"));
    m.choose(Kind::antenna,"lir/tv");m.travel("anc");m.travel("kit");
    m.choose(Kind::combine,"kit/beer","laxative");m.travel("anc");
    m.choose(Kind::hide,"anc/wardrobe");
    m.win(1312,59);
}
} // namespace

int main(int argc,char** argv) {
    if(argc!=2)return 2;
    const Path data(argv[1]);
    peep(data);playMail(data);sofa(data);
}
