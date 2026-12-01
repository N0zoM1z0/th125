#!/usr/bin/env python3
"""Check the selected VC9 payload and shared analyzer identities."""
from pathlib import Path
import hashlib
import tomllib
ROOT = Path(__file__).resolve().parents[1]
lock = tomllib.loads((ROOT / 'config/tools.lock.toml').read_text())
def check(path, expected):
    if hashlib.sha256(path.read_bytes()).hexdigest() != expected:
        raise ValueError('tool hash mismatch: ' + str(path))
for component in lock['msvc90']['components'].values():
    check(ROOT / '.tools/msvc900' / component['path'], component['sha256'])
for path, expected in [('ghidra/Ghidra/application.properties', lock['ghidra']['application_properties_sha256']), ('ghidra/support/analyzeHeadless', lock['ghidra']['analyze_headless_sha256']), ('jdk/bin/java', lock['temurin_jdk']['java_sha256']), ('jdk/lib/modules', lock['temurin_jdk']['modules_sha256'])]:
    check(ROOT / '.tools' / path, expected)
check(ROOT / '.tools/winbind/usr/bin/ntlm_auth', lock['ntlm_auth']['binary_sha256'])
print('Pinned VC9 compiler, frontend, optimizer, linker, SDK tools, Ghidra, JDK and NTLM helper OK')
