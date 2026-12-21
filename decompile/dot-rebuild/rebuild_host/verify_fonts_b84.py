#!/usr/bin/env python3
"""Verify Build 84 font registration and raster evidence without executing it."""
import argparse
import hashlib
from pathlib import Path
import struct
from xml.etree import ElementTree
from zipfile import ZipFile


def verify(gfx, data):
    image = gfx.read_bytes()
    if hashlib.sha256(image).hexdigest() != 'd7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f':
        raise ValueError('Not the pinned Build 84 GFXEngine.dll')
    # For the pinned .text and .rdata, RVA and raw offsets coincide.
    count = 0

    def check(va, expected):
        nonlocal count
        expected = bytes.fromhex(expected) if isinstance(expected, str) else expected
        raw = va - 0x10000000
        if image[raw:raw+len(expected)] != expected:
            raise ValueError(f'font evidence mismatch at {va:#x}')
        count += 1

    def ptr(va, target):
        check(va, struct.pack('<I', target))

    check(0x10023baa, "68 88 1f 0a 10")
    check(0x100a1f88, ('..\\data\\'+'\0').encode('utf-16le'))
    check(0x10023be4, "ff 15 08 f0 09 10")  # AddFontResourceA
    check(0x10023cd2, "ff 15 0c f0 09 10")  # RemoveFontResourceA
    ptr(0x100a1f84, 0x10023b50)  # vtable slot +0x1c = install
    check(0x1002409f, "ff 52 1c")          # call install with file
    check(0x1002403c, "ff 52 18")          # locale charset setter
    check(0x1003434e, "f7 da d1 e2")       # lfHeight = -2 * authored size
    check(0x10034362, "88 46 1f 88 56 1c")  # LOGFONT charset and italic
    check(0x10034368, "1b c9 81 e1 2c 01 00 00 81 c1 90 01 00 00")
    check(0x10034425, "ff 15 34 f0 09 10")  # CreateFontIndirectW
    check(0x100341f5, "ff 15 1c f0 09 10")  # GetTextExtentPoint32W
    check(0x10034673, "ff 15 20 f0 09 10")  # GetCharABCWidthsW (trailing bearing)
    check(0x1003467d, "3b c3 7d 04 29 44 24 10")
    check(0x10034690, "d1 f8")
    check(0x1003469c, "d1 f8")
    check(0x1003491c, "f7 d8 d1 e0 d1 e1")  # top-down at twice both dimensions
    check(0x1003449e, "66 89 42 0e 66 89 42 0c")  # bitcount and planes = 1
    check(0x1003496e, "ff 15 38 f0 09 10") # CreateDIBSection
    check(0x10034a2e, "e8 ad 82 00 00")    # draw wrapper
    check(0x1003ccf9, "ff 15 10 f0 09 10") # TextOutW
    check(0x1003483b, "83 e0 55 d1 ea d1 e9")
    check(0x10034866, "8a 80 a0 f4 09 10")
    check(0x1009f4a0, "00 3f 7f bf ff")   # 0 through 4 covered subpixels

    with ZipFile(data / 'gamedata.bnd') as game:
        root = ElementTree.fromstring(game.read('fonts.xml'))
    installs = [item['file'] for item in (e.attrib for e in root.findall('install'))]
    expected = ['acmesa.ttf', 'acmesai.ttf', 'acmesab.ttf', 'bluehigh.ttf', 'bluehigc.ttf']
    if root.tag != 'fonts' or root.find('locale').get('charset') != '0' or installs != expected:
        raise ValueError('Different font catalog')
    roles = root.findall('font')
    faces = {item.attrib['file'] for item in roles}
    if len(roles) != 48 or faces != {'A.C.M.E. Secret Agent', 'Blue Highway', 'Blue Highway Condensed', 'Courier New'}:
        raise ValueError('Different font families')
    present = [name for name in installs if (data / name).is_file()]
    print(f'FONT_STATIC_OK {count} GFX checks; 48 role rows in verified media; '
          f'{len(present)}/{len(installs)} declared loose resources found')


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('gfx_engine', type=Path)
    cli.add_argument('data', type=Path)
    args = cli.parse_args()
    verify(args.gfx_engine, args.data)
