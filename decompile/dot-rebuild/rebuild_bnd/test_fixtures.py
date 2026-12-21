"""Generate read-only BND/ZIP fixtures and run the compiled C++ test."""
import io
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import zipfile

class WriteOnly(io.BytesIO):
    def seek(self, *_):
        raise io.UnsupportedOperation("fixtures use a ZIP data descriptor")

def streamed(root):
    """Make one-member ZIP32s so shrinking a descriptor moves only the directory."""
    for mode, payload in [('plain', b'data'), ('signature-crc', bytes.fromhex('ac0a7ad5'))]:
        sink = WriteOnly()
        with zipfile.ZipFile(sink, 'w', compression=zipfile.ZIP_STORED) as z:
            z.writestr('entry', payload)
        raw = bytearray(sink.getvalue())
        central, = struct.unpack_from('<I', raw, len(raw)-6)
        start = central-16
        assert raw[start:start+4] == b'PK\x07\x08'
        if mode == 'signature-crc':
            assert raw[start+4:start+8] == raw[start:start+4]
        (root / (mode+'.bnd')).write_bytes(raw)
        for variant, size in [('unsigned-', 4), ('missing-', 16), ('partial-', 6)]:
            edited = raw[:start] + raw[start+size:]
            struct.pack_into('<I', edited, len(edited)-6, central-size)
            (root / (variant+mode+'.bnd')).write_bytes(edited)
        for field, offset in [('crc', start+4), ('compressed', start+8), ('length', start+12),
                              ('local-crc', 14), ('local-compressed', 18), ('local-length', 22)]:
            edited = raw.copy()
            edited[offset] ^= 1
            (root / (field+'-'+mode+'.bnd')).write_bytes(edited)

def windows_members(root):
    with zipfile.ZipFile(root / 'windows.bnd', 'w') as z:
        for key, payload in [(r'Room\Desk.TGA', b'art'), (r'SFX\Cue.WAV', b'sound'),
                             ('room/exact.tga', b'preferred'), (r'Room\Exact.tga', b'other'),
                             (r'Room\Ambig.tga', b'a'), ('room/AMBIG.tga', b'b'),
                             (r'Room\\Extra.tga', b'not-collapsed'),
                             (r'Room\..\File.tga', b'not-canonicalized')]:
            # ZipInfo's constructor rewrites backslashes on Windows.
            entry = zipfile.ZipInfo()
            entry.filename = key
            z.writestr(entry, payload)

with tempfile.TemporaryDirectory() as work:
    root = Path(work)
    plain = root / 'normal.bnd'
    with zipfile.ZipFile(plain, 'w') as z:
        z.writestr('scripts/init.lua', 'return 42\n', compress_type=zipfile.ZIP_STORED)
        z.writestr('levels/peep/level.xml', '<level/>', compress_type=zipfile.ZIP_DEFLATED)
        z.writestr('empty.bin', '', compress_type=zipfile.ZIP_DEFLATED)
        z.comment = b'fixture'
    sink = WriteOnly()
    with zipfile.ZipFile(sink, 'w', compression=zipfile.ZIP_DEFLATED) as z:
        z.writestr('scripts/init.lua', 'return 42\n')
    descriptor = root / 'descriptor.bnd'
    descriptor.write_bytes(sink.getvalue())
    raw = bytearray(plain.read_bytes())
    name_len, extra_len = struct.unpack_from('<HH', raw, 26)
    raw[30+name_len+extra_len] ^= 1
    badcrc = root / 'badcrc.bnd'
    badcrc.write_bytes(raw)
    truncated = root / 'truncated.bnd'
    truncated.write_bytes(raw[:-6])
    extra = root / 'media-probes'
    extra.mkdir()
    windows_members(extra)
    streamed(extra)
    subprocess.run([str(Path(sys.argv[1]).resolve()), str(plain), str(descriptor), str(badcrc),
                    str(truncated)],check=True)
