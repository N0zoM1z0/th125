# TH125 technical reference

Current state and next work are in [RE_HANDOFF.md](RE_HANDOFF.md). Acceptance is
only `config/matches.csv` / `config/match-units.toml`; the generated summary is
[PROGRESS.md](PROGRESS.md). This file keeps durable target facts and an evidence
index, not a chronological list of changing totals.

Full previous research is preserved with
`git show 60ad237:docs/KNOWLEDGE_BASE.md`. Search that snapshot by the section
names below for detailed branch experiments. The full checkpoint history
through `2b80600` is in `git show 2b80600:docs/RE_HANDOFF.md`. Historical
runtime/cold measurements are not current-source comparisons; check their
recorded inputs before reuse. See the [handoff storage notes](RE_HANDOFF.md#private-storage-and-history)
for retired diagnostics.

## Target, compiler and comparison

- Japanese v1.00a: 743424 bytes, pinned SHA-256
  `4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
  Image base `0x400000`, entry `0x46D115`, linker 9.0.
- Rich records include normal and LTCG C++ inputs. VC9 RTM 15.00.21022.08 is
  pinned. TH12 supplies compiler/workflow hypotheses; TH095 supplies photo
  vocabulary. Neither supplies TH125 addresses, layouts or acceptance.
- A normal COFF match or a sufficient LTCG context does not recover the
  original TU partition, whole link, data placement or runnable product.
- Analyzer bodies can omit entries, unreachable alignment, jump tables and
  EH actions. Inventory includes CRT/library code and overlapping hypotheses.
- Use ordinary C++ and real caller/address-escape relationships. Do not infer
  extra API arguments from incidental EDX results or private LTCG registers.
  Small call graphs can incorrectly specialize real mode, object or pointer
  inputs. Equal lengths and matching support functions are insufficient.
- The EXE has no base-relocation directory. Target address-field review must
  decode absolute operands and direct calls; a large member displacement such
  as `[esi+0x4BD6A8]` is not an absolute address relocation.

## Shared roots and physical views

| Root | Observed storage |
| --- | --- |
| `0x4D0CD0` | `g_MainRuntime`; D3D device +8, flags +0x590, worker exit/active +0x7FC/+0x800, critical sections +0x810, depth bytes +0x930 |
| `0x4D0CB4` | `g_AnimationManager`; all animation partial views share this pointer |
| `0x4D0C50` | Task-manager pointer; tick/draw sentinel tasks and traversal state |
| `0x4B3058` | `g_GameState`, 0xC0 bytes; character +0x34, scene index +0x54, frames +0x68/+0x6C, four-byte-aligned double +0x8C, timer +0xA8, flags +0xBC |
| `0x4B6898` | `g_SceneController`; distinct from the photo scene index |
| `0x4B6778` / `0x4B6774` | Stage-script / replay owners, respectively |
| `0x4D091C` | Shared eight-byte text/message RNG state |
| `0x4D0910` | Message abort word |

GameState initial words +0x4C/+0x80 are one; other bytes are zero. Photo code
uses the same character and scene-index fields as player/scene code. Separate
`g_ActiveCharacter` and integer `g_CurrentScene` globals were removed.
Partial views establish observed offsets, not complete allocation sizes.

The stage timer is 0x14 bytes: previous/current/fraction/scale/flags at
0/4/8/C/10. `AdvanceStageTimer @ 0x463EC0` and addition `0x463E60` remain
nonexact; their exact callers do not grant them credit. Timer addition rounds
the scaled delta to float before adding it. `SetStageTimer` (`0x402CF0`) is
an accepted 59-byte owner (`set-stage-timer`).

## Interpolation, geometry and input

Vector/fog interpolation and their arithmetic helpers have complete accepted
recipes. Vector tween is 0x4C bytes with timer +0x30, duration +0x44 and mode
+0x48. Fog tween is 0x8C with timer +0x70, duration +0x84 and mode +0x88.
Fog mode 7 accumulates target into initial; mode 17 performs two distinct
accumulations. The second addition remains an actual out-of-line operator.

Easing `0x464440` owns 764 bytes, including the 16-entry table at `0x4646FC`.
Its original seven-byte inventory entry was incomplete. All local destinations
and 35 fields belong to acceptance. The caller-enforced mode domain is 0..15.

Angle constants are doubles containing float-rounded pi, two pi and negative
pi at `0x4A2798/0x4A2790/0x4A27D0`. Point/segment geometry preserves inclusive
bounds, collinear endpoint ordering and reuse of algorithm scratch. Independent
swap locals changed the segment helper's stack layout.

The two input systems are distinct. `UpdateInputRepeatState @ 0x465340` has
its held-copy array at +0x114 and held mask +0x22C. Menu input `0x40E170` uses
the 0x234-byte view at `0x4D8DA0`, with saved state +0x218 and counters
+0x94/+0x194. The photo camera reads that saved state directly (it is not a
separate camera input global), and the object is address-exposed. Held starts at eight; repeat starts at 26 then subtracts eight.
Released inputs retain cached counters.

SelectionCounter is 0xD8 bytes: index/previous/count at 0/4/8, history arrays
+0x0C/+0x4C, depth +0x8C, skipped indices +0x90, wrap +0xD0 and skipped count
+0xD4. The +4 word is the previous index, not opaque. Save saturates depth at
15; restore decrements before reading. Move can cycle forever when skipping
indices; do not invent an iteration limit. The bounded fixture classifies
12630 cycling states without executing them.

## Resources, archive and compression

Resource loading preserves disk/archive modes, allocation failures and the
native filename-search fallback. An ANM-only caller graph once specialized
it to 259 bytes; the complete accepted owner is 466. Original unchecked read
results and path quirks are retained.

Archive root `0x4D9478` holds entries/count/filename/stream at 0/4/8/C.
Entries have 16-byte stride, with name/offset/unpacked size at 0/4/8.
Packed size comes from the next entry. Read/Seek use virtual slots +8/+0x18.
Filename byte sum selects one of eight 12-byte cipher records at `0x4AD210`.
Scatter/gather retain partial blocks, odd bytes, evolving keys and limits.

The 8 KiB window at `0x4CE900` is shared by encoder and decoder. Decoding
starts its cursor at one, reads high bits first, and uses 13-bit offsets plus
four-bit lengths +3; zero offset terminates. Fetch-before-bound-check order
is observable. The tree base is `0x4B68F0`; root `0x4CE8F8` is sentinel node
8192's right field. Preserve this alias and adjacency to the window.
Search compares up to 18 wrapped bytes, keeps ties with >= and replaces a
full-length match. Tree operations intentionally write node zero's parent.

Encoder `0x44ADD0` owns 795 bytes and remains nonexact (last candidate 793).
Its real callers include `0x43BFC0` and best-shot save `0x43D550`; the replay
name does not imply exclusive replay use. Counted loops, bit-iterator scope,
normal-reset support and forced-inline delete trials did not close it.

## Source and evidence index

Paths below refer to local `.analysis/` evidence, which is not in Git.
Consult `handoff-evidence-status.json` after refreshing the local audit.
Matching recorded runtime hashes and a current cold producer are separate facts.

| Area / maintained source | Evidence directory or history section |
| --- | --- |
| Photo persistence, tasks, pixel storage / `PlayerPhoto*.cpp` | `player-photo-*`; history: “Photo persistence, sample data and scene queues” |
| Camera update/animations/charge/movement | `player-camera`, `player-camera-animations`, `player-camera-charge`, `player-camera-move`; corresponding history sections |
| Camera start/release/scoring/HUD photo/bonuses | `player-camera-start`, `player-camera-release*`, `player-camera-score*`, `player-camera-photo*`, `player-camera-bonuses*` |
| Camera target and enemy capture | `player-camera-target*`, `player-camera-enemy-capture*` |
| Photo update, actor tick and high enemy script | `player-photo-update/next.md`, `player-photo-update/enemy-frontier/` and its `high-dispatch/` recipes; see the current [handoff](RE_HANDOFF.md#primary-frontier-enemy-high-script) |
| Laser capture/nearby dispatch / `PlayerCameraLaser*.cpp` | `player-camera-laser-capture*`, `player-camera-laser-nearby*` |
| Bullet update, spawn, contact, bounds and scatter | `bullet-spawn/runtime-proof.json`, `bullet-update/frontier/next.md`, `bullet-transform/frontier/next.md` |
| Bullet reward pipeline | `reward-draw/runtime-proof.json`; native and authored dependency scope is recorded there |
| Reward lifecycle allocation and EH | `reward-lifecycle/`, `reward-lifecycle-context/`; history: “Reward lifecycle source” |
| Main VM draw and mode 6/7/8 | `animation-vm-draw*`, `animation-vm-mode6*`, `animation-vm-mode7*`, `animation-vm-mode8*` |
| Strip/fan submission | `animation-vm-vertices*` |
| Curved-laser ribbon/head | `laser-draw*` |
| Laser RTTI and capture/split / `CurvedLaserCapture.cpp` (nonexact) | `curved-laser-layout/`, `curved-laser-capture/`, `curved-laser-capture-runtime/` |
| BGM creation, lifecycle and playback | `vm-interrupt/`, `laser-manager/`, `bgm-runtime/` and `bgm-*-runtime/`; see handoff for exact versus diagnostic owners |
| VMs/documents/tasks/threads | history: “Animation documents, VMs and EH ownership”, “Tasks, threads, menus and player” |
| Scene/message/score work | history: “Scene timing and messages”, “Message rendering”, “Score data, lifetime and progress” |
| Parser/compiler tracing | `score-parser-c2/`, `c2-vc9-trace/`; [VC9_TRACE.md](VC9_TRACE.md) |
| TH12 structural leads | [TH12_REUSE.md](TH12_REUSE.md); leads are not exact credit |

## Bullet layouts and algorithms

| Root / field | Target fact |
| --- | --- |
| `0x4B677C` | Bullet-manager pointer; 2000 live slots plus sentinel |
| Manager +0x64 / +0x4FC0D8 | Pool / document; bullet stride 0xA34 |
| Manager +0x14/+0x2C/+0x5C | Six draw heads/tails / active count |
| Manager +0x44/+0x50 | Capture position / size |
| Bullet +0x508/+0x512 | Active transform flags / state |
| Bullet +0x518/+0x528 | Next draw / bucket index |
| Bullet +0x524/+0x52C | Transform index / eighteen 24-byte records |
| Bullet +0xA30 | Captured-next pointer |
| Sprite metadata stride 0x114 | Script +0, radius +0x104, despawn mode +0x10C |

Transform record payload precedes kind +0x10 and allow-while-active +0x14.
An inactive/already-active kind stops processing. A zero allow word blocks
while flags other than 0x400 are active. Kind 0x80000000 advances the cursor.
The full transform owner is 3284 bytes, including three pointer tables and a
64-byte index map; update is 3636 incl. 7/5-pointer tables. Neither is exact.
TH125 adds distinct angle sentinels, tween/movement commands and sprite-reset
dispatches; TH095 offsets, VC7.1 profiles and emission locals are not applicable.

| Maintained files | Complete responsibilities |
| --- | --- |
| `BulletTransform.cpp`, `BulletUpdate.cpp` | Whole program/state/capture/collision/VM paths; nonexact |
| `BulletMotion.cpp`, `BulletMotionExtra.cpp` | Acceleration/direction, reflection/bounce, wraps/tweens/waiting |
| `BulletBounds.cpp`, `BulletScatter.cpp`, `BulletScale.cpp` | Culling/wrap bounds, polar vector and RNG angle, scalar tween |
| `PlayerBulletContact.cpp`, `PlayerHit.cpp` | Contact hit/graze classification and nonexact hit reaction |
| `BulletSpawn.cpp` | Complete single/pattern spawning incl. all 9/7-pointer tables |
| `BulletCancel.cpp` | Seven despawn/capture/radial/rectangle/selection/proximity owners |
| `BulletCapture.cpp` | Full captured clear and retirement |
| `BulletManager.cpp` | Pool update, six stable buckets and registered callbacks |
| `BulletReward*.cpp` | Reward allocation, update, charge, draw and callbacks |

Maintain these target-specific behaviors:

- Extra displacement resets its timer on every active step; completion clears
  bits 0xA, retaining its own bit. Wrap counts decrement only after a crossing
  and the full-sprite outside check. `bounceSpeed` is not a radius.
  Delayed culling uses a top bound of −64, while wrap and explicit-margin
  checks use 0. All preserve inclusive outside edges and unordered behavior.
- `UpdateBullet` snapshots the despawn script before effect allocation.
  `SpawnSingleBullet` rounds the squared exclusion distance to float, not
  each coordinate delta. Do not move either read or narrowing point.
- Captured clear excludes states 0/3, flag 0x20 and cull delay. Its strict
  outside tests accept unordered bounds. Effect script is 0x62; sprite width
  selects actual 16/8/4-color palettes. A null sprite preserves default color.
  Captured-next clears before reward spawning; retirement invokes no callback.
- Manager update clears all six lists, calls per-bullet update unless scene
  bit 0x400 suppresses it, and enqueues retained bullets in pool order. It
  rereads bucket after old-tail publication, terminates next-draw, then ticks
  despawn time. Tick gates bits 1/4; draw gates bit 4 and traverses six buckets.
- Bullet draw publishes world offset 320/16, optional angle+pi/2 rotation and
  uniform scale, and reads next-draw after the renderer. Callback mutations
  of that link are observable.

Exact selectors include polar acceleration, top/bottom reflection, extra
displacement, capture restore, retirement and manager update/tick. Left/right
reflection were diagnostic-zero with attested anonymous pi literals, but lack
canonical unique symbol binding; no exact credit. Captured selection's six
publication-scheduling differences and manager draw's register differences are
parked. Use the manifest/ledgers for exact counts, not source-function totals.

## Rendering contracts

The historical rendering comparisons and fixture scopes are preserved in
`git show db908e1:docs/RE_HANDOFF.md`.
Do not shorten owners to decoded instructions: the main VM renderer includes
both 21/7-entry tables, mode six includes its four-entry table, and easing has
its 16-entry table. The executable has no relocation directory; review absolute
operands, call fields, jump tables, gaps, shared tails and EH separately.

Preserve these established behaviors:

- The dispatcher preserves integer leaf returns, except mode 17 intentionally
  wraps mode eight with camera begin/end and returns zero. Shape dispatch can
  change during state callbacks; late mode/colors/counts are re-read.
- Mode six projects before fog. Projection rejection leaves the quad unchanged;
  fog rejection keeps geometry writes. The denominator is current-camera
  `+0xFC - +0x100`; threshold and RGB come from fixed camera `0x4D0ED4`.
  The factor is `(fixedBegin-distance)/span`, not its negation. RGB fog values
  truncate before interpolation; alpha scales. Native projection stays external.
- Mode seven measures transformed vertex XYZ from the fixed camera. It uses
  current span and late packed RGB at +0x114, preserves selected alpha and keeps
  submitting at full fog. RGB floats do not get mode six's early truncation.
  RHW resets after submit. Its matrix helper adds cached X/Y but replaces Z.
- Mode eight preserves cached translation for anchor three. V alone does not
  invalidate the UV cache: the native U test is duplicated. XY is captured,
  while Z/sprite and final global stage-root writes have later reload points.
- Strip checks activity/visibility/primary alpha; retirement and secondary alpha
  do not add guards. Fan has no such leaf guard. Fan loads texture after state,
  flushes the current global manager and rechecks captured vertex mode late.
  Both submit unchanged buffer and unsigned count-minus-two, ignoring API failure.
- Curved ribbon emits two 28-byte vertices per 32-byte point. Preserve explicit
  pre-wrap and repeated bounded normalization, both +/-half-pi normals, white/RHW
  metadata and V endpoints. U narrows after wide reciprocal addition. X adds
  double 128 then 192; Y adds 16. Head writes VM origin +0x42C, not position +0x438.
  Reload point/count/manager state after submission. Replaced pages can be retired.

The rendering fixtures compare their stated allocated test buffers and API
payloads without masks. “Full view” means the seeded extent, not an inferred
full native class. Masked FP status/control and raw nonfinite fields are covered
where each proof says so. GPU output, arbitrary callbacks/programs, unmasked
exceptions, Windows parity and whole-product/link closure remain open.

## LaserCurveInf layout and capture

Target RTTI names `LaserCurveInf` and base `LaserDataInf`, with zero base
displacement.
The observed table starts at 0x49EF6C, with draw in slot 3 and capture in slot 6.
Allocation requests **0xFF8** in the native split path. Configuration is +0x454
(size 0x1E8), body/head VMs +0x63C/+0xAF8, buffers +0xFB4/+0xFB8, and the embedded
0x3C-byte action node starts +0xFBC. The drawing source deliberately uses only
its 0xFBC prefix. Original method signatures/class ABI/TU partition remain open.

Capture/split `0x427350` is authored in `src/CurvedLaserCapture.cpp` but is not
byte-exact. It marks point hits in a byte mask, spawns effects for hit points
whose original index is divisible by three, trims the leading markers/time
and creates new curves for long remaining runs. Point storage is not moved
during that trim. The split path publishes links and count before virtual
initialization, then reloads the manager. See the archived handoff for
observed offsets and cautions about analyzer prototypes.

The base timer starts at +0x3C; +0x40 is its current age, used as the
head-render gate and named `headThreshold` in the drawing-only view.

The main manager root is 0x4B68A4. Existing capture/nearby dispatch uses its head
at +0x18; the split path uses tail/count/next ID at +0x464/+0x468/+0x46C.
These accesses are observed; do not infer a complete manager class from them.

## Evidence and storage rules

`handoff-evidence-status.json` audits canonical receipts and explicitly recorded
runtime input hashes. It does not infer unlisted dependencies. Historical proofs
remain useful records but are not current-source passes. See the
[handoff storage notes](RE_HANDOFF.md#private-storage-and-history) for archive
locations, the inventory and restore instructions. A new comparison requires
a fresh build from the relevant recipe, not merely an extracted artifact.

Keep register/pixel-order experiments parked unless new genuine caller/type
or compiler evidence justifies reopening them. Do not introduce fictional ABIs,
raw code bytes, inert padding, relocation masks or reduced owner extents.
