#!/usr/bin/env python3
"""Select installed immutable tools; create no shared or other-game mutable state."""
from pathlib import Path
import argparse
import subprocess
import sys
ROOT = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--reference', type=Path, default=ROOT.parent.parent / 'th12-reconsctruction/th12')
a = p.parse_args()
(ROOT / '.tools').mkdir(exist_ok=True)
for name in ['ghidra', 'jdk', 'msvc900', 'capstone', 'winbind']:
    src = (a.reference / '.tools' / name).resolve(strict=True)
    dst = ROOT / '.tools' / name
    if dst.is_symlink() or dst.exists():
        if dst.resolve() != src: raise ValueError('different existing tool: ' + str(dst))
    else: dst.symlink_to(src, target_is_directory=True)
subprocess.run([sys.executable, str(ROOT / 'scripts/verify-toolchain.py')], check=True)
