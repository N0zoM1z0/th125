#!/usr/bin/env python3
"""Import only pinned Japanese game inputs from the supplied RAR."""
from pathlib import Path
import argparse
import hashlib
import shutil
import subprocess
import tempfile
import tomllib
ROOT = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('archive', nargs='?', type=Path)
p.add_argument('--check', action='store_true')
a = p.parse_args()
if not a.check and a.archive is None: p.error('supply RAR path or --check')
files = tomllib.loads((ROOT / 'config/game-files.toml').read_text())['files']
def check(path, row):
    if path.stat().st_size != row['size'] or hashlib.sha256(path.read_bytes()).hexdigest() != row['sha256']:
        raise ValueError('game input identity mismatch: ' + str(path))
if a.check:
    for row in files: check(ROOT / 'resources' / row['filename'], row)
else:
    (ROOT / '.analysis').mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=ROOT / '.analysis', prefix='import-') as tmp:
        subprocess.run(['unrar', 'e', '-idq', '-o-', str(a.archive.resolve()), *['*/' + r['filename'] for r in files], tmp + '/'], check=True)
        for row in files: check(Path(tmp) / row['filename'], row)
        (ROOT / 'resources').mkdir(exist_ok=True)
        for row in files:
            dest = ROOT / 'resources' / row['filename']
            if dest.exists(): check(dest, row)
            else: shutil.copyfile(Path(tmp) / row['filename'], dest)
            dest.chmod(0o444)
print('TH125 Japanese EXE, data archive and BGM identities OK')
