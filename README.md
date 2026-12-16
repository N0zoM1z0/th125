# ダブルスポイラー ～ 東方文花帖

Agent workflow: follow [AGENTS.md](AGENTS.md), then [the current handoff](docs/RE_HANDOFF.md). Use affected exact checks and searchable Markdown findings.

<p align="center">
  <img src="resources/title-screen.png" width="640" alt="Original Japanese TH125 1.00a title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH125 reconstruction progress">
</p>

Source reconstruction of the operator's private Japanese TH125 v1.00a.
The selected executable is 743,424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
The Chinese-patched executable is a separate input.

[PROGRESS.md](docs/PROGRESS.md) is the generated exact-owner ledger summary;
[KNOWLEDGE_BASE.md](docs/KNOWLEDGE_BASE.md) contains technical findings.
The full game has not been rebuilt, and 100% exactness is not established.

## Existing workspace

```bash
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
taskset -c 5 timeout 300s scripts/repo-python scripts/replay-exact-units.py --unit play-bgm-looped
```

`scripts/repo-python` selects an interpreter with the hash-pinned Capstone
decoder; a system Python may otherwise import the wrong version. The last
command cold-builds and compares the example unit (choose an available CPU).
Use `scripts/compare-linked-function.py` instead if you already have a current
linked producer. After source changes, derive affected linked units from the
recursive input closures in `scripts/linked_receipt.py` and check normal COFF
manifest inputs separately.
Run `scripts/replay-exact-units.py` with explicit `--unit` selectors rather than
replaying everything. Compiler work uses TH125's own Wine prefix/lock and
bounded single-CPU jobs.

## Fresh setup

```bash
python3 scripts/bootstrap-local-tools.py --reference ~/coding/codex_ida/th12-reconsctruction/th12
python3 scripts/bootstrap-game.py '/path/to/operator-supplied-archive.rar'
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/verify-toolchain.py
```

VC9 RTM, Ghidra and JDK payloads are shared through immutable local symlinks.
Wine state, analysis state and the Ghidra project belong to TH125. Python
3.11+, Wine, `unrar` and standard Linux tools are required. Linked comparison
uses pinned Capstone 5.0.6. REA is prohibited; no Factory receipts are required.

```bash
python3 scripts/ghidra.py import  # only for a fresh project
python3 scripts/ghidra.py decompile .analysis/functions.c 0x00430400
python3 scripts/ghidra.py query .analysis/xrefs.txt xrefs_to 50 0x004B68C4
```

## Evidence and storage

`config/target.toml` pins the executable. `config/matches.csv` records exact
owners; `config/match-units.toml` binds their complete compiler/link contexts.
`config/functions.csv` includes provisional analyzer entries and library code;
its row count is not an authored-code denominator. Reviewed extents are in
`config/function-boundaries.csv`.

Acceptance requires cold, complete primary-owner comparison with every address
field resolved, including switch tables and relevant EH actions. Diagnostic
links use non-executable unresolved-symbol anchors and must not be run.
Dedicated runtime fixtures provide separately scoped behavior evidence.
The opt-in [VC9 compiler tracer](docs/VC9_TRACE.md) compares debugger output
to an ordinary linked owner; it is separate from target exactness acceptance.

Private inputs, tools, `.analysis/`, `build/` and `ghidra-project/` are ignored.
A fresh clone does not include comparison artifacts or local runtime proofs.
The [handoff](docs/RE_HANDOFF.md) records what was verified in the operator's
workspace, where to resume and which local diagnostics were retained.
[TH12_REUSE.md](docs/TH12_REUSE.md) contains historical cross-game leads,
which do not establish TH125 layouts or exactness.

## Project map

- [`src/`](src/) — maintained C/C++ reconstruction.
- [`probes/`](probes/) — compiler contexts for complete owner comparison.
- [`config/`](config/) — target, toolchain, inventory and exact-match ledgers.
- [`scripts/`](scripts/) — bootstrap, Ghidra, compilation and comparison tools.
- [`docs/`](docs/) — generated progress, technical findings and handoff.
- [`resources/`](resources/) — public title screenshot and progress graphic; private game inputs are ignored.

Regenerate both progress artifacts with `python3 scripts/progress.py` after
ledger changes. The SVG follows the TH10 presentation style; the complete
TH125 authored-code denominator is still unknown, so no overall exact
percentage is shown. Public CI checks generated progress without private game
files or proprietary tools.

## License

Reconstruction source is provided under the [MIT license](LICENSE). The title
screenshot depicts the original game by Team Shanghai Alice; original game
artwork and assets remain the property of their respective owners and are not
covered by this repository's source-code license. Supply your own game files.
