#include <fstream>
#include <algorithm>
// Offline tests of the script engine core (no game needed).
#include "ScriptCore.h"
#include "ScriptActionDefs.h"
#include "ScriptSpriteDefs.h"
#include <iostream>
#include <map>
using namespace ScriptCore;
static int total=0,bad=0;
static void check(bool ok,const char* label) { ++total; if(!ok) { ++bad; std::cout<<"FAIL "<<label<<"\n"; } else if (total % 25 == 0) std::cout<<"CHECK "<<total<<": "<<label<<"\n"; }
struct Fixture {
    std::map<std::string,std::string> files;
    std::vector<std::string> log;
    std::string saved;bool hasSaved=false;
    std::vector<std::string> commands;
    Engine engine;
    Host host() {
        Host h;
        h.read=[this](const std::string& path,std::string& out) { auto it=files.find(path); if(it==files.end())return false; out=it->second; return true; };
        h.log=[this](const std::string& text) { log.push_back(text); };
        h.loadStore=[this](std::string& out) { if(!hasSaved)return false; out=saved; return true; };
        h.saveStore=[this](const std::string& text) { saved=text;hasSaved=true;return true; };
        h.command=[this](const std::string& name,const std::vector<Value>& args) {
            std::string line=name;
            for(const auto& a:args)line+=a.type==Value::Text?" "+a.text:a.type==Value::Number?" #"+std::to_string(static_cast<int>(a.number)):a.type==Value::Bool?(a.flag?" true":" false"):" nil";
            commands.push_back(line);
            return Value(name!="menu_is_open");
        };
        return h;
    }
    bool logged(const std::string& part) const { for(const auto& line:log)if(line.find(part)!=line.npos)return true; return false; }    size_t count(const std::string& part) const { size_t n=0;for(const auto& line:log)if(line.find(part)!=line.npos)++n; return n; }
    bool errors() const { return logged("ERROR"); }
    size_t sent(const std::string& line) const { size_t n=0;for(const auto& c:commands)if(c==line)++n; return n; }
};
int main() {
    std::cout<<std::unitbuf<<"Running ScriptCore regression suite\n";
    { // Nested deliveries must not resume a coroutine's *new* wait using a stale snapshot.
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            run(function() wait_event("ring"); emit("ring", "inner") end)
            run(function()
                wait_event("ring")
                log("second wait", wait_event("different"))
            end)
            emit("ring", "outer")
        )";
        check(f.engine.start(f.host())&&f.engine.init()&&!f.logged("second wait"),"nested delivery preserves a new wait");
        f.engine.emit("different",{Value("right event")});
        check(f.count("second wait")==1&&f.logged("second wait right event")&&!f.errors(),"new waiter resumes only on its event");
    }
    { // Lua timers must use the current interface epoch after VM recreation.
        Fixture f;
        f.files["scripts/init.lua"]=R"(ui.after(80,function() log("scheduled UI") end))";
        check(f.engine.start(f.host()),"reloaded VM created");
        f.engine.frame(125000); f.engine.init();
        f.engine.frame(125079);
        check(!f.logged("scheduled UI"),"reloaded UI delay is relative to the sampled epoch");
        f.engine.frame(125080);
        check(f.count("scheduled UI")==1,"reloaded UI delay preserves its full duration");
    }
    { // Store failures are retryable, and a profile always fits the reader limit.
        Fixture f;
        auto h=f.host();
        unsigned writes=0;bool available=false;
        const auto save=h.saveStore;
        h.saveStore=[&](const std::string& text) { ++writes;return available&&save(text); };
        check(f.engine.start(h),"profile retry VM created");
        f.engine.console(R"(store.set("a",string.rep("x",2300000))
            local ok, why=pcall(store.set,"b",string.rep("y",2000000))
            log("oversized",ok,why,store.get("b"))
            log("first save",store.save()))");
        check(writes==1&&!f.hasSaved&&f.logged("oversized false")&&f.logged("saved data exceeds the byte limit nil")&&
              f.logged("first save false"),"over-limit addition rolled back and disk failure reported");
        available=true;
        f.engine.frame(25000);
        check(writes==2&&f.hasSaved&&f.saved.size()<=StoreByteLimit,"UI clock retries failed profile even without World ticks");
        f.engine.stop();check(writes==2,"successful retry clears dirty bit");
        check(f.engine.start(h),"profile reload after retry");
        f.engine.console(R"(log("profile read",#store.get("a"),store.get("b")))");
        check(f.logged("profile read 2300000 nil"),"accepted profile reloads without an oversized key");
        f.engine.stop(); // Teardown runs while the fixture's host callbacks are still alive.
    }
    { // One-frame shots can be first observed already on their last frame.
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            on("anim_end",function() log("one end") end)
            object.anim("bed/camera","empty",{next="ms",done=function() log("one done") end})
        )";
        auto h=f.host();
        const auto old=h.command;
        std::string clip="empty 0 1 0";
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="gfx_anim_state")return Value(clip);
            if(name=="object_anim"&&args[1].text=="ms")clip="ms 0 1 1";
            return old(name,args);
        };
        check(f.engine.start(h)&&f.engine.init(),"single-frame VM created");
        f.engine.tick();f.engine.tick();
        check(f.count("one end")==1&&f.count("one done")==1&&f.sent("object_anim bed/camera ms")==1&&!f.errors(),"one-frame clip completes exactly once and proceeds");
        f.engine.stop(); // Teardown runs while the fixture's host callbacks are still alive.
    }
    { // Fades, following objects, and bubble-placement/timers belong to the correct level.
        Fixture f;
        f.files["scripts/init.lua"]=R"(on("level_end",function() log("closed",game.level) end))";
        f.files["scripts/levels/alpha.lua"]=R"(
            object.follow("hat","woody")
            menu.fade("levelhud",1,100,"linear",function() log("stale fade") end)
            bubble.say("neighbor","temp",{via="woody",time=30})
        )";
        f.files["scripts/levels/beta.lua"]=R"(
            log("stale follow",object.following("hat"))
            bubble.say("neighbor","next level",{via="woody"})
        )";
        auto h=f.host();const auto old=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="camera_centre")return Value("20 30");
            if(name=="camera_state")return Value("0 0 1200 800");
            if(name=="menu_alpha_get"||name=="actor_x"||name=="actor_y"||name=="object_x"||name=="object_y")return Value(15);
            return old(name,args);
        };
        check(f.engine.start(h)&&f.engine.init(),"level lifecycle VM created");
        f.engine.levelStart("alpha");f.engine.tick();f.engine.frame(10);
        f.engine.console(R"(bubble.say("neighbor","persistent",{via="woody"}))");
        f.engine.frame(31);
        check(!f.sent("bubble_hide woody"),"old timed line cannot hide a new persistent line");
        f.engine.levelEnd();f.engine.frame(160);
        check(f.count("closed alpha")==1&&!f.logged("stale fade"),"explicit exit runs level_end and retires the fade");
        f.engine.levelStart("beta");f.commands.clear();f.engine.tick();
        check(f.logged("stale follow nil")&&bool(std::any_of(f.commands.begin(),f.commands.end(),
            [](const auto& cmd){return cmd.find("bubble_place woody")==0;}))&&!f.errors(),
            "object follow is retired and newly shown via-bubble is repositioned");
        f.engine.stop(); // Teardown runs while the fixture's host callbacks are still alive.
    }
    { // paths
        check(safePath("scripts/init.lua"),"path ok");
        check(safePath("level_peep/script.lua"),"path level ok");
        check(!safePath("../x.lua"),"path parent");
        check(!safePath("scripts/../x.lua"),"path inner parent");
        check(!safePath("/abs.lua"),"path absolute");
        check(!safePath("c:/x.lua"),"path drive");
        check(!safePath("scripts\\x.lua"),"path backslash");
        check(!safePath("scripts//x.lua"),"path double slash");
        check(!safePath(""),"path empty");
    }
    { // init, log, events, filters, results
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("hello", 1, true)
            on("game_start", function() log("started") end)
            on("ping", function(a, b) log("ping", a, b) return "first" end)
            on("ping", function() return "second" end)
            on("door", function() log("kitchen door") end, "kit")
            local id = on("gone", function() log("should not run") end)
            off(id)
        )";
        bool found=false;
        check(f.engine.start(f.host())&&f.engine.init(&found)&&found,"init runs");
        check(f.logged("hello 1 true")&&f.logged("started"),"log and game_start");
        Value r=f.engine.emit("ping",{Value("x"),Value(2)});
        check(r.type==Value::Text&&r.text=="first","first handler result wins");
        check(f.logged("ping x 2.0")||f.logged("ping x 2"),"event arguments");
        f.engine.emit("door",{Value("lir")});
        check(!f.logged("kitchen door"),"filter rejects");
        f.engine.emit("door",{Value("kit")});
        check(f.logged("kitchen door"),"filter accepts");
        f.engine.emit("gone");
        check(!f.logged("should not run"),"off removes handler");
        check(!f.errors(),"no errors in basic script");
    }
    { // no init.lua is fine
        Fixture f;bool found=true;
        check(f.engine.start(f.host())&&f.engine.init(&found)&&!found&&!f.errors(),"missing init.lua is quiet");
    }
    { // timers and coroutines
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            after(3, function() log("after3 at", game.ticks()) end)
            local n = 0
            local id
            id = every(2, function() n = n + 1 log("every", n) if n == 2 then cancel(id) end end)
            run(function()
                log("co start")
                wait(2)
                log("co woke at", game.ticks())
                local who = wait_event("bell", "front")
                log("co bell", who)
            end)
            on("tick", function(t) if t == 1 then log("tick one") end end)
        )";
        f.engine.start(f.host());f.engine.init();
        for(int i=0;i<10;++i)f.engine.tick();
        check(f.logged("after3 at 3"),"after fires on time");
        check(f.count("every")==2,"every repeats and cancels");
        check(f.logged("co woke at 2"),"wait resumes");
        check(f.logged("tick one"),"tick event");
        f.engine.emit("bell",{Value("back")});
        check(!f.logged("co bell"),"wait_event filter");
        f.engine.emit("bell",{Value("front")});
        check(f.logged("co bell front"),"wait_event resumes with args");
        check(!f.errors(),"no errors in timers");
    }
    { // per-level scripts and scope cleanup
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            shared = "from init"
            on("level_start", function(name) log("global saw start", name) end)
            on("level_end", function(name) log("global saw end", name) end)
            on("poke", function() log("global poke") end)
        )";
        f.files["scripts/levels/level_peep.lua"]=R"(
            log("peep script", game.level, shared)
            secret = 42
            on("poke", function() log("peep poke") end)
            every(1, function() log("peep timer") end)
            run(function() wait(1) log("peep co") wait(100) log("never") end)
            after(1, function() on("poke", function() log("late peep poke") end) end)
        )";
        f.files["level_peep/script.lua"]=R"( log("peep folder script", secret) )";
        f.files["scripts/levels/level_piano.lua"]=R"( log("piano script", tostring(secret)) )";
        f.engine.start(f.host());f.engine.init();
        check(f.engine.levelStart("level_peep")==2,"both level files found");
        check(f.logged("peep script level_peep from init"),"level script sees globals and level name");
        check(f.logged("peep folder script 42"),"level files share one environment");
        check(f.logged("global saw start level_peep"),"level_start event");
        f.engine.tick();f.engine.tick();
        f.engine.emit("poke");
        check(f.logged("peep poke")&&f.logged("global poke")&&f.logged("late peep poke"),"level handlers active");
        check(f.engine.levelStart("level_piano")==1,"next level");
        check(f.logged("global saw end level_peep"),"level_end event");
        check(f.logged("piano script nil"),"level globals do not leak");
        f.log.clear();
        f.engine.tick();f.engine.tick();f.engine.emit("poke");
        check(!f.logged("peep")&&f.logged("global poke"),"level handlers, timers, coroutines removed");
        check(f.engine.levelStart("level_none")==0&&!f.errors(),"level without script");
    }
    { // error isolation
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            on("boom", function() error("bad thing") end)
            on("boom", function() log("second still runs") end)
            after(1, function() local x = nil; x.y = 1 end)
            run(function() wait(1) error("co broke") end)
        )";
        f.files["scripts/levels/broken.lua"]="this is not lua (";
        f.engine.start(f.host());f.engine.init();
        f.engine.emit("boom");
        check(f.logged("bad thing")&&f.logged("second still runs"),"handler error isolated");
        check(f.logged("init.lua"),"error names the file");
        f.engine.tick();
        check(f.logged("ERROR in timer")&&f.logged("co broke"),"timer and coroutine errors logged");
        check(f.engine.levelStart("broken")==0&&f.logged("broken.lua"),"syntax error reported, engine alive");
        f.engine.tick();
        check(f.engine.running(),"engine survives errors");
    }
    { // endless loop is stopped
        Fixture f;
        f.files["scripts/init.lua"]=R"( on("spin", function() while true do end end) on("ok", function() log("alive") end) )";
        f.engine.start(f.host());f.engine.init();
        f.engine.emit("spin");
        check(f.logged("ran too long"),"endless loop interrupted");
        f.engine.emit("ok");
        check(f.logged("alive"),"engine usable after loop");
    }
    { // sandbox
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("io", tostring(io), "os", tostring(os), "debug", tostring(debug and (debug.getinfo or debug.sethook or debug.getlocal)), "package", tostring(package))
            log("dofile", tostring(dofile), "loadfile", tostring(loadfile), "dump", tostring(string.dump))
            local f = load("return 1 + 1")
            log("load text", f())
            local bin = load("\27Lua")
            log("load binary", tostring(bin))
            local env = {}
            local g = load("x = 5", "chunk", "t", env)
            g()
            log("load env", env.x, tostring(x))
            local ok, err = pcall(require, "../secret")
            log("require bad", tostring(ok))
            local m = require("lib/util")
            log("require ok", m.twice(4), require("lib/util") == m)
            local ok2 = pcall(require, "missing")
            log("require missing", tostring(ok2))
        )";
        f.files["scripts/lib/util.lua"]="return { twice = function(n) return n * 2 end }";
        f.engine.start(f.host());f.engine.init();
        check(f.logged("io nil os nil debug nil package nil"),"no io/os/debug/package");
        check(f.logged("dofile nil loadfile nil dump nil"),"no file loaders");
        check(f.logged("load text 2"),"load text works");
        check(f.logged("load binary nil"),"binary chunks refused");
        check(f.logged("load env 5 nil"),"load with environment");
        check(f.logged("require bad false"),"require rejects parent path");
        check(f.logged("require ok 8 true"),"require loads and caches");
        check(f.logged("require missing false"),"require missing module");
        check(!f.errors(),"no errors in sandbox script");
    }
    { // store persists across engine restarts
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            local runs = store.get("runs", 0) + 1
            store.set("runs", runs)
            store.set("name", "line1\nline\"2\"")
            store.set("opts", { hard = true, list = { 1, 2, 3 }, ratio = 0.5 })
            log("runs", runs, store.get("name") == "line1\nline\"2\"", store.get("opts").list[3], store.get("opts").ratio)
            local ok = pcall(store.set, "bad", function() end)
            log("bad value", tostring(ok))
        )";
        f.engine.start(f.host());f.engine.init();f.engine.stop();
        check(f.hasSaved,"store saved on stop");
        f.engine.start(f.host());f.engine.init();f.engine.stop();
        check(f.logged("runs 1 true 3 0.5")&&f.logged("runs 2 true 3 0.5"),"store round trip");
        check(f.logged("bad value false"),"store rejects functions");
        f.saved="this is broken {";
        f.engine.start(f.host());f.engine.init();
        check(f.logged("saved data is damaged")&&f.logged("runs 1"),"damaged store starts empty");
    }
    { // state lives for one level only and is never saved
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            local mine = state
            on("level_start", function(name) log("seen", name, tostring(state.hits), tostring(mine.hits)) state.hits = (state.hits or 0) + 1 end)
        )";
        f.engine.start(f.host());f.engine.init();
        f.engine.levelStart("a");f.engine.levelStart("a");
        f.engine.stop();
        check(f.logged("seen a nil nil")&&!f.logged("seen a 1")&&!f.hasSaved,"state is emptied in place when a level (re)starts and is not saved");
    }
    { // menu API talks to the host and filters events
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("open", menu.open("mods", "dialogs/mods.xml"), menu.is_open("mods"))
            menu.show("mods", "logo", false) menu.hide("mods", "x") menu.move("mods", "logo", 10.9, 20)
            menu.on("mods", "close", function(button, page, kind) log("clicked", button, page, kind) menu.close("mods") return false end)
            menu.on("mods", nil, function(button) log("entered", button) end, "enter")
            log("bad kind", pcall(menu.on, "mods", "x", function() end, "wiggle"))
            log("frame kind", pcall(menu.on, "mods", "lamp", function(n) log("frame event", n) end, "frame:flash"), pcall(menu.on, "mods", "x", function() end, "frame:"))
            log("anim", menu.anim("mods", "spin", { play = false, time = 120.7, type = "oneshot", frame = 2 }), menu.stop("mods", "spin"))
            log("bad anim", pcall(menu.anim, "mods", "spin", { speed = 3 }))
            menu.draw("mods", "yes", 5.5, -7) menu.draw("mods", "yes")
            menu.on("mods", "spin", function(name) log("ended", name) end, "end")
            log("bad page", pcall(menu.open, 5, "x"))
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.logged("open true false"),"menu.open and is_open results");
        check(f.commands.size()==14&&f.commands[7]=="menu_anim mods spin time #120"&&f.commands[8]=="menu_anim mods spin type oneshot"
            &&f.commands[9]=="menu_anim mods spin frame #2"&&f.commands[10]=="menu_anim mods spin play false"&&f.commands[11]=="menu_anim mods spin play false"
            &&f.commands[12]=="menu_draw mods yes #5 #-7"&&f.commands[13]=="menu_draw mods yes"&&f.logged("anim true true")&&f.logged("bad anim false"),"animation and draw commands reach the host");
        f.engine.emit("menu_event",{Value("mods"),Value("spin"),Value("end")});
        check(f.logged("ended spin"),"animation end reaches menu.on");
        check(f.commands[0]=="menu_open mods dialogs/mods.xml"&&f.commands[1]=="menu_xml dialogs/mods.xml"&&f.commands[4]=="menu_show mods logo false"
            &&f.commands[5]=="menu_show mods x false"&&f.commands[6]=="menu_move mods logo #10 #20","menu commands reach the host");
        Value r=f.engine.emit("menu_event",{Value("mods"),Value("close"),Value("click")});
        check(r.type==Value::Bool&&!r.flag&&f.logged("clicked close mods click")&&f.commands.back()=="menu_close mods","menu.on click handler and cancel result");
        f.engine.emit("menu_event",{Value("other"),Value("close"),Value("click")});
        f.engine.emit("menu_event",{Value("mods"),Value("play"),Value("click")});
        check(f.count("clicked")==1,"menu.on filters page and button");
        f.engine.emit("menu_event",{Value("mods"),Value("play"),Value("enter")});
        check(f.logged("entered play"),"menu.on with any button and a kind");
        check(f.logged("bad kind false")&&f.logged("bad page false")&&!f.errors(),"menu argument checks");
        f.engine.emit("menu_event",{Value("mods"),Value("lamp"),Value("frame:flash")});
        f.engine.emit("menu_event",{Value("mods"),Value("lamp"),Value("frame:other")});
        check(f.logged("frame kind true false")&&f.count("frame event lamp")==1,"menu.on accepts frame:<name> kinds and filters them");
    }
    { // game.ticks() counts from the start of the current level
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            after(7, function() log("global timer at", game.ticks()) end)
            on("level_end", function(name) log("end", name, game.ticks()) end)
        )";
        f.files["scripts/levels/a.lua"]=R"(log("start", game.ticks()) on("tick", function(n) if n == 2 then log("tick event", n, game.ticks()) end end))";
        f.engine.start(f.host());f.engine.init();
        f.engine.levelStart("a");
        for(int i=0;i<5;++i)f.engine.tick();
        f.engine.levelStart("a");                         // restart
        for(int i=0;i<3;++i)f.engine.tick();
        check(f.logged("end a 5")&&f.count("start 0")==2&&f.count("tick event 2 2")==2,"level restart counts ticks from zero again");
        check(f.logged("global timer at 2")&&!f.errors(),"a timer set before the restart still fires on time");
    }
    { // object flags: host list plus script-side changes; hover answers with a cursor name
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            object.set_flag("lir/tv", "spooky")
            object.set_flag("lir/tv", "x", false)
            log("flags", #object.flags("lir/tv"), object.has_flag("lir/tv", "spooky"), object.has_flag("lir/tv", "nope"))
            on("hover", function(name) if name ~= "" and object.has_flag(name, "spooky") then return "look" end end)
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.commands[0]=="object_flags lir/tv"&&f.logged("flags 1 true false"),"object.flags merges script flags; a non-text host answer is ignored");
        Value cursor=f.engine.emit("hover",{Value("lir/tv")});
        Value none=f.engine.emit("hover",{Value("")});
        check(cursor.type==Value::Text&&cursor.text=="look"&&none.type==Value::Nil&&!f.errors(),"hover handler answers with a cursor name");
    }
    { // actor API talks to the host
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("walk", actor.walk("woody", "lir", 100.9, 50, true), actor.go("neighbor", "lir/sofa"), actor.use("neighbor", "lir/sofa", "sit"))
            actor.lock("woody") actor.unlock("woody") actor.stop("woody") actor.leave("woody") actor.play("woody", "ms0")
            log("ask", actor.room("woody"), actor.busy("woody"), object.exists("lir/sofa"))
            log("bad", pcall(actor.walk, "woody", "lir", "x", 1), pcall(actor.go, "", "x"))
            log("game", game.start_level("level_sofa"), game.options(), game.quit(), pcall(game.start_level, 5))
            log("trigger", actor.trigger("neighbor", "dirty_microwave"), actor.trigger("neighbor", "dirty_microwave", "kit"))
            log("act", actor.act("neighbor", "shout0"))
            log("cursor", cursor.define("ghost", "cursor/ghost.tga", 3.9, 4), pcall(cursor.define, "ghost"))
            log("slider", pcall(menu.value, "options", 5), pcall(menu.range, "options", "s", "x"), pcall(menu.on, "options", "s", function() end, "change"))
            on("actor_action", function(who, target, action) log("action", who, target, action) if action == "saw" then return false end end)
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.commands.size()>=12&&f.commands[0]=="actor_walk woody lir #100 #50 true"&&f.commands[1]=="actor_go neighbor lir/sofa false"
            &&f.commands[2]=="actor_use neighbor lir/sofa sit false"&&f.commands[3]=="actor_lock woody true"&&f.commands[4]=="actor_lock woody false"
            &&f.commands[5]=="actor_stop woody"&&f.commands[6]=="actor_leave woody"&&f.commands[7]=="gfx_anim_has woody ms0"&&f.commands[8]=="actor_play woody ms0"
            &&f.commands[9]=="actor_room woody"&&f.commands[10]=="actor_busy woody"&&f.commands[11]=="object_exists lir/sofa","actor commands reach the host (play checks the name first)");
        check(f.logged("walk true true true")&&f.logged("bad false")&&!f.errors(),"actor results and argument checks");
        check(f.commands[f.commands.size()-4]=="actor_trigger neighbor dirty_microwave"&&f.commands[f.commands.size()-3]=="actor_trigger neighbor dirty_microwave kit","actor.trigger reaches the host");
        check(f.commands[f.commands.size()-2]=="actor_use neighbor neighbor shout0 false"&&f.logged("act true"),"actor.act is a use of the actor on itself");
        check(f.commands.back()=="cursor_define ghost cursor/ghost.tga #3 #4"&&f.logged("cursor true false"),"cursor.define reaches the host");
        check(f.logged("slider false")&&!f.errors(),"menu.value and menu.range refuse bad arguments; menu.on accepts the 'change' kind");
        { Fixture g;
          g.files["scripts/init.lua"]=R"( log("sl", menu.value("options", "m"), menu.value("options", "m", 7.8), menu.range("options", "m"), menu.range("options", "m", 0, 50, 5)) )";
          g.engine.start(g.host());g.engine.init();
          check(g.commands.size()==6&&g.commands[0]=="menu_value options m"&&g.commands[1]=="menu_set_value options m #7"
              &&g.commands[2]=="menu_limit options m min"&&g.commands[3]=="menu_limit options m max"&&g.commands[4]=="menu_limit options m steps"
              &&g.commands[5]=="menu_set_range options m #0 #50 #5","slider commands reach the host"); }
        { Fixture g;
          g.files["scripts/init.lua"]=R"( log("lv", menu.level("lv", "b"), menu.level("lv", "b", "finished"), pcall(menu.level, "lv", "b", "gold")) )";
          g.engine.start(g.host());g.engine.init();
          check(g.commands.size()==2&&g.commands[0]=="menu_level lv b"&&g.commands[1]=="menu_set_level lv b #3"&&g.logged("lv")&&!g.errors(),"menu.level reaches the host and refuses unknown states"); }
        { Fixture g;
          g.files["scripts/init.lua"]=R"( log("ed", menu.edit("c", "l"), menu.edit("c", "l", "hi"), pcall(menu.edit, "c", "l", 5)) )";
          g.engine.start(g.host());g.engine.init();
          check(g.commands.size()==2&&g.commands[0]=="console_edit_get c l"&&g.commands[1]=="console_edit_set c l hi"&&!g.errors(),"menu.edit reaches the host"); }
        { Fixture g;
          g.files["scripts/init.lua"]=R"( log("t1", menu.transform("p", "b", { scale = 2, rotate = 30, flip = "x" }), menu.transform("p"), object.transform("lir/sofa", { rotate = 90, pivot = { 10, 20 } }),
              pcall(menu.transform, "p", "b", { scale = 0 }), pcall(menu.transform, "p", "b", { flip = "z" }), pcall(object.animate, "o", { ease = "nope" }))
            menu.animate("p", "b", { scale = 3, rotate = 90, time = 100, done = function(p, e) log("anim done", p, e) end }) )";
          g.engine.start(g.host());g.engine.init();
          check(g.commands.size()>=3&&g.commands[0]=="menu_transform p b #2 #2 #30 #1 #0 #0 #0 #0"&&g.commands[1]=="menu_transform p  #1 #1 #0 #0 #0 #0 #0 #0"
              &&g.commands[2]=="effect_transform lir/sofa #1 #1 #90 #0 #0 #1 #10 #20"&&!g.errors(),"menu.transform / object.transform reach the host with every field");
          for(unsigned t=0;t<=300;t+=20)g.engine.frame(t);
          check(g.sent("menu_transform p b #3 #3 #90 #1 #0 #0 #0 #0")==1&&g.logged("anim done p b"),"menu.animate interpolates and ends exactly on the target"); }
        { Fixture g;
          g.files["scripts/cutscenes/t.lua"]=R"( return function(c) log("a") c.wait(1) log("b") c.sound("sfx/x.wav") c.wait(5) log("c", c.skipped()) end )";
          g.files["scripts/cutscenes/bad.lua"]=R"( return function(c) c.wait(0.1) error("boom") end )";
          g.engine.start(g.host());g.engine.init();
          g.engine.emit("cutscene_scene",{Value("t"),Value(""),Value(false),Value(true)});
          check(g.logged("a")&&!g.logged("b")&&g.commands.size()>=1&&g.commands[0]=="input_scene_capture true true","scene starts, waits and captures the mouse");
          for(unsigned t=0;t<=1200;t+=50)g.engine.frame(t);
          check(g.logged("b")&&!g.logged("c ")&&g.sent("input_scene_capture true true")==1,"scene waits one second of interface time");
          g.engine.emit("key_down",{Value("escape")});
          for(unsigned t=1250;t<=1500;t+=50)g.engine.frame(t);
          check(g.logged("c true")&&g.sent("input_scene_capture false false")==1&&g.sent("cutscene_scene_done t")==1,"Esc skips the waits and the input is given back");
          g.engine.emit("cutscene_scene",{Value("bad"),Value(""),Value(false),Value(true)});
          for(unsigned t=1550;t<=2000;t+=50)g.engine.frame(t);
          check(g.logged("cutscene 'bad' failed")&&g.sent("input_scene_capture false false")==2&&g.sent("cutscene_scene_done bad")==0,"an error inside a scene is logged and ends it cleanly");
          g.engine.emit("cutscene_scene",{Value("nope"),Value(""),Value(false),Value(true)});
          check(g.logged("scripts/cutscenes/nope.lua is not in modloader.bnd"),"a missing scene file is reported"); }
        { Fixture g;
          g.files["scripts/init.lua"]=R"( cutscene.play("intro1", { on_done = function(p) log("done", p) end }) cutscene.fire("menu.start") cutscene.reset("intro1") cutscene.reset() log("seen", cutscene.seen("intro1"), #cutscene.list(), pcall(cutscene.play, 5)) )";
          g.engine.start(g.host());g.engine.init();
          check(g.commands.size()>=6&&g.commands[0]=="cutscene_play intro1"&&g.commands[1]=="cutscene_fire menu.start "&&g.commands[2]=="cutscene_reset intro1"&&g.commands[3]=="cutscene_reset "
              &&g.logged("done")&&!g.errors(),"cutscene.play/fire/reset/seen/list reach the host and on_done runs"); }
        Value kept=f.engine.emit("actor_action",{Value("woody"),Value("lir/sofa"),Value("sit"),Value(0)});
        Value refused=f.engine.emit("actor_action",{Value("woody"),Value("lir/sofa"),Value("saw"),Value(0)});
        check(kept.type!=Value::Bool&&refused.type==Value::Bool&&!refused.flag&&f.logged("action woody lir/sofa saw"),"actor_action handler can refuse an action");
        check(f.logged("game true true true false")&&f.commands[f.commands.size()-7]=="game_start_level level_sofa"&&f.commands[f.commands.size()-5]=="game_quit","game requests reach the host");
    }
    { // scripted actions: Lua side
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("def", action.define{ object = "lir/sofa", click = true, anim = "use_mid", next_anim = "smile", time = 11, level = "level_peep" })
            log("def2", action.define{ object = "kit/fridge", name = "kick", actor = "neighbor" })
            log("bad", pcall(action.define, { object = "lir/sofa", name = "kick", click = true }),
                pcall(action.define, { object = "a b" }), pcall(action.define, { object = "x", time = 0 }), pcall(action.define, "x"))
            action.on("lir/sofa", "use", function(who, target, act) log("start", who, target, act) return false end)
            action.on(nil, nil, function(who, target, act) log("done", who, target, act) end, "done")
            log("kind", pcall(action.on, "x", "y", function() end, "later"))
        )";
        f.files["scripts/levels/level_peep.lua"]=R"( log("late", pcall(action.define, { object = "x" })) )";
        f.engine.start(f.host());f.engine.init();
        check(f.commands.size()==2&&f.commands[0]=="action_define lir/sofa use woody level_peep use_mid smile   11  #0 true"
            &&f.commands[1]=="action_define kit/fridge kick neighbor      auto  #0 false","action.define reaches the host with defaults");
        check(f.logged("def true")&&f.logged("bad false false false false")&&f.logged("kind false")&&!f.errors(),"action.define checks its arguments");
        Value refused=f.engine.emit("actor_action",{Value("woody"),Value("lir/sofa"),Value("use"),Value(0)});
        Value other=f.engine.emit("actor_action",{Value("woody"),Value("lir/tv"),Value("use"),Value(0)});
        f.engine.emit("action_done",{Value("neighbor"),Value("kit/fridge"),Value("kick"),Value(0)});
        check(refused.type==Value::Bool&&!refused.flag&&other.type!=Value::Bool&&f.logged("start woody lir/sofa use")
            &&f.logged("done neighbor kit/fridge kick"),"action.on filters start and done");
        f.engine.levelStart("level_peep");
        size_t defines=0; for(const auto& c:f.commands)if(c.rfind("action_define",0)==0)++defines;
        check(f.logged("late false")&&defines==2,"action.define refuses level code");
    }
    { // interface clock, ui timers and tweens
        Fixture f;
        std::map<std::string,std::pair<int,int>> where{{"mods\x01yes",{100,50}},{"mods\x01",{20,20}}};
        int moves=0;
        f.files["scripts/init.lua"]=R"(
            ui.after(100, function() log("after", ui.time()) end)
            local n = 0
            local id = ui.every(50, function() n = n + 1 if n == 2 then log("every2", ui.time()) end end)
            log("pos", menu.pos("mods", "yes"))
            log("pagepos", menu.pos("mods"))
            log("none", menu.pos("mods", "nothing"))
            menu.tween("mods", "yes", { x = 300, time = 200, ease = "linear", done = function(p, e) log("done", p, e, menu.pos("mods", "yes")) end })
            menu.tween("mods", nil, { dy = -20, time = 100, delay = 100, ease = "out_back" })
            log("bad", pcall(menu.tween, "mods", "yes", { ease = "nope" }), pcall(menu.tween, "mods", "yes", { x = "a" }), pcall(ui.after, -1, print))
            on("stop_every", function() log("cancel", ui.cancel(id)) end)
            on("slide_in", function() menu.tween("mods", nil, { from = { y = -300 }, y = 20, time = 100, ease = "linear" }) end)
            on("drop_in", function() menu.tween("mods", "yes", { from = { y = -100 }, time = 100, ease = "linear" }) end)
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            auto key=[&]() { return args[0].text+"\x01"+(args.size()>1&&args[1].type==Value::Text?args[1].text:std::string()); };
            if(name=="menu_x"||name=="menu_y") { auto it=where.find(key()); if(it==where.end())return Value(); return Value(name=="menu_x"?it->second.first:it->second.second); }
            if(name=="menu_move") { where[key()]={static_cast<int>(args[2].number),static_cast<int>(args[3].number)};++moves;return Value(true); }
            if(name=="menu_place") { where[args[0].text+"\x01"]={static_cast<int>(args[1].number),static_cast<int>(args[2].number)};++moves;return Value(true); }
            return base(name,args);
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("pos 100 50")&&f.logged("pagepos 20 20")&&f.logged("none nil")&&f.logged("bad false false false")&&!f.errors(),"positions and argument checks");
        for(unsigned t=0;t<=100;t+=20)f.engine.frame(t);
        check(f.logged("after 100")&&where["mods\x01yes"].first==200&&where["mods\x01"].second==20,"timer fires at its time; the linear tween is half way; the delayed one has not started");
        f.engine.frame(150);
        check(f.logged("every2 150")&&where["mods\x01"].second<20,"repeating timer; the page tween runs");
        f.engine.frame(210);
        check(f.logged("done mods yes 300 50")&&where["mods\x01"].second==0,"tween ends exactly on target and calls done; out_back lands on target");
        f.engine.emit("stop_every");
        const int before=moves;
        f.engine.frame(400);
        check(f.logged("cancel true")&&moves==before,"cancel stops the timer; finished tweens no longer move");
        f.engine.frame(300);
        check(!f.errors(),"a clock going back is ignored");
        f.engine.emit("slide_in");
        f.engine.frame(400);
        const int startY=where["mods\x01"].second;
        f.engine.frame(450);
        const int midY=where["mods\x01"].second;
        f.engine.frame(500);
        check(startY==-300&&midY==-140&&where["mods\x01"].second==20,"from: the tween starts at the given point");
        const int restY=where["mods\x01yes"].second;
        f.engine.emit("drop_in");
        f.engine.frame(500);
        const int topY=where["mods\x01yes"].second;
        f.engine.frame(600);
        check(topY==-100&&where["mods\x01yes"].second==restY,"from alone: the element comes back to where it stood");
    }
    { // console lines
        Fixture f;
        f.files["scripts/init.lua"]=R"( shared = 41 )";
        f.files["scripts/levels/level_peep.lua"]=R"( level_value = 7 )";
        f.engine.start(f.host());f.engine.init();
        f.engine.console("shared + 1");
        f.engine.console("x = 5");
        f.engine.console("x * 2, 'two'");
        f.engine.console("error('boom')");
        f.engine.console("1 +");
        f.engine.console("string.dump");
        check(f.logged("= 42")&&f.logged("= 10  two")&&f.logged("console:")&&f.logged("boom")&&f.logged("= nil"),"expressions print, statements run, errors are reported");
        f.engine.levelStart("level_peep");
        f.engine.console("level_value");
        f.engine.console("after(1, function() log('later') end)");
        f.engine.tick();f.engine.tick();
        check(f.logged("= 7")&&f.logged("later"),"inside a level the console sees the level's variables and its timers run");
        f.engine.console("actor.walk(kit)");
        check(f.logged("kit is not set (nil)")&&f.logged("quote it: \"kit\"")&&f.logged("actor name must be text")&&!f.logged("stack traceback"),
            "a bare unknown name gets a hint; errors are one line without the stack");
        check(f.logged("example: actor.walk(\"woody\", \"kit\", 400, 420"),"a failed call prints an example");
        f.engine.console("actor.use");
        f.engine.console("menu.tween('mods')");
        f.engine.console("after()");
        check(f.logged("example: actor.use(\"neighbor\", \"kit/window\", \"smoke\"")&&f.logged("example: menu.tween(\"mods\", \"no\"")
            &&f.logged("example: after(48, function() end)"),"a bare function name and wrong arguments print examples");
        f.engine.console("fresh_global = 9");
        f.engine.console("fresh_global");
        check(f.logged("= 9"),"assignments from the console reach the script's globals");
        const size_t before=f.log.size();
        f.engine.console("load(string.char(27) .. 'Lua')");
        check(f.log.size()==before+1&&f.logged("= nil"),"binary chunks stay refused");
    }
    { // objects during play
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("obj", object.move("lir/tv", 300.7, 420), object.place("lir/tv", "kit"), object.place("lir/tv", "kit", false),
                object.remove("lir/tv"), object.replace("lir/sofa", "lir/sofa_fartbag"), object.state("kit/fridge", "open"))
            log("bad", pcall(object.move, "lir/tv", "a", 1), pcall(object.place, "lir/tv"), pcall(object.state, "x"))
            log("follow", object.follow("lir/tv", "woody", 40, 0), object.following("lir/tv"))
        )";
        Host h=f.host();
        auto base=h.command;
        int woodyX=500,woodyY=420;std::pair<int,int> shift{0,0};std::string woodyRoom="lir",tvRoom="lir";
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="object_x")return Value(shift.first);
            if(name=="object_y")return Value(shift.second);
            if(name=="actor_x")return Value(woodyX);
            if(name=="actor_y")return Value(woodyY);
            if(name=="object_hx")return Value(200+shift.first);          // approach point offset 200/420 in objects.xml
            if(name=="object_hy")return Value(420+shift.second);
            if(name=="actor_room")return woodyRoom.empty()?Value():Value(woodyRoom);
            if(name=="object_room")return Value(tvRoom);
            Value r=base(name,args);
            if(name=="object_move"&&args.size()>=3&&args[0].text=="lir/tv"&&f.commands.size()>6)shift={static_cast<int>(args[1].number),static_cast<int>(args[2].number)};
            if(name=="object_place"&&args.size()>=2&&args[0].text=="lir/tv"&&f.commands.size()>6)tvRoom=args[1].text;
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.commands.size()>=6&&f.commands[0]=="object_move lir/tv #300 #420"&&f.commands[1]=="object_place lir/tv kit true"
            &&f.commands[2]=="object_place lir/tv kit false"&&f.commands[3]=="object_remove lir/tv"
            &&f.commands[4]=="object_replace lir/sofa lir/sofa_fartbag"&&f.commands[5]=="object_state kit/fridge open","object commands reach the host");
        check(f.logged("obj true true true true true true")&&f.logged("bad false false false")&&f.logged("follow true woody")&&!f.errors(),"object results and argument checks");
        f.engine.tick();
        const auto first=shift;
        woodyX=550;woodyY=400;f.engine.tick();
        check(first.first==40&&first.second==0&&shift.first==90&&shift.second==-20,"the shift moves exactly as far as the actor walked (+dx once)");
        woodyRoom.clear();woodyX=900;f.engine.tick();
        check(shift.first==90&&tvRoom=="lir","in a doorway the object waits");
        woodyRoom="kit";woodyX=276;woodyY=420;f.engine.tick();
        check(tvRoom=="kit"&&shift.first==276-460&&shift.second==0,"in the next room the object is put there and keeps its place next to the actor");
        f.engine.console("object.unfollow('lir/tv') log('snap', pcall(object.follow, 'lir/tv', 'woody', 0, 0, 'glue'), object.follow('lir/tv', 'woody', 40, 0, 'snap'))");
        f.engine.tick();
        const auto snapped=shift;
        woodyX=426;f.engine.tick();
        check(f.logged("snap false true")&&snapped.first==276-200+40&&shift.first==snapped.first+150,"snap mode brings the approach point onto the actor (+dx)");
        // object.tween: ticks, curve, replaces follow, done once.
        f.engine.console("log('tw', object.tween('lir/tv', { x = 0, time = 4 }), object.following('lir/tv'), object.tweening('lir/tv'), "
            "pcall(object.tween, 'lir/tv', { time = -1 }), pcall(object.tween, 'lir/tv', { ease = 'zigzag' }))");
        f.engine.console("object.untween('lir/tv') object.tween('lir/tv', { x = 400, y = 20, time = 4, ease = 'linear', from = { x = 0, y = 0 }, "
            "done = function(n) log('tween done', n) end })");
        std::vector<int> xs;
        for(int i=0;i<6;++i) { f.engine.tick();xs.push_back(shift.first); }
        check(f.logged("tw true nil true false false")&&xs.size()==6&&xs[0]==0&&xs[1]==100&&xs[2]==200&&xs[3]==300&&xs[4]==400&&xs[5]==400&&shift.second==20
            &&f.count("tween done lir/tv")==1&&!f.logged("ERROR"),"object.tween moves the object over game ticks, stops follow and reports done once");
        f.engine.emit("noop");
    }
    { // object.anim: name check, end of a oneshot, done and next
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            on("anim_end", function(n, a) log("end", n, a) end)
            log("bad", object.anim("lir/tv", "nosuch"), pcall(object.anim, "lir/tv", "on", { next = 5 }))
            log("play", object.anim("lir/tv", "explode", { next = "ms", done = function(n, a) log("done", n, a) end }))
        )";
        Host h=f.host();
        auto base=h.command;
        std::string shown="ms";int index=3,count=4;bool loop=true;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="gfx_anim_has")return Value(args.size()>1&&(args[1].text=="explode"||args[1].text=="ms"||args[1].text=="on"));
            if(name=="gfx_anim_state")return Value(shown+" "+std::to_string(index)+" "+std::to_string(count)+" "+(loop?"1":"0"));
            Value r=base(name,args);
            if(name=="object_anim"&&args.size()>1) { shown=args[1].text;index=-1;loop=args[1].text=="ms";count=args[1].text=="ms"?2:4; }
            return Value(true);
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("bad false false")&&f.logged("play true")&&f.sent("object_anim lir/tv explode")==1&&f.sent("object_anim lir/tv nosuch")==0,
            "object.anim checks the animation name before playing");
        f.engine.tick();                                    // index -1: started
        index=1;f.engine.tick();
        check(!f.logged("end lir/tv"),"no end while the oneshot runs");
        index=3;f.engine.tick();                            // last frame of a oneshot
        check(f.count("end lir/tv explode")==1&&f.count("done lir/tv explode")==1&&f.sent("object_anim lir/tv ms")==1,
            "the end of a oneshot fires anim_end and done once, then next starts");
        for(int i=0;i<5;++i)f.engine.tick();
        check(f.count("end lir/tv")==1&&f.sent("object_anim lir/tv ms")==1&&!f.errors(),"a looping next never ends");
    }
    { // the intro example as shipped (examples/scripts/init.lua + intro.lua)
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/init.lua"]=slurp("examples/scripts/init.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");
        f.files["scripts/intro.lua"]=slurp("examples/scripts/intro.lua");
        check(!f.files["scripts/init.lua"].empty()&&!f.files["scripts/intro.lua"].empty(),"the example scripts are readable");
        Host h=f.host();
        auto base=h.command;
        std::vector<std::string> open;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="menu_open"&&!args.empty())open.push_back(args[0].text);
            if(name=="menu_close"&&!args.empty())open.erase(std::remove(open.begin(),open.end(),args[0].text),open.end());
            if(name=="menu_is_open")return Value(!args.empty()&&std::find(open.begin(),open.end(),args[0].text)!=open.end());
            if(name=="menu_alpha_get")return Value(1.0);
            return r;
        };
        f.engine.start(h);f.engine.init();
        f.engine.emit("menu_state",{Value(0)});
        check(f.sent("menu_open intro_press dialogs/intro_press.xml")==1&&f.sent("input_capture enter true")==1,"state 0 opens the black press-enter page and takes Enter");
        int now=0;auto run=[&](int ms) { for(int t=0;t<ms;t+=50) { now+=50;f.engine.frame(now); } };
        run(800);
        f.engine.emit("key_down",{Value(std::string("enter"))});
        run(600);
        check(f.sent("menu_close intro_press")==1&&f.sent("menu_open intro_logo dialogs/intro_logo.xml")==1,"Enter fades the first page out and the logo page in");
        run(3500);
        check(f.sent("menu_close intro_logo")==1&&f.sent("menu_splash_continue")==1&&f.sent("input_capture enter false")==1,"after the logo the game's menu is opened and Enter is given back");
        f.engine.emit("menu_state",{Value(1)});
        check(f.sent("menu_alpha mainmenu #0")>=1&&f.count("ERROR")==0,"the main menu starts transparent and fades in, without script errors");
        bool flies=false;for(const auto& c:f.commands)if(!c.compare(0,19,"menu_move mainmenu "))flies=true;
        run(100);
        for(const auto& c:f.commands)if(!c.compare(0,19,"menu_move mainmenu "))flies=true;
        check(flies||f.sent("menu_x mainmenu start")>=1,"the menu buttons fly in");
        f.engine.stop();
    }
    { // the in-game smoke test walks splash -> menu -> level and ends with a verdict and game.quit (stub host: its checks fail, the flow must not)
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/init.lua"]=slurp("examples/scripts/init.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");
        f.files["scripts/intro.lua"]=slurp("examples/scripts/intro.lua");
        f.files["scripts/smoke.lua"]=slurp("examples/scripts/smoke.lua");
        f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");
        f.saved="{[\"runs\"]=5,[\"smoke\"]=true}";f.hasSaved=true;
        check(!f.files["scripts/smoke.lua"].empty(),"the smoke script is readable");
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="menu_is_open")return Value(true);
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.sent("menu_open intro_press dialogs/intro_press.xml")==0,"smoke mode skips the intro");
        f.engine.emit("menu_state",{Value(0)});
        int now=0;auto run=[&](int ms) { for(int t=0;t<ms;t+=50) { now+=50;f.engine.frame(now); } };
        run(3000);
        check(f.sent("menu_splash_continue")==1,"smoke leaves the splash screen");
        f.engine.emit("menu_state",{Value(1)});
        run(1200);
        check(f.sent("game_start_level level_peep")==1,"smoke starts the level from the main menu");
        f.engine.levelStart("level_peep");
        for(int i=0;i<30000&&!f.logged("SMOKE RESULT");++i)f.engine.tick();
        check(f.logged("SMOKE RESULT pass=")&&f.sent("game_quit")==1&&f.logged("SMOKE ok level_start event"),"smoke ends with a verdict and closes the game");
        check(f.count("ERROR")==0,"smoke raises no script errors");
        if(f.count("ERROR"))for(const auto& l:f.log)if(l.find("ERROR")!=std::string::npos||l.find("FAIL")!=std::string::npos)std::cout<<"  "<<l<<"\n";
        f.engine.stop();
    }
    { // speech bubbles and dialogs (examples/scripts/speech.lua)
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");
        check(!f.files["scripts/speech.lua"].empty(),"the speech script is readable");
        f.files["scripts/init.lua"]=R"(
            local speech = require("speech")
            log("say", speech.say("neighbor", "Who is there?!", { time = 500 }), speech.active("neighbor"))
            log("say woody", speech.say("woody", "Hi", { time = 700 }))
            local d = speech.dialog({ { "woody", "Hi", time = 300 }, { fn = function() log("step fn") end }, { wait = 100 }, { "neighbor", "You again?", time = 300 } },
                                    function() log("dialog finished") end)
        )";
        f.engine.start(f.host());f.engine.init();
        int now=0;auto run=[&](int ms) { for(int t=0;t<ms;t+=33) { now+=33;f.engine.frame(now); } };
        run(100);
        check(f.logged("say true true")&&f.logged("say woody true"),"speech.say shows a bubble and reports it active");
        check(f.sent("bubble_say neighbor Who is there?! cloud")==1,"the neighbor gets the cloud");
        check(f.sent("bubble_say woody Hi nil")>=1,"Woody gets the native bubble");
        run(900);
        check(f.sent("bubble_hide neighbor")>=1,"bubbles go away when their time is up");
        run(1500);
        check(f.logged("step fn")&&f.logged("dialog finished"),"a dialog plays its lines, steps and pauses in order");
        check(f.errors()==false,"speech raises no script errors");
        f.engine.stop();
    }
    { // a normal run (no "smoke" in the store) never loads the smoke test
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/init.lua"]=slurp("examples/scripts/init.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");
        f.files["scripts/intro.lua"]=slurp("examples/scripts/intro.lua");
        f.files["scripts/smoke.lua"]=slurp("examples/scripts/smoke.lua");
        f.engine.start(f.host());f.engine.init();
        check(!f.logged("SMOKE")&&f.sent("game_quit")==0,"without the store flag the smoke test stays off");
        f.engine.stop();
    }
    { // the intro example without its pages installed: no one is stuck on the start screen
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/init.lua"]=slurp("examples/scripts/init.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");
        f.files["scripts/intro.lua"]=slurp("examples/scripts/intro.lua");
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="menu_open")return Value(false);                 // the page XML is not there
            if(name=="menu_is_open")return Value(false);
            return r;
        };
        f.engine.start(h);f.engine.init();
        f.engine.emit("menu_state",{Value(0)});
        for(int t=50;t<=2000;t+=50)f.engine.frame(t);
        check(f.sent("menu_splash_continue")==1&&f.sent("input_capture enter false")==1&&f.count("ERROR")==0,"a missing intro page goes straight to the menu");
        f.engine.stop();
    }
    { // helpers, script.run, table output and level-name completion
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("math", math.clamp(5, 0, 3), math.lerp(0, 10, 0.25), math.round(2.6), math.round(7, 5), math.sign(-3), math.dist(0, 0, 3, 4))
            local parts = ("a,b,,c"):split(",")
            log("str", #parts, parts[3] == "", ("  hi  "):trim(), ("lir/tv"):starts("lir/"), ("x.lua"):ends(".lua"))
            local t = { 3, 1, { deep = true } }
            local c = table.copy(t)
            log("tab", c ~= t and c[3] ~= t[3] and c[3].deep, table.count({ a = 1, b = 2 }), table.contains(t, 1), table.find(t, 1))
            log("dump", table.dump({ 1, 2, name = "tv", sub = { x = 1 } }))
            log("run", script.run("tools/add", 2, 3), script.exists("tools/add"), script.exists("nope"), pcall(script.run, "../x"))
            log("list", #object.list())
            local info = actor.info("neighbor")
            log("actors", table.concat(actor.list(), ","), actor.exists("woody"), actor.exists("ghost"), info.name, info.room, info.x, info.routine, actor.info("ghost"))
        )";
        f.files["scripts/tools/add.lua"]=R"( local a, b = ... return a + b )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="object_names")return Value(std::string("lir/tv\nlir/sofa\nkit/fridge\nwoody\n"));
            if(name=="actor_list")return Value(std::string("woody\nneighbor\n"));
            if(name=="actor_path")return Value(true);
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("actors neighbor,woody true false neighbor"),"actor.list/exists/info");
        check(f.logged("math 3 2.5 3 5 -1 5.0"),"math helpers");
        check(f.logged("str 4 true hi true true"),"string helpers");
        check(f.logged("tab true 2 true 2"),"table helpers");
        check(f.logged("dump { 1, 2, name = \"tv\", sub = { x = 1 } }"),"table.dump shows contents");
        check(f.logged("run 5 true false false"),"script.run runs a script file with arguments; bad names are refused");
        check(f.logged("list 4"),"object.list gives the level's names");
        Value c1=f.engine.complete("object.move(\"li");
        Value c2=f.engine.complete("object.effect(\"lir/t");
        Value c3=f.engine.complete("actor.walk(\"woody\", \"ki");
        check(c1.type==Value::Text&&c1.text.compare(0,17,"object.move(\"lir\n")==0&&c1.text.find("lir/sofa")!=std::string::npos
            &&c2.type==Value::Text&&c2.text.compare(0,23,"object.effect(\"lir/tv\"\n")==0
            &&c3.type==Value::Text&&c3.text.find("actor.walk(\"woody\", \"kit")==0,
            "Tab inside quotes completes object, actor and room names of the level");
        check(!f.errors(),"no script errors");
        f.engine.stop();
    }
    { // short Lua routes for any actor
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("bad", pcall(actor.path, "woody", {}), pcall(actor.path, "woody", { { go = "a", wait = 1 } }), pcall(actor.path, "woody", { { use = "a" } }))
            actor.path("neighbor", { { go = "lir/sofa" }, { wait = 5 }, { act = "shout0" } }, { on_done = function(ok) log("route done", ok) end })
            log("paths", table.concat(actor.paths(), ","))
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.logged("bad false false false")&&f.logged("paths neighbor")&&f.commands.back()=="actor_go neighbor lir/sofa false","route starts with its first step");
        f.engine.emit("actor_done",{Value("woody"),Value("go"),Value(1)});
        for(int i=0;i<8;++i)f.engine.tick();
        check(f.commands.back()=="actor_go neighbor lir/sofa false","done of another actor does not advance the route");
        f.engine.emit("actor_done",{Value("neighbor"),Value("go"),Value(1)});
        for(int i=0;i<20;++i)f.engine.tick();
        check(f.commands.back()=="actor_use neighbor neighbor shout0 false","next steps follow after the wait");
        f.engine.emit("actor_done",{Value("neighbor"),Value("use"),Value(1)});
        for(int i=0;i<8;++i)f.engine.tick();
        check(f.logged("route done true")&&!f.errors(),"route finishes and reports");
        f.engine.stop();
    }
    { // puppet mode reaches the host
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("puppet", actor.puppet("neighbor"), actor.is_puppet("neighbor"), actor.puppet("neighbor", false), pcall(actor.puppet, ""))
        )";
        f.engine.start(f.host());f.engine.init();
        bool on=false,off=false;
        for(const auto& c:f.commands) { if(c=="actor_puppet neighbor true")on=true; if(c=="actor_puppet neighbor false")off=true; }
        check(on&&off&&f.logged("puppet true true true false")&&!f.errors(),"actor.puppet switches puppet mode and refuses an empty name");
        f.engine.stop();
    }
    { // control of another actor reaches the host
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("control", actor.control("neighbor"), actor.control("woody", false), pcall(actor.control, ""), actor.controlled())
        )";
        f.engine.start(f.host());f.engine.init();
        bool on=false,back=false;
        for(const auto& c:f.commands) { if(c=="actor_control neighbor true")on=true; if(c=="actor_control woody false")back=true; }
        check(on&&back&&f.logged("control true true false")&&!f.errors(),"actor.control sends the camera flag and refuses an empty name");
        f.engine.stop();
    }
    { // per-actor items reach the host
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("items", actor.give("neighbor", "key", 2), actor.item("neighbor", "key"), pcall(actor.give, "neighbor", "key", "x"))
        )";
        f.engine.start(f.host());f.engine.init();
        bool gave=false,asked=false;
        for(const auto& c:f.commands) { if(c=="actor_give neighbor key #2")gave=true; if(c=="actor_item neighbor key")asked=true; }
        check(gave&&asked&&!f.errors(),"actor.give and actor.item reach the host");
        f.engine.stop();
    }
    { // object actions are listed and a left click uses a random one while another actor is controlled
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("list", #action.list("lir/sofa", "neighbor"), pcall(action.list, 5))
            actor.click_use(true, function(object, act) return act ~= "skip" end)
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="action_list")return Value(std::string("sit"+std::string(1,char(10))+"skip"));
            if(name=="actor_controlled")return Value(std::string("neighbor"));
            return base(name,args); };
        f.engine.start(h);f.engine.init();
        f.engine.emit("hover",{Value("lir/sofa"),Value(false)});f.engine.emit("mouse_down",{Value("left"),Value(1),Value(2)});
        bool used=false;
        for(const auto& c:f.commands) if(c.rfind("actor_use neighbor lir/sofa sit",0)==0)used=true;
        check(f.logged("list 2")&&!f.errors(),"action.list returns the host names");
        check(used,"click_use makes the controlled actor use an allowed action");
        f.engine.stop();
    }
    { // scene layer: busy flag, helpers refuse to run outside a scene, an error inside a scene is logged and releases it
        Fixture f;
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");
        f.files["scripts/init.lua"]=R"(
            local scene = require("scene")
            outside = pcall(scene.meet, "woody", "neighbor", { room = "lir" })
            on("level_start", function()
              started = scene.play(function() scene.wait_until(function() return false end, 3) error("boom") end, { name = "t" })
              again = scene.play(function() end)
              busy_now = scene.busy()
            end)
        )";
        Host h=f.host();
        f.engine.start(h);f.engine.init();f.engine.levelStart("level_peep");
        for(int i=0;i<20;++i)f.engine.tick();
        check(f.logged("scene 't' failed")&&f.logged("boom"),"a scene error is logged with the scene name");
        f.files["scripts/probe.lua"]="";
        f.engine.stop();
    }
    { // game.logicfps reads or sets the logic rate through the host
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            on("level_start", function()
              game.logicfps() game.logicfps(24) game.logicfps(24.9)
              local a = pcall(game.logicfps, 0)
              local b = pcall(game.logicfps, 97)
              local c = pcall(game.logicfps, "x")
              log(tostring(a) .. tostring(b) .. tostring(c))
            end)
        )";
        Host h=f.host();
        f.engine.start(h);f.engine.init();f.engine.levelStart("level_peep");
        for(int i=0;i<5;++i)f.engine.tick();
        check(f.sent("game_logicfps")==1&&f.sent("game_logicfps #24")==2&&f.logged("falsefalsefalse"),"game.logicfps asks for or sets the rate and refuses bad numbers");
        f.engine.stop();
    }
    { // score / goal / win / lose reach the host as commands
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            on("level_start", function()
              score.add(10) score.set(40) goal.set(0) goal.set() game.win() game.lose()
              bad = pcall(score.add, "x")
            end)
        )";
        Host h=f.host();
        f.engine.start(h);f.engine.init();f.engine.levelStart("level_peep");
        for(int i=0;i<5;++i)f.engine.tick();
        check(f.sent("score_add * #10")==1&&f.sent("score_set * #40")==1&&f.sent("goal_set * #0")==1&&f.sent("goal_set * #-1")==1&&f.sent("level_win *")==1&&f.sent("level_lose *")==1,"score, goal, win and lose commands are sent");
        f.engine.stop();
    }
    { // menu.markdown: the parser and the layout (one text element per block, stacked by the measured height)
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            local b = menu.markdown_parse([==[
# Title

Hello **world** and `code`.
Second line.

- one
- two
1. first
> quoted
---
```
raw *x*
```
**All bold**]==])
            kinds = {}
            for i, blk in ipairs(b) do kinds[i] = blk.kind end
            parsed = table.concat(kinds, ",")
            para = b[2].text
            codeText = b[8].text
            boldFlag = b[#b].bold
            log("MD " .. parsed .. "|" .. para .. "|" .. codeText .. "|" .. tostring(boldFlag))
            on("level_start", function() h = menu.markdown("p", "m", "# Hi\nText") end)
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) { Value r=base(name,args); if(name=="menu_is_open")return Value(true); return r; };
        f.engine.start(h);f.engine.init();
        check(!f.errors(),"menu.markdown loads without script errors");
        check(f.logged("MD h1,p,li,li,li,quote,hr,code,p|Hello world and code. Second line.|raw *x*|true"),"menu.markdown_parse reads headings, lists, quote, rule, code and bold");
        f.engine.levelStart("level_peep");
        for(int i=0;i<3;++i)f.engine.tick();
        int adds=0;for(const auto& c:f.commands)if(c.rfind("menu_add_text p m_",0)==0)++adds;
        check(adds==2,"menu.markdown adds one text element per block");
        f.engine.stop();
    }
    { // a wardrobe (enter + leave) is entered, used at random inside and left; clicking Woody catches him
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            actor.click_use(true)
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="action_list")return Value(std::string("enter"+std::string(1,char(10))+"leave"+std::string(1,char(10))+"hide"));
            if(name=="actor_controlled")return Value(std::string("neighbor"));
            return base(name,args); };
        f.engine.start(h);f.engine.init();
        auto click=[&](const char* over,const char* button) { f.engine.emit("hover",{Value(over),Value(false)});f.engine.emit("mouse_down",{Value(button),Value(1),Value(2)}); };
        click("lir/closet","left");click("lir/closet","left");click("lir/closet","right");click("woody","left");
        int enter=0,hide=0,leave=0,caught=0;
        for(const auto& c:f.commands) {
            if(c.rfind("actor_use neighbor lir/closet enter",0)==0)++enter;
            if(c.rfind("actor_use neighbor lir/closet hide",0)==0)++hide;
            if(c.rfind("actor_use neighbor lir/closet leave",0)==0)++leave;
            if(c.rfind("level_catch",0)==0)++caught;
        }
        check(enter==1&&hide==1&&leave==1&&caught==1&&!f.errors(),"wardrobe: enter, random other action, leave; Woody click catches");
        f.engine.stop();
    }
    { // door.define reaches the host with its numbers; wrong input is an error
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("door", door.define{ level = "level_sofa", from = "kit", to = "bal", x = 300, back_x = -250 })
            log("bad", pcall(door.define, { level = "level_sofa", from = "kit" }), pcall(door.define, { level = "a", from = "b", to = "c", x = "no" }))
        )";
        f.engine.start(f.host());f.engine.init();
        bool sent=false;
        for(const auto& c:f.commands)if(c=="door_define level_sofa kit bal doorleft #1 #300 #0 #-250 #0 #1000")sent=true;
        check(sent&&f.logged("bad false")&&!f.errors(),"door.define sends the door to the host and checks its input");
        f.engine.stop();
    }
    { // the "hold the item" example game: held in the target it is won, left alone far away it is lost
        std::ifstream in("examples/scripts/hold.lua",std::ios::binary);
        std::string source((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
        Fixture f;
        f.files["scripts/hold.lua"]=source;
        f.files["scripts/init.lua"]=R"(
            local hold = require("hold")
            local calm = function() return 0.5 end
            local a = hold.new{ cx = 100, cy = 100, radius = 40, random = calm, kick = 0 }
            local result_a
            for i = 1, 400 do result_a = a:step(100, 100, true) if result_a ~= "play" then break end end
            local b = hold.new{ cx = 100, cy = 100, radius = 10, x = 180, y = 180, random = calm, kick = 0, pull = 0 }
            local result_b
            for i = 1, 400 do result_b = b:step(0, 0, false) if result_b ~= "play" then break end end
            log("hold", result_a, result_b, a.progress, b.progress)
        )";
        f.engine.start(f.host());f.engine.init();
        check(!source.empty()&&f.logged("hold won lost 100 0")&&!f.errors(),"hold game: kept in the target = won, left outside = lost");
        f.engine.stop();
    }
    { // the crowbar game: on the goal it is won, off it lost; starting it sends the neighbor to the player's room
        std::ifstream in("examples/scripts/crowbar.lua",std::ios::binary);
        std::string source((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
        Fixture f;
        f.files["scripts/crowbar.lua"]=source;
        f.files["scripts/init.lua"]=R"(
            local crowbar = require("crowbar")
            local calm = function() return 0.5 end
            local a = crowbar.new{ random = calm, progress = 0.3 }
            local win
            for i = 1, 300 do win = a:step(80, 80) if win ~= "play" then break end end
            local b = crowbar.new{ random = calm, progress = 0.3 }
            local lose, off
            for i = 1, 300 do lose = b:step(5, 5) off = b.on == false if lose ~= "play" then break end end
            log("crowbar", win, lose, a.progress, b.progress, off)
            local c = crowbar.new{ random = calm }
            c:step(1000, 80)
            log("crowbar clamp", c.clamped, math.floor(c.mx))
            local m, last, widest = crowbar.new{}, 0, 0
            local peak = 0
            for i = 1, 400 do m:step(80, 80) widest = math.max(widest, math.abs(m.jx - last)) peak = math.max(peak, math.abs(m.jx)) last = m.jx end
            log("crowbar smooth", widest <= 22 * 1.7 * 2 * 0.10 + 0.01, peak > 10)
            crowbar.start{ on_win = function() log("crowbar callback win") end, on_lose = function() log("crowbar callback lose") end }
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            if(name=="menu_open"||name=="menu_is_open")return Value(true);
            if(name=="input_mouse_x")return Value(710);
            if(name=="input_mouse_y")return Value(126);
            if(name=="actor_room")return Value(std::string("lir"));
            if(name=="camera_state")return Value(std::string("10 20 1600 800"));
            if(name=="camera_centre")return Value(std::string("-300 -40"));
            return base(name,args); };
        f.engine.start(h);f.engine.init();
        for(unsigned t=0;t<=6000;t+=40)f.engine.frame(t);
        bool sent=false;
        for(const auto& c:f.commands)if(c.rfind("actor_go neighbor lir",0)==0)sent=true;
        bool captured=false,placed=false,warped=false,cropped=false;
        for(const auto& c:f.commands) {
            if(c.rfind("menu_crop crowbar green #3 #0 ",0)==0)cropped=true;   // reveal (kind 3) from the bottom (side 0)
            if(c.rfind("input_capture mouse_left,mouse_right,mouse_middle",0)==0)captured=true;
            if(c.rfind("menu_place crowbar #630 #46",0)==0)placed=true;
            if(c.rfind("input_warp #710 #126",0)==0)warped=true;
        }
        check(!source.empty()&&f.logged("crowbar won lost 1 0 true")&&f.logged("crowbar clamp true 184")&&f.logged("crowbar smooth true true")&&sent&&captured&&placed&&warped&&cropped&&f.logged("crowbar callback win")&&!f.errors(),"crowbar game: goal = won (callback), off = lost, neighbor runs to the player's room, field above him, pointer in its centre, mouse captured");
        f.engine.stop();
    }
    { // speech.say in cloud mode uses the game's own bubble
        auto slurp=[](const char* path) { std::string s;FILE* fp=nullptr;if(fopen_s(&fp,path,"rb")==0&&fp) { char b[4096];size_t n;while((n=fread(b,1,sizeof b,fp))>0)s.append(b,n);fclose(fp); } return s; };
        Fixture f;
        f.files["scripts/speech.lua"]=slurp("examples/scripts/speech.lua");f.files["scripts/duel.lua"]=slurp("examples/scripts/duel.lua");f.files["scripts/scene.lua"]=slurp("examples/scripts/scene.lua");f.files["scripts/help.lua"]=slurp("examples/scripts/help.lua");
        f.files["scripts/init.lua"]=R"(
            local speech = require("speech")
            log("native", speech.say("woody", "Hello there", { time = 300 }))
        )";
        f.engine.start(f.host());f.engine.init();
        for(int t=0,now=0;t<800;t+=33){now+=33;f.engine.frame(now);}
        check(f.logged("native true")&&f.sent("bubble_say woody Hello there nil")==1,"speech.say gives Woody the native bubble by default");
        check(f.sent("bubble_hide woody")==1&&f.sent("menu_open speech_1 dialogs/speech_bubble_0.xml")==0,"the own bubble is hidden again and no page is opened");
        f.engine.stop();
    }
    { // bubble.show / bubble.hide become host commands; bad arguments are errors
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            bubble.show("neighbor", "lir/sofa", "description")
            bubble.hide("neighbor")
            log("badbubble", pcall(bubble.show, "neighbor", "lir/sofa"))
            bubble.say("woody", "Any text", { time = 100 })
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) { return base(name,args); };
        f.engine.start(h);f.engine.init();f.engine.frame(0);
        bool show=false,hide=false;
        for(const auto& c:f.commands) {
            if(c=="bubble_show neighbor lir/sofa description")show=true;
            if(c=="bubble_hide neighbor")hide=true;
        }
        check(show&&hide&&f.logged("badbubble false")&&!f.errors(),"bubble.show / bubble.hide send host commands; missing names are an error");
        check(f.sent("bubble_say woody Any text nil")==1,"bubble.say sends the text to the host");
        for(int t=0;t<300;t+=33)f.engine.frame(33+t);
        check(f.sent("bubble_hide woody")==1,"bubble.say with time hides the bubble again");
        f.engine.stop();
    }
    { // menu.crop / object.crop: shapes become host commands, mistakes are errors
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("c1", menu.crop("p","e",{ reveal = "left", amount = 0.5 }))
            menu.crop("p","e",{ x = 1, y = 2, w = 3, h = 4, invert = true })
            menu.crop("p","e",{ circle = true, r = 40 })
            menu.crop("p","e",{ sweep = 0.25, from = 90, ccw = true })
            menu.crop("p","e",nil)
            object.crop("lir/tv",{ reveal = "top", amount = 2 })
            log("bad", pcall(menu.crop, "p", "e", { reveal = "middle" }))
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            return base(name,args); };
        f.engine.start(h);f.engine.init();f.engine.frame(0);
        int crops=0;bool left=false,top=false;
        for(const auto& c:f.commands) {
            if(c.rfind("menu_crop p e",0)==0)++crops;
            if(c.rfind("menu_crop p e #3 #2 #0",0)==0)left=true;
            if(c.rfind("effect_crop lir/tv #3 #1 #1",0)==0)top=true;
        }
        bool ok=crops==5&&left&&top&&f.logged("bad false");
        check(ok&&!f.errors(),"menu.crop builds shapes (reveal side, rectangle, circle, sweep, clear); an unknown side is an error");
        f.engine.stop();
    }
    { // a refused step is skipped; stopping a route
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            actor.path("woody", { { go = "kit/none" }, { wait = 3 } }, { loop = true })
            log("stop", actor.path_stop("woody"), actor.path_stop("woody"), #actor.paths())
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) { if(name=="actor_go")return Value(false); return base(name,args); };
        f.engine.start(h);f.engine.init();
        for(int i=0;i<40;++i)f.engine.tick();
        check(f.logged("stop true false 0")&&!f.errors(),"actor.path_stop ends a route");
        f.engine.stop();
    }
    { // button hover: glow and a small slide, smoothly; back on leave
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("h", menu.hover("mainmenu", { "start" }, { dx = 5, glow = 0.25, time = 100 }), menu.hover("mainmenu", "start", { dx = 5, glow = 0.25, time = 100 }),
                pcall(menu.glow, "mainmenu", "start", 2))
        )";
        Host h=f.host();
        auto base=h.command;
        double bx=248;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="menu_x")return Value(bx);
            if(name=="menu_y")return Value(286.0);
            if(name=="menu_move"&&args.size()>3)bx=args[2].number;
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("h true true false"),"menu.hover takes a button or a list; glow is checked");
        f.engine.frame(0);
        f.engine.emit("menu_event",{Value(std::string("mainmenu")),Value(std::string("start")),Value(std::string("enter"))});
        for(int t=50;t<=300;t+=50)f.engine.frame(t);
        size_t glowsSent=0;for(const auto& c:f.commands)if(!c.compare(0,23,"menu_glow mainmenu star"))++glowsSent;
        check(bx==253&&glowsSent>=2,"on enter the button slides 5 px right and glows up smoothly (handlers set once)");
        f.engine.emit("menu_event",{Value(std::string("mainmenu")),Value(std::string("start")),Value(std::string("leave"))});
        for(int t=350;t<=700;t+=50)f.engine.frame(t);
        check(bx==248&&f.sent("menu_glow mainmenu start #0")>=1&&!f.errors(),"on leave it slides back and the glow goes");
        f.engine.stop();
    }
    { // page transparency and screen fades
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("a", menu.alpha("splash", 0.5), pcall(menu.alpha, "splash", "x"), pcall(menu.fade, "splash", 2), pcall(menu.fade, "splash", 0, 100, "zigzag"))
            log("f", menu.fade("mainmenu", 0, 100, "linear", function(p) log("faded", p) end))
            log("s", screen.fade_out(200))
        )";
        Host h=f.host();
        auto base=h.command;
        double alpha=1.0;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="menu_alpha_get")return Value(alpha);
            if(name=="menu_alpha"&&args.size()>1)alpha=args[1].number;
            if(name=="menu_is_open")return Value(false);
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("a true false false false")&&f.logged("f true")&&f.logged("s true")&&f.sent("menu_open _fade dialogs/screen_fade.xml")==1,
            "menu.alpha, menu.fade and screen.fade_out check their arguments and open the black page");
        f.engine.frame(0);f.engine.frame(50);
        f.engine.frame(250);
        check(f.count("faded mainmenu")==1&&!f.errors(),"a fade runs on the interface clock and calls done once");
        f.engine.stop();
    }
    { // camera
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("pos", camera.pos()) log("size", camera.size())
            log("set", camera.set(400, 10), camera.move_to(800, 0), pcall(camera.set, "a", 1), pcall(camera.move_to, 1, 1, -1))
            log("center", camera.center("lir/tv"), camera.center("lir/tv", true))
            log("shake", camera.shake(100, 0))
            log("tw", camera.move_to(800, 0, 4, "linear"))
        )";
        f.files["scripts/levels/level_peep.lua"]=R"( log("follow", camera.follow("neighbor"), camera.following()) )";
        Host h=f.host();
        auto base=h.command;
        int offX=-400,offY=0;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="camera_state")return Value(std::to_string(offX)+" "+std::to_string(offY)+" 1600 600");
            if(name=="camera_centre")return Value(std::string("-300 -40"));
            if(name=="camera_hold"&&args.size()>2&&args[2].flag) { offX=static_cast<int>(args[0].number);offY=static_cast<int>(args[1].number); }
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.logged("pos 400 0")&&f.logged("size 800 512 1600 600")&&f.logged("set true true false false")&&f.logged("center true true")
            &&f.logged("shake true")&&f.logged("tw true"),"camera calls and argument checks");
        check(f.sent("camera_hold #-400 #-10 true")==1&&f.sent("camera_target #-800 #0")==1&&f.sent("camera_target #-300 #-40")==1
            &&f.sent("camera_hold #-300 #-40 true")==1&&f.sent("camera_shake #64 #1")==1,"positions turn into the scene's offsets");
        for(int i=0;i<5;++i)f.engine.tick();
        // from (300, 40), where camera.center(..., true) left it, to (800, 0) in 4 linear ticks
        check(f.sent("camera_hold #-425 #-30 true")==1&&f.sent("camera_hold #-550 #-20 true")==1&&f.sent("camera_hold #-675 #-10 true")==1&&f.sent("camera_hold #-800 #0 true")>=1&&offX==-800,"a scripted slide steps in ticks and is held at the end");
        f.engine.levelStart("level_peep");
        f.engine.tick();
        check(f.logged("follow true neighbor")&&f.sent("camera_hold #-300 #-40 true")>=3&&!f.errors(),"follow keeps the object in the middle each tick");
        f.engine.stop();                         // the level end releases the camera through h.command, whose captures end with this block
        check(f.sent("camera_hold #0 #0 false")>=1,"the camera is given back when the level ends");
    }
    { // object effects and effect tweens
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("fx", object.effect("lir/tv", { alpha = 0.5, tint = { 1, 0.5, 0 }, blend = "screen" }),
                pcall(object.effect, "lir/tv", { alpha = 2 }), pcall(object.effect, "lir/tv", { blend = "glow" }), pcall(object.effect, "lir/tv", { tint = { 1 } }))
            local e = object.effects("lir/tv")
            log("state", e.alpha, e.tint[2], e.tint[4], e.blend)
            log("keep", object.effect("lir/tv", { add = { 0.5, 0, 0 } }))
            log("tw", object.tween("lir/tv", { alpha = 0, time = 2, ease = "linear" }))
        )";
        f.files["scripts/levels/level_peep.lua"]=R"( log("clear", object.effect("lir/tv", nil)) )";
        f.engine.start(f.host());f.engine.init();
        // numbers print as integers in this fixture: both sends (with and without add 0.5) read the same
        check(f.sent("effect_set lir/tv #0 #1 #0 #0 #1 #0 #0 #0 screen")==2&&f.logged("fx true false false false")&&f.logged("state 0.5 0.5 1 screen")
            &&f.logged("keep true")&&f.logged("tw true"),
            "object.effect sends the whole effect; fields left out keep their value");
        const size_t before=f.commands.size();
        f.engine.tick();f.engine.tick();f.engine.tick();
        size_t effectSends=0,moves=0;
        for(size_t i=before;i<f.commands.size();++i) { if(!f.commands[i].compare(0,10,"effect_set"))++effectSends; if(!f.commands[i].compare(0,11,"object_move"))++moves; }
        check(effectSends==3&&moves==0&&f.commands.back()=="effect_set lir/tv #0 #1 #0 #0 #1 #0 #0 #0 screen","an effect tween steps the effect each tick and does not move the object");
        f.engine.levelStart("level_peep");
        check(f.sent("effect_clear lir/tv")==1&&f.logged("clear true")&&!f.errors(),"object.effect(name, nil) clears it");
    }
    { // input
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("cap", input.capture({ "w", "mouse_left" }), input.capture("d", false), pcall(input.capture, {}), pcall(input.capture, { "a,b" }))
            log("held", input.held("shift"), pcall(input.held, 5))
            on("key_down", function(k) log("down", k) end)
        )";
        f.engine.start(f.host());f.engine.init();
        f.engine.emit("key_down",{Value(std::string("w"))});
        check(f.sent("input_capture w,mouse_left true")==1&&f.sent("input_capture d false")==1&&f.logged("cap true true false false")
            &&f.sent("input_held shift")==1&&f.logged("held true false")&&f.logged("down w")&&!f.errors(),"input commands reach the host; key events reach handlers");
    }
    { // sounds and music
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("snd", sound.play("SFX/Applause.wav"), sound.play("sfx/applause.wav", 2, -1), pcall(sound.play, "../x.wav"), pcall(sound.play, "sfx/a.txt"))
            log("mus", music.play("music/ingame1_fast.mp3", 300), music.stop(), music.reset(), sound.jingle("music/jingle_joke.mp3"))
        )";
        f.files["scripts/levels/level_peep.lua"]=R"( log("lvl", music.play("music/ingame1_fast.mp3"), music.reset()) )";
        f.engine.start(f.host());f.engine.init();
        check(f.sent("sound_play sfx/applause.wav #1 #0")==2                    // volume 1 / pan 0.5 and the clamped 2 / -1 (numbers print as integers here)
            &&f.sent("sound_music_add script:music/ingame1_fast.mp3 music/ingame1_fast.mp3")==1&&f.sent("sound_music_play script:music/ingame1_fast.mp3 #300")==1
            &&f.sent("sound_music_stop")==1&&f.sent("sound_jingle music/jingle_joke.mp3")==1&&f.logged("snd true true false false")&&f.logged("mus true true false true"),
            "sounds and menu music reach the host; paths are checked");
        f.engine.levelStart("level_peep");
        check(f.sent("world_music script:music/ingame1_fast.mp3")==1&&f.sent("world_music *")==1&&f.logged("lvl true true")&&!f.errors(),
            "on a level music goes through the world (override key), reset gives the game's music back");
    }
    { // runtime properties
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("flag", object.game_flag("lir/sofa", "hideout", true), pcall(object.game_flag, "lir/sofa", "shiny"), pcall(object.game_flag, "lir/sofa", "hideout", 1))
            log("spot", object.set_hotspot("lir/tv", "woody", 500.7, 420), object.set_hotspot("lir/tv", "woody", 1, 2, false))
            log("speed", actor.speed("woody", "mg0"))
            log("set", actor.set_speed("woody", "mg0", 12), actor.set_speed("woody", "mg0", 12, 3, 0), pcall(actor.set_speed, "woody", "mg0", 0))
            log("style", actor.style("neighbor"), actor.style("neighbor", "run"), pcall(actor.style, "neighbor", "fly"))
        )";
        Host h=f.host();
        auto base=h.command;
        h.command=[&](const std::string& name,const std::vector<Value>& args) {
            Value r=base(name,args);
            if(name=="actor_speed")return Value(std::string("7 2 1"));
            if(name=="actor_style")return Value(2);
            return r;
        };
        f.engine.start(h);f.engine.init();
        check(f.sent("object_flag_set lir/sofa hideout true")==1&&f.sent("object_hotspot_set lir/tv woody #500 #420 true")==1
            &&f.sent("object_hotspot_set lir/tv woody #1 #2 false")==1&&f.sent("actor_speed_set woody mg0 12\n\n")==1&&f.sent("actor_speed_set woody mg0 12\n3\n0")==1
            &&f.sent("actor_style_set neighbor #2")==1,"property commands reach the host");
        check(f.logged("flag true false false")&&f.logged("spot true true")&&f.logged("speed 7 2 1")&&f.logged("set true true false")
            &&f.logged("style run true false")&&!f.errors(),"property results and argument checks");
    }
    { // live action records
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("set", action.set("lir/tv", "use", { time = 30.6 }), action.set("lir/tv", "use", { actoranim = "" }, "woody"),
                action.set("lir/tv", "use", { always = true }))
            log("bad", pcall(action.set, "lir/tv", "use", { color = 1 }), pcall(action.set, "lir/tv", "use", { time = "x" }),
                pcall(action.set, "lir/tv", "use", 5), pcall(action.set, "lir/tv", "use", { objanim = "a\nb" }))
            log("get", action.get("lir/tv", "use"))
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.commands.size()>=4&&f.commands[0]=="action_set lir/tv use \ntime\n30"&&f.commands[1]=="action_set lir/tv use woody\nactoranim\n"
            &&f.commands[2]=="action_set lir/tv use \nalways\n1"&&f.commands[3]=="action_get lir/tv use ","action.set and action.get reach the host");
        check(f.logged("set true true true")&&f.logged("bad false false false false")&&f.logged("get nil")&&!f.errors(),"action.set checks fields and values");
    }
    { // world sprites
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("def", gfx.define{ level = "level_peep", name = "lir/ghost", room = "lir", x = 300.4, y = 280, layer = 12,
                frames = { "g1.tga", "g2.TGA" }, animations = { zz = { frames = { "z.tga" } }, fly = { frames = { "f1.tga", "f2.tga" }, type = "loop" } },
                region = { x = 1, y = 2, w = 3, h = 4 } })
            log("reuse", gfx.define{ level = "level_peep", name = "kit/tv2", gfx = "lir/tv", room = "kit", layer = 3 })
            log("bad", pcall(gfx.define, { level = "level_peep", name = "gh ost", frames = { "a.tga" } }),
                pcall(gfx.define, { level = "level_peep", name = "lir/g", frames = { "a.png" } }),
                pcall(gfx.define, { level = "level_peep", name = "lir/g", frames = {} }),
                pcall(gfx.define, { level = "level_peep", name = "lir/../x", frames = { "a.tga" } }),
                pcall(gfx.define, { level = "level_peep", name = "lir/g", frames = { "a.tga" }, animations = { ms = { frames = { "b.tga" } } } }),
                pcall(gfx.define, { level = "level_peep", name = "lir/g" }),
                pcall(gfx.define, { level = "level_peep", name = "lir/g", gfx = "lir/../tv" }))
        )";
        f.files["scripts/levels/level_peep.lua"]=R"( log("late", pcall(gfx.define, { level = "level_peep", name = "lir/g", frames = { "a.tga" } })) )";
        f.engine.start(f.host());f.engine.init();
        check(f.commands.size()==2&&f.commands[0]=="gfx_define level_peep lir/ghost  lir ms:loop:g1.tga,g2.TGA;fly:loop:f1.tga,f2.tga;zz:oneshot:z.tga #300 #280 #12 #1 #1 #2 #3 #4",
            "gfx.define reaches the host: main animation first, others sorted");
        check(f.commands.size()==2&&f.commands[1]=="gfx_define level_peep kit/tv2 lir/tv kit  #0 #0 #3 #0 #0 #0 #0 #0","gfx.define with gfx and no frames reuses existing graphics");
        check(f.logged("def true")&&f.logged("reuse true")&&f.logged("bad false false false false false false false")&&!f.errors(),"gfx.define checks names, frames and ms");
        f.engine.levelStart("level_peep");
        check(f.logged("late false")&&f.commands.size()==2,"gfx.define refuses level code");
    }
    { // world sprite records
        using namespace ScriptSpriteDefs;
        clear();std::string problem;
        Def d;d.level=L"level_peep";d.name=L"lir/ghost";d.room=L"lir";d.x=300;d.y=280;d.layer=12;
        d.animations.push_back({L"ms",L"loop",{L"g1.tga",L"g2.tga"}});
        Def reuse;reuse.level=L"level_peep";reuse.name=L"kit/tv2";reuse.gfx=L"lir/tv";reuse.room=L"kit";reuse.layer=3;
        check(add(d,problem)&&add(reuse,problem)&&records(L"LEVEL_PEEP")==L"lir/ghost\tlir/ghost\tlir\t12\t300\t280\t0\t0\t0\t0\t0\tms:loop:g1.tga,g2.tga\n"
            L"kit/tv2\tlir/tv\tkit\t3\t0\t0\t0\t0\t0\t0\t0\t\n"&&records(L"level_sofa").empty(),"records per level folder; gfx defaults to the name");
        Def badName=d;badName.name=L"gh ost";Def badFrame=d;badFrame.animations[0].frames={L"x.png"};Def badLayer=d;badLayer.layer=100;
        Def noFrames=d;noFrames.animations.clear();Def badGfx=reuse;badGfx.gfx=L"lir/../tv";
        check(!add(badName,problem)&&!add(badFrame,problem)&&!add(badLayer,problem)&&!add(noFrames,problem)&&!add(badGfx,problem)&&count()==2,"bad sprites are refused");
        Borrow b;b.level=L"level_sofa";b.fromLevel=L"level_peep";b.fromName=L"lir/tv";b.name=L"lir/tv2";b.room=L"kit";
        Borrow badLevel=b;badLevel.fromLevel=L"../x";
        check(borrow(b,problem)&&!borrow(badLevel,problem)&&records(L"level_sofa")==L"@borrow\tlevel_peep\tlir/tv\tlir/tv2\tkit\t-1\n","borrowed objects become @borrow records of their level");
        clear();
    }
    { // neighbor diagnostics
        Fixture f;
        f.files["scripts/init.lua"]=R"( log("on", diag.neighbor(true), diag.neighbor(true)) )";
        f.engine.start(f.host());f.engine.init();
        f.engine.emit("actor_trigger",{Value("neighbor"),Value("anger"),Value("woody")});
        f.engine.emit("actor_blocked",{Value("neighbor"),Value("472E90")});
        for(int i=0;i<30;++i)f.engine.tick();
        check(f.logged("on true true")&&f.logged("[diag] trigger neighbor anger from woody")&&f.logged("[diag] BLOCKED neighbor 472E90")
            &&f.logged("[diag] woody room=")&&!f.errors(),"diag.neighbor logs triggers, blocks and a status line every second");
        f.engine.emit("actor_trigger",{Value("neighbor"),Value("anger"),Value("woody")});
        check(f.count("[diag] trigger")==2,"two triggers were logged while on");
    }
    { // text and fonts
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("t", menu.text("hud", "score", 42), menu.color("hud", "score", 255, 128.7, 0), menu.font("hud", "score", "menu_big"),
                menu.align("hud", "score", "center"), font.exists("fps"), font.define("big2", "Arial", 30, true))
            log("add", menu.add_text("hud", "noise", { x = 10, y = 20, w = 100, h = 16, font = "fps", text = "loud", color = { 1, 2, 3 }, align = "right" }))
            log("bad", pcall(menu.text, "hud"), pcall(menu.color, "hud", "x", 1), pcall(font.define, "a", "b"))
        )";
        f.engine.start(f.host());f.engine.init();
        check(f.sent("menu_text hud score 42")&&f.sent("menu_text_color hud score #255 #128 #0")&&f.sent("menu_font hud score menu_big")
            &&f.sent("menu_align hud score center  nil")&&f.sent("font_exists  fps")&&f.sent("font_define  big2 Arial #30 true false"),"text commands reach the host");
        check(f.sent("menu_add_text hud noise #10 #20 #100 #16 fps")&&f.sent("menu_text_color hud noise #1 #2 #3")&&f.sent("menu_align hud noise right  nil")
            &&f.sent("menu_text hud noise loud"),"menu.add_text creates, colours, aligns and fills the element");
        check(f.logged("bad false false false")&&!f.errors(),"text functions check their arguments");
    }
    { // borrowing from other levels
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("b", object.borrow{ level = "level_sofa", from = "level_peep:lir/tv", name = "kit/tv2", room = "kit", layer = 6 })
            log("b2", object.borrow{ level = "level_sofa", from = "level_peep:lir/sofa" })
            log("bad", pcall(object.borrow, { level = "level_sofa", from = "lir/tv" }), pcall(object.borrow, "x"))
        )";
        f.files["scripts/levels/level_sofa.lua"]=R"( log("late", pcall(object.borrow, { level = "level_sofa", from = "level_peep:lir/tv" })) )";
        f.engine.start(f.host());f.engine.init();
        check(f.sent("gfx_borrow level_sofa level_peep lir/tv kit/tv2 kit #6")&&f.sent("gfx_borrow level_sofa level_peep lir/sofa lir/sofa  #-1"),"object.borrow reaches the host");
        check(f.logged("bad false false")&&!f.errors(),"object.borrow checks its from text");
        f.engine.levelStart("level_sofa");
        check(f.logged("late false"),"object.borrow refuses level code");
    }
    { // console completion and settings
        Fixture f;
        f.files["scripts/init.lua"]=R"( my_table = { alpha = 1, alps = 2, beta = function() end }
            log("set", console.echo(false), console.clear(), console.width(80), pcall(console.width, -1)) )";
        f.files["scripts/levels/level_peep.lua"]=R"( level_only = 3 )";
        f.engine.start(f.host());f.engine.init();
        auto done=[&](const char* line) { Value v=f.engine.complete(line); return v.type==Value::Text?v.text:std::string("<nil>"); };
        check(done("actor.wa")=="actor.walk(\n","a single match completes and opens the call");
        check(done("my_t")=="my_table.\n","a table gets a dot");
        check(done("x = my_table.al")=="x = my_table.alp\nalpha  alps","several matches: common part and the list");
        check(done("my_table.b")=="my_table.beta(\n"&&done("nothing_like_this")=="<nil>"&&done("1 + ")=="<nil>","fields, misses and nothing to complete");
        check(done("menu.tw")=="menu.tween\ntween  tweening","longer names share the shorter one");
        f.engine.levelStart("level_peep");
        check(done("level_o")=="level_only\n"&&done("my_ta")=="my_table.\n","inside a level: level names and globals");
        check(f.logged("set true true true false")&&f.commands.size()>=3&&f.commands[0]=="console_echo false"&&f.commands[2]=="console_width #80","console settings reach the host");
    }
    { // own attributes and behaviors
        Fixture f;
        f.files["scripts/init.lua"]=R"(
            log("attrs", action.define{ object = "kit/window", name = "smoke", actor = "neighbor",
                attrs = { behavior = "smoke_scare", behavioractor = "woody", loops = 2 } })
            log("badattrs", pcall(action.define, { object = "x", attrs = { ["a b"] = "1" } }),
                pcall(action.define, { object = "x", attrs = { a = "q\"" } }), pcall(action.define, { object = "x", attrs = 5 }))
            behavior.on("smoke_scare", function(who, source, attr) log("scare", who, source, type(attr)) return false end)
            log("info", action.info("lir/tv", "use"), behavior.info("woody", "smoke_scare", "kit/window"))
            log("badon", pcall(behavior.on, "", function() end), pcall(behavior.info, "woody"))
        )";
        f.engine.start(f.host());f.engine.init();
        check(!f.commands.empty()&&f.commands[0]=="action_define kit/window smoke neighbor      auto behavior=smoke_scare|behavioractor=woody|loops=2 #0 false",
            "attrs reach the host sorted, numbers as text");
        check(f.logged("attrs true")&&f.logged("badattrs false false false")&&f.logged("badon false false")&&!f.errors(),"attrs and behavior arguments are checked");
        check(f.logged("info nil nil")&&f.commands[1]=="action_info lir/tv use "&&f.commands[2]=="behavior_info woody smoke_scare kit/window",
            "info asks the host; a non-text answer is nil");
        Value refused=f.engine.emit("actor_trigger",{Value("woody"),Value("smoke_scare"),Value("kit/window"),Value(0)});
        Value other=f.engine.emit("actor_trigger",{Value("woody"),Value("anger"),Value("lir"),Value(0)});
        check(refused.type==Value::Bool&&!refused.flag&&other.type!=Value::Bool&&f.logged("scare woody kit/window table"),"behavior.on filters by name and gets a table");
    }
    { // scripted actions: the C++ list
        using namespace ScriptActionDefs;
        clear();
        std::string problem;
        Def d;d.object=L"lir/sofa";d.name=L"use";d.actor=L"woody";d.level=L"level_peep";d.anim=L"use_mid";d.time=L"11";d.click=true;
        Def g;g.object=L"kit/fridge";g.name=L"kick";g.actor=L"neighbor";g.time=L"auto";g.noise=3;
        check(add(d,problem)&&add(g,problem),"definitions are accepted");
        check(records(L"LEVEL_PEEP")==L"lir/sofa\tuse\twoody\tuse_mid\t\t\t\t11\t0\t1\t\nkit/fridge\tkick\tneighbor\t\t\t\t\tauto\t3\t0\t\n","records for the level folder, case-insensitive");
        check(records(L"generic")==L"kit/fridge\tkick\tneighbor\t\t\t\t\tauto\t3\t0\t\n","a level-bound action stays in its level");
        d.anim=L"take0";
        check(add(d,problem)&&count()==2&&records(L"level_peep").find(L"take0")!=std::wstring::npos,"the same action is replaced, not doubled");
        Def badName=g;badName.object=L"x\ty";
        Def badTime=g;badTime.time=L"011";
        Def badClick=g;badClick.click=true;
        check(!add(badName,problem)&&!add(badTime,problem)&&!add(badClick,problem)&&problem.find("click")!=std::string::npos&&count()==2,"bad definitions are refused");
        clear();
        check(count()==0&&records(L"level_peep").empty(),"clear empties the list");
    }
    { // memory limit
        Fixture f;
        f.files["scripts/init.lua"]=R"( on("eat", function() local t = {} for i = 1, 1e9 do t[i] = string.rep("x", 1024) .. i end end) on("ok", function() log("alive") end) )";
        f.engine.start(f.host());f.engine.init();
        f.engine.emit("eat");
        check(f.logged("not enough memory")||f.logged("ran too long"),"memory hog stopped");
        f.engine.emit("ok");
        check(f.logged("alive")&&f.engine.memory()<=64u*1024u*1024u,"engine usable after memory error");
    }

    { // A cutscene waiting on interface time must act on the World clock.
        Fixture f;
        f.files["scripts/cutscenes/move.lua"]=R"(
            return function(c)
                c.wait(0.1)
                log("move result", c.move("woody", "kit", 300, 301))
            end
        )";
        auto h=f.host();
        auto command=h.command;
        bool ticking=false,moved=false,actorFromUi=false;
        h.command=[&,command](const std::string& op,const std::vector<Value>& args) {
            if(op=="actor_walk"||op=="actor_room"||op=="actor_x"||op=="actor_y") {
                if(!ticking) { actorFromUi=true;return Value(); }
                if(op=="actor_walk") { moved=true;return Value(true); }
                if(op=="actor_room")return Value("kit");
                return Value(op=="actor_x"?300:301);
            }
            return command(op,args);
        };
        f.engine.start(h);f.engine.init();f.engine.levelStart("level_peep");
        const auto started=f.engine.emit("cutscene_scene",{Value("move"),Value(""),Value(false),Value(true)});
        const auto busy=f.engine.emit("cutscene_scene",{Value("move"),Value(""),Value(false),Value(true)});
        check(started.type==Value::Bool&&started.flag&&busy.type==Value::Bool&&!busy.flag&&f.sent("cutscene_scene_done move")==0,
              "an in-flight scene is not yet a completed once play");
        f.engine.frame(100);f.engine.frame(116);
        check(!moved&&!actorFromUi,"the interface frame must not issue actor commands");
        ticking=true;f.engine.tick();f.engine.tick();ticking=false;
        check(moved&&!actorFromUi&&f.logged("move result true")&&f.sent("cutscene_scene_done move")==1,
              "scene movement runs and completes on actual ticks");
        f.engine.emit("cutscene_scene",{Value("move"),Value(""),Value(false),Value(true)});
        f.engine.levelStart("level_sofa");
        f.engine.frame(2500);f.engine.tick();
        check(f.count("move result true")==1&&f.sent("input_scene_capture false false")==2
                  &&f.sent("cutscene_scene_done move")==1,"changing level cancels wait and releases only the scene lease");
        const auto again=f.engine.emit("cutscene_scene",{Value("move"),Value(""),Value(false),Value(true)});
        check(again.type==Value::Bool&&again.flag,"a fresh scene can run after level change");
        f.engine.stop(); // Teardown runs while the fixture's host callbacks are still alive.
    }
    { // Level audio before GUI readiness belongs to the current level only.
        Fixture f;
        f.files["scripts/levels/level_peep.lua"]=R"(
            log("early", sound.play("sfx/applause.ogg"), sound.jingle("music/jingle_joke.mp3"),
                music.play("music/ingame1_fast.mp3", 123))
        )";
        f.files["scripts/cutscenes/music.lua"]=R"(return function(c)
            c.music("music/ingame2_slow.mp3", 321)
            c.wait(0.1)
        end)";
        auto h=f.host();
        auto command=h.command;
        bool ready=false,ticking=false;
        h.command=[&,command](const std::string& op,const std::vector<Value>& args) {
            if(op=="sound_ready")return Value(ready);
            if(op=="world_music"&&!ticking)return Value();
            return command(op,args);
        };
        f.engine.start(h);f.engine.init();f.engine.levelStart("level_peep");
        check(f.logged("early true true true")&&f.commands.empty(),"audio queues before the native GUI engine exists");
        f.engine.levelStart("level_sofa");
        ready=true;f.engine.emit("level_screen");f.engine.tick();
        check(f.commands.empty(),"earlier level audio cannot leak into a new level");
        ready=false;f.engine.levelStart("level_peep");
        ready=true;f.engine.emit("level_screen");
        check(f.sent("sound_play sfx/applause.ogg #1 #0")==1&&f.sent("sound_jingle music/jingle_joke.mp3")==1
                 &&f.sent("world_music script:music/ingame1_fast.mp3")==0,"ready GUI drains effects, but not the World music override");
        ticking=true;f.engine.tick();ticking=false;
        check(f.sent("world_music script:music/ingame1_fast.mp3")==1,"deferred override applies on the real World tick");
        f.engine.emit("cutscene_scene",{Value("music"),Value(""),Value(false),Value(true)});
        ticking=true;f.engine.tick();ticking=false;
        f.engine.frame(100);
        ticking=true;f.engine.tick();ticking=false;
        check(f.sent("world_music script:music/ingame2_slow.mp3")==1&&f.sent("world_music script:music/ingame1_fast.mp3")==2
                &&f.sent("cutscene_scene_done music")==1,
              "a completed cutscene restores only the music override it still owns");
        f.engine.stop(); // Teardown runs while the fixture's host callbacks are still alive.
    }
    std::cout<<(bad?"FAIL ":"PASS ")<<total-bad<<"/"<<total<<"\n";
    return bad!=0;
}
