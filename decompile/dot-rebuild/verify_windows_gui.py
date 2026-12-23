#!/usr/bin/env python3
"""Run the rebuilt Win32 engine on a private desktop and check what a player would see.

  python verify_windows_gui.py NFH84-Rebuilt.exe BUILD/data OUT --won PROFILE

PROFILE is a rebuilt profile with a finished Birthday surprises (the `mail` replay test leaves one
in run_mail/mail-win-profile). It is copied, never written. Frames are kept in OUT as PNG files.
Posted messages cannot show the pointer shape, and nothing here listens to the sound card.
"""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys
import time

ENTER, ESC, SPACE, RIGHT = 0x0D, 0x1B, 0x20, 0x27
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


class Run:
    def __init__(self, args, name):
        from win_drive import Game
        self.args, self.name, self.shots = args, name, 0
        self.profile = args.out / f"profile_{name}"
        shutil.rmtree(self.profile, ignore_errors=True)
        self.profile.mkdir(parents=True)
        if name == "record": shutil.copy(args.won / "userdata.rebuild.xml", self.profile)
        self.game = Game(args.exe, args.data, self.profile, borderless=name == "borderless")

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


CASES = {f.__name__: f for f in (record, options, restart, focus, sizes, borderless)}


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("exe", type=Path); parser.add_argument("data", type=Path); parser.add_argument("out", type=Path)
    parser.add_argument("--won", type=Path, required=True)
    parser.add_argument("--cases", nargs="+", choices=CASES, default=list(CASES))
    parser.add_argument("--one", choices=CASES, help=argparse.SUPPRESS)
    parser.add_argument("--panel", type=int, default=400, help=argparse.SUPPRESS)
    args = parser.parse_args()
    args.exe, args.data, args.out, args.won = (p.resolve() for p in (args.exe, args.data, args.out, args.won))
    args.out.mkdir(parents=True, exist_ok=True)
    if args.one:
        run = Run(args, args.one)
        try: print(CASES[args.one](run), flush=True)
        finally:
            if run.game.alive(): run.game.process.kill()
        return 0
    base = [sys.executable, "-X", "utf8", __file__, str(args.exe), str(args.data), str(args.out), "--won", str(args.won), "--panel", str(args.panel)]
    jobs = {n: subprocess.Popen([*base, "--one", n], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8") for n in args.cases}
    failed = 0
    for name, job in jobs.items():
        text = job.communicate()[0].strip()
        failed += job.returncode != 0
        print(("PASS " if job.returncode == 0 else "FAIL ") + name + ": " + text[-600:], flush=True)
    print(f"{len(jobs) - failed}/{len(jobs)} Windows checks passed")
    return bool(failed)


if __name__ == "__main__":
    raise SystemExit(main())
