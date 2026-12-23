#!/usr/bin/env python3
"""Read-only rehearsal against the exact private Showcase gamedata.bnd."""
import argparse
import hashlib
from pathlib import Path
import shlex
import os
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parent
EXPECTED="075593e0f2206c48131b85958eac77475f15132c538926fbbf82600272cabf42"
HOST=[
    'rebuild_bnd/bnd.cpp','rebuild_loader/level_config.cpp','rebuild_core/room_routing.cpp',
    'rebuild_motion/actor_motion.cpp','rebuild_motion/interaction_reach.cpp','rebuild_assetmap/asset_map.cpp',
    'rebuild_integration/campaign_catalog.cpp','rebuild_integration/level_resources.cpp',
    'rebuild_host/host_session.cpp','rebuild_host/actor_lab.cpp',
]
RUN=HOST+['rebuild_episodes/episode_states.cpp','rebuild_peep/peep_adapter.cpp','rebuild_peep/container_flow.cpp',
          'rebuild_host/scene_bindings.cpp','rebuild_host/run_session.cpp','rebuild_host/peep_stock_host.cpp',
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
CASES=[
    ('metadata',['rebuild_bnd/bnd.cpp','rebuild_assetmap/asset_map.cpp','rebuild_assetmap/test_asset_archive.cpp'],False),
    ('geometry',['rebuild_bnd/bnd.cpp','rebuild_loader/level_config.cpp','rebuild_assetmap/asset_map.cpp',
                 'rebuild_motion/interaction_reach.cpp','rebuild_motion/test_interaction_reach.cpp'],False),
    ('episode resources',HOST+['rebuild_host/test_real_archive.cpp'],True),
    ('verified recipe requests',RUN+['rebuild_host/test_real_peep_bridge.cpp'],True),
    ('terminal-enabled Peep win and rebuilt profile reload',RUN+['rebuild_host/test_real_peep_win.cpp'],True),
    ('paired door scheduling',['rebuild_bnd/bnd.cpp','rebuild_assetmap/asset_map.cpp',
                              'rebuild_host/test_real_door_pair.cpp'],False),
    ('visual resource chains',['rebuild_bnd/bnd.cpp','rebuild_assetmap/asset_map.cpp','rebuild_video/video_pixels.cpp',
          'rebuild_tga/tga.cpp','rebuild_scene_render/scene_render.cpp','rebuild_scene_render/frame_binding.cpp',
          'rebuild_scene_render/test_real_peep_visual.cpp'],False),
    ('real stage playback handoff without media payloads',RUN+[
          'rebuild_host/host_media.cpp','rebuild_host/scene_assets.cpp','rebuild_host/test_real_host_media.cpp','rebuild_video/video_pixels.cpp',
          'rebuild_tga/tga.cpp','rebuild_audio/pcm_wave.cpp','rebuild_audio/event_audio.cpp','rebuild_audio/background_music.cpp','rebuild_scene_render/scene_render.cpp',
          'rebuild_scene_render/frame_binding.cpp','rebuild_scene_render/scene_media.cpp',
          'rebuild_scene_render/animation_clock.cpp','rebuild_scene_render/world_draw.cpp',
          'rebuild_scene_render/media_playback.cpp'],True),
    ('scripted reaction and save',['rebuild_bnd/bnd.cpp','rebuild_loader/level_config.cpp',
          'rebuild_app/UserData.cpp','rebuild_integration/campaign_catalog.cpp','rebuild_result/world_result.cpp',
          'rebuild_result/reaction_scorer.cpp','rebuild_result/world_result_real_campaign_test.cpp'],False),
    ('terminal-enabled Mail win and rebuilt profile reload',RUN+['rebuild_host/test_real_mail_behaviors.cpp'],True),
]
CASES.append(('terminal-enabled Sofa win and rebuilt profile reload',
              [p.replace('test_real_host_media.cpp','test_real_sofa_session.cpp') for p in CASES[7][1]],True))
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('archive',type=Path)
    a=p.parse_args()
    archive=a.archive.resolve()
    if archive.stat().st_size != 240753 or hashlib.sha256(archive.read_bytes()).hexdigest()!=EXPECTED:
        raise SystemExit('Not the expected private Showcase game-data fixture')
    if archive.name!='gamedata.bnd':
        raise SystemExit('Use the original basename gamedata.bnd for run host tests')
    cxx=shlex.split(os.environ.get('CXX','g++'))
    flags=['-std=c++17','-Wall','-Wextra','-Wpedantic','-Werror','-fsanitize=undefined']
    with tempfile.TemporaryDirectory(prefix='nfh-real-qa-') as name:
        for i,(label,sources,parent) in enumerate(CASES):
            exe=Path(name)/f'probe{i}'
            subprocess.run([*cxx,*flags,*[str(ROOT/p) for p in sources],'-lz','-o',str(exe)],check=True)
            subprocess.run([str(exe),str(archive.parent if parent else archive)],check=True,cwd=name)
            print('PASS verified Showcase bridge:',label,flush=True)
    print('Not a playable-game or native Windows verdict.')
if __name__=='__main__':main()
