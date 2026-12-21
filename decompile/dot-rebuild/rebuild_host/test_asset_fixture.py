import subprocess
import sys
import tempfile
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

with tempfile.TemporaryDirectory() as working:
    root=Path(working)
    header=bytearray(18)
    header[2]=2
    header[12]=header[14]=1
    header[16]=24
    header[17]=32
    with ZipFile(root/'gfxdata.bnd','w',compression=ZIP_DEFLATED) as out:
        out.writestr('room/texture.tga',header+bytes([0x80,0x40,0x20]))
        out.writestr('room/broken.tga',header+bytes([0x80]))
        out.writestr('hero/W_start.tga',header+bytes([0x08,0x04,0x02]))
        out.writestr('room/Duplicate.tga',header+bytes([0x08,0x04,0x02]))
        out.writestr('room/DUPLICATE.tga',header+bytes([0x01,0x02,0x03]))
    with ZipFile(root/'gamedata.bnd','w',compression=ZIP_DEFLATED) as out:
        out.writestr('generic/objects.xml','<objects><actor name="woody" gfx="hero"/><actor name="bad" gfx="../bad"/><actor name="ambiguous" gfx="x"/></objects>')
        out.writestr('level_test/objects.xml','<objects><actor name="ambiguous" gfx="y"/></objects>')
        out.writestr('generic/anims.xml','<all_objects><object name="hero"><animation name="idle" type="loop"><frame gfx="room/texture.tga"/><frame/><frame gfx="w_start.tga"/></animation></object><object name="../bad"><animation name="idle" type="loop"><frame gfx="w_start.tga"/></animation></object></all_objects>')
    subprocess.run([str(Path(sys.argv[1]).resolve()),str(root)],check=True)
