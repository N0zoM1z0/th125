# TH125 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md). Work against the private Japanese TH125
v1.00a executable pinned in [`config/target.toml`](../config/target.toml), not
the Chinese-patched image. Use local scripts and Ghidra, not REA. Use IDA only
if connected to the pinned image. Do not push without an explicit request.

## Checkpoint

At source checkpoint `2b80600`: **442 accepted exact owners, 86,962 complete
compared bytes**. The 2,096 inventory rows include provisional entries and
runtime/library code; they are not an authored-code denominator. The whole
executable has not been rebuilt. Owner matches, runtime fixture coverage,
original TU partitioning and whole-image/link closure are separate facts.

| Question | Authoritative evidence |
| --- | --- |
| What has exact credit? | [`matches.csv`](../config/matches.csv), [`match-units.toml`](../config/match-units.toml), generated [PROGRESS.md](PROGRESS.md) |
| What extent, identity and origin were reviewed? | [`functions.csv`](../config/functions.csv), [`function-boundaries.csv`](../config/function-boundaries.csv), [`origins.csv`](../config/origins.csv) |
| What behavior was observed? | [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), candidate evidence in the function inventory, and the scoped local fixture records |

The workspace was parked with `build/` emptied. Accepted credits are unchanged;
local producers and probe executables must be rebuilt before use. Saved fixture
records report earlier runs, not fresh verification.

## Resume workflow

```sh
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
taskset -c 5 timeout 300s scripts/repo-python scripts/replay-exact-units.py --unit read-packed-enemy-script-float
```

The final command is an example cold replay; select the unit needed for your
work. On a fresh workspace follow [README setup](../README.md#fresh-setup),
including toolchain verification. Keep compiler jobs serial and bounded under
TH125's own lock/Wine prefix; use an available CPU if CPU 5 is unavailable.
Do not touch other projects' tool payloads, prefixes or Wine servers.

For a source edit, derive affected linked selectors from the recursive
`linked_receipt.contract(unit)['inputs']` closure and check normal COFF
inputs separately. Replay only those selectors. Use
`scripts/test-linked-oracle.py` for linked acceptance controls. Resolve every
field in a cold complete comparison, including owned tables, gaps/shared
entries and relevant EH. Do not mask relocations, shorten the owner, add
padding, copy opcodes or invent an ABI. A diagnostic link with data anchors
is not a runnable executable. Regenerate [PROGRESS.md](PROGRESS.md) and its
SVG only after ledger changes.

## Primary frontier: enemy high script

[`src/EnemyScriptHigh.cpp`](../src/EnemyScriptHigh.cpp) implements all 172
non-default raw opcodes of `DispatchEnemyScriptHigh` (`0x413110`). The full
native extent is **17,800 bytes**: 16,789 executable bytes, native alignment,
a 152-entry pointer table (`0x4172A8`), a 357-byte raw opcode map (`0x417508`,
`0x100..0x264`) and two five-entry difficulty tables. Ghidra's case numbers
name table slots, not raw opcodes. Separate GS/EH free action (`0x495EC0`),
handler (`0x495ECE`) and FuncInfo (`0x4AA7D8`) remain unmatched.

Local folder `D=.analysis/player-photo-update/enemy-frontier/high-dispatch`:

| Build | Recipe relative to `D` | Whole owner / executable bytes | Main entries | Address-field inventory |
| --- | --- | ---: | ---: | --- |
| Native | `../enemy-dispatch-high-opcodes.json` (map) | 17,800 / 16,789 | 152 | 859, 165 local |
| `HighEnemySplitSpawnMaintained` (tracked source) | `dispatcher-split-spawn-maintained.json` | 14,760 / 13,813 | 136 | 736: 150 local, 510 externally associated, 76 unresolved |
| `HighEnemyLiteralCaseTails` (scratch only) | `case-trials/LiteralCaseTails/recipe.json` | 16,052 / 15,041 | 152 | 813: 166 local, 580 externally associated, 67 unresolved |

Both candidates retain the two secondary tables and the 185 raw defaults.
The scratch variant separates additional case bodies and shares selected
tails. Its full table **count** does not prove slot/body equivalence; it has
not passed paired runtime coverage and must not replace tracked source as-is.
The maintained GS/EH frame reservation is `0x2F8` vs native `0x308`. Compare
with `scripts/repo-python "$D/compare-dispatcher.py" BUILD_NAME`; for a cold
trial use `.analysis/vm-interrupt/dispatch-build.py` with the recipe, on one
CPU. `operand-map.json` associates observed operand calls with raw opcodes;
`compare-operands.py` rechecks the complete support functions. The saved
whole-owner reports under `.analysis/paused-checkpoints/linked/` are diagnostic,
not acceptance evidence.

Next useful comparisons: validate the restored slot partition by raw opcode,
settle actor operand read/destination ABIs in their actual caller graph
(`0x418C00/10/50/60`), and account for remaining code, frame and EH deltas.
The forwarder at `0x413100` loads the motion object and tail-jumps to
`0x413110`. Direct VM reads and actor wrappers are different entry points.
The packed readers `0x418C70/CB0` (49 and 57 bytes) are already exact in the
real high-script context; maintain the nine integer and thirteen float call
sites. The attachment creator at `0x41A6A0` and laser lookup at `0x410210`
are also exact. Do not promote the caller because a support owner matches.

`.analysis/paused-checkpoints/probes/EnemyHighOpcodes/paired-proof.json`
records 31,872 guarded pairs over 166 raw opcodes and twelve x87 profiles.
The fixture was not rerun for cleanup; rebuild it with `$D/run-high.py`.
It uses shared native dependencies (e.g. nested spawn and
first tick, pose primitives, camera/D3DX, CRT heap, bullet/laser creation,
VM interpretation) and a recording laser transition callback. Not paired:
scene-completion names (`0x1A6/0x1AC/0x1B5..0x1B7`) and result dispatch
(`0x1C9`). For `0x264`, the native publishes an untouched stack word as Z;
zero in the C++ candidate is provisional. The nonzero-stack control
exposes the difference at bullet manager `+0x58`.

Preserve these verified properties when revising cases:

- `0x103` reads the selected script operand again after retirement, and can
  read it again for slot zero's bookkeeping. Caching it changes a pop.
- Variable-length spawn names precede packed operands; assuming a fixed
  width fails in the spawned actor. Boss gates and shared spawn tails differ
  by variant; leave the work-buffer ownership explicit.
- `0x13E/0x13F` fall through into offset ellipse setup and read operands
  again. Adding a break fails the fixture. The `0x1F5` origin threshold is
  strictly above the float-rounded `0.9f`, not inclusive.

## Photo and actor dependencies

These are complete but **non-exact** candidates; numbers are from named
builds, not blanket claims for the current tree. Recipes below are relative to
`.analysis/player-photo-update/`.

| Owner | Target / candidate bytes | Resume |
| --- | ---: | --- |
| `UpdatePlayerPhoto` `0x430AD0` | 8,051 / 7,771 | `typed-handles-integrated.json`, `compare.py PhotoTypedHandlesIntegrated`; 116/116 emitted fields bound vs 123 native, 7,670 positional differences |
| `TickPhotoEnemyMotion` `0x411210` | 4,094 / 4,109 | `enemy-frontier/actor-shot-integrated.json`; all 130 fields bound, 3,823 differences |
| `ClearEnemiesInPhoto` `0x412660` | 852 / 825 | `enemy-frontier/integrated.json` and `next.md` in the photo update folder; 39 fields bound, 708 differences in the integrated checkpoint |

The photo pacing counter is one byte. The angled border comes before the
axis-aligned fallback. Reuse the typed VM ID/link context; the remaining
native manager/player root loads are meaningful comparison leads. Guarded
fixtures cover crop/ramp and typed indicators, but not live capture, save,
and flash as a full sequence. Preserve the actor lens phase's float rounding
before addition and the post-shot exit that does not advance the script
timer. Actor fixtures share script/animation and pose primitives on their
stated paths. Source helpers that already match include the photo animation
factory and geometry refresh, four score/record helpers, script allocation
release, `ActorPose::AdvanceVelocity`, `FinishEnemyPhotoCapture`,
`FinishShotEnemy`, and `ShotRewardBurst::Scatter`; check exact selectors in
the ledger. `PlayerCameraFrameContainsCircle` is also exact (228 bytes, three
fields), using an LTCG linked context, not normal COFF. The angle-to-player
and angle-toward-player helpers instead use ordinary COFF.

## Other large-owner entry points

These are **diagnostic checkpoints** (some historical). Rebuild the selected
context before running its comparator. Positional counts across different
code lengths are not a measure of behavior.

| Owner | Target / candidate bytes | Where to resume in `.analysis/` |
| --- | ---: | --- |
| `ExecuteAnimationScript` `0x454430` | 13,288 / no maintained full source | Reviewed target extent; existing VM and value-accessor supports, `vm-interrupt/` |
| `UpdateBullet` `0x407900` | 3,636 / 3,656 | `bullet-update/frontier/spawn-first.json`; unaligned `0x18` frame vs native `0x28`, so slot assignment dominates the positional differences; both tables remain in scope |
| `SpawnSingleBullet` `0x4089B0` | 2,124 / 2,128 | `bullet-spawn/frontier/full.json` with `BulletSpawn.cpp` first; only the tail after the transform copy differs (register choice, `transformIndex` increment order, cursor reload) |
| `ExecuteStageSceneScript` `0x405440` | 3,124 / 3,092 | `gpt-web/execute-stage-scene-script-order.json`; both switch tables and two EH delete actions remain in scope |
| `UpdateMusicRoom` `0x448680` | 2,396 / 2,312 | `audio-exact/music/current.json`; four states and their switch entries |
| `WinMain` `0x44DFD0` | 2,365 / 2,365 | `runtime-entry/entry-input-graph.json`; 1,305 differences; three trace calls should share native tail |
| `DispatchAudioCommands` `0x452CE0` | 1,292 / 1,292 | `audio-exact/baseline.json`; 58 differences, 90 fields incl. all eight entries |
| `CurvedLaserCapture` `0x427350` | 1,189 / 1,155 | `curved-laser-capture/`, `curved-laser-capture-runtime/`; preserve publication and manager reload |
| `InitializeSoundEffects` `0x451E70` | 791 / 791 | `vm-interrupt/sound-init-failure-layout-context.json`; six register bytes, 28 bound fields |

Startup configuration, DirectInput setup, D3D creation, viewport and all six
frame dispatch/present mode owners have exact recipes. WinMain, runtime
shutdown (441/441, 12 entry differences) and runtime task registration
(738/713) remain candidates. `EnsureRuntimeSurfaces` is exact; the 361-byte
`RuntimeCameraView::Apply` at `0x42A6E0` still differs in four x87 operand
bytes, distinct from exact `ApplyFlatCamera` at `0x42A580`.

Two LTCG context facts found on the bullet transform apply to other owners:

- Code generation order decides private register parameters inside a call
  cycle. `Advance` -> `SpawnBulletPattern` -> `SpawnSingleBullet` -> `Advance`
  only passes the descriptor in ESI when `BulletSpawn.cpp` is linked first.
- A direct call from an ordinary COFF object keeps a `/GL` function on its
  declared convention (`probes/bullet-pattern-ctor-context.cpp` restores the
  ECX constructor), but callers then lose the information used to reserve one
  argument block.
- `AimBulletAtPlayer` callers reserve one argument block only when link-time
  code generation sees its body. `probes/bullet-aim-context.cpp` built `/O1`
  gives that and keeps ECX; it is context only, and `0x436BB0` stays credited
  to the ordinary COFF helper. `AdvanceBulletTransformProgram` (3,284 bytes)
  is exact with these three conditions; try them on `UpdateBullet`,
  `SpawnSingleBullet` and the direction/bounce steps.

Replace anchor stubs with real callee sources before judging an owner: check
the MAP for `link-anchors.obj` rows. A stubbed callee hides which registers it
preserves. This took `SpawnSingleBullet` from 179 to 52 differing instructions.
Put `BulletSpawn.cpp` first for `UpdateBullet` too; with `BulletUpdate.cpp`
first the linker aligns its stack and the native owner does not.

Use TH12/TH11 twins as source/ABI leads (`scripts/scan-twins.py`), not as an
acceptance oracle. 707 reviewed runtime-library rows were classified using
complete twins. The 119 other library twin leads with trailing bytes remain
unclassified pending boundary review. TH095 is useful for photo code shapes,
not layouts or VC7.1 build profiles. Real call graphs often recover private
LTCG register use and specialization; a stack-argument shape alone does not
distinguish COFF from LTCG. See [TH12_REUSE.md](TH12_REUSE.md).

## Private storage and history

The chronological checkpoint notes (detailed fixtures, EH reviews and parked
experiments, some superseded) remain searchable with
`git show 2b80600:docs/RE_HANDOFF.md`. Earlier history is at `4f5075b` and
`db908e1`. Start with the current ledgers before relying on an old statement.

Retired linked-build archives, compiler outputs and old cleanup inventories
were removed. Selected comparison reports and probe records are under
`.analysis/paused-checkpoints/`; resume recipes and fixture source are still
in their original scratch directories. Older local notes can name deleted
outputs or archives. The target, tools and analyzer state were left intact.

Build the relevant recipe cold for a new acceptance comparison. Git carries
maintained source, canonical recipes, ledgers and documentation, not private
scratch or fixture records. Do not publish private artifacts with the handoff.
