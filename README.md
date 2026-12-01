# Double Spoiler ～ 東方文花帖 (TH125)

Source reconstruction of the Japanese TH125 v1.00a executable supplied by the
operator. The executable is 743,424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
The Chinese-patched executable is a separate input and is not the target.

The baseline has complete VC9 COFF matches for file existence, angle
arithmetic, input repeat state and capture geometry, plus native LTCG matches
for vector/fog interpolation, the complete easing dispatch, and animation
chunk decoding, texture creation, load advancement, sprite setup and the
resource/archive decoding chain, compression match/tree operations and five
best-shot storage/checksum owners, three scene queues and three text-resource
lifecycle owners. The current ledger has **45 exact owners and 10,382 compared
bytes**. See
[progress](docs/PROGRESS.md),
[current work](docs/RE_HANDOFF.md) and [findings](docs/KNOWLEDGE_BASE.md).
The full game has not been rebuilt or runtime-validated.

```bash
python3 scripts/bootstrap-local-tools.py --reference ~/coding/codex_ida/th12-reconsctruction/th12
python3 scripts/bootstrap-game.py '/mnt/d/Entertainment/Game/Touhou/[th125] 东方文花帖DS (汉化版+日文版).rar'
python3 scripts/verify-target.py
python3 scripts/replay-exact-units.py --unit file-exists --unit input-repeat-state
python3 scripts/replay-exact-units.py --unit add-angles --unit normalize-angle
python3 scripts/replay-exact-units.py --unit step-stage-vector-tween --unit step-stage-fog-tween
python3 scripts/replay-exact-units.py --unit evaluate-stage-easing
python3 scripts/replay-exact-units.py --unit decode-animation-chunk --unit advance-animation-document --unit store-animation-sprite
python3 scripts/replay-exact-units.py --unit load-resource-file --unit read-archived-file --unit decompress-archive-data
```

Installed VC9, Ghidra and JDK payloads are shared through local symlinks.
TH125 has its own Wine prefix, project, compilation lock and analysis state.
No REA or Factory MCP connection is needed. Python 3.11+, Wine, `unrar` and
standard Linux shell tools are required. The COFF comparator uses Python's
standard library; linked comparison also uses pinned Capstone 5.0.6.
Private game inputs and tools are excluded from Git.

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
for the reconstruction and evidence rules. Start with `docs/RE_HANDOFF.md` when
continuing in this workspace; it lists the current candidates and retained
private reproducers. Rejected build caches have been cleaned.

The LTCG link contexts recover private compiler calling conventions using
ordinary C++ declarations and real caller code. Their unresolved references
use non-executable diagnostic data anchors; these contexts are not game builds
and must not be run. Accepted results require cold source/tool/artifact bindings,
a complete primary-TU PDB contribution, exhaustive address fields, and exact
local destinations. `config/function-boundaries.csv` records reviewed extents,
including the easing owner's 64-byte jump table.

```bash
python3 scripts/test-linked-oracle.py --unit step-stage-vector-tween --unit step-stage-fog-tween --unit evaluate-stage-easing
```

The focused Oracle controls reject truncated owners, missing/overlapping fields,
unbound symbols, stale producer contexts, incorrect primary ownership and moved
local switch destinations. A changed external target produces a mismatch.
