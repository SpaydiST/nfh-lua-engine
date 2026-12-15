import subprocess
import sys
import tempfile
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

with tempfile.TemporaryDirectory() as working:
    root=Path(working)
    template='<level name="{}" state="{}" reachable="1" minquota="50" time="3600"/>'
    levels=''.join(template.format(*defn) for defn in [('ready','playable'),('locked','locked'),('broken','playable')])
    manifest=f'<?xml version="1.0"?><leveldata><set name="first" state="playable" nextset="second">{levels}</set><set name="second" state="locked">{template.format("set_locked","playable")}</set></leveldata>'
    xml='''<level name="example" size="128/96" angrytime="280">
<room name="left" offset="0/0" path1="0/0" path2="1/2" />
<room name="right" offset="80/0" path1="3/4" path2="5/6">
<actor name="woody" layer="1" position="30/40" />
</room></level>'''
    with ZipFile(root/'gamedata.bnd','w',compression=ZIP_DEFLATED) as out:
        out.writestr('leveldata.xml',manifest.encode('utf-16'))
        out.writestr('ready/level.xml',xml)
        out.writestr('ready/tricks.xml','<tricks><trick name="test" quota1="15" /></tricks>')
        out.writestr('broken/level.xml','<not_a_level/>')
        out.writestr('broken/tricks.xml','<tricks/>')
    subprocess.run([str(Path(sys.argv[1]).resolve()),str(root)],check=True)
