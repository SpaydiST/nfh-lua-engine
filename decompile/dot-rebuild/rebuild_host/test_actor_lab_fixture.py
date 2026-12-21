import subprocess
import sys
import tempfile
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

with tempfile.TemporaryDirectory() as working:
    root=Path(working)
    game=root/'gamedata.bnd'
    with ZipFile(game,'w',compression=ZIP_DEFLATED) as out:
        out.writestr('leveldata.xml','<leveldata><set name="first" state="playable"><level name="ready" state="playable" reachable="1" minquota="50" time="3600"/><level name="level_peep" state="playable" reachable="1" minquota="50" time="3600"/></set></leveldata>'.encode('utf-16'))
        out.writestr('ready/level.xml','<level name="sample" size="128/96" angrytime="280"><room name="left" offset="0/0" path1="0/0" path2="1/2"/><room name="right" offset="80/0" path1="3/12" path2="30/12"><actor name="woody" layer="1" position="5/12" animation="ms1"/><actor name="neighbor" layer="1" position="7/12" animation="ms3"/></room></level>')
        out.writestr('ready/tricks.xml','<tricks><trick name="test" quota1="15"/></tricks>')
        out.writestr('level_peep/level.xml','<level name="peep" size="128/96" angrytime="280"><room name="kit" offset="0/0" path1="0/12" path2="30/12"><object name="kit/binoculars" layer="2"/></room></level>')
        out.writestr('level_peep/tricks.xml','<tricks><trick name="test" quota1="15"/></tricks>')
        out.writestr('generic/objects.xml','<objects><actor name="woody" gfx="woody">'+''.join(f'<speed name="mg{i}" speed="3" start="0" noise="0"/>' for i in range(4))+'</actor><actor name="neighbor"><speed name="mg1" speed="3" /></actor></objects>')
        out.writestr('conflict/objects.xml','<actor name="woody" gfx="second"/>')
    subprocess.run([str(Path(sys.argv[1]).resolve()),str(root)],check=True)
