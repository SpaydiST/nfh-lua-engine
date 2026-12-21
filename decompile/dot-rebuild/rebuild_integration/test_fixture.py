import sys
import subprocess
import tempfile
from pathlib import Path
from zipfile import ZipFile, ZIP_DEFLATED

with tempfile.TemporaryDirectory() as working:
    bnd=Path(working)/'test.bnd'
    with ZipFile(bnd,'w',compression=ZIP_DEFLATED) as out:
        out.writestr('example/level.xml','''<level name="example" size="100/100" angrytime="280">
<room name="a" offset="0/0" path1="1/2" path2="3/4">
<neighbor name="b" doorin="a/b" doorout="b/a" costs="17" />
</room><room name="b" offset="0/0" path1="3/4" path2="5/6" /></level>''')
        out.writestr('example/tricks.xml','<tricks><trick name="test" quota1="15" /></tricks>')
    subprocess.run([str(Path(sys.argv[1]).resolve()),str(bnd)],check=True)
