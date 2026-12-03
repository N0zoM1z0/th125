# TH125 handoff

Latest source frontier: camera update, animation update and charging in
`PlayerCameraUpdate.cpp`, `PlayerCameraAnimations.cpp`, `PlayerCameraCharge.cpp`,
`PlayerCameraMove.cpp`, `PlayerCameraShotStart.cpp` and
`PlayerCameraShotRelease.cpp`, `PlayerCameraShotScore.cpp` and
`PlayerCameraPhoto.cpp`, `PlayerCameraPhotoBonuses.cpp`, `PlayerCameraTarget.cpp`,
`PlayerCameraEnemyCapture.cpp`, `PlayerCameraLaserCapture.cpp` and
`PlayerCameraLaserNearby.cpp`, `PlayerPhotoUpdate.cpp`, `PlayerPhotoLifecycle.cpp`,
`PlayerPhotoStorage.cpp`, `PlayerPhotoTasks.cpp`, `PlayerPhotoDraw.cpp`,
`PhotoFrameRectangle.cpp`, `AnimationVmDraw.cpp`, `AnimationVmMode8.cpp`,
`AnimationVmMode6.cpp`, `AnimationVmMode7.cpp`, `AnimationVertexDraw.cpp` and
`CurvedLaserDraw.cpp`.
The lifecycle create owner remains accepted and its runtime proof is current. Read [AGENTS.md](../AGENTS.md) first.
The operator prioritizes origin/boundary review and substantial TH095-family
owners. Register/pixel/local-order grinding is parked.

## Authoritative state

| Item | Current state |
| --- | ---: |
| Complete exact owners | **120** |
| Compared owner bytes / bound fields | **28006 / 951** |
| Origin and boundary reviewed | **277 / 2056 provisional candidates (13.47%)** |
| Retained manifest-linked producer families | **70**, all receipts current |
| Runtime proof records | **92 recorded-hash current / 25 historical** |

Acceptance is defined by `config/matches.csv` and `config/match-units.toml`;
reviewed extents/origins are in their separate CSVs. Source-function counts,
structural scans, support matches and runtime tests are not exact coverage.
The authored-code denominator, original TU/link partition, full executable,
data placement and whole-game fidelity remain open.

The selected Japanese executable is 743424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
Use VC9 RTM, TH125's own prefix/lock, CPU 5 and bounded jobs. No REA, original
file/code writes, shared-tool mutation, unrelated Wine servers or pushes.
Local English commits use `gpt-6.1-sol: ...`.

## Current source and evidence

All candidate measurements below describe their retained comparison context,
not original whole-link recovery. Useful details live in
[KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).

| Area | Complete comparison / status | Local evidence |
| --- | --- | --- |
| Reward draw `0x41F850` | 380 target /269 source; 12 bound fields, 369 differences; two source FindVm calls versus native inline lookup | `.analysis/reward-draw/` |
| Reward tick callback `0x41F9D0` | 46 /40, two fields, 46 differences; nonexact | Same |
| Reward draw callback `0x41FA00` | **25 bytes /two fields exact**; cold replay +8 Oracle controls | Same, `draw-bullet-reward-callback` |
| Reward update `0x41F3E0` | 1134 /1020, 40 fields, 1022 differences; nonexact | `.analysis/reward-update/` |
| Charge `0x41EFF0` | **57 bytes /one field exact**; cold primary +8 controls | Same, `add-bullet-reward-charge` |
| Reward allocation `0x41FA20` | Recorded earlier primary 464 /457, 406 differences; 15 symbol fields +one diagnostic-only anonymous pi literal | `.analysis/bullet-reward/`; that old receipt is historical after view changes |
| Bullet manager update/tick | **283 /six fields** and **40 /two fields exact** | `.analysis/bullet-manager/`, manifest recipes |
| Bullet manager bucket/draw callback | Recorded 194 /193, 158 differences; 44 /44, two differences; parked | Same |
| Bullet state/program | Full 3636/3284-byte owners authored; nonexact, including all tables | `.analysis/bullet-update/`, `.analysis/bullet-transform/`; old proof hashes are historical |
| Motion/spawn/cancellation/capture | Whole owners authored; polar/top/bottom/extra-displacement/restore/retirement exact; remaining candidates explicit in ledgers | `.analysis/bullet-*`; latest cumulative runtime refresh below |

Latest cumulative proof: **`.analysis/reward-draw/runtime-proof.json`**.
Its recorded input hashes are current. It includes:

- **5760** reward-draw/callback cases, **59016** original D3D events,
  **1872** renderer-driven manager/player swaps, two 65-page animation managers,
  full reward/player/quad/submission bytes and every trace payload byte.
- **1152** reward tick scene-gate/real-update cases; **7200** reward updates,
  including all-200 pickup batches; **972** direct charge cases. Three x87
  precisions/four rounding modes, masked FP exceptions.
- **2304** allocations, **1344** captured clears, **28** retirements,
  **17640** motion, **37500** extra-motion, **3528** cancellation,
  **37278** per-bullet updates, **2100** spawns and **2124** bullet-manager cases
  (including **864** draw cases /9030 D3D events).

Real original normalization, VM pool/initialization/registry/interpreter and
renderer/geometry/submit/flush dependencies run where described. Renderer
mode two, null/busy/future scripts and explicit bounded callback domains are
covered; arbitrary ANM opcodes, all renderer modes, actual GPU output and
Windows/Wine parity are not established. Proof scope is narrower than the goal.

Do not use old recorded successes as current-source passes. The current
read-only audit is `.analysis/handoff-evidence-status.json`; the old Web audit
is renamed `handoff-evidence-status-web.json`. One hundred seventeen retained proof records
have **92 matching explicit hash sets, 25 changed-input histories, zero missing
recorded files**. Hash lists do not cover unlisted transitive inputs. The stale
standalone bullet proofs are superseded in scope by the latest cumulative
fixture; old menu/player/scene/photo proofs still retain their original limits.

## Reward lifecycle checkpoint

The four real entries below have complete origin/boundary review, including
all branches, returns, following gaps and both EH graphs. All now have source
in `BulletRewardLifecycle.cpp`; create is accepted after selective cold replay
and eight Oracle controls. Other complete candidates remain nonexact.

| Owner | Entry / bytes | Target behavior |
| --- | --- | --- |
| Initialize | `0x41F0D0` /209 | Register tasks at priorities 0x18/0x1B, publish pointers/count zero/charge scale one |
| Destroy storage | `0x41F1B0` /276 | Remove tasks under critical section zero, clear global, destroy 200 items |
| Create (exact) | `0x41F2D0` /198 | Allocate 0x3DEC8, construct 200 items, clear full storage, set flag two/global, initialize; failure cleanup |
| Global delete | `0x41F3C0` /28 | Guard global, destroy, free |

Current candidate comparisons are in `.analysis/reward-lifecycle/comparison.json`.
Initialize is 209/209 bytes with 55 differences; destroy 276/276 with four
ECX/EDX transfer differences; create 198/198 with zero; delete 28/29 with 28.
All primary fields are bound. Both EH handlers/FuncInfo/unwind maps/actions
also compare completely after exhaustive symbol binding; see
`.analysis/reward-lifecycle/eh-review.json`.

Lifecycle runtime proof is `.analysis/reward-lifecycle/runtime-proof.json`: 768
paired item-construction/initialize/create/destroy/delete/null-delete cases. It
compares the full deterministic 1 MiB allocation arena, complete task-manager
storage, allocation/free trace and critical depth, with 200-item buffers, eight
initial patterns, lock on/off and eight task modes. Native array helpers and
CRT system-heap/new/delete/free run. Original code is mapped read-only at its
preferred base, with only IAT data rebound. Source allocation/free seams use
the original CRT; HeapAlloc/HeapFree are instrumented. Callback addresses are
canonicalized, never executed. Allocation failure, throwing unwind, concurrent
tasks and whole-game behavior remain open; runtime passes give no exact credit.

Start with `.analysis/reward-draw/lifecycle-boundaries.json`,
`lifecycle-xrefs.txt` and the address-named disassemblies. Destroy's handler /
FuncInfo /action are `0x495B1C/0x4AA50C/0x495B00`; create's are
`0x495E3B/0x4AA754/0x495E30`. Both one-state unwind maps and cleanup actions
were inspected. Item constructor `0x41F080` calls exact VM constructor
`0x403240` and clears timer flag one. Item destructor `0x41F0A0` frees
ownedBuffer +0x480. Preserve target allocation-null/failure behavior.
Unreferenced `0x41F3A0` remains provisional; do not count decoded dead code.

Adding the real task-dispatch/thread callers in an independent diagnostic
(`.analysis/reward-lifecycle-context/`) leaves all four comparisons unchanged.
Keep lifecycle register scheduling parked. Player camera update `0x437260`
now has complete source in `PlayerCameraUpdate.cpp`: 3656 target /3544 source
bytes, all 164 fields bound, 3336 differences, including its full five-way
table. It remains nonexact. Evidence and the fresh decompile
are in `.analysis/player-camera/`; target disassembly is
`.analysis/review-437260.asm` (the old reuse decompile lacks this owner).
Recorded proof `.analysis/player-camera/runtime-proof.json` passed 5712 paired
cases across three x87 precisions/four rounding modes, using real original
VM/registry/null-script interpreter, geometry, charge/move/shot/animation,
timer, sound and math dependencies. Full players, animation/bullet managers,
HUD, enemies, scene, stage, document, globals and empty laser root compare.
Independent radius/charge/input/frame/rotation banks exposed and fixed the
inclusive native radius thresholds: >=48 subtracts one; otherwise >=44 adds
one. Release/exhaustion cover empty projectile lists with the HUD busy gate;
photo resource creation, live projectile capture, arbitrary scripts, special
FP values, callbacks and pointer swaps remain unproved. No existing exact
selector depends on the camera source; no unrelated replay was needed.

Camera animation update `0x4380B0` now has complete source in
`PlayerCameraAnimations.cpp`. Its 628-byte owner includes the final interpreter
tail jump; all 156 instruction starts were queried, with one observed external
entry call and no external interior references. No tables or EH. Cold primary
comparison: 628 target /688 source bytes, 26 fields bound, 640 differences;
nonexact. The independent producer also includes real source VM lookup and
the camera caller. The combined proof
`.analysis/player-camera-animations/runtime-proof.json` passed **8784** paired
cases: the 5712 camera cases plus 3072 direct animation cases. Camera caller,
animation update and VM lookup all use authored source; full storage and every
interrupt callback payload compare. Direct cases include digit boundaries,
missing/aliased IDs, and callbacks changing charge/center/HUD flags after
position capture. The older 5712-case proof uses the native
animation helper. Both retain null scripts, finite input values and the earlier
empty-projectile/busy-HUD release scope; arbitrary programs, player-pointer
swaps, GPU output and whole-game proof remain open. No exact selectors depend
on the new file.

Camera charging `0x439DC0` now has complete source in `PlayerCameraCharge.cpp`.
Its 867-byte boundary, all 206 instruction starts, 31 internal jumps, three
returns and following gap are reviewed; no tables, EH or observed external
interior references. Cold primary: 867 target /828 source bytes, 40 fields
bound, 761 differences. Source generic animation creation inlines in this
`/Ob2` producer; it remains nonexact. The recorded cumulative proof is
`.analysis/player-camera-charge/runtime-proof.json`: **18000** paired cases in
three 6000-case precision shards, including **9216** direct charge cases. It
runs authored charge, camera/animation/lookup, generic creation (flags zero/one)
and registration. Direct cases add five/60/70-frame boundaries, four time
scales, signed ready-timer parity, suppression, full-charge clamp and real
critical-section nine on/off. Full storage and prior callback payloads compare.
These older camera proofs retain their original dependency scope. Earlier null-script/finite-input, empty-world
release and GPU/program/pointer-swap limits still apply. No exact selector
includes the new file, so no unrelated cold replay was required.

Camera movement `0x438550` now has complete source in `PlayerCameraMove.cpp`.
Its 1698-byte boundary, 480 instruction starts, 41 internal branches, sole RET
and gap are reviewed, with no local table/EH or observed external interior
references. The separate 72-byte direction table also compares equal. Cold
`/Ob1` primary: 1698 target /1577 source bytes, 41 fields bound and 1635
differences; `/Ob2` inlined ten real VM-lookup calls and is retained only as a
negative diagnostic. No exact credit. The recorded proof is
`.analysis/player-camera-move/runtime-proof.json`: **13248** paired cases in
six 2208-case math/precision shards. Legacy and SSE2 pinned-CRT sin/cos paths
both run under all three x87 precisions/four rounding modes. Each math path
compares 6144 direct movement cases (all input masks, two character speeds,
bounds/extents/angles/charge and missing/aliased IDs) plus only the 480 affected
state-one/release/exhaust callers. Full storage compared in that recorded run.
The unchanged 18000-case proof is retained, not replayed. Finite-value,
null-script, empty-projectile/busy-HUD, GPU and player-pointer-swap limits
remain. Exact selectors are unaffected.

Camera shot start `0x4383D0` now has complete source in
`PlayerCameraShotStart.cpp`. Its 380-byte boundary includes the successful
final HUD-notification jump to `0x432A50` and inactive RET. All 111 instruction
starts/five internal branches and four following INT3 bytes are reviewed;
Ghidra observes one external entry call and no external interior references.
Cold `/Ob1` primary: 380 target /344 source bytes, all 20 address fields bound
with matching external multiplicities, 355 differences. No tables/EH and no
exact credit. The independent producer includes authored camera, animation,
charge, VM lookup, generic creation and retirement. No exact selector depends
on the new file. Evidence: `.analysis/player-camera-start/`; its focused
runtime proof passed **7776 paired cases** in three 2592-case precision shards,
with all four rounding modes: 4608 direct start cases and 3168 affected
state-zero/three/radius/input/charge cases. Authored retirement and generic
creation/registration run alongside the camera family. State guards, lazy timer
initialization/preservation, missing/aliased ready IDs, child retirement modes,
scene sound gate, busy documents, critical section nine and HUD callbacks after
cleanup all compare with complete storage/trace bytes. Null scripts, finite
values, GPU/program/pointer-swap limits remain; no exact credit. The five older camera proof hash sets are now historical because the shared
release declaration was corrected from void to unsigned int. Their original
runs remain evidence for their recorded sources and dependency scopes.

Camera release `0x438C00` and exhaustion `0x438FF0` have complete source in
`PlayerCameraShotRelease.cpp`. All 272/75 instruction starts, 19/two internal
branches, release RET4 and exhaustion sound-stop tail JMP are reviewed; gaps
are three/six INT3 bytes. No tables/EH or observed external interior references.
Cold `/Ob1` primary comparisons: **1005 target /902 source bytes, 45 bound
fields, 953 differences** and **298 /292, 12 fields, 287 differences**. Both
remain nonexact. Release returns flags & 1; the shared declaration is corrected.
`PlayerCameraShotResult.hpp` contains the observed 0x60-byte score payload and
ordinary dependency declarations. No exact manifest selector depends on these
changes, so unrelated cold replay was unnecessary.

Recorded proofs are `.analysis/player-camera-release/runtime-proof.json`
(**19392** pairs) and `.analysis/player-camera-release-callback/runtime-proof.json`
(**3840** pairs). These two records are historical after scoring output/prototype corrections. Base scope is 15360 direct
release, 3072 exhaustion and 960 affected state-one caller cases. Three x87
precisions/four rounding modes run in fresh processes; source movement in the
callers covers legacy/SSE2 CRT math. Full HUD arguments/96-byte report, return,
0x214-byte native CRT thread record and complete world storage compare. Real
scoring, laser/enemy/bullet selection and HUD submission dependencies run.
HUD busy excludes photo resources/GPU; base projectile lists are empty.

The callback proof adds actual laser-vtable counting/capture callbacks mutating
angle, center, extent and blocked state, successful continuation below limit two
and exact charge-exhaustion values. Original freezes the selection angle before
laser dispatch and reuses it for laser/enemy/bullet selection. A retained
pre-fix object fails the first case (native enemy angle zero, old source 0.375);
source now preserves the snapshot. Real enemy/bullet entry angles, full laser
trace and HUD packet compare without masks. Observers guard isolated fixture
data pages at native integer-load entries; original code stays read-only.

The fixture initializes real native CRT TLS/GetLastError/SetLastError imports.
An earlier low-address fault was its unbound import hint. A dirty-stack mixed-FP
run also exposed native score evaluating an uninitialized target-position
temporary on a miss before discarding the angle, producing stack-dependent
errno. Mode-isolated passes do not close arbitrary caller-stack/errno or
whole-game fidelity; no TLS field is masked. Keep this finding for scoring.
Five older camera proofs are historical after the corrected shared declaration.

Scoring `0x439120` now has complete source in `PlayerCameraShotScore.cpp`.
Boundary review covers 2627 bytes, all 744 instruction starts, 114 internal
branches, both RET8 exits with EAX zero and 13 following INT3 bytes. No tables,
shared tails/EH or observed external interior references. Cold `/Ob1` primary:
2627 target /2221 source bytes, all 83 source address fields bound, 2534
differences. It remains nonexact. The output view now names its observed
integer bonuses/float multipliers; the target query declaration correctly uses
float distance/health and vector position/size outputs. Scoring's return is
zero, with a corrected int declaration. No exact selector depends on the edits.
Current proofs are `.analysis/player-camera-score/runtime-proof.json`
(**28608** pairs, 24 math/precision/rounding shards) and
`.analysis/player-camera-score-callback/runtime-proof.json` (**3840** pairs,
twelve precision/rounding shards). Their recorded hashes are current. The first
adds **9216** direct score cases to the 19392 affected release/exhaust/caller
cases. Both legacy/SSE2 CRT math paths run. Real hit targets, registered
VM/sprites, up to 700 captured bullets, lifetime/speed thresholds, signed point
values, clear/blocked target geometry, all seven color groups, 19/20/99/100/101
counts, nearby thresholds and character/health/distance/angle multipliers are
covered. Full 96-byte report/return, restored bullets, CRT TLS and all world
buffers compare. The callback proof now runs authored scoring too, retaining
actual laser-vtable mutations, frozen enemy/bullet angles and full HUD packets.
These tests retain finite/null-script inputs, process-isolated FP modes and
busy-HUD exclusion of photo/GPU resources. Arbitrary dirty-stack miss errno and
whole-product fidelity remain open. The two prior shot proofs remain historical.
All evidence is in `.analysis/player-camera-score/` and its callback sibling.

HUD photo submission `0x4332D0` now has complete source in
`PlayerCameraPhoto.cpp`. Review covers all 1716 bytes/466 instructions, 32
internal branches, busy-minus-one/successful-zero RET28 exits and 12 following
INT3 bytes. No tables, shared tails/EH or observed external interior xrefs;
three observed entry calls are the release/exhaust paths. Cold `/Ob1` primary:
1716 target /1699 source bytes, 13 bound fields, 1594 differences. Native has
two extra static ftol call sites for discarded inner-corner conversions; no
inert conversions were added. No exact credit or affected exact selector.
Current proofs are `.analysis/player-camera-photo/runtime-proof.json`
(**37824** pairs, 24 math/precision/rounding shards) and its
`player-camera-photo-callback` sibling (**3840** pairs, twelve shards). All
recorded hashes are current. Base scope is **18432** direct photo cases plus
19392 affected release/exhaust/state-one cases; the unchanged 9216 direct-score
bank was retained without replay. Both legacy/SSE2 CRT math paths run. Tests
cover busy rejection with nullable reports, rotated/odd/zero/negative dimensions,
corner ties,
all eleven slots, report copies overlapping by -4/zero/+4 bytes, real bonus/text/
embedded-VM creation and both HUD callbacks. First callbacks can swap the global
HUD; second callbacks and pending-interrupt stores retain the captured HUD.
Full geometry, records/packets, debug-text queue, CRT TLS/locks, deterministic
native-heap bytes/trace and world buffers compare without masks.

The actual `0x433C20` bonus dependency runs. Its numeric formatting requires
real native CRT TLS/locks, charset/atomic imports and `__cfltcvt_init` at 0x48C993;
only fixture data/IAT bindings are initialized. A bounded success-heap adapter
supplies deterministic storage. No original code is patched. A private mutant
that reloads the global HUD before the second callback fails the first selected
case; the regression detector is active. Finite/null-script inputs, fresh FP
modes, arbitrary dirty-stack miss errno, real GPU/pixel/resource creation and
complete FP-exception behavior retain their explicit limits.

A shared rotation helper returning pixel coordinates was also cold-compared:
1699 bytes/13 fields/1555 differences, still missing the same two native cast
sites. It only changes scheduling and was not promoted. Evidence for production,
controls and the negative hypothesis is under `.analysis/player-camera-photo/`
and its callback/control siblings. No exact credit.

Trig binding review establishes `__CIsin=0x48D110` (FSIN at 0x48D17D) and
`__CIcos=0x48D240` (FCOS at 0x48D2AD). The retained historical movement comparator
had these names reversed; its diagnostic bindings are corrected. Full-span
movement differences stay 1635, with 41 fields bound. Production/runtime source
is unchanged and no cold replay or exact acceptance used this retained context.

Bonus display `0x433C20` now has complete source in
`PlayerCameraPhotoBonuses.cpp`. The existing 6340-byte boundary was rechecked:
1428 instructions, 89 local branches, sole RET8, twelve following INT3 and nine
observed external entry calls, with no interior references/tables/EH. Cold
`/Ob1` primary is **6340 target /6464 source bytes**, **238 bound fields** and
**6192 differences**. Native has 28 additional global debug-manager references;
all source relocations are bound and the complete span compares. No exact
credit. No accepted selector depends on the new file.

The 29 conditional rows include static registered VMs, animated embedded VMs,
base/total scores, fixed/color/nearby/direction/clear bonuses and six multiplier
labels. Source preserves row/layer ordering, original-HUD text-ID ownership,
live HUD reloads, signed values, float-rounded 1.2 constant and final text defaults.
Native's `0x8000` row passes **integer zero** to `*%2.2f`, leaving the high double
word in unspecified caller-stack storage. The source retains this invalid
variadic call; arbitrary-stack text/errno/floating behavior is unproved.

Current proof `.analysis/player-camera-bonuses/runtime-proof.json` passes
**62400 paired cases** in 24 fresh math/precision/rounding shards: **24576** direct
bonus, **18432** direct photo and **19392** release/exhaust/state-one callers.
Both CRT math paths run, with all three x87 precisions/four rounding modes.
Direct bonus coverage includes all 29 rows, zero/all flags, signed values,
float/signed-zero multipliers, queue counts zero/319/320, ID wrap and inherited/
restored text defaults. Complete HUD/VM/queue/CRT TLS/locks/heap/trace/world bytes
compare without masks. All recorded hashes are current.

Static VM creation requires the fixture's real future-time ANM script 0x26 and
a nonbusy document; a null script makes the original helper dereference a null
VM document. Animated cases include null/future/busy scripts. Native pool/
registry/interpreter/sprite/formatter/Add bodies run; ordinary-ABI fixture
adapters do not patch original instructions. The `0x8000` invalid vararg passes
only on the tested caller stacks, not arbitrary stack contents. A private source
mutant reversing static/animated selection fails source case 33 on full manager
storage; the regression detector is active. Tests retain finite inputs; arbitrary
ANM programs, dirty-stack scoring errno, full FP exceptions, real GPU/pixel/resource
creation and whole-product fidelity remain open. Evidence and control
are in `.analysis/player-camera-bonuses/` and its control sibling.

Target query `0x439B70` now has complete source in `PlayerCameraTarget.cpp`.
Review covers all 589 bytes/162 instructions, 20 local branches, sole RET16 and
three following INT3 bytes. Five observed external entry calls, no interior
references, tables, tails or EH. Cold `/Ob1` primary: **589 target /562 source
bytes**, all **12 fields bound**, **565 differences**. Native has one additional
global animation-manager load; it remains nonexact. No accepted exact selector
depends on the new file or needs replay.

The captured eight-slot target list is scanned in order, suppressing flags 0x20
and 0x1000, outside-field positions and misses against a radius-eight circle.
Distance is the minimum (initial 998001), health the maximum positive ratio,
while position and width/height come from the last hit; these outputs need not
refer to the same enemy. Misses leave vector outputs untouched, and size Z is
never written. Both VM lookups and missing-ID clears remain; invalid live IDs
still lead to the native null dereference. Float squared-distance/sqrt/ratio
stores and the original repeated health query are preserved.

Current proofs pass **60480** paired cases: `.analysis/player-camera-target/`
contains **56256** in 24 math/precision/rounding shards (27648 direct query,
9216 direct score and 19392 affected release/exhaust/state-one callers); its
callback sibling adds **3840** in twelve shards and aggregation sibling **384**
in 24 shards. All recorded hashes are current. Both CRT math paths and every
x87 precision/rounding pair run in fresh processes; laser callbacks retain the
prior legacy-math domain. Unchanged direct bonus/photo proofs were not replayed.

Coverage includes all 256 presence masks, all sixteen null-output masks,
field/suppression/rotated/zero/negative-extent geometry, signed/large/zero health
denominators, duplicate targets, and outputs aliasing each other or camera/enemy
positions. The small aggregation proof rotates finite health maxima across all
eight targets and reverses scan order, distinguishing nearest/highest-health/
last-hit enemies. Full results, eight enemy buffers, VM/world storage and native
CRT TLS/locks/heap/trace compare without masks. Real field/frame/health/sqrt
bodies and authored VM lookup run. A source mutant keeping the first hit's
position fails source case 37; the detector exercises the final-position rule.
Evidence and controls are retained under `.analysis/player-camera-target*`.
Tests use valid live sprite IDs and bounded initialized inputs. Arbitrary dirty-
stack scoring errno, complete FP exceptions, arbitrary ANM programs and whole-
game/GPU fidelity remain open.

Enemy photo selection `0x4129C0` has complete source in
`PlayerCameraEnemyCapture.cpp`. The 641-byte owner includes all 178 instructions,
22 internal branches, both RET16 exits, its compiler loop alignment and fifteen
following INT3. One observed external entry call from release, no interior
references/tables/tails/EH. Cold `/Ob1` primary: **641 target /623 source bytes**,
all **14 fields bound**, **560 differences**. Native has one additional global
animation-manager load. This remains nonexact; no accepted selector is affected.

The function counts photo hits and accumulates manager+0x20 points; it does not
remove enemies. It saves each next node before processing. A sprite overlap
against the current target sets blocked before the rotated circle/frame test.
Six real VM queries, first-miss ID clear, float-rounded 0.75 sprite dimensions,
captured/reloaded manager pointers and post-block flags/points are preserved.
Count exclusion flags and point accumulation are independent: every circle hit
adds enemy+0x3A78 points, including enemies excluded from the count.

Current proofs pass **51648** paired cases: main
`.analysis/player-camera-enemy-capture/runtime-proof.json` has **47040** in 24
math/precision/rounding shards (27648 direct selection, 3072 live release,
15360 existing release and 960 affected state-one callers); callback sibling
adds **3840** in twelve legacy-math shards, alias sibling **768** in 24 shards.
Both CRT math modes and every x87 precision/rounding pair run in fresh processes.
All recorded hashes are current. Standalone score/target/photo/bonus and unrelated
exhaustion banks were retained without replay.

Coverage includes all 256 semantic flag combinations, missing enemy VM/target/
sprite gates, preset blocking, rotated/boundary/negative geometry, duplicates,
up to 64 linked enemies and live release integration. Guaranteed-overlap alias
cases cover post-block photo-point reads, flag writes and point accumulators
which close/reopen the block gate. Full 65 enemy buffers, links, points/blocked/
returns, VM/world buffers and native CRT TLS/locks/heap/trace compare without
masks. Actual AABB/circle helpers and authored VM lookup run. Original laser
callbacks exercise frozen selection angles with the complete authored selection
owner; fixture-only symbol renaming observes ordinary-ABI arguments, while a
native isolated data guard observes the original entry. No original code patch.
A private source mutant omitting flag-0x20 enemies' points fails source case five
on manager+0x20, confirming independent count/points semantics are exercised.
Evidence and controls are in `.analysis/player-camera-enemy-capture*`. The deep
sprite path requires valid target VMs/sprites. Bounded/null-script data,
arbitrary dirty-stack score errno, full FP exceptions, arbitrary programs,
real GPU/photo resources and whole-game fidelity retain their limits.

Laser photo selection `0x420620` is now **exact** in
`PlayerCameraLaserCapture.cpp`: complete **136-byte** cold `/Ob1` primary,
its sole global address field resolved, selective replay plus **eight Oracle
positive/negative controls** pass. Review covers all 46 instructions, four
internal branches, sole RET8, eight following INT3 and the release entry call;
no interior references, tables, shared tails or EH. The new manifest selector
is `capture-player-camera-lasers`; unrelated selectors were not replayed.

The manager head is captured before points reset and geometry copies. Each next
pointer is saved before the state/active gate and genuine thiscall vtable slot
eight, passing original vector pointers, angle, fixed flags one/one and blocked.
The count sums callback returns; points remain callback-owned after reset.
Initial scalar coordinate assignments generated 24 differing x87-copy bytes.
Natural vector assignments emit the native integer copies and recover all bytes
without padding, code patching or register/ABI tricks. C++ vtable views describe
the real member-call ABI and do not invent unused method implementations.

Current runtime proofs pass **35520** paired cases: main
`.analysis/player-camera-laser-capture/runtime-proof.json` has **31680** in 24
math/precision/rounding shards (12288 direct, 3072 live release, 15360 existing
release and 960 state-one callers); callback sibling adds **3840** in twelve
legacy-math shards. All hashes are current. Both CRT math modes and every x87
precision/rounding pair run in fresh processes. Unchanged standalone camera
helpers, target/scoring/photo/bonus/enemy selection and exhaustion banks were
retained without replay.

Real fixture thiscall member callbacks cover empty/single/64-node lists,
state/active bytes, overlapping geometry, signaling/quiet NaN payloads, infinity,
subnormal and signed-zero copies, nullable/aliased blocked outputs, current/future
next/state/vtable mutations, captured heads, global-manager swaps, argument writes,
signed/zero callback returns and point/count independence. Current-node data pages
become NOACCESS inside selected callbacks and are restored only after traversal;
full node pages, both managers, callback payloads, VM/world/CRT TLS/locks/heap bytes
compare without masks. Existing real laser mutations now run the authored laser
dispatch too. Two private source controls fail: scalar float copies alter a
signaling NaN at case 16, and post-call next reads truncate traversal at case 81.
No original instruction is patched. Evidence/controls are retained under
`.analysis/player-camera-laser-*`. Full FP-exception equivalence, arbitrary
callback programs/ANM, dirty-stack scoring errno, Windows/GPU/resource and
whole-product fidelity retain their limits.

The exact producer includes the authored camera/shot/target/photo/bonus/enemy,
lookup/creation/retire and probe context. Changes to these selected sources or
quoted headers now affect `capture-player-camera-lasers`; derive selectors from
`linked_receipt.contract` and replay it explicitly. Older no-consumer camera notes
predate this new accepted context. Exactness still does not establish original
TU/link partition or whole-product closure.

Nearby laser points `0x4207C0` are now **exact** in
`PlayerCameraLaserNearby.cpp`: complete **56-byte** cold primary, sole global
field resolved, selective replay and **eight Oracle controls** pass. Review
covers all 25 instructions, three branches, RET4, eight following INT3 and the
release entry call, without tables/tails/EH or interior entries. Selector is
`count-nearby-camera-laser-points`. The source is independent of the accepted
capture recipe, so no existing exact selector needed replay.

The owner captures head and each next node before genuine thiscall vtable slot
ten. It skips only state one, delegates even with active byte zero, sums signed
callback returns, and does not reset/write manager points or geometry.

Current proofs pass **6912** pairs: **3072** direct nearby cases in 24 fresh
math/precision/rounding shards and **3840** real release-callback cases in twelve
legacy-math shards. Full manager/node/callback/world/CRT buffers compare without
masks. Cases include active-zero delegation, original position/radius payloads,
preexisting points/geometry, future/current links/state/vtable changes, root/head
swaps, bounded revisits, signed returns and retired current-node NOACCESS pages.
The source capture loop is retained unchanged; unrelated banks were not replayed.
A private active-gate mutant fails case 25, so nearby and capture eligibility
remain distinct. All hashes are current. Evidence/controls are in
`.analysis/player-camera-laser-nearby*`. This bounded callback/finite-radius
proof includes raw nonfinite position bits; full FP exceptions, arbitrary
callback/programs, dirty-stack scoring errno and Windows/GPU/product closure
remain open. Future selected camera inputs now affect both accepted contexts;
derive consumers rather than relying on earlier no-consumer notes.

Photo update `0x430AD0` has complete source in `PlayerPhotoUpdate.cpp`.
Fresh review covers all **8051 bytes /2169 instructions /241 local branches**,
sole RET4, thirteen following INT3 and one external entry call, without observed
interior entries/tables/tails/EH. Cold `/Ob1` primary: **8051 target /6545 source
bytes**, all **112 fields bound**, **7660 differences**; nonexact. The whole
crop/copy queue, VM/resource creation, best-shot metadata/comments, both pixel
paths and bonus/animation tail are authored. Exact producers have no new-file/
header consumer; no unrelated replay ran. Evidence is `.analysis/` below.

Six current proof records total **61440** paired calls. All cover three x87
precisions/four rounding modes, comparing complete buffers and trace payloads
without masks or original instruction writes. The first five use twelve modes
within a process; indicators use six fresh math/precision processes.

| Proof directory | Pairs | Scope |
| --- | ---: | --- |
| `player-photo-update` | 6144 | Idle/ordinary busy, unsuccessful frame one/ten/thirty-five; all 30 bonus VMs, text IDs/fallback, alpha and visibility |
| `player-photo-update-capture` | 12288 | Successful frame one; real native geometry, all sixteen copy-slot masks, sixteen positions, four rotations, eleven slots, odd/zero/negative sizes and empty intersections |
| `player-photo-update-pixels` | 6144 | Failed-photo phase two; actual VM pool/registry/reset and sprite/stop program, genuine fixture COM, padded two/four-byte pixels, all side masks, straight/rotated borders and ignored HRESULT failures |
| `player-photo-update-metadata` | 6144 | Successful phase two with empty capture roots; real clearing/finalization, flash new/task registration, score/time/quality/best-shot access/release, attempt/best-score gates and comments |
| `player-photo-update-readback` | 6144 | HeapFree slot/character/scene changes and clock-driven absent comment owner; **3072** actual late slot-ten readbacks with authored `PhotoPixelReadback.cpp` |
| `player-photo-update-indicators` | 24576 | Successful frame ten/thirty-five, native interrupt tree/VM creation/rotation, both CRT math backends, count/position/slot and player/refresh/scene pointer swaps |

The crop proof exposed four x87 operations hidden by the decompile: compare raw
coordinates to integer extrema, then subtract one for minima/add one for maxima
before conversion. The retained pre-fix candidate fails case 17 (width 31 versus
native 32). The earlier centerline control predates that source correction.
The pixel alpha-step 19-to-20 control fails case four; increment-at-999999 fails
metadata case two. These controls remain distinct from exact-code acceptance.

Metadata/readback run native CRT TLS/locks and bounded deterministic heap/Win32
clock adapters; native `_time64` runs on both sides. Entire task/heap/score/HUD/
world/VM/document/pixel/COM storage compares. The readback bank also compiles the
existing authored readback, binding only its malloc seam to native malloc. A
release callback can change the slot after the outer slot-ten check, so retain
the late branch and reloads. Caching the slot before release fails case five at
score data+0x4B8. Callbacks/clock/removal and five-versus-nine COM-event paths have
explicit execution assertions; destination pixels are copied before border edits.

The indicator bank executes native interruption/child callbacks, document/marker
creation, position and rotation. Full HUD/player/alternate-world/VM/document/CRT
and event buffers compare; creation counts, allocation cursor and callback counts
have execution assertions. Keep the pre-interrupt index for frame-thirty-five
stores: reloading it afterward fails case 514 at HUD+0x18. Field/bounds, counts,
missing IDs, child modes, critical-section nine and finite rotated sizes run.

The unchanged complete cold comparison and all six recorded hash sets are
current. Fixtures use in-memory surfaces, empty capture roots and registered but
unexecuted flash callbacks; no GPU or filesystem persistence is proved. Next
work moves to photo lifecycle and live capture/flash/persistence integration. Arbitrary programs/callbacks, nonfinite inputs,
full FP exceptions, Windows/GPU parity and product closure remain open. Register
and pixel scheduling alone stays parked; do not split or shrink this owner.

Photo initialization `0x430400` now has complete source in
`PlayerPhotoLifecycle.cpp`. Review: **420 bytes /128 instructions /seven internal
branches**, both RET4 exits, twelve following INT3 and one external entry call;
no observed interior entries/table/tail/EH. Cold `/Ob1` primary: **420 target /405
source bytes**, all **20 fields bound** with matching native multiplicities,
**407 differences**; nonexact. Its initial checkpoint had no exact consumer,
so no accepted unit needed replay. The later storage context consumes this header
(but not the initializer CPP); derive the two new selectors on header edits.
Its independent producer is `.analysis/player-photo-lifecycle/`.

The initializer loads ANM slot 30, installs tick/main/overlay tasks at priorities
0x12/0x38/0x20, then resets/initializes embedded VMs with scripts 0x53/0x54 from
MainRuntime+0x588, rather than from the newly loaded photo document. Current
runtime proof passes **1536** cached-load pairs in twelve FP modes, with authored
task registration, real native loader/CRT/new/VM interpreter, complete task/heap/
HUD/document/manager/global/TLS/lock buffers, prior lists and critical section zero
on/off. Null/future/active scripts and busy base documents run. The wrong-document
mutant fails case two at HUD+0x6C. The failure proof below now covers a real
first-load miss and owning cleanup; populated resources/GPU, allocation failure
and runtime throwing remain open. The separate 0x4305B0 eight-byte
wrapper and 0x4305C0 76-byte delete/document-release code have no observed entry
references; retain them as provisional, without source/exact/review credit.

Photo owning storage now lives in `PlayerPhotoStorage.cpp` / `.hpp`.
Three complete native owners and every EH graph have fresh target-pinned review:

| Owner | Target/source bytes | Bound fields | Complete comparison |
| --- | ---: | ---: | --- |
| Constructor `0x430370` | 143/143 | 10 | **Exact**, selector `construct-player-photo-storage` |
| Destructor `0x430610` | 392/394 | 37 | 96 differences; nonexact |
| Create `0x4307A0` | 150/150 | 7 | **Exact**, selector `create-player-photo` |

Only these two new selectors were cold-replayed; each passes eight Oracle
positive/negative controls. All three 27-byte EH handlers, nine-DWORD FuncInfo
records, one/two/one-state unwind maps and all four actions compare exactly with
every field bound. EH bytes are separate from primary-owner coverage. The
constructor's two/thirty typed VM arrays precede the full 0xA3F4 memset and global
publication. The destructor removes three tasks, marks document VMs, clears the
global and destroys bonus/base arrays in reverse order. Creation retains the
native initialize/delete/error path. Evidence: `.analysis/player-photo-storage/`.

Current `.analysis/player-photo-storage-runtime/runtime-proof.json` passes
**4608** pairs in twelve FP modes: direct construction, direct destruction, and
cached successful creation followed by destruction/delete. Authored storage,
initializer, task registration/removal, document marking and all 32 VM constructor/
destructors run with real native arrays/CRT/new/free and cached loader/interpreter.
Full owner/canaries, two VM lists, tasks, heap, documents, globals, CRT TLS/locks
and every allocator event compare; created and final states use separate snapshots.
Tests cover all eight task-presence masks, owned/unowned modes, all/sparse VM
buffers, prior lists and lock zero on/off. Free events record the published pointer, distinguishing
task removal from later VM destruction. An early-global-clear mutant fails case
130 on heap trace+0xB8. No original instruction patch or runtime byte mask. These
bounds exclude new/load failure; the separate first-load-miss proof below now
covers load failure. Populated GPU/resources and actual throwing remain open;
exact code, runtime coverage and original whole-link closure remain separate.
The new accepted context includes task cleanup/
removal and VM construct/destroy inputs; derive affected selectors on future edits.

The missing-resource path is now validated by **4608** additional pairs in
`.analysis/player-photo-storage-failure/runtime-proof.json`. Both sides run the
actual native first-load loader, archive miss, document allocation and logging,
with authored initialization/create/destruction and task/VM dependencies. A miss
still allocates/caches a zeroed document, returns null to initialization, logs the
message and deletes the owning photo. A second creation sees that empty cached
document and succeeds; preserve this behavior. Direct failure, failed creation
and fail/retry/delete use separate full-state snapshots. Cases vary six log end
positions around the strict capacity boundary, nonzero error flags, VM documents
including null, prior tasks, allocator fill, native locks and all twelve FP modes.
Allocation/free counts and the published pointer have execution assertions.

This exposed and fixed the initializer's use of `AppendErrorLog`: its real call
is ordinary `AppendLog` at **0x463660**, preserving `g_RuntimeLog.hasError`. The
old source using error-marking **0x463740** fails case one. The original call ABI
is respected only by fixture bridges; production uses ordinary source ABIs.
Fresh whole-owner comparison remains 420/405 bytes, twenty fields bound and
407 differences (nonexact). The 1536 cached-init and 4608 cached-owning proofs
and wrong-base-document control were refreshed. No accepted exact recipe consumes
the changed CPP; headers and exact inputs stayed unchanged, so none were replayed.
No original instructions were patched. New failure/throwing, populated resource/
GPU paths, concurrency and full-product fidelity remain open.

Photo task enable/disable owners are complete in `PlayerPhotoTasks.cpp`:

| Owner | Target/source bytes | Fields | Differences |
| --- | ---: | ---: | ---: |
| Enable `0x430880` | 262/262 | 10 | 160 |
| Disable `0x430990` | 309/309 | 2 | 5 |

Both are nonexact. Cold comparisons bind every field with native multiplicities.
Fresh Ghidra xrefs cover all 72/108 instruction starts, eight/27 local branches,
sole RETs and ten/eleven following INT3; no observed interior entries, tables,
shared tails or EH. Enable has two scene-update calls; disable has one scene-
shutdown call. Enable sets all three task bit-twos, clears eleven textures, and
creates script-13 markers in two columns. Disable clears task bit-twos and
retires/zeros two ten-ID banks, propagating flags only to immediate children
when child mode is zero. The arrays begin at +0x10/+0x3C; the update view's
index-zero entries overlap other fields. Only a five-byte load/store ordering
difference remains in disable; scheduling grinding stays parked. New files have
no accepted exact consumers, so none were replayed. Evidence is
`.analysis/player-photo-task-state/`.

Current `.analysis/player-photo-task-state-runtime/runtime-proof.json` passes
**4608** full-buffer pairs: enable, disable, and enable-then-disable in all twelve
FP modes. Authored owners and VM lookup run with real native texture clearing,
marker creation/pool/registry/interpreter and genuine fixture COM methods. All
fifty-five COM events per enable and complete padded two/four-byte pixel buffers
compare, including ignored HRESULT failures. Ten-slot ID banks include null,
missing, duplicate, signed, active/secondary and child-mode cases; stock limits
-2 through ten and active/future/null marker scripts run. A COM Release changes
the published HUD/player/refresh and original HUD's document after the first
texture clear. The captured HUD destination remains, while subsequent texture
calls reload that HUD's document. Cached-document source control fails case 65
at pixel buffer+0x15000. Full original/alternate worlds, VMs/lists/tasks/documents/
heap/globals/TLS/locks compare without masks or original instruction patches.
Markers have explicit creation-count assertions. Actual GPU/populated resources,
arbitrary programs/callbacks, allocation failure/throwing, concurrency and product
closure remain open.

Photo score/frame draw owners are complete in `PlayerPhotoDraw.cpp`:

| Owner | Target/source bytes | Fields | Differences |
| --- | ---: | ---: | ---: |
| Scores `0x432E70` | 347/306 | 10 | 315 |
| Frame `0x433000` | 490/492 | 34 | 335 |

Both remain nonexact; all primary fields are bound with native multiplicities.
Review covers all 91/132 instructions, six/two branches, sole returns and five/
six following INT3, with no observed interior entry/table/shared tail/EH. Actual
registered draw callbacks enter these owners. Separate 45-byte `0x432FD0` draws
thirty bonus VMs but has no observed entry/loop xrefs or literal entry pointer;
it stays provisional, without source/review/exact credit.

Scores scans all eleven signed values at +0xB20/stride 0xEC before drawing the
current shot count, preserving the first strictly positive maximum and using
index zero for all nonpositive values. Styled text uses two columns and restores
the four native defaults even when no line is drawn. Frame gates on the first
base VM color alpha, captures the original player center, clears viewport depth,
then performs all seven batch flushes, rectangle/two VM draws and four depth
state calls in order. Actual source interfaces use ordinary ABIs.

Current `.analysis/player-photo-draw-runtime/runtime-proof.json` passes **6144**
pairs across six fresh math/precision processes and every x87 rounding mode.
The authored owners now include the rectangle helper below; styled integer
formatting/queue and VM renderer mode two, geometry/submit/flush remain native. Full owner/text/manager/world/
CRT state, all D3D payloads and submitted vertices compare without masks. Cases
include all eleven maximum slots, ties/nonpositive/extreme scores, shot-count
bounds, queue capacity/ID wrap, alpha gating, finite transforms, padding and
ignored HRESULT failures. D3D Clear/state/texture callbacks replace the player,
device, global HUD and animation-manager root and mutate VM scales. Both full
managers, submitted buffers and alternate worlds compare, with callback execution
assertions. The frame preserves the original center for VM positions, then uses
the current player for the rectangle. A late-center mutant fails case 162 at
HUD+0x4A1; choosing the last equal maximum fails case four in text color. These
negative controls are separate from code acceptance. Arbitrary renderer modes/
programs/callbacks, nonfinite/full FP exceptions, GPU output and product closure
remain open. New files have no accepted exact consumer; no unrelated replay.
Evidence: `.analysis/player-photo-draw/` and its runtime sibling.

The complete rectangle dependency **0x45C140** is now authored in
`PhotoFrameRectangle.cpp`, with its real integer-returning stdcall declaration
shared by `PlayerPhotoDraw.cpp`. Cold comparison: **544 target/528 source bytes**,
all **ten fields bound**, **492 differences**; nonexact. Review covers all 183
instructions, four branches, RET20 and the adjacent next owner at 0x45C360,
without gap/table/shared tail/EH or observed interior entries; the frame caller
is the sole observed entry reference.

The helper uses actual x87 FSINCOS, narrows sine/cosine and half dimensions to
float, emits four XYZRHW/color vertices (color 0x01000000), selects argument two
for color/alpha and advances the captured manager's cursor/count after submission.
Global texture-stage cache and captured-manager diffuse cache remain distinct.
The 6144-pair drawing proof above was refreshed with all three authored owners,
including cache hit/update branches and full rectangle bytes. The retained
SELECTARG1 source fails case 130 at D3D trace+0x4C (native three versus source two).
The prior two controls were refreshed too. Caller cold comparison is unchanged;
no accepted exact recipe consumes the changed files, so none were replayed.
Direct arbitrary rectangle dimensions, stage-callback cursor/root swaps, nonfinite/
full FP exceptions, actual GPU and product closure remain open. Evidence is
`.analysis/photo-frame-rectangle/` and the coupled drawing runtime directory.

The complete main VM draw dispatcher **0x45B920** now has source in
`AnimationVmDraw.cpp` as integer-returning `RenderAnimationVm`. Cold complete
comparison: **1392 target/1292 source bytes**, **58 candidate fields all bound**,
including **30 local fields** covering both 21/seven-entry pointer tables;
**1333 differences**, nonexact. All 57 native fields are accounted for; source
retains one extra MainRuntime address reference rather than hiding it. Fresh
review covers 409 instructions, 33 branches, 19 RET4 exits, the NOP and both
tables, 25 observed entry references and no external interior entries/shared
tails/EH. The earlier boundary record already covered this owner, so review
counts are unchanged. Evidence is `.analysis/animation-vm-draw/`.

The source preserves active/visible/retired gates, both-color alpha checks only
for applicable modes, 21-way dispatch, special vertex-buffer counts, camera-mode
bracketing and all parent geometry. Shape modes re-read the mode after state
setup and consume then-current colors/counts while retaining captured geometry.
Reject paths return -1, unknown modes zero, normal leaves propagate their native
result, and mode 17/shape paths return zero. Older ignored-return
`DrawBulletAnimation` declarations remain provisional native interfaces; no new
production thunk was inserted. New files have no accepted exact consumer, so
none were replayed.

Current `.analysis/animation-vm-draw-runtime/runtime-proof.json` passes **18432**
pairs: **12288** direct dispatcher cases and **6144** coupled photo score/frame
cases, with all four authored owners. All 32 encoded modes, active/visible/
retired gates, both alpha sources, parent include/ignore, fractional/negative
scales and bounded vertex buffers run. Actual native 2D/3D/strip/fan/shape leaves,
D3DX and styled queue execute. D3D state callbacks change the shape mode, colors,
counts, dimensions, angle and position after geometry capture; explicit assertions
confirm execution. Exact integer returns and full owners/dual managers/vertex
buffers/matrices/D3D payloads/native globals/TLS/locks compare without masks in
six fresh math-flag/precision processes and four rounding modes.

Cached-mode control fails case **399**, D3D trace+0x1CD4; ignored-mode-eight-return
fails **681**, native -1 versus source zero; shape-alpha gate fails **655**,
manager+0xA8. Controls retain unchanged original instructions. Vertex/segment
counts are bounded at three/four; arbitrary buffers/programs/callbacks, nonfinite/
full FP exceptions, Windows/GPU and whole-product closure remain open. The prior
6144-pair photo proof still uses the native dispatcher; it remains current and
was not replayed. New evidence is in the runtime sibling of the source producer.

The full mode-eight 3D draw leaf **0x45ABE0** now has source in
`AnimationVmMode8.cpp`. Cold comparison: **1411 target/1429 source bytes**, all
**29 fields bound** with native multiplicities, **1342 differences**, nonexact.
Review covers all 396 instructions, 37 local branches, both RET4 exits, thirteen
following INT3 and the mode-eight/seventeen dispatcher calls. No observed
interior entries/table/shared tail/EH. Evidence: `.analysis/animation-vm-mode8/`.

The source owns cached base/world/texture matrices, XYZ rotations, all four XY
anchor values, texture-factor modulation, texture/sprite/stream state and the
captured/global cache distinction. Anchor three preserves cached translation;
V offset alone does not invalidate the native UV cache (the target tests U twice).
Only active/visible/primary-alpha gate this leaf; retirement is tested by its
caller. New files have no accepted exact consumer, so no accepted units were
replayed. Original TU/link and product closure remain open.

Current `.analysis/animation-vm-mode8-runtime/runtime-proof.json` passes **39936**
pairs: **21504** direct mode-eight cases plus the **18432** dispatcher/photo
family cases, with five authored owners. All sixteen XY anchors, dirty/clean/
frozen matrices, every XYZ rotation mask, noninteger centers/scales, ARGB clamp
endpoints, UV/cache states and active/visible/primary-alpha/retired cases run.
Actual D3DX, native state/flush/other draw leaves and genuine fixture D3D methods
execute; complete owners, both managers, all matrices/stream/texture parameters,
API payloads and native CRT state compare without masks in six math-flag/precision
processes and four rounding modes.

Callbacks replace sprites after WORLD/texture binding, change Z/colors during
state setup and swap device/global manager during stream and stage calls. The
source preserves captured XY, reloads late Z and the sprite, and writes the final
stage cache through the current global root. Callback execution has assertions.
Four source controls fail: anchor-three fallback at **772** (D3D trace+0x1C38),
V-only invalidation at **1281** (13 versus 14 events), early Z at **1285** (trace+
0x1C42), and captured-root stage store at **1297** (manager+0x4BD64F, three versus
one). All original instructions stay read-only. Earlier proof families were
retained unchanged. Arbitrary programs/callbacks/nonfinite values, full FP
exceptions, GPU/Windows parity and whole-product closure remain open.

Mode-six `0x45A1A0` now has complete source in `AnimationVmMode6.cpp`.
Automatic inventory omitted its four-entry jump table: reviewed extent is
**1668 bytes**, including 1650 code bytes and two-byte alignment. All 427
instruction starts/table cells, four returns, sole dispatcher entry and twelve
following INT3 were checked; no observed external interior entry/shared tail/EH.
Cold primary is **1668 target /1728 source**, **48/48 candidate fields bound**,
1637 differences; native 62 fields and all five local fields are included.
Different quad byte-store multiplicities and submit sites remain explicit.
This is nonexact; it adds no matches. Evidence is `.analysis/animation-vm-mode6/`.
New independent source/headers affect no accepted selector; no unrelated replay.
Current proof `.analysis/animation-vm-mode6-runtime/runtime-proof.json` passes
**70656 full-buffer pairs**: **30720 direct mode-six** and the retained **39936
mode-eight/dispatcher/photo** cases. Twenty-four fresh math/precision/rounding
processes compare full owners, both managers, quad/buffers/camera, native
globals/CRT state and every D3D payload without masks. Native projection/sqrt/
modulation/submit run with original code read-only. Cases exercise all four
color selections, modulation, threshold/partial/full fog, mixed fixed/current
camera fields, negative factors and out-of-range RGB wrapping. Inclusive
projection depth limits and direct active/visible/retired states are asserted;
fog rejection preserves geometry writes, while projection rejection leaves the
quad unchanged. Three authored controls fail at **1857** (fog sign, quad alpha),
**2561** (current-camera threshold, quad blue) and **1667** (gradient layout,
vertex-one blue). All four new proof hash sets are current; earlier proofs
remain unchanged. No GPU/Windows, arbitrary programs/callbacks, nonfinite/full
FP exceptions, whole-link or product closure is claimed.

Projection helper `0x459D90` remains native. Dedicated mode-six cases use anchor
values zero/one/two; encoded three falls through to partially uninitialized
stack slots in this helper. Review `.analysis/animation-vm-projection/NOTES.txt`
and its complete disassembly before replacing it; no invented default or
separate exact/source credit. This limit does not affect the mode-eight owner,
whose anchor-three behavior is independently covered.

Mode-seven `0x45A9C0` and its shared world-matrix helper `0x45A830` now have
complete source in `AnimationVmMode7.cpp`. Cold primary compares **534/544**
bytes with **506 differences, 19/19 fields bound**, and **344/363** with **350
differences, 6/6 fields bound**, respectively. All native fields are included;
quad color/end byte-pointer addends differ explicitly in the draw owner, while
helper multiplicities agree. Both complete boundaries/instruction starts,
sole returns, following INT3 and observed entry callers were reviewed; no
observed interior entry/table/shared tail/EH. Both remain nonexact. Source and
comparison evidence: `.analysis/animation-vm-mode7/`. No accepted selector
includes the new inputs; no accepted units were replayed.

Current `.analysis/animation-vm-mode7-runtime/runtime-proof.json` passes **20352**
pairs: **13824 direct mode-seven**, **6144 direct shared-helper** and **384
selected dispatcher** cases. Twenty-four fresh math/precision/rounding processes
compare complete VM/manager/camera/quad/buffer/native CRT state and all D3D
payloads without masks. Actual native D3DX/sqrt/submit run read-only. Dedicated
cases cover fixed-camera distances/thresholds, current-camera span/full-fog
packed color, fractional/out-of-range RGB, alpha preservation, ignored manager
modulation/direct VM gates, dirty/frozen caches, XYZ rotations and raw untouched
matrix bits. Callbacks rewrite quad RHW/colors and replace global manager/device;
execution is asserted. RHW resets after submit, preserving submitted old values.

Controls fail at **17** (current-camera distance, quad blue), **97** (early fog
RGB truncation, vertex-two blue C8/C7), **17** (cached Z, manager+0x4BD17A) and
**1** (early RHW reset, render buffer+0x4E). All five new recorded hash sets
are current; earlier proof families remain untouched. Fog/distance arithmetic
is finite; nonfinite coverage is limited to raw matrix-copy slots. Arbitrary
programs/callbacks, full FP exceptions, GPU/Windows and product/link closure
remain open. The shared helper's native mode-five caller remains native.

Strip/fan submit owners `0x45B3C0`/`0x45B820` now have complete source in
`AnimationVertexDraw.cpp`. Cold primary is **294/301 bytes, 298 differences,
11/11 fields bound** and **246/234, 239 differences, 10/10 fields bound**;
all native field multiplicities agree. Both full boundaries/instruction starts,
returns, ten following INT3 and two observed callers each were reviewed; no
observed interior entry/table/shared tail/EH. Both are nonexact. New inputs
have no accepted selector. Evidence: `.analysis/animation-vm-vertices/`.
Current `.analysis/animation-vm-vertices-runtime/runtime-proof.json` passes
**3200 pairs**: **3072 direct strip/fan** and **128 selected dispatcher** cases.
Unchanged dependencies are reused. Both CRT math flags run in fresh PC53/nearest
processes; these owners perform no FP arithmetic. Complete owners/managers,
buffers/raw nonfinite payloads/globals/CRT and every D3D event byte compare
without masks. Native flush/state run read-only. Cases cover strip-only guards,
fan ungated calls, cache hits/misses, counts zero/one/two through 128 and uint
underflow/overflow, API failures and captured versus current globals. Large
invalid primitive counts are fully traced without payload reads; actual GPU
validation/output remains open.

Callbacks change sprites at flush/state phases, swap global manager/device at
texture/FVF/stage calls, mutate passed buffer bytes and replace VM buffer/count.
All required phases and preserved buffer arguments are asserted. Controls fail
at **50** (fan guard, manager+0xA8), **1353** (early fan texture, +0x4BD644),
**961** (captured fan flush, 14 versus eight D3D events), and **324** (captured
strip stage store, +0x4BD64F). All five new proof hash sets are current; earlier
proof families remain untouched. Arbitrary callbacks/programs and whole-product/
link/Windows closure remain open.

UV candidates `0x45B170/0x45B280` and adjacent
code at `0x45B390/0x45B4F0/0x45B580/0x45B6D0` have no observed entry xrefs;
keep their origin/extents provisional, with no new source/exact credit. Read
`unreferenced-neighbors.txt` in that private analysis directory.

Curved-laser ribbon draw `0x426690` now has complete source in
`CurvedLaserDraw.cpp`. Cold primary: **911/903 bytes, 835 differences, 39/39
fields bound**, with equal native multiplicities. Three private angle constants
are independently matched by full value in read-only data. Review covers all
262 instructions, fifteen local jumps, sole return, one following INT3 and
vtable entry at `0x49EF78`; no observed interior entry/table/shared tail/EH.
The owner emits both strip sides with wrapped angle smoothing, then reloads
count/point storage/global manager after strip submission before head drawing.
It remains nonexact. Native normalize/polar dependencies are retained; no new
exact consumer or unrelated replay. Evidence: `.analysis/laser-draw/`.
Current `.analysis/laser-draw-runtime/runtime-proof.json` passes **16896** pairs:
**12288 geometry**, **3072 callback** and **1536 raw-FP** cases, in 24 fresh
math/precision/rounding processes. The entire seeded **0xFBC view**, both point
banks/vertex buffers, managers/VMs/native globals/CRT and every D3D payload byte
compare without masks. FP status/control compare after clearing setup flags.
Native normalize/polar run read-only; strip/head dispatch and the 6/7/8 leaves
use source. Signed counts -4 through 128 use padded storage, including zero/
negative head-tail reads; single-point divide-by-zero is masked. Angle wrap,
large angles, widths, U/V, gate/threshold paths and raw NaN/inf/subnormal point/
angle/width values run.

Callbacks replace count/threshold/point/vertex roots, mutate last points and
swap manager/device during submission. Old point pages become NOACCESS and are
restored only for comparison; original head traversal safely reloads the new
storage. Controls fail at **1** (head position instead of origin), **155**
(omitted angle pre-wrap), **257** (early U-step narrowing, PC53; B7/B8), and
**514** (cached points, source access violation on a retired page). The head
write is origin +0x42C, preserving independent position +0x438. The U-step
control is insensitive at PC24; that calibration adds no coverage record.
All five new recorded hash sets are current; old proof families remain intact.
The seeded view does not prove complete class allocation/vtable layout; read
`abi-notes.txt`. Arbitrary callbacks/programs, unmasked FP exceptions, actual
GPU/Windows and product/link closure remain open.

TH095 `PhotoItemManager.cpp` supplies vocabulary only. Use existing TH125
`CallbackTask*`, `AnimationVm*`, reward and player views for real dependencies.
TH12 supplies VC9 infrastructure. Larger reviewed capture/camera/result/scene
routes are indexed in the knowledge base; do not import interpreter partitions.

## Resume and verify selectively

```bash
git status --short
scripts/repo-python scripts/verify-target.py
# Read-only against the retained cold producer:
scripts/repo-python scripts/compare-linked-function.py --unit draw-bullet-reward-callback
```

Run `verify-toolchain.py` on bootstrap/changed tool inputs. For source edits,
derive affected linked selectors from `linked_receipt.contract(unit)['inputs']`
(recursive quoted includes), then use explicit `replay-exact-units.py --unit`
selectors. Do not reuse old snapshot counts or default to `--all`. Normal COFF
units have explicit source/input/object/profile entries in the same manifest.
`test-linked-oracle.py --unit NAME` exercises positive/negative controls.
Diagnostic anchor EXEs are non-executable; use dedicated runtime fixtures only.
Docs-only edits need diff review and `python3 scripts/progress.py --check`.

## Retained storage and history

- **All 70 manifest-linked families**, normal COFF artifacts and every runtime
  probe family remain. Source, manifests, proof hashes, reports, decompiles,
  fixture sources/runners and useful negative findings are retained.
- `ScoreRecordLoadCurrent` and `BulletRewardUpdate` nonmanifest candidate
  families remain. Other nonmanifest links, old public preview/validation
  copies, duplicate uncropped title image, loose objects and caches were removed.
  Reports/runners remain; regenerate a diagnostic before inspecting its schedule.
- Compiler-Ghidra scratch (29 files) is byte-verified in
  `.analysis/archives/compiler-ghidra-c2.tar.gz`. Restore from repository root
  with `tar -xzf .analysis/archives/compiler-ghidra-c2.tar.gz` if needed.
  Main game `ghidra-project/`, original resources, shared tools and Wine prefix
  are retained untouched. Ordinary runtime or exact checks do not need this archive.
- Cleanup reclaimed **59154432 allocated bytes (56.41 MiB)**. Paths, reasons,
  archive checksum and file hashes are in `.analysis/handoff-cleanup-current.json`.
  Rechecked receipts and proof hashes are unchanged after cleanup.
- Full pre-cleanup notes: `git show f095757:docs/KNOWLEDGE_BASE.md` and
  `git show f095757:docs/RE_HANDOFF.md`. Earlier history: `b8085b7`, `2f8aeed`.
  Historical counts and priorities there are not current instructions.

No compiler/debugger/fixture/Ghidra job was live during cleanup. No cold replay,
compiler trace or native suite was rerun for the documentation/storage changes.
The read-only audit helper is `.analysis/handoff-audit-current.py`.
