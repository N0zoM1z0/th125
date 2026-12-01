#!/usr/bin/env python3
"""Cold-compile selected complete COFF owners and compare every relocated byte."""
from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import subprocess
import sys
import tomllib
ROOT = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--unit', action='append', default=[])
p.add_argument('--all', action='store_true')
a = p.parse_args()
units = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']
if bool(a.unit) == a.all: p.error('select --unit NAME (repeatable), or --all')
selected = list(units) if a.all else list(dict.fromkeys(a.unit))
if set(selected) - units.keys(): p.error('unknown unit')
sys.path.insert(0, str(ROOT / 'scripts'))
spec = importlib.util.spec_from_file_location('coff', ROOT / 'scripts/compare-coff-function.py')
coff = importlib.util.module_from_spec(spec); spec.loader.exec_module(coff)
coff.verified_target()
out = ROOT / '.analysis/exact'; out.mkdir(parents=True, exist_ok=True)
recipes = set(); results = []
for name in selected:
    u = units[name]; recipe = (u['source'], u['object'], tuple(u['profile']))
    if recipe not in recipes:
        obj = ROOT / u['object']; obj.parent.mkdir(parents=True, exist_ok=True)
        obj.unlink(missing_ok=True)
        with (out / (obj.stem + '.compile.log')).open('w') as log:
            result = subprocess.run([str(ROOT / 'scripts/compile-probe.sh'), u['source'], u['object'], *u['profile']], cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, timeout=180)
        if result.returncode: raise SystemExit(f'compile failed: {name}; see {log.name}')
        recipes.add(recipe)
    result = coff.compare_unit(name)
    paths = [u['source'], *u.get('inputs', []), u['object'], 'config/target.toml', 'config/tools.lock.toml', 'config/match-units.toml', 'scripts/compile-probe.sh', 'scripts/run-headless-wine.sh', 'scripts/compare-coff-function.py']
    result['sha256'] = {f: hashlib.sha256((ROOT / f).read_bytes()).hexdigest() for f in paths}
    (out / (name + '.json')).write_text(json.dumps(result, indent=2) + '\n')
    results.append(result)
    print(f'{name}: {result["result"]} {result["matched_compared_bytes"]}/{result["compared_size"]} bytes, {len(result["relocations"])} resolved relocations', flush=True)
raise SystemExit(0 if all(r['result'] == 'exact' for r in results) else 1)
