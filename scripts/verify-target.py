#!/usr/bin/env python3
"""Verify the private TH125 executable against its pinned identity."""
from pathlib import Path
import hashlib
import sys
import tomllib
ROOT = Path(__file__).resolve().parents[1]
def verify(path=None):
    target = tomllib.loads((ROOT / 'config/target.toml').read_text())['target']
    path = Path(path) if path else ROOT / 'resources' / target['filename']
    data = path.read_bytes()
    if len(data) != target['size'] or hashlib.sha256(data).hexdigest() != target['sha256']:
        raise ValueError('TH125 target identity mismatch: ' + str(path))
    return target
if __name__ == '__main__':
    print(verify(sys.argv[1] if len(sys.argv) > 1 else None)['sha256'] + ' TH125 target OK')
