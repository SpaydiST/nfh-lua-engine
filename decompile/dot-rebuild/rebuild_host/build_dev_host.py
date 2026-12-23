#!/usr/bin/env python3
"""Build a Win32 scene/actor development host, not a release."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse
import hashlib
import shutil
import struct
import subprocess
import tempfile

root=Path(__file__).resolve().parents[1]
src=[
    'rebuild_bnd/bnd.cpp','rebuild_loader/level_config.cpp','rebuild_core/room_routing.cpp',
    'rebuild_motion/actor_motion.cpp','rebuild_motion/interaction_reach.cpp','rebuild_assetmap/asset_map.cpp','rebuild_tga/tga.cpp',
    'rebuild_integration/campaign_catalog.cpp','rebuild_integration/level_resources.cpp',
    'rebuild_host/host_session.cpp','rebuild_host/actor_lab.cpp','rebuild_host/run_session.cpp','rebuild_host/scene_assets.cpp',
    'rebuild_host/scene_bindings.cpp','rebuild_video/video_pixels.cpp',
    'rebuild_scene_render/scene_render.cpp','rebuild_episodes/episode_states.cpp',
    'rebuild_peep/peep_adapter.cpp','rebuild_peep/container_flow.cpp','rebuild_host/HostWin32.cpp',
    'rebuild_host/peep_stock_host.cpp','rebuild_motion/stock_peep_neighbor.cpp','rebuild_result/reaction_scorer.cpp',
    'rebuild_result/peep_stock_neighbor.cpp','rebuild_result/peep_stock_object_jobs.cpp','rebuild_result/peep_glue_reaction.cpp',
    'rebuild_result/peep_fartbag_reaction.cpp','rebuild_peep_antenna/peep_antenna.cpp',
    'rebuild_peep/microwave_reaction.cpp','rebuild_peep/microwave_runtime.cpp','rebuild_peep/microwave_queue.cpp',
    'rebuild_result/world_result.cpp','rebuild_app/UserData.cpp','rebuild_start/classic_woody_intro.cpp',
    'rebuild_loader/classic_container.cpp','rebuild_host/mail_stock_host.cpp','rebuild_host/route_stock_host.cpp','rebuild_motion/classic_stock_mover.cpp',
    'rebuild_mail/mail_profile.cpp','rebuild_mail/mail_runtime.cpp','rebuild_mail/mail_behaviors.cpp',
    'rebuild_host/sofa_stock_host.cpp','rebuild_sofa/sofa_profile.cpp',
    'rebuild_sofa/sofa_neighbor_plan.cpp','rebuild_sofa/sofa_neighbor_runtime.cpp','rebuild_result/showcase_campaign.cpp',
    'rebuild_pie/pie_neighbor_script.cpp','rebuild_pie/pie_stock.cpp','rebuild_host/pie_kitchen_prelude.cpp','rebuild_motion/woody_hide.cpp','rebuild_host/host_media.cpp','rebuild_audio/pcm_wave.cpp','rebuild_audio/event_audio.cpp','rebuild_audio/background_music.cpp',
    'rebuild_scene_render/frame_binding.cpp','rebuild_scene_render/scene_media.cpp',
    'rebuild_scene_render/animation_clock.cpp','rebuild_scene_render/world_draw.cpp',
    'rebuild_scene_render/media_playback.cpp'
]
def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cxx', type=Path, required=True)
    parser.add_argument('--zlib', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--jobs', type=int, default=3, choices=range(1,7))
    a=parser.parse_args()
    output=a.out.absolute()
    if output.exists():
        raise FileExistsError('Refusing to overwrite an existing binary')
    try:
        # Never compile live headers while independent restorations are being edited.
        with tempfile.TemporaryDirectory(prefix="nfh84-win-build-") as work_dir:
            work=Path(work_dir)
            snapshot=work/"src"
            for folder in [*root.glob("rebuild_*"),root/"loader_model"]:
                if not folder.is_dir():
                    continue
                for file in folder.rglob("*"):
                    if file.is_file() and file.suffix in {".h",".hpp",".cpp",".inc"}:
                        copy=snapshot/file.relative_to(root)
                        copy.parent.mkdir(parents=True,exist_ok=True)
                        shutil.copy2(file,copy)
            tool=str(a.cxx.absolute())
            flags=['-std=c++17','-O2','-Wall','-Wextra','-Wpedantic','-Werror',
                   f'-I{a.zlib.resolve()}',f'-ffile-prefix-map={snapshot}=.',
                   '-municode']
            def unit(item):
                index, path=item
                obj=work/f'part{index}.o'
                subprocess.run([tool,*flags,'-c',str(snapshot/path),'-o',str(obj)],check=True)
                return str(obj)
            with ThreadPoolExecutor(max_workers=a.jobs) as pool:
                units=list(pool.map(unit,enumerate(src)))
            subprocess.run([tool,'-municode','-mwindows','-s','-static',*units,str(a.zlib.resolve()/'libz.a'),
                            '-lgdi32','-luser32','-lcomdlg32','-lshell32','-lwinmm','-lole32','-lmfuuid','-lshlwapi','-o',str(output)],check=True)
        data=output.read_bytes()
        pe,=struct.unpack_from('<I',data,0x3c)
        if data[:2]!=b'MZ' or data[pe:pe+6]!=b'PE\x00\x00L\x01' or data[pe+24:pe+26]!=b'\x0b\x01':
            raise ValueError('Output is not x86 PE32')
    except Exception:
        output.unlink(missing_ok=True)
        raise
    print('Win32 GUI LINKED (not run):',hashlib.sha256(data).hexdigest())
if __name__=='__main__':main()
