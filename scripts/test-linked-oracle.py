#!/usr/bin/env python3
"""Exercise the transplanted linked Oracle with real artifacts and bad contracts."""
from pathlib import Path
import argparse
import copy
import importlib.util
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
from linked_image import PEImage, linked_functions
from linked_receipt import verify_receipt

spec = importlib.util.spec_from_file_location('linked_oracle', ROOT / 'scripts/compare-linked-function.py')
oracle = importlib.util.module_from_spec(spec)
spec.loader.exec_module(oracle)

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--unit', action='append', required=True)
a = p.parse_args()
units = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']
target = PEImage(ROOT / 'resources/th125.exe')

def rejects(label, callback):
    try:
        callback()
    except ValueError:
        return 1
    raise AssertionError(label + ' was accepted')

for name in a.unit:
    u = units[name]
    assert oracle.compare_unit(name)['result'] == 'exact'
    d = ROOT / u['output_dir']
    image = PEImage(d / 'source.exe')
    def replay(unit):
        return oracle.replay(unit, image, d / 'source.map', d / 'source.pdb', target)
    count = 1
    bad = copy.deepcopy(u)
    bad['size'] -= 1
    count += rejects('truncated owner', lambda: replay(bad))
    if u['linkages']:
        bad = copy.deepcopy(u)
        bad['linkages'].pop()
        count += rejects('omitted address field', lambda: replay(bad))
        bad = copy.deepcopy(u)
        bad['linkages'].append(copy.deepcopy(bad['linkages'][0]))
        count += rejects('overlapping address fields', lambda: replay(bad))
    if any(not f.get('local') for f in u['linkages']):
        bad = copy.deepcopy(u)
        external = next(f for f in bad['linkages'] if not f.get('local'))
        external['symbol'] = '?UnboundSourceSymbol@@YAXXZ'
        count += rejects('unbound real symbol', lambda: replay(bad))
        bad = copy.deepcopy(u)
        external = next(f for f in bad['linkages'] if not f.get('local'))
        external['target'] += 4
        assert replay(bad)['result'] == 'mismatch'
        count += 1
    bad = copy.deepcopy(u)
    bad['profile'].append('/DSTALE_CONTEXT_TEST')
    count += rejects('stale producer context', lambda: verify_receipt(bad))
    if u.get('support_sources'):
        support = next(f for f in linked_functions(d / 'source.exe', d / 'source.map', d / 'source.pdb')['functions']
                       if str(f['map_object']).lower() != 'source.ltcg.obj')
        count += rejects('support TU claimed as primary',
                         lambda: oracle.owner(image, d / 'source.map', d / 'source.pdb',
                                              support['symbol'], support['size']))
    if any(f.get('local') for f in u['linkages']):
        bad = copy.deepcopy(u)
        next(f for f in bad['linkages'] if f.get('local'))['target'] += 1
        count += rejects('moved local switch destination', lambda: replay(bad))
    print(f'{name}: {count} positive/negative linked checks passed')
