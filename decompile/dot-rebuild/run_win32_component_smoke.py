#!/usr/bin/env python3
"""Run only our already-cross-linked component tests, on Windows."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
from verify_rebuild import ROOT, COMPONENTS

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('directory',type=Path)
    parser.add_argument('manifest',type=Path,help='reviewed local hash manifest for our test binaries')
    parser.add_argument('result',type=Path)
    args=parser.parse_args()
    if os.name!='nt':
        print('REFUSED: Windows required',file=sys.stderr)
        return 2
    directory=args.directory.resolve()
    data=json.loads(args.manifest.read_text(encoding='utf-8'))
    available=set(COMPONENTS)|{'integration','campaign'}
    names=sorted(data)
    if not names or not set(names) <= available:
        raise SystemExit('manifest mismatch')
    for name in names:
        if hashlib.sha256((directory/(name+'.exe')).read_bytes()).hexdigest()!=data[name]:
            raise SystemExit(f'wrong binary: {name}')
    results=[]
    with tempfile.TemporaryDirectory(prefix='nfh-win32-smoke-') as cwd:
        for name in names:
            exe=directory/(name+'.exe')
            argv=[str(exe)]
            if name in ('bnd','integration'):
                py=ROOT/('rebuild_bnd/test_fixtures.py' if name=='bnd' else 'rebuild_integration/test_fixture.py')
                argv=[sys.executable,str(py),str(exe)]
            result=subprocess.run(argv,cwd=cwd,timeout=60,capture_output=True,text=True,errors='replace')
            results.append({'component':name,'sha256':data[name],'exit':result.returncode,'stdout':result.stdout,'stderr':result.stderr})
    with args.result.open('x',encoding='utf-8') as out:
        json.dump({'platform':sys.platform,'scope':'component-tests-only','results':results},out,indent=2)
    return int(any(x['exit']!=0 for x in results))
if __name__=='__main__': sys.exit(main())
