#!/usr/bin/env python3
"""Cold-build selected complete COFF or LTCG owners and compare every bound byte."""
from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
import subprocess
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[1]

def module(name, filename):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'scripts' / filename)
    result = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(result)
    return result

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--unit', action='append', default=[])
p.add_argument('--all', action='store_true')
a = p.parse_args()
manifest = tomllib.loads((ROOT / 'config/match-units.toml').read_text())
units = manifest['units']
if bool(a.unit) == a.all:
    p.error('select --unit NAME (repeatable), or --all')
selected = list(units) if a.all else list(dict.fromkeys(a.unit))
if set(selected) - units.keys():
    p.error('unknown unit')
sys.path.insert(0, str(ROOT / 'scripts'))
coff = module('coff', 'compare-coff-function.py')
coff.verified_target()
target = tomllib.loads((ROOT / 'config/target.toml').read_text())['target']
if manifest['target_sha256'] != target['sha256']:
    raise ValueError('unit manifest target mismatch')
out = ROOT / '.analysis/exact'
out.mkdir(parents=True, exist_ok=True)
recipes = set()
results = []
for name in selected:
    u = units[name]
    if u['artifact_kind'] == 'linked-pe':
        import linked_receipt
        from ltcg_link import cold_link, tool_environment
        context = linked_receipt.contract(u)
        recipe = json.dumps(context, sort_keys=True)
        if recipe not in recipes:
            directory = ROOT / context['output_dir']
            directory.mkdir(parents=True, exist_ok=True)
            path = directory / 'linked.receipt.json'
            path.unlink(missing_ok=True)
            before = linked_receipt.provenance(u)
            linker, environment = tool_environment()
            cold_link(ROOT / context['source'], directory, context['entry'], linker, environment,
                      profile=context['profile'],
                      support_sources=[ROOT / s for s in context['support_sources']],
                      normal_support_sources=[ROOT / s for s in context['normal_support_sources']],
                      support_profiles=context['support_profiles'])
            observed = linked_receipt.receipt(u)
            if {k: v for k, v in observed.items() if k != 'artifacts_sha256'} != before:
                raise ValueError('linked inputs changed during compilation')
            path.write_text(json.dumps(observed, indent=2) + '\n')
            recipes.add(recipe)
        result = module('linked_oracle', 'compare-linked-function.py').compare_unit(name)
        result['compared_size'] = result['size']
        result['matched_compared_bytes'] = result['size'] - result['difference_count']
        count = len(result['replayed_fields'])
        paths = ['scripts/compare-linked-function.py', 'scripts/linked_image.py',
                 str((ROOT / context['output_dir'] / 'linked.receipt.json').relative_to(ROOT))]
    elif u['artifact_kind'] == 'coff':
        recipe = (u['source'], u['object'], tuple(u['profile']))
        if recipe not in recipes:
            obj = ROOT / u['object']
            obj.parent.mkdir(parents=True, exist_ok=True)
            obj.unlink(missing_ok=True)
            with (out / (obj.stem + '.compile.log')).open('w') as log:
                done = subprocess.run([str(ROOT / 'scripts/compile-probe.sh'), u['source'],
                                       u['object'], *u['profile']], cwd=ROOT,
                                      stdout=log, stderr=subprocess.STDOUT, timeout=180)
            if done.returncode:
                raise SystemExit(f'compile failed: {name}; see {log.name}')
            recipes.add(recipe)
        result = coff.compare_unit(name)
        count = len(result['relocations'])
        paths = [u['source'], *u.get('inputs', []), u['object'],
                 'scripts/compile-probe.sh', 'scripts/run-headless-wine.sh',
                 'scripts/compare-coff-function.py']
    else:
        raise ValueError('unsupported artifact kind: ' + u['artifact_kind'])
    paths += ['config/target.toml', 'config/tools.lock.toml', 'config/match-units.toml']
    result['sha256'] = {f: hashlib.sha256((ROOT / f).read_bytes()).hexdigest() for f in paths}
    (out / (name + '.json')).write_text(json.dumps(result, indent=2) + '\n')
    results.append(result)
    print(f'{name}: {result["result"]} {result["matched_compared_bytes"]}/'
          f'{result["compared_size"]} bytes, {count} resolved fields', flush=True)
raise SystemExit(0 if all(r['result'] == 'exact' for r in results) else 1)
