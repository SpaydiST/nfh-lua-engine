#include <windows.h>
#include "NeighborPathNsc.h"
#include "NeighborPathJson.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>

// Standalone tests for the routine.nsc reader: syntax, compilation to engine
// steps, and a small interpreter that replays the compiled steps with the same
// jump/condition rules as the game interpreter, so the *behaviour* (order of
// edits, tasks and jumps) is checked, not only the text.
namespace {
int checks=0,failures=0;
bool expect(bool condition,const char* label) {
    ++checks;
    if(!condition) { ++failures;std::cerr<<"FAIL: "<<label<<"\n"; }
    return condition;
}
using Step=NeighborPathXml::Step;
using K=NeighborPathXml::Kind;
std::wstring wide(const std::string& s) {
    if(s.empty())return {};
    int n=MultiByteToWideChar(CP_UTF8,0,s.data(),static_cast<int>(s.size()),nullptr,0);
    std::wstring out(static_cast<size_t>(n),L'\0');
    MultiByteToWideChar(CP_UTF8,0,s.data(),static_cast<int>(s.size()),out.data(),n);
    return out;
}
struct Result { bool ok=false;std::string error;std::vector<std::string> notes;NeighborPathXml::Config config; };
Result compile(const std::string& text,const wchar_t* level=L"level_peep") {
    Result r;r.ok=NeighborPathNsc::parse(text,level,r.config,r.error,&r.notes);return r;
}
std::string header(const char* level="level_peep") { return std::string("level \"")+level+"\"\n"; }
bool contains(const std::string& text,const std::string& part) { return text.find(part)!=text.npos; }
bool before(const std::string& text,const std::string& a,const std::string& b) {
    auto x=text.find(a),y=text.find(b);return x!=text.npos&&y!=text.npos&&x<y;
}

// Replays one actor's compiled program one "block" at a time.
struct Sim {
    const NeighborPathXml::Actor* actorPtr;
    const NeighborPathXml::Actor& A() const { return *actorPtr; }
    std::map<std::wstring,std::wstring> vars;
    std::set<std::wstring> active,here;std::set<std::wstring> actions;std::map<std::wstring,int> items;
    std::vector<std::wstring> jobs;bool completed=false;unsigned stopEntry=~0u;std::wstring lastCheckpoint,lastResume;
    explicit Sim(const NeighborPathXml::Actor& a):actorPtr(&a) {}
    std::wstring value(const std::wstring& v) {
        if(v==L"self")return L"neighbor";
        if(!v.empty()&&v[0]==L'$') { auto f=vars.find(v.substr(1));return f==vars.end()?L"":f->second; }
        return v;
    }
    bool condition(const Step& s) {
        if(s.ifVariable.empty())return true;
        auto f=vars.find(s.ifVariable);std::wstring left=f==vars.end()?L"0":f->second,right=value(s.equals);
        if(s.compare.empty()||s.compare==L"eq")return left==right;
        if(s.compare==L"ne")return left!=right;
        long a=wcstol(left.c_str(),nullptr,10),b=wcstol(right.c_str(),nullptr,10);
        return s.compare==L"lt"?a<b:s.compare==L"le"?a<=b:s.compare==L"gt"?a>b:a>=b;
    }
    std::wstring describe(const Step& s) {
        std::wstring text;
        switch(s.kind) {
        case K::Use:text=L"use "+value(s.object)+L" "+value(s.action)+(s.option?L" interruptible":L"");break;
        case K::Approach:text=L"approach "+value(s.object)+(s.enter?L"":L" noint");break;
        case K::Enter:text=L"enter "+value(s.object)+(s.alternative.empty()?L"":L" "+s.alternative);break;
        case K::Leave:text=L"leave "+value(s.object);break;
        case K::React:text=L"react "+value(s.object)+L" "+std::to_wstring(s.anger)+L" "+std::to_wstring(s.mode)+(s.action.empty()?L"":L" "+s.action+L"@"+s.source);break;
        case K::Replace:text=L"replace "+s.from+L" "+s.to;break;
        case K::Remove:text=L"remove "+value(s.object);break;
        case K::Place:text=L"place "+value(s.object)+L" "+s.room;break;
        case K::Event:text=L"event "+s.type+(s.type==L"notification"?L" "+s.name+L" "+s.source+L" "+s.target:L"");break;
        case K::Activity:text=L"think "+value(s.name)+(s.deferred?L" now":L"");break;
        case K::Speed:text=L"speed "+s.value+(s.deferred?L" deferred":L"");break;
        case K::Walk:text=L"walk "+value(s.room);break;
        case K::Move:text=L"move "+value(s.object)+L" "+s.room;break;
        case K::ObjectState:text=L"state "+value(s.object)+L" "+s.value;break;
        case K::Transfer:text=L"transfer "+s.type+L" "+value(s.object)+L" "+s.item;break;
        case K::Inventory:text=L"inventory "+s.actor+L" "+value(s.object)+L" "+s.value;break;
        case K::Sequence:text=std::wstring(L"sequence")+(s.option?L" interruptible":L"");break;
        default:text=L"?";
        }
        if(!s.children.empty()) {
            text+=L" {";
            for(const auto& c:s.children)text+=L" "+describe(c)+L";";
            text+=L" }";
        }
        return text;
    }
    void test(const Step& s) {
        const auto object=value(s.object);bool result=false;
        if(s.type==L"active")result=active.count(object)!=0;
        else if(s.type==L"variant")result=!active.count(object);
        else if(s.type==L"action")result=actions.count(object+L"|"+value(s.action))!=0;
        else if(s.type==L"at-object")result=here.count(object)!=0;
        else if(s.type==L"inventory") { vars[s.variable]=std::to_wstring(items[object]);return; }
        vars[s.variable]=result?L"1":L"0";
    }
    // Starts at the label with this entry (or at the label with this name).
    void run(size_t cursor) {
        jobs.clear();completed=false;stopEntry=~0u;bool first=true;
        for(unsigned budget=0;budget<5000;++budget) {
            if(cursor>=A().steps.size())return;
            const Step& s=A().steps[cursor];
            if(s.kind==K::Label) {
                if(!first&&(s.entry!=~0u||s.boundary)) { stopEntry=s.entry;return; }
                first=false;++cursor;continue;
            }
            first=false;
            if(!condition(s)) { ++cursor;continue; }
            switch(s.kind) {
            case K::Goto: {
                auto label=value(s.label);
                if(!s.label.empty()&&s.label[0]==L'$') {
                    unsigned n=static_cast<unsigned>(wcstoul(label.c_str(),nullptr,10));
                    auto it=std::find_if(A().steps.begin(),A().steps.end(),[&](const Step& x) { return x.kind==K::Label&&x.entry==n; });
                    label=it==A().steps.end()?L"s"+label:it->name;
                }
                auto found=A().labels.find(label);
                if(found==A().labels.end())return;
                const Step& dest=A().steps[found->second];
                if(dest.entry!=~0u) {
                    std::wstring state=vars[L"state"];
                    if(!s.checkpoint.empty())lastCheckpoint=value(s.checkpoint); else lastCheckpoint=vars[L"checkpoint"];
                    if(!s.resume.empty())lastResume=value(s.resume);
                    vars[L"checkpoint"]=lastCheckpoint;vars[L"state"]=std::to_wstring(dest.entry);
                }
                cursor=found->second;continue;
            }
            case K::Set:vars[s.variable]=value(s.value);break;
            case K::Add: {
                long v=wcstol(vars[s.variable].c_str(),nullptr,10);vars[s.variable]=std::to_wstring(v+wcstol(s.value.c_str(),nullptr,10));break;
            }
            case K::Select:vars[s.variable]=active.count(value(s.object))?value(s.object):value(s.alternative);break;
            case K::Test:test(s);break;
            case K::Complete:completed=true;return;
            default:jobs.push_back(describe(s));
            }
            ++cursor;
        }
    }
    size_t entryIndex(unsigned entry) const {
        for(size_t i=0;i<A().steps.size();++i)if(A().steps[i].kind==K::Label&&A().steps[i].entry==entry)return i;
        return A().steps.size();
    }
    // Runs the block of a step; returns the step the program selected next.
    unsigned block(unsigned step) {
        vars[L"state"]=std::to_wstring(step);
        run(entryIndex(step));return stopEntry;
    }
    std::wstring joined() const {
        std::wstring text;for(const auto& j:jobs)text+=(text.empty()?L"":L" | ")+j;return text;
    }
};
std::string fixture() {
    std::ifstream file("nsc-fixtures/level_peep.nsc",std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file),{});
}
void testPeepFixture() {
    const auto text=fixture();
    expect(!text.empty(),"fixture level_peep.nsc is readable");
    auto r=compile(text);
    if(!expect(r.ok,"Re:Neighbour level_peep routine compiles")) { std::cerr<<r.error<<'\n';return; }
    expect(r.config.actors[0].present&&r.config.actors[1].present,"both neighbours receive the routine");
    for(unsigned who=0;who<2;++who)for(unsigned n=0;n<=9;++n)
        expect(r.config.actors[who].labels.count(L"s"+std::to_wstring(n))==1,"every step 0..9 is a label for both neighbours");
    expect(!r.config.actors[0].labels.count(L"s1000")&&!r.config.actors[0].labels.count(L"s1001"),"animal noise steps are skipped");
    bool skipped=false;for(const auto& n:r.notes)skipped|=contains(n,"step 1000 skipped");
    expect(skipped,"skipped animal-noise steps are reported");
    expect(!r.config.actors[0].start.empty(),"variables get an initialization start path");
    for(unsigned who=0;who<2;++who) {
        const auto& actor=r.config.actors[who];
        Sim sim(actor);
        // Initialization: variables start at 0, then the schedule enters step 0.
        sim.vars[L"state"]=L"0";sim.vars[L"nsc_sit_count"]=L"7";
        sim.run(actor.labels.at(actor.start));
        expect(sim.vars[L"nsc_sit_count"]==L"0"&&sim.stopEntry==0,"start path clears variables and enters step 0");
        // Step 0 / 1: think, reset counter, walk to the sofa and sit (or fartbag variant).
        sim=Sim(actor);
        expect(sim.block(0)==2,"step 0 selects step 2");
        expect(sim.joined()==L"think sofa | approach lir/sofa { enter lir/sofa lir/sofa_fartbag; }","step 0 gives the sofa approach with the trick variant");
        expect(sim.lastCheckpoint==L"0","next_step keeps the current step as the return step");
        expect(sim.block(1)==2&&sim.joined()==L"think sofa | approach lir/sofa { enter lir/sofa lir/sofa_fartbag; }","step 1 is a copy of step 0");
        // Step 2: the sit counter. Sequence of tasks over six runs.
        sim=Sim(actor);sim.active={L"lir/sofa"};sim.vars[L"nsc_sit_count"]=L"0";
        std::vector<std::wstring> seen;std::vector<unsigned> nexts;
        for(unsigned i=0;i<5;++i) { nexts.push_back(sim.block(2));seen.push_back(sim.joined()); }
        expect(seen[0]==L"use lir/sofa sit"&&seen[1]==L"use lir/sofa sit_remo"&&seen[2]==L"use lir/sofa sit"
            &&seen[3]==L"use lir/sofa sit_remo"&&seen[4]==L"use lir/sofa sit","step 2 sits and rests in the original order");
        expect(nexts[0]==2&&nexts[1]==2&&nexts[2]==2&&nexts[3]==2&&nexts[4]==3,"step 2 goes to binoculars only after the fifth sit");
        expect(sim.vars[L"nsc_sit_count"]==L"5","the counter is edited before the next block");
        // Step 2 with the prank installed.
        sim=Sim(actor);sim.active={L"lir/sofa_fartbag"};
        expect(sim.block(2)==1,"prank on the sofa returns to step 1");
        expect(sim.joined()==L"event prank-start | use lir/sofa_fartbag surprise | react lir/sofa_fartbag 0 0 { leave lir/sofa_fartbag; } | replace lir/sofa_fartbag lir/sofa",
            "step 2 prank sequence: begin, surprise, trick with get_up, replace");
        // Step 3: binoculars.
        sim=Sim(actor);sim.active={L"kit/binoculars"};
        expect(sim.block(3)==4&&sim.joined()==L"think binoculars | approach kit/binoculars","step 3 walks to the binoculars");
        sim=Sim(actor);sim.active={L"kit/binoculars_glue"};
        expect(sim.block(3)==4&&sim.joined()==L"think binoculars | approach kit/binoculars","step 3 walks to glued binoculars too");
        sim=Sim(actor);
        expect(sim.block(3)==4&&sim.joined()==L"think binoculars | approach kit/window","step 3 falls back to the window");
        // Step 4.
        sim=Sim(actor);
        expect(sim.block(4)==5&&sim.joined()==L"use kit/window peep_no_binoculars","step 4 without binoculars");
        sim=Sim(actor);sim.active={L"kit/binoculars"};
        expect(sim.block(4)==5&&sim.joined()==L"use kit/binoculars peep","step 4 with binoculars");
        sim=Sim(actor);sim.active={L"kit/binoculars",L"kit/binoculars_glue"};
        expect(sim.block(4)==5&&sim.joined()==L"event prank-start | use kit/binoculars_glue peep_glue | react kit/binoculars_glue 2 0 | remove kit/binoculars_glue",
            "step 4 glue prank shouts in direction 2");
        // Step 5, 6.
        sim=Sim(actor);
        expect(sim.block(5)==6&&sim.joined()==L"think sofa | walk lir","step 5 walks to the living room");
        sim=Sim(actor);sim.active={L"lir/tv"};
        expect(sim.block(6)==1&&sim.joined().empty(),"step 6 returns to the sofa while the television is fine");
        sim=Sim(actor);sim.active={L"lir/twistedantenna"};
        expect(sim.block(6)==7&&sim.joined()==L"use neighbor discover3","step 6 reacts to the twisted antenna");
        // Step 7, 8.
        sim=Sim(actor);
        expect(sim.block(7)==8&&sim.joined()==L"think shout | speed run deferred | approach lir/twistedantenna | speed walk deferred","step 7 runs to the antenna");
        sim=Sim(actor);sim.actions={L"lir/twistedantenna|repair"};
        expect(sim.block(8)==1,"step 8 returns to the sofa");
        expect(sim.joined()==L"event prank-start | react lir/twistedantenna 0 0 | use lir/twistedantenna repair | replace lir/twistedantenna lir/tv",
            "step 8 trick, repair and the television returns");
        sim=Sim(actor);sim.actions={L"lir/twistedantenna|clean"};
        sim.block(8);
        expect(sim.joined().find(L"use lir/twistedantenna clean")!=std::wstring::npos,"step 8 cleans when repair is unavailable");
        // Step 9.
        sim=Sim(actor);sim.block(9);
        expect(sim.joined()==L"event finish"&&sim.completed,"step 9 finishes the episode");
    }
}
void testSyntaxAndErrors() {
    auto bad=[&](const std::string& text,const char* part,const char* label) {
        auto r=compile(text);
        if(expect(!r.ok,label))expect(contains(r.error,part),label);
        if(r.ok||!contains(r.error,part))std::cerr<<"  got: "<<r.error<<'\n';
    };
    bad(header()+"step 0:\n\tthink(\"a\")\n","tabs","tabs are rejected");
    bad(header()+"step 0:\n    think(\"a\")\n  next_step(0)\n","indentation","inconsistent indentation is rejected");
    bad(header()+"step 0:\n    think(\"a)\n","line 3","unclosed string reports its line");
    bad(header()+"step 0:\n    do(act(\"a\"))\n","line 3","act arity reports line");
    bad(header()+"step 0:\n    x = 1\n","unknown variable","assignment to an undeclared variable");
    bad(header()+"step 0:\n    call_engine(0x47b350, game)\n","cannot be compiled","engine calls are refused");
    bad(header()+"step 0:\n    next_step(77)\n","step 77","jump to a missing step is refused");
    bad(header()+"step 0:\n    pass\nstep 0:\n    pass\n","defined twice","duplicate step");
    bad("level \"level_bath\"\nstep 0:\n    pass\n","level_bath","level mismatch");
    bad(header()+"step 0:\n    else:\n        pass\n","without a matching","else without if");
    bad(header()+"step 0:\n    act(\"a\",\"b\")\n","write do(","a task outside do");
    bad(header()+"step 0:\n    do(act(\"a\",\"b\"))\n    foo(1)\n","unknown statement","unknown statement");
    bad(header()+"step 0:\n    if foo == 1:\n        pass\n","unknown name","unknown name in a condition");
    bad(header()+"step 0:\n    if 1 + 2:\n        pass\n","cannot be used in a condition","arithmetic is not a condition");
    bad(header()+"var v = field(0x14)\nstep 0:\n    v = v * 2\n","an expression can only be","complex expression is refused");
    bad(header()+"step 4096:\n    pass\n","4095","step number range");
    bad(header()+"step 0:\n    do(act(\"a\",\"b\",speed=3))\n","unknown parameter","unknown keyword argument");
    bad("","empty","empty file");
    bad(header(),"no step","no steps");
    // Syntax accepted by the original language.
    auto good=[&](const std::string& text,const char* label)->Result {
        auto r=compile(text);
        if(!expect(r.ok,label))std::cerr<<"  "<<r.error<<'\n';
        return r;
    };
    auto r=good(header()+"# comment\n\nvar tv_count = field(0x14)\nvar flag = byte_field(0x1c)\nstep_offset 0x10\n"
        "step 1:\n    think(\"tv\")\n    do(act(\"lir/tv\", \"watch\"))\n    tv_count = tv_count + 1\n    if tv_count >= 3:\n        tv_count = 0\n        next_step(2)\n"
        "step 2:\n    think(\"fridge\")\n    do(sequence(\n        walk_to(\"kit/fridge\"),\n        act(\"kit/fridge\", \"open\"),\n    ))\n    next_step(1)\n","README example compiles");
    if(r.ok) {
        Sim sim(r.config.actors[0]);
        sim.vars[L"nsc_tv_count"]=L"0";
        unsigned n1=sim.block(1),n2=sim.block(1),n3=sim.block(1);
        expect(n1==1&&n2==1&&n3==2&&sim.vars[L"nsc_tv_count"]==L"0","tv example: three times, then the fridge, counter reset");
        expect(sim.block(2)==1&&sim.joined()==L"think fridge | approach kit/fridge | use kit/fridge open","fridge step");
    }
    // Several numbers, every_step, other_steps, match, elif, comparison forms.
    r=good(header()+"var n = field(0x14)\nevery_step:\n    n = n + 1\nother_steps:\n    pass\n"
        "step 3, 5:\n    match n:\n        case 1, 2:\n            do(prank_begins())\n            next_step(5)\n        case 3:\n            do(walk_to_room(\"kit\"))\n            next_step(3, back=5, resume=4)\n        case _:\n            end_episode()\n"
        "step 4:\n    step = 3\n","match, every_step, numbers and back/resume compile");
    if(r.ok) {
        bool otherNote=false;for(const auto& n:r.notes)otherNote|=contains(n,"other_steps");
        expect(otherNote,"other_steps is reported as ignored");
        Sim sim(r.config.actors[1]);
        sim.vars[L"nsc_n"]=L"0";expect(sim.block(3)==5&&sim.joined()==L"event prank-start","match case 1 (every_step ran first)");
        expect(sim.block(5)==5&&sim.joined()==L"event prank-start","match case 2 on a copied step number");
        expect(sim.block(3)==3&&sim.joined()==L"walk kit"&&sim.lastCheckpoint==L"5"&&sim.lastResume==L"4","next_step back= and resume=");
        expect(sim.block(3)==~0u&&sim.completed&&sim.joined()==L"event finish","default case ends the episode");
        sim=Sim(r.config.actors[0]);sim.block(4);
        expect(sim.stopEntry==3,"step = 3 selects step 3");
    }
    // Boolean logic with real object tests.
    r=good(header()+"step 0:\n    if exists(\"a\") and not exists(\"b\"):\n        do(act(\"a\",\"x\"))\n    elif exists(\"b\") or is_near(\"c\"):\n        do(act(\"b\",\"y\"))\n    else:\n        do(act(\"c\",\"z\"))\n    next_step(0)\n","and/or/not conditions compile");
    if(r.ok) {
        auto run=[&](std::set<std::wstring> active,std::set<std::wstring> here) {
            Sim sim(r.config.actors[0]);sim.active=active;sim.here=here;sim.block(0);return sim.joined();
        };
        expect(run({L"a"},{})==L"use a x","a and not b");
        expect(run({L"a",L"b"},{})==L"use b y","a and b falls to elif b");
        expect(run({},{L"c"})==L"use b y","near c satisfies the or");
        expect(run({},{})==L"use c z","else branch");
    }
    // Task vocabulary.
    r=good(header()+"var held = field(0x14)\nstep 0:\n    held = first_existing(\"a\", \"b\")\n    held = item_count(me, \"key\")\n"
        "    send_signal(\"wakeup\", \"chili\", \"neighbor\")\n    give_item(\"key\", 2)\n    walk_style(\"sneak\")\n    music(\"fast\")\n    look_at(\"neighbor\")\n"
        "    do(sequence(act(\"kit/bed\",\"sleep\",interruptible=True),think_now(\"zzz\"),trick_scene(\"toi/tub_hair\",flags=3,anim=\"show_hair\",at=\"toi/shower\"),step_to(\"toi/x\"),"
        "put_item(\"bed/keyboard\",\"pigkey\"),take_item(\"bed/keyboard\",\"pigkey\"),add_object(\"kit/polish\",\"kit\"),set_object_anim(\"toi/towel\",\"empty\"),walk_to_object(\"kit/a\",\"kit\"),act(\"a\",\"b\",interruptible=False)))\n"
        "    set_anim(find(\"kit/football\"), \"inv\")\n    switch_object(\"lir/sofa_fartbag\", \"lir/sofa\")\n    next_step(0)\n","task vocabulary compiles");
    if(r.ok) {
        bool music=false,look=false;for(const auto& n:r.notes) { music|=contains(n,"music()");look|=contains(n,"look_at()"); }
        expect(music&&look,"unsupported cosmetic statements are reported, not silently dropped");
        Sim sim(r.config.actors[0]);sim.items[L"key"]=3;sim.active={L"a"};sim.block(0);
        expect(sim.vars[L"nsc_held"]==L"3","item_count result is stored");
        const auto j=sim.joined();
        expect(j.find(L"event notification wakeup chili neighbor")!=std::wstring::npos&&j.find(L"inventory self key 2")!=std::wstring::npos,"notification and inventory");
        expect(j.find(L"use kit/bed sleep interruptible")!=std::wstring::npos&&j.find(L"think zzz now")!=std::wstring::npos,"interruptible act and deferred thought");
        expect(j.find(L"react toi/tub_hair 0 3 show_hair@toi/shower")!=std::wstring::npos,"trick_scene");
        expect(j.find(L"approach toi/x noint")!=std::wstring::npos,"step_to does not use the interruptible walk");
        expect(j.find(L"transfer give bed/keyboard pigkey")!=std::wstring::npos&&j.find(L"transfer take bed/keyboard pigkey")!=std::wstring::npos,"put_item and take_item");
        expect(j.find(L"place kit/polish kit")!=std::wstring::npos&&j.find(L"state toi/towel empty")!=std::wstring::npos,"add_object and set_object_anim");
        expect(j.find(L"state kit/football inv")!=std::wstring::npos&&j.find(L"replace lir/sofa_fartbag lir/sofa")!=std::wstring::npos,"immediate object calls become jobs");
        expect(j.find(L"speed 1")!=std::wstring::npos,"walk_style statement");
    }
    // Interruptible sequence of plain jobs stays one native sequence.
    r=good(header()+"step 0:\n    do(sequence(act(\"kit/bed\",\"sleep\"),replace_object(\"a\",\"b\"),interruptible=True))\n    next_step(0)\n","interruptible sequence compiles");
    if(r.ok) { bool found=false;for(const auto& st:r.config.actors[0].steps)if(st.kind==NeighborPathXml::Kind::Sequence&&st.option&&st.container)found=true;
        expect(found,"interruptible sequence maps to a native sequence"); }
    // at_step_start
    r=good(header()+"var n = field(0x14)\nstep 0:\n    n = n + 1\n    if n != at_step_start(n):\n        do(prank_begins())\n    next_step(0)\n","at_step_start compiles");
    if(r.ok) { Sim sim(r.config.actors[0]);sim.vars[L"nsc_n"]=L"4";sim.block(0);expect(sim.joined()==L"event prank-start","at_step_start sees the value from the start of the step"); }
    // Windows line endings, BOM, single-line if and comments.
    r=good(std::string("\xEF\xBB\xBF")+"level \"level_peep\"\r\nstep 0:\r\n    if exists(\"a\"): do(prank_begins())  # note\r\n    next_step(0)\r\n","CRLF, BOM and a one-line if");
    // Branch explosion is bounded, not a hang.
    std::string many=header()+"step 0:\n";
    for(int i=0;i<14;++i)many+="    if exists(\"o"+std::to_string(i)+"\"):\n        do(prank_begins())\n";
    many+="    next_step(0)\n";
    bad(many,"too branchy","condition explosion is bounded");
    // A dynamic next step dispatches through the engine's numeric labels.
    r=good(header()+"var n = field(0x14)\nstep 0:\n    n = 2\n    step = n\nstep 2:\n    pass\n","next step from a variable compiles");
    if(r.ok) { bool found=false;for(const auto& st:r.config.actors[0].steps)if(st.kind==NeighborPathXml::Kind::Goto&&st.label==L"$nsc_n")found=true;
        expect(found,"variable next step uses a numeric dynamic label"); }
}
// Conditions, match and before from the JSON format, replayed with the same rules.
Result jsonProgram(const std::string& pathsJson,const std::string& actorExtra="") {
    Result r;
    const std::string json="{\"version\":1,\"level\":\"level_piano\",\"actors\":[{\"actor\":\"neighbor\""+actorExtra+",\"paths\":"+pathsJson+"}]}";
    r.ok=NeighborPathJson::parse(json,L"level_piano",r.config,r.error);
    return r;
}
void testJsonIdeas() {
    auto r=jsonProgram(R"([{"name":"main","state":0,"steps":[
        {"if":{"all":[{"exists":"a"},{"not":{"exists":"b"}}]},
         "then":[{"do":"act","object":"a","anim":"x"}],
         "else":[{"if":{"any":[{"near":"c"},{"object_is":"d","alternative":"e"}]},
                 "then":[{"do":"act","object":"c","anim":"y"}],
                 "else":[{"do":"act","object":"z","anim":"z"}]}]},
        {"go":"main"}]}])");
    if(!expect(r.ok,"JSON all/any/not/near/object_is compile")) { std::cerr<<r.error<<'\n';return; }
    auto run=[&](std::set<std::wstring> active,std::set<std::wstring> here) {
        Sim sim(r.config.actors[0]);sim.active=active;sim.here=here;sim.block(0);return sim.joined();
    };
    expect(run({L"a",L"d"},{})==L"use a x","all: a present and b absent");
    expect(run({L"a",L"b",L"d"},{})==L"use z z","all fails when b is present and nothing else matches");
    expect(run({L"a",L"b"},{})==L"use c y","all fails, any: variant d is inactive");
    expect(run({L"a",L"b",L"d",L"e"},{})==L"use z z","all fails, any fails when d is active");
    expect(run({L"d"},{L"c"})==L"use c y","any succeeds through near");
    r=jsonProgram(R"([{"name":"main","state":0,"steps":[
        {"match":"n","cases":[{"when":[1,2],"steps":[{"do":"act","object":"a","anim":"low"}]},{"when":3,"steps":[{"do":"act","object":"a","anim":"three"}]}],
         "else":[{"do":"act","object":"a","anim":"other"}]},
        {"go":"main"}]}])");
    if(expect(r.ok,"JSON match compiles")) {
        auto pick=[&](const wchar_t* value) {
            Sim sim(r.config.actors[0]);sim.vars[L"n"]=value;sim.block(0);return sim.joined();
        };
        expect(pick(L"1")==L"use a low"&&pick(L"2")==L"use a low","match: several values share a case");
        expect(pick(L"3")==L"use a three","match: single value");
        expect(pick(L"9")==L"use a other","match: else");
    } else std::cerr<<r.error<<'\n';
    r=jsonProgram(R"([{"name":"one","state":0,"steps":[{"do":"act","object":"a","anim":"first"}],"next":{"go":"two"}},
        {"name":"two","state":1,"steps":[{"do":"act","object":"a","anim":"second"}],"next":{"go":"one"}}])",
        R"(,"before":[{"do":"think","name":"busy"},{"if":{"exists":"a"},"then":[{"do":"act","object":"a","anim":"hello"}]}])");
    if(expect(r.ok,"JSON before compiles")) {
        Sim sim(r.config.actors[0]);sim.active={L"a"};
        expect(sim.block(0)==1&&sim.joined()==L"think busy | use a hello | use a first","before runs ahead of the first path");
        sim=Sim(r.config.actors[0]);
        expect(sim.block(1)==0&&sim.joined()==L"think busy | use a second","before runs ahead of every path and its condition is evaluated each time");
    } else std::cerr<<r.error<<'\n';
}
}
int main() {
    testPeepFixture();
    testSyntaxAndErrors();
    testJsonIdeas();
    if(failures) { std::cerr<<failures<<" routine.nsc checks failed\n";return 1; }
    if(checks<80) { std::cerr<<"FAIL: too few checks ran ("<<checks<<")\n";return 1; }
    std::cout<<"PASS "<<checks<<" routine.nsc checks\n";
    return 0;
}
