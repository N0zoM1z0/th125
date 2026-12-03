# TH125 technical findings

This is a consolidated technical reference. Current acceptance and totals live
in `config/matches.csv`, `config/match-units.toml` and [PROGRESS.md](PROGRESS.md).
Candidate measurements below are observations from particular compiler
contexts. They require a fresh full comparison before acceptance.
The full experiment chronology through reward drawing is preserved at
`git show f095757:docs/KNOWLEDGE_BASE.md`; older Web/local history is at
`b8085b7` / `2f8aeed`. This file retains target facts and useful negative
findings. Read [RE_HANDOFF.md](RE_HANDOFF.md) for current priorities, evidence
freshness and storage. A recorded candidate measurement is not a current
acceptance claim; diagnostic binaries may have been cleaned.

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
the scaled delta to float before adding it. Setter `0x402CF0` matches only as
uncredited support.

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
+0x94/+0x194. Held starts at eight; repeat starts at 26 then subtracts eight.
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

## Photo persistence, sample data and scene queues

Photo resource initialization is `0x430400`; photo pointer `0x4B68C4`.
Allocation requests 0xA3F4 bytes. The complete 8051-byte photo-update owner at
`0x430AD0` and 6340-byte bonus-presentation owner at `0x433C20` are reviewed.
`PlayerPhotoStorage.hpp/.cpp` now owns the exact 0xA3F4 allocation and typed
arrays: two base VMs at +0x68, thirty bonus VMs at +0x14D8. Constructor
`0x430370` (**143 bytes /ten fields**) and create `0x4307A0` (**150 /seven**) are
exact after selective cold replay and eight controls each. Destructor `0x430610`
is a complete 392/394-byte candidate, 37 fields bound, 96 differences. All three
EH handlers, FuncInfo records and unwind maps/actions compare exactly, separately
from primary bytes. The constructor runs both arrays before zeroing the entire
object and publishing it. Destruction removes tick/main/overlay tasks, marks both
external VM lists by document pointer, clears the global, then destroys thirty
bonus and two base VMs. Preserve array order and cleanup states.

The current storage runtime proof passes **4608** paired construct/destroy/create
cases, with authored initialization/task operations/document marking and all 32
VM constructor/destructors, real native CRT/array helpers and cached ANM loading.
Two separate snapshots cover created and destroyed states. Complete object,
canaries, task/VM lists, heap, documents, globals/TLS/locks and allocation/free
records compare in twelve FP modes. All/sparse VM-owned buffers and task masks
exercise reverse cleanup; every free records the global photo pointer. Clearing
that pointer before task removal fails case 130. The 128-event bounded trace
retains the full 32-VM allocation/free case rather than dropping buffers. Cached
success is proved here; the separate miss proof below covers first-load failure.
New failure, actual throwing, populated resources/GPU and whole-link partition
remain open. Evidence: `.analysis/player-photo-storage/`
and its runtime/control siblings.

`PlayerPhotoLifecycle.cpp` now authors the complete initialization owner:
420 target/405 source bytes, all twenty fields resolved with equal native
multiplicities, 407 differences (nonexact). Full review covers 128 instructions,
seven branches, both RET4 exits and twelve following INT3. Cached-load runtime
passes 1536 paired calls with real loader/VM/CRT heap and source task registration,
including prior task lists, lock zero, null/future/active scripts and busy documents.
Tasks use priorities 0x12/0x38/0x20; base scripts 0x53/0x54 use MainRuntime+0x588,
not the loaded slot-30 photo document. The wrong-document control fails case two.
The draw-task pointer at +0xC overlaps the photo-update view's unused indicator
index zero; real indicator slots begin at +0x10. Do not clear eleven independent
IDs there. Initialization does not publish the global (the separate constructor
does). The separate 4608-pair miss proof below covers first-load failure and
owning cleanup; allocation failure/throwing and populated resources remain open.
Following unreferenced 0x4305B0/0x4305C0 code is recorded privately as provisional.

The missing-photo-resource proof (`.analysis/player-photo-storage-failure/`)
adds **4608** pairs for direct initialization failure, failed owning creation,
and first-failure/second-cached-success/deletion. It runs the real native ANM
loader/archive miss/document allocation/logger and authored photo/task/VM owners.
The miss allocates/caches a zeroed 0x138-byte document but returns null; the
second attempt succeeds from that empty cache. Full state, allocator events and
publication timing compare at each phase without masks. Null document VMs,
strict log-capacity edges, preserved nonzero error flags, prior lists, locks and
twelve FP modes are covered with explicit allocation/free assertions.

The initializer must call ordinary `AppendLog` **0x463660**, with no write to
`g_RuntimeLog.hasError`; `AppendErrorLog` **0x463740** sets that byte. The previous
source called the latter; its retained negative control fails the very first
missing-resource case. Production now passes `&g_RuntimeLog.buffer` to `AppendLog`.
The fresh 420/405-byte full comparison still has twenty bound fields and 407
differences. Cached-init/owning proofs and the wrong-base-document control were
refreshed; no accepted exact input changed, hence no unrelated replay. Runtime
coverage is separate from exactness. Populated resources/GPU, new failure,
actual throwing, concurrency and whole-product closure remain open.

`PlayerPhotoTasks.cpp` reconstructs complete enable `0x430880` (262/262 bytes,
all ten fields bound, 160 differences) and disable `0x430990` (309/309, both fields
bound, five differences). Both remain nonexact. Full Ghidra instruction xrefs,
branches, sole RETs, gaps and scene entry calls are reviewed, without observed
interior entries/tables/shared tails/EH. Disable differs only in a reordered
secondary-ID load and primary-ID clear; scheduling grinding remains parked.
Enable sets task bit two, clears all eleven photo textures and creates script-13
markers at x=64/576, y=400-80*(index%5). Disable clears task bit two, retires IDs
and immediate child VMs when child mode is zero, and zeros both ten-ID banks.
The actual banks begin at +0x10/+0x3C; index zero in the update's eleven-entry
views overlaps the draw task/unused field and must not be treated as an ID.

Its current runtime proof passes **4608** pairs over twelve FP modes, with
native texture clear and marker pool/registry/interpreter, genuine fixture COM,
and authored enable/disable/lookup. All fifty-five COM events and full per-texture
padded pixels, worlds, task/VM/child lists, documents, heap and CRT state compare.
ID banks include missing/signed/duplicate/active/secondary cases and child modes;
stock limits -2..10, null/future/active scripts and ignored HRESULT failures run.
The first surface Release can replace HUD/player/refresh globals and the captured
HUD's document. Subsequent texture calls reload that document; marker output
still uses the captured HUD. Caching the document fails case 65 at pixel buffer+0x15000. Enable-then-disable also observes the new global HUD. No runtime masks
or original instruction edits; no accepted exact consumer changed. Evidence:
`.analysis/player-photo-task-state/` and its runtime sibling. Actual GPU/resources,
arbitrary programs/callbacks, allocation failure/throwing and product closure
remain open.

`PlayerPhotoDraw.cpp` authors complete score draw **0x432E70** (347 target/306
source, ten fields bound, 315 differences) and frame draw **0x433000** (490/492,
thirty-four fields bound, 335 differences). Both remain nonexact. All 91/132
instructions, six/two internal branches, returns, five/six INT3 gaps and registered
callback entry references are reviewed, without observed interior entries/table/
shared tail/EH. Separate 45-byte 0x432FD0 loops over thirty bonus VMs but has no
observed entry/loop xrefs or literal entry pointer; retain it as provisional,
without source/review/exact credit.

Score draw scans eleven signed values at +0xB20/stride 0xEC, keeping the first
strictly positive maximum and defaulting to index zero for nonpositive values.
It emits the current shot count with two-column x=112/624, y=448-80*(i%5), font
seven and the highlighted maximum color, then restores all four defaults even
for count zero. Frame draw gates on base-VM-zero's color alpha. It captures player
x+192/y before clearing viewport depth, then executes all seven real flushes,
rectangle/two VM draws and four depth-state calls in order. Rectangle parameters
use the current player x+320/y+16, width/height/angle. Each base VM's position uses
its own scale040 and the captured center, with x/y offsets 128/16 and z=0.5.

The current **6144**-pair proof uses six fresh CRT math/precision processes and
all rounding modes. The authored owners now include the full rectangle helper below; integer
formatter/queue, renderer mode two, geometry/submit/flush remain native. Full text,
HUD, both managers, submitted vertices, all D3D events/payloads, original/alternate
worlds and CRT state compare without masks. Tests include eleven maximum slots,
ties/nonpositive/extreme integers, shot count -2..11, queue capacity/ID wrap,
alpha gating, finite transforms and ignored HRESULT failures. D3D Clear/state/
texture callbacks replace player/device/HUD/manager and mutate VM scales; explicit
assertions confirm execution. Preserve the pre-Clear center across these callbacks.
The late-center control fails case 162 at HUD+0x4A1; the last-equal-maximum control
fails case four in text color. Evidence is `.analysis/player-photo-draw/` and its
runtime sibling. Original code stays read-only, and no accepted exact input
changed. Arbitrary rendering/programs/callbacks, nonfinite/full FP exceptions,
actual GPU output and product closure remain open.

`PhotoFrameRectangle.cpp` now authors the complete **0x45C140** dependency:
544 target/528 source bytes, ten resolved fields with equal native multiplicities,
492 differences, nonexact. All 183 instructions, four branches, RET20, direct
adjacency to 0x45C360 and the sole observed photo-frame entry call are reviewed;
no observed interior references/tables/shared tails/EH. Its int-returning stdcall
header now supplies the caller interface. The caller's cold comparison is unchanged.

The native zero-angle branch uses sine zero/cosine one; other angles use one
x87 FSINCOS with float results. Width/height are halved and stored to float before
extended intermediate corner arithmetic. Four 20-byte XYZRHW/color vertices use
z=0, rhw=1 and color 0x01000000. Texture color/alpha operations select argument two
(D3DTOP_SELECTARG2, value three). The global manager's texture-stage cache and
captured manager's diffuse cache/cursor/count have separate ownership. Preserve
the cursor reload before submission and increment after the D3D callback.

The coupled 6144-pair drawing proof now executes all three authored owners,
with both cache hit/update states, twelve FP modes, full vertices/D3D payloads
and the earlier bounded world/VM callback swaps. A SELECTARG1 source control
fails case 130 at D3D trace+0x4C; native value is three versus source two. The two
earlier score/center controls were refreshed after the interface change. No
accepted exact consumer changed. The helper's coupled tests retain fixed photo
width/height; direct arbitrary dimensions, stage-callback cursor/root changes,
nonfinite/full FP exceptions and actual GPU/product closure remain open. Evidence:
`.analysis/photo-frame-rectangle/` and `.analysis/player-photo-draw-runtime/`.

The photo update now has complete source in `PlayerPhotoUpdate.cpp`; cold whole
comparison is 8051/6545 bytes, 112 bound fields, 7660 differences (nonexact).
Fresh xrefs confirm 2169 instructions, 241 branches, one external entry call
and no observed interior entry/table/tail/EH.

Time one clips the outer quad against the playfield and queues one of four
40-byte texture-copy requests at the animation manager root; time two creates
the photo VM, clears captured objects, records best-shot metadata and edits the
locked surface. Times ten/thirty-five update the indicators and release scene
flags. Preserve count-zero extrema (999/-999), raw-coordinate comparisons followed
by min-minus-one/max-plus-one integer conversion, 37-DWORD forward header copying,
reloads after dependencies and the late slot-ten
readback branch. COM order is GetSurfaceLevel, LockRect, GetDesc, UnlockRect,
Release. Both straight and rotated border paths belong to this owner.

The retained **6144-pair** proof covers idle/failed-photo/tail states only, across
three x87 precisions/four rounding modes, with the real null-program interpreter
and source lookup. Full relevant buffers compare, including all 30 bonus VMs,
text IDs/fallback, alpha timers and menu child visibility. Right-side avoidance
includes anchor X==320 and player X==signed zero; the centerline mutant fails
case 26. The successful frame-one sibling adds **12288** pairs with actual native
geometry helpers, all sixteen copy-queue masks, rotated/edge/outside/empty quads
and odd/zero/negative sizes. The original comparison was missing four x87
operations absent from Ghidra's displayed call arguments: extrema casts use
coordinate minus one for minima/plus one for maxima, after comparing the raw
coordinate to the current integer extremum. The retained pre-fix source fails
case 17 with width 31 versus native 32. Both current proofs pass after correction.
The old centerline control retains pre-crop source hashes.

The pixel sibling adds **6144** phase-two pairs with the failed-photo flag:
actual native VM allocation/registry/reset, a sprite/stop script, geometry and
fixture COM vtables over full deterministic pixel storage. Two/four-byte pixels,
padded pitch, all sixteen side masks, straight/rotated borders and ignored method
failures compare in all twelve FP modes. The complete five-event COM trace and
all relevant buffers compare, without masks or original instruction writes.
The 19-to-20 alpha-step control fails case four on the pixel buffer.

The metadata sibling adds **6144** successful phase-two pairs. Actual native
empty-root laser/enemy clear/finalize, flash new/task registration, scoring,
`_time64`, quality and best-shot access/release run with native CRT TLS/locks
and bounded deterministic heap/clock inputs. All task/heap/score/record/comment/
world/pixel/COM buffers and traces compare in twelve FP modes, including attempt
saturation, best-score ties/gates, character/scene/slot selection, post-2038/upper/
negative timestamps and quality/comment boundaries. Increment-at-999999 fails
case two.

The readback sibling adds **6144** coupled calls with authored
`PhotoPixelReadback.cpp`, including **3072** actual late slot-ten readbacks.
HeapFree callbacks change the HUD slot (ten/another slot) and optionally current
character/scene; clock callbacks can remove the menu before comment copying.
Release callback, clock and five/nine-event surface paths have execution checks.
Full destination heap, original/edited pixel storage, metadata/comments, native
CRT/task/world state and COM events compare. The readback malloc seam runs
native malloc; no production source changes. Caching the slot before releasing
the previous best shot fails case five at score data+0x4B8. Do not fold the late
slot-ten branch as unreachable: the release dependency precedes the reload.
The indicator sibling adds **24576** frame-ten/thirty-five pairs in six fresh
math/precision processes, with four rounding modes each. Real native interrupt
root/child callbacks, VM creation/registration/script, position and rotation run
under both CRT sin/cos backends. Callbacks change counters/position/slot and swap
player/refresh/scene globals; full buffers and every event compare, with explicit
creation/allocation/callback assertions. A current-index mutant fails case 514:
the frame-thirty-five store index is captured before the interruption callback.
Current photo-update scope totals **61440** pairs, still excluding populated
capture lists, flash execution, filesystem persistence, arbitrary programs/
callbacks, GPU and full product/FP exceptions. Evidence: `.analysis/player-photo-update/`, its capture/
pixels siblings and controls. Exact ledgers are unchanged.

Score-manager profile is +8 (0x474 bytes), 280 scene records begin +0x47C
(stride 0x48), and best-shot records +0x533C (stride 0xF4). Each character
has 140 slots. The shared serialized photo prefix is 0x94 bytes, followed by
a 0x50-byte comment. Byte +5 is bytes per pixel, not channel count. Best-shot
pending/validated bytes are +0xE4/+0xE5; owned raw/pixel pointers +0xEC/+0xF0.
The timestamp is an actual `_time64` result with four-byte alignment.

Save distinguishes bs_/bs2_, EX group 12 and SP group 13. It serializes SC/ST
records, compresses and gathers with key/step/block `0xAC/0x35/0x10`.
Its open-failure leaks and changed working directory are native behavior.
Negative photo indices reach metric reads before a later repair guard.
Readback uses D3D pitch; source/global selection can change during allocation
or LockRect. Edge repair spreads alpha and averages neighbors; it is not
resizing. Native lower-neighbor alpha/RGB addressing differs in one branch.

The packaged 7511-byte score sample has SHA-256
`90992e9d05a7c273928d168b75e4a09eea05f844f5c627bd474fa45994a64778`.
It decodes to 216 SC records and one ST profile, all 217 checksums passing.
Fourteen scene-group counts are 6,6,8,7,8,8,7,8,8,8,8,8,9,9; sparse bank
indices reach 138. Scene definitions use 0x74-stride records; nonzero
inter-group words remain untyped, so a flat packed array is not established.
This validates the sample format, not native save runtime.

Scene worker `0x445FF0` owns 1587 bytes and was missing from the bootstrap
inventory. It prioritizes faces, photos, then missions under lock four.
Queues preserve fixed capacity, shifting pop and unchecked edge behavior.
Failed faces still advance completion; cancellation can still publish a result;
photo eviction runs even with an empty request queue. Success codes use
`(character % 255)*1000 + scene.index`. The worker is now exact across all
1587 bytes and 111 fields. A normal local divisor retains the native IDIV,
while preview's division by 1000 is strength reduced. The maintained inline/noinline push methods keep both 22-byte leaves
exact and recover the worker's repeated zeroing. Nonvolatile exit assignments
compile into the observed target order. Original source partition and broader
thread synchronization are still open.

Preview `0x443290` uploads only the last completed item, consumes all related
queues, and preserves cached-manager versus reloaded-global accesses. Faces
use texture three, missions texture two and best shots texture one. Real
interrupt lookup traverses both animation lists; callbacks receive VM in ECX
and signed interrupt in EDX before the pending short is stored.

## Animation documents, VMs and EH ownership

ANM v7 header is 0x40 bytes. Sprite/script counts are ushort +4/+6;
width/height/format +0xA/+0xC/+0xE, texture offset +0x1C, has-data +0x20 and
continuation +0x24. Texture records are 20 bytes and sprites 72. Document
fields include raw data +0x108, sprite/script/texture arrays +0x118/+0x11C/+0x120,
load state +0x124 and texture bytes +0x12C. Texture format/byte-width tables
at `0x49F998/0x49F9BC` are `(0,21,25,23,20,26)` / `(4,4,2,2,3,2)`; these
remain external code bindings, without separate data-owner credit.
Destruction also owns +0x134:
retain the 0x138-byte storage view. Six alignment bytes belong to its exact
243-byte destruction owner.

Transparent-pixel repair `0x45E050` owns 1866 bytes: 1813 code, three alignment
bytes, five destinations and a 30-byte sparse map. The complete owner now
matches all 1866 bytes and seven fields. Chained RGB clearing plus typed packed
neighbor reads jointly recover the 0x44 frame and all case starts. Unsupported
formats, ignored COM results and unchanged alpha are preserved. The upload
callers remain separate candidates; GPU behavior is unverified.

Created VMs are 0x4BC bytes. Constructor clears timer flag bits before memset,
then sets sprite index +0x3EC to -1. Reset preserves layer/position and restores
its actual defaults. The real array owner makes constructor/destructor
addresses escape and preserves their standard callback ABI in LTCG.
A four-byte AnimationVmId value return models VC9 result-buffer use naturally.

Pool: 4096 slots at manager +0xBC; occupancy +0x4BC0BC, cursor +0x4BD0BC.
First free slot is marked without reset; second free slot is reset; otherwise
heap construction/reset runs. The final cursor advance always happens.
The heap-null path still calls reset with null. Do not add validation.

Active/secondary endpoints are +0x88D6C0/C4 and +0x88D6C8/CC; ID counter
+0x89730C. Registration skips zero IDs and reloads the counter for its return.
Prepend retains a next-node check absent from current candidates. Removal
updates endpoints before the callback, then uses callback-mutated links.
Pool removal clears occupancy; heap removal deletes. Child previous is +0x18;
the older runtime-view name `childInterruptMode` is provisional and refers to
that physical pointer. Pending interrupt is +0x3CC, callback +0x49C.

Update captures next before dispatch; all visited VMs increment manager +0xB8.
Survivors use render-next +0x1C and 33 layer sentinels at +0x88D6D0.
Secondary ignores update-callback results and normalizes layers to 31/32.
The interpreter `0x454430` remains unreconstructed.

Manager construction/destruction establish a standalone VM +0x4BD180,
4096 pool VMs, 33 layer VMs and a 0x897318 clear extent. Their 158-byte EH
closures are resolved separately, without extra ledger credit. The array
owner's 98-byte EH closure and player constructor's 82-byte closure are also
separate from owner-byte totals. Matching an EH closure does not accept a
nonexact containing owner. Manager heap/GPU/unwind execution is unverified.

## Text

`0x45F950` is right aligned; true centering is `0x45FA40`, an omitted entry.
All three formatters use 128-byte variadic buffers. Position captures text
height before vsprintf. Right alignment subtracts unsigned half advance in
float before truncation. Centering truncates width before signed integer
halving, then subtracts unsigned quarter advance. Their equal-sized candidates
remain nonexact.

VM height byte is +0x4A4, sprite pointer +0x3FC, solid flag bit four at +0x488
and visible bit zero at +0x484. Glyph heights <=0 default to 17; positive
heights through eight skip drawing. GDI paths clamp to 17. Outlined text has
four shadow offsets and a foreground pass. TH125 solid text also supports the
double-byte spacing loop and y=2; TH12's implementation differs.

Workspace `0x4B3180`: format/width/height/bytes/pitch/DC/pixels at
+0x100/104/108/10C/110/114/120. Creation uses a 108-byte BITMAPV4HEADER and a
1024 by -65 DIB but publishes/clears 64 rows. Preserve the unsupported-format
sentinel and unchecked API results. Initialization tries A4R4G4B4 then A8R8G8B8
and creates four SHIFTJIS fonts; DIB release does not destroy fonts.
Text lifecycle is exact; glyph/GDI rendering and pixel helpers remain nonexact.

## Tasks, threads, menus and player

Tasks are 0x24 bytes: priority/flags/callback/initialize/remove/link/context at
0/4/8/C/10/14/20. Registration captures manager before initialization and
inserts before equal signed priorities. Empty insertion preserves stale next.
Owned bit is one; active bit is two. Factory leaves context untouched.

Dispatch captures next, unlocks around callbacks and reacquires before testing
results. Null callbacks are uncounted; disabled callbacks count. Tick result
seven or pause invokes remove callback; result zero invokes actual removal.
Actual removal searches both lists by node owner, adjusts cursor and deletes
owned tasks without invoking remove callback. Node owner need not be its
containing task. Tick/draw complete owners include their nine/six-entry tables:
352/280 bytes, not the old 313/256 inventory extents.

Thread +0x18 is procedure, not context. Stop waits 200ms, repeats exit/active
stores and sleeps 1ms on timeout, then closes/resets even after failed waits.
A zero handle leaves storage untouched.
Start preserves stores after creation failure. The no-argument entry wrappers
must not receive invented context arguments. The main worker thread's
exit/active words alias runtime +0x7FC/+0x800.

Menu has counters +0x3C/+0x114/+0x1EC and observed prefix 0x798; allocation
size is open. Secondary menu parser construction clears its own dispatch word
before the subsequent indirect call; preserve this suspicious target sequence.
Player construction clears 0x3898 bytes, with nested effects member +0x2484
established by actual unwind actions. Resource names select player/player2 ANM
and player.sht. Ordinary log append is `0x463660`, not error log `0x463740`.
Player reset is a complete nonexact owner; its fixture excludes interpretation.

## Scene timing and messages

Scene clock uses frequency/origin at runtime +0xB20/+0xB28 and minimum double
`0x4D3830`, lock five. QPC returns sample minus minimum. The fallback preserves
`(milliseconds - minimum*1000.0)/1000.0`; do not normalize this unusual formula.
Refresh increments both frame counters and clamps negative timer time to zero.
Stage initialization traverses signed-short variable-size records until a
negative opcode; four LEA alignment bytes belong to its exact 246-byte owner.
Script-spawn `0x410240` is 657 bytes including table/map, still unimplemented.

Message is 0x44 bytes, timer +0x30. Initializer `0x4517D0` owns 1168 bytes:
1129 code, three LEA alignment bytes and nine entries at `0x451C3C`. Tick
priority is 15; draw priority is the last argument. Kinds 1/8 retain draw;
kind 3 writes alpha 255. Invalid kinds retain an existing tick and execute
the common tail. Factory returns the allocated pointer. Replay captures its
owner before creation and initializes its delay. These owners remain nonexact.

All six ticks are authored. Base/fade-in/linear-shake/pulse are exact;
exit-mode and phased shake remain nonexact. Pulse reads the high color byte,
decrements repeat count before reset, and restores x87 control after unsigned
conversion. Linear shake advances before its duration test and preserves
three float rounding steps. Exit-mode has no global abort test.

Destructor removes tick, then reloads the global manager for draw removal.
It retains four call-register differences in its 166-byte Ob2 primary context;
Ob1 can outline cleanup. The 27-byte delete callback is uncredited support.
The saved dispatcher next node permits deletion of the current task/message.

Shared NextRandom32 `0x463880` is exact. It performs the XOR 0x9630/subtract
0x6553/rotate recurrence twice, increments calls twice, stores the rotated
seed and returns pre-rotation halves. The 16-bit text helper returns the
rotated seed instead. Lock is critical section ten. Identical `0x463920`
remains uncredited pending its distinct API/caller role.

## Message rendering

Rectangle `0x450CB0` and batch Flush `0x458ED0` are independent exact primary
owners, 499/213 bytes and fourteen/eight fields. Retain both the independent
batch object input and escaping TaskCallback addresses in their real context;
a minimal graph had incorrectly globalized Flush's object.

Batch view shares g_AnimationManager. Cache bytes are +0x4BD648..0x4BD64F,
pending quads +0x4BD6A8, base/begin +0x83D6AC/+0x83D6B0, draw count +0xAC.
Flush tests captured-object count, uses the reloaded global cache, draws
28-byte triangle-list vertices, reloads base after the device call and clears
count. Rectangle builds four 20-byte XYZRHW/diffuse vertices after Flush,
selects diffuse color/alpha, sets inverse-source-alpha destination blending,
invalidates the reloaded manager cache and restores texture-stage operations.
Device pointers reload between COM calls.

Base draw preserves viewport MinZ/MaxZ and reads message color after viewport
setup. Pulse masks value1's high byte; other draws OR value0 without masking.
Five draw callbacks remain complete candidates: base has seven stack-layout
bytes different; the others each have two stack-allocation bytes different.
Per-corner-color rectangle `0x450EC0` is independently exact across all 517
bytes and fourteen fields. Its four colors remain independent stack arguments
while LTCG selects EDI for the rectangle input. The probe is not asserted to be
an original caller. Three-byte identity `0x450EB0` and neighboring no-op/deletion
helpers receive no credit.

Factory fixture linking uses `/OPT:NOICF`: kind-two and kind-seven draw
functions are byte-identical but must retain distinct addresses for its
explicit callback-identity comparison. This is fixture behavior, not recovery
of original linker flags. Native tests do not establish actual GPU output,
whole-game behavior, original TU partition or portability.


## Score data, lifetime and progress

`ScoreDataView` now models the complete physical 0x15E1C allocation; individual
member meanings remain partly open. Its 0x18-byte file header contains magic,
version, compressed and decoded sizes. The 0x474 profile has a typed ST header,
nine-byte initial-name storage and observed flags/default words. Scene records
remain 0x48 bytes; offset +0x20 is provisionally attemptCount and +0x38 contains
the native captured flag. Best-shot records remain 0xF4, with 140 per character.

Constructor `0x43D1C0` is exact: 240 bytes/fifteen fields, including independently
verified save-path/name literals and interior addends. It clears the allocation,
loads score data, initializes ST/version/size, an eight-space name and observed
flag/default words, then calls the separately nonexact parser. New-expression
factory `0x43D330` is exact across 96 bytes/five fields; its complete 82-byte
EH closure is checked separately without extra owner credit (11-byte delete
action, 27-byte handler, 44-byte unwind-map/FuncInfo contribution).

Buffer cleanup `0x43D2B0` is exact across 118 bytes/four fields. It frees both
score-file buffers, then raw/pixel buffers in two banks of 140 records, clearing
pointers and save/validation flags. Global deletion `0x43D390` is independently
exact across 38 bytes/four fields: a guarded C++ delete preserves conditional
ESI save/restore and clears the global even when null. Generated deleting-
destructor wrappers receive no separate credit. Record accessor `0x43D1A0` is
exact across 32 bytes/one global field in the real preview/upload caller graph.

Six progress queries at `0x43DFD0/0x43E000/0x43E080/0x43E0C0/0x43E190/0x43E250`
are exact: 39/118/58/197/185/71 bytes and eighteen fields together. They use
fourteen groups, separate availability/unlock tables and 140 entries per
character. Ordinary scalar source loops are unrolled by VC9, not by hand.
The 185-byte group-attempt query was omitted from the automatic inventory.

Unlock `0x43DE90` is exact across its complete 316-byte owner and 22 fields
(seventeen calls and five table addresses). Group zero opens; group thirteen
requires both thresholds; ordinary groups require either threshold; group
twelve requires captures in all groups 0..11 and the total threshold.
Shared `locked`/`unlocked` exits preserve conditional branches instead of the
previous candidate's two SETGE return sequences. The first two final compares
jump to the final group's JGE; that flags-dependent shared tail is included.
All 83 instructions, twenty local branches, both returns and following INT3
were reviewed. No switch table or EH closure is present. Cold replay passes
for this owner and all six other ScoreProgress owners; eight linked-oracle
controls pass. This does not establish the original source partition or
whole-game runtime fidelity.

## Score parser and compiler frontier

Parser `0x43D3E0` owns 367 bytes, 122 instructions, fourteen local branches,
two RET4 exits and seven call fields. It validates T125/version two, transforms
in place, allocates four times decoded size, decompresses, checks SC/version
zero and ST/version one records, copies them, accounts for stream length and
replaces invalid headers. Preserve the native absence of extra bounds,
allocation and zero-length checks.

The recorded primary candidate is also 367 bytes with seventeen residual bytes:
decoder-argument scheduling +87..97, header reload +105/108, signature compare
+131/138 and record-copy address +187/191. It is outside the exact-only registry.
`build/match-linked/ScoreRecordLoadCurrent` and its comparison JSON remain
retained for optional reproduction. This register-scheduling frontier is parked;
the operator prioritizes origin/boundary review and larger TH095-family owners.

The single checksum API is now `(data, bytes)`; all call sites were updated.
This ordinary signature change recovers both native checksum-load sequences
while preserving the exact 77-byte helper. It reduces the parser residual from
thirty to seventeen bytes. Reversing decoder arguments, snapshot/index/bank
locals, subscript rearrangement, commuted additions and the tested allocation
annotation/profile controls did not improve the remaining residual. If reopened, recover
real argument lifetimes/request order rather than repeat these matrices.

Further complete 367-byte diagnostics retain those same seventeen differences
with a signed decoder output length, const decoder input, assignment of a local
allocation in the destination argument, or a real `ScoreDataView` member parser.
The member form also obtains the native stack receiver through ordinary LTCG;
receiver spelling alone does not resolve the schedule. All seven parser fields
are symbol-resolved in these diagnostics. Sources and reports remain private
under `.analysis/score-parser-{types,assignment,member}/`; none is an acceptance
producer and no shared declaration or ABI change is adopted.

The opt-in read-only compiler investigation is documented in
[VC9_TRACE.md](VC9_TRACE.md). It locates actual per-function register requests,
not just COM metadata. Parser tracing validates 367 ordinary bytes with thirteen
requests/ten cursor updates. A second trace validates the 197-byte scene-attempt
query with four real symbol-bound address rebindings. Neither trace is a game
exactness producer or proof of original compiler IR/TU partition.

## Camera, text geometry and rendering

These are complete candidate measurements in their recorded contexts, not
new exact credit. The detailed comparisons and rejected controls remain in
`.analysis/` and the `f095757` document history.

| Owner | Target / recorded source bytes | Important scope |
| --- | ---: | --- |
| Camera Apply `0x42A6E0` | 361 / 361 | Twelve fields; four multiplication-operand bytes differ |
| Camera initialization `0x42A850` | 807 / 806 | 69 fields; three camera roots and preserved storage |
| Text entry `0x401A10` | 3124 / 3048 | Includes 9/8/8/10-entry tables; source 66 external +39 local fields; no whole-text-entry runtime proof |
| Snapped quad `0x459080` | 1181 / 1199 | Three fields; all alignment/parent operations retained |
| Unsnapped quad `0x459560` | 1081 / 1098 | One field; fractional centered coordinates |
| Rotated quad `0x459A60` | 705 / 705 | One field; parent retention/FPU schedule still differs |
| Quad draw `0x458850` | 1592 / 1600 | Full color table; 100 fields; 505 differing positions |

Camera roots `0x4D0ED4/0x4D0FEC/0x4D1104` are 0x118 apart. The 2D viewport
is 640x480; flag 0x4000 selects 3D (128,16,384,448) versus full screen and
square (109,0,422,480) versus (0,0,512,512). Preserve both flag reads and
unwritten matrix/right/scale fields. Queue pass `0x4018B0` is exact; it
captures the camera mode before Flush and reloads camera globals after Apply.

Text entry includes delay, ten fonts, punctuation/UVs, newline/space state
and shadow/foreground passes. Keep double-width alignment expressions,
font-eight A/E alignment widths distinct from rendering widths, previous-
glyph spacing, numeric-font Y resets and half-alpha black shadows.

Quads use VM metrics +0x60/+0x64, local/parent scaling, position +0x444 and
per-vertex parent reads. Final Z overwrites the parent-translated Z. Snapped
centering uses floor with float half extents; unsnapped centering retains
fractions. Alignment three preserves old coordinates in axis-aligned paths,
but leaves unsupported local offsets uninitialized in the rotated path.
Do not add a fallback as a cleanup. Rotated angle +0x2C may add parent angle;
its maintained FSINCOS numerical primitive uses compiler-owned locals, not a
fictional GPR ABI or raw code bytes. Ordinary sin/cos/profile changes produced
different operations and were not adopted.

The maintained quad draw uses the target's FRNDINT/half-pixel numerical block
and ordinary int flags. The source half-pixel payload is attested to target
`0x4A1D60`. C++ floor/ceil, /fp:fast, /QIfist, renamed D3DCOLOR, parent-expression
and constructor-vector controls did not establish exactness. Preserve the
unordered Y maximum `y0 > y1 ? y0 : y1`: the former <= expression failed a
NaN/viewport counterexample. The maintained 61440 single-coordinate tests
cover all three precisions/four rounding modes and masked FP exception flags;
multiple simultaneous payload changes and unmasked trap timing remain open.

Exact rendering dependencies are separate: sprite selection `0x402BC0`
(93 bytes), state `0x4586A0` (416 incl. seven pointers), triangle append
`0x458FB0` (158), and unsnapped wrapper `0x4599A0` (54). Blend case order
0,1,2,3,4,6,5 matters. Append emits vertices 0,1,2 / 1,2,3 and rereads its
cursor for every copy, preserving overlap behavior. Exact dependencies do not
accept their geometry/draw parents. The 45-byte rotated wrapper `0x459D30`
was diagnostic-zero, but is not in the exact ledger; its duplicate native
wrapper does not justify an extra manufactured match.

Current recorded-hash proofs include full draw 64512+1536, unsnapped chain
24576+6144, rotated chain 13824+3456 and the maintained special-value suite.
Older experimental pixel-rounding proof files are historical after a header
change; use `.analysis/handoff-evidence-status.json` to distinguish them.
Actual GPU output, arbitrary field overlap and backend portability remain open.

## Large reviewed reuse routes

TH095 supplies algorithms/vocabulary only. Complete target-pinned boundaries,
including local data and EH, are in the ledgers; the full authored denominator
is unknown. The following larger source frontiers remain useful after the
reward lifecycle. No interpreter should be transplanted wholesale.

| Entry | Complete bytes | Role / route |
| --- | ---: | --- |
| `0x413110` | 17800 | High ECL opcodes 256..612; TH095 `ecl/EclRun*.inl` vocabulary |
| `0x454430` | 13288 | ANM instruction execution/update; TH095 `AnmManager.cpp` |
| `0x430AD0` | 8051 | Photo capture/texture update; TH095 photo-stage update |
| `0x433C20` | 6340 | Bonus presentation/ANM/text, distinct from bullet scoring |
| `0x441CE0` | 5544 | Scene-selection tick and worker/preview lifecycle |
| `0x4437B0` | 5096 | Selection display, score/unlock and queue refresh |
| `0x42D8B0` | 3716 | Result states 13..21; 9/4-entry tables |
| `0x42EB20` | 3748 | Result states 22..28; 7/4/4-entry tables |
| `0x437260` | 3656 | Player camera update; TH095 camera state flow |
| `0x446B20` | 3276 | Selection submenu navigation; four-entry table |

ECL owns 16789 code bytes, a 152-pointer table, 357-byte index map, two
five-pointer tables and alignment through `0x417697`. Separate action
`0x495EC0` and handler `0x495ECE` use one-state FuncInfo `0x4AA7D8`; these
external ranges are not added as contiguous code or exact credit. ANM owns
12832 code bytes plus 114 pointers at `0x457650`, ending `0x457817`.
Result finalizer `0x42E740` (130) and predicates `0x42F9D0/0x42F9F0` (27 each)
are distinct real entries. Do not revive incomplete bootstrap extents.

## Bullets: layouts, algorithms and current source coverage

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
| `BulletSpawn.cpp` | Complete single/pattern spawning incl. all 9/7-pointer tables |
| `BulletCancel.cpp` | Seven despawn/capture/radial/rectangle/selection/proximity owners |
| `BulletCapture.cpp` | Full captured clear and retirement |
| `BulletManager.cpp` | Pool update, six stable buckets and registered callbacks |
| `BulletReward*.cpp` | Reward allocation, update, charge, draw and callbacks |

Maintain these target-specific behaviors:

- Extra displacement resets its timer on every active step; completion clears
  bits 0xA, retaining its own bit. Wrap counts decrement only after a crossing
  and the full-sprite outside check. `bounceSpeed` is not a radius.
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

## Reward allocation, update, drawing and lifecycle

Reward root is `0x4B68A0`. Manager size is **0x3DEC8**: 200 items at +0x14,
cursor/count/chargeScale +0x3DEB4/+0x3DEB8/+0x3DEBC, task pointers
+0x3DEC0/+0x3DEC4. Each 0x4F4 item has VM +0, pickupEffectId +0x4BC,
position +0x4C0, velocity +0x4CC, acceleration +0x4D8, timer +0x4DC,
active +0x4F0. New camera view pins charge +0x37D0, photoIndex +0x3834,
flags +0x3844 and bounds +0x3880/+0x3884/+0x388C/+0x3890.

Allocation `0x41FA20` checks count >=200, scans at most 200 occupied items and
advances cursor only while scanning. Wrap resets the base then increments the
item pointer, skipping slot zero. Success leaves cursor unchanged. Magnitude
is staged float `(u/2^32)*3+1`; angle `(v/2^31-1)*float(pi)`. Preserve the
unsigned-to-float conversions and intervening stores. XY helper `0x41FBF0`
(30 bytes) uses FSINCOS and leaves Z unchanged. Reset timer preserves initialized
scale/upper flags. VM reset, text byte pair 16, script 0x4F, color and count
publication follow; null/busy script initialization clears those text bytes.
Every exit returns zero: its old void declaration was corrected to int.

Update `0x41F3E0` ticks active items below four; ages 4..39 drift with
`float(40.0 - fraction)` and **promoted float 0.025f**, not exact double 1/40.
Later items normalize the player-to-item vector, scale by saved acceleration,
add velocity and increase acceleration by promoted **0.3f** only below eight.
Strict outside tests accept unordered bounds. Collection clears active/count,
charges conditionally, queues sound 0x26 unless scene bit 0x200, creates script
0x50 at layer 23 and stores its VM ID; collected items skip the timer tick.
Other live items execute their VM before ticking; update returns one.

Charge thresholds for character zero are **0.35f / 0.55f** with/without camera
flag one, and **0.6f / 0.75f** for other characters. Only strictly lower charge
permits adding. Indexed amount is
`float((photoIndex*double(0.0001f)+double(0.0008f))*chargeScale)`;
fixed amount is `float(chargeScale*double(0.003f))`. Exact charge dependency
`0x41EFF0` stores rounded `amount+charge`, then clamps only a strictly greater
result to one; NaN stays NaN. Its 57-byte owner has one global field.

Draw `0x41F850` resolves/clears each pickup-effect ID before checking active
or time, including for retired/pre-four items. Live effects receive rounded
screen-player minus effect-position offsets at +0x414/+0x418. Active items
from four publish origin = position+(320,16,0), preserving separate 128/192
adds. Animation manager is cached until renderer return, then reloaded. Tick
callback `0x41F9D0` gates bits 1/4/0x400; draw callback `0x41FA00` gates bit 4.
Both require an existing scene. Draw callback is independently exact (25 bytes,
two fields); draw and tick are nonexact. Native inline lookups correspond to
two out-of-line authored FindVm calls in the draw candidate.

Renderer `0x45B920` now has complete source as integer-returning
`RenderAnimationVm` in `AnimationVmDraw.cpp`. Its full 1392-byte owner includes
1279 code bytes, one NOP, 21 pointers at 0x45BE20 and seven at 0x45BE74. Cold
comparison is 1392/1292 bytes, all 58 candidate fields bound (30 local), 1333
differences, nonexact. Native has 57 fields; the extra source MainRuntime address
reference is retained in the report. Fresh review covers all 409 instructions,
33 branches, 19 RET4 exits, both tables and 25 observed entry references, with
no observed external interior entries/shared tails/EH. Original TU/link partition
remains open. Quad dispatcher `0x45BE90` still owns 104 bytes (87 code, one NOP,
four pointers at 0x45BEE8), without independent source or exact credit.

The authored main dispatcher preserves active/visible/retired gates and checks
both alpha bytes only for modes 0..8/17. Buffer modes 9/12/13 and 11 double the
raw count. Shape groups capture position/size/angle with parent include/ignore,
apply state, then re-read mode and current colors/counts. Geometry stays captured
across those callbacks. Normal leaves propagate their actual return; mode 17
brackets the native fog state and returns zero, and shape/unknown paths return
zero. Older ignored-return `DrawBulletAnimation` declarations remain provisional
native interfaces. No production adapter or fictitious ABI was introduced.

The current runtime proof passes **18432** pairs: 12288 direct dispatcher and
6144 coupled photo cases, with authored dispatch/score/frame/rectangle. All 32
encoded modes, flag gates, primary/secondary alpha, parent include/ignore,
fractional/negative scales and bounded counts run. Actual original 2D/3D/buffer/
shape leaves, D3DX and styled queue execute. State callbacks replace shape mode,
colors/counts and geometry fields after capture. Integer returns, complete
owners, both managers, vertices/matrices and all D3D/native CRT state compare
without masks in six math-flag/precision processes and all rounding modes.
The cached-mode control fails case 399 at D3D trace+0x1CD4; dropping mode eight's
leaf result fails 681 (-1 versus zero); adding shape alpha suppression fails 655
at manager+0xA8. Original instructions stay read-only. Evidence is
`.analysis/animation-vm-draw/` and its runtime sibling. The older native-dispatch
photo proof stays current. No accepted exact inputs changed, so no unrelated
replay. Counts three/four, bounded programs/callbacks and finite values limit the
proof; arbitrary buffers/programs, full FP exceptions, Windows/GPU and product
closure remain open.

The mode-eight leaf **0x45ABE0** is now complete in `AnimationVmMode8.cpp`:
1411 target/1429 source bytes, all twenty-nine fields resolved with matching
native multiplicities, 1342 differences, nonexact. Fresh review covers all 396
instructions, 37 local branches, both RET4 exits, thirteen INT3 and both main-
dispatch entry calls, without observed interior entries/tables/shared tails/EH.
It gates active/visible/primary alpha, preserving the caller's retirement policy.
Dirty matrix rebuild copies +0x304 to +0x344, scales only the two diagonal cells,
then applies XYZ rotations and clears the native flag bits; frozen mode retains
both matrix and dirty flags. Anchor value three preserves the cached coordinate.

World XY is captured before state callbacks; Z is reloaded after factor-state
updates. ARGB channels multiply by their manager factors, shift seven and clamp
to 255. Sprite is reloaded after texture binding. The native UV-cache test checks
U twice and omits V, so V-only changes with unit repeats/cached sprite issue no
texture transform. Stream caches belong to the captured manager; final stage
mode belongs to the current global root. The leaf does not increment the 2D draw
counter for its final DrawPrimitive call. These details are target behavior.

The current **39936**-pair proof combines **21504** direct mode-eight calls with
**18432** dispatcher/photo cases using five authored owners. All sixteen anchor
pairs, dirty/clean/frozen states, XYZ rotation masks, noninteger centers/scales,
ARGB clamp endpoints, UV/stream/cache hits and gate cases run across all twelve
FP modes in six processes. Actual D3DX and native state/flush/other leaves run.
D3D callbacks change sprites/device/roots and late Z/colors at distinct phases;
execution assertions, full owners/dual managers/matrices/API payloads and native
CRT storage compare without masks or original instruction writes.

| Retained source control | First rejection |
| --- | --- |
| Recompute anchor-three X | Case 772, D3D trace+0x1C38 |
| Add V-only cache invalidation | Case 1281, 13 versus 14 events |
| Cache Z before state callbacks | Case 1285, D3D trace+0x1C42 |
| Store final stage mode on captured manager | Case 1297, manager+0x4BD64F |

Evidence is `.analysis/animation-vm-mode8/` and its runtime sibling. Old proof
families remain current and unchanged; new files have no accepted exact consumer,
so no unrelated replay ran. Arbitrary programs/callbacks/nonfinite values, full
FP exceptions, actual GPU/Windows and original whole-link/product closure remain
open. Runtime success gives no exact credit.

The reviewed lifecycle is the next implementation frontier:

| Entry | Bytes | Target behavior |
| --- | ---: | --- |
| Initialize `0x41F0D0` | 209 | Task priorities 0x18/0x1B; publish task pointers, count zero, charge scale one |
| Destroy storage `0x41F1B0` | 276 | Remove tasks under lock zero; clear global; destroy 200 elements |
| Create `0x41F2D0` | 198 | Allocate 0x3DEC8; construct 200 items, clear full storage, set flag two/global; initialize; failure destroy/free |
| Global delete `0x41F3C0` | 28 | Guard global, destroy storage, free |

Destroy handler **0x495B1C**, FuncInfo **0x4AA50C**, map **0x4AA504** and
28-byte action **0x495B00** destroy 200 elements via item destructor 0x41F0A0.
Create handler **0x495E3B**, FuncInfo **0x4AA754**, map **0x4AA74C** and
11-byte action **0x495E30** free the saved allocation. Both 27-byte handlers
check the cookie and tail into VC9 frame handling. FuncInfo magic is 0x19930522,
one state maps to -1, no try/IP map, flags one. Item constructor 0x41F080 calls
exact VM constructor 0x403240 and clears timer flag one; destructor 0x41F0A0
frees ownedBuffer +0x480 and clears it. Preserve the original allocation-null
and failure behavior when authoring source. Unreferenced helper 0x41F3A0 stays
provisional; no source/exact credit is claimed for lifecycle or these helpers.

## Evidence, diagnostics and parked findings

Latest cumulative runtime proof is `.analysis/reward-draw/runtime-proof.json`:
5760 reward-draw cases, 59016 real D3D events, 1872 manager/player swaps,
1152 reward-tick cases, 7200 reward updates, 972 charge cases, plus prior
allocation/capture/motion/spawn/update/manager suites. All run with masked FP
exceptions. Dedicated native fixtures adapt data/imports/tables only; original
SEC_IMAGE code is read-only. These bounded proofs do not establish whole-game
fidelity, arbitrary opcodes/callbacks, actual GPU output or Windows/Wine parity.
Do not mistake a historical proof's recorded success for current-source hashes.

`.analysis/handoff-evidence-status.json` records the current read-only audit;
`.analysis/handoff-cleanup-current.json` records retained/removed artifacts.
Canonical linked families and every runtime probe family are retained. Most
nonmanifest diagnostic binaries were deleted, including matrices and rejected
controls; reports, sources, runners, decompiles and logs remain private.
`ScoreRecordLoadCurrent` and `BulletRewardUpdate` candidate families remain.
Compiler-Ghidra scratch is verified and archived, not an expanded live project;
see [VC9_TRACE.md](VC9_TRACE.md). Main target Ghidra project remains live.

Do not repeat local-order/register matrices for the parser, photo-edge repair,
text/camera arithmetic, capture selection or draw. The recorded photo-edge
809-byte owner had one register-selection difference at +0xA0; photo upload
207/207 retained 13 frame/stack differences. Exact wrappers/callers never
accept these callees. Artificial register/ABI contracts, raw opcode copies,
inert padding, fabricated identities and masked relocations are not solutions.
Queue overflow 0x449AB0 is a separate exact 25-byte owner with positive capacity;
its original generic caller/member identity remains open. Earlier worker and
transparent-pixel mismatches were superseded by accepted full owners and
should not be reopened as failures.

## Reward lifecycle source

`BulletRewardLifecycle.cpp` authors all four live lifecycle owners, with a
separate owning layout to preserve the gameplay views' construction policy.
The 200-item array constructs each VM and clears timer flag one before the
manager constructor clears the entire 0x3DEC8 allocation. Task registration
uses priorities 0x18/0x1B and flags `(flags & ~2) | 1`; allocation-null paths
remain as observed, including initialization of a null manager.

The retained `/Ob2` context in `.analysis/reward-lifecycle/` binds every field:
initialize 209/209 bytes, 55 differences; destroy 276/276, four differences;
create 198/198, zero differences; global delete 28/29, 28 differences.
Destroy's four differences are the two ECX/EDX argument transfers to the real
RemoveTask dependency, whose LTCG register assignment differs in this context.
Do not declare that owner exact or reinterpret the source ABI to hide this.
Initialize's load schedule and global delete's register choice remain open.
The diagnostic probe keeps initialization address-observable and gives task
registration variable priorities; this is a retained comparison context, not
proof of the original TU partition. Both one-state EH graphs were reviewed in
the preceding target boundary pass. A later lifecycle runtime proof is described below.

Create is now accepted as `create-bullet-reward-manager`: selective cold replay
compares all 198 bytes/11 fields, with eight Oracle controls. Both lifecycle EH
handlers (27 bytes each), FuncInfo records (36), unwind maps (8) and cleanup
actions (28/11) also compare completely after explicit symbol binding in
`.analysis/reward-lifecycle/audit-eh.py`. These auxiliary checks grant no extra
owner credit. Only the new selector depends on the added source/header/probe.


The dedicated lifecycle fixture now passes **768 paired cases**, in
`.analysis/reward-lifecycle/runtime-proof.json`. It checks all bytes of a 1 MiB
deterministic allocation arena and task-manager storage, plus allocation/free
events and critical depth. Cases span item construction, initialization,
creation, destruction, global deletion and null deletion, eight initial byte
patterns, lock on/off and eight task/buffer modes across all 200 items. The
post-create snapshot is also compared before adding owned buffers. Native
CRT/new/delete/free, array helpers and task code execute; source allocator/free
seams use the original CRT and HeapAlloc/HeapFree are deterministic test imports.
Only task callback pointer identities are canonicalized; callbacks never run.

Wine's early startup mapping occupies the original base in an ordinary fixture
process. The fixture launches a suspended child, reserves 0x400000..0x4FFFFF
before loader initialization, then releases that reservation and maps the
original SEC_IMAGE at its preferred base before starting its CRT. Original
instructions remain read-only and immediate array callback/EH pointers remain
valid; only IAT data is writable/rebound. No game file or instruction bytes are
changed. This bounded normal-path proof does not cover allocation failure,
throwing cleanup, concurrent task mutation, arbitrary aliases or whole-game
fidelity. The read-only receipt/hash audit finds 67 current linked receipts and
33 current-hash /18 historical runtime records.


Adding the real `CallbackTaskDispatch.cpp` / `RuntimeThread.cpp` callers to an
independent `/Ob2` lifecycle diagnostic did not change any complete owner
comparison: initialize 55 differences, destroy four, create zero, delete 28.
All fields and both EH graphs still bind. Evidence is retained under
`.analysis/reward-lifecycle-context/`; its nonmanifest producer is diagnostic,
not an additional accepted family. Keep the ECX/EDX mismatch parked and move
next to a substantial reviewed photo/camera owner rather than repeat this
context-only experiment.

## Player camera update source

`PlayerCameraUpdate.cpp` now authors the complete five-state owner `0x437260`,
including rotation input, player/enemy tracking, angle/radius smoothing, charge
and shutter gates, readiness/tint/interrupt transitions, shot effects, player
sprite selection, time-scale publication and the final two timer advances.
The new storage-only view is rooted at player +0x2484: charge +0x134C maps to
player +0x37D0, flags +0x13C0 to +0x3844. Eleven animation-ID slots precede four
embedded 0x4BC VMs; ready/not-ready IDs are +0x40/+0x44. Existing gameplay and
player lifecycle headers are preserved.

Target boundaries remain 3635 code bytes, one NOP and five pointers through
`0x4380A7`; 114 direct jumps, all table targets, the RET4 and eight following
INT3 bytes are reviewed, with no EH. A fresh local Ghidra decompile is retained
at `.analysis/player-camera/target.c`; the older reuse decompile did not contain
this function. Private registers in those prototypes are not source ABIs.

The cold `/Ob1` primary comparison is **3656 target /3544 source bytes**, with
**164 bound fields, zero unbound and 3336 differences**, including the full
local table. Native has 173 fields; source common tails merge some repeated
creation/position/lookup/global references. The retained producer, receipt,
comparison and runner are under `.analysis/player-camera/` and
`build/match-linked/PlayerCameraUpdate`. This remains a nonexact candidate. No existing exact selector depends on the
added files; no cold replay of unrelated owners was needed. Dependencies
declared in the new header are provisional interfaces,
not independently reconstructed owners or exact credit.

Native/source runtime comparison exposed the radius fallback's inclusive
bounds: radius >=48 decreases by one; otherwise radius >=44 increases by one.
The original source used >48 and <44. In particular, 44->45 and 48->47 must be
preserved. The corrected source retains the same 3544-byte complete primary
contribution and 164 bound fields; it remains nonexact. The combined 5712-case fixture and recorded input hashes are current.


`.analysis/player-camera/runtime-proof.json` compares all bytes of both player
buffers, the full animation and bullet managers, HUD, enemy objects/manager,
scene/refresh/stage, document, global data and empty laser root. Its **5712
paired cases** comprise 2304 five-state/default cases, 864 radius-boundary,
1536 independent charge/input, 576 frame-boundary, 336 rotation-boundary and
96 release/exhaustion cases. All run under three x87 precisions/four rounding
modes with masked exceptions. Real original dependencies execute from the
read-only preferred-base SEC_IMAGE, including pool, registry, null-script
interpreter, camera helpers, geometry, timers, queued sound and math; IAT data
binds the same Wine D3DX normalizer for both sides. Only the source caller is
authored; fixture-only bridges describe native private registers.

Release/exhaustion use empty projectile lists and a busy HUD that skips actual
photo resource creation. Arbitrary ANM programs, NaNs/infinities, callbacks,
player-pointer swaps, live capture, actual GPU output and whole-game behavior
remain open. A bridge NRVO error initially left created IDs zero; the fixture
now uses a scalar output buffer before constructing its returned ID. This is
test infrastructure, not a production ABI change. Both this issue and the
production radius error were detected by full storage comparison, without
masking differences. The latest read-only audit has 67 current linked receipts
and 34 current-hash /18 historical runtime records.


## Camera animation update source

`PlayerCameraAnimations.cpp` reconstructs the full `0x4380B0` owner: main VM
rotation/positions, HUD-triggered interrupts, four embedded VM origins, charge
percentage digits/visibility and four interpreter calls. Its last instruction
is a real tail JMP to `0x454430`, not a truncated return. Review covers all 628
bytes/156 instructions, ten internal jumps and twelve following INT3 bytes;
there are no local tables or EH. Ghidra references to all instruction starts
show one external call at `0x43806F` to the entry and no external interior
references. The cold `/Ob1` primary is 688 bytes with 26 bound fields and 640
complete-span differences; native has 29 fields, with three additional manager
reloads. It remains nonexact; no source ABI or registers are fabricated.

Evidence is `.analysis/player-camera-animations/`. The producer includes the
real camera caller and authored VM lookup. A dedicated fixture substitutes
both authored animation update and lookup for the old native bridges. Its
3072 direct cases span percentage/digit thresholds, missing and aliased IDs,
HUD bit four, and real interrupt callbacks that change charge, center and HUD
flags after the position has been captured. Full storage and callback payloads
compare across three x87 precisions/four rounding modes. The combined
`.analysis/player-camera-animations/runtime-proof.json` now passes **8784
paired cases**: these 3072 direct cases plus the 5712 camera-state/boundary
cases, with authored camera, animation-update and VM-lookup implementations.
All recorded recursive inputs are current. Earlier null-script/finite-value,
empty-projectile/busy-HUD release restrictions remain, along with unproved
player-pointer swaps, arbitrary ANM programs and GPU output. The earlier
5712-case proof is retained and still hash-current; it used the native animation
helper. The read-only audit now finds 67 current receipts and 35 current-hash
/18 historical runtime records. Source counts and runtime checks grant no exact
credit.

## Camera charge source

`PlayerCameraCharge.cpp` now authors the complete `0x439DC0` charging owner.
Review covers 867 bytes/206 instructions, 31 internal jumps, three RET exits,
13 following INT3 bytes, no local tables/tails or EH. Ghidra references to all
instruction starts show one external entry call (`0x437B52`) and no external
interior references. The source preserves five-frame activation, held-frame
counter +0x13C4, >60-frame/even-ready-tick spark cadence, the 70-frame rate
split, full-charge termination and passive timer update. A spark is ordinary
`CreateDocumentAnimation(document, 0x60, 0x17, 1, playerPosition)`; the real
source generic creation helper inlines in the retained `/Ob2` context.

Cold primary comparison: **867 target /828 source bytes, 40 bound fields,
zero unbound, 761 complete-span differences**. It remains nonexact; original
TU partition is not established. Evidence is `.analysis/player-camera-charge/`.
The new fixture also uses authored generic creation and VM registration,
retaining native pool/init/math/remaining camera dependencies. The cumulative
`.analysis/player-camera-charge/runtime-proof.json` passes **18000 paired
cases**, split into three 6000-case x87-precision shards with all four rounding
modes. These retain the earlier 8784 cases and add **9216** direct charge cases:
held counters around 5/60/70 (also negative values), scales 0.25/0.5/0.7/1,
signed even/odd ready timers, repeated/advanced ticks, suppression, clamp and
critical-section nine on/off. All recorded recursive input hashes are current.
The fixture now runs authored generic creation (flags zero/one) and VM
registration as well as the three camera owners and lookup; remaining native
dependencies execute unchanged. Complete storage and prior interrupt callback
payloads compare. Earlier null-script/finite-value, empty-world release and
unproved GPU/arbitrary-program/player-pointer-swap scope remain. The older
proofs stay hash-current but retain their original native dependency scopes.
No existing exact selector depends on the added file, so no unrelated cold
replay was needed. The read-only audit finds 67 current linked receipts and
36 current-hash /18 historical runtime records.

## Camera movement source

`PlayerCameraMove.cpp` authors the complete `0x438550` owner: direction-key
priority, character-specific motion and clamping, charge-dependent extents,
four rotated frame VMs and the scaling/position indicator. Boundary review
covers 1698 bytes/480 instructions, 41 internal jumps, the sole RET and fourteen
following INT3 bytes; no local tables/tails or EH. References to every
instruction start show only the entry call at `0x43799D`, with no observed
external interior reference. The separate nine-pair/72-byte direction table at
`0x49F9F0` matches the authored table; it adds no code-owner credit. Native
diagonal speeds are 2.33347487449646 and 0.7071135640144348, not textbook values.

The `/Ob2` diagnostic inlined ten FindVm calls into loops (2106 source bytes).
The retained `/Ob1` context preserves those real call boundaries: **1698 target
/1577 source bytes, 41 bound fields, zero unbound, 1635 differences**. Three
native references to a double-zero depth literal remain absent in this source
schedule; no padding or depth operations were inserted to hide the mismatch.
Original TU partition and exactness remain open. Evidence lives under
`.analysis/player-camera-move/`. The current
`.analysis/player-camera-move/runtime-proof.json` passes **13248 paired cases**
in six 2208-case shards: legacy and SSE2 pinned-CRT sin/cos paths each cover
three x87 precisions/four rounding modes. Each math backend runs 6144 direct
cases across all direction masks/priority conflicts, both character speeds,
clamps, nonzero extents, charge/angles and missing/aliased VM IDs, plus 480
existing state-one/release/exhaust cases affected by replacing movement.
Complete player/manager/HUD/enemy/scene/stage/document/global/empty-laser
storage compares without masks; all recursive recorded hashes are current.
Native code stays read-only. The other camera banks and the earlier 18000-case
proof are unchanged and retained without replay. Finite inputs/null scripts,
empty-projectile release with busy HUD, actual GPU output and player-pointer
swaps remain scope limits. No exact selector uses the new file. The read-only
audit finds 67 current linked receipts and 37 current-hash /18 historical
runtime records.


### Camera shot start: complete owner, nonexact

`PlayerCameraShotStart.cpp` reconstructs `0x4383D0` through `0x43854B`:
state-zero guard, state-one transition, lazy timer initialization/reset, flag
0x40 clear, five document animations (scripts 0x19..0x1D), conditional retirement
and unconditional clearing of ready IDs nine/ten, sound 0x3D under the scene
0x200 gate, then the separate HUD notification. The manager pointer is captured
once for both ready-ID probes; retirement itself uses the global manager.
The HUD dependency captures the HUD once, invokes embedded VM callbacks at
+0x68/+0x524 with interrupt two, and stores both pending interrupts after their
respective callbacks. It is retained as an original dependency, not counted as
new source. The complete owner includes its final JMP to this dependency.

Boundary review covers all 111 instructions, five internal branches, inactive
RET, external HUD tail and four following INT3 bytes, without tables or EH.
Ghidra xrefs at every instruction start show the entry call at 0x437E37 and no
external interior references. Cold `/Ob1` comparison is **380 target /344 source
bytes, 20 bound fields, zero unbound, 355 differences**, with equal external
reference multiplicities after all fields are bound. This is nonexact. Evidence
is `.analysis/player-camera-start/`; its producer includes authored camera,
animation/charge/lookup/creation/retirement and the real camera caller. The
selective exact-unit dependency scan is empty; no unrelated replay is needed.
The focused `.analysis/player-camera-start/runtime-proof.json` passes **7776
paired cases** in three 2592-case precision shards, all four rounding modes.
There are 4608 direct start cases and 3168 affected state-zero/three/radius/
input/charge cases. Authored retirement plus generic creation/registration run.
Direct cases cover inactive state guards, timer flag initialization versus
preserving its scale pointer, missing/aliased ready IDs, children/child mode,
scene sound gate, busy versus null-script documents, critical section nine and
HUD callbacks after timer reset and ID cleanup. Full storage/interrupt payloads
compare; native code remains read-only. Finite inputs/null scripts, arbitrary
programs, GPU and pointer swaps remain limits. Previous camera proofs remain
current without replay. The read-only audit finds 67 current manifest-linked
receipts, 38 current-hash proofs and 18 historical records.


### Camera release and exhaustion: complete sources, nonexact

`PlayerCameraShotRelease.cpp` reconstructs the complete 1005-byte release
`0x438C00` and 298-byte exhaustion `0x438FF0`. Release retires five frame VMs,
counts nearby points, strictly snaps within float-rounded 0.03 of zero/half-pi/
pi, captures lasers/enemies/bullets in that order, scores/submits a 0x60-byte
report, adjusts counters/charge, selects states two/four and resets timers,
time scale and sound. Native returns flags & 1; the corrected declaration makes
the five earlier camera proof hash sets historical. Exhaustion submits a zero
report at 64x48/slot ten, sets charge 0.5, clears flag one and enters state two,
ending with the real sound-stop tail. Neither owner clears retired frame IDs.
Timer flag one preserves an existing scale pointer; first initialization sets
it to the global scale. The score payload preserves its preseeded nearby-point
field at +0x10 while the native scoring dependency clears/rebuilds the rest.

All 272/75 instruction starts, 19/two branches, release RET4, exhaustion tail
and three/six following INT3 bytes are reviewed. No tables, EH or observed
external interior xrefs. Retained cold `/Ob1` comparisons: **1005/902 bytes,
45 bound fields, 953 differences** and **298/292, 12 fields, 287 differences**.
All fields are bound. Release's source shares two ftol calls where native has
four; one pi reference and its double-one subtraction literal are also absent
from this schedule. No exact credit. Evidence is `.analysis/player-camera-release/`.
No exact manifest selector depends on the changed files/header.

The current base proof passes **19392 pairs**: 15360 direct release, 3072 direct
exhaustion and 960 affected state-one callers, in 24 math/precision/rounding
shards. FP modes use fresh processes. Callers run authored movement under both
legacy and SSE2 CRT math. Full HUD arguments/96-byte report, returned flag,
native CRT thread record and world storage compare. Null scripts/finite inputs,
empty projectile lists and busy HUD exclude real photo/GPU/resource creation.
All recorded hashes are current; this gives no exact or whole-product credit.

The current `.analysis/player-camera-release-callback/runtime-proof.json`
passes **3840 pairs**, twelve precision/rounding shards. Actual original laser
vtable dispatch invokes controlled callbacks that mutate camera angle, center,
extent and blocked status. Real enemy/bullet entry angles and the complete laser
trace/HUD packet compare. Tests add successful continuation below limit two and
exact charge exhaustion. Native freezes the selection angle before the laser
callback; old source reloaded it afterward. The retained pre-fix object fails
case one (native enemy angle zero versus old source 0.375), and source now uses
one snapshot for all three selections. Primary comparison above includes the fix.

Observing exhaustion's report after return was rejected because the real final
sound-stop tail reuses the expired stack. Observers instead guard isolated
fixture data pages at actual native integer-load entries, patching no original
code. HUD flags and its floating-point multiplier occupy separate pages. The
original CRT needs actual TLS slots/imports; its complete 0x214-byte thread
record is compared. An unbound GetLastError import hint caused the earlier
low-address fixture fault.

A native-helper limit remains: `0x439120` evaluates angle-to-player using a
miss-only target-position temporary before testing the miss flag. `0x439B70`
does not initialize that vector when no target hits. A dirty-stack mixed-FP
fixture therefore exposed native EDOM 0x21 versus source-side zero. No TLS field
is masked. Fresh-process FP-mode passes do not establish arbitrary caller-stack/
errno equivalence. Preserve this finding when reconstructing the full scoring
owner; scoring, HUD photo submission and enemy/laser capture remain native
dependencies, not authored-code or whole-game closure.


### Camera shot scoring: complete source, nonexact

`PlayerCameraShotScore.cpp` reconstructs the complete 2627-byte `0x439120`
owner. It preserves the caller's nearby-point count across report clearing,
queries target distance/health/position/size, scores and restores each captured
bullet, adds laser/enemy points and HUD scaling, distance/health/character-angle
multipliers, close/directional/clear/nearby bonuses and seven color categories.
Color counts 100, three groups of 20 and all seven groups present have distinct
bonuses. Lifetime below eight halves points; eight through fifteen interpolates
using fractional lifetime. Speed at least six quadruples points; two through
below six adds truncated `(speed-2)*points`, including the native discontinuity.
All float-rounded double constants and intermediate float stores are retained
where the target exposes them. Final multiplier stages truncate separately.

The output layout now names base/nearby/clear/close/direction points and the
three stored float multipliers. The target query prototype uses float outputs
followed by vectors. Both native exits explicitly clear EAX, so the scoring
return declaration is int/zero. The native evaluates target-angle on a miss
using a position the query did not initialize; source retains that call rather
than adding a zero initialization. Arbitrary dirty-stack errno behavior remains
open; the two prior shot proof hashes are historical after header corrections.

Review covers all 744 instructions, 114 internal branches, both RET8 exits and
13 following INT3 bytes. Ghidra xrefs show the entry call at 0x438E24 and no
external interior references. No tables, shared tail or EH. The complete cold
`/Ob1` primary is **2627 target /2221 source bytes, 83 bound fields, zero
unbound, 2534 differences**. Exact coverage is unchanged. A natural array/loop
implements seven color counts where the target expands the tests; no register
or padding adjustments were made. Evidence is `.analysis/player-camera-score/`.
No exact manifest selector depends on the changed files. The current proof
`.analysis/player-camera-score/runtime-proof.json` passes **28608 pairs** in 24
math/precision/rounding shards: **9216** direct scoring plus 19392 affected
release/exhaust/state-one cases. Legacy/SSE2 CRT math both run. Direct cases
include real hit targets/VM/sprites, up to 700 linked captured bullets, age
seven/eight/fifteen/sixteen boundaries, speed two/six and adjacent floats,
signed points, blocked/clear target regions, all seven color groups and
19/20/99/100/101 count boundaries, nearby thresholds and stored multipliers.
Full 96-byte reports/returns, restored bullets, native CRT TLS and world buffers
compare. The current callback sibling proof passes **3840 pairs** with authored
scoring, real laser callbacks mutating camera angle/center/extent/blocked state,
actual enemy/bullet entry angles, full HUD packets and successful continuation.
All recorded hashes are current. Older shot proofs are historical after header
corrections; their old successes are not current-source passes. The source does
not imitate the native 64-byte frame alignment or expand color counting just
to alter scheduling. Finite/null-script inputs and process-isolated FP modes
remain the runtime domain. Busy HUD excludes actual photo/GPU resources;
arbitrary dirty-stack miss errno and whole-product closure remain unproved.
The read-only audit retains 67 current manifest-linked receipts and 35 current /
25 historical runtime hash records.


### HUD photo submission: complete source, nonexact

`PlayerCameraPhoto.cpp` reconstructs `0x4332D0`, 1716 bytes. It captures the HUD
pointer, returns minus one when busy, marks HUD/scene flags, stores center/raw
size/angle, rotates the inner and six-pixel-expanded outer quad, truncates outer
coordinates and finds a first corner by minimum X then minimum Y. Sentinel
bounds are +/-999, not unbounded min/max. Texture dimensions use twice the
maximum coordinate plus two; both quads are cyclically reordered and translated.
The owner records the slot/score and copies 24 report words forward, preserving
aligned partial-overlap behavior. It selects bonus position 352/160 by the strict
player Y<320 and X<0 gate, calls real bonus display, then invokes both embedded
HUD callbacks with interrupt three and writes pending interrupts afterward.
The originally captured HUD is retained even if callbacks swap the global.

Review covers all 466 instruction starts, 32 internal branches, both RET28
exits, 12 following INT3 bytes and three external entry calls. No tables, shared
tails or EH. Cold `/Ob1` primary: **1716 target /1699 source bytes, 13 bound
fields, zero unbound, 1594 differences**. Native has two extra static ftol sites
converting discarded inner corners; source does not insert inert conversions
or padding to reproduce them. Full FP-exception behavior remains separate from
finite-input runtime tests. No exact credit. No exact selector depends on this
new source file. Evidence is `.analysis/player-camera-photo/`.

Current proofs pass **41664 pairs**: `.analysis/player-camera-photo/runtime-proof.json`
contains **37824** in 24 math/precision/rounding shards (18432 direct photo plus
19392 affected release/exhaust/state-one callers), and the callback sibling
adds **3840** in twelve shards. The unchanged direct scoring bank is retained,
not replayed. Tests cover both CRT math backends, busy submissions including
null report pointers, odd/zero/negative sizes, angle/corner ties, all eleven
slots, aligned report overlap at -4/zero/+4, real bonus/text/embedded-VM creation,
interrupt-three order and callbacks swapping the global HUD. Full geometry,
photo records/reports, text queue, return, native CRT TLS/locks/heap and world
buffers compare. A runtime-only naming macro permits an ordinary C++ observation wrapper; cold
comparison retains the production symbol. Native heap allocations use a bounded
deterministic success adapter; complete bytes and allocation/free traces are checked. This retains
finite/null-script inputs and fresh FP modes, not GPU/pixel/resource creation,
arbitrary dirty-stack miss errno or full FP-exception equivalence. All recorded
hashes are current; the read-only audit finds 67 current manifest-linked receipts
and 37 current /25 historical runtime records.

The real bonus dependency needs native CRT TLS, 36 CRT locks, actual charset/
atomic imports and the real `__cfltcvt_init` at 0x48C993. Earlier formatting
failures exposed absent heap/lock setup and the CRT's float-I/O trap table.
Only fixture data and IAT bindings are initialized; target instructions are
untouched. A private source mutant reloading the HUD global before the second
callback fails case one at the alternate-HUD trap, confirming that the pointer-
swap regression is exercised. Production retains its original captured pointer.

One negative source-shape hypothesis makes the common rotation helper return
pixel coordinates, used for the outer quad and ignored for the inner quad.
Cold result: 1699 bytes, 13 fields, 1555 differences; unused inner casts are still
elided. It changes scheduling without recovering the missing operations and was
not promoted. Production remains at 1594 differences; no padding/ABI tricks or
original-code patches were used.

The trig review corrects a retained movement diagnostic: native 0x48D110 executes
FSIN (0x48D17D), while 0x48D240 executes FCOS (0x48D2AD). Its old comparator had
cos/sin names swapped. The retained historical producer now has correct bindings;
41 fields and 1635 full-span differences remain. Source/runtime behavior is
unchanged. This read-only correction is not a cold exact replay or acceptance.

## Camera photo bonus display source

`PlayerCameraPhotoBonuses.cpp` reconstructs complete `0x433C20` (6340 bytes),
including all 29 conditional rows, both VM creation paths and manager-default
restoration. Cold comparison: 6464 source bytes, 238 bound fields, 6192 differences.
Native has 28 extra debug-manager global loads; no source field is unresolved.
Nine observed external entry references and no interior references, tables or EH;
all 1428 instructions, 89 branches, RET8 and twelve following INT3 are reviewed.
This is a complete candidate, with no exact credit. Exact manifest inputs are
unaffected. Evidence is `.analysis/player-camera-bonuses/`.

Rows begin at input Y+16, with X+135 numeric text, 12-pixel line advance and
layer increments of four. A six-pixel gap precedes multipliers and a twelve-pixel
gap precedes total score. Embedded rows use HUD+0x14D8, stride 0x4BC, script 0x24;
static rows create script 0x26 and store IDs at HUD+0xA2E0. Both ID arrays have
30 entries; text IDs stay with the captured HUD while later images/end position
use the reloaded global. Final count stays with the captured HUD. Native integer
row amounts include 300/900/2100/100/0/666 and observed report fields; multiplier
rows use distance, float-rounded 1.2, 1.5, health and angle.

The remaining multiplier flag 0x8000 has a real invalid vararg: instruction
0x43532B pushes one integer zero before the floating format at 0x49F8E8. The
formatter reads eight bytes; the other word is caller-stack storage. Preserve
the natural invalid call and keep arbitrary-stack equivalence open. Do not
substitute a double zero or add padding to force a stack value.

Current runtime proof passes **62400** full-storage pairs in 24 fresh-process
math/precision/rounding shards: 24576 direct bonus, 18432 direct photo and 19392
release/exhaust/state-one callers. Direct bonus cases exercise all 29 rows,
zero/all flags, signed report values, float/signed-zero multipliers, inherited
and restored defaults, queue counts 0/319/320 and ID wrap. Legacy/SSE2 CRT math
both run under all three x87 precisions/four rounding modes. Full HUD/VM/queue,
world buffers and native CRT TLS/locks/heap bytes/allocation-free traces compare
without masks. The original malformed vararg agrees for these caller stacks;
this does not establish arbitrary-stack text/errno/FP behavior or whole-game
fidelity. No exact credit. All recorded hashes are current; audit has 67 current
manifest-linked producer receipts and 38 current /25 historical proof records.

Real static creation crashes with a null script because subsequent sprite
selection reads the cleared VM's null document. Its valid fixture domain uses
the actual future-time script 0x26 and a nonbusy document. Animated cases cover
null/future/busy scripts. Native interpreter/pool/registry/sprite/formatter/Add
all run. The fixture forwards ordinary C++ varargs to native vsprintf and Add;
its private ABI bridge uses an explicitly volatile output word so VC9 reloads
the value written by inline assembly. Production has no inline assembly or
forced ABI. A private source mutant reversing static/animated selection fails
at source case 33 on manager storage +0xA0, exercising the real initialization
path. Arbitrary ANM programs, dirty-stack score errno, complete FP exceptions
and actual GPU/photo-pixel/resource creation remain open.

## Camera target query source

`PlayerCameraTarget.cpp` reconstructs all 589 bytes of `0x439B70`: eight captured
target slots, flag 0x20/0x1000 suppression, field margins eight, radius-eight
rotated-frame geometry, optional outputs and all aggregation. Boundary review
includes 162 instructions, 20 internal branches, RET16, three following INT3 and
five external entry calls; no interior references/tables/EH. Cold `/Ob1` primary
is 562 source bytes, twelve bound address fields and 565 differences. Native
reloads the animation manager once more; no exact credit or affected selector.
Evidence is `.analysis/player-camera-target/`.

Output position and size describe the last hit, independent of minimum distance
and maximum positive health across all hits. Default distance is 998001.0f;
health/count start at zero. Misses preserve both vectors; size writes X/Y only.
Each dimension performs its own VM lookup and clears a missing ID before the
original dereferences null. Do not invent graceful invalid-ID handling. The
health gate uses a float-rounded health/max ratio, then calls the actual
0x435B20 helper to recompute the value. Preserve both observations. Distance
keeps squared distance and sqrt result as floats; VC9 emits FIDIV for the
integer maximum-health divisor. Ordinary C++ source conventions stay separate
from the original EBX owner register.

Current proofs pass **60480** full-buffer pairs: main **56256** (27648 direct
query, 9216 direct score and 19392 affected release/exhaust/state-one callers),
callback **3840**, and finite aggregation **384**. Main/aggregation each use 24
fresh math/precision/rounding shards; callbacks use twelve legacy-math shards.
Every x87 precision/rounding pair runs. Unchanged direct photo/bonus cases were
retained without replay. All recorded hashes are current; the read-only audit
finds 67 current manifest-linked receipts and 41 current /25 historical records.

Direct cases cover all 256 presence masks, all sixteen null-output masks,
edge/suppression/rotated/zero/negative extents, large/zero/signed health divisors,
duplicate slots, scalar/vector output overlap and camera/other-enemy position
writes during scanning. Aggregation adds nonmonotonic finite positive health
ratios rotated through all eight slots in forward/reverse order, separating the
nearest, healthiest and final target. Full results, eight enemies, VM/world
buffers and native CRT TLS/locks/heap/allocation-free traces compare without
masks. Real field/frame/health/sqrt bodies and source VM lookup run. The retained
source mutant which keeps first-hit position fails source case 37 on result
+0xF, confirming the last-hit regression is exercised. Tests use valid live
sprite IDs and bounded initialized inputs. Arbitrary dirty-stack scoring errno,
full FP exceptions, arbitrary ANM programs and whole-game/GPU fidelity remain open.

## Enemy photo count and point selection

`PlayerCameraEnemyCapture.cpp` reconstructs complete `0x4129C0` (641 bytes).
All 178 instructions, 22 local branches, both RET16 exits, internal loop
alignment and fifteen following INT3 are reviewed. Release has the only observed
external entry reference; no interior references, tables, tails or EH. Cold
`/Ob1` primary: 623 source bytes, fourteen bound fields and 560 differences.
Native reloads the animation manager one additional time. No exact credit or
affected exact selector. Evidence is `.analysis/player-camera-enemy-capture/`.

The manager stores points +0x20, target +0x54 and linked head +0xA0. Links hold
enemy/next, and next is saved before processing. Enemy position/radius/VM ID/flags/
photo points are +0x11F4/+0x1290/+0x12A0/+0x39C4/+0x3A78; do not use old 0x3A00
fixture allocations for live linked enemies. Count/points selection does not
destroy or unlink enemies. Points start at zero even for an empty list.

When flags 0x20/0x800000 are clear and blocked is zero, first VM lookup may clear
a missing ID and fall through safely. A second lookup checks its sprite and the
current target, then four more lookups fetch both sprite dimensions from the
enemy/target. Target VMs/sprites must be live on that deeper path; the original
dereferences missing ones. Dimensions scale by double 0.75 and round to float
before the real axis-aligned overlap helper at 0x41A810. Overlap sets blocked
before actual rotated frame/circle testing at 0x464920, using enemy radius.

For a circle hit, count increments when flag 0x1000000 is clear and either no
0xC014A0 exclusion bit is set, or 0x100 overrides with 0x1000 clear. Every hit
adds its signed photo points regardless of count exclusion. Blocked aliases can
change flags/points during scanning; preserve post-block reads and manager
reload after overlap.

Current proofs pass **51648** full-buffer pairs: main **47040** (27648 direct,
3072 live release, 15360 existing release and 960 state-one callers), callback
**3840** and guaranteed-overlap alias **768**. Main/alias each run 24 fresh
math/precision/rounding shards; callbacks retain twelve legacy-math shards.
Both CRT math paths and all x87 precision/rounding combinations run. Unrelated
standalone score/target/photo/bonus and exhaustion banks were not replayed.
All recorded hashes are current; the read-only audit finds 67 current manifest-
linked producer receipts and 44 current /25 historical proof records.

Tests cover all 256 semantic flag combinations, first missing-VM ID clear,
blocked/null-target/null-sprite gates, rotated/boundary/negative geometry,
duplicate enemies and populations through 64. Live releases feed real enemy
counts/points into authored target/scoring/photo/camera code. The alias sibling
forces overlap before flag/photo-point writes and supplies signed point
sequences that reopen the manager-points block gate. Full 65 enemy buffers,
links, points/blocked/returns, VM/world storage and native CRT TLS/locks/heap/
allocation-free traces compare without masks. Real AABB/circle helpers and
source VM lookup run. Laser callbacks exercise the complete source owner in the
prior empty-list/busy-HUD domain, including frozen angle observations through
fixture-only symbol renaming/native data guards. Original instructions stay
read-only. The private source mutant which drops flag-0x20 points fails case
five at manager+0x20, exercising independent count/points behavior. Deep target
VMs/sprites remain valid; bounded/null-script data, arbitrary dirty-stack score
errno, full FP exceptions, arbitrary ANM programs, real GPU/photo resources and
whole-game fidelity retain their explicit limits.

## Exact virtual laser photo selection

`PlayerCameraLaserCapture.cpp` reconstructs `0x420620`, all 136 bytes. The sole
address field binds `g_PlayerCameraLaserScore` to 0x4B68A4. A cold complete
primary-PE/MAP/PDB comparison and the selective manifest replay both give zero
differences; eight positive/negative Oracle controls pass. Selector is
`capture-player-camera-lasers`. Forty-six instructions, four branches, RET8 and
eight following INT3 are reviewed, with only the release entry call observed;
no interior references/tables/tails/EH. Exact ledger is now 117 owners /27657
bytes /933 fields; this does not recover original whole-link/TU partition.

The real manager uses head +0x18, center +0x470, extent +0x47C and points +0x48C.
Head is captured before points reset and the two forward vector copies. Laser
objects have vtable +0, next +8, state +0xC and active byte +0x7D. State one or
zero active suppresses dispatch; all other states/nonzero byte values qualify.
Next is saved before each callback. Vtable byte offset 0x20 is a real thiscall
method taking original center/extent pointers, angle, one/one and blocked.
Callback returns, not the point accumulator, form the count. Root/head/geometry
are not reloaded between callbacks; callback mutations of future objects remain
visible when those nodes are reached.

The first scalar-coordinate source generated x87 loads/stores, yielding exactly
24 differences in an otherwise identical 136-byte owner. Natural whole-vector
assignments emit the original integer moves, yielding zero differences. This
recovers bit-copy behavior without inert padding, forced registers, fake ABIs
or machine bytes in source. Opaque unused vtable slots have no source stubs.
Evidence is `.analysis/player-camera-laser-capture/`; scalar-copy and late-next
source controls are retained privately. Current proofs pass **35520** paired
cases: main **31680** (12288 direct laser, 3072 live release, 15360 existing
release and 960 state-one callers) plus callback **3840**. Main uses 24 fresh
math/precision/rounding shards; callback retains twelve legacy-math shards.
Every x87 precision/rounding pair runs. Unchanged standalone helper/target/score/
photo/bonus/enemy/exhaustion banks were not replayed. All recorded hashes are
current: the read-only audit finds 68 current linked receipts, 46 current /25
historical runtime records and the 117-owner/27657-byte/933-field exact ledger.

Direct callbacks are actual fixture C++ thiscall members. Tests cover nullable/
aliased blocked pointers, empty/single/64-node lists, all relevant state/active
values, overlapping geometry copies and raw signaling/quiet NaN, infinity,
subnormal and signed-zero patterns. Current/future next/state/vtable rewrites,
head/global-manager swaps, argument mutations, bounded revisits, signed/zero
returns and callback-owned points exercise dispatch order. Selected callbacks
make the current node's data page NOACCESS before return; only saved next may
be used afterward. Pages are restored after traversal for full byte comparison.
Both managers, complete nodes/callback payloads, world/VM and native CRT TLS/
locks/heap compare without masks. Real release laser callbacks now use authored
dispatch. Scalar-float-copy control fails case 16 by quieting a signaling NaN
(manager+0x472); post-call-next control fails case 81 by truncating traversal
(manager+0x48C). No original code patches. Full FP exceptions, arbitrary callback/
ANM programs, dirty-stack scoring errno and Windows/GPU/product closure remain open.

This accepted recipe includes the other authored camera-family sources and
quoted headers; future edits to those selected inputs require explicit
`capture-player-camera-lasers` replay. Earlier no-affected-selector findings
apply to their earlier manifests. Original TU/link partition remains unknown.

## Exact nearby laser point aggregation

`PlayerCameraLaserNearby.cpp` reconstructs complete `0x4207C0`: 56 bytes, sole
global field bound to 0x4B68A4, cold primary and selective replay zero-difference,
eight Oracle controls pass. Selector `count-nearby-camera-laser-points` has its
own independent producer. Existing exact source inputs are unaffected. Review
covers 25 instructions, three branches, RET4 and eight INT3; release has the only
observed entry reference, with no tables/tails/EH/interior references. Exact
ledger is 118 owners /27713 bytes /934 fields, not whole-product coverage.

The captured head is manager+0x18, next is laser+8 and state +0xC. State one is
skipped, while active +0x7D is deliberately irrelevant here. Real thiscall slot
ten (vtable+0x28) receives original position pointer and radius. Saved next
survives callback changes/current-object retirement. Signed callback results
are aggregated, and this owner does not reset points or copy geometry.

Current runtime proofs pass **6912** full-buffer pairs: **3072** direct query
cases in 24 fresh math/precision/rounding shards and **3840** real release-callback
cases in twelve legacy-math shards. Both CRT math modes/all x87 modes run in the
direct bank. Actual thiscall members exercise empty/single/64-node lists,
active-zero delegation, original position/radius values, preserved manager
points/geometry, current/future next/state/vtable mutations, head/root swaps,
bounded revisits, signed returns and NOACCESS retired current-node pages. Both
nearby and capture callbacks now enter source dispatch in release. Complete
nodes/managers/payloads/world/CRT TLS/locks/heap compare without masks. Existing
capture source/producer and unrelated runtime banks are unchanged. A private
source mutant importing capture's active-byte filter fails case 25 at manager
+0x48C; zero active must still delegate here. Evidence/controls are under
`.analysis/player-camera-laser-nearby*`. All recorded hashes are current: 69
linked receipts, 48 current /25 historical runtime records. Bounded callbacks,
finite radius, raw nonfinite position bits, arbitrary FP/program/dirty-stack
errno/Windows/GPU/product limits remain explicit. Future shared selected camera
inputs require both accepted context selectors; whole-link/TU closure is open.

## Mode-six projected quad fog

`AnimationVmMode6.cpp` reconstructs complete `0x45A1A0`. The automatic 1650-byte
code extent omitted two alignment bytes and its four-entry switch table at
`0x45A814`; the reviewed owner is **1668 bytes**, ending `0x45A823`. All 427
instruction starts and table cells were queried. The sole observed external
entry comes from the main VM dispatcher, with no observed interior entry,
shared tail or EH. Twelve following INT3 remain outside the owner.

The native `0x459D90` geometry call precedes distance/color work. A projection
reject returns -1 immediately; fog rejection occurs after quad positions have
already changed. The leaf itself imposes no active/visible/retired/alpha guard.
Distance includes narrowed position+origin, then +offset444, then current-camera
position subtraction; squared distance narrows before the native float sqrt.
The fog threshold and RGB floats belong to fixed 3D camera `0x4D0ED4`, while
its denominator is **currentCamera[0xFC] - currentCamera[0x100]**. Preserve this
mixed lookup. Strictly beyond the fixed threshold, the narrowed factor is
**(fixedBegin - distance) / denominator**; factor >=1 rejects. Native `DE E9`
FSUBP fixes this numerator's sign. RGB floats truncate before interpolation;
results wrap to bytes, while alpha scales by 1-factor. No additional clamp.

Color selections zero/one use primary/secondary uniformly. Two/three use both;
mode two maps vertices 0/2 to primary and 1/3 to secondary, while mode three
maps 0/1 to primary and 2/3 to secondary. Optional manager modulation applies
native per-channel multiplication/saturation first. Successful paths submit mode two.
Cold full-owner comparison is **1668/1728 bytes**, 1637 differences, **48/48**
candidate relocation fields resolved; native has 62 fields, including all five
local fields. Quad byte-store and submit-site multiplicities differ explicitly.
This remains nonexact and changes no accepted selector. Private comparison and
boundary evidence is `.analysis/animation-vm-mode6/`.

Current `.analysis/animation-vm-mode6-runtime/runtime-proof.json` passes **70656**
full-buffer pairs in 24 fresh math/precision/rounding processes: **30720** direct
mode-six and retained **39936** mode-eight/dispatcher/photo cases. Real native
projection/sqrt/modulation/submit run read-only. Full quad/camera/owners, both
managers, buffers, native globals/CRT and every D3D payload compare without
masks. Direct cases cover fog boundaries, mixed cameras, negative factors,
RGB wrapping, modulation, all color selections, inclusive projected depth and
active/visible/retired flags. Assertions check fog-cull geometry writes and an unchanged quad after
projection rejection. Controls fail at **1857** (reversed factor,
alpha F0/F1), **2561** (current threshold, blue 20/F0) and **1667** (mode-two
middle vertices, vertex-one blue 00/20). All new recorded hashes are current;
audit reports 70 linked families, 77 current /25 historical runtime records.

Projection stays native and dedicated mode-six anchors are zero/one/two. Native
`0x459D90` anchor-three paths leave some stack slots without observed prior
initialization; full disassembly/notes are in `.analysis/animation-vm-projection/`.
Do not invent a deterministic fallback or claim authored projection coverage.
Nonfinite/full FP exceptions, arbitrary programs/callbacks, GPU/Windows and
whole-product/link closure remain open. No accepted unit input changed, so no
unrelated cold replay was needed; exact ledger remains 120 owners /28006 bytes /951 fields.


## Mode-seven vertex fog and shared world matrix

`AnimationVmMode7.cpp` owns complete `0x45A9C0` (534 bytes) and shared helper
`0x45A830` (344 bytes). All 150/102 instruction starts, seven/five branches,
sole RET8/RET4 and ten/eight following INT3 were reviewed. Observed entries are
from the dispatcher and mode-five/seven leaves; no interior entries/tables/tails/
EH were observed. Cold comparison is **534/544 bytes, 506 differences, 19/19
fields bound** and **344/363, 350 differences, 6/6 fields bound**. Native fields
include the absolute quad loop-end address; manager field offsets are ordinary
constants. Byte-pointer addends differ in the draw owner; helper multiplicities
agree. Both remain nonexact. Original TU/link partition is unproved.

The helper rebuilds an unfrozen dirty matrix from base, scales its diagonal,
clears dirty bits around X/Y/Z rotations and copies the result. Cached X/Y
translations are added to position+origin+offset; cached Z is replaced. It writes
manager+0x4BD140, returns zero and does not itself submit graphics. Mode five
still calls its native implementation; no source or exact credit for that leaf.

Mode seven transforms four 20-byte manager vertices with this world matrix,
narrows deltas and squared distance, and runs native float sqrt. Fixed 3D camera
supplies position/threshold/RGB floats; current camera supplies the captured
0xFC-0x100 denominator and late packed color at 0x114. Only color mode zero uses
primary; every nonzero mode selects secondary uniformly. Manager modulation and
direct VM activity/alpha/retirement gates are absent. Partial fog uses RGB floats
without mode six's early integer truncation and wraps results to bytes. Alpha
is preserved by fog. Full fog writes current packed RGB with selected alpha and
continues submission. The leaf calls submit mode two, then resets all four RHW
values to one; moving this reset before submit changes real buffer bytes.

Current `.analysis/animation-vm-mode7-runtime/runtime-proof.json` passes **20352**
full-state pairs: 13824 direct mode-seven, 6144 direct world-helper and 384
selected dispatcher cases, in 24 math/precision/rounding processes. Real D3DX,
sqrt and submit execute with original code read-only. Complete owners/managers,
matrices/camera/quad/buffers/native globals/CRT and all D3D payloads compare
without masks. Submit callbacks replace quad RHW/colors/global roots/device;
executed phases are asserted. Four source controls fail: current-camera distance
at **17**, early fog-float truncation at **97** (C8/C7), cached Z at **17**
(manager+0x4BD17A) and early RHW at **1** (render buffer+0x4E). All five new proof
hash sets are current: 70 linked families, 82 current /25 historical records.
Unchanged dependencies were reused; only selected caller branches and new owners
ran. No accepted selector includes these new files. Nonfinite coverage is raw
untouched matrix slots; fog/distance arithmetic is finite. Arbitrary programs/
callbacks, full FP exceptions, GPU/Windows and product/link closure remain open.


## Vertex strip and fan state submission

`AnimationVertexDraw.cpp` reconstructs complete strip `0x45B3C0` (294 bytes)
and fan `0x45B820` (246 bytes). All 95/78 instruction starts, seven/four local
branches, both strip returns/sole fan return and ten following INT3 each were
reviewed. Two observed entry callers each, with no observed interior entries,
tables, shared tails or EH. Complete cold comparison is **294/301 bytes, 298
differences, 11/11 fields bound**, and **246/234, 239 differences, 10/10 bound**.
All native external multiplicities agree. Both remain nonexact; no accepted
selector includes the new independent inputs. Original TU/link closure is open.

Strip requires active, visible and primary alpha. It ignores secondary alpha
and retirement. It flushes captured pending quads, binds texture before state,
sets FVF 0x144 and diffuse ARG2 when vertex cache differs from three, then
applies quad state. Its texture-stage guard/store use the current global manager;
the store reloads that root after both API callbacks. Fan has no such leaf
activity/alpha guard. It sets FVF/cache three, applies state before loading the
sprite texture, then unconditionally flushes the current global manager and
turns off Z writes. Its late ARG2 test uses captured cache value one. Both pass
unchanged buffer and unsigned count-minus-two to DrawPrimitiveUP with 28-byte
stride, strip/fan topology respectively, and return zero even if the API fails.

Current `.analysis/animation-vm-vertices-runtime/runtime-proof.json` passes
**3200** full-state pairs: **3072** direct strip/fan and **128** selected dispatcher
modes 9/11/12/13. Two fresh CRT math-flag processes use PC53/nearest; owners do
no FP arithmetic. Native flush/state and genuine fixture D3D methods run with
original code read-only. Complete owners/managers/globals/CRT, buffers and all
D3D payload bytes compare without masks. Raw NaN/inf/subnormal vertex bits,
cache combinations, leaf guard differences, zero/one/two/normal/large counts,
uint wrap and API failures run. Invalid large primitive counts retain every
argument but skip payload reads and return INVALIDCALL in the fixture; GPU
validation/output is unproved. Callbacks mutate sprites, VM buffer/count and
passed vertex bytes, and swap device/global roots during flush/texture/FVF/state/
stage calls. Required execution and original buffer arguments are asserted.

Controls fail at **50** (fan guard, quad-call counter), **1353** (early fan
texture, cached texture pointer), **961** (captured fan flush, 14 versus eight
API events) and **324** (captured strip stage store, manager+0x4BD64F). All five
new recorded hash sets are current: 70 linked families, 87 current /25 historical
runtime records. Unchanged dependencies were reused; no unrelated replay.
Arbitrary programs/callbacks, Windows, GPU and product/link closure remain open.

Fresh Ghidra entry queries for adjacent UV candidates `0x45B170/0x45B280` and
code at `0x45B390/0x45B4F0/0x45B580/0x45B6D0` found no references. The latter
include color-copy, quad append and untextured strip/fan routes omitted from the
automatic inventory. Their origin/extents/control-flow questions remain
provisional, with no new source/exact count or denominator change. Retain
`.analysis/animation-vm-vertices/unreferenced-neighbors.txt`, fresh decompile and
full gap disassemblies for that review; do not infer deadness from absent xrefs.


## Curved-laser ribbon and late head origin

`CurvedLaserDraw.cpp` owns complete `0x426690`: 911 target/903 source bytes,
**835 differences**, **39/39 fields bound** with equal native multiplicities.
Three anonymous private angle constants are independently value-checked against
target read-only data. All 262 instructions, fifteen local jumps, sole return,
following INT3 and vtable cell `0x49EF78` were reviewed; no observed interior
entry/table/shared tail/EH. This remains nonexact. The native entry takes ECX;
current ordinary source interface does not establish the original virtual-class/
TU/link ABI. The 0xFBC view is the seeded accessed extent, not a proven complete
class allocation. No accepted selector includes these new files.

Points are 32 bytes, position at zero and angle at 0x18. Each generates two
28-byte white vertices with RHW one, shared U and body-VM V endpoints +0x88/
+0x98. Normals use point angle +/- float-rounded half-pi, preserving the explicit
short-turn pre-wrap, normalize-difference, normalize-half and normalize-sum
stages for later points. The native normalizer is bounded, so repeated calls
must not be algebraically removed. Polar width narrows after multiplying by
0.5; point translation narrows before separate double 128/192 X offsets and
16 Y offset. Z becomes zero. U updates with wide 1/(count-1)+current U, narrowed
only after addition; narrowing the reciprocal first changes PC53 results.

Strip submission uses embedded body at 0x63C, then current count/threshold,
points root and global manager are reloaded before optional head at 0xAF8.
The head write is **origin +0x42C** (object +0xF24), preserving independent
position +0x438. An initial field mix-up was caught by the first runtime case
and retained as a negative control. Leaf returns are ignored; this owner returns
zero. Empty/negative counts have no invented guard before the native head-tail
read; the fixture provides valid padded point storage for those cases.

Current `.analysis/laser-draw-runtime/runtime-proof.json` passes **16896** pairs
in 24 math/precision/rounding processes: 12288 geometry, 3072 callback and 1536
raw-FP cases. Native normalize/polar and other real draw dependencies run
read-only with source strip/head dispatcher and 6/7/8 leaves. Full seeded view,
point banks/vertices/managers/VMs/native globals/CRT and D3D payloads compare
without masks, including FP status/control after setup flags are cleared.
Counts -4 through 128, zero/negative widths, large/wrap angles, U/V endpoints,
head/body gates and raw NaN/inf/subnormal point/angle/width values run. Masked
single-point division-by-zero is covered; full unmasked exception behavior is open.

Submission callbacks change count/threshold/storage roots, mutate the last point
and swap global manager/device. Replaced point pages become NOACCESS; originals
pass and pages are restored only for snapshot. Controls fail at **1** (wrong
head field), **155** (omitted pre-wrap), **257** (early U narrowing, PC53; B7/B8)
and **514** (cached old points; source access violation). The U mutant passes
PC24 calibration, which is retained without an extra coverage record. All five
new recorded hash sets are current: 70 linked families, 92 current /25 historical
runtime records. Arbitrary programs/callbacks, full class/vtable layout, unmasked
FP exceptions, GPU/Windows and product/link closure remain open. Private evidence
and ABI limits are in `.analysis/laser-draw/` and its runtime sibling.
