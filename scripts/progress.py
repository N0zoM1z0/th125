#!/usr/bin/env python3
"""Generate TH125 Markdown and TH10-style SVG progress from the ledgers."""
from pathlib import Path
import argparse
import csv

ROOT = Path(__file__).resolve().parents[1]


def rows(name):
    with (ROOT / 'config' / name).open(newline='', encoding='utf-8') as stream:
        return list(csv.DictReader(stream))


def render():
    functions = rows('functions.csv')
    exact = [r for r in rows('matches.csv') if r['status'] == 'exact']
    origins = {int(r['address'], 0): r for r in rows('origins.csv')}
    boundaries = {int(r['address'], 0): r for r in rows('function-boundaries.csv')}
    reviewed = sum(
        origins.get(int(r['address'], 0), {}).get('origin') in ('authored', 'library')
        and boundaries.get(int(r['address'], 0), {}).get('state') == 'reviewed'
        for r in functions)
    size = sum(int(r['size']) for r in exact)
    text = f'''# TH125 reconstruction progress

- Function inventory rows: {len(functions):,} (includes provisional and runtime/library entries).
- Reviewed exact source owners: {len(exact)}.
- Complete compared owner bytes: {size:,}.
- Authored-code denominator and whole-product closure: not established.

| Unit | Target | Bytes |
| --- | --- | ---: |
'''
    for r in exact:
        text += f'| {r["unit"]} | `{r["address"]}` | {r["size"]} |\n'
    pct = 100 * reviewed / len(functions) if functions else 0
    svg = f'''<svg xmlns="http://www.w3.org/2000/svg" width="560" height="176" role="img" aria-labelledby="title description">
  <title id="title">TH125 reconstruction progress</title>
  <desc id="description">{len(exact)} exact owners, {size} compared bytes. Full authored-code denominator unknown. Origin and boundary review {pct:.2f}% of provisional candidates.</desc>
  <rect width="560" height="176" rx="8" fill="#1f2335"/>
  <g font-family="sans-serif">
    <text x="24" y="28" fill="#f4f4f5" font-size="16" font-weight="600">TH125 reconstruction progress</text>
    <text x="24" y="52" fill="#f4f4f5" font-size="13" font-weight="600">Authored exact bytes</text>
    <text x="536" y="52" fill="#f4f4f5" text-anchor="end" font-family="monospace" font-size="13">Denominator open</text>
    <rect x="24" y="60" width="512" height="12" rx="6" fill="#3b4058"/>
    <text x="24" y="89" fill="#c8cad2" font-size="12">{len(exact):,} complete exact owners · {size:,} compared bytes · full coverage unknown</text>
    <text x="24" y="116" fill="#f4f4f5" font-size="13" font-weight="600">Origin/boundary reviewed</text>
    <text x="536" y="116" fill="#f4f4f5" text-anchor="end" font-family="monospace" font-size="13">{pct:.2f}%</text>
    <rect x="24" y="124" width="512" height="12" rx="6" fill="#3b4058"/>
    <rect x="24" y="124" width="{512 * pct / 100:.2f}" height="12" rx="6" fill="#9b6de3"/>
    <text x="24" y="153" fill="#c8cad2" font-size="12">{reviewed:,} / {len(functions):,} candidates · provisional inventory</text>
  </g>
</svg>
'''
    return {'docs/PROGRESS.md': text, 'resources/progress.svg': svg}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    for name, content in render().items():
        path = ROOT / name
        if args.check:
            if not path.exists() or path.read_text(encoding='utf-8') != content:
                raise SystemExit(f'stale {name}; run python3 scripts/progress.py')
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding='utf-8')
    print('progress artifacts are current' if args.check else 'wrote docs/PROGRESS.md and resources/progress.svg')


if __name__ == '__main__':
    main()
