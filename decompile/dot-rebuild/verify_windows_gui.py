#!/usr/bin/env python3
"""Run the rebuilt Win32 engine on a private desktop and check what a player would see.

  python verify_windows_gui.py NFH84-Rebuilt.exe BUILD/data OUT --won PROFILE

PROFILE is a rebuilt profile with a finished Birthday surprises (the `mail` replay test leaves one
in run_mail/mail-win-profile). It is copied, never written. Frames are kept in OUT as PNG files.
Posted messages cannot show the pointer shape. The sound cases read the level that Windows reports for
the process, so they need a working output device; they do not judge what the sound is.
They play aloud, so they run only with --sound. Every other case starts with the master mute on.
"""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys
import threading
import time
import zipfile

ENTER, ESC, SPACE, LEFT, UP, RIGHT = 0x0D, 0x1B, 0x20, 0x25, 0x26, 0x27
PORTRAIT = (32, 572)


def differ(a, b, box, step=2):
    """Share of sampled pixels in a logical box that changed noticeably (800x600 frames only)."""
    x0, y0, x1, y1 = box
    n = bad = 0
    for y in range(y0, y1, step):
        for x in range(x0, x1, step):
            i = 4 * (800 * y + x)
            n += 1
            bad += max(abs(a[2][i + c] - b[2][i + c]) for c in range(3)) > 24
    return bad / n


WORLD, SCENE = (0, 0, 800, 460), (0, 0, 800, 510)


AUDIBLE = ("sound", "sound_high", "effects", "minimise", "ending")


class Run:
    def __init__(self, args, name):
        self.args, self.name, self.shots = args, name, 0
        self.profile = args.out / f"profile_{name}"
        shutil.rmtree(self.profile, ignore_errors=True)
        self.profile.mkdir(parents=True)
        if name == "record": shutil.copy(args.won / "userdata.rebuild.xml", self.profile)
        if name not in AUDIBLE:
            (self.profile / "gameoptions.rebuild.xml").write_text('<rebuilt_options_v1 time_limit="1" colored_cursors="1" '
                'master_mute="1" music_mute="1" master_volume="100" music_volume="70" trick_camera="0"/>\n', "utf-8", newline="\n")
        self.game = None
        if name == "fonts": self.bare = self.without_fonts()
        else: self.launch(args.data)

    def launch(self, data):
        from win_drive import Game
        if self.game: self.game = self.game.again(data)
        else: self.game = Game(self.args.exe, data, self.profile, borderless=self.name == "borderless",
                              sound=str(data / "sfxdatahigh.bnd") if self.name == "sound_high" else "")

    def without_fonts(self):
        """The same data without its loose TTFs. The faces may also be installed in Windows, so the
        copied manifest asks for families that exist nowhere: GDI then has to substitute."""
        bare = self.args.out / "data_without_fonts"
        shutil.rmtree(bare, ignore_errors=True)
        shutil.copytree(self.args.data, bare, ignore=lambda _, names: [n for n in names if n.lower().endswith((".ttf", ".fot", "modloader.bnd", "gamedata.bnd"))])
        with zipfile.ZipFile(self.args.data / "gamedata.bnd") as old, zipfile.ZipFile(bare / "gamedata.bnd", "w", zipfile.ZIP_DEFLATED) as new:
            for item in old.infolist():
                raw = old.read(item)
                if item.filename == "fonts.xml":
                    text = raw.decode("utf-16")
                    renamed = re.sub(r"A\.C\.M\.E\. Secret Agent|Blue Highway", "NFH Absent Face", text)
                    assert renamed.count("NFH Absent Face") > 20
                    raw = renamed.encode("utf-16")
                new.writestr(item, raw)
        return bare

    def shot(self, label):
        self.shots += 1
        return self.game.frame(self.args.out / f"{self.name}_{self.shots:02}_{label}.png")

    def menu(self):
        time.sleep(1.2); self.game.key(SPACE); time.sleep(1); self.game.key(ENTER); time.sleep(.8)

    def play(self, level):
        for _ in range(level): self.game.key(RIGHT); time.sleep(.15)
        self.game.key(ENTER)
        self.live()

    def live(self):
        """Skip the publisher intro and wait until the HUD clock runs."""
        end = time.time() + 25
        time.sleep(1.6)
        while time.time() < end:
            a = self.game.frame(); time.sleep(1.2); b = self.game.frame()
            if differ(a, b, (690, 495, 730, 517), 1) > .02: return
            self.game.key(SPACE)
        raise AssertionError("the episode did not start")

    def end(self):
        code = self.game.close()
        assert code == 0, f"exit code {code}"


def record(r):
    """P04, record panel: a saved win is read back from a Windows path and drawn."""
    saved = re.search(r'<level name="level_mail"[^>]*score="(\d+)" quota="(\d+)"', (r.profile / "userdata.rebuild.xml").read_text("utf-8"))
    assert saved, "the supplied profile has no level_mail result"
    before = (r.profile / "userdata.rebuild.xml").read_bytes()
    r.menu()
    red = []
    for _ in range(3):
        _, _, p = r.shot("episode")
        dots = 0
        for i in range(10):
            left = r.args.panel + 35 + 9 * i
            block = [p[4 * (800 * y + x):4 * (800 * y + x) + 3] for y in range(529, 537) for x in range(left, left + 8)]
            dots += sum(c[2] > 150 and c[1] < 90 and c[0] < 90 for c in block) >= 6
        red.append(dots)
        r.game.key(RIGHT); time.sleep(.5)
    assert sorted(red) == [0, 0, int(saved[1])], f"red dots per episode {red}, saved {saved[0]}"
    r.end()
    assert (r.profile / "userdata.rebuild.xml").read_bytes() == before
    return f"red dots {red}, saved score {saved[1]} rating {saved[2]}"


def options(r):
    """V06/P06: the trick camera and pointer switches are drawn, saved and read by a second launch."""
    r.menu(); r.game.key(ord("O")); time.sleep(.6)
    off = r.shot("options")
    r.game.click(400, 419); time.sleep(.4); r.game.move(10, 10); time.sleep(.3)
    on = r.shot("trick_camera")
    assert differ(off, on, (296, 405, 318, 428), 1) > .05, "the checkbox did not change"
    r.game.key(ENTER); time.sleep(.6)
    text = (r.profile / "gameoptions.rebuild.xml").read_text("utf-8")
    assert 'trick_camera="1"' in text, text
    r.end()
    r.game = r.game.again()
    r.menu(); r.game.key(ord("O")); time.sleep(.6); r.game.move(10, 10); time.sleep(.3)
    again = r.shot("relaunch")
    assert differ(on, again, (296, 405, 318, 428), 1) < .02, "the second launch forgot the switch"
    r.end()
    return "switch saved and restored"


def restart(r):
    """P01: a held neighbour focus and a selected scene do not survive a restart."""
    r.menu(); r.play(0); time.sleep(3)  # the opening pan to Woody
    first = r.shot("first")
    r.game.click(*PORTRAIT); time.sleep(2.5)
    held = r.shot("held")
    moved = differ(first, held, WORLD)
    assert moved > .3, f"holding the portrait moved only {moved:.2f} of the view"
    r.game.key(ESC); time.sleep(.6); r.shot("pause")
    r.game.key(ord("R")); time.sleep(.5); r.shot("confirm")
    r.game.click(215, 375)  # the authored "yes"
    r.live(); time.sleep(3)
    after = r.shot("restarted")
    same = differ(first, after, WORLD)
    assert same < .25, f"{same:.2f} of the restarted view differs"
    time.sleep(2)
    later = differ(after, r.shot("later"), WORLD)
    assert later < .25, f"the camera kept following: {later:.2f}"
    r.end()
    return f"held {moved:.2f}, restarted {same:.2f}, later {later:.2f}"


def focus(r):
    """P02: losing the window pauses, queued clicks are not replayed, closing mid-play exits cleanly."""
    r.menu(); r.play(1)
    r.game.click(300, 380); time.sleep(.3)
    r.game.post(0x1C, 0, 0)  # WM_ACTIVATEAPP, FALSE
    for x in (420, 500, 580): r.game.click(x, 420, hold=.02)  # floor pixels; empty paper on the pause page
    time.sleep(.5); r.game.move(395, 590); time.sleep(.3)
    a = r.shot("paused"); time.sleep(2); b = r.shot("still_paused")
    assert differ(a, b, (0, 0, 800, 600)) < .002, "the paused frame changed"
    r.game.post(0x1C, 1, 0); r.game.key(ESC); time.sleep(.3)
    c = r.shot("resumed"); time.sleep(1.5); d = r.shot("running")
    assert differ(c, d, (690, 495, 730, 517), 1) > .01, "the clock did not resume"
    for x in (200, 350, 500): r.game.click(x, 380, hold=.01)
    r.end()
    return "paused, resumed, closed with clicks in the queue"


def sizes(r):
    """V01: the 4:3 frame stays centred for other client sizes; input still maps to it."""
    import win_drive as w
    r.menu()
    done = []
    for width, height in ((1280, 720), (700, 900), (1700, 1280)):
        w.user.SetWindowPos(r.game.hwnd, None, 0, 0, width, height, 0x16)
        time.sleep(.5)
        cw, ch, p = r.shot(f"{width}x{height}")
        s = r.game.scale()
        left, top = round((cw - 800 * s) / 2), round((ch - 600 * s) / 2)
        lit = lambda x, y: sum(p[4 * (cw * y + x):4 * (cw * y + x) + 3])
        if left > 8:
            assert all(lit(x, y) < 40 for y in range(0, ch, 37) for x in (2, left - 4, cw - 3)), "side bars are not empty"
            assert sum(lit(left + 6, y) > 40 for y in range(0, ch, 11)) > 5, "the frame does not reach its left edge"
        if top > 8:
            assert all(lit(x, y) < 40 for x in range(0, cw, 37) for y in (2, top - 4, ch - 3)), "top bars are not empty"
        done.append(f"{cw}x{ch}")
    r.game.click(400, 300)
    r.end()
    return " ".join(done)


def borderless(r):
    """V01: --borderless fills the monitor, keeps 4:3 and maps clicks through the scaling."""
    import win_drive as w
    r.menu()
    cw, ch, p = r.shot("menu")
    assert (cw, ch) == (w.user.GetSystemMetrics(0), w.user.GetSystemMetrics(1)), f"client {cw}x{ch}"
    s = r.game.scale()
    left = (cw - round(800 * s)) // 2
    lit = lambda x, y: sum(p[4 * (cw * y + x):4 * (cw * y + x) + 3])
    if left > 8: assert all(lit(x, y) < 40 for y in range(0, ch, 37) for x in (2, left - 4, cw - 3)), "side bars are not empty"
    assert sum(lit(left + 6, y) > 40 for y in range(0, ch, 11)) > 5, "the frame does not reach its left edge"
    r.game.click(52, 555); time.sleep(.8)  # "Return to main menu"
    _, _, q = r.shot("title")
    changed = sum(p[i] != q[i] for i in range(0, len(p), 9973)) / len(range(0, len(p), 9973))
    assert changed > .3, f"the scaled click did nothing ({changed:.2f})"
    r.end()
    return f"{cw}x{ch}, scale {s}"


def fonts(r):
    """V05: every text page once with the authored TTFs and once from a data folder without them."""
    pages = []
    for data in (r.args.data, r.bare):
        r.launch(data); shots = []
        r.menu(); shots.append(r.shot("episode"))
        r.game.key(ord("O")); time.sleep(.6); shots.append(r.shot("options"))
        r.game.key(ESC); time.sleep(.4)
        r.play(1); r.game.key(ESC); time.sleep(.6); shots.append(r.shot("pause"))
        r.game.key(ord("R")); time.sleep(.5); shots.append(r.shot("confirm"))
        r.end()
        r.launch(data); r.menu(); r.play(2)
        chest(r); r.shot("hud")
        r.game.click(148, 235, hold=0); time.sleep(3); r.shot("bubble")  # he comments on the portrait
        r.end()
        r.launch(data); r.menu(); caught(r); shots.append(r.shot("result"))
        r.end(); pages.append(shots)
    # The picker, options and pause text sits on still pages; the faces must differ, the art must not.
    changed = [differ(a, b, (0, 0, 800, 600), 1) for a, b in zip(*pages)]
    assert all(.001 < c < .12 for c in changed[:3]), f"changed share per page {changed}"
    screen = differ(*(p[4] for p in pages), (300, 180, 620, 410), 1)
    assert .001 < screen < .15, f"changed share of the result screen {screen}"
    return "fallback pages drawn, changed share " + " ".join(f"{c:.3f}" for c in changed)


class Ear:
    """What the process really sends to the default sound device (NFH84-AudioPeak, beside the engine)."""
    def __init__(self, game, seconds=75):
        self.rows = []
        self.tool = subprocess.Popen([str(Path(game.exe).with_name("NFH84-AudioPeak.exe")), str(game.process.pid), str(seconds)], stdout=subprocess.PIPE, text=True)
        threading.Thread(target=self._read, daemon=True).start()

    def _read(self):
        for line in self.tool.stdout: self.rows.append((time.time(), line.split()[-1]))

    def peak(self, seconds, settle=.5):
        """Loudest sample in the next `seconds`, after buffered sound has had `settle` to run out."""
        start = time.time() + settle
        time.sleep(settle + seconds)
        got = [float(v) for t, v in self.rows if t >= start and v[0].isdigit()]
        assert len(got) > 5 * seconds, f"no sound session to measure: {self.rows[-3:]}"
        return max(got)


def sound(r, archive="sfxdata.bnd"):
    """A03/A04/A05: mute, volume, Cancel, focus loss and return, measured on the real device."""
    ear = Ear(r.game)
    r.menu(); r.game.key(ord("O")); time.sleep(.6)
    out = [("menu", ear.peak(2), True)]
    for name, x, y in (("master mute", 258, 255), ("music mute", 258, 297)):
        r.game.click(x, y); out.append((name, ear.peak(1.5), False))
        r.game.click(x, y); out.append((name + " off", ear.peak(1.5), True))
    r.game.click(305, 258); low = ear.peak(2); out.append(("volume 9%", low, True))
    r.game.key(ESC); full = ear.peak(2); out.append(("Cancel", full, True))
    assert low < .4 * full, f"the volume bar did nothing: {low} / {full}"
    r.play(1); out.append(("episode", ear.peak(3), True))
    r.game.post(0x1C, 0, 0); out.append(("focus lost", ear.peak(2), False))
    r.game.post(0x1C, 1, 0); r.game.key(ESC); out.append(("resumed", ear.peak(8), True))
    ear.tool.kill(); r.end()
    wrong = [(n, v) for n, v, loud in out if (v > .005) != loud]
    assert not wrong, f"{wrong} in {out}"
    return archive + ": " + ", ".join(f"{n} {v:.2f}" for n, v, _ in out)


def sound_high(r):
    """A04: the same with the 44.1 kHz archive."""
    return sound(r, "sfxdatahigh.bnd")


def effects(r):
    """A05: music and effects are separate, the music bar works, OK keeps the choice for the next launch."""
    ear = Ear(r.game)
    r.menu(); r.game.key(ord("O")); time.sleep(.6)
    full = ear.peak(2)
    r.game.click(305, 302); low = ear.peak(2)
    r.game.click(258, 297); time.sleep(.4); r.game.move(10, 10); time.sleep(.3)
    muted = r.shot("music_muted")
    r.game.key(ENTER); menu = ear.peak(2)
    r.play(1); episode = ear.peak(12)
    ear.tool.kill(); r.end()
    r.game = r.game.again(); ear = Ear(r.game)
    r.menu(); again = ear.peak(2)
    r.game.key(ord("O")); time.sleep(.6); r.game.move(10, 10); time.sleep(.3)
    kept = differ(muted, r.shot("relaunch"), (255, 245, 520, 330), 1)
    ear.tool.kill(); r.end()
    got = f"music {full:.2f}, bar {low:.2f}, muted {menu:.3f}, effects {episode:.2f}, second launch {again:.3f}"
    assert low < .4 * full and menu < .005 and episode > .01 and again < .005 and kept < .02, (got, kept)
    return got


def minimise(r):
    """A03: a real minimise is silent, the restored window goes on with sound and a running clock."""
    import win_drive as w
    ear = Ear(r.game)
    r.menu(); r.play(1); playing = ear.peak(3)
    w.user.ShowWindow(r.game.hwnd, 6); time.sleep(.3)
    assert w.user.IsIconic(r.game.hwnd), "the window did not minimise"
    away = ear.peak(3)
    w.user.ShowWindow(r.game.hwnd, 9); time.sleep(.6)
    a = r.shot("restored"); time.sleep(1.5)
    assert differ(a, r.shot("waiting"), (0, 0, 800, 600)) < .002, "the restored game did not wait on the pause page"
    r.game.key(ESC); back = ear.peak(6)
    a = r.shot("resumed"); time.sleep(1.5)
    assert differ(a, r.shot("running"), (690, 495, 730, 517), 1) > .01, "the clock did not resume"
    ear.tool.kill(); r.end()
    assert playing > .02 and away < .005 and back > .02, (playing, away, back)
    return f"playing {playing:.2f}, minimised {away:.3f}, resumed {back:.2f}"


def chest(r):
    """Empty the chest of Birthday surprises; clicks before Woody stands in the hall have no effect."""
    empty = r.game.frame()
    for _ in range(6):
        # A posted press with the pointer elsewhere is cancelled by WM_MOUSELEAVE, hence no hold.
        r.game.click(353, 300, hold=0)
        for _ in range(16):
            time.sleep(.2)
            if differ(empty, r.game.frame(), (165, 540, 420, 575), 1) > .1: return empty
    raise AssertionError("the chest did not open")


def trick_camera(r):
    """V06: a mousetrap in the mailbox goes off out of view; only Trick Camera brings the view there."""
    share = []
    for on in (False, True):
        if on: r.game = r.game.again()
        r.menu()
        if on:
            r.game.key(ord("O")); time.sleep(.6); r.game.click(400, 419); time.sleep(.3); r.game.key(ENTER); time.sleep(.5)
        r.play(2)
        empty = chest(r)
        r.game.click(330, 560); time.sleep(.3)                    # its mousetrap
        r.game.click(568, 285, hold=0)                            # the mailbox
        for _ in range(40):
            time.sleep(.2)
            if differ(empty, r.game.frame(), (315, 540, 390, 575), 1) < .02: break
        else: raise AssertionError("the mousetrap was not set")
        time.sleep(.5)                                            # he is still busy with it
        r.game.click(75, 270, hold=0); time.sleep(3.6)            # the wardrobe
        r.shot("hidden")
        for _ in range(8): r.game.key(LEFT); time.sleep(.1)
        for _ in range(8): r.game.key(UP); time.sleep(.1)
        time.sleep(1.5)
        away = r.shot("away")
        end, most = time.time() + 45, 0
        while time.time() < end:
            now = r.game.frame()
            most = max(most, differ(away, now, WORLD, 4))
            if differ(away, now, (740, 520, 790, 560), 1) > .02: break  # the trick counter
            time.sleep(.2)
        else: raise AssertionError("the mousetrap did not score")
        for _ in range(8): most = max(most, differ(away, r.game.frame(), WORLD, 4)); time.sleep(.25)
        r.shot("trap_on" if on else "trap_off"); r.end(); share.append(most)
    assert share[0] < .25 < .5 < share[1], f"moved view off/on {share}"
    return f"view changed {share[0]:.2f} without and {share[1]:.2f} with the trick camera"


def caught(r):
    """Let the neighbour of Birthday surprises find Woody; returns on the still result page."""
    r.play(2); r.game.click(60, 400)
    end = time.time() + 40
    still = 0
    while still < 4:
        a = r.game.frame(); time.sleep(.4); b = r.game.frame()
        still = still + 1 if differ(a, b, (0, 0, 800, 600)) == 0 else 0
        assert time.time() < end, "Woody was not caught"


def ending(r):
    """A06: the capture ends in silence; a restart, the menu and another episode play their own sound."""
    ear = Ear(r.game, 150)
    r.menu(); caught(r)
    r.shot("result")
    fade = [ear.peak(.7, .3) for _ in range(14)]
    tail = max(fade[-3:])
    r.game.key(ord("R")); r.live(); again = ear.peak(3)
    r.shot("again")
    r.game.key(ESC); quiet = ear.peak(2)
    r.game.click(216, 306); time.sleep(.5); r.game.click(219, 365); menu = ear.peak(2); r.shot("episodes")
    r.play(1); other = ear.peak(6); r.shot("other")
    r.game.key(ESC); last = ear.peak(3)
    ear.tool.kill(); r.end()
    got = f"result {max(fade[:4]):.2f}, then {tail:.3f}, restarted {again:.2f}, paused {quiet:.3f}, menu {menu:.2f}, other episode {other:.2f}, paused {last:.3f}"
    assert tail < .005 and again > .02 and quiet < .005 and menu > .02 and other > .02 and last < .005, got
    return got


CASES = {f.__name__: f for f in (record, options, restart, focus, sizes, borderless, fonts, sound, sound_high, effects, minimise, trick_camera, ending)}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("exe", type=Path); parser.add_argument("data", type=Path); parser.add_argument("out", type=Path)
    parser.add_argument("--won", type=Path, required=True)
    parser.add_argument("--cases", nargs="+", choices=CASES)
    parser.add_argument("--sound", action="store_true", help="also run the cases that play aloud, one at a time")
    parser.add_argument("--one", choices=CASES, help=argparse.SUPPRESS)
    parser.add_argument("--panel", type=int, default=400, help=argparse.SUPPRESS)
    args = parser.parse_args()
    args.exe, args.data, args.out, args.won = (p.resolve() for p in (args.exe, args.data, args.out, args.won))
    args.out.mkdir(parents=True, exist_ok=True)
    args.cases = args.cases or [n for n in CASES if args.sound or n not in AUDIBLE]
    if not args.sound and set(args.cases) & set(AUDIBLE): parser.error("these cases play aloud: add --sound")
    if args.one:
        run = Run(args, args.one)
        try: print(CASES[args.one](run), flush=True)
        finally:
            if run.game and run.game.alive(): run.game.process.kill()
        return 0
    base = [sys.executable, "-X", "utf8", __file__, str(args.exe), str(args.data), str(args.out), "--won", str(args.won), "--panel", str(args.panel)] + ["--sound"] * args.sound
    loud = [n for n in args.cases if n in AUDIBLE]
    jobs = {n: subprocess.Popen([*base, "--one", n], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8") for n in args.cases if n not in loud}
    failed = 0
    for name in args.cases:
        job = jobs.get(name) or jobs.setdefault(name, subprocess.Popen([*base, "--one", name], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8"))
        text = job.communicate()[0].strip()
        failed += job.returncode != 0
        print(("PASS " if job.returncode == 0 else "FAIL ") + name + ": " + text[-600:], flush=True)
    print(f"{len(jobs) - failed}/{len(jobs)} Windows checks passed")
    return bool(failed)


if __name__ == "__main__":
    raise SystemExit(main())
