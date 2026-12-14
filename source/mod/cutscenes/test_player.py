"""Standalone, silent, hidden-window checks. Never starts game.exe."""
from pathlib import Path
import ctypes
from ctypes import wintypes
import hashlib
import json
import shutil
import struct
import subprocess
import sys
import time

root = Path(__file__).resolve().parent
output = Path(sys.argv[1]).resolve()
output.mkdir(parents=True, exist_ok=False)
results = []

def run(name, command, expected=0):
    started = time.monotonic()
    value = subprocess.run([str(x) for x in command], capture_output=True, timeout=25)
    text = (value.stdout + value.stderr).decode('utf-8', errors='replace')
    row = dict(case=name, command=[str(x) for x in command], exit=value.returncode,
               seconds=round(time.monotonic() - started, 3), log=text)
    results.append(row)
    (output / (name + '.log')).write_text(text, encoding='utf-8')
    assert value.returncode == expected, row
    return row

def command(file, skip=0, capture=None):
    value = [root / 'CutscenePlayer.exe', file, '0', '0', '0', 'hidden', str(skip), 'v1']
    return value + ([capture] if capture else [])

def pixels(path):
    data = path.read_bytes()
    offset, = struct.unpack_from('<I', data, 10)
    width, height = struct.unpack_from('<ii', data, 18)
    assert height < 0 and data[:2] == b'BM'
    def pixel(x, y):
        at = offset + (y * width + x) * 4
        return tuple(data[at:at + 3])
    return width, -height, pixel

run('policy', [root / 'test_policy.exe'])
for name, width, height in [('intro', 320, 180), ('large', 800, 450)]:
    run('fixture-' + name, [root / 'make_fixture.exe', output / (name + '.mp4'), width, height, 3])
run('small', command(output / 'intro.mp4', capture=output / 'small.bmp'))
run('cropped', command(output / 'large.mp4', capture=output / 'cropped.bmp'))
w, h, p = pixels(output / 'small.bmp')
assert (w, h) == (640, 360)
active = [(x, y) for y in range(h) for x in range(w) if p(x, y) != (0, 0, 0)]
bounds = [min(x for x, y in active), min(y for x, y in active),
          max(x for x, y in active) + 1, max(y for x, y in active) + 1]
assert bounds == [0, 0, 640, 360], bounds
w, h, p = pixels(output / 'cropped.bmp')
assert (w, h) == (640, 360)
# The fixture's blue channel is source-x modulo 256. The whole 800-wide frame
# is scaled into 640 pixels, so x=320 shows source x=400 and x=0 shows x=0.
assert abs(p(2, 180)[0] - 2.5) <= 8 and abs(p(320, 180)[0] - 144) <= 8
run('escape', command(output / 'intro.mp4', skip=800), expected=10)
unicode = output / '\u041f\u0430\u043f\u043a\u0430 \u0441 \u043f\u0440\u043e\u0431\u0435\u043b\u0430\u043c\u0438'
unicode.mkdir()
shutil.copy2(output / 'intro.mp4', unicode / 'intro.mp4')
run('unicode', command(unicode / 'intro.mp4'))
run('missing', command(output / 'missing.mp4'), expected=20)
(output / 'broken.mp4').write_bytes(b'Not an MP4 file')
run('broken', command(output / 'broken.mp4'), expected=20)
run('controller', [root / 'test_controller.exe', output / 'controller-storage', output / 'intro.mp4'])

# Read the real helper process' DPI awareness while its hidden HWND exists.
with subprocess.Popen([str(x) for x in command(output / 'intro.mp4')], stdout=subprocess.PIPE,
                      stderr=subprocess.STDOUT) as process:
    time.sleep(0.7)
    awareness = ctypes.c_int(-1)
    query = ctypes.windll.shcore.GetProcessDpiAwareness
    query.argtypes = [wintypes.HANDLE, ctypes.POINTER(ctypes.c_int)]
    query.restype = ctypes.c_long
    assert query(int(process._handle), ctypes.byref(awareness)) == 0
    assert awareness.value == 2, awareness.value
    dpi = []
    callback_type = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    dpi_for_window = ctypes.windll.user32.GetDpiForWindow
    dpi_for_window.argtypes = [wintypes.HWND]
    dpi_for_window.restype = wintypes.UINT
    @callback_type
    def window_info(window, unused):
        owner = wintypes.DWORD()
        ctypes.windll.user32.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == process.pid:
            dpi.append(dpi_for_window(window))
        return True
    ctypes.windll.user32.EnumWindows(window_info, 0)
    text = process.communicate(timeout=20)[0].decode('utf-8', errors='replace')
    assert process.returncode == 0
    results.append(dict(case='dpi-manifest', exit=process.returncode,
                        processAwareness=awareness.value, windowDpi=dpi, log=text))

report = dict(playerSHA256=hashlib.sha256((root / 'CutscenePlayer.exe').read_bytes()).hexdigest(),
              dllSHA256=hashlib.sha256((root / 'Cutscenesmod.dll').read_bytes()).hexdigest(),
              geometry=dict(smallActiveBounds=bounds, scaledSourceOffset=[0, 0]), results=results)
(output / 'results.json').write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding='utf-8')
print('PASS hidden native player/controller, real pixel geometry, Esc, Unicode, fallback, DPI:', dpi)
