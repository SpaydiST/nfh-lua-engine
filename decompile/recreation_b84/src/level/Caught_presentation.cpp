// Build 84: annotated x86 pseudocode, NOT a host translation unit.
// Only mode 3, ordinary ready-world tick, both actors present and active.
// Roles/types are inferred. Omitted: SEH, refcounts, unrelated modes, error paths.
// Addresses before relocation. See CAUGHT_B84.md and tools/verify_caught_b84.py.

// game.exe 436bb0, caught arm at 436c75. Checked before each actor while
// candidate is still 0/1 (439d63); the current actor is updated even on a hit.
bool caught(World& w) {
    auto* a = w.find("woody");                  // 519628
    auto* b = w.find("neighbor");               // 5195ec (not neighbor2)
    if (!a || !b || b->paused78) return false;
    return a->room && a->room == b->room &&
           !a->flag(4) && !b->flag(4);          // returns mode 3 at 436da9
}

// 439dd6..439df3 -> 437de0. Execute AFTER finishing the actor snapshot.
void commitCaught(World& w) {
    if (w.mode80 == 3) return;
    w.mode80 = 3;
    w.input0c.post(GameOverAnimMsg{false});     // 4e09d4, +4 = won; NOT the dialog
}

// 43b148..43b1a3 next normal input drain -> 435f30 -> visitor+ac -> 440d40.
void onCaughtAnimation(World& w) {
    auto* a = w.find("woody");
    auto* b = w.find("neighbor");
    if (b && !b->flag(0x20)) b = nullptr;       // repeated later by 478ca0
    if (!a) return;
    if (auto* h = w.find("HAL")) h->interruptJobs(w, nullptr, nullptr);
    a->interruptJobs(w, new EndJob(), nullptr);
    if (b) b->interruptJobs(w, new EndJob(), nullptr);
    w.slot28();                                 // 438370: empty music event
    w.postMusicCue("music/jingle_caught.mp3");  // 440f3b -> 440f63
}

// Each actor owns a different EndJob (+0c, +0d initially zero).
// 478ca0 routes by actor identity. This describes the two-actor caught path,
// not a fallback for a mod that removes either actor after the mode change.
bool EndJob::runCaught(World& w, Actor& self, Actor& woody, Actor& neighbor) {
    if (!staged0d) {                            // 478d93, 478e20 -> 4782c0
        if (&self == &woody) w.focus("woody", true);
        staged0d = true;
        Actor& other = &self == &woody ? neighbor : woody;
        auto room = self.room;
        if (!room) return false;
        int x = self.x, y = other.x;
        int lo = room.path1.x, hi = room.path2.x;
        int d = 35;                             // dword[512da0]
        int mid = (x + y) / 2;                  // signed, toward zero
        if (mid - d < lo) mid = lo + d;
        else if (mid + d > hi) mid = hi - d;
        bool left = x < y || (x == y && self.name == "woody");
        int to = left ? max(lo, mid - d) : min(hi, mid + d);
        self.field38 = 0;
        self.queueFront(GoToThenJob(room.name, {to, room.path1.y}), w);
        return false;                           // let the inserted job run
    }
    if (&self == &woody) {                      // 478de6 -> 478870
        if (!started0c) {
            started0c = true;                   // 478a2b
            auto key = neighbor.x < woody.x ? "fear3" : "fear1";
            woody.queueFront(UseJob("woody", key), w);
            return false;
        }
        if (neighbor.hasCurrentJob()) return false; // 4788a9 -> 445040 -> 478eb0
        GameOverMsg m;                          // vtable 4e54b4, distinct from 4e09d4
        m.won04 = w.mode80 == 5;                // false
        m.timeout05 = w.mode80 == 4;            // false
        m.field10 = w.lookupCatalogEntry().field10;  // 47895b..478963
        m.field0c = w.readClock();              // 4789b1..4789b6
        m.field08 = w.readProgress();           // 4789cc..4789d2
        w.output08.post(m);                     // 4789e9..4789f7
        w.playEventSfx(6);                      // applause, gated on World+8b
        return true;
    }
    // Neighbor: 478e40 -> 478500. A frame index is NOT the release condition.
    if (started0c) return true;
    if (woody.animation != "fear1_loop" && woody.animation != "fear3_loop") {
        w.playAnimationIfChanged(neighbor, woody.x < neighbor.x ? "ms3" : "ms1", false);
        return false;
    }
    auto key = killNames[w.random8c(3)];        // 47862e..47863c -> 51b3d4
    neighbor.queueFront(UseJob("woody", key), w); // call 4786b1, return 4786b6
    started0c = true;
    return false;
}

// GUI copy of output, NOT the sprite visitor. GFXEngine.dll: 1000f010 ->
// 1000f0c6 -> game.exe 478270 -> visitor+fc -> DLL 10010fb0 -> 1000de00.
void Gui::onCaughtResult(GameOverMsg m) {
    auto dialog = loadDialog("dialogs\\gameover.xml");
    dialog.bind(m.field08, m.field0c, m.field10);
    dialog.setResult(lookup("gameover", "failed")); // won=false, timeout=false
    ui.slot34(dialog);                           // 1000e48d
    ui.output.post(PauseMsg{true});              // 100110a7..100110dd
}

// GFXEngine.dll 1000e550. The result requires a click, not a second timer.
void Dialog::onInput(Name id, unsigned flags) {
    if (!(flags & 4)) return;
    if (id == "ok") ui.output.post(ChoiceMsg{0, 2});
    else if (id == "restart") ui.output.post(ChoiceMsg{0, 3});
    else return;
    ui.slot38(this);
    slot24();
}

// Reverse direction, game.exe via visitor 4e77f0 at 40909a.
void View::onPause(PauseMsg m) { world.paused89 = m.value04; } // 40b250 -> 4397e0
void View::onChoice(ChoiceMsg m) {                // 40afb0, case 0 at 40b022
    if (m.kind04 != 0) return;                    // other cases omitted
    if (m.value08 == 2) app.requestTransition(world.slot48()); // 40fdf0
    if (m.value08 == 3) restart54 = true;          // 406800, consumed 408c89..96
}
