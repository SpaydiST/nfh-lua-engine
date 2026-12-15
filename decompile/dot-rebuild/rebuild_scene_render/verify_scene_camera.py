#!/usr/bin/env python3
"""Read-only Build 84 camera checks. No executable image is launched."""
import argparse
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'rebuild_start'))
from verify_peep_startup import verify_image, SHA256, LOADER_SHA256

GFX_SHA256 = 'd7365ca2fba834a81648b225dc3c78c77ae0cf480204ccb857dd9626b8a7505f'

GAME = [
    ('Initial actor and snap bit', 0x43A251, 0x43A824, {
        0x43A252: 'mov ecx,dword ptr ds:0x5195ec', 0x43A269: 'call 0x413780',
        0x43A27D: 'call 0x409920', 0x43A2AD: 'push 0x5195ec',
        0x43A2CB: 'mov byte ptr [ecx+0x8],0x1', 0x43A810: 'call dword ptr [edx+0x8]',
    }),
    ('Actor identifiers', 0x4A74F0, 0x4A751F, {
        0x4A74F0: 'push 0x4e84c8', 0x4A74F5: 'push 0x5195ec',
        0x4A7510: 'push 0x4e7b4c', 0x4A7515: 'push 0x519628',
    }),
    ('Camera message constructor', 0x409920, 0x409953, {
        0x409936: 'mov dword ptr [eax],0x4e7990',
    }),
    ('Intro transition to non-snap focus', 0x471700, 0x471881, {
        0x4717BC: 'mov dword ptr [eax],0x4e7990', 0x47183D: 'mov byte ptr [edi+0x8],0x0',
        0x471861: 'call dword ptr [edx+0x8]',
    }),
    ('Camera dispatcher', 0x405F60, 0x405FD0, {0x405F8D: 'call dword ptr [eax+0xb0]'}),
]
LOADER = [
    ('XML size key', 0x1001CC30, 0x1001CC4D, {
        0x1001CC30: 'push 0x10027b14', 0x1001CC35: 'push 0x1003e658',
    }),
    ('Level size pair', 0x100083E7, 0x1000846E, {
        0x100083F5: 'mov dword ptr [eax],0x1002760c',
        0x1000843B: 'mov ecx,dword ptr ds:0x1003e658',
        0x1000845A: 'lea eax,[esi+0x4]', 0x10008469: 'call 0x1000c060',
    }),
    ('Size dispatcher', 0x10008240, 0x10008282, {0x1000826D: 'call dword ptr [eax+0x14c]'}),
]
GFX = [
    ('Size sink', 0x10028830, 0x10028844, {0x1002883A: 'call 0x10025cc0'}),
    ('Size storage', 0x10025CC0, 0x10025CD2, {
        0x10025CC2: 'mov dword ptr [ecx+0xa0],edx', 0x10025CCB: 'mov dword ptr [ecx+0xa4],eax',
    }),
    ('Actor anchor in parent room', 0x1002A0E0, 0x1002A11D, {
        0x1002A0EE: 'call 0x1002aa40', 0x1002A0FA: 'mov eax,0x190',
        0x1002A0FF: 'sub eax,edx', 0x1002A104: 'sub eax,ecx',
        0x1002A106: 'mov ecx,0x132', 0x1002A10B: 'mov dword ptr [esi+0x14],eax',
        0x1002A112: 'sub ecx,edx', 0x1002A114: 'sub ecx,eax',
        0x1002A116: 'mov dword ptr [esi+0x18],ecx',
    }),
    ('Request clamps, then snap or queue', 0x10028DC0, 0x10028EC8, {
        0x10028E19: 'call 0x1002b980', 0x10028E38: 'call 0x10025b10',
        0x10028E43: 'call 0x10029fd0', 0x10028E50: 'mov eax,0x320',
        0x10028E79: 'mov eax,0x200', 0x10028EAA: 'cmp byte ptr [ebp+0x8],bl',
        0x10028EB1: 'je 0x10028ebc', 0x10028EB5: 'call 0x10024d20',
        0x10028EC1: 'call dword ptr [eax+0x48]',
    }),
    ('Logical bounds', 0x10024D20, 0x10024D9A, {
        0x10024D24: 'mov edi,dword ptr [edx+0xa0]', 0x10024D2A: 'mov eax,0x320',
        0x10024D2F: 'sub eax,edi', 0x10024D54: 'mov edi,dword ptr [edx+0xa4]',
        0x10024D5A: 'mov dword ptr [edx+0x6c],eax', 0x10024D5D: 'mov eax,0x200',
        0x10024D62: 'sub eax,edi', 0x10024D87: 'mov dword ptr [edx+0x70],ecx',
    }),
    ('8-unit substeps and 4-step cap', 0x10024A8F, 0x10024ACB, {
        0x10024A99: 'cmp eax,0x8', 0x10024AA4: 'sar eax,0x3',
        0x10024AA7: 'cmp eax,0x4', 0x10024AAC: 'mov eax,0x4',
        0x10024AB1: 'mov dword ptr [edi+0x94],ebx', 0x10024AC6: 'call 0x10024b00',
    }),
    ('Independent signed step limits', 0x10024B00, 0x10024BE6, {
        0x10024B24: 'mov dword ptr [esp+0xc],0xfffffff0', 0x10024B39: 'sub eax,dword ptr [edx+0x6c]',
        0x10024B4D: 'cmp eax,0x10', 0x10024B5A: 'mov eax,0x100a1ee4',
        0x10024B6A: 'sub eax,edi', 0x10024B7D: 'cmp eax,0x10',
        0x10024B8A: 'mov eax,0x100a1ee4', 0x10024BB0: 'call 0x10024d20',
        0x10024BB6: 'jne 0x10024b36',
    }),
    ('Canvas to world', 0x10025990, 0x100259AD, {
        0x10025998: 'sub edx,dword ptr [ecx+0x70]', 0x1002599D: 'sub esi,dword ptr [ecx+0x6c]',
    }),
    ('World to room', 0x100259B0, 0x10025A3A, {
        0x10025A0D: 'sub eax,edi', 0x10025A13: 'sub ecx,edx',
    }),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('loader', type=Path)
    parser.add_argument('gfx', type=Path)
    parser.add_argument('--objdump', default='objdump')
    args = parser.parse_args()
    verify_image(args.game, SHA256, {0x4E7998: 0x405F60},
                 {0x4E84C8: 'neighbor', 0x4E7B4C: 'woody'}, GAME, args.objdump, 'game.exe')
    verify_image(args.loader, LOADER_SHA256, {0x10027614: 0x10008240},
                 {0x10027B14: 'size'}, LOADER, args.objdump, 'Loader.dll')
    slots = {0x100A1C10 + 0xB0: 0x10028DC0, 0x100A1C10 + 0x14C: 0x10028830,
             0x100A1AE0 + 0x20: 0x10025990, 0x100A1AE0 + 0x2C: 0x100259B0,
             0x100A1AE0 + 0x48: 0x10024D00, 0x100A1EE4: 16}
    verify_image(args.gfx, GFX_SHA256, slots, {}, GFX, args.objdump, 'GFXEngine.dll')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
