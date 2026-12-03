# TH125 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md). The target is the private Japanese
TH125 v1.00a executable pinned in [`config/target.toml`](../config/target.toml).
**The whole executable has not been rebuilt.** A matching function does not
establish the original TU partition, linker layout, or a working full game.

## Verified handoff checkpoint

At source commit `4f5075b`, the ledgers contain **209 exact owners, 40,690
fully compared bytes and 1,478 resolved address fields**. Of the 2,061
inventory rows, 376 have both a reviewed boundary and a classified origin.
The inventory includes provisional and library entries; it is not an
authored-code denominator or a whole-EXE match percentage.

The local post-cleanup audit found all **128 canonical linked producer
receipts current**. Of 147 runtime proof records, 45 have current recorded
input hashes and 102 are historical; none have missing recorded inputs.
This was a receipt/hash audit, not a rebuild or rerun. Some fixture inputs
are native, and a proof covers only its stated paths and recorded inputs.

| Evidence | Authoritative location |
| --- | --- |
| Accepted owners and compiler/link recipes | [`config/matches.csv`](../config/matches.csv), [`config/match-units.toml`](../config/match-units.toml), generated [PROGRESS.md](PROGRESS.md) |
| Inventory, reviewed extents and origins | [`config/functions.csv`](../config/functions.csv), [`config/function-boundaries.csv`](../config/function-boundaries.csv), [`config/origins.csv`](../config/origins.csv) |
| Actual local artifacts and recorded input hashes | `.analysis/handoff-evidence-status.json`; refresh with `scripts/repo-python .analysis/handoff-audit-current.py` if present |
| Target behavior, layouts and historical evidence | [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), `git show 4f5075b:docs/RE_HANDOFF.md`, `git show db908e1:docs/RE_HANDOFF.md` |

## Picking up work

```sh
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
scripts/repo-python scripts/compare-linked-function.py --unit play-bgm-looped
```

Verify the pinned executable before analysis (743,424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`).
The final command checks a retained linked producer without compiling. If
its artifacts are absent, follow the [README setup](../README.md#fresh-setup)
and cold-replay the selected unit. Verify the toolchain on bootstrap or
changed tool inputs. Use pinned VC9 RTM, TH125's prefix and lock, and
bounded serial jobs; local trials used `taskset -c 5 timeout …`.
Use local scripts and Ghidra, **no REA**. Use IDA only if connected to this
exact pinned image. Do not push without an explicit request.

For a source edit, derive affected linked units from the recursive
`linked_receipt.contract(unit)['inputs']` closure and check normal COFF
inputs separately. Replay only those selectors with
`scripts/replay-exact-units.py --unit NAME`. Use `scripts/test-linked-oracle.py`
for linked acceptance controls. Accept only a target-pinned, cold, complete
owner comparison with every address field resolved. Include owned tables,
shared-tail review and relevant EH; do not mask fields, shrink owners,
patch code or prescribe fictional ABIs. Regenerate progress only when the
match ledger changes. Diagnostic links are **not** runtime executables.

## Recommended next owner: `UpdateBullet`

[`src/BulletUpdate.cpp`](../src/BulletUpdate.cpp) at `0x407900` owns **3,636
bytes**, including both switch tables. The current-source cold
`BulletUpdateEffectReviewed` build emits 3,640 bytes, with 3,313 positional
differences and all 159 address fields bound (14 local; matching
multiplicities). Do not use the older anchor-only baseline as evidence of
working private ABIs. The local cold recipe is
`.analysis/bullet-update/frontier/effect-reviewed.json`; use
`.analysis/vm-interrupt/dispatch-build.py` with this recipe, then
`.analysis/bullet-update/compare.py BulletUpdateEffectReviewed`.

The next actionable work is to preserve the ordinary 0x28-byte frame and
EBP bullet pointer through the active transform loop, recover the native
case/tail order and shared early removal, and finish the private effect
call setup. The real `CreatedAnimationVmView::Advance` declaration returns
`int`; the older `AnimationVmView::Advance` declaration returns `void`.
The unintegrated `BulletUpdateHitGuard` diagnostic uses the `int` member
and reorders the hit guard: 3,632 bytes, 3,307 differences, all 159 fields.
It repairs the VM input convention but still realigns ESP. Reduced compiler
experiments locate realignment in the active case, not the frozen scatter
path; reduced builds are not comparisons for acceptance. The unrun
`ActiveMotionWithTransform.json` recipe links the motion helpers and the
existing normal-COFF transform caller to test the active loop's native
register assignments. See `.analysis/bullet-update/frontier/next.md`.

The maintained update snapshots the despawn script before effect allocation
and uses the existing VM-ID resolver. A controlled mutation during allocation
confirmed the snapshot; a late-read negative control failed. Exact related
owners include variable/fixed interrupts, rectangle/circle contact, three
bounds checks, vector/angle conversion and the scalar factor. **The scalar
step** (`0x40C170`, 331 target / 330 emitted bytes, 231 differences) and
**player hit reaction** (`0x436C20`, 548 / 510, 522 differences) are not exact.
For `SetBulletEffectTween` (`0x40C540`), the bullet-only graph specializes
away the initial vector. Two real callers in credits state `0x448680`
pass the VM's origin dynamically; preserve this evidence rather than
forcing EDX. The 13,288-byte animation interpreter at `0x454430` remains
unreconstructed and is used natively by fixtures.

`.analysis/bullet-spawn/run-runtime.py` covers 37,278 full update pairs,
18,720 scalar-tween pairs, 7,920 bounds pairs, 10,800 contact and 384
hit-reaction pairs, all 65,536 angle seeds in 12 x87 modes, 216 active
reward-pool scatter pairs, and 48 effect-snapshot pairs. It also covers
spawn, child transforms and exclusion thresholds. These are controlled
Wine fixtures, with native animation/reward dependencies and mostly null
scripts. Future scripts are used in the snapshot cases; this is not a
full replay of ordinary animation gameplay.

## Other large owner frontiers

The numbers below describe **retained diagnostic builds**, not acceptance.
A stale receipt means the build needs a cold refresh before comparison or
use as a relink donor. The relink helper is for diagnostics only.

| Owner | Retained comparison | Resume |
| --- | --- | --- |
| `AdvanceBulletTransformProgram` `0x409200` | 3,284 target / 3,288 emitted; 1,688 differences, 88 bound fields. **Historical receipt**. | `.analysis/bullet-transform/frontier/main-Maintained.json` and `next.md`; compare whole body, all three tables and the 64-byte index map. Focus on two-record child spawn (`0x80000`), packed loads/cursor publication and the tail. |
| `SpawnSingleBullet` `0x4089B0` | 2,124 / 2,056; 1,796 differences, 55 candidate fields bound. **Historical receipt**. | `.analysis/bullet-spawn/frontier/exclusion-reviewed.json`. Keep the float-rounded squared distance, not separately rounded coordinate deltas. |
| `DispatchAudioCommands` `0x452CE0` | 1,292 / 1,292; 58 differences and 90 fields, including all eight switch entries. **Current receipt**. | `.analysis/vm-interrupt/preload-frontier/dispatch-pan-reviewed.json` and `next.md`; effect-slot allocation, fade reload, signed pan guards and phase-3 buffer temps. |
| `PreloadBgmTrack` `0x452630` | 505 / 503; 29 differences, 45 fields. Included in the **current** dispatcher context. | The real scene-preview caller keeps the lock index dynamic. Work on cache publication after `0x4527F2`, not the already-matching prefix. |
| `PumpBgmStream` `0x4666D0` | 543 / 541; 285 differences, six fields. **Historical receipt**. | `.analysis/vm-interrupt/stream-read-context/pump-lock-reviewed.json`; remaining read-loop, unlock, drain and cursor-delta layout. Two initial zero stores are lock pointers. |
| `InitializeSoundEffects` `0x451E70` | 791 / 791; six differing register-encoding bytes, 28 fields. **Current receipt**. | `.analysis/vm-interrupt/sound-init-failure-layout-context.json`; remaining failed-filename loads near `0x45214E`. The three diagnostics were checked separately. |
| `CurvedLaserCapture` `0x427350` | 1,189 / 1,155; 1,076 differences, 30 candidate fields bound. | `.analysis/curved-laser-capture/` and `curved-laser-capture-runtime/`; preserve split publication, native inline construction and manager reload. |

The audio dispatcher has 23,520 fake-device paired cases including queue
shifts and archive reads/replacement. The stream fixture covers pump,
refill and priming. The sound initializer fixture covers the full 69-voice
bank and late load failure. Those fixture records do not cover hardware,
thread scheduling or active teardown; check recorded hashes before citing
any as current-source evidence.

## Private storage and history

The handoff archived **680 retired noncanonical build directories** and
verified all **25,840 files** against SHA-256 before removing the expanded
copies. This freed about **1.25 GiB net**, including archive and index.
All manifest producers, active diagnostic paths above, named proof inputs,
source/recipes, runtime builds, private game data, tools/prefix and the Ghidra
project were retained. Earlier archives remain intact.

The local archive is `.analysis/archives/retired-linked-variants-4f5075b.tar.zst`;
its `.json` sibling lists members, hashes and retained frontiers. To inspect a
retired build without replacing a live producer:

```sh
archive=.analysis/archives/retired-linked-variants-4f5075b.tar.zst
tar --zstd -tf "$archive" | less
mkdir -p .analysis/restored-variants
tar --zstd -xf "$archive" -C .analysis/restored-variants -- build/match-linked/BUILD_NAME
```

An archived build is historical evidence, not a substitute for a fresh
cold replay. Ignored artifacts stay in this workspace; Git transfers only
maintained code, recipes, ledgers and documentation. Do not publish the
archives or include private game files with a handoff.
