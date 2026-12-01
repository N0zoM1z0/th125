#!/usr/bin/env python3
"""Report reviewed exact owners without inventing an authored-code denominator."""
from pathlib import Path
import csv
ROOT = Path(__file__).resolve().parents[1]
functions = list(csv.DictReader((ROOT / 'config/functions.csv').open()))
matches = list(csv.DictReader((ROOT / 'config/matches.csv').open()))
exact = [r for r in matches if r['status'] == 'exact']
text = f'''# TH125 reconstruction progress

- Function inventory rows: {len(functions):,} (includes provisional and runtime/library entries).
- Reviewed exact source owners: {len(exact)}.
- Complete compared owner bytes: {sum(int(r['size']) for r in exact):,}.
- Authored-code denominator and whole-product closure: not established.

| Unit | Target | Bytes |
| --- | --- | ---: |
'''
for r in exact: text += f'| {r["unit"]} | `{r["address"]}` | {r["size"]} |\n'
(ROOT / 'docs/PROGRESS.md').write_text(text)
print(text)
