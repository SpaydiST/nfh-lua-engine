"""Drive the rebuilt engine's own window with posted messages and grab its frames.

The engine runs on its own window-station desktop, so it is the active window there while the
user's desktop, focus and mouse stay untouched. Used by verify_windows_gui.py.
"""
import ctypes as C
from ctypes import wintypes as W
from pathlib import Path
import struct
import time
import zlib

user, gdi = C.WinDLL("user32", use_last_error=True), C.WinDLL("gdi32")
try: C.WinDLL("shcore").SetProcessDpiAwareness(2)
except OSError: pass
user.GetDC.restype = user.GetWindowDC.restype = gdi.CreateCompatibleDC.restype = C.c_void_p
gdi.CreateCompatibleBitmap.restype = gdi.SelectObject.restype = C.c_void_p
user.GetDC.argtypes = [W.HWND]; user.ReleaseDC.argtypes = [W.HWND, C.c_void_p]
gdi.CreateCompatibleDC.argtypes = gdi.DeleteDC.argtypes = gdi.DeleteObject.argtypes = [C.c_void_p]
gdi.CreateCompatibleBitmap.argtypes = [C.c_void_p, C.c_int, C.c_int]
gdi.SelectObject.argtypes = [C.c_void_p, C.c_void_p]
gdi.GetDIBits.argtypes = [C.c_void_p, C.c_void_p, W.UINT, W.UINT, C.c_void_p, C.c_void_p, W.UINT]
user.PrintWindow.argtypes = [W.HWND, C.c_void_p, W.UINT]
user.PostMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]
MOVE, LDOWN, LUP, RDOWN, RUP, KEYDOWN, KEYUP, CLOSE = 0x200, 0x201, 0x202, 0x204, 0x205, 0x100, 0x101, 0x10


class StartupInfo(C.Structure):
    _fields_ = [("cb", W.DWORD), ("reserved", W.LPWSTR), ("desktop", W.LPWSTR), ("title", W.LPWSTR)] + \
        [(n, W.DWORD) for n in ("x", "y", "w", "h", "cw", "ch", "fill", "flags")] + \
        [("show", W.WORD), ("cb2", W.WORD), ("lp2", C.c_void_p), ("i", W.HANDLE), ("o", W.HANDLE), ("e", W.HANDLE)]


class ProcessInfo(C.Structure):
    _fields_ = [("process", W.HANDLE), ("thread", W.HANDLE), ("pid", W.DWORD), ("tid", W.DWORD)]


kernel = C.WinDLL("kernel32", use_last_error=True)
user.CreateDesktopW.restype = W.HANDLE
user.CreateDesktopW.argtypes = [W.LPCWSTR, C.c_void_p, C.c_void_p, W.DWORD, W.DWORD, C.c_void_p]
user.SetThreadDesktop.argtypes = [W.HANDLE]
kernel.WaitForSingleObject.argtypes = [W.HANDLE, W.DWORD]
kernel.GetExitCodeProcess.argtypes = [W.HANDLE, C.c_void_p]
kernel.TerminateProcess.argtypes = [W.HANDLE, W.UINT]


class Process:
    def __init__(self, command, desktop):
        info, out = StartupInfo(), ProcessInfo()
        info.cb, info.desktop, info.flags, info.show = C.sizeof(info), desktop, 1, 1
        if not kernel.CreateProcessW(None, C.create_unicode_buffer(command), None, None, False, 0, None, None,
                                     C.byref(info), C.byref(out)):
            raise C.WinError(C.get_last_error())
        self.handle, self.pid = out.process, out.pid

    def wait(self, seconds):
        if kernel.WaitForSingleObject(self.handle, int(seconds * 1000)): return None
        code = W.DWORD(); kernel.GetExitCodeProcess(self.handle, C.byref(code)); return code.value

    def poll(self): return self.wait(0)

    def kill(self): kernel.TerminateProcess(self.handle, 1)


class Game:
    """One engine per Python process: the calling thread joins the private desktop."""
    def __init__(self, exe, data, profile=None, graphics="", sound="", borderless=False):
        name = f"nfh-rebuild-{kernel.GetCurrentProcessId()}"
        self.desktop = user.CreateDesktopW(name, None, None, 0, 0x10000000, None)
        if not self.desktop or not user.SetThreadDesktop(self.desktop): raise C.WinError(C.get_last_error())
        self.borderless, self.exe = borderless, exe
        self.line = lambda folder: f'"{exe}" {"--borderless " if borderless else ""}"{folder}" "{graphics}" "{sound}"' + (f' "{profile}"' if profile else "")
        self.command = self.line(data)
        self.name = name
        self.again()

    def again(self, data=None):
        """Launch the same command line on the same desktop once more, or with another data folder."""
        if data: self.command = self.line(data)
        self.process = Process(self.command, self.name)
        self.hwnd = self._find(20)
        return self

    def _windows(self):
        found = []
        @C.WINFUNCTYPE(W.BOOL, W.HWND, W.LPARAM)
        def visit(hwnd, _):
            pid = W.DWORD(); user.GetWindowThreadProcessId(hwnd, C.byref(pid))
            if pid.value == self.process.pid and user.IsWindowVisible(hwnd): found.append(hwnd)
            return True
        user.EnumWindows(visit, 0)
        return found

    def _find(self, seconds):
        end = time.time() + seconds
        while time.time() < end:
            if self.process.poll() is not None: raise RuntimeError(f"engine exited with {self.process.poll()}")
            windows = self._windows()
            if windows: return windows[0]
            time.sleep(0.05)
        raise RuntimeError("no engine window")

    @property
    def title(self):
        text = C.create_unicode_buffer(512); user.GetWindowTextW(self.hwnd, text, 512); return text.value

    def alive(self): return self.process.poll() is None

    def size(self):
        r = W.RECT(); user.GetClientRect(self.hwnd, C.byref(r)); return r.right, r.bottom

    def scale(self):
        """ui::fit: whole 4x3 units; an ordinary window never enlarges the frame."""
        w, h = self.size(); units = min(w // 4, h // 3)
        return (units if self.borderless else min(200, units)) / 200

    def point(self, x, y):
        """Logical 800x600 pixel to a client LPARAM (the frame is centred with bars)."""
        w, h = self.size(); s = self.scale()
        px, py = int((w - 800 * s) / 2 + (x + .5) * s), int((h - 600 * s) / 2 + (y + .5) * s)
        return (py & 0xffff) << 16 | (px & 0xffff)

    def post(self, message, key=0, data=0): user.PostMessageW(self.hwnd, message, key, data)

    def move(self, x, y): self.post(MOVE, 0, self.point(x, y))

    def click(self, x, y, right=False, hold=0.06):
        self.move(x, y); time.sleep(.05)
        p = self.point(x, y)
        self.post(RDOWN if right else LDOWN, 2 if right else 1, p); time.sleep(hold)
        self.post(RUP if right else LUP, 0, p)

    def key(self, code, hold=0.05):
        self.post(KEYDOWN, code, 1); time.sleep(hold); self.post(KEYUP, code, 0xC0000001)

    def frame(self, path=None):
        """Client pixels as (w, h, BGRX bytes); optionally also a PNG."""
        w, h = self.size()
        screen = user.GetDC(self.hwnd); dc = gdi.CreateCompatibleDC(screen)
        bitmap = gdi.CreateCompatibleBitmap(screen, w, h); old = gdi.SelectObject(dc, bitmap)
        user.PrintWindow(self.hwnd, dc, 3)  # PW_CLIENTONLY | PW_RENDERFULLCONTENT
        gdi.SelectObject(dc, old)
        head = struct.pack("<IiiHHIIiiII", 40, w, -h, 1, 32, 0, 0, 0, 0, 0, 0) + bytes(16)
        pixels = C.create_string_buffer(w * h * 4)
        gdi.GetDIBits(dc, bitmap, 0, h, pixels, C.create_string_buffer(head), 0)
        gdi.DeleteObject(bitmap); gdi.DeleteDC(dc); user.ReleaseDC(self.hwnd, screen)
        raw = pixels.raw
        if path:
            rgb = bytearray(w * h * 3)
            rgb[0::3], rgb[1::3], rgb[2::3] = raw[2::4], raw[1::4], raw[0::4]
            rows = b"".join(b"\0" + rgb[y * w * 3:(y + 1) * w * 3] for y in range(h))
            chunk = lambda t, d: struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
            Path(path).write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0))
                                   + chunk(b"IDAT", zlib.compress(rows, 1)) + chunk(b"IEND", b""))
        return w, h, raw

    def close(self, seconds=5):
        """The engine's own exit code, or None if it had to be killed."""
        if self.alive(): self.post(CLOSE)
        code = self.process.wait(seconds)
        if code is None: self.process.kill()
        return code
