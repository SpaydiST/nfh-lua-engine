#!/usr/bin/env python3
"""Cross-build isolated tests for Win32. Does not launch Windows executables."""
import argparse
from pathlib import Path
import struct
import subprocess
from verify_rebuild import ROOT, COMPONENTS

def build(cxx,out,name,files,extra=()):
    exe=out/(name+'.exe')
    cmd=[str(cxx),'-std=c++17','-Wall','-Wextra','-Wpedantic','-Werror',
         '-D_WIN32_WINNT=0x0601','-static',*[str(ROOT/f) for f in files],*extra,'-o',str(exe)]
    subprocess.run(cmd,check=True)
    data=exe.read_bytes()
    pe,=struct.unpack_from('<I',data,0x3c)
    if data[:2]!=b'MZ' or data[pe:pe+6]!=b'PE\0\0L\x01' or data[pe+24:pe+26]!=b'\x0b\x01':
        raise ValueError(f'{exe.name}: not Win32 i386')
    print(f'PE32 i386 LINK VERIFIED: {name} ({len(data)} bytes)',flush=True)

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--cxx',required=True,type=Path)
    p.add_argument('--zlib',required=True,type=Path,help='directory with Win32 libz.a and headers')
    p.add_argument('--out',required=True,type=Path,help='new output directory')
    a=p.parse_args()
    a.out.mkdir()
    z=a.zlib.resolve()
    zflags=['-I'+str(z),str(z/'libz.a')]
    for part,src in COMPONENTS.items():
        group={'container':'peep','scorer':'result'}.get(part,part)
        linked=[f'rebuild_{group}/{f}' for f in src]
        if part=='motion':linked.append('rebuild_core/room_routing.cpp')
        if part=='peep':linked.append('rebuild_episodes/episode_states.cpp')
        if part=='scene_render':linked.append('rebuild_video/video_pixels.cpp')
        if part=='result':linked.append('rebuild_app/UserData.cpp')
        if part=='scorer':linked.extend(['rebuild_app/UserData.cpp','rebuild_result/world_result.cpp'])
        build(a.cxx.absolute(),a.out,part,linked,zflags if part=='bnd' else [])
    linked=['rebuild_bnd/bnd.cpp','rebuild_core/room_routing.cpp','rebuild_loader/level_config.cpp',
            'rebuild_integration/level_resources.cpp','rebuild_integration/test_level_resources.cpp']
    build(a.cxx.absolute(),a.out,'integration',linked,zflags)
    catalog=['rebuild_app/UserData.cpp','rebuild_loader/level_config.cpp','rebuild_integration/campaign_catalog.cpp',
             'rebuild_integration/test_campaign_catalog.cpp']
    build(a.cxx.absolute(),a.out,'campaign',catalog)
    print('Components only. No Windows execution and no playable game verified.')
if __name__=='__main__': main()
