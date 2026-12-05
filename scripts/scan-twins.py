#!/usr/bin/env python3
"""Cross-game twin leads: TH125 owners whose code equals an exact reference owner.

Read-only. For each exact owner in a sibling VC9/VC10 project, compare its
complete extent with every TH125 inventory start of the same size after
masking address-valued fields (call/jmp rel32 out of the owner, and disp/imm
values inside either image). Class A means identical masked bytes; class B
means an identical mnemonic/operand-kind sequence. The reference's own
linkage offsets are then read from the TH125 bytes to draft TH125 targets.

These are leads for source recovery only. A TH125 owner is accepted only by
its own cold, complete, all-fields-resolved comparison.
"""
from __future__ import annotations
import argparse
import csv
import hashlib
import json
from pathlib import Path
import tomllib

import capstone
from capstone import x86
import pefile

ROOT = Path(__file__).resolve().parents[1]
SIBLINGS = ROOT.parent.parent
REFERENCES = {
    'th12': SIBLINGS / 'th12-reconsctruction/th12',
    'th11': SIBLINGS / 'th11-reconstruction/th11',
    'th128': SIBLINGS / 'th128-reconstruction/th128',
}
WIDTH = {'DIR32': 4, 'REL32': 4, 'REL16': 2, 'REL8': 1}


def image(project: Path):
    spec = tomllib.loads((project / 'config/target.toml').read_text())['target']
    data = (project / 'resources' / spec['filename']).read_bytes()
    if len(data) != spec['size'] or hashlib.sha256(data).hexdigest() != spec['sha256']:
        raise SystemExit('target identity mismatch: ' + str(project))
    pe = pefile.PE(data=data)
    return pe, pe.OPTIONAL_HEADER.ImageBase, pe.OPTIONAL_HEADER.SizeOfImage


def signature(pe, base, extent, address, size):
    """Return (masked bytes, shape sequence) of one complete extent."""
    code = pe.get_data(address - base, size)
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    masked, shape, decoded = bytearray(), [], 0
    for ins in decoder.disasm(code, address):
        raw = bytearray(ins.bytes)
        hide = set()
        if ins.disp_size == 4 and base <= (ins.disp & 0xffffffff) < base + extent:
            hide.update(range(ins.disp_offset, ins.disp_offset + 4))
        if ins.imm_size == 4:
            for op in ins.operands:
                if op.type == x86.X86_OP_IMM:
                    value = op.imm & 0xffffffff
                    relative = raw[0] in (0xE8, 0xE9) or (raw[0] == 0x0F and 0x80 <= raw[1] <= 0x8F)
                    if relative and not address <= value < address + size:
                        hide.update(range(ins.imm_offset, ins.imm_offset + 4))
                    elif not relative and base <= value < base + extent:
                        hide.update(range(ins.imm_offset, ins.imm_offset + 4))
        for i in hide:
            raw[i] = 0
        masked += raw
        shape.append(ins.mnemonic + ':' + ''.join('rim'[op.type - 1] if op.type in (1, 2, 3) else '?'
                                                  for op in ins.operands))
        decoded += ins.size
    if decoded != size:
        return None
    return bytes(masked), '|'.join(shape)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--reference', action='append', choices=sorted(REFERENCES),
                        help='reference project(s); default: all available')
    parser.add_argument('--min-size', type=int, default=16)
    parser.add_argument('--output', type=Path, default=ROOT / '.analysis/twin-leads.json')
    args = parser.parse_args()

    pe, base, extent = image(ROOT)
    rows = list(csv.DictReader((ROOT / 'config/functions.csv').open()))
    exact = {int(r['address'], 0) for r in csv.DictReader((ROOT / 'config/matches.csv').open())}
    by_size: dict[int, list[dict]] = {}
    for row in rows:
        by_size.setdefault(int(row['size']), []).append(row)
    cache: dict[int, tuple | None] = {}

    leads = []
    for name in args.reference or sorted(REFERENCES):
        project = REFERENCES[name]
        if not (project / 'config/match-units.toml').exists():
            continue
        rpe, rbase, rextent = image(project)
        accepted = {int(r['address'], 0) for r in csv.DictReader((project / 'config/matches.csv').open())
                    if r.get('status') in ('exact', 'matching')}
        origins = {}
        for fn in ('function-origins.csv', 'origins.csv'):
            if (project / 'config' / fn).exists():
                origins.update({int(r['address'], 0): r['origin'] for r in csv.DictReader((project / 'config' / fn).open())})
        units = tomllib.loads((project / 'config/match-units.toml').read_text())['units']
        for unit_name, unit in units.items():
            address, size = unit.get('target_address'), unit.get('size')
            if address not in accepted or not size or size < args.min_size or 'compare_size' in unit:
                continue
            reference = signature(rpe, rbase, rextent, address, size)
            if reference is None:
                continue
            for row in by_size.get(size, []):
                start = int(row['address'], 0)
                if start not in cache:
                    cache[start] = signature(pe, base, extent, start, size)
                mine = cache[start]
                if mine is None:
                    continue
                kind = 'A' if mine[0] == reference[0] else 'B' if mine[1] == reference[1] else None
                if not kind:
                    continue
                drafted = []
                for field in unit.get('linkages', unit.get('relocations', [])):
                    offset, ftype = int(field['offset']), field['type']
                    raw = pe.get_data(start - base + offset, WIDTH[ftype])
                    value = int.from_bytes(raw, 'little', signed=ftype != 'DIR32')
                    if ftype != 'DIR32':
                        value += start + offset + WIDTH[ftype]
                    drafted.append(dict(offset=offset, type=ftype, reference_symbol=field.get('symbol'),
                                        reference_addend=field.get('addend', 0),
                                        th125_value=f'0x{value & 0xffffffff:08X}'))
                leads.append(dict(
                    target_address=f'0x{start:08X}', size=size, kind=kind, reference=name,
                    reference_unit=unit_name, reference_address=f'0x{address:08X}',
                    reference_origin=origins.get(address, ''), reference_source=unit.get('source'),
                    reference_kind=unit.get('artifact_kind'),
                    reference_support=len(unit.get('support_sources', [])),
                    th125_exact=start in exact, th125_name=row.get('proposed_name') or row['current_name'],
                    th125_status=row['status'], th125_source=row['source_file'], fields=drafted))
    leads.sort(key=lambda r: (r['th125_exact'], r['kind'], -r['size'], r['target_address'], r['reference']))
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(leads, indent=1) + '\n')
    open_leads = {r['target_address']: r for r in leads if not r['th125_exact']}
    print(f'{len(leads)} twin leads at {len({r["target_address"] for r in leads})} TH125 starts; '
          f'{len(open_leads)} starts not yet exact ({sum(r["size"] for r in open_leads.values())} bytes)')
    for r in list(open_leads.values())[:40]:
        print(f'{r["target_address"]} {r["size"]:5} {r["kind"]} {r["reference"]:5} {r["reference_unit"]:42} '
              f'th125={r["th125_status"]} {r["th125_source"]}')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
