#!/usr/bin/env python3
"""Read only: Build 84 focus options, message order, input and retained focus."""
import argparse
from pathlib import Path
import subprocess
import sys

from verify_scene_camera import GFX_SHA256, SHA256, verify_image

GAME = [
    ('Autoscroll identifier, reader, default and writer', 0x409EF0, 0x40AA10, {
        0x409F49:'mov edx,dword ptr ds:0x51ce10', 0x409F8B:'mov byte ptr [ecx+0x4],al',
        0x40A8C0:'xor ecx,ecx', 0x40A90E:'mov byte ptr [eax+0x4],cl',
        0x40A9E1:'mov dl,byte ptr [esi+0x4]', 0x40A9E9:'mov ecx,dword ptr ds:0x51ce10',
    }),
    ('Autoscroll literal binding', 0x49A3E0, 0x49A3EF, {
        0x49A3E0:'push 0x4e8bc4', 0x49A3E5:'push 0x51ce10',
    }),
    ('Retain GameOptions', 0x401110, 0x40112F, {0x401111:'mov ecx,dword ptr [eax+0x2c]'}),
    ('Options passed as final World construction argument', 0x406DB4, 0x406E33, {
        0x406DBB:'call 0x401110', 0x406DC9:'mov dword ptr [ecx],eax',
        0x406E2E:'call 0x43c160',
    }),
    ('World construction and options field', 0x43BB90, 0x43C1AB, {
        0x43BBFE:'mov dword ptr [esi+0x48],ebx', 0x43BC36:'mov ebp,dword ptr [esp+0x3c]',
        0x43BC5B:'mov dword ptr [esi+0x1c],ebp', 0x43BC90:'cmp byte ptr [ebp+0x5],bl',
        0x43BF05:'mov ecx,dword ptr [esp+0x20]', 0x43BF51:'call 0x43bb90',
        0x43BF56:'mov dword ptr [esi],0x4e0cb8', 0x43C076:'mov ecx,dword ptr [esp+0x28]',
        0x43C091:'call 0x43bf00', 0x43C181:'lea eax,[esp+0x30]', 0x43C1A6:'call 0x43c040',
    }),
    ('World is first job argument; Actor is second', 0x439CD0, 0x439D96, {
        0x439CEA:'mov ebp,ecx', 0x439D84:'mov dword ptr [eax],ebp', 0x439D91:'call 0x444db0',
    }),
    ('Jobs receive World before Actor', 0x444DB0, 0x444E20, {
        0x444DCC:'mov esi,ecx', 0x444DF4:'mov ebp,dword ptr [esp+0x2c]',
        0x444E0C:'mov dword ptr [eax],esi', 0x444E11:'mov dword ptr [eax],ebp',
        0x444E1D:'call dword ptr [edx+0x8]',
    }),
    ('Reaction callback registered and appended', 0x470D69, 0x470D98, {
        0x470D6D:'push 0x47b350', 0x470D73:'call 0x47c6c0', 0x470D93:'call 0x4766e0',
    }),
    ('Sequence queues callback for ordinary processing', 0x4765D4, 0x4765F5, {
        0x4765D4:'push 0x0', 0x4765F0:'call 0x444d30',
    }),
    ('Both callback wrappers preserve argument order', 0x47C480, 0x47C74C, {
        0x47C48C:'mov dword ptr [eax+0x4],ecx', 0x47C4B6:'mov edx,dword ptr [esp+0x18]',
        0x47C4C3:'mov edx,dword ptr [esp+0x18]', 0x47C4D8:'call dword ptr [ecx+0x4]',
        0x47C566:'mov edx,dword ptr [esp+0x18]', 0x47C56F:'mov edx,dword ptr [esp+0x18]',
        0x47C58D:'call dword ptr [eax+0x8]', 0x47C5FE:'mov dword ptr [esi],0x4e59b8',
        0x47C6FD:'mov dword ptr [esi],0x4e5994', 0x47C747:'call 0x47c5b0',
    }),
    ('Plus 1c getter', 0x444B00, 0x444B1D, {0x444B01:'mov ecx,dword ptr [ecx+0x1c]'}),
    ('Visitor then conditional smooth Neighbor request', 0x47B250, 0x47B443, {
        0x47B287:'mov dword ptr [eax],0x4e7990', 0x47B2EB:'mov byte ptr [esi+0x8],0x0',
        0x47B311:'call dword ptr [edx+0x8]', 0x47B381:'mov dword ptr [eax],0x4e5798',
        0x47B3CF:'mov edi,dword ptr [esp+0x2c]', 0x47B3ED:'call dword ptr [edx+0x8]',
        0x47B406:'mov ecx,edi', 0x47B408:'call 0x444b00', 0x47B415:'mov bl,byte ptr [eax+0x4]',
        0x47B421:'je 0x47b443', 0x47B424:'mov ecx,dword ptr ds:0x5195ec', 0x47B43B:'call 0x47b250',
    }),
    ('Visitor dispatch', 0x479B00, 0x479B40, {0x479B2D:'call dword ptr [eax+0x68]'}),
    ('Retained target selection', 0x4388E0, 0x438A33, {
        0x4388FD:'mov al,byte ptr [edi+0x4c]', 0x43890A:'cmp byte ptr [esp+0x28],bl',
        0x43890E:'je 0x438a1f', 0x438930:'mov dword ptr [edi+0x48],esi',
        0x438946:'call 0x448bf0', 0x438958:'push 0x20', 0x43895A:'call 0x43c2b0',
        0x438979:'mov dword ptr [edi+0x48],ebx', 0x438997:'mov dword ptr [eax],0x4e79e4',
        0x4389D8:'mov ecx,dword ptr ds:0x5195ec', 0x4389F7:'mov byte ptr [esi+0x4],al',
        0x438A0D:'mov cl,byte ptr [esp+0x28]', 0x438A11:'mov byte ptr [edi+0x4c],cl',
    }),
    ('World step order and retained target repost', 0x43B2CD, 0x43B39B, {
        0x43B2D0:'mov al,byte ptr [esi+0x88]', 0x43B2DC:'je 0x43b399',
        0x43B2F5:'call 0x439cd0', 0x43B2FC:'call 0x438a80', 0x43B301:'cmp dword ptr [esi+0x48],ebp',
        0x43B31B:'mov dword ptr [eax],0x4e7990', 0x43B372:'mov ecx,dword ptr [esi+0x48]',
        0x43B379:'mov byte ptr [edi+0x8],0x0', 0x43B38A:'call dword ptr [edx+0x8]',
    }),
    ('Focus vs center controls', 0x4085EA, 0x408884, {
        0x4085EA:'push 0x4e7b74', 0x40861A:'call dword ptr [edx+0x44]',
        0x408642:'call dword ptr [edx+0x40]', 0x408673:'call dword ptr [eax+0x40]',
        0x40868B:'push 0x4e7b58', 0x4086DB:'call dword ptr [edx+0x40]',
        0x4086E8:'call dword ptr [eax+0x44]', 0x408709:'call 0x409920',
        0x408735:'push 0x4e7b4c', 0x40876A:'mov byte ptr [esi+0x8],bl',
        0x408792:'push 0x4e7b2c', 0x4087E2:'call dword ptr [eax+0x40]',
        0x4087EF:'call dword ptr [edx+0x44]', 0x408810:'call 0x409920',
        0x40883C:'push 0x4e84c8', 0x408871:'mov byte ptr [esi+0x8],bl',
    }),
    ('Pointer capture before ordinary clicks', 0x407E7F, 0x407ED6, {
        0x407E88:'call dword ptr [edx+0x44]', 0x407EA0:'je 0x407ee3',
        0x407EA9:'test al,0x1', 0x407EAD:'test byte ptr [esi+0x4],0x1',
        0x407EB3:'test al,0x2', 0x407EB7:'test byte ptr [esi+0x4],0x2',
        0x407ECB:'call dword ptr [eax+0x40]', 0x407ED3:'mov al,0x1',
    }),
]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('game', type=Path)
    parser.add_argument('gfx', type=Path)
    parser.add_argument('--objdump', default='objdump')
    args = parser.parse_args()
    slots = {0x4E57A0:0x479B00, 0x4E599C:0x47C4A0, 0x4E59C0:0x47C550,
             0x4E7998:0x405F60, 0x4E0CF8:0x4388E0, 0x4E0CFC:0x436F90}
    strings = {0x4E8BC4:'autoscroll', 0x4E7B74:'focus_neighbor', 0x4E7B58:'center_woody',
               0x4E7B2C:'center_neighbor', 0x4E7B4C:'woody', 0x4E84C8:'neighbor'}
    verify_image(args.game, SHA256, slots, strings, GAME, args.objdump, 'game.exe')
    checks = [('Graphics visitor acknowledges without a focus', 0x1000EC10, 0x1000EC15, {
        0x1000EC10:'mov al,0x1', 0x1000EC12:'ret 0x4',
    })]
    verify_image(args.gfx, GFX_SHA256,
                 {0x100A1C78:0x1000EC10, 0x100A1CC0:0x10028DC0}, {}, checks,
                 args.objdump, 'GFXEngine.dll')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
