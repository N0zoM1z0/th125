#!/usr/bin/env python3
"""Opt-in read-only C2 allocator trace of one fresh linked producer context."""
import argparse
import json
import os
from pathlib import Path
import signal
import socket
import subprocess
import tempfile
import tomllib

from linked_image import PEImage, linked_functions, linked_code_fields, map_publics
from linked_receipt import contract, verify_receipt
from ltcg_link import ROOT, link_command, sha256, tool_environment


# A changed tool lock alone cannot authorize these compiler-internal offsets.
C2_HASH = '215c21b66b7769e65fff3ca6a9af498c5a896695abdf69e2412f3c2cacd73c5b'



def validate_debugger_range(unit, symbol, ordinary_path, ordinary_map, address, size,
                            traced_path, traced_map):
    """Compare diagnostic bytes to the fresh ordinary owner, not the game.

    Without /debug the linker can move data sections. Only an existing
    canonical manifest can authorize rebinding moved fields. Nonexact
    support functions still require identical raw bytes.
    """
    ordinary, traced = PEImage(ordinary_path), PEImage(traced_path)
    op, tp = map_publics(ordinary_map), map_publics(traced_map)
    original_public, = [f for f in op if f['symbol'] == symbol]
    traced_public, = [f for f in tp if f['symbol'] == symbol]
    if original_public['address'] != address or traced_public['address'] != address:
        raise RuntimeError('debugger link changed selected owner entry')
    original = ordinary.read_address(address, size)
    candidate = bytearray(traced.read_address(address, size))
    if candidate == original:
        return 0
    if symbol != unit['symbol'] or size != unit['size']:
        raise RuntimeError('nonmanifest support range changed; trace is not validated')
    left = linked_code_fields(ordinary, op, address, size)
    right = linked_code_fields(traced, tp, address, size)
    if not left['normalization_complete'] or not right['normalization_complete']:
        raise RuntimeError('incomplete diagnostic field decoding')
    def key(f):
        return f['offset'], f['type'], f.get('width', 4)
    expected = {key(f): f for f in unit['linkages']}
    before = {key(f): f for f in left['fields']}
    after = {key(f): f for f in right['fields']}
    if before.keys() != expected.keys() or after.keys() != expected.keys():
        raise RuntimeError('debugger link changed exhaustive field coordinates')
    rebound = 0
    for k, binding in expected.items():
        a, b = before[k], after[k]
        offset, kind, width = k
        if a['instruction_end'] != b['instruction_end']:
            raise RuntimeError('debugger link changed field instruction boundary')
        if binding.get('local') or binding.get('eh_static'):
            # The diagnostic has no PDB ownership proof for moved static
            # handlers. Keep such fields byte-identical rather than guessing.
            if candidate[offset:offset+width] != original[offset:offset+width]:
                raise RuntimeError('local or EH field changed in debugger link')
            continue
        addend = binding.get('addend', 0)
        name = binding['symbol']
        for publics, field in ((op, a), (tp, b)):
            matches = [p for p in publics if p['symbol'] == name]
            if len(matches) != 1 or matches[0]['address'] + addend != field['candidate_target']:
                raise RuntimeError('diagnostic field does not bind exact source symbol: ' + name)
        value = a['candidate_target']
        if kind != 'DIR32':
            value -= address + a['instruction_end']
        restored = value.to_bytes(width, 'little', signed=kind != 'DIR32')
        if restored != original[offset:offset+width]:
            raise RuntimeError('ordinary field encoding does not agree with its symbol')
        if candidate[offset:offset+width] != restored:
            candidate[offset:offset+width] = restored
            rebound += 1
    if candidate != original:
        raise RuntimeError('debugger link changed non-address code bytes; trace is not validated')
    return rebound

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--unit', required=True, help='fresh cold-linked unit')
    parser.add_argument('--symbol', help='exact decorated public function in that context')
    args = parser.parse_args()
    unit = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units'][args.unit]
    verify_receipt(unit)
    context = contract(unit)
    symbol = args.symbol or unit['symbol']
    directory = ROOT / context['output_dir']
    owner, = [f for f in linked_functions(directory / 'source.exe', directory / 'source.map',
                                         directory / 'source.pdb')['functions'] if f['symbol'] == symbol]
    address, size = int(owner['address'], 0), owner['size']
    linker, env = tool_environment()
    if sha256(linker.with_name('c2.dll')) != C2_HASH:
        raise ValueError('allocator trace requires the observed VC9 RTM C2 binary')
    objects = [directory / 'source.ltcg.obj']
    for i, source in enumerate(context['support_sources']):
        kind = 'normal' if source in context['normal_support_sources'] else 'ltcg'
        objects.append(directory / f'support-{i:02d}-{Path(source).stem}.{kind}.obj')
    scratch = ROOT / '.analysis'
    scratch.mkdir(exist_ok=True)
    output = Path(tempfile.mkdtemp(prefix='vc9-allocator-', dir=scratch))
    image, map_path = output / 'source.exe', output / 'source.map'
    anchor = directory / 'link-anchors.obj'
    aliases = directory / 'link-aliases.rsp'
    cmd = link_command(linker, env, objects, context['entry'], image, map_path,
                       output / 'unused.pdb', anchor if anchor.exists() else None,
                       aliases if aliases.exists() else None)
    # Avoid debugger/PDB server interaction; the function bytes are checked below.
    cmd = [arg for arg in cmd if arg not in ('/debug', '/debugtype:cv') and not arg.startswith('/pdb:')]
    with socket.socket() as sock:
        sock.bind(('127.0.0.1', 0))
        port = sock.getsockname()[1]
    trace = output / 'allocator.jsonl'
    script = output / 'trace.gdb'
    hook = ROOT / 'scripts/gdb/vc9_allocator.py'
    script.write_text('set pagination off\nset confirm off\nset debuginfod enabled off\n'
                      'set tcp auto-retry on\nset tcp connect-timeout 15\n'
                      f'target remote 127.0.0.1:{port}\ncatch load c2.dll\ncontinue\n'
                      f'python exec(compile(open({str(hook)!r}).read(), {str(hook)!r}, "exec"))\ncontinue\n')
    env.update(TH125_C2_TRACE=str(trace), TH125_C2_SYMBOL=symbol)
    command = [*cmd[:2], 'winedbg', '--gdb', '--no-start', '--port', str(port), *cmd[2:]]
    print('Diagnostic output:', output, flush=True)
    with (output / 'wine.log').open('w') as wine, (output / 'gdb.log').open('w') as gdb_log:
        with subprocess.Popen(command, cwd=ROOT, env=env, stdout=wine, stderr=subprocess.STDOUT,
                              start_new_session=True) as process:
            try:
                subprocess.run(['gdb', '-q', '-nx', '-batch', '-x', str(script)], cwd=ROOT,
                               env=env, stdout=gdb_log, stderr=subprocess.STDOUT, timeout=65, check=True)
                if process.wait(timeout=10):
                    raise RuntimeError('debugger link failed')
            finally:
                if process.poll() is None:
                    os.killpg(process.pid, signal.SIGKILL)
    events = [json.loads(line) for line in trace.read_text().splitlines()]
    end = events[-1]
    if end['event'] != 'end' or not end['visits']:
        raise RuntimeError('selected function was not observed through compiler exit')
    rebound = validate_debugger_range(unit, symbol, directory / 'source.exe',
                                     directory / 'source.map', address, size,
                                     image, map_path)
    verify_receipt(unit)
    print(f'{symbol}: {size} ordinary bytes agree; {rebound} symbol-bound fields moved; '
          f'{end["requests"]} requests, {end["cursor_updates"]} cursor updates; diagnostic only')


if __name__ == '__main__':
    main()
