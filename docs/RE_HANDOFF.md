# TH125 handoff

Start with [AGENTS.md](../AGENTS.md). The goal of the project is a byte-exact
rebuild of the private Japanese TH125 v1.00a executable. **The whole EXE has
not been rebuilt.** Original TU partition, linker layout and runtime fidelity
remain open.

## Verified checkpoint

At source commit `db908e1`, the ledgers record **190 exact owners, 36,369 bytes
and 1,346 resolved address fields**. There are 2,061 inventory candidates, of
which 356 have both origin and boundary review. This is not an authored-code
denominator or a whole-EXE match percentage.

| Question | Where to look |
| --- | --- |
| What is accepted? | `config/matches.csv`, `config/match-units.toml`, generated [PROGRESS.md](PROGRESS.md) |
| What are the reviewed extents and origins? | `config/function-boundaries.csv`, `config/origins.csv`; `config/functions.csv` also contains provisional entries |
| What artifacts are present locally? | `.analysis/handoff-evidence-status.json`; refresh with `scripts/repo-python .analysis/handoff-audit-current.py` if available |
| Where are older findings and fixture limits? | [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and `git show db908e1:docs/RE_HANDOFF.md` |

The local audit verified all 113 manifest-linked producer receipts. It found
49 runtime proof records with all recorded hashes matching, 92 historical
records, and no missing recorded inputs. These checks do not replay code or
cover unlisted dependencies. Runtime fixtures exercise deliberately bounded
paths; fake API callbacks are not hardware, scheduling or full-game tests.

## Picking up work

```sh
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
scripts/repo-python scripts/compare-linked-function.py --unit play-bgm-looped
```

The final command checks a retained producer without compiling. If artifacts
are absent in a fresh workspace, follow the [README setup](../README.md#fresh-setup)
and cold-replay only the needed unit. Before target analysis verify the pinned
743,424-byte `resources/th125.exe` (`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`).
Verify the toolchain on bootstrap or when tool inputs change. Use the pinned
VC9 RTM profile, TH125's own Wine lock/prefix and bounded, serialized CPU-5
jobs. No REA. Keep original resources, Ghidra project, and shared tools intact.

For source edits, select affected units from the recursive
`linked_receipt.contract(unit)['inputs']` closure; inspect the explicit
source/input/object/profile entries for normal COFF units. Run
`replay-exact-units.py --unit NAME` for each affected selector, and use
`test-linked-oracle.py --unit NAME` for linked acceptance controls. Don't run
all units by default. Local commits use `gpt-6.1-sol: ...`; do not push without
permission.

Review complete target extents, fields, owned tables and relevant EH before
acceptance. Derive private register assignments from real compiler context,
not hand-coded ABIs. A bound diagnostic comparison is not acceptance when
any byte differs or the owner is incomplete. Do not execute anchor-linked
comparison binaries; runtime fixtures link their own executables.

## Suggested next owner: BGM memory-player construction

`0x465990` is the unaccepted 665-byte inventory candidate that creates a
memory-backed streaming player. Its caller `0x452830` branches to the exact
named selector at `0x4525E0` or creates the event and worker before calling
the factory. The still-unreconstructed command consumer `0x452CE0` calls the
launch path. Neither factory nor launcher has a reviewed boundary row.

- Retained local work: `.analysis/vm-interrupt/BgmMemoryPlayer.{cpp,hpp}`,
  `BgmTrackLaunch.cpp`, `bgm-memory-player-context.cpp`,
  `build-bgm-memory-player.py`, and `compare-bgm-memory-player.py` in that
  directory. These are scratch experiments, not maintained source. Native
  evidence is `launch-bg-465990.asm`, `bgm-control-452830.asm` and
  `native-audio-dispatch.asm` there.
- Diagnostic build `BgmMemoryVariable` (under `build/match-linked/`) bound
  11 factory address fields, including references to the EH handler and GS
  cookie/check. It emitted 630 versus 665 bytes (599 differences). The launch
  candidate emitted 297 versus 277 (280 differences). Neither has a runtime
  fixture. Binding the EH handler reference did not compare the handler or
  unwind action. Review those extents separately before acceptance.
- Factory leads: EDX carries the PCM pointer, ECX the output slot and the
  device slot is on the stack. Inspect the GS parameter copies, distinct
  exception cleanup for the player allocation, and notification allocation:
  native emits an overflow-checking multiply even though the retained
  caller uses 16 entries. The current compiler folds it. The native cleanup
  paths differ after Create/Query and notification failure; do not silently
  repair them in reconstruction source. Review the scratch type views, call
  order and live reloads against native before adopting them.
- Reuse the accepted `CSound`/`CStreamingSound` constructors from
  `src/SoundPlayerConstruct.cpp` and their caller context in
  `probes/sound-player-construct-context.cpp`. The constructors specialize
  the base count to one. Linking them with the variable-repeat refill caller
  and fade/playback paths recovers the refill player's EBX argument and makes
  `PlayBgmLooped` at `0x466250` exact. This does not match the refill body.
  Constructor, destruction and buffer-rebuild fixtures are under
  `.analysis/bgm-sound-constructor-runtime/`,
  `.analysis/bgm-sound-lifetime-runtime/` and `.analysis/bgm-buffer-rebuild-runtime/`.

## Other useful frontiers

These measurements describe specific retained builds, not a coverage claim.
See the earlier handoff snapshot for the rest of the candidates and test scope.

| Owner | Remaining difference or lead | Evidence under `.analysis/` |
| --- | --- | --- |
| Stream read `0x466CD0` | 192 / 167 bytes. Native returns with 8 stack bytes, candidate 4; study the real refill and pump call sites before experimenting with types. | `vm-interrupt/SoundPlayerPrime-466cd0-*.asm` |
| Stream prime `0x4668F0` | 228 / 225 bytes in the recorded baseline; constructor-context trials still differ in saving EBX, early-return layout and virtual-call scheduling. | `vm-interrupt/SoundPlayerPrime*-4668f0-*.asm` |
| PCM refill `0x465ED0`, ring pump `0x4666D0` | Existing C++ and bounded fake-audio differential fixtures; not exact. The worker's accepted context uses the pump as normal COFF. | `laser-manager/`, `bgm-runtime/`, `bgm-worker-thread-runtime/` |
| Voice play `0x4531F0` | 200 / 200 bytes, 10 differences: VC9 tests master volume before storing pan. | `vm-interrupt/production-sound-play-comparison.log`, `sound-effect-playback-runtime/` |
| Packed quad dispatch `0x45BE90` | 104 / 104 bytes, 11 differences due to moved register saves. Fixture uses the same native leaves on both sides. | `vm-interrupt/production-quad-mode-comparison.log`, `animation-quad-by-mode-runtime/` |
| Player destructor `0x435E30` | 465 / 465 bytes, two register-encoding differences, 40 bound fields and 103 exact auxiliary EH bytes. | `PlayerSystemRelease-destructor-*.json` |
| Curved laser capture `0x427350` | Authored capture/split, not exact. Preserve hit-marker and publication order and the manager reload after initialization. | `curved-laser-capture/`, `curved-laser-capture-runtime/` |

## Private storage and history

The handoff moved 131 retired nonmanifest variant build directories into
`.analysis/archives/retired-linked-variants-db908e1.tar.gz`, saving about
70 MiB of allocated storage net. Each archived file was hash-verified before
removing the expanded copy. The inventory is
`.analysis/handoff-cleanup-db908e1.json`. Canonical producers, recorded proof
inputs, recent memory-BGM experiments, analysis sources, original resources,
the target Ghidra database and the tools/prefix were kept.

Inspect an archived variant outside the canonical build tree:

```sh
mkdir -p .analysis/restored-variants
# List paths with tar -tzf first; append a member path to extract just that variant.
tar -xzf .analysis/archives/retired-linked-variants-db908e1.tar.gz \
  -C .analysis/restored-variants
```

An extracted diagnostic is historical; use its retained recipe for a fresh
comparison. The previous stale-camera and compiler-Ghidra archives remain in
`.analysis/archives/`. Older long-form research is in
`git show 60ad237:docs/KNOWLEDGE_BASE.md` and `git show 60ad237:docs/RE_HANDOFF.md`.
Ignored artifacts are local to this workspace; Git only transfers maintained
source, recipes, ledgers and documentation.
