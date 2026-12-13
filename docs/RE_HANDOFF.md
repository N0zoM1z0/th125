# TH125 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md). The target is the private Japanese
TH125 v1.00a executable pinned in [`config/target.toml`](../config/target.toml).
**The whole executable has not been rebuilt.** A matching function does not
establish the original TU partition, linker layout, or a working full game.

## Verified handoff checkpoint

See [PROGRESS.md](PROGRESS.md) for the current exact-owner and byte counts.
The previous library-twin review classified 707 runtime-library rows
(see below).
The inventory includes provisional and library entries; it is not an
authored-code denominator or a whole-EXE match percentage.

Historical: at `4f5075b` (209 owners), the local post-cleanup audit found all **128
canonical linked producer receipts current**. Of 147 runtime proof records, 45 have current recorded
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

## Twin-port lane (current fastest route)

TH125 is TH12's engine under the same VC9 RTM build, so many owners are
byte-identical to exact TH12 or TH11 owners once address fields are masked.
`scripts/repo-python scripts/scan-twins.py` lists them. TH095 has no
byte-level game-code twins (VC7.1, only CRT), but its photo source shapes
(parameter orders, member functions, flag ladders, loops) carried over
directly into exact camera code; see the camera section below. Port
the reference source and its context, adjust TH125 offsets and globals, cold
build, compare, then accept through `replay-exact-units.py`. Private helpers
and their usage are in `.analysis/twin-port/tools/README.md`.

This lane added 48 owners (scalar step, BGM preload, device state, both camera
presets, flat camera, window procedure, scene clock, world-quad buffer, whole
file writer, joystick poll, error log, 16-bit RNG, render targets and the
whole PBG archive/file/memory-file module). About 250 twin starts (23 KB) are
still open, mostly under 130 bytes; small constant stubs are deliberately not
ledgered. Lessons that cost time:

- An LTCG callee's register ABI depends on its callers. `PreloadBgmTrack`
  needed a dynamic caller of `LeaveRuntimeCriticalSection` (real callers pass
  sections 2, 4 and 5) or the index was constant-folded away.
- TH12 is not always exact where TH11 is: the PBG directory loader/parser and
  resource APIs came from TH11's shapes.
- Owners with C++ EH need `ehcheck.py`: building COFF-native helpers (the PBG
  file class, lookup) as `normal_support_sources` keeps unwind funclets
  passing `this` in ECX to the out-of-line destructor, as in the target.
- `RuntimeCameraView::Apply` (`0x42A6E0`) still differs in four bytes: the
  target loads `a.x` before `b.z` in the cross product's Y term. TH11's
  `volatile` reload (Z term there) and several other source variants did
  not move it.
- The camera global at `0x4D1104` is named `g_RuntimeCamera3D` in the
  `read-animation-script-float` unit but is the square camera in the camera
  owners; the bytes are right, the older name is not.
- `0x463920` is a byte-identical second copy of `NextRandom32` whose role is
  open; it cannot be claimed under the same symbol.

Library classification: 707 rows from `0x46B484` onward whose complete extent
equals a reviewed TH12/TH11 `library` owner of the same size (address-masked),
decode completely and are padded to the next start are now `library` with a
reviewed boundary. 119 further library twins with unexplained trailing bytes
remain `unknown`.

## Stage scene destructor and replay initialization checkpoint

Five additional complete linked owners passed targeted cold replay (2,333 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| StageSceneOwnedStorage destructor | `0x403700` | 603 | 47 |
| CompletionRecordStorage::Detach | `0x43CFE0` | 55 | 0 |
| ReplaySettingsSnapshotView::Initialize | `0x41E540` | 137 | 6 |
| CreateSceneCompletionRecords | `0x43B9F0` | 202 | 11 |
| InitializeSceneCompletionRecords | `0x43B2F0` | 1,336 | 72 |

The stage destructor's remaining four differences were resolved by using
the typed document delete expression after the actual document teardown.
Both owned VM-array unwind actions and the handler compare exactly (81
code bytes and 52 metadata bytes, seven auxiliary fields). The existing
stage factory remains exact after cold replay, including its EH closure.
The replay settings snapshot preserves TH125's version value 0x120501
and all 18 bytes of joystick bindings.

The scene-record factory now links the real mode-dependent initialization
and constructs the actual 140-entry replay array. Its 202 primary bytes,
38 EH code bytes and 44 metadata bytes compare exactly, with 11 primary
and four auxiliary fields. The existing scene-record destructor and
three list/link members were replayed after layout changes; all remain
exact. No extra credit for EH bytes or overlapping owners.

The record/playback/load-only initializer is exact. Restarting guards
only two field resets; the game-state snapshot is unconditional. Copying
the 16-bit RNG seed as bytes preserves its representation in both directions.
The real file/archive call graph recovers the replay loader's private argument
assignment. The initializer has no EH or owned table; all 1,336 bytes and
72 fields passed cold comparison and eight Oracle controls.

Maintained natural C++ candidates (not exact):
- `LoadSceneCompletionReplay` at 0x43C680: 425/425 bytes, 22 independently
  resolved fields and 47 positional differences in the initializer's
  cold linked context. Separating the magic and version checks restores
  the native shared failure cleanup. The remaining differences are in
  string-copy preparation, file argument registers, allocation/transform
  scheduling and the first replay-entry address calculation.
- `SceneCompletionOwnedRecords::AppendScene` at 0x43CF40: full 150-byte
  native and candidate, both allocation fields resolved, 18 positional
  differences remain in construction scheduling (initially 51).
- The replay-entry constructor, numeric popup initializer/update/draw,
  and help state machine remain open.

Private comparison recipes:
`.analysis/gpt-web/initialize-scene-completion-records-canonical.json`,
`.analysis/gpt-web/review-scene-record-graph-fields.py`,
`.analysis/gpt-web/verify-scene-record-factory-eh.py`.
No full cold replay or new independent paired runtime proof was performed.

## Numeric popup and scene record ownership checkpoint

Six new complete linked owners passed targeted cold replay (992 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| NumericPopupOwner destructor | `0x43ED00` | 273 | 23 |
| CreateNumericPopup | `0x43EE20` | 117 | 7 |
| DeleteNumericPopup | `0x43EEC0` | 28 | 3 |
| SceneCompletionOwnedRecords::ClearScene | `0x43D060` | 95 | 1 |
| CompletionReplayEntry destructor | `0x43D110` | 37 | 0 |
| SceneCompletionOwnedRecords destructor | `0x43B830` | 442 | 38 |

The numeric popup owner contains a genuine embedded animation VM and
thirteen 0x40-byte popup entries. The timer starts at entry +0x1c,
active/digit count are +0x38/+0x39. Separate factory and destructor
compiler profiles preserve the observed no-EH allocation owner and the
real EH destructor. The destructor's 38 auxiliary code bytes and 44
bytes of FuncInfo/unwind metadata compare exactly with four auxiliary
address fields. Recipe: `.analysis/gpt-web/verify-numeric-popup-eh.py`.

The scene-record owner contains 140 intrusive record lists, live-record
pointers and 140 actual 0x24-byte replay entries. The replay links point
to embedded link nodes rather than the entry start. Independently observed
0x24/0x68/0xa0 allocations give the correct typed scalar-delete expressions;
these eliminate the final four primary-byte differences in the destructor.
Its 54 EH code bytes and 44 metadata bytes also compare exactly with five
auxiliary fields. Recipe:
`.analysis/gpt-web/verify-scene-completion-record-eh.py`.
The two already matched link members were replayed after the typed-layout
and constructor changes and remain exact.

Maintained candidates (no exact credit): numeric popup initialization
230/230 bytes, two scheduling-byte differences; numeric popup update
162 native/166 candidate bytes, nine normalized instruction differences;
numeric popup drawing 881 native/867 candidate bytes, 105 normalized
instruction-shape differences (full field rebinding still open).
The scene-record factory and 603-byte stage-scene destructor have since
been matched in the newer checkpoint above. The replay-entry constructor
(51 native/39 candidate bytes) remains provisional.

Only affected units were cold-replayed. No new independent paired runtime
proof or whole-executable closure is claimed.

## Bullet pool and front/debug-text ownership closure

Twelve complete linked owners passed targeted cold replay (2,053 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| OwnedBulletStorage constructor | `0x4073C0` | 70 | 1 |
| OwnedBulletStorage destructor | `0x407410` | 34 | 1 |
| InitializeBulletManager | `0x407450` | 248 | 11 |
| ResetBulletManager | `0x407550` | 62 | 4 |
| LoadBulletManagerResources | `0x407590` | 46 | 5 |
| ReleaseBulletManagerResources | `0x4075C0` | 47 | 3 |
| OwnedBulletManager destructor | `0x4075F0` | 287 | 26 |
| CreateBulletManager | `0x407710` | 199 | 11 |
| DeleteBulletManager | `0x407800` | 28 | 3 |
| DebugTextOwnedStorage destructor | `0x401240` | 475 | 40 |
| RuntimeFrontOwnedStorage destructor | `0x4287E0` | 440 | 42 |
| CreateRuntimeFront | `0x4289A0` | 117 | 8 |

The bullet owner is a real 2001-element C++ array with embedded VM and
17 timer initialization sites per element. Pool allocation size 0x4fc0dc,
element stride 0xa34, sentinel state 6 and callbacks with priorities 23
and 31 are native-observed. The two document-slot helpers were missed by
the provisional inventory and have now been reviewed. The element destructor
inlines the real VM buffer release through VC9 /Ob2 support rather than
duplicating cleanup or adding instructions. Full manager EH closure
also matches: 93 auxiliary code bytes, 88 bytes of FuncInfo/unwind data,
and nine auxiliary address fields, separately compared and not double-counted.

The debug-text destructor's prior 430-byte candidate is now 475/475 exact;
the front destructor's prior 434-byte candidate is now 440/440 exact.
The real VM array context retains the ordinary ECX destructor receiver in
EH actions while allowing natural VM cleanup inlining on normal paths.
The explicit score-data null guard resolves the last six front-body bytes.
Both destructor handlers and their two unwind actions are independently exact:
debug text 52 code bytes/52 metadata bytes, front 49 code bytes/52 metadata
bytes, five auxiliary fields each. The front factory now also matches its
complete 117 bytes. The two previously exact thread destructors were
cold-replayed after the front source edit and remain exact.

Private review scripts:
`.analysis/gpt-web/verify-bullet-manager-eh.py`,
`.analysis/gpt-web/verify-debug-text-destroy-eh.py`,
`.analysis/gpt-web/verify-runtime-front-destroy-eh.py`.
All twelve new primary units passed their targeted cold replay and linked
Oracle controls. No full cold replay or new independent paired runtime
proof was performed. The 3636-byte UpdateBullet, 44-byte draw callback,
1064-byte help state machine, near-exact help initialization and worker,
and front resource loader remain open; this checkpoint does not claim them.

## Front ownership, help scene and green trail checkpoint

Seven new complete linked owners passed targeted cold replay (490 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| RuntimeOwnedThread destructor | `0x4640D0` | 16 | 2 |
| RuntimeOwnedThread scalar deleting destructor | `0x4640A0` | 36 | 3 |
| LoadRuntimeHelpImage | `0x41E770` | 67 | 5 |
| RuntimeHelpView::HideAnimation | `0x41E660` | 21 | 1 |
| RuntimeHelpView::SelectAnimation | `0x41E680` | 21 | 1 |
| RuntimeHelpView::DeselectAnimation | `0x41E6A0` | 21 | 1 |
| InitializeSecondaryGreenTrailEffect | `0x40F130` | 308 | 9 |

The thread cleanup uses actual virtual C++ destruction and conditional
scalar deallocation. The green-trail initializer owns a 0xd8 allocation,
randomizes its angle with the shared RNG, initializes its timer and sixteen
packed colors, and publishes the VM position/layer. Its floating constants
were independently verified in native data.

The help worker loads the selected PNG and reloads the published owner
after resource I/O. The natural member interfaces recover all three
animation interrupt helpers' original private argument assignment.
The image worker was cold-replayed again after the shared header change.

Maintained candidates (not exact):

- `UpdateRuntimeSceneAux` (0x41EA80): complete 1064-byte owner includes
  1042 code bytes, two compiler alignment bytes and five switch entries.
  The latest member-interface focused candidate is 1020 bytes; all 55
  candidate address fields were decoded but not all independently rebound.
  All five help-page substates, outer state, texture upload, menu input,
  sound/animation dispatch and time advancement are represented in C++.
  Recipe: `.analysis/gpt-web/update-runtime-scene-aux-member-focused.json`.
- `InitializeRuntimeSceneAux` (0x41E7C0): 261/261 bytes, ten fields,
  eight remaining byte differences in epilogue scheduling. The help.anm
  worker (0x41E710) is 90/90 bytes, eight fields, two register bytes differ.
  Both source variants were restored to their best observed form after
  unsuccessful scheduling trials.
- `RuntimeFrontOwnedStorage::~RuntimeFrontOwnedStorage` (0x4287E0):
  historical 440 native / 434 candidate bytes; now exact together with
  both unwind actions, EH metadata and `CreateRuntimeFront` in the newer
  ownership closure checkpoint above.
- `StartRuntimeFrontOverlay` (84/90 bytes) and
  `RuntimeHelpView::CreateAnimation` (29/38 bytes) remain candidates.

Only affected units were cold-replayed. No new independent paired runtime
test or whole-product closure is claimed.

## Front scene loading and file-backed BGM checkpoint

Six additional source owners passed targeted cold replay (1,429 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| InputBindingDefaultsView::InitializeInputBindingDefaults | `0x4653D0` | 95 | 0 |
| LoadRuntimeFrontDocuments | `0x428490` | 94 | 11 |
| UpdateRuntimeFront | `0x428A60` | 83 | 6 |
| InitializeRuntimeFront | `0x4286F0` | 238 | 10 |
| CreateFileBgmPlayer | `0x4656A0` | 698 | 14 |
| PrepareRuntimeMusicArchive | `0x452500` | 221 | 10 |

The file-backed BGM factory restores the full original stream-open,
buffer creation, notification allocation, failure and player-publication
paths. Keeping the count as a natural formal parameter specialized to
16 by the actual archive caller reproduces the native allocation overflow
check and register scheduling. Declaring the loop index before the
notification offset eliminates the last five differing code bytes.
The primary 698-byte owner is exact; the 40-byte EH handler at 0x4956BB,
11-byte unwind action at 0x4956B0 and 44-byte FuncInfo/unwind map at
0x4AA130..0x4AA15B also compare exactly, with five auxiliary code
fields independently resolved. The retained private review script is
`.analysis/gpt-web/verify-file-bgm-eh.py`. The 221-byte archive
preparation owner passes its own canonical cold build.

Front initialization now registers both real callbacks (priorities 3
and 58) and starts the actual resource worker. Dynamic task priorities
in the diagnostic caller prevent incorrect LTCG constant propagation.
The first tick initializes runtime surfaces and enables the debug-text
tasks. Front document loading and photo creation are separate from
resource teardown.

Maintained candidates: LoadRuntimeFrontResources (0x428590, newly
reviewed 345-byte owner) compiles to 333 bytes, with all 36 fields
identified and 333 differing positional bytes; DrawRuntimeFront
(0x428AC0) compiles to 111 bytes versus 107, with four fields
identified and 91 differing positions. The original entry inventory
omitted the complete resource worker and joystick binding initializer.
The 806-byte MergeJoystickInput alignment trial was worse and reverted;
the previous 805-byte candidate remains unchanged.

Only affected units were cold-replayed. Four new linked owners also
passed 32 positive/negative Oracle controls; no new paired runtime
test or whole-product closure is claimed.

## Keyboard, joystick and scene teardown checkpoint

Four more complete source owners passed targeted cold replay (1,423 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| DestroyRuntimeSceneAuxContents | `0x41E8D0` | 220 | 23 |
| PollKeyboardInput | `0x462270` | 938 | 13 |
| InitializeWinmmJoystickCapabilities | `0x461D60` | 105 | 6 |
| ReleaseRuntimeFrontResources | `0x4284F0` | 160 | 12 |

The auxiliary scene destructor removes both tasks with the runtime lock,
releases animation document slot 31 and clears the published owner.
The front-resource release uses the actual player-photo storage destructor
between document slots 5/6 and slot 30. The three new linked units passed 24
positive/negative Oracle controls in addition to their cold exact replay.

Keyboard polling is a complete normal-COFF owner. Both Win32 virtual-key and
DirectInput scan-code mappings have TH125-specific bit assignments, diagonals
and the C/L/Escape inputs. It preserves reacquisition on errors, merges
joystick input and publishes previous/current state before repeat processing.
The InputState and MainMenuInput projections refer to the same observed
root at 0x4D8DA0; their wider layouts have not been unified.

The complete `MergeJoystickInput` candidate at 0x461E30 (806 native / 805
compiled bytes) preserves the five configurable buttons, strict axis
thresholds, bounded 400-attempt reacquisition and the native positive-Y
comparison that actually reads X. Grouped axis expressions and the real
release-build trace as normal COFF reduce normalized shape differences
from 61 to 28. Independently rebinds all 31 candidate fields, with one
of 32 native fields (threshold-X reread) missing; 396 positional
differences remain. Retained recipe:
`.analysis/gpt-web/merge-joystick-input-grouped-normal.json`.
The one-byte trace at 0x4653C0 has its observed no-op source body but is
not credited as an exact owner.

Linking the real auxiliary teardown into the existing
`ReleaseRuntimeSceneOwners` context improves the complete 163-byte
candidate from 160 to 161 bytes and from 103 to 87 positional differences;
all 18 external fields are identified. The remaining stack reservation
and EDI lifetime differences are not resolved. Retained recipe:
`.analysis/gpt-web/release-runtime-scene-owners-aux.json`.

Only the affected units were cold-replayed; no new independent paired
runtime test or whole-product closure is claimed.

## Runtime scene transitions and text surface transfer checkpoint

Eight more owners passed targeted cold linked replay (1,022 bytes):

| Owner | Address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| AssignFace | `0x44BEB0` | 33 | 1 |
| CreateHandle | `0x44BEE0` | 75 | 2 |
| ReleaseHandle | `0x44BF30` | 20 | 1 |
| UpdateRuntimeFrame | `0x428BC0` | 169 | 11 |
| UpdateRuntimeScene | `0x42AE50` | 596 | 45 |
| RestoreRuntimeSceneSelection | `0x42B330` | 39 | 6 |
| AdvanceRuntimeSceneSelection | `0x42B360` | 52 | 7 |
| DeleteRuntimeScene | `0x41D9B0` | 38 | 4 |

The complete scene-switch owner includes 521 instruction bytes, three
compiler-emitted alignment bytes and all 18 jump-table entries. The initial
592-byte candidate was not accepted. Bringing the real selection and scene
ownership callers into the LTCG context and correcting the nested switch
produced a 596-byte candidate with zero differences, including the 26 external
and 19 local address fields. The canonical frame-update unit now includes the
same real context and still compares exactly. The five runtime units passed
41 positive/negative linked oracle controls.

Maintained candidates, not exact owners:

- `ReadFromSurface` (`0x44CA40`): 201 target / 202 candidate bytes.
- `WriteToSurface` (`0x44CB10`): 217 target / 205 candidate bytes.
- `BlendToSurface` (`0x44CBF0`): 657 target / 663 candidate bytes (initially
  686). Includes A8/A1/A4 pixel paths and the observed lock/unlock behavior;
  550 positional byte differences remain.
- `ReleaseRuntimeSceneOwners` (`0x429400`): 163 target / 160 candidate bytes;
  18 identified address fields and 103 positional differences remain.
  Auxiliary destructor ABI and lifetime scheduling still need work.

No candidate receives exact credit. The prior four stack-slot differences in
`DrawOutlinedSurfaceText` remain; unsuccessful debug-text default reorder
trials were reverted to the original maintained source. Only affected units
were cold-replayed; no new paired runtime proof or whole-executable claim.

## GDI font and outlined text checkpoint

Two complete linked owners passed affected cold replay: the 222-byte
`DrawDefaultFontSurfaceText` at 0x44C750 (eight address fields) and the
111-byte `TextFontSettings` constructor at 0x44BE00 (four fields). The
constructor uses the real VC9 normal-COFF string destructor instance for
its exceptional path; its handler at 0x4957EB and unwind action at 0x4957E0
also match all 38 code bytes, four fields and 44 bytes of owned FuncInfo /
unwind data. The normal font wrapper retains its inlined string cleanup.
The target's 13-byte Gothic name plus terminator was checked independently.

The complete 525-byte `DrawOutlinedSurfaceText` at 0x44C830 is a natural
C++ candidate: it tests null text, selects the GDI font, sets transparent
background, draws six outline rectangles and the main text, and restores
the previous selected object. Using a real `RECT[7]` and `SIZE` extent
eliminated the aligned-stack frame and most stack-slot differences.
All six GDI address fields are bound; only offsets 79, 241, 326 and 502
still differ, corresponding to the saved GDI handle and bottom-edge
spill slots. Do not claim it exact. Retained recipe:
`.analysis/gpt-web/draw-outlined-surface-text.json`. No full replay or
paired runtime test was performed. The native gap after the constructor
contains several additional font methods not included in this checkpoint.

## Photo containment, line laser scoring and debug text lifecycle checkpoint

Four new complete linked owners passed targeted cold replay:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| PlayerCameraFrameContainsCircle | 0x464B40 | 228 | 3 |
| LoadRuntimeVersionData | 0x429070 | 174 | 15 |
| DebugTextOwnedStorage constructor | 0x401010 | 142 | 5 |
| ReleaseDebugTextManager | 0x401490 | 28 | 3 |

The containment predicate now has the exact 80-instruction inverse
rotation and radius-reduced bounds logic. The three existing dependent
owners (target-outside-field, target-health and camera exhaustion)
were selectively cold-replayed and remain exact. The combined replay
was interrupted before its final unit completed; the exhaustion unit
subsequently passed an independent cold build. No uninitialized Z
read was introduced.

The version loader opens th125.dat through the actual PBG session
provider, formats the version resource filename, publishes the size
and data pointer and reports either error path. Including the real
session implementation resolves the last parameter-register difference.
All four data strings were independently checked including terminators.

The full straight-laser photo score owner at 0x422520 is now a natural
C++ candidate (1194 target / 1194 source bytes). The candidate retains
the target-null gate, the two out-of-line animation registry calls,
target sprite overlap check, rotated photo rectangle, marker writes,
speed and width scoring and accumulated points. Both world and photo
samples advance by sixteen units, unlike the infinite-laser score path.
The first 1192-byte candidate had 43 of 44 native fields. The retained
typed vector version has all 44 fields with equal multiplicities,
23 normalized instruction-shape differences and 270 differing byte
positions. A scalar decomposition trial increased the shape differences
to 56 and was reverted. The retained recipe is
.analysis/gpt-web/line-laser-photo-operand-order.json.

The new debug text owned storage has size 0x1C84C, two embedded animation
VMs and 321 constructed entry timer slots (active queue capacity 320).
Its constructor and singleton release compare exact. The constructor's
vtable at 0x49E45C points to the six-byte storage-size query at 0x402AD0;
that entry and its candidate code were compared separately, without
separate exact credit. The allocation factory and release owner were
previously absent from the inventory. The full object view coexists
with the existing queue projection; the original nominal type remains
open.

Six additional complete debug-text candidates are maintained:

| Owner | Target / candidate bytes | Bound fields | Differing positions |
| --- | ---: | ---: | ---: |
| InitializeDebugTextManager 0x4010B0 | 391 / 386 | 18/18 | 382 |
| DebugTextOwnedStorage destructor 0x401240 | 475 / 430 | 40 candidate / 40 native | 83 |
| CreateDebugTextManager 0x401420 | 69 / 69 | 5/5 | 22 |
| ResetDebugTextDefaults 0x402E00 | 107 / 107 | 0 | 13 |
| UpdateDebugTextQueue 0x402950 | 356 / 335 | 5/5 | 340 |
| DrawDebugTextOverlay 0x402650 | 101 / 80 | 9/11 | 94 |

The initializer loads ascii.anm, registers the three callbacks at
priorities 4/72/46 and resets/binds sprite VMs 0 and 98. The actual
dynamic load graph restored the omitted filename field, but the
private receiver and second VM binding schedule still differ. The
destructor releases all three tasks and document slots 2 and 0, clears
the root and destroys the two VMs. Its two out-of-line destructor
calls correspond to native inlined frees; neither primary code nor
EH closure is exact. The queue ages live entries, advances timers
unless their pause gate applies, alternates colors and compacts
survivors. The nominal identity of the pause root at 0x4B68C0 remains
provisional. The overlay performs the two flushes and camera restore;
two native animation-manager reloads remain absent. Callback bodies
are also present but have no separate exact credit. Retained candidate
recipes in .analysis/gpt-web/ end in -ordered-review.json, sharing the
DebugTextOwnerOrdered producer.

All four new exact owners have 26 resolved address fields and passed
32 Oracle controls. The three affected camera owners were rechecked
at the final checkpoint. No full cold replay, new assembly, artificial
padding or independent paired runtime proof was added. Non-exact
candidates remain outside matches.csv.

## Stage scene ownership and photo capture geometry checkpoint

Four new complete owners passed targeted cold replay:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| CreateStageSceneStorage | 0x403980 | 159 | 7 |
| PrimeDeviceBackBuffers | 0x450B40 | 157 | 8 |
| CheckRotatedCapturePoint | 0x464740 | 218 | 3 |
| CheckRotatedCaptureCircle | 0x464920 | 542 | 3 |

The stage factory allocates the observed 0x377c-byte storage, constructs
the two embedded VM arrays, initializes scene storage and conditionally
destroys/frees it on failure. Its owner at 0x403980 is exact; its
compiler-generated EH handler at 0x495F0B and one allocation-delete
unwind action at 0x495F00 also compare exact (38 code bytes and 44 data
bytes, with four auxiliary address fields resolved). The typed owner
projection coexists with the already accepted AnimationVmArrayOwnerView
constructor at 0x4033B0 to avoid modifying widely shared input headers.
That constructor is not counted twice; nominal class unification and
whole-program integration remain open.

The complete StageSceneOwnedStorage destructor (0x403700, 603 bytes)
is now maintained as a 603-byte C++ candidate, with all 47 address
fields independently bound and four differing byte positions. It
removes three tasks under the runtime lock, frees the data/source/VM
allocations, releases the animation ID collection, tears down the
document slot, clears the two stage roots, and destroys the embedded
VM arrays. Its EH handler at 0x495C06, two array-destruction unwind
actions at 0x495BD0 and 0x495BEB, and FuncInfo/unwind map at 0x4AA5A0
compare exact independently (81 code bytes and 52 data bytes, seven
auxiliary fields). The remaining primary differences at offsets
468, 469, 533 and 538 are the register encodings for the reloaded
document pointer and second array address. The pointer/reference
variants, full initializer graph and actual document destructor
profile/caller graph did not change these four differences.
Do not claim the destructor as exact. Its retained recipe is
.analysis/gpt-web/destroy-stage-scene-storage-slot.json; the private
review-stage-scene-ownership-eh.py checks both EH closures, including
primary PDB data ownership. No EH auxiliary bytes were added separately
to the progress ledger.

PrimeDeviceBackBuffers clears and presents twice, resetting the
device independently on each failed Present, using the presentation
parameters at runtime +0xF4.

The two photo predicates now have exact complete C++ bodies in
PhotoPointCapture.cpp. The point test transforms to the rectangle's
local axes and compares both inclusive half-extents. The circle
intersection tests the two expanded strips, then the four corners
with a strict squared-radius comparison. TH128 supplied useful source
shapes; TH125's observed x87 rounding behavior was recovered by
retaining double half-extent expressions and reusing the original
center parameters for the rounded corner-relative coordinates. The
circle candidate converged from 495 bytes to 542 bytes with two
differing stack displacements, then 542/542 by storing rotated Y in
the original vector's Y member. The comparison does not add an extra
half-extent or radius-squared float rounding. No existing accepted
caller depended on PhotoPointCapture.cpp before this change; earlier
paired capture results are historical for the changed source.

All four new exact owners have 21 resolved address fields and passed
32 positive/negative Oracle controls. The final retained artifacts
and both exception closures were rechecked. No full cold replay,
new independent runtime equivalence proof, assembly or manual code
padding was added.

## Screenshot capture and presentation checkpoint

Two complete screenshot owners are now exact:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| RuntimeScreenshotWriteThread | 0x4297A0 | 293 | 29 |
| CaptureRuntimeScreenshot | 0x4298D0 | 524 | 39 |

The writer copies the runtime filename to a 4096-byte local buffer,
writes the 14-byte BMP file header, 40-byte information header and
640x480x3 pixel data, then closes the shared file, frees both buffers
and clears the thread slot. The capture owner waits for a previous
writer, acquires and locks the backbuffer, converts four-byte pixels
to bottom-up 24-bit BGR rows, builds the BMP headers and starts the
writer. The runtime screenshot state is observed at +0x6D0 and
presentation data at +0xF4. The native debug-print provider at
0x42B610 is a one-byte RET; it is not a newly credited owner.

The complete capture candidate went from 540 bytes to 524 bytes with
five differing positions using the actual hotkey and presentation call
graph, then to 524/524 exact by separating the row offset and destination
and source pointer initialization. All 68 address fields were resolved
and both owners passed eight linked Oracle controls. The writer also
passed its targeted cold replay after the capture source edit. All
four referenced screenshot diagnostic strings were compared including
their terminators. Native unsupported-format and allocation-failure
behavior is preserved rather than silently fixed; independent runtime
testing of the COM surfaces, failure paths and thread lifecycle remains
open.

The following complete source candidates are kept because they supply
real capture callers and the adjacent presentation graph:

| Owner | Native / candidate bytes | Independently bound fields | Differing positions |
| --- | ---: | ---: | ---: |
| PresentRuntimeDevice 0x44F290 | 119 / 126 | 15/15 | 119 |
| HandleRuntimeScreenshotHotkey 0x44F540 | 170 / 170 | 11/11 | 9 |
| CopyBackBufferToAnimationTexture 0x45FB20 | 313 / 311 | 3/3 | 48 |
| FlushAnimationBackBufferCopies 0x44DF20 | 48 / 58 | 2/2 | 56 |

The hotkey creates the snapshot directory, selects an unused numbered
filename and dispatches capture. The presentation owner retains the
failed-device reset sequence and timing updates. The copy owners
resolve animation textures, copy rectangles from the backbuffer and
invalidate four queued copy requests. The small hotkey candidate's
remaining differences are stack locations and size, not an unresolved
address field. The raw branch hit at 0x44543A for the flush owner is
a short-JL displacement byte, not an instruction boundary. Candidate
recipes and independent review records are in .analysis/gpt-web/
with the suffix -capture-context. These four owners do not enter
matches.csv.

No new assembly, artificial padding, whole-product replay or independent
runtime equivalence proof was added.

## Stage scene initialization and paced presentation checkpoint

The complete `InitializeStageSceneStorage` owner at 0x403480 now
matches 630/630 bytes, with all 21 address fields resolved and eight
positive/negative Oracle checks passed. Its native extent covers 178
instructions, two returns, and ten following INT3 bytes. The source
publishes the selected scene and resource owner, calls the recovered
stage loader, copies the camera record and sets the initial vectors
and distance, creates inactive update/draw/overlay tasks with priorities
13/2/5, and initializes the timer and state. The first 630-byte candidate
had 45 differing byte positions near the timer initialization. Unifying
the field projection and using a typed timer member method recovered
the complete native write order without altering existing timer code.
The real callback registration and animation manager caller context
preserves the compiler's private parameter conventions. The three
callback wrappers are retained source providers, not separate Exact
owners. The diagnostic error string matches the target's bytes including
its terminator.

Three additional full source candidates extend the screenshot and
presentation graph:

| Owner | Target / candidate bytes | Independently bound fields | Recipe in .analysis/gpt-web/ |
| --- | ---: | ---: | --- |
| PresentRuntimeFramePaced 0x44F440 | 243 / 250 | 24/24 | present-runtime-frame-paced-normal-clock.json |
| DispatchRuntimeFrame 0x44F310 | 290 / 279 | 27/27 candidate, 28 native | dispatch-runtime-frame-normal-clock.json |
| ResetAnimationBatchBuffers 0x458E90 | 56 / 56 | 1/1 | reset-animation-batch-buffers.json |

The paced owner implements the 60Hz clock interval and 3.5ms sleep
adjustment, screenshot dispatch, device reset recovery, presentation
timestamps and both timing callbacks. It still has an aligned frame
instead of the native PUSH/POP ECX frame; 236 positions differ after
independent address binding. The dispatch candidate executes tick tasks,
stops the worker for terminal results, schedules draw frames by the
signed draw counter and runtime frame-skip setting, clears texture
stage zero (the native COM slot is SetTexture, not SetVertexShader),
presents the frame and publishes processing time. The ordinary clock
provider recovers its stack parameter, but the callback manager argument
is still specialized away in this diagnostic: one native root read is
absent and 271 byte positions differ. The buffer reset candidate uses
both observed buffer extents, restores the cursors and clears counters;
23 positions differ due to register and store order.

Alternative texture accessors and separate document/index locals did
not improve the previously committed 311-byte backbuffer copy candidate.
Alternative timing-provider contexts did not solve all stack alignment
differences. The earlier accepted screenshot capture and writer
recipes remain unchanged and both pass their retained canonical
comparisons. All new work is ordinary C++ without added assembly,
manual padding or machine-code patches. No new independent runtime
equivalence proof or full cold replay is claimed.

## Runtime surface recreation follow-up

EnsureRuntimeSurfaces (0x42B210, 206 bytes) now compares exact with all
three address fields resolved. The published VM and document pointer
reads and a typed binding helper recover the native load sequence.
The committed recipe records eight linked Oracle controls and the
ReleaseRuntimeSurfaces companion regression. Both retained comparisons
were independently rechecked at this checkpoint (206/206 and 80/80).
Original source qualifiers and runtime equivalence remain unproved.
This supersedes the older surface-recreation candidate below.

## Stage script execution and distortion mesh checkpoint

Four new exact linked owners since the 329-owner checkpoint:

| Owner | Native address | Bytes | Resolved fields |
| --- | --- | ---: | ---: |
| PublishStageSceneMesh | 0x40ECE0 | 123 | 0 |
| CreateStageMeshRow | 0x42B0B0 | 168 | 5 |
| RefreshStageSceneMeshVertices | 0x40EC60 | 124 | 2 |
| HideStageSceneMesh | 0x40ED60 | 38 | 0 |

All four passed targeted cold replay and 24 total positive/negative
Oracle controls. The missing refresh owner was added to the inventory.
Publication copies adjacent rows into the animation-owned strip buffers.
Row creation allocates the doubled vertex buffer and initializes depth,
color and VM flags. The real 17x7, 17x17 and 16x16 construction contexts
and direct ID initialization recover the row creation ABI. Refresh
copies positions and clamps UV coordinates; hide clears the strip
visibility bit. Duplicate reset/hide implementations were consolidated
into StageSceneMeshGeometry.cpp, preserving the stronger reset candidate
and refresh implementation. Both affected exact producers were rebuilt.

Four complete non-exact source candidates are maintained:

| Owner | Native / candidate bytes | Remaining evidence |
| --- | ---: | --- |
| ExecuteStageSceneScript 0x405440 | 3124 / 3092 | 45 executable shape differences; 64 external fields and 28 local fields identified |
| StageSceneMesh constructor 0x40EA00 | 267 / 253 | Nine external fields identified; 257 differing positions |
| UpdateStageSceneStorage 0x403A60 | 1806 / 1853 | 54 external fields identified; 1625 differing positions |
| ResetStageSceneMesh 0x40EB10 | 325 / 325 | Six external fields identified; 11 differing positions |

The interpreter extent includes 3017 executable bytes, three existing
native alignment bytes, the 19-entry instruction dispatch table and
the seven-entry oscillator table. The candidate has 2986 executable
bytes. The complete source handles the observed opcodes, timed jumps,
vector/fog tween operations, script VM bindings, distortion mesh
replacement and oscillator modes. The independently reviewed slot
maps cover both table references and all 26 entries. Native EH metadata
at 0x4AA728 has two delete unwind actions, corresponding to the two
candidate cleanup actions; stack offsets and handler bytes are not exact.
Neither table-slot identification nor matching EH cleanup semantics
establishes a byte match. The reviewed target extent includes existing
alignment; no artificial padding was added to the source.

The stage frame update integrates camera normalization and publication,
object/script ticks, eight primary and three auxiliary animation VMs,
mesh visibility gating, wave/radial deformation and phase/RNG advancement.
The one unequal external data binding is the unsigned 32-bit random
conversion correction: native float 4294967296.0 at 0x4A28B8 versus
candidate double of the same value. All nine anonymous constants were
checked by decoded operand width and literal content, not positional
substitution. The reset candidate retains the stronger geometry
implementation; the operand-spelling experiment did not improve its
11-byte x87 scheduling difference. Preserve the reviewed candidate,
rather than adding artificial rounding or assembly.

Reproduction and independent diagnostic recipes are in
.analysis/gpt-web/execute-stage-scene-script-order.json,
construct-stage-scene-mesh-three-shapes.json,
update-stage-scene-storage-merged.json and reset-stage-scene-mesh.json.
All candidates remain outside matches.csv. No independent runtime
equivalence proof or whole-game build was added.

## Stage scene rendering, culling and resource loading checkpoint

The intervening commits before this pass completed the scene completion
lifecycle (create 94 bytes, destroy 215, release 29, register 229) and the
854-byte stage overlay at 0x4045E0. The starting checkpoint was 327 exact
owners and 62,565 bytes. The current pass adds two exact owners:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| DisableStageRuntimeFog | 0x429FA0 | 54 | 2 |
| LoadStageSceneStorage | 0x404F90 | 297 | 11 |

The fog helper flushes pending draws before changing cached fog enable
and returns the device HRESULT. The loader retains the source blob,
allocates and copies its stage data, loads the animation slot selected
by the variant bit, relocates the object table and instance/script
offsets, and allocates the VM array. The 297-byte loader converged
from 294 bytes/14 normalized instruction-shape differences to
297/0 with 17 register-encoding differences, then to exact using
typed data views and ordinary locals for allocation size, copy size,
source pointer and VM count. Both owners passed cold replay and eight
Oracle checks apiece. The overlay remained exact after sharing rendering
state definitions and correcting the counter view.

The retained complete non-exact owners are:

| Owner | Native / candidate bytes | Bound fields | Recipe in `.analysis/gpt-web/` |
| --- | ---: | ---: | --- |
| DrawStageSceneStorage 0x404170 | 1131 / 1133 | 80/80 | draw-stage-scene-storage-final.json |
| CullStageSceneObject 0x4049B0 | 1503 / 1492 | 11/11 | cull-stage-scene-object-counters.json |
| DrawStageSceneLayer 0x405160 | 722 / 719 | 29/29 | draw-stage-scene-layer-counters.json |
| UpdateStageSceneObjects 0x4050C0 | 154 / 152 | 1/1 | update-stage-scene-objects-locals.json |
| SelectStageRuntimeCamera 0x406FF0 | 62 / 70 | 1/1 | select-stage-runtime-camera-stage-main.json (historical, before counter-view cleanup) |

The main draw pass began with uncommitted source and 48 normalized
instruction-shape differences; an exploratory context reached 11,
and the retained full layer/renderer context has 13. The shared fields
at +0x3608/+0x360c/+0x3610 are accepted object, rejected object and
drawn primitive counters, not a vector. The layer traversal verifies
their uses and the distance-squared field at +0x27ac. Culling uses
sixteen box/central sample points, D3DX translation and projection,
and the native viewport bounds (128..512, 16..464). Vector and corner
construction experiments did not close the x87 scheduling gap. The
layer candidate includes variable-length primitive traversal, VM position
and scale, per-mode fog and depth-write changes, and visibility flags.
The object update advances active object VMs and clears the active flag
when no live script cursor survives. The last two small candidates
still differ in native private receiver convention and local layout.

The standalone layer/culling diagnostic context is stronger than some
combined variants; these recipes are not claims of whole-game closure.
The main draw pass now has genuine layer and renderer source providers.
All retained candidate fields above were independently mapped rather
than credited through positional normalization. The candidates are not
in the exact ledger. No new independent paired runtime proof, assembly
or manual padding was introduced. Only affected exact units were
replayed, not the entire corpus.

## Scene completion lifecycle and runtime surfaces checkpoint

Five new complete linked owners passed targeted cold replay:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| ReleaseRuntimeSurfaces | 0x42B2E0 | 80 | 7 |
| SettleSceneCompletionTiming | 0x40CD50 | 336 | 17 |
| CheckSceneCompletionCode | 0x40C7B0 | 79 | 0 |
| SetSceneCompletionCode | 0x40C800 | 53 | 0 |
| UpdateSceneCompletionState | 0x40CB90 | 437 | 15 |

The timing owner at 0x4B6780 starts and settles the real scene clock,
rounds the elapsed time to 0.0167-second intervals, encodes the completion
record and selects live publication or replay retrieval. The TH125
record arithmetic differs from TH11: the seconds field is modulo 1000,
the hundredths field modulo 100, and the checks use the corresponding
signed remainders. The record table root is 0x4B68CC, with live slots at
+0x20, replay records at +0x8F8 with stride 0x24, and record codes at
+0x4C. Accessor views avoid assuming full allocation sizes or counts.
All three timing/code owners were cold-replayed again after this cleanup.

The 437-byte update owner advances active frames and the timer, clears
the replay flag after 60 ticks, decreases and rounds score after 300
ticks, issues follower interrupts at the 96/128 vertical thresholds,
smooths the target position and updates the associated animation VM.
The complete C++ source converged from 454 bytes/26 normalized
instruction-shape differences through 453/18 and 453/14 to 437/0.
Typed vector operators and an explicit const-volatile published-position
read after VM lookup recover the native memory reload rather than
keeping a live x87 value across the call. The volatile-qualified view is
a reconstruction of the observed reads, not proof of the original
declaration or of cross-thread synchronization.

Two additional complete non-exact candidates are retained:

| Owner | Target / candidate bytes | Fields | Recipe in `.analysis/gpt-web/` |
| --- | ---: | ---: | --- |
| EnsureRuntimeSurfaces 0x42B210 | 206 / 206 | 3/3 | ensure-runtime-surfaces.json |
| InitializeSceneCompletion 0x40CF00 | 630 / 629 | 28/28 | initialize-scene-completion-id.json |

The surface creation candidate acquires two render-target surfaces,
initializes animation scripts 82/85/82, copies a fallback camera and
acquires the back buffer. It differs in 18 byte positions, corresponding
to three swapped independent VM/document pointer load pairs. Explicit
local VM pointers did not improve the scheduling, so the simpler
variant was retained. Its companion release owner is exact.

The scene initialization candidate resets the timer, copies the name,
creates follower/name/position animations and other effects, formats
the name, queues the sound, updates the two child durations and computes
the initial score. It retains the actual decoded script operand, which
the native initializer replaces with the current scene timer. The
second version uses an explicit animation ID and assigns the duration
parameter, retaining the native two-stack-argument cleanup. All 28
native address fields have independently identified matching source
fields; 12 normalized instruction differences and 201 differing byte
positions remain. The owner includes the two child-found blocks after
its RET. The original requires a valid name and the expected animation
children; the candidate does not establish those runtime preconditions.
The creator and right-aligned text providers remain non-exact elsewhere.

All five exact owners have 39 resolved address fields and passed 32
positive/negative Oracle controls; the three-owner record-view regression
passed a further 16 controls. No full replay, new independent runtime
proof, assembly or manual padding was added. Existing provider code was
not rewritten. The whole-game build and runtime equivalence remain open.

## Frame timing lifecycle and infinite laser photo scoring checkpoint

Five complete linked owners passed targeted cold replay:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| DrawRuntimeFrameRate | 0x41AE80 | 220 | 10 |
| RegisterRuntimeFrameTiming | 0x41AC10 | 86 | 3 |
| RuntimeFrameTimingOwner::~RuntimeFrameTimingOwner | 0x41AC70 | 95 | 11 |
| CreateRuntimeFrameTiming | 0x41ACD0 | 90 | 6 |
| ReleaseRuntimeFrameTiming | 0x41AD50 | 29 | 3 |

The frame-rate draw owner uses the verified debug-text Print provider and
its returned ID, the native 30/40 FPS color thresholds, modes 4 and 15,
position (588, 470), format and 0.05 bias. It restores white after printing.
The lifecycle allocates and clears the 0x8c-byte object, publishes the
singleton, registers an active priority-65 draw task, unlinks it under
critical section zero on destruction, and conditionally frees the singleton.
The actual task-registration and animation-manager caller graph recovered
the factory and registration register conventions. An explicit local
singleton pointer and null check recovered the release owner. The latter
was absent from the initial inventory. All 33 address fields and 40 Oracle
controls passed. A combined regression command was interrupted during the
last registration build; its single-unit cold replay then passed. All five
retained canonical comparisons are current after the final source edit.

The complete new infinite-laser photo scoring candidate
(`InfiniteLaserPhotoView::ScorePhoto`, 0x424140, 1139 target bytes)
has converged from 1161 bytes/108 normalized instruction-shape differences,
through 1143/36 and 1129/29, to 1129/22. Separate typed 2D rotated-position
and extent values recovered the native aligned frame. The world-space
sample starts eight units from the origin and advances sixteen units;
the rotated photo-space sample advances by its original eight-unit
polar step. Preserve this distinction: the target tail adds the two
undoubled local-step components, rather than the doubled world step.
The owner performs boss VM overlap checks, inclusive rotated-frame
tests, native sample marker writes, width-tier scoring and accumulation
of points. The retained recipe is
`.analysis/gpt-web/infinite-laser-photo-extent.json`. All 31 candidate
address fields are independently bound; the native has 34, including
three additional animation-manager root loads. The independent comparison
has 1013 differing byte positions after address binding. This is a full
candidate, not exact credit.

The earlier LineLaserUpdate frontier was inspected again; its target's
temporary Z is not initialized on the growth path, although the
subsequent XY tests ignore it. Keep the defined C++ initialization rather
than introducing an uninitialized read to obtain matching bytes.
No source change was made to that owner in this checkpoint.

No new independent runtime equivalence test or whole-game closure is
claimed. All newly added/revised functions are natural C++; the existing
polar support provider, which contains inline assembly, was not changed.
No manual padding or machine-code patches were added.

## Secondary program, runtime timing and infinite area checkpoint

Seven new complete linked owners passed targeted cold replay:

| Owner | Target | Bytes | Address fields |
| --- | --- | ---: | ---: |
| PopSecondaryValue | 0x4696B0 | 83 | 1 |
| BeginSecondaryStackFrame | 0x469710 | 64 | 0 |
| EndSecondaryStackFrame | 0x469750 | 41 | 0 |
| FindSecondarySubroutine | 0x469510 | 126 | 0 |
| SecondaryManagerProgramView::Initialize | 0x469610 | 28 | 1 |
| SecondaryManagerProgramView::Select | 0x469630 | 36 | 1 |
| UpdateRuntimeFrameTiming | 0x41AD70 | 257 | 8 |

The pop, initialize and select owners were missing from the provisional
inventory. The generic typed stack operations and frame lifecycle preserve
the original stack index/underflow protocol. The program manager view has its
program pointer at TH125 +0x11ac, rather than the reference game's layout.
The subroutine search uses the sorted name table at +0x8c and skips the
16-byte body header. The program view models only the observed prefix and
does not construct an incomplete object or invent an extension implementation.
Runtime timing uses the 4-byte-packed FPS state, the real ReadSceneClock
provider, the scene flags at +0x60, and the runtime frame-skip byte at +0x1e6.
The native timing root at 0x4B6790 is also established by the allocation owner.
All eleven exact address fields were resolved; 44 positive/negative Oracle
controls passed (four per field-free owner, eight for the others).

Three new complete non-exact owners are maintained:

| Owner | Target / candidate bytes | Fields | Recipe in `.analysis/gpt-web/` |
| --- | ---: | ---: | --- |
| PushSecondaryValue 0x469660 | 71 / 70 | 0 | push-secondary-value.json |
| SecondaryProgramView::Install 0x469300 | 513 / 513 | 3/3 | install-secondary-program.json |
| InfiniteLaserAreaView::ApplyArea 0x4245C0 | 1576 / 1567 | 48/48 candidate; 49 native | infinite-laser-area-nested.json |

The push candidate folds the pointer addition into its payload store, rather
than the native separate ADD and store. The full program installer validates
the SCPT signature/version, builds or merges the sorted subroutine table,
publishes the new file and calls the virtual extension handler. All three
CRT call targets are independently bound. The 513-byte candidate has 349
differing positions after binding; file-slot, integer-count and /Os trials did
not improve the complete match and were reverted. The original three-owner
lookup/selection context was cold-replayed again after restoring the source.

The infinite area owner samples the beam at sixteen-unit intervals,
rechecks distance before optional reward emission, clips effect emission to
the playfield, preserves or truncates the leading run and creates line lasers
for later surviving runs. The new line configuration is zero-initialized,
not copied from the infinite beam. The source converged from 1617 bytes/158
normalized instruction-shape differences through 1590/99 to 1567/38 by
retaining the x87 distance expression and nesting the hit-processing branch.
All 48 candidate fields were independently bound; the only native-only field
is one 32.0 constant reference. It retains the native fixed 256-marker buffer.
The retained version has 1024 differing byte positions after binding, so
neither the shape metric nor the near-equal extent is exact credit.

The existing 791-byte InitializeSoundEffects frontier was also cold-built
with the actual loading-thread provider and dynamic initializer caller
(`sound-init-actual-loader.json`). It still has six differing register-encoding
bytes in the failure logger and all 28 address fields, while the 796-byte
LoadSoundEffectVoice and 272-byte SetPrimaryAudioFormat contributions are
exact in that diagnostic. No sound source or accepted recipe changed.
No new independent paired runtime tests or whole-game closure are claimed
for any of these owners. New source is natural C++, with no assembly or
manual padding; existing support dependencies remain unchanged.

## Secondary script value accessors

Three complete linked owners in `src/SecondaryScriptValues.cpp` now pass
targeted cold replay: `ReadSecondaryIntReference` (0x468F40, 100 bytes,
one field), `ReadSecondaryFloatReference` (0x468FB0, 145 bytes, three
fields) and `SecondaryFloatDestination` (0x469080, 89 bytes, two fields).
The TH12 source shapes were adapted to the verified TH125 stack prefix:
data at VM +8, top at +0x1008, frame at +0x100c, global owner at +0x1014.
Positive references address the current frame, -1 reads a typed stack
value, and other negative references invoke the global interface.
Each exact owner passed eight Oracle controls and the three-owner
selective regression after exploratory source changes.

Three additional complete candidates in the same translation unit have
reviewed native boundaries and independently bound fields:

| Owner | Target / candidate bytes | Remaining differences |
| --- | ---: | --- |
| ReadSecondaryIntArgument 0x468DF0 | 146 / 146 | Two positional bytes: add -4 vs sub 4 |
| ReadSecondaryFloatArgument 0x468E90 | 175 / 179 | Extra initial result spill; 151 differing positions |
| SecondaryIntDestination 0x469050 | 48 / 48 | Two positional bytes: order of address additions |

The unsuccessful common-pop and result-lifetime experiments were reverted.
Do not introduce undefined underflow return values to remove the float
argument's initial spill. The best source keeps the observed input seed.
The integer destination abuts the next owner without padding. All four
candidate address fields match native multiplicity; no candidate exact
credit or independent runtime proof is claimed. The three exact and
three candidate recipes share the same cold producer. Private recipe and
independent review JSON files are in `.analysis/gpt-web/`.

Additional curved-area cursor and loop-increment trials preserved the
prior 819-byte/four-difference frontier, not an exact match. The curved
photo scoring candidate's retained global-root variant is 772 bytes
for a 774-byte target; two further lookup shapes emitted 780 and 786
bytes and retained one more of the target's animation-root loads,
but still had register and stack layout differences. Keep the committed
772-byte candidate and its private evidence. These trials were not
credited as new exact bytes.

## Curved laser retirement, area clipping and photo clear checkpoint

Two new complete linked owners passed targeted cold replay with eight
Oracle controls each: `CurvedLaserTransitionView::Transition`
(`0x427E50`, 435 bytes, 22 address fields) and `ClearLasersInPhoto`
(`0x4205A0`, 119 bytes, one field). The curved retirement visits every
third node for rewards and effects; natural typed vector copy and the
order of the read-only node pointer and loop counter restored its
original register allocation. The photo rectangle dispatch publishes
the center/extent, gates on state and active status, and preserves the
next link across virtual calls. Its real caller is `UpdatePlayerPhoto`
at 0x43168D. The previously provisional void declaration is now an int
return in a shared interface. No other exact context depends on that
changed caller. Existing photo-update runtime evidence is historical
with respect to the corrected declaration; it was not rerun here.

The previously split `0x427B10` / `0x427B54` inventory entries are
one complete 819-byte curved area owner. The latter address is an
internal branch target after the protection gate and uses the live
incoming stack frame. The actual virtual entry is 0x49EF88. The complete
`CurvedLaserAreaView::ApplyArea` candidate implements circle sampling,
every-third-node effects and optional rewards, all-hit removal,
leading-run removal, trailing truncation and full 32-byte node
compaction. It has converged from 847 bytes/28 normalized instruction
differences to 819 bytes/0 normalized instruction differences, with
four positional byte differences remaining. All 22 source and native
address fields are independently identified with equal multiplicities.
The four bytes are the encodings of two independent loop-variable
reloads after effect emission (offsets 479, 481, 483 and 485).
The alternate initialization order moves the mismatch to the entry
stores; it does not establish exactness. Keep the best candidate and
its receipt, `curved-laser-area-pointer-const.json` in
`.analysis/gpt-web/`. Review the matching report from
`review-area-program.py` before further trials. No exact credit for
this owner. No independent paired runtime test was added for the
three owners, no ASM or manual padding was introduced, and the
existing support implementations are unchanged.

The additional complete bullet-pool retirement candidate
`DespawnAllBullets` (`0x40BFD0`, 55 native / 53 candidate bytes) has
both address fields bound. Only the native ECX stack save/restore is
missing in its best natural loop; no padding was added. The complete
curved photo scoring owner `0x427800` is also retained as a candidate
(774 target / 772 candidate bytes, 24/24
source fields independently bound, 26 native fields).
It recovers both inlined VM-list lookups, boss-image overlap and the
speed/width score tiers. Native-only address targets: [['DIR32', '0x4d0cb4', 2]].
See `bullet-despawn-all-loop.json` and `curved-laser-photo-global.json`, with
their reviewed reports. These two candidates have no exact or new
runtime proof.

## Infinite laser transition and line area splitting checkpoint

Four more complete linked owners passed targeted cold replay, with eight
Oracle controls per owner: `OpenSharedFileForRead` (`0x4634B0`, 180 bytes,
17 address fields), `ApplyLaserArea` (`0x420730`, 92 bytes, one field),
`TransitionActiveLasers` (`0x420790`, 48 bytes, one field), and
`InfiniteLaserTransitionView::Transition` (`0x424BF0`, 718 bytes, 29 fields).
The file-open source was already present; the actual read/close caller
context and both native log strings are now verified. The two manager
dispatchers preserve the next link before calling the per-laser virtual
method; the circular dispatcher also publishes the query center.

The infinite transition counts every sixteen-unit segment but emits
animations only inside the 16-unit margin and optional rewards inside the
32-unit margin. The candidate converged from 708 bytes/45 normalized
instruction-shape differences through 712/20 and 718/6 to 718/0. Distinct
inline clipping tests recover the non-realigned native frame. Returning the
actual AnimationVmId from the creation helper rather than discarding it
inside a void helper separates the ID result slot from the double-precision
position temporary, eliminating the final 43 positional differences. Keep
the existing reward, RNG and animation providers in the accepted context.
Three apparent aligned interior pointers are NLB/ENB locale tags, not code
references; the actual vtable entry is at 0x49EFE0.

Two new complete natural C++ candidates are retained:

| Owner | Target / candidate bytes | Diagnostic evidence | Recipe in `.analysis/gpt-web/` |
| --- | ---: | --- | --- |
| LineLaserAreaView::ApplyArea `0x4229D0` | 1517 / 1533 | 86 normalized shape differences; all 39 candidate fields independently bound | `line-laser-area-second.json` |
| InfiniteLaserProgramView::AdvanceProgram `0x424FE0` | 179 / 175 | 18 instruction-shape differences; neither owner has external address fields | `infinite-laser-program-increment.json` |

The area owner includes the full fixed-size sampling buffer, circle test,
reward and animation emission, leading removed run, surviving run
shortening, and allocation/list publication of later surviving segments.
The first candidate was 1569 bytes/137 shape differences. The third trial
restored the missing security-cookie call but added a float constant and
worsened shape differences to 113. The separate animation ID experiment
did not materially improve the second version. Both experiments were
reverted. The target has 40 external address fields including three
security-cookie checks; the retained candidate has 39, missing one cookie
check. It retains the native 256-sample buffer contract. The infinite
program candidate handles all four observed command cases and default
advance, but the compiler coalesces cursor stores and changes register
allocation. See `review-area-program.py` and the recipe-specific reviewed
JSON for the independent diagnostic field bindings. Neither candidate is
credited as exact. No new independent runtime equivalence proof is claimed
for any of the six owners. No new ASM or manual padding was introduced;
existing support implementations remain unchanged.

## Straight laser transition, replay read and contact checkpoint

Two new complete linked owners passed targeted cold replay and eight Oracle
controls each: `ReadSharedReplayBytes` (`0x4635D0`, 69 bytes, four fields)
and `LineLaserTransitionView::Transition` (`0x422FC0`, 579 bytes, 26 fields).
The replay reader captures the shared file handle across allocation and
closes it on allocation failure. The transition walks sixteen-unit laser
segments, publishes their animation VMs, optionally emits rewards after the
bounds check, and changes the retirement state. This is the whole native
owner (159 instructions), not a partial match.

The transition's candidate sizes / normalized shape differences converged
561/25, 550/16, 579/8, then 579/0 with one remaining register-encoding
byte at the reward call. Adding actual capture and random-number support
sources to the LTCG context resolved that last byte without source-level
register directives or padding. Keep the accepted manifest context. Both
retained receipts were checked again after the candidate commits.

Three other full natural C++ candidates are now maintained:

| Owner | Target / candidate bytes | Bound external fields | Diagnostic recipe in `.analysis/gpt-web/` |
| --- | ---: | ---: | --- |
| CurvedLaserTurnView::TurnAndAccelerate `0x427190` | 137 / 142 | 5 | `curved-laser-turn-normal.json` |
| LineLaserContactView::Contact `0x423210` | 278 / 272 | 3 | `straight-laser-contact.json` |
| InfiniteLaserContactView::Contact `0x424EC0` | 278 / 272 | 3 | same recipe, second member |

The turn owner updates angle, speed, polar velocity and timer; expiry
clears its action bit. Both contact owners rotate a point into local laser
coordinates and test the radius-expanded rectangle. Their separate native
vtable entries and linked primary contributions are reviewed. All eleven
external fields were bound independently of candidate instruction offsets;
external target multiplicities agree. See the local diagnostic
`review-turn-contact.py` and `turn-contact-reviewed.json`. The turn still has
six normalized instruction differences; the contact frame alignment and
x87 spill scheduling are not exact. Strict/fast float-profile and temporary
expression experiments did not eliminate the differences. The better source
variants were restored. No exact credit or new independent paired runtime
proof is claimed for the candidates, nor new paired runtime proof for the
two accepted owners. Existing assembly-containing support dependencies were
not rewritten; all newly recovered owners use natural C++.

## Straight laser update, program and sound loading checkpoint

Since `50c80e5`, four more complete owners passed targeted cold replay:
StopSessionSoundEffects (`0x41E380`, 77 bytes, normal COFF),
ResetSoundManagerEffects (`0x452A20`, 187 bytes),
StartRuntimeSoundLoading (`0x451D20`, 66 bytes), and
RuntimeSoundLoadingThread (`0x451E30`, 57 bytes). The latter was missing from
the original inventory. All 24 external fields across these four owners are
resolved; each of the three linked units passed eight Oracle controls.
The sound-loading probe retains a dynamic initializer call so LTCG does
not specialize away the manager argument in the actual thread call. The
startup clears the full 0x539c-byte manager. The worker's original cdecl
entry is cast to the Win32 thread callback type, as in the observed target
and TH11 reference. No new runtime fixture proof is claimed for these owners.

The line and curved repeated-turn controls (`0x421530` and `0x427070`,
284 bytes each) now use one natural C++ implementation in
`src/LaserDirectionControl.hpp`, with their distinct sound member offsets
0x638 and 0x630. Both complete owners passed selective cold replay after
sharing the implementation; six address fields and eight Oracle controls
per owner passed. No new paired runtime evidence is claimed.

Two substantial non-exact owners are now maintained in C++:

| Owner | Target / candidate bytes | Evidence | Diagnostic recipe in `.analysis/gpt-web/` |
| --- | ---: | --- | --- |
| LineLaserUpdateView::Update `0x421740` | 1179 / 1166 | 29/29 candidate external fields; 13 normalized instruction differences | `line-laser-update-second.json` |
| LineLaserProgramView::AdvanceProgram `0x420B50` | 1548 / 1540 | 24 external fields and seven local fields identified; exact 16-byte index map; 31 normalized executable instruction differences | `line-laser-program-fourth.json` |

The straight laser update includes action rescans, wait/protection counters,
length and travel limits, boundary and player contact, and VM advancement.
The remaining native-only external field is the double 1.0 multiply in the
timer subtraction; the compiler simplifies it away. The C++ candidate
initializes a scratch Z coordinate to avoid undefined use, unlike the native
XY path. Review x87 scheduling and the real call contexts rather than adding
redundant storage or padding. See `line-laser-update-reviewed.json`.

The program extent includes 1512 executable bytes, five 32-bit switch
addresses, and sixteen byte indices; the old 1512-byte inventory extent
excluded the tables. The four trial contexts converged from 1588 to 1540
bytes, with the full-contribution diagnostic difference count falling from
84 to 39. Restricting the comparison to executable instructions gives 31
normalized shape differences (excluding the tables).
The index map and corresponding five case paths agree. The indexed
`g_BulletSprites` global at 0x420E63 must not be confused with the manager's
0x4fc0d8 member displacement. See `line-laser-program-reviewed-fourth.json`.
Both large owners remain candidates; neither receives exact byte credit or
new paired runtime claims. The unsuccessful infinite-laser update local-value
and vector-operator trials were reverted to the previous better source.
The 83-byte AdvanceStageTimer near-match is also left unchanged: its shared
translation unit would affect 33 accepted units in 18 build contexts.

## Infinite laser and motion frontier

Four additional owners pass targeted cold comparison: SetStageTimer
(`0x402CF0`, 59 bytes), curved-laser wait control (`0x427310`, 57 bytes),
ResumeSessionSoundEffects (`0x4300F0`, 50 bytes), and
InitializeSoundManagerQueue (`0x453870`, 80 bytes). The last two use
normal COFF; the queue initializer clears the full 0x539c-byte manager and
establishes 69 voice/metadata associations. The stage-vector-tween regression
also passed. Both new linked units passed eight Oracle checks each.

The following **non-exact natural C++ candidates** are compiled and retained.
Their external fields were independently identified using symbol/global
addresses and constant contents; the native and candidate external target
multiplicities agree. No matches.csv credit or paired runtime proof is
claimed for these candidates.

| Owner | Target / candidate bytes | External fields | Diagnostic recipe in `.analysis/gpt-web/` |
| --- | ---: | ---: | --- |
| Infinite laser initialization `0x423330` | 551 / 531 | 13 | `infinite-laser-family.json` |
| Line laser drawing `0x421BE0` | 182 / 181 | 12 | `straight-laser-draw.json` |
| Infinite laser drawing `0x423890` | 182 / 181 | 12 | `infinite-laser-draw.json` |
| Line acceleration `0x421650` | 231 / 216 | 5 | `laser-acceleration-reference-profile.json` |
| Curved acceleration `0x427220` | 231 / 216 | 5 | same recipe, second member |
| Infinite laser update `0x423560` | 816 / 820 | 20 | `infinite-laser-update-contact-vec3.json` |
| Laser/player contact `0x43A490` | 593 / 597 | 7 | same recipe, contact helper |

The update's 816-byte full target includes 798 executable bytes, the
native two-byte alignment and four 32-bit switch entries. Its five
owner-local fields (table reference and four entries) were checked against
the four phase thresholds, not treated as executable instructions. The real
contact helper recovers its private EAX/stack argument convention in the
update context. Remaining differences include the order of the angle store,
the x87 velocity scale load and virtual capture argument scheduling.
The contact helper still differs in stack temporaries, repeated extent
scaling and x87 return cleanup. Initialization and both acceleration owners
need natural stack/float scheduling convergence; neither explicit local
alignment nor redundant storage was retained merely to obtain a match.
Draw owners need the original renderer argument convention.
See the local `review-laser-owners.py` and `laser-frontier-review.json`
for the diagnostic field review. These diagnostic builds do not replace the
exact acceptance recipes.

## Straight laser initialization and audio teardown

Four new owners passed selective cold replay: `ReleaseSoundManager`
(`0x452250`, 275 bytes, 25 address fields), `StopRuntimeSoundThreads`
(`0x451D80`, 173 bytes, 13 fields), `LineLaserColorScript` (`0x420B10`,
57 bytes, two fields, normal COFF) and `LineLaserInitializationView::Initialize`
(`0x420800`, 772 bytes, 16 fields). The 57-byte callback was missing from the
previous inventory. The new initializers/teardown owners have no separate
runtime-fixture evidence; the linked comparison is not whole-program closure.

- The sound release uses the TH125 69-voice and 58-sample tables, rather than
  TH12's smaller tables. Its two address fields at offsets 54 and 61 denote
  the voice-table end/sample-table start at `g_BulletSoundPlayer + 0x2000`;
  the diagnostic anchor allocator initially associated them with an unrelated
  import. The accepted manifest binds the actual array boundary.
- The straight-laser candidate converged from 686 bytes/100 normalized
  instruction-shape differences to 746/50, 772/15, 772/8, then exact 772/0.
  The winning natural C++ uses a typed configuration projection, explicit
  sprite descriptor selection and hook publication, a reusable integer-frame
  timer setter, a local sound index, and rounded geometric values retained
  across the final polar conversion. Keep the independent member-pointer
  caller and normal-COFF color callback in the linked context. This gives a
  complete recovered owner, not merely its leaf helpers.
- The remaining 791-byte sound-effect initializer still has six positional
  byte differences in the WAV failure logger. Directly passing the indexed
  filename expression to `AppendLog` produced the same six differences,
  so the maintained source and prior best diagnostic were preserved.

## Camera / photo core (most recent work)

The latest sessions targeted the camera/photo gameplay. Exact so far:
`ExhaustPlayerCamera`, both angle-to-player helpers, distance/vector/polar/
absolute helpers, shot angle difference, target outside-field and health,
VM-presence check, photo bonus VM setup, child/secondary animation creators,
bullet/laser capture selection and nearby-point counters. Not yet exact (shape
diffs in their best contexts): `ReleasePlayerCamera` 4, `CapturePlayerCameraEnemies` 9,
`PlayerCameraFrameContainsCircle` 11, `BeginPlayerCameraShot` 21,
`UpdatePlayerCameraAnimations` 21, `ChargePlayerCamera` 29, `PlayerCameraHasTarget` ~30,
`SummarizeShot` 40, `MovePlayerCamera` ~50, `UpdatePlayerCamera` ~30-60,
`SubmitPlayerCameraPhoto` ~230. `DisplayPlayerCameraPhotoBonuses` (`0x433C20`) and
`UpdatePlayerPhoto` (`0x430AD0`) have complete nonexact source candidates
in `src/PlayerCameraPhotoBonuses.cpp` and `src/PlayerPhotoUpdate.cpp`; see
the function ledger for their historical paired-fixture evidence.

The cold `UpdatePlayerPhoto` graph emits 7,771 of the native 8,051 bytes,
up from 6,627 after recovering the unrolled crop tests and six-pixel ramp
groups. All 116 emitted fields bind (123 native). Call multiplicities agree;
two animation-manager loads, five player loads and 7,670 positional
differences remain. The typed VM lookup and real varying-manager context
restore three of the missing loads. The root now calls the existing VM
position/visibility and scene-message owners, and emits the angled
border path before the axis-aligned fallback as in the target.

The native photo path writes only the byte-wide pacing counter. The old
four-byte store fails the adjacent-byte control. The crop/ramp checkpoint
passed 49,152 guarded native/source pairs across the frame-one copy queue,
frame-two surface borders, indicators and bonus tail. After switching to
the typed VM handles, 30,720 new surface-border and indicator pairs
passed. A separate 12,288-pair phase-two fixture now runs the source
factory, geometry refresh, VM pool/initializer/registration and triangle
fill. It includes both pixel widths and cyclic fractional corners; the
script interpreter remains native. None covers live capture/save/flash
execution. The complete diagnostic is
`.analysis/player-photo-update/typed-handles-integrated.json`.

Two direct callees pass full cold PE/MAP/PDB comparison and eight Oracle
controls each: `RefreshPhotoAnimationGeometry` (`0x42FEF0`, 352 bytes,
one field) and `CreatePhotoAnimation` (`0x4358A0`, 196 bytes, 11 fields).
Publishing layer zero before copying position preserves the factory's
native scheduling. The distinct marker factory, VM position sum, planar
rotation and directed triangle fill are maintained candidates, not exact.
`ClearLasersInPhoto` also passed its targeted replay. The comparison of
the two animation callees does not establish runtime or whole-product closure.

Four success-path record owners also compare exactly: `AddPhotoScore`,
`CurrentPhotoSceneScore`, `CurrentBestShot` and `CurrentPhotoQuality`
(141 total bytes, 11 resolved fields). Linking them into the full photo
graph preserved the owner length and field count in the pre-handle context.
The actual scene timer ratio is rounded to float before conversion to a
percentage. All seven affected units cold-replayed.

The larger `ClearEnemiesInPhoto` dependency (`0x412660`) is maintained in
`src/PhotoEnemyCapture.cpp`: 825 of 852 bytes, 708 differences, all 39
fields bound. Separate early guards restore the native eligibility branch
layout. A 6,144-pair fixture covers capture animation, marker/removal flags,
script restart and RNG with the pinned circle and polar helpers and a full
reward pool; it does not cover live drops or script heap freeing.
Linking this graph preserves the primary photo owner's 7,670 differences.

The 112-byte script reset has 23 differences. Its allocation-list release
helper at `0x40F830` passed a cold 45-byte comparison with both free calls
resolved and eight Oracle controls. All eight affected selectors replayed.

The maintained `TickPhotoEnemyMotion` (`0x411210`) emits 4,109 bytes
against 4,094 native, with 3,823 positional differences and all 130
address fields bound. Before the lens precision correction below it
emitted 4,081 bytes with 3,796 differences. The typed pair tween restores a shared return slot at
all four call sites. The real scheduler (`0x468D60`, 143/140 bytes, 134
differences, three fields) and interrupt selector (`0x4189F0`, 528/528
bytes, 71 differences, six fields) improve the tick. The selector's
remaining differences are timer/flag scheduling and register restores.
The scheduler has another native call at `0x43F9E6` outside this link graph.
Four affected exact units cold-replayed; the primary photo result is unchanged.

The actor fixture passed 6,144 early-exit pairs and 6,144 successful tick
pairs, including a deferred root instruction, active/secondary VM list
lookup, parent offsets, and status timer expiry. A direct selector fixture
passed 6,144 pairs covering shot priority, timer thresholds, and the
`BossEscape` path. The interpreter and planar/rotation primitives are shared;
child-context release, live contacts, and animation recreation are not
validated. Flooring the wide product instead of rounding to float first
fails the earlier negative control.

A further 12,288 guarded lens ticks compare undeformed samples, live
vertices and published rows across 2/4 row and column counts, radius
growth, scene 111, and both CRT math modes. Both sides import the same D3DX
normalize implementation. The time-scaled phase increments narrow before
addition; the wide-product control differs at actor offset `0x3A6C` on
phase cancellation. All four affected exact units still replay. This fixes
a state difference despite increasing the positional difference count.

The real actor body removes the last 19 differences in
`FinishEnemyPhotoCapture` (108 bytes, two fields). `ActorPose::AdvanceVelocity`
(110/6) and `EnemyAngleDifference` (101/3) also passed cold comparison,
all with eight Oracle controls. Only the four affected units were
replayed. `ComposePosition` is 309/309 with 14 stack-slot differences
after preserving wide clamp comparisons. Component-wise linear updates in
`ActorPose::Integrate` restore the two distinct quantizer calls. Capturing
the polar radius once restores the 243-byte length (101 differences, nine
fields); radius spills and the polar sum are still non-exact. The primary
photo comparison is unchanged. `ActorPairTween::Step` is 673/663 bytes with four fields and
566 differences. All 6,144 guarded pair cases passed, covering endpoint,
incremental, Hermite and easing paths. Its factor at `0x41A290`
passed cold comparison (39 bytes, one field) and eight Oracle controls;
only four affected units replayed. Scratch:
`.analysis/player-photo-update/enemy-frontier/actor-integrate.json`.

The tick's post-shot branch now uses the real `FinishShotEnemy` at
`0x412210`. The typed reward and position references keep the two live
addresses in their native registers. A varying-state RNG caller in
`AnimationScriptFloat.cpp` restores the reward call's argument schedule.
The whole 347-byte owner passed cold comparison with 18 resolved fields
and eight Oracle controls; only six affected units were replayed.
A 1,536-pair fixture covers live and full reward pools, positioned sound,
the optional callback, and VM allocation with and without the lock. The
reward allocator, ellipse primitive and VM interpreter are shared native
dependencies in that fixture. `ShotRewardBurst::Scatter` at `0x40FBA0`
also passed cold comparison (365 bytes, 23 fields, eight Oracle controls).
Converting the unsigned random draws to float before scaling restores
the native bias width. Resetting the two counters together restores the
single exit, and separate X/Y origin snapshots preserve the x87 loads.
Only the finish and scatter units replayed for this change. Another
6,144 paired actor ticks exercise the post-shot return, RNG and callback
with no drops, and verify that the script timer does not advance on this
exit. The receipt-verified full graph still emits 4,109 actor bytes and
7,771 photo bytes with the same differences. Scratch:
`.analysis/player-photo-update/enemy-frontier/actor-shot-integrated.json`.

The scatter's other caller, the release helper at `0x40FB70`, is used by
opcode `0x199` in the 17,800-byte `DispatchEnemyScriptHigh` at `0x413110`.
The opcode uses the embedded reward burst at actor-motion `+0x2794` and
world position at `+0x34`. The verified 357-byte index at `0x417508` maps
raw opcodes `0x100..0x264` to 152 destinations in the pointer table at
`0x4172A8`; Ghidra's case labels name the slots, not the raw opcodes.
Scratch: `enemy-dispatch-high-opcodes.json` in the same frontier directory.

[`src/EnemyScriptHigh.cpp`](../src/EnemyScriptHigh.cpp) now reconstructs
all 172 non-default raw opcode cases. The private `high-dispatch/` fixture
passed 31,872 guarded pairs over twelve x87 profiles: 166 raw opcodes at
149 of 151 non-default destinations. The encrypted scene-completion name
cases (`0x1A6/0x1AC/0x1B5..0x1B7`) and result dispatch (`0x1C9`) are
implemented but not paired. The lens/laser and score cases cover lens mesh creation and
replacement, stage marker seeking, callback slots and invocation, numeric
popup queuing and line/infinite/curved laser construction and ID control. Laser
factory execution, CRT heap and animation interpretation are shared native
providers; the laser transition slot uses the same recording callback on
both sides. The fixture compares live laser state, allocation traces and
transition order, not the native transition implementation. Score popup
coverage includes negative markers, zero, multi-digit values, timer flags
and cursor wrap; `QueueEnemyScorePopup` (`0x43F330`, 220 native bytes) is
not exact. `FindScriptLaser` (`0x410210`, 38 bytes) passed a dedicated cold
replay with its one address field resolved and eight Oracle checks.

The whole `0x134..0x14D` motion block ran 4,992 pairs as part of that suite.
It covers polar and ellipse setup, the two axis/stretch tweens at actor
motion `+0x428/+0x464`, random direction selection around the movement
clamp, cubic path controls, and position copies from the boss/actor list.
`0x13E/0x13F` fall through into offset ellipse setup and read operands again,
including a second read of a popped float. A break there fails at actor
`+0x11F4`. Pose projection (`0x464370`) and composition are shared native
helpers; their codegen and the axis-tween tick behavior are not proven by
these cases. The layout change kept all six affected linked units exact.

The complete `0x100..0x11A` block passed 5,184 pairs. This includes live
attachment retirement and recreation, effect VM insertion order, stale-ID
clearing, child interrupts, variable-length inline spawn names, camera
projection and boss-gated spawning. Native spawn construction and first
tick, camera selection and D3DX, and VM interpretation remain shared.
Caching the script operand in `0x103` fails at the script stack top
(actor `+0x1010`); assuming a fixed-width spawn name fails at spawned actor
`+0x11F4`. The six-call attachment creator at `0x41A6A0` passed targeted
cold replay (183 bytes, 11 fields) and eight Oracle checks. Assigning the
registered ID to an existing result slot rather than initializing it
restores the native temporary and pre-unlock copy. The six other affected
units stayed exact. Neither the spawned actor constructor nor the
17,800-byte dispatcher receives exact credit from these fixtures.

The remaining paired cases cover scene waits (`0x1A3/0x1A4` return `-1`),
message allocation, scene-script replacement, filtered enemy retirement,
actor lookup, the two game timers, HUD effects, and live bullet/laser
cancellation. Message creation, scene-script allocation and the atan2
primitive are shared native providers; laser virtual calls use recording
callbacks. The `0x264` rectangle writes two defined size components but
also publishes an untouched dispatch-frame word as Z. The zero-seeded
stack fixture compares the complete manager; a nonzero seed exposes the
mismatch at manager `+0x58`. The maintained candidate initializes Z to zero
provisionally, not as a fidelity claim for arbitrary call frames.

`high-dispatch/dispatcher-split-spawn-maintained.json` builds the complete
candidate with the actor-to-motion forwarding context (`0x413100` tail-
jumps to `0x413110`). Direct VM reads now use their observed entry points;
actor reads and packed spawn operands have separate entries. The guarded
and unguarded spawn variants share their actual tails, and the effect
commands allocate and register directly on the observed paths. The spawn
record and decoded name share a work buffer. All 31,872 pairs passed again,
including 5,184 in the spawn/attachment block; the cached-script and fixed-
width-name controls still fail at actor `+0x1010` and child `+0x11F4`.

The diagnostic grew from 13,845 to 14,760 bytes (13,813 executable vs.
16,789 native), with 136/152 main pointers and both secondary five-entry
tables restored. All 185 raw default entries still agree. There are 736
candidate fields (150 local, 510 externally associated, 76 unresolved).
The GS/EH frame is `0x2F8` vs. `0x308`; the separate EH action, handler and
FuncInfo are not matched. Eleven remaining merged case groups and the
four nonexact actor read/destination methods are codegen frontiers.

The actual dispatcher test context matches `ReadPackedScriptInt` at
`0x418C70` (49 bytes) and `ReadPackedScriptFloat` at `0x418CB0` (57 bytes),
one resolved field each and all eight Oracle checks per owner. The float
reader's explicit two result assignments restore the common narrow return
for reference and immediate operands. The full diagnostic has the native
nine integer and thirteen float packed call sites. Only these two units
and the six units affected by the shared layout header were cold-replayed.

The `0x1F5` emission cases include live and excluded bullets, relative and
absolute origins, and reset of the manager's temporary exclusion distance.
The inclusive `origin.z >= 0.9f` control fails at actor offset `0x1665`;
the target switches only above the float-rounded threshold. The other
shared providers include native bullet emission, pose composition, reward
allocation and ellipse. The full dispatcher, EH and switch comparison
remain open.

Opcode `0x1A9` exercises the maintained `MarkPhotoEnemiesRemoved` owner
at `0x412370`: 356/356 bytes, 142 differences, 17/17 bound address fields.
The native caller at `0x41C1CD` and the script caller both discard its
return. All seven affected exact units cold-replayed after sharing the
actor layout. Neither the high dispatcher nor its removal helper enters
the exact ledger.

New candidate `InitializePlayerCamera` (`0x436E50`, 1031 target / 1040
emitted bytes, 223 decoded instructions each) reconstructs camera reset,
three timers, four gauge VMs and the two character-specific frame presets.
All 17 direct calls occur in the same order; 45 normalized instruction
shape differences remain, notably save/restore scheduling, VM pointer
reuse and HUD loads. Its caller `EnablePlayerCameraForScene` (`0x40D4E0`,
45 / 43 bytes) enables three tasks; the candidate lacks the native ECX
save/restore pair. Neither is exact or runtime-validated. The diagnostic
recipe is `.analysis/gpt-web/camera-initialize.json`: VC9 `/O2 /Ob1 /GL`,
real reset, init, sprite-select and creation supports, ordinary COFF
`AngleMath.cpp`, entry `EnablePlayerCameraForScene`. The initial all-LTCG
trial emitted 1052 bytes. The second trial has no accepted positional
relocation mapping; do not use its speculative field numbers as evidence.

Durable lessons:

- **Not every owner is LTCG.** `PlayerCameraAngleToPlayer`/`TowardPlayer` are
  ordinary non-`/GL` `__fastcall` code (ECX parameter, self-realigned frame);
  they are `artifact_kind = "coff"` units. A plain `ret 0x20` with stack
  floats (`PlayerCameraFrameContainsCircle`) suggests the same.
- **TH095 shapes transfer.** `SubmitPlayerCameraPhoto(slot, center, ...)` follows
  `SavePhoto`; `SummarizeShot` is a camera member like `CalculatePhotoScore`,
  which is what gives the target's `this`=ECX/bullets=EAX convention.
- **Real callers matter.** Callees that rely on an aligned caller
  (`Exhaust`, `Charge`, `BeginShot`, animations) only match when built with
  `UpdatePlayerCamera` as their caller; a single-forward probe makes them
  realign. Conversely the target realigns Release, the scorer, `HasTarget`,
  `Move` and the math helpers even under aligned callers, which our LTCG never
  does by itself; an extra unaligned forward to the callee is the working
  context technique. No compiler option tried changes this.
- The camera input global `g_PlayerCameraInput` is `g_MainMenuInput.saved`
  (`0x4D8DA0+0x218`) and is address-exposed. The tracked sources still use the
  separate extern, which is a pending cleanup. The 20-byte
  `PlayerCameraInputDirection` is now exact COFF: it reads heldFrames[0]
  if saved.current bit zero is set, otherwise returns 999.

Private resume material: `.analysis/player-camera/NOTES.md` (status table,
measurement recipes, blockers and what was tried) and
`.analysis/player-camera/frontier/`.

## Bullet update frontier: `UpdateBullet`

[`src/BulletUpdate.cpp`](../src/BulletUpdate.cpp) at `0x407900` owns **3,636
bytes**, including both switch tables. The current-source cold
`BulletUpdateOriginTweenCurrent` build emits 3,656 bytes, with 3,341
positional differences and all 159 address fields bound (14 local; matching
multiplicities). The actual motion, removal and tween callees are linked.
Build `.analysis/bullet-update/frontier/current-origin-tween.json` with
`.analysis/vm-interrupt/dispatch-build.py`, then run
`.analysis/bullet-update/compare.py BulletUpdateOriginTweenCurrent`.

The current full graph still realigns ESP and reserves 0x34 bytes
instead of the native 0x28-byte frame with EBP as the bullet pointer.
The shared early removal and case/tail order are open. The historical
`BulletUpdateHitGuard` diagnostic restored the interpreter's ECX input
with `int CreatedAnimationVmView::Advance()` but did not fix realignment.
The isolated active-loop, collision and effect trials are listed in
`.analysis/bullet-update/frontier/next-origin-tween.md`; reduced builds
are not comparisons for acceptance.

The maintained update snapshots the despawn script before effect allocation
and uses the existing VM-ID resolver. A controlled mutation during allocation
confirmed the snapshot; a late-read negative control failed. Exact related
owners include variable/fixed interrupts, rectangle/circle contact, three
bounds checks, vector/angle conversion, the scalar factor and now the scalar
step `0x40C170` (TH12 twin form). **Player hit reaction** (`0x436C20`, 548 /
510, 522 differences) is not exact.
`SetBulletEffectTween` (`0x40C540`) is exact: 228 bytes, seven resolved
fields and eight Oracle controls. The music-room caller at `0x448680` uses
the live VM origin; bullet fades use zero. With both start sources, VC9
reproduces the native call assignments naturally. The current paired
fixture passes 5,120 guarded VM comparisons, including both timer
initialization paths (`build/probes/BulletEffectTweenRuntime/paired-proof.json`).
The 39 affected exact units, including the new tween, passed targeted cold
replay. The 13,288-byte animation interpreter at `0x454430` remains open.

The historical `.analysis/bullet-spawn/run-runtime.py` proof covers 37,278 full update pairs,
18,720 scalar-tween pairs, 7,920 bounds pairs, 10,800 contact and 384
hit-reaction pairs, all 65,536 angle seeds in 12 x87 modes, 216 active
reward-pool scatter pairs, and 48 effect-snapshot pairs. It also covers
spawn, child transforms and exclusion thresholds. These are controlled
Wine fixtures, with native animation/reward dependencies and mostly null
scripts. Future scripts are used in the snapshot cases; this is not a
full replay of ordinary animation gameplay.

## Runtime shutdown and audio drain

[`src/RuntimeShutdown.cpp`](../src/RuntimeShutdown.cpp) restores the full
441-byte shutdown owner at `0x429210`. It drains pending audio, stops the
scene worker, releases scene owners, fonts and input devices, and deletes
three runtime-owned VMs. All 37 fields bind in a cold linked comparison.
The only differences are 12 byte positions at entry: VC9 puts three
register saves after rather than before the drain loop. This owner is not
exact. The linked diagnostic is `.analysis/audio-exact/shutdown-maintained.json`.
The stop command uses the verified `dummy` literal at `0x49F2F0`.

[`src/RuntimeEntry.cpp`](../src/RuntimeEntry.cpp) restores its native caller,
`WinMain` (`0x44DFD0`), from singleton setup and configuration through the
message/render loop, D3D reset and resize, restart, and final platform
cleanup. The full 2,365-byte owner ends at `RET 16`; the adjacent delete
wrappers are separate. `.analysis/runtime-entry/entry-input-graph.json`
cold links the real dialog, DirectInput startup, frame modes and shutdown
dependencies. WinMain still emits all 2,365 bytes with the native 0x112C
frame and 1,305 differing positions. The reset change reduced the
previous full-graph comparison from 1,599; adding the dialog and input
owners did not change the caller comparison. All 221 candidate
fields bind (215 native). Giving each reset failure its own literal trace
call avoids the format-pointer moves, but VC9 still emits three extra
trace calls rather than the native shared tail. All 13 affected exact
units passed targeted cold replay. `ShutdownRuntime` still differs in its
first 12 bytes.

`WriteRuntimeLog` (`0x44DD20`) is exact at 99 bytes and 12 fields, with
eight Oracle controls. The real `WriteWholeFile` preserves the native
register arguments when saving the configuration and log. The resize path
uses a caption and system buttons without `WS_THICKFRAME`, and final
startup-storage deletion preserves the native null guard.

[`src/RuntimeWindowStartup.cpp`](../src/RuntimeWindowStartup.cpp) restores
power settings, working directories, and window creation. The complete
410-byte `InitializeRuntimePaths` (`0x44EB10`) is exact with 37 fields and
eight Oracle controls in the real WinMain context. `CreateRuntimeWindow`
(`0x44F7B0`) is still 570 of 577 bytes with 542 differing positions and
all 43 fields bound. No native startup runtime proof is claimed.

[`src/RuntimeConfiguration.cpp`](../src/RuntimeConfiguration.cpp) restores
`LoadRuntimeConfiguration` (`0x429AE0`), exact at all 643 bytes and 68
address fields with eight Oracle controls. The real config writer and
both disk and archive loader callers preserve the private file-call
conventions. Separate missing-file and invalid-file log calls share one
compiler-generated tail, preserving the native stack-probe and cookie
frame. All 13 filename/diagnostic strings match.

[`src/RuntimeConfigurationDialog.cpp`](../src/RuntimeConfigurationDialog.cpp)
recovers the complete WinMain dialog callback at `0x450640`. The 400
instruction bytes and four switch entries (416 bytes, 22 fields) pass
cold replay and nine Oracle controls. Dialog resource 203 confirms the
startup checkbox, four mode radios and start button. Getting a start
command clears the dialog outcome bits before falling through the
close path. No independent startup runtime proof is claimed.

[`src/RuntimeInputStartup.cpp`](../src/RuntimeInputStartup.cpp) recovers the
440-byte DirectInput setup and its real 79-byte WinMain wrapper. Device
enumeration, axis range setup and the COM release helper also match:
713 bytes and 40 address fields across five owners. Checking the address
of the joystick slot separately preserves the native null check and
subsequent load. The four nonempty field maps passed eight Oracle controls
each; release passed four. The target's keyboard and joystick format
descriptors reference 256 and 164 object entries respectively. Final
descriptor placement and runtime behavior are not established. The
separate 79-byte wrapper at `0x4509A0` has no observed caller and no exact
credit. All 14 affected existing startup units passed targeted replay.

[`src/RuntimeGraphicsStart.cpp`](../src/RuntimeGraphicsStart.cpp) restores
`CreateRuntimeGraphicsDevice` (`0x44FA00`): presentation setup, HAL/REF
fallback, camera matrices, and the texture-format capability check. All
1,338 bytes and 116 address fields are exact; eight Oracle controls pass
and all 14 Japanese messages match. Separate fullscreen refresh branches
and explicit HAL failure routing recover the native fallback layout.
Only REF success bypasses the texture-format check. The positive camera
distance is rounded to float before negation, retaining the native x87
operation order. Graphics startup and launch now share the pacing path
view rather than separate symbols for the same launch marker. The five
existing launch, path, and viewport units all passed targeted cold replay.

`InitializeRuntimeViewport` (`0x450BE0`) is exact: 99 bytes, 11 address
fields, and eight Oracle controls. It flushes the animation batch, sets the
640 by 480 viewport and tail-calls the back-buffer primer. The variable
animation-manager argument from the real back-buffer-copy caller keeps
`Flush` from being specialized to the singleton by LTCG. No independent
runtime proof is claimed.

The shutdown document helper at `0x440F00` releases slots 24, 25 and 23 in
that order. Its complete 133 bytes and nine fields passed targeted cold
replay and eight Oracle controls. No new runtime proof is claimed.

[`src/RuntimeTaskStartup.cpp`](../src/RuntimeTaskStartup.cpp) restores the
738-byte WinMain dependency `RegisterRuntimeTasks` (`0x4294B0`). Native
registration publishes one tick and eight draw tasks. In the current
startup graph the full candidate is 713 bytes with 643 differing
positions. All 32 candidate fields bind, against 40 native. The missing
fields are eight stores of the same singleton address, which the candidate
keeps in a register. Direct member context and split flag assignments did
not recover the native layout. Its caller still needs the native result
and branch layout. `InitializeRuntimeTickTask` is exact at 226 bytes and
27 fields; the variable-camera context preserves the native camera argument.

[`src/RuntimeDrawTasks.cpp`](../src/RuntimeDrawTasks.cpp) restores the draw
callbacks, including target clears, batch/cache resets and overlay layers.
`BeginRuntimeDraw` is exact at 321 bytes and 13 fields with the real
`RuntimeCameraView::Apply` body. The unresolved callee had changed its
argument register and prevented zero-register reuse across the clear and
cache reset. The three target switches (141, 141 and 90 bytes) and the
33-byte end-of-draw callback are also exact. All six accepted owners passed
targeted cold replay and eight Oracle checks each. The three surface VM
passes remain candidates. The
sound preload worker's complete 107-byte native / 109-byte candidate bodies
bind all 11 fields; all 58 sample filenames match in table order, not in
placement. No independent startup or renderer runtime proof is claimed.

### Frame dispatch and presentation

All six WinMain frame-mode owners are now exact. The shared tick/draw
schedule is in [`src/RuntimeFrameDispatch.cpp`](../src/RuntimeFrameDispatch.cpp).
The timer-driven path handles clock rollback and advances the 60 Hz deadline;
the fixed-step path feeds the adaptive sleep and raster-status wait in
[`src/RuntimeFrameFixed.cpp`](../src/RuntimeFrameFixed.cpp).

| Mode | Dispatch owner | Present owner |
| --- | --- | --- |
| Paced | `0x44F310`, 290 bytes | `0x44F440`, 243 bytes |
| Fixed-step | `0x44ED10`, 359 bytes | `0x44EE80`, 579 bytes |
| Timer-driven | `0x44F0D0`, 442 bytes | `0x44F290`, 119 bytes |

The real task dispatcher preserves its native stack argument. The variable
surface context keeps `EnsureRuntimeSurfaces` from moving its argument to
EAX in the three present paths. Spelling the deadline comparison as
`deadline < frameStart` recovers the native x87 operand order. The six
owners match all 2,032 bytes and 162 fields; each passed eight Oracle
controls. The four existing units affected by the startup/header changes
also passed targeted cold replay. The delay-state offsets and timing
constants were checked; final data placement and runtime behavior remain
unproven.

### Launch path and image checksum

[`src/RuntimeLaunch.cpp`](../src/RuntimeLaunch.cpp) matches all three
startup owners: `CheckRuntimeLaunch` (`0x4502A0`, 344 bytes / 18 fields),
`ComputeRuntimeExecutableChecksum` (`0x450410`, 257 / 11), and
`ResolveRuntimeShortcut` (`0x450520`, 274 / 11). Their canonical
replays and eight Oracle controls per owner passed. The shortcut path
uses `IShellLinkA` and `IPersistFile`; all three referenced GUIDs were
checked against the target. Separating the null-destination return value
from the COM success flag recovers the shortcut's shared epilogue and
the caller's private argument assignment. The checksum retains the
allocation base across its word loop and excludes the final full word.
The launch-title marker is at pacing +0x28, immediately before the save
path. The gap after the launch check contains a separate foreground-window
helper at `0x450400`. None of this establishes final data placement or
whole-game startup behavior.

## Music room

[`src/MusicRoom.cpp`](../src/MusicRoom.cpp) restores the four music-room
states, including resource loading, row tweens, input and BGM dispatch,
and teardown. `UpdateMusicRoom` (`0x448680`) owns 2,396 bytes, including
its four switch entries. The cold 2,312-byte candidate binds all 93 fields
and differs at 2,276 positions. The main owner is not exact. The build
recipe is `.analysis/audio-exact/music/current.json`. The linked filename,
hidden title, idle command and all eight description strings were checked
against the target; this does not establish placement of the data table.

`SkipMusicRoomLine` (`0x448FE0`, 59 bytes) and `ReadMusicRoomLine`
(`0x449020`, 89 bytes) are exact, with no address fields and four Oracle
controls each. The actual resource loader preserves the caller's separate
count and line buffers; an unresolved loader lost the saved count across
the line copy in the generated code. All 18 existing units affected by the
expanded scene-menu slot view passed targeted cold replay.

## Other large owner frontiers

The numbers below describe **retained diagnostic builds**, not acceptance.
A stale receipt means the build needs a cold refresh before comparison or
use as a relink donor. The relink helper is for diagnostics only.

| Owner | Retained comparison | Resume |
| --- | --- | --- |
| `AdvanceBulletTransformProgram` `0x409200` | 3,284 target / 3,288 emitted; 1,688 differences, 88 bound fields. **Historical receipt**. | `.analysis/bullet-transform/frontier/main-Maintained.json` and `next.md`; compare whole body, all three tables and the 64-byte index map. Focus on two-record child spawn (`0x80000`), packed loads/cursor publication and the tail. |
| `SpawnSingleBullet` `0x4089B0` | 2,124 / 2,056; 1,796 differences, 55 candidate fields bound. **Historical receipt**. | `.analysis/bullet-spawn/frontier/exclusion-reviewed.json`. Keep the float-rounded squared distance, not separately rounded coordinate deltas. |
| `DispatchAudioCommands` `0x452CE0` | 1,292 / 1,292; 58 differences and 90 fields, including all eight switch entries. Current cold baseline. Both runtime callers preserve the same differences. | `.analysis/audio-exact/baseline.json`; effect-slot allocation, fade reload, signed pan guards and phase-3 buffer temps. |
| `PumpBgmStream` `0x4666D0` | 543 / 541; 285 differences, six fields. **Historical receipt**. Identical masked bytes to TH12/TH11 `UpdateMusicStream`, exact in neither. | `.analysis/vm-interrupt/stream-read-context/pump-lock-reviewed.json`; remaining read-loop, unlock, drain and cursor-delta layout. Two initial zero stores are lock pointers. |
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
cold replay.

A later cleanup deleted, without archiving, 118 stale noncanonical camera
experiment builds (about 263 MB) together with their one-off scratch specs.
Every canonical producer and every diagnostic build named above or in a
frontier recipe was kept. The camera frontier recipes in
`.analysis/player-camera/frontier/` rebuild the useful contexts in a few minutes. Ignored artifacts stay in this workspace; Git transfers only
maintained code, recipes, ledgers and documentation. Do not publish the
archives or include private game files with a handoff.
