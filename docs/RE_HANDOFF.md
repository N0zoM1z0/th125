# TH125 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md). Work against the private Japanese TH125
v1.00a executable pinned in [`config/target.toml`](../config/target.toml), not
the Chinese-patched image. Use local scripts and Ghidra, not REA. Use IDA only
if connected to the pinned image. Do not push without an explicit request.

## Checkpoint

Handoff of 2026-12-24: **484 accepted exact owners, 105,666 complete compared
bytes** ([PROGRESS.md](PROGRESS.md) is generated and current). The 2,096
inventory rows include provisional entries and runtime/library code; they are
not an authored-code denominator. The whole executable has not been rebuilt.
Owner matches, runtime fixture coverage, original TU partitioning and
whole-image/link closure are separate facts.

| Question | Authoritative evidence |
| --- | --- |
| What has exact credit? | [`matches.csv`](../config/matches.csv), [`match-units.toml`](../config/match-units.toml), generated [PROGRESS.md](PROGRESS.md) |
| What extent, identity and origin were reviewed? | [`functions.csv`](../config/functions.csv), [`function-boundaries.csv`](../config/function-boundaries.csv), [`origins.csv`](../config/origins.csv) |
| What behavior was observed? | [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md), candidate evidence in the function inventory, and the scoped local fixture records |

Byte counts and difference counts inside candidate rows of `functions.csv`, and
in private `next.md`/`NOTES.md` files, date from when they were written. Use the
tables below or re-measure.

The linked outputs in `build/` were deleted for this handoff. Accepted credits
are unaffected, but every producer, probe or diagnostic link must be rebuilt
before use (the whole-source link takes over ten minutes). Exact units were
replayed selectively as their inputs changed; a full `--all` replay was not run.
Saved runtime fixture records report earlier runs and were not rerun after
recent source changes.

Operator preferences:

- Commit often, with a plain subject: no model prefix, no trailers.
- Take the large and hard owners and their related small ones; do not pick easy
  functions for the count.
- Replay only the units a change affects, one compiler job on one CPU. Other
  projects build on the same machine; leave their processes and prefixes alone.

## Resume workflow

```sh
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
taskset -c 5 timeout 300s scripts/repo-python scripts/replay-exact-units.py --unit read-packed-enemy-script-float
```

The last command is an example cold replay. On a fresh workspace follow
[README setup](../README.md#fresh-setup), including toolchain verification. Use
an available CPU if CPU 5 is unavailable.

To take one owner to acceptance (helpers are private and listed in
`.analysis/tools/README.md`):

1. Write or copy a recipe `.analysis/twin-port/NAME.json` (`linked-pe` unit plus
   `unit_name`, `symbol`, `target_address`, `size`), then run
   `.analysis/twin-port/tools/port.py RECIPE` to build and diff it.
2. Iterate on source with `.analysis/tools/variants.py` (one file) or
   `unit_variants.sh` (several files).
3. At zero differences run `port.py RECIPE --no-build --emit`, replay the new
   unit cold, then `.analysis/twin-port/tools/ledger.py`.
4. Replay the other units listed by `.analysis/tools/affected.py SOURCE`, run
   `python3 scripts/progress.py`, and commit.

Replaying 40 units takes over half an hour on a loaded machine; run long sets in
the background. Resolve every field in a cold complete comparison, including
owned tables, gaps/shared entries and relevant EH. Do not mask relocations,
shorten the owner, add padding, copy opcodes or invent an ABI. A diagnostic link
with data anchors is not a runnable executable. `scripts/test-linked-oracle.py`
provides linked acceptance controls.

## Where to start

Ordered by how much each one unlocks.

1. **Rectangle and other shape draws.** `DrawAnimationShape14` `0x45BF00`
   (552 of 562 bytes) and `DrawAnimationShape18` `0x45C360` (556 of 566) are 23
   instructions short of exact (`src/AnimationShapeDraw.cpp`, recipe
   `.analysis/twin-port/draw-animation-shapes.json`). Left: the native entry
   keeps the angle and the initial 0/1 in x87 registers and stores them only on
   the zero-angle path. `DrawPhotoFrameRectangle` `0x45C140` (528 of 544) has
   the same corners with `__asm` already in its body; the angle copy and
   declaration order that helped the shapes have not been tried there. The
   remaining shape callees of the renderer
   (`0x45C5A0`, `0x45C640`, `0x45C6F0`, `0x45C9D0` and neighbours up to
   `0x45CEE0`) have no source.
2. **`RenderAnimationVm` `0x45B920`.** Native takes the VM in EAX and the manager
   on the stack. Until its callees are real and it gets that convention,
   `DrawSceneAnimationLayer` `0x4603D0` receives the manager in ECX instead of
   EDI, which keeps about thirty draw-task entries in
   `src/AnimationManagerCallbacks.cpp` non-exact. In that recipe
   (`.analysis/twin-port/animation-manager-callbacks.json`)
   `AnimationManagerTickSecondary` `0x45FDB0` already had zero differences and
   only needs the acceptance steps; the two-layer entries `0x460070` and
   `0x460150` had one difference each.
3. **`UpdateBullet` `0x407900`.** In the small context
   `.analysis/bullet-update/frontier/small-context.json` the length is native
   (3,636) with 229 differing instructions; the whole link reads 3,668 / 248.
   Open: the frame is `0x20` against `0x28`, the early `flags & 8` return is
   placed differently, and several x87 add operand orders.
4. **`InitializeDocumentAnimation` `0x453A50` convention.** It heads a recursion
   cycle with the script executor and the child creators. In a unit that enters
   through `Advance` first it gets the native EAX/EDI/EBX arguments; in the whole
   link it stays on the stack. Object bisection attributes this to the chain
   `MainMenuWorkerView::Tick`, the menu worker thread entry, player factory,
   initialize and reset.

## Work queue

Whole-link figures were measured on 2026-12-24 with every source
(`.analysis/whole-program/rank-2026-12-24.txt`): candidate bytes / differing
instructions, with addresses and stack offsets masked. Zero does **not** mean
exact: relocation targets, jump tables and stack slots still need a complete
unit comparison. The last column is a smaller dedicated reading; unless marked
`unit` or `small context` it dates from 2026-12-23 and names the
`build/match-linked/` directory of the recipe. That link also evaluates the 429
accepted owners it can find by symbol: 317 are at zero there, the others match
only in their own unit context.

Whole-link counts overstate owners that natively realign the stack
(`and esp,-8`) but are reached only through link anchors there, because their
callback thunks and class vtables have no source yet: the compiler then omits
the realignment and every register assignment shifts. This affects the photo
update, draw and submit owners, `TickPhotoEnemyMotion`, the camera update and
move owners and most laser methods. Judge those in a context that calls them
the way the target does.

### Closest large candidates

`CancelBulletsNear` and `CancelCullableBulletsNear` are exact with a
per-component half step. `CancelBulletsInRectangle` still differs only in the
operand order of the y and z position adds. Writing the step with the vector
operators fixes the rectangle but flips the x add in both radial cancels, so the
original shared form is not yet found.

| Owner | Target bytes | Whole link: bytes / diffs | Smaller reading |
| --- | ---: | ---: | ---: |
| `CalculateUnsnappedAnimationQuad` `0x459560` | 1,081 | 1,081 / 6 | — |
| `CalculateRotatedAnimationQuad` `0x459A60` | 705 | 705 / 7 | — |
| `CancelBulletsInRectangle` `0x40BA20` | 757 | 757 / 37 | 757 / 4 (`bullet-capture` units) |
| `LineLaserUpdateView::Update` `0x421740` | 1,179 | 1,163 / 17 | — |
| `RegisterRuntimeTasks` `0x4294B0` | 738 | 713 / 20 | 713 / 20 (`RuntimeEntryInputGraph`) |
| `ReleasePlayerCamera` `0x438C00` | 1,005 | 973 / 25 | 964 / 100 (`PlayerCameraExhaust`) |
| `CalculateDebugTextQuad` `0x459080` | 1,181 | 1,201 / 27 | — |
| `InfiniteLaserUpdateView::Update` `0x423560` | 816 | 820 / 34 | 820 / 21 (`LineLaserUpdateSecond`) |
| `DrawAnimationMode8` `0x45ABE0` | 1,411 | 1,422 / 34 | — |
| `DrawStageSceneStorage` `0x404170` | 1,131 | 1,109 / 40 | — |
| `DrawStageSceneLayer` `0x405160` | 722 | 718 / 43 | — |
| `DispatchAudioCommands` `0x452CE0` | 1,292 | 1,288 / 45 | — |
| `UpdatePlayerCameraAnimations` `0x4380B0` | 628 | 650 / 47 | 643 / 34 (`Exec`) |
| `InitializeSceneCompletion` `0x40CF00` | 630 | 633 / 55 | — |
| `CompressReplayData` `0x44ADD0` | 795 | 793 / 56 | — |
| `MovePlayerCamera` `0x438550` | 1,698 | 1,708 / 61 | 1,702 / 64 (`Exec`) |
| `InfiniteLaserAreaView::ApplyArea` `0x4245C0` | 1,576 | 1,539 / 67 | unit: 1,575 / 1,576 |

Where the two readings differ widely, the link context is what differs; trust
the lower one and rebuild that context. `ExecuteAnimationScript`,
`UpdateCurvedLaser`, `SummarizePlayerCameraShot` and `ActorPairTween::Step`
are not matched by symbol in this measurement; the interpreter's last recipe
reading was 13,140 of 13,288 bytes.

Smaller owners at zero masked differences in the whole link, needing only
relocation binding, stack slots or a suitable unit context:
`BuildAnimationWorldMatrix` `0x45A830`, `DrawAnimationVertexFan` `0x45B820`,
`TextSurfaceTransferView::ReadFromSurface` `0x44CA40`,
`UpdateNumericPopups` `0x43EEE0`, `InitializeBulletRewardManager` `0x41F0D0`,
`DrawDebugTextOverlay` `0x402650`, `DrawRotatedAnimationVm` `0x459D30`,
`RemoveSceneMessage` `0x4516E0`, the three `CreateActive/Inactive*Task` helpers
at `0x461D00`-`0x461D40`, and `DrawOutlinedSurfaceText` `0x44C830` (four stack
slot bytes).

### Larger or further candidates

| Owner | Target bytes | Whole link: bytes / diffs | Smaller reading |
| --- | ---: | ---: | ---: |
| `UpdatePlayerPhoto` `0x430AD0` | 8,051 | 7,818 / 1451 | 7,779 / 1697 (`PlayerPhotoAnimation`) |
| `EnemyPhoto::StepEnemyScript` `0x4670D0` | 6,952 | 7,241 / 324 | 7,273 / 957 under `/Ob1` |
| `DisplayPlayerCameraPhotoBonuses` `0x433C20` | 6,340 | 4,737 / 2009 | 6,317 / 978 (`PlayerCameraBonusVm`) |
| `TickPhotoEnemyMotion` `0x411210` | 4,094 | 4,081 / 413 | — |
| `UpdatePlayerCamera` `0x437260` | 3,656 | 3,628 / 430 | 3,620 / 182 (`PlayerCameraExhaust`) |
| `UpdateBullet` `0x407900` | 3,636 | 3,668 / 248 | small context: 3,636 / 229 |
| `RenderDebugTextEntry` `0x401A10` | 3,124 | 3,064 / 747 | — |
| `ExecuteStageSceneScript` `0x405440` | 3,124 | 3,040 / 406 | 3,060 / 337 (`StageSceneMeshReset`) |
| `UpdateMusicRoom` `0x448680` | 2,396 | 2,332 / 323 | — |
| `WinMain` `0x44DFD0` | 2,365 | 2,365 / 114 | — |
| `LineLaserAreaView::ClearRectangle` `0x421CB0` | 2,148 | 2,253 / 256 | 2,197 / 165 (`LineLaserRect`) |
| `InfiniteLaserAreaView::ClearRectangle` `0x423960` | 2,013 | 2,010 / 204 | unit: 2,004 / 2,013 |
| `UpdateStageSceneStorage` `0x403A60` | 1,806 | 1,843 / 158 | 1,853 / 155 (`StageSceneMeshReset`) |
| `SubmitPlayerCameraPhoto` `0x4332D0` | 1,716 | 1,687 / 432 | 1,708 / 461 (`PlayerCameraExhaust`) |
| `DrawAnimationMode6` `0x45A1A0` | 1,668 | 1,696 / 379 | — |
| `CurvedLaserProgramView::AdvanceProgram` `0x426A20` | 1,571 | 1,592 / 87 | 1,620 / 69 (`CurvedProgram`) |
| `LineLaserAreaView::ApplyArea` `0x4229D0` | 1,517 | 1,532 / 165 | 1,533 / 100 (`LineLaserRect`) |
| `CullStageSceneObject` `0x4049B0` | 1,503 | 1,496 / 222 | — |
| `CurvedLaserInitializationView::Initialize` `0x425240` | 1,490 | 1,303 / 325 | — |
| `RenderAnimationVm` `0x45B920` | 1,392 | 1,368 / 341 | — |
| `ConsumeSceneAssets` `0x443290` | 1,306 | 1,278 / 181 | — |
| `TickSceneLifecycle` `0x41DA00` | 1,276 | 1,224 / 195 | — |
| `CurvedLaserCaptureView::Capture` `0x427350` | 1,189 | 1,199 / 232 | — |
| `MainMenuWorkerView::Tick` `0x40D950` | 1,196 | 1,130 / 178 | — |
| `InitializeSceneMessage` `0x4517D0` | 1,168 | 344 / 348 | — |
| `UpdateBulletRewards` `0x41F3E0` | 1,134 | 1,018 / 222 | — |
| `EvaluateCurvedLaserFirstPoint` `0x425E90` | 1,065 | 1,101 / 117 | 1,101 / 115 (`CurvedProgram`) |
| `UpdateRuntimeSceneAux` `0x41EA80` | 1,064 | 1,040 / 92 | — |
| `InitializePlayerCamera` `0x436E50` | 1,031 | 1,103 / 188 | — |
| `ReflectLineLaser` `0x421160` | 974 | 873 / 91 | 879 / 63 (`PlayerPhotoAnimation`) |

Older resume points for some of these:

| Owner | Where to resume in `.analysis/` |
| --- | --- |
| `ExecuteAnimationScript` `0x454430` | `bonus/exec.json` with `src/AnimationScriptExecute.cpp`; `tools/percase.py`, `tools/layout.py`. See the notes below the table |
| `DisplayPlayerCameraPhotoBonuses` `0x433C20` | `bonus/full.json` + `bonus/entry.cpp`; frame and row structure match; the create helper takes id/manager in EDI/ESI where native has ESI/EDI, which rotates the display registers |
| `UpdateBullet` `0x407900` | `bullet-update/frontier/small-context.json` (see above) |
| `ExecuteStageSceneScript` `0x405440` | `gpt-web/execute-stage-scene-script-order.json`; both switch tables and two EH delete actions remain in scope |
| `UpdateMusicRoom` `0x448680` | `audio-exact/music/current.json`; four states and their switch entries |
| `WinMain` `0x44DFD0` | `runtime-entry/entry-input-graph.json`; three trace calls should share the native tail |
| `DispatchAudioCommands` `0x452CE0` | `audio-exact/baseline.json`; 90 fields incl. all eight entries; signed pan tests and index/count registers |
| `CurvedLaserCaptureView::Capture` `0x427350` | `curved-laser-capture/`, `curved-laser-capture-runtime/`; preserve publication and manager reload |
| `InitializeSoundEffects` `0x451E70` | `vm-interrupt/sound-init-failure-layout-context.json`; six register bytes |
| Camera and photo core | `player-camera/NOTES.md` and `player-camera/frontier/` |

`ExecuteAnimationScript` in the dedicated context: handler layout order equals
native. 133 of 3,773 instructions still differ (115 with stack offsets
ignored); candidate 12,840 against 12,832 bytes of code. What is left:

- Commutative x87 operand order in the strip setup, strip loop and time-scale
  multiplies. Swapping the source operands has no effect.
- `lea eax` against `lea esi` or `lea ecx` for the destination address in the
  math handlers, color byte registers, and the by-value timer copy.

### Laser family

The three laser classes share one vtable shape; their transitions, direction
changes, initialization of the straight laser and the straight laser's action
program (`0x420B50`, 1,548 bytes) are exact. Recipes are in
`.analysis/twin-port/`.

- `CurvedLaserProgramView::AdvanceProgram` `0x426A20`
  (`advance-curved-laser-program.json`) is the sibling of the exact straight
  program. Native merges the bodies of action cases 4 and 8 at a different
  point; reordering, duplicating and relabelling the two cases did not move it.
- `InfiniteLaserProgramView::AdvanceProgram` `0x424FE0` (179 bytes) is small and
  has not been retried with the forms that matched the straight program.
- `ClearRectangle` (`0x421CB0`, `0x423960`;
  `clear-{line,infinite}-laser-rectangle.json`) and the three `ApplyArea`
  owners are complete but non-exact source. Appending split lasers through one
  inline helper brought the straight infinite laser's `ApplyArea` and
  `ClearRectangle` to within 1 and 9 bytes of native length. In the two `ClearRectangle`
  candidates the effect spawns and object layout agree; open are the prologue
  parameter loads, the frame size and some x87 operand orders.
  `ClearLasersInPhoto` calls `ClearRectangle` through vtable slot `+0x18`.

### Large owners with no recorded source

| Owner | Bytes | Note |
| --- | ---: | --- |
| `TickSceneSelection` `0x441CE0` | 5,544 | extent reviewed |
| `RefreshSceneSelection` `0x4437B0` | 5,096 | extent reviewed |
| `TickResultStates22To28` `0x42EB20` | 3,748 | extent reviewed |
| `TickResultStates13To21` `0x42D8B0` | 3,716 | extent reviewed |
| `0x42C7D0` | 3,521 | unclassified |
| `TickSceneSelectionSubmenu` `0x446B20` | 3,276 | extent reviewed |
| `0x41C2A0` | 2,936 | unclassified |
| `0x4477F0` | 2,748 | unclassified |
| `0x444BA0` | 2,604 | unclassified |
| `0x4491A0` | 2,222 | unclassified |

Unclassified rows may be library code or a wrong analyzer extent; review the
boundary and origin first.

## Primary frontier: enemy high script

[`src/EnemyScriptHigh.cpp`](../src/EnemyScriptHigh.cpp) implements all 172
non-default raw opcodes of `DispatchEnemyScriptHigh` (`0x413110`). The full
native extent is **17,800 bytes**: 16,789 executable bytes, native alignment,
a 152-entry pointer table (`0x4172A8`), a 357-byte raw opcode map (`0x417508`,
`0x100..0x264`) and two five-entry difficulty tables. Ghidra's case numbers
name table slots, not raw opcodes. Separate GS/EH free action (`0x495EC0`),
handler (`0x495ECE`) and FuncInfo (`0x4AA7D8`) remain unmatched.

The figures in this section were not re-measured for this handoff.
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

## Low-level script interpreter

`EnemyPhoto::StepEnemyScript` (`0x4670D0`, 6,952 bytes,
`SecondaryScriptExecute.cpp`) is the VM below the enemy high script. Its stack
helpers, subroutine call, child creation and the small owners around them are
exact. The unit is `.analysis/ecl/unit.json` (plain `/O2`). The whole link of
2026-12-24 reads 7,241 bytes and 324 differing instructions.

- A candidate under `/Ob1` sits at 7,273 bytes with 957 differing instructions,
  159 when stack offsets are ignored; the slots are the native set, permuted.
- Under the recipe's `/O2`, link-time inlining also expands most of the 31
  `PushSecondaryValue` calls that stay calls natively. The inliner spends a
  budget on the call sites in source order, and source forms that emit the same
  helper code leave between 0 and 30 of the calls. The original form that
  keeps all 31 is not known.
- Still open with it: `SecondaryTweenDestination` (`0x4690E0`) and the
  `atan2f`/`sqrtf` wrappers, which lack the native stack realignment.

## Photo and actor dependencies

`UpdatePlayerPhoto` `0x430AD0`, `TickPhotoEnemyMotion` `0x411210` and
`ClearEnemiesInPhoto` `0x412660` are complete but **non-exact**. Recipes are
`typed-handles-integrated.json` (with `compare.py`),
`enemy-frontier/actor-shot-integrated.json` and `enemy-frontier/integrated.json`
under `.analysis/player-photo-update/`; see `next.md` there. The missing native
manager/player root loads are the main lead in the photo update.

The photo pacing counter is one byte. The angled border comes before the
axis-aligned fallback. Guarded fixtures cover crop/ramp and typed indicators,
but not live capture, save and flash as a full sequence. Preserve the actor lens
phase's float rounding before addition and the post-shot exit that does not
advance the script timer. `PlayerCameraFrameContainsCircle` is exact through an
LTCG linked context; the angle-to-player and angle-toward-player helpers use
ordinary COFF.

## Matching techniques

Source forms that closed real differences on this target:

- `__asm` written in a function body stops VC9 from sharing floating-point
  subexpressions in that whole function; the same block inside a
  `__forceinline` helper does not. The shape draws need it: with a helper every
  `sine * height` is computed once and spilled, natively each corner recomputes
  it. Writing corner offsets with negated widths instead adds `fchs`, and
  `#pragma fenv_access(on)` also stops the reuse of the constants 0 and 1, which
  the target does reuse.
- One more copy of a returned `AnimationVmId` (`unsigned int value = ...;
  AnimationVmId id(value);`) reproduced a native temporary in `UpdateBullet`.

- The vector class has the shape of `D3DXVECTOR3` (`src/CameraVector.hpp`): a
  plain base struct, user-provided constructors and forced-inline operators
  defined outside the class. The default constructor fixes stack slot
  assignment (the script interpreter went from about 280 differing
  instructions to 133, `UpdatePlayerPhoto` lost 500), and the base struct fixes
  member-wise against block copies. Brace initialization is therefore not
  available for it.
- Some owners do their arithmetic on the plain base and convert only the
  result: `StepStageVectorTween` is exact with base-struct locals and fails
  with every operator form tried.
- A vector built by `return a + b` and one built member by member differ; try
  the operator when a parent-offset or displacement sum is off.

- Read the comparison code before the arithmetic: `test ah,5` against
  `test ah,0x41` is `<` against `<=` (or `>=` against `>`). This exposed seven
  wrong comparisons in `StepBulletSpecial`.
- Contiguous native stack slots suggest an array, and one slot reused by several
  temporaries suggests one variable filled in place. `cross[4]`, `dot[4]` and a
  single `corner` vector matched the same owner; passing the two small vectors
  to the inline product helpers by value fixed the x87 order.
- When only the operand order of a commutative x87 operation differs, naming
  one addend in a `const float` local can fix it; rewriting `a + b` as `b + a`
  does not.
- A case that ends in a shared jump should use one labelled body; separate
  copies get different scratch registers and VC9 does not cross-jump them. Put
  the label in the case whose full body native emits first.
- A masked value tested later (`x & 0x80000000u`) stays masked when declared as
  its own local next to the load; written in the condition it folds to a sign
  test.
- An inline effect helper that returns its `AnimationVmId` keeps the temporaries
  of several inlined copies distinct; a `void` helper lets VC9 merge them.
- In a large switch, cases that leave through `continue` or an explicit jump
  are emitted first; the rest, and the out-of-line blocks between them, follow
  source order. Compare the native handler order and move the cases in source.
- A float local shared by two sibling blocks (declared before the `if`) takes
  a different stack slot from one declared in each block.
- Writing a result through either destination in an `if`/`else` differs from
  selecting a pointer and storing once; it also keeps VC9 from merging the
  tails of neighboring cases.
- Field assignment order, statement position relative to a call (a zero stored
  after `FromAngleMagnitude`), and the exact shape of a guard condition all
  change code.

## Link contexts: what changes codegen

- Replace anchor stubs with real callee sources before judging an owner: check
  the MAP for `link-anchors.obj` rows. A stubbed callee hides which registers
  it preserves. This took `SpawnSingleBullet` from 179 to 52 differing
  instructions and made `AdvanceBulletTransformProgram` and its neighbours
  exact. `CapturePlayerCameraEnemies` needed only the real
  `CheckRotatedCaptureCircle` in its link.
- The straight laser photo scorer needed all of these: rotate the point in
  place through a member function; copy the cosine into a local inside it (this
  alone decides which operand is loaded first); index the selection buffer
  instead of walking a pointer; and pass the step components by `const float &`
  to the helper that forms the first sample. When an operand order will not
  move, try copying one operand into a new local or changing how the other value
  was initialised, not the order of the source expression.
- Open: the slow path of the countdown in `LineLaserUpdateView::Update` (and
  twice in `UpdateCurvedLaser`) keeps `fmul` by the pooled literal `1.0`. Every
  helper form, argument type, floating point option, `/Ob2` and a helper in
  another unit folded it. A constant the compiler cannot see keeps the right
  instructions, but the target's address is the shared literal, so that is not
  the explanation.
- The operand order of an x87 `fadd` can change with unrelated context, such
  as whether another support object is `/GL`, and no source order moves it.
  Find a context that agrees before editing the expression.
- A local alias pointer for a parameter (`View *draw =
  reinterpret_cast<View *>(manager);`) can flip the operand order of every x87
  addition in the function. When only commutative operand order differs, reach
  the object through a `__forceinline` accessor or cast at each use instead.
  This matched `DrawDebugTextVm`.
- A function that the program reaches through a vtable or callback must have
  its address taken in the link context, otherwise LTCG rewrites its
  convention, drops unused parameters and omits `and esp,-8`. The same applies
  to a callee: with a single caller, LTCG moves the callee's realignment into
  that caller. `probes/capture-geometry-address-context.cpp` and
  `probes/laser-vtable-context.cpp` do this; the former matched the curved
  laser photo scorer.
- Never write `__declspec(align(8))` to obtain an `and esp,-8` prologue. One
  such local or struct in any `/GL` unit of a link made LTCG stop choosing
  private conventions for unrelated functions (`AppendActiveAnimation` received
  its view on the stack). The declarations were unnecessary; removing them
  raised the whole link from 231 to 279 zero-difference matched owners. When
  the whole link disagrees with a unit that matches, relink subsets of the
  objects in `build/match-linked/Whole` to find the unit responsible.
- Call the callee's real neighbours before judging a thunk: the animation
  manager draw entries differ only because the renderer below them is not yet
  in its native convention.
- A linked comparison needs a public symbol for every data reference. LTCG
  leaves file-local `const double` objects anonymous; `AngleMath.cpp` gives
  its two constants external linkage for this reason.
- Code generation order decides private register parameters inside a call
  cycle. `Advance` -> `SpawnBulletPattern` -> `SpawnSingleBullet` -> `Advance`
  only passes the descriptor in ESI when `BulletSpawn.cpp` is linked first.
  With `BulletUpdate.cpp` first, `UpdateBullet` also gets an aligned stack the
  native owner does not have.
- Inside a call cycle the root that reaches it first matters too. A diagnostic
  entry that calls `Advance` before anything creates an animation
  (`.analysis/bonus/entry.cpp`) gives `InitializeDocumentAnimation` its native
  EAX/EDI/EBX arguments and reproduces `CreateSecondaryDocumentAnimation`.
  The initializer's `and esp,-8` still does not propagate from the stand-in
  executor in the same link; native has both.
- A probe caller shape can realign its callee. A single-call probe gave
  `DisplayPlayerCameraPhotoBonuses` an `and esp,-64` prologue the game does not
  have; a looping probe caller does not.
- A direct call from an ordinary COFF object keeps a `/GL` function on its
  declared convention (`probes/bullet-pattern-ctor-context.cpp` restores the
  ECX constructor), but callers then lose the information used to reserve one
  argument block.
- `AimBulletAtPlayer` callers reserve one argument block only when link-time
  code generation sees its body. `probes/bullet-aim-context.cpp` built `/O1`
  gives that and keeps ECX; it is context only, and `0x436BB0` stays credited
  to the ordinary COFF helper.
- Declaration and initialization order can decide a single register:
  `FixBestShotEdges` became exact by declaring the accumulators first and
  zeroing them in two chained assignments.
- An entry probe that calls the owner directly skews its private convention;
  enter through the real caller. `StepBulletSpecial` is entered through
  `UpdateBullet` and needs `BulletBounds.cpp` linked for its bounds test.
- A helper's private convention can come from call sites that are inlined
  afterwards: `PushSecondaryValue` takes its tag in DL only because
  `CallSecondarySubroutine` pushes untagged values through it.
- A call to an empty function survives only if the callee is an ordinary COFF
  object; `ScriptMessage.cpp` is listed in `normal_support_sources`.
- The script interpreter only gets native private conventions when its tween
  starters, steppers, timer helpers, warp builder and child creators are real
  bodies in the link. The warp fan's starter, builder and update live in
  `AnimationTween.cpp` and `AnimationWarpEffect.cpp`.

### Whole-source diagnostic link

`.analysis/whole-program/all.json` compiles every source (419 support sources
on 2026-12-24). The dispatch build then fails with no linker output, because the
objects exceed the command line; `link.py` links the compiled objects with a
response file, and `eval.py` ranks every inventory owner.

```sh
.analysis/whole-program/rebuild.sh     # all of the above into rank.txt
taskset -c 5 scripts/repo-python .analysis/whole-program/strict.py build/match-linked/Whole  # stack offsets compared
```

Add new source files to `all.json` before building. Afterwards
`.analysis/tools/compile_into.py SOURCE...` plus `whole-program/link.py`, or
`relink.py` / `variants.py` on `build/match-linked/Whole`, retry single sources
in about a minute. Use it to find leads; acceptance units still need their own
small recipe.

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

Retired linked-build archives, compiler outputs, one-off variant scripts and old
cleanup inventories were removed; `build/` was emptied again on 2026-12-24,
together with compiler logs, disassembly dumps and allocator-trace directories
under `.analysis/`.
Selected comparison reports and probe records are under
`.analysis/paused-checkpoints/`; resume recipes and fixture source are still in
their original scratch directories. Older local notes can name deleted outputs
or archives. The target, tools and analyzer state were left intact.

Build the relevant recipe cold for a new acceptance comparison. Git carries
maintained source, canonical recipes, ledgers and documentation, not private
scratch or fixture records. Do not publish private artifacts with the handoff.
