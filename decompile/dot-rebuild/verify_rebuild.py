#!/usr/bin/env python3
"""Run the reconstructed subset tests. Never treat them as a release proof."""
from pathlib import Path
import argparse
import os
import shlex
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
COMPONENTS = {
    'app': ['UserData.cpp', 'UserData_test.cpp'],
    'core': ['room_routing.cpp', 'test_room_routing.cpp'],
    'episodes': ['episode_states.cpp', 'test_episode_states.cpp'],
    'jobs': ['test_script_queue.cpp'],
    'loader': ['level_config.cpp', 'test_level_config.cpp'],
    'video': ['video_pixels.cpp', 'test_video_pixels.cpp'],
    'timing': ['test_animation_timing.cpp'],
    'tick': ['test_world_tick.cpp'],
    'start': ['test_peep_startup.cpp'],
    'container': ['container_flow.cpp','container_flow_test.cpp'],
    'scorer': ['reaction_scorer.cpp','reaction_scorer_test.cpp'],
    'scene_render': ['scene_render.cpp', 'test_scene_render.cpp'],
    'result': ['world_result.cpp', 'world_result_test.cpp'],
    'audio': ['pcm_wave.cpp', 'test_pcm_wave.cpp'],
    'tga': ['tga.cpp', 'test_tga.cpp'],
    'assetmap': ['asset_map.cpp', 'test_asset_map.cpp'],
    'motion': ['actor_motion.cpp', 'test_actor_motion.cpp'],
    'peep': ['peep_adapter.cpp', 'test_peep_adapter.cpp'],

    'bnd': ['bnd.cpp', 'test_bnd.cpp'],
}

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--guide', type=Path, help='optional local game-guide HTML for the known-schema fixture')
    parser.add_argument('--release', action='store_true', help='fail closed until a full playable Windows game is validated')
    args = parser.parse_args()
    cxx = shlex.split(os.environ.get('CXX', 'g++'))
    flags = ['-std=c++17','-Wall','-Wextra','-Wpedantic','-Werror','-fsanitize=undefined']
    try:
        with tempfile.TemporaryDirectory(prefix='nfh-rebuild-tests-') as name:
            work = Path(name)
            for part, source_names in COMPONENTS.items():
                source_dir = ROOT / ('rebuild_' + {'container':'peep','scorer':'result'}.get(part,part))
                exe = work / (part + '.exe' if os.name == 'nt' else part)
                extra = ['-lz'] if part == 'bnd' else []
                linked = [str(source_dir / f) for f in source_names]
                if part == 'motion': linked.append(str(ROOT/'rebuild_core/room_routing.cpp'))
                if part == 'peep': linked.append(str(ROOT/'rebuild_episodes/episode_states.cpp'))
                if part == 'container': linked.extend(str(ROOT/p) for p in (
                    'rebuild_peep/peep_adapter.cpp','rebuild_episodes/episode_states.cpp'))
                if part == 'scene_render': linked.append(str(ROOT/'rebuild_video/video_pixels.cpp'))
                if part == 'result': linked.append(str(ROOT/'rebuild_app/UserData.cpp'))
                if part == 'scorer': linked.extend(str(ROOT/p) for p in (
                    'rebuild_app/UserData.cpp','rebuild_result/world_result.cpp','rebuild_loader/level_config.cpp'))
                subprocess.run([*cxx,*flags,*linked,*extra,'-o',str(exe)],
                               check=True, cwd=work)
                command = [str(exe)]
                if part == 'bnd':
                    command = [sys.executable,str(source_dir / 'test_fixtures.py'),str(exe)]
                if part == 'loader' and args.guide:
                    fixture = work / 'fixture'
                    subprocess.run([sys.executable,str(source_dir/'export_guide_fixture.py'),str(args.guide.resolve()),str(fixture)],
                                   check=True, cwd=work)
                    command.append(str(fixture))
                subprocess.run(command,check=True,cwd=work)
                print(f'PASS local component: {part}',flush=True)
            exe = work / ('integration.exe' if os.name == 'nt' else 'integration')
            linked = ['rebuild_bnd/bnd.cpp','rebuild_core/room_routing.cpp','rebuild_loader/level_config.cpp',
                      'rebuild_integration/level_resources.cpp','rebuild_integration/test_level_resources.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-lz','-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([sys.executable,str(ROOT/'rebuild_integration/test_fixture.py'),str(exe)],
                           check=True,cwd=work)
            print('PASS integration: BND -> XML -> directed-room graph',flush=True)
            exe = work / ('campaign.exe' if os.name == 'nt' else 'campaign')
            linked = ['rebuild_app/UserData.cpp','rebuild_loader/level_config.cpp',
                      'rebuild_integration/campaign_catalog.cpp','rebuild_integration/test_campaign_catalog.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([str(exe)],check=True,cwd=work)
            print('PASS integration: native grouped leveldata -> app catalog',flush=True)
            exe = work / ('host.exe' if os.name == 'nt' else 'host')
            linked = ['rebuild_bnd/bnd.cpp','rebuild_core/room_routing.cpp','rebuild_loader/level_config.cpp',
                      'rebuild_integration/campaign_catalog.cpp','rebuild_integration/level_resources.cpp',
                      'rebuild_host/host_session.cpp','rebuild_host/test_host_session.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-lz','-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([sys.executable,str(ROOT/'rebuild_host/test_fixture.py'),str(exe)],
                           check=True,cwd=work)
            print('PASS integration: game data -> episode/room inspector',flush=True)
            exe = work / ('sprites.exe' if os.name == 'nt' else 'sprites')
            linked = ['rebuild_bnd/bnd.cpp','rebuild_tga/tga.cpp','rebuild_host/scene_assets.cpp',
                      'rebuild_host/test_scene_assets.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-lz','-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([sys.executable,str(ROOT/'rebuild_host/test_asset_fixture.py'),str(exe)],
                           check=True,cwd=work)
            print('PASS integration: graphics archive -> exact TGA resource',flush=True)
            exe = work / ('actor_lab.exe' if os.name == 'nt' else 'actor_lab')
            linked = ['rebuild_bnd/bnd.cpp','rebuild_core/room_routing.cpp','rebuild_loader/level_config.cpp',
                      'rebuild_motion/actor_motion.cpp','rebuild_assetmap/asset_map.cpp',
                      'rebuild_integration/campaign_catalog.cpp','rebuild_integration/level_resources.cpp',
                      'rebuild_host/host_session.cpp','rebuild_host/actor_lab.cpp','rebuild_host/test_actor_lab.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-lz','-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([sys.executable,str(ROOT/'rebuild_host/test_actor_lab_fixture.py'),str(exe)],
                           check=True,cwd=work)
            print('PASS integration: placed actor -> exact native-schema speeds -> projected walk',flush=True)
            exe = work / ('run_session.exe' if os.name == 'nt' else 'run_session')
            linked = ['rebuild_bnd/bnd.cpp','rebuild_core/room_routing.cpp','rebuild_loader/level_config.cpp',
                      'rebuild_motion/actor_motion.cpp','rebuild_assetmap/asset_map.cpp',
                      'rebuild_integration/campaign_catalog.cpp','rebuild_integration/level_resources.cpp',
                      'rebuild_episodes/episode_states.cpp','rebuild_peep/peep_adapter.cpp',
                      'rebuild_peep/container_flow.cpp','rebuild_motion/interaction_reach.cpp',
                      'rebuild_host/host_session.cpp','rebuild_host/actor_lab.cpp','rebuild_host/scene_bindings.cpp',
                      'rebuild_host/run_session.cpp','rebuild_host/test_run_session.cpp','rebuild_host/peep_stock_host.cpp',
                      'rebuild_motion/stock_peep_neighbor.cpp','rebuild_result/reaction_scorer.cpp',
                      'rebuild_result/peep_stock_neighbor.cpp','rebuild_result/peep_stock_object_jobs.cpp',
                      'rebuild_result/peep_glue_reaction.cpp','rebuild_result/peep_fartbag_reaction.cpp',
                      'rebuild_peep_antenna/peep_antenna.cpp','rebuild_peep/microwave_reaction.cpp',
                      'rebuild_peep/microwave_runtime.cpp','rebuild_peep/microwave_queue.cpp',
                      'rebuild_result/world_result.cpp','rebuild_app/UserData.cpp','rebuild_start/classic_woody_intro.cpp',
                      'rebuild_loader/classic_container.cpp','rebuild_host/mail_stock_host.cpp','rebuild_host/route_stock_host.cpp','rebuild_motion/classic_stock_mover.cpp',
                      'rebuild_mail/mail_profile.cpp','rebuild_mail/mail_runtime.cpp','rebuild_mail/mail_behaviors.cpp',
                      'rebuild_host/sofa_stock_host.cpp','rebuild_sofa/sofa_profile.cpp',
                      'rebuild_sofa/sofa_neighbor_plan.cpp','rebuild_sofa/sofa_neighbor_runtime.cpp','rebuild_result/showcase_campaign.cpp',
                      'rebuild_pie/pie_neighbor_script.cpp','rebuild_pie/pie_stock.cpp','rebuild_host/pie_kitchen_prelude.cpp','rebuild_motion/woody_hide.cpp']
            subprocess.run([*cxx,*flags,*[str(ROOT / f) for f in linked],'-lz','-o',str(exe)],
                           check=True,cwd=work)
            subprocess.run([sys.executable,str(ROOT/'rebuild_host/test_actor_lab_fixture.py'),str(exe)],
                           check=True,cwd=work)
            print('PASS integration: shared run owner, paced walk and gated Peep phase requests',flush=True)

            for name, sources, arguments in [
                ('static_speeds',['rebuild_assetmap/asset_map.cpp','rebuild_core/room_routing.cpp',
                 'rebuild_motion/actor_motion.cpp','rebuild_motion/test_speed_assets.cpp'],[]),
                ('peep_walk',['rebuild_assetmap/asset_map.cpp','rebuild_core/room_routing.cpp',
                 'rebuild_motion/actor_motion.cpp','rebuild_loader/level_config.cpp',
                 'rebuild_motion/test_peep_walk.cpp'],[str(ROOT/'rebuild_motion/fixtures/guide_peep')]),
                ('scene_bind',['rebuild_assetmap/asset_map.cpp','rebuild_bnd/bnd.cpp','rebuild_tga/tga.cpp',
                 'rebuild_host/scene_assets.cpp','rebuild_host/scene_bindings.cpp','rebuild_video/video_pixels.cpp',
                 'rebuild_scene_render/scene_render.cpp','rebuild_host/test_scene_bindings.cpp'],[]),
                ('alpha_80386',['rebuild_video/video_pixels.cpp','rebuild_video/test_alpha_native.cpp'],[]),
                ('diagnostic_viewport',['rebuild_host/test_diagnostic_viewport.cpp'],[]),
            ]:
                exe = work / (name + '.exe' if os.name == 'nt' else name)
                libs = ['-lz'] if name == 'scene_bind' else []
                subprocess.run([*cxx,*flags,*[str(ROOT/f) for f in sources],*libs,'-o',str(exe)],check=True,cwd=work)
                command=[str(exe),*arguments]
                if name=='scene_bind':
                    command=[sys.executable,str(ROOT/'rebuild_host/test_asset_fixture.py'),str(exe)]
                subprocess.run(command,check=True,cwd=work)
                print(f'PASS local verified bridge: {name}',flush=True)



    except (OSError,subprocess.CalledProcessError) as err:
        print(f'FAILED: {err}',file=sys.stderr)
        return 1
    print('NOT READY: no end-to-end Windows build or original-game equivalence run.')
    return 2 if args.release else 0
if __name__ == '__main__':
    sys.exit(main())
