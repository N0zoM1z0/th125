# Double Spoiler ～ 東方文花帖 (TH125)

Exact reconstruction of the Japanese TH125 v1.00a executable supplied by the
operator. The executable is 743,424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
The Chinese-patched executable is a separate input and is not the target.

The initial baseline has complete VC9 COFF matches for file existence,
angle arithmetic, input repeat state, and both capture-geometry helpers. See [progress](docs/PROGRESS.md),
[current work](docs/RE_HANDOFF.md) and [findings](docs/KNOWLEDGE_BASE.md).
The full game has not been rebuilt or runtime-validated.

```bash
python3 scripts/bootstrap-local-tools.py --reference ~/coding/codex_ida/th12-reconsctruction/th12
python3 scripts/bootstrap-game.py '/mnt/d/Entertainment/Game/Touhou/[th125] 东方文花帖DS (汉化版+日文版).rar'
python3 scripts/verify-target.py
python3 scripts/replay-exact-units.py --unit file-exists --unit input-repeat-state
python3 scripts/replay-exact-units.py --unit add-angles --unit normalize-angle
```

Installed VC9, Ghidra and JDK payloads are shared through local symlinks.
TH125 has its own Wine prefix, project, compilation lock and analysis state.
No REA or Factory MCP connection is needed. Python 3.11+, Wine, `unrar` and
standard Linux shell tools are required; the core comparator uses Python's
standard library. Private game inputs and tools are excluded from Git.

```bash
python3 scripts/ghidra.py import   # once, on a fresh project
python3 scripts/ghidra.py decompile .analysis/functions.c 0x00430400
python3 scripts/ghidra.py query .analysis/xrefs.txt xrefs_to 50 0x004B68C4
```

Decompiler output and inventory boundaries are hypotheses. Exact acceptance
requires an independently reviewed complete extent and explicit relocation
bindings in `config/match-units.toml`. Only strict results enter
`config/matches.csv`; provisional analyzer candidates live in
`config/functions.csv` and `config/origins.csv`.

The bootstrap adapts local TH10 comparison utilities and TH12 VC9 wrappers and
source leads. [TH12 reuse leads](docs/TH12_REUSE.md) identify the next larger
owners. TH095 informs photo-system hypotheses. See [AGENTS.md](AGENTS.md)
for the reconstruction and evidence rules.
