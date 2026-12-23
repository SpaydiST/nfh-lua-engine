"""Drive the rebuilt engine's own window with posted messages and grab its frames.

It never moves the user's mouse and never takes focus. Used by verify_windows_gui.py.
"""
import ctypes as C
from ctypes import wintypes as W
from pathlib import Path
import struct
import subprocess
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


class Game:
    def __init__(self, exe, data, profile=None, graphics="", sound=""):
        command = f'"{exe}" "{data}" "{graphics}" "{sound}"' + (f' "{profile}"' if profile else "")
        info = subprocess.STARTUPINFO(); info.dwFlags = 1; info.wShowWindow = 4  # SW_SHOWNOACTIVATE
        self.process = subprocess.Popen(command, startupinfo=info)
        self.hwnd = self._find(20)
        self.activate()

    def activate(self):
        """Active inside the engine's own input queue; the user's foreground window stays."""
        mine, other = C.WinDLL("kernel32").GetCurrentThreadId(), user.GetWindowThreadProcessId(self.hwnd, None)
        user.PeekMessageW(C.byref(W.MSG()), None, 0, 0, 0)
        user.AttachThreadInput(mine, other, True); user.SetActiveWindow(self.hwnd); user.AttachThreadInput(mine, other, False)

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
            if self.process.poll() is not None: raise RuntimeError(f"engine exited with {self.process.returncode}")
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

    def point(self, x, y):
        """Logical 800x600 pixel to a client LPARAM (the frame is centred with bars)."""
        w, h = self.size(); s = min(w / 800, h / 600)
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
        if self.alive():
            self.post(CLOSE)
            try: return self.process.wait(seconds)
            except subprocess.TimeoutExpired: self.process.kill(); return None
        return self.process.returncode
