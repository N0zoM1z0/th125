#!/usr/bin/env python3
"""Target-pinned local headless Ghidra; separate TH125 project, cache and lock."""
from pathlib import Path
import argparse
import importlib.util
import os
import subprocess
import tomllib
import fcntl
ROOT = Path(__file__).resolve().parents[1]
spec = importlib.util.spec_from_file_location('verify_target', ROOT / 'scripts/verify-target.py')
v = importlib.util.module_from_spec(spec); spec.loader.exec_module(v)
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('mode', choices=['import', 'decompile', 'query'])
p.add_argument('arguments', nargs='*')
a = p.parse_args(); target = v.verify()
pe = tomllib.loads((ROOT / 'config/target.toml').read_text())['pe']
state = ROOT / '.analysis/ghidra'; state.mkdir(parents=True, exist_ok=True)
project = ROOT / 'ghidra-project'; project.mkdir(exist_ok=True)
env = os.environ.copy(); env['JAVA_HOME'] = str((ROOT / '.tools/jdk').resolve())
env['JAVA_TOOL_OPTIONS'] = '-Duser.home=' + str(state) + ' -Djava.io.tmpdir=' + str(state)
cmd = [str(ROOT / '.tools/ghidra/support/analyzeHeadless'), str(project), 'TH125', '-max-cpu', '1', '-scriptPath', str(ROOT / 'scripts/ghidra'), '-log', str(state / 'headless.log'), '-preScript', 'VerifyTarget.java', target['sha256'], hex(pe['text_start']), str(pe['text_virtual_size']), pe['text_sha256']]
if a.mode == 'import':
    if (project / 'TH125.gpr').exists(): raise SystemExit('project exists; use query/decompile')
    inventory = state / 'inventory' if any((ROOT / 'config' / f).exists() for f in ['functions.csv', 'origins.csv']) else ROOT / 'config'
    inventory.mkdir(parents=True, exist_ok=True)
    cmd += ['-import', str(ROOT / 'resources/th125.exe'), '-analysisTimeoutPerFile', '600', '-postScript', 'ExportInventory.java', str(inventory / 'functions.csv'), str(inventory / 'origins.csv'), hex(pe['text_start']), hex(pe['text_end']), target['sha256']]
else:
    cmd += ['-process', 'th125.exe', '-noanalysis', '-readOnly', '-postScript', 'DecompileFunctions.java' if a.mode == 'decompile' else 'QueryProgram.java', *a.arguments]
with (state / 'project.lock').open('w') as lock:
    fcntl.flock(lock, fcntl.LOCK_EX)
    result = subprocess.run(cmd, env=env, cwd=ROOT, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    print(result.stdout, end='')
    marker = 'TH125_TARGET_VERIFIED:' + target['sha256']
    finished = {'import': 'Exported ', 'decompile': 'TH125_DECOMPILE_COMPLETE', 'query': 'TH125_QUERY_COMPLETE_V1:'}[a.mode]
    raise SystemExit(0 if result.returncode == 0 and marker in result.stdout and finished in result.stdout and 'Error running script' not in result.stdout else 1)
