# TH125 technical findings

This is a consolidated technical reference. Current acceptance and totals live
in `config/matches.csv`, `config/match-units.toml` and [PROGRESS.md](PROGRESS.md).
Candidate measurements below are observations from particular compiler
contexts. They require a fresh full comparison before acceptance.
The longer chronological experiment history is preserved in Git, including
`git show b8085b7:docs/KNOWLEDGE_BASE.md` for the complete pre-cleanup
Web-agent record and `2f8aeed` for the earlier local checkpoint.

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
`0x430AD0` and 6340-byte bonus-presentation owner at `0x433C20` are now reviewed.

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

The maintained candidate is also 367 bytes but has seventeen residual bytes:
decoder-argument scheduling +87..97, header reload +105/108, signature compare
+131/138 and record-copy address +187/191. It is outside the exact-only registry.
`build/match-linked/ScoreRecordLoadCurrent` and the current comparison JSON are
retained as this active frontier, alongside the accepted constructor context.

The single checksum API is now `(data, bytes)`; all call sites were updated.
This ordinary signature change recovers both native checksum-load sequences
while preserving the exact 77-byte helper. It reduces the parser residual from
thirty to seventeen bytes. Reversing decoder arguments, snapshot/index/bank
locals, subscript rearrangement, commuted additions and the tested allocation
annotation/profile controls did not improve the remaining residual. Recover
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

## Retained negative findings

Historical experiments remain in Git at `b8085b7`, with private comparison
reports and scripts in `.analysis/`. Rebuildable variant binaries were cleaned.
The older 1585-byte worker residual and nonexact transparent-pixel frame are
superseded; do not reopen them as current frontiers. Artificial 64-bit queue
returns, dummy template identities, barriers, forced registers and frame padding
were not adopted. Queue overflow/clamped insertion `0x449AB0` is a separate
exact 25-byte owner: positive capacity is required and original callers/member
identity remain unknown. Generic runtime lock helpers still retain a one-byte
SIB encoding difference; exact callers do not grant them credit.


### Stored-photo repair and edge loop

The omitted complete wrapper at `0x43E2A0` now matches 18/18 bytes with its
single resolved call to `FixBestShotEdges` at `0x43E2C0`. Eight linked
Oracle controls pass. This is an independent exact owner, not evidence of
complete callee matching.

In the genuine score-save caller context the 809-byte edge routine now
compiles to 809 bytes (previous candidate 863), frame 0x1c, native ret 8,
three resolved calls, and exactly one residual byte, offset 0xA0. The
target compares the column stack slot against EDI after clearing the
accumulators; the candidate compares against EBP. Both registers are
zero there. Signed integer sums/divisions, direct indexed neighbor reads,
averaging before RGB writes, in-place alpha expansion, and ordinary local
initialization order account for the recovered frame and instruction
sequence. Preserve the native width-based lower alpha check separately
from the stride-based RGB reads. The 809-byte candidate is not counted
as exact. All eleven existing dependent selectors cold-match; the score
factory EH closure still matches (11-byte action, 27-byte handler and
44-byte data contribution).

### Photo upload frame and neighboring sound-test owners

A fresh complete `UploadBestShotPixels` build still has thirteen differences
across 207 bytes after all three address fields are resolved: the 0x14 frame
and its stack offsets differ from native 0x18. Aggregate RECT initialization
retains the same thirteen differences; zero initialization grows to 217 bytes;
moving RECT to the outer scope retains 207 bytes but causes 51 differences.
Do not add unused storage to fill the frame. Diagnostic sources and complete
comparisons are retained in `.analysis/upload-rectangle/`.

The neighboring `0x43E780/0x43EAA0/0x43EBA0` owners belong provisionally to a
sound-test controller rather than the photo pipeline. Native strings are
`Sound Test`, `S.E. %d` and `Quit`; draw state is at +0x30/+0x34. The destructor
removes tasks at +8/+0xC, clears singleton `0x4B68D4`, calls `0x452C50` and
tears down ThreadInf at +0x10. Text callee `0x401830` is now exact as described below; controller construction,
full destructor EH closure and other caller relationships remain open. The
controller destructor identity alone grants no exact credit. Target-pinned decompilation is private at
`.analysis/photo-controller-decompile.c` with its Ghidra log.

### Sound-test drawing and debug text

Three complete owners cold-match: `DrawSoundTest` at `0x43EAA0` (236 bytes,
nineteen fields), `DebugTextManagerView::Print` at `0x401830` (123 bytes,
four fields) and `Add` at `0x401510` (410 bytes, one field). All three pass
eight positive/negative linked Oracle controls each. Only their two producer
contexts were cold-built. All 59/30/89 instructions, local branches, returns,
GS action and following alignment were reviewed; no switch table or EH
closure belongs to these owners. The seven-byte forwarding owner `0x43EB90`
was absent from inventory and is now separate, without exact credit.

The draw owner uses a one-case switch and four calls through the real
formatted-text interface. It preserves double arithmetic for the selection
marker, the captured sound index at +0x10C and the global manager refresh.
`DebugTextId` is a four-byte C++ value result: ordinary constructors recover
the hidden return storage without a fictional calling convention. Print
assigns the submitted temporary ID to its return object; direct initialization
would elide the native temporary. Its original unbounded formatting and
post-submit flag write, including the full-queue path, are retained.

Add allows 320 queued entries, copies the text and position, propagates
manager defaults, resets the lazy timer and skips zero when the ID wraps.
Native x87 copies identify the two float defaults; keeping timer reset as a
normal inline operation recovers its actual load scheduling. Header storage
views and several member names remain provisional. Source-owner exactness
does not close the original TU partition, manager data placement, complete
sound-test controller or whole-game runtime behavior.

The next queue owner `0x4018B0` (340 provisional bytes) filters entries at
+0x134 and switches the integer camera mode at +0x128. Ghidra's inferred
float parameters/comparisons here are incorrect: native CMP instructions
establish integer semantics. It flushes the existing exact animation batch,
selects camera storage `0x4D0ED4/0x4D0FEC`, applies camera state through
`0x42A6E0` (361 provisional bytes), sets the D3D viewport at camera +0xCC,
and calls entry renderer `0x401A10` (now reviewed as 3124 bytes including four tables). The queue-pass comparison is now closed below; camera and
entry-renderer exactness remain open; do not force
the provisional EDI camera input with a custom ABI. The target-pinned
queue-pass decompile is private in `.analysis/debug-text-update-decompile.c`.

### Text pass and runtime camera

`RenderDebugTextPass` at `0x4018B0` is exact across all 340 bytes and 23
resolved fields. Its complete 90 instructions, seven local branches, both
RET8 exits and twelve following INT3 bytes were reviewed; there are no tables
or EH actions. One new producer context passed cold replay and eight linked
Oracle controls. Existing owner inputs were not changed or replayed.

The pass retains a pointer traversal and captures a changed camera mode
before Flush. Reading the entry again after Flush would change its behavior
under callback mutation. It preserves the empty-pass reset, global camera
reload after Apply, ignored COM errors and final mode store.

The real `RuntimeCameraView::Apply` body is reconstructed and compared in full
but remains nonexact: 361/361 bytes, all twelve fields bound, four residual
bytes at +0x110/+0x111/+0x113/+0x114 exchange one x87 multiplication operand
pair. Its 113 instructions, four branches, final RET and seven following INT3
bytes were reviewed. Ordinary matrix APIs, unsigned viewport conversion,
inline cross product, in-place normalization and refreshed batch-scale writes
recover the whole body. The existing real rectangle/batch caller graph is
needed to retain its private EDI receiver and the batch's ESI receiver; the
minimal singleton-only graph specializes those inputs differently. No custom
ABI is used. Diagnostics and the complete camera report are retained under
`.analysis/runtime-camera/`.
A scalar-temporary cross-product control shrinks to 353 bytes and a 0x20
frame, changing both evaluation and store scheduling. It is not adopted;
the retained vector-temporary source keeps the native 0x28 frame. The private
control and full twelve-field comparison are `scalar-cross.cpp` and
`scalar-cross-comparison.json` in that directory.

Camera storage and the text entry renderer at `0x401A10` remain open owners.
Exact queue-pass code does not accept its nonexact camera callee, establish
the original TU partition/global placement or prove actual GPU behavior.

### Camera preset initialization

`InitializeRuntimeCameras` at `0x42A850` is reconstructed as a complete
807-byte target / 806-byte candidate, not accepted as exact. All 69 candidate
fields resolve through real symbols and addends; an independent native
absolute-operand scan agrees in address identity and multiplicity. All 173
instructions, three local branches, both RET exits and nine following INT3
bytes are reviewed. Remaining differences are temporary/store and x87
scheduling, not missing branches or omitted fields.

It sets the 2D camera at `0x4D0FEC`, 3D camera at `0x4D0ED4`, and a third
square camera at `0x4D1104`: roots are 0x118 apart, while the maintained view
still leaves trailing storage open. The 2D viewport is 640x480. Flag 0x4000
selects the 3D rectangle (128,16,384,448) versus (0,0,640,480), and the third
rectangle (109,0,422,480) versus (0,0,512,512). Both flag reads are retained;
the final Y store belongs after the second read. Matrix/right/scale fields
not written by the native initializer are preserved.

A private native fixture executes the original read-only SEC_IMAGE owner
against ordinary COFF source for 5,328 cases: zero/FF/random backing bytes,
both flag states at every aligned DWORD across the 1,184-byte camera/guard
region, and all three x87 precisions. Every byte agrees, including aliases
that change the second flag read after earlier camera writes. Only data
symbols are bound absolutely; no code is written or patched. Proof, source,
runner and input hashes are in `.analysis/runtime-camera/initialize-runtime*`
and `run-initialize-runtime.py`. This is bounded initialization behavior,
not LTCG exactness, D3D/GPU, Apply or whole-product validation.

A three-component constructor-vector control leaves initialization nonexact
and worsens Apply from four to twelve residual bytes, so it is not adopted.
Current diagnostic initializer reproduction is `build-initialize.py` with
`compare-initialize.py` in the same private directory. The one affected
accepted selector, `render-debug-text-pass`, cold-replays exact after the
new camera declaration; unrelated owners were not replayed.

### Complete text-entry owner and sprite selection

`RenderDebugTextEntry` at `0x401A10` owns **3124 bytes**, not the old 2983-byte
instruction-only inventory extent: 2983 instruction bytes, one compiler NOP,
and four contiguous jump tables of 9/8/8/10 entries. All 778 instructions,
143 direct local jumps, four indexed transfers and 35 table destinations
are reviewed, followed by twelve INT3 bytes before the next function. There
is no EH closure. No owner was shortened to improve a match.

The full renderer is now authored in `DebugTextEntry.cpp`, including delay,
all ten font modes, alignment, punctuation atlas selection, newline/space
state, UV selection, sprite metrics and shadow/foreground passes. Native
x87 operations require double-width alignment expressions through each
position store; an intermediate float width would round too soon. Preserve
font-8 A/E alignment widths separately from rendering widths, previous-glyph
space advance, numeric-font Y resets and the half-alpha black shadow.

With the real quad and draw sources linked, the complete renderer candidate
is 3048 bytes. Its 66 external fields all bind
through source symbols/addends; the native owner has 68, so multiplicities
remain different. All 39 owner-relative fields, including
35 table entries, are decoded and retain their actual offsets during
rebasing; no local differences are masked. Both owners include all four
tables. Full-span comparison has 2852 differing byte positions and no
unbound fields. The renderer is not exact or runtime-validated. Quad generation
and drawing are now authored separately, with their own remaining differences.
The ordinary source declarations deliberately do not force those registers.
Reproduction and reports remain private in `.analysis/debug-text-entry/`.

The real dependency `SetAnimationVmSprite` at `0x402BC0` is independently
exact: all 93 bytes, 24 instructions, the final RET, no address fields, and
three following INT3 bytes reviewed. It sets the sprite and eight UV-cache
values; chained assignments recover the native float materialization and
store order. One cold primary context and four positive/negative Oracle
checks pass. This gives no acceptance credit to the parent renderer.

### Complete axis-aligned quad calculation

`CalculateDebugTextQuad` at `0x459080` has a complete **1181-byte** owner:
299 instructions, fifteen local jumps, one RET8 and three following INT3
bytes; no tables, shared tails or EH actions. The source in `AnimationQuad.cpp`
retains VM metrics at `+0x60/+0x64`, three-factor local scaling, optional
parent scaling, two independent alignment switches and the extra position
at `+0x444`. Centered coordinates use `floorf` with explicit single-precision
half-width/half-height materialization. Alignment value three preserves the
old coordinate. Parent positions are recomputed for each output vertex;
the final local Z replaces the parent-translated Z, including under aliases.

The ordinary /GL source naturally recovers VM in ESI, bottom vertices in
EBX/EDI and two stack arguments. It does not force registers. Complete
comparison is **1181/1199**, with all three fields bound (two `_floor` calls
to `0x48CEC0` and the double half constant at `0x4A27C0`), no omitted fields,
and **1089 differing byte positions** in the full submission context. An
earlier real-draw context with unresolved state/append bodies naturally
recovered the native 64-byte alignment prologue and had 576 differences.
Adding those actual bodies changes the private clobber information and
returns to an ordinary frame. No alignment declaration or padding was added;
these context-specific results do not establish the original TU partition. Float/local
scheduling and the repeated parent-vector loads still differ. An initially
outlined parent-vector helper was replaced by explicit inline vector arithmetic
to retain the four actual operations within this owner.

The private differential fixture passes **12288 finite cases** against the
original SEC_IMAGE code: all sixteen alignment combinations, absent/active/
disabled/self parent, eight samples and eight vertex-alias arrangements,
with all three x87 precisions. It checks complete VM, parent, vertex and
guard bytes; aliases include local-origin, local-position, parent-offset and
parent-metrics fields. Original non-executable data sections are mirrored in
fixture-owned storage at native addresses; read-only constants stay read-only.
No original file or code is changed. Sources, runner, hashes and comparison
remain in `.analysis/animation-quad/`. NaN/infinity payloads, arbitrary
memory overlap, D3D/GPU and whole-game behavior remain outside this fixture.
This is behavior evidence, not exact-code acceptance. Only the affected
`set-animation-vm-sprite` selector was cold-replayed; it remains 93/93 exact
with all four Oracle controls passing in the expanded real-source context.

### Complete quad draw owner and pixel rounding

`DrawDebugTextVm` at `0x458850` owns **1592 bytes**, including the previously
omitted three-byte LEA alignment and four-entry color-mode table after its
1573 instruction bytes. All 385 instructions, forty direct local jumps,
four table destinations and the sole RET4 are reviewed; eight INT3 bytes
follow. There are no EH actions. The typed source retains manager XY offsets,
current-rounding-mode pixel snapping, four VM corner caches, UV repetition,
viewport rejection, texture/vertex-mode flush order, uniform/gradient color
selection, channel saturation and the real state/append call sites.

The current generic-manager /GL candidate is **1600 bytes**, including the
complete four-entry table, with **505 differing byte positions**. All **100
fields** resolve: 95 external identities/multiplicities agree with an
independent native operand scan, and five owner-relative fields preserve
their actual offsets. No local differences are masked and no rounding calls
remain unmatched. This is still a complete mismatch, not exactness credit.
The former 1692-byte C++ floor/ceil implementation is historical.

The source preserves the four-edge FRNDINT/half-pixel operation as a bounded
x87 numerical block. Typed vertex size/member offsets and the actual quad
symbol determine its data operands; there are no raw opcode bytes, fixed GPR
parameters, fabricated stack arguments or code writes. The public read-only
half-pixel constant's float payload matches original `0x4A1D60`. Ordinary C++
handles the surrounding offsets, caches, UVs, viewport comparisons and color/
state/batch behavior. Drawing flags are now ordinary `int`, and the color
selector uses the promoted 32-bit flag expression. The real source symbol
and its wrapper linkage follow that interface. Private D3DCOLOR typedef
substitution reproduces 1600/505 and is not adopted.

The private `.analysis/animation-quad-draw/` fixture passes **1536 finite
pre-submission cases** through all four viewport rejection planes, three
x87 precisions and all four rounding modes. It compares all VM, global quad
and manager bytes after offsets, snapping, corner caches and UV writes.
A separate **65536-pair** check covers every byte input/factor of the actual
25-byte channel helper. These checks do not execute texture changes, color
placement, render-state application, append or GPU submission. The broader
chain and single-payload tests below cover additional paths. The old C++
rounding-helper comparison remains historical; the field-complete hardware
candidate and four affected selectors are verified below.

A shared MainRuntime camera-storage control emits the same nonexact 806-byte
initializer as the separate-root view. Neither that control nor vector-value
construction resolves the camera scheduling frontier; neither is adopted.


### Exact quad submission dependencies

`AnimationQuadSubmission.cpp` recovers two complete owners in one cold primary
context: **ApplyAnimationQuadState, 416 bytes / 21 fields**, and
**AppendAnimationQuad, 142 bytes / zero fields**. The former includes 387
instruction bytes, one NOP and all seven switch-table entries; 128
instructions and eleven direct local jumps are reviewed. Thirteen external
fields and eight owner-relative fields bind without masking. The next five
bytes at `0x458840` are a separate direct-jump forwarder, followed by eleven
INT3 bytes; they are not folded into this owner or credited as a new match.
The append owner has 43 instructions, a final RET and two following INT3
bytes; the independent next entry is `0x459040`. Neither owner has EH.

Natural source case order `0,1,2,3,4,6,5`, visible in the native block order,
recovers the original blend-state tail merging. Ascending order emitted
392 bytes and is retained only as a private negative control. Both state
caches re-read VM flags after Flush, every COM call fetches the current
global device, and the call counter increments even for blend value seven.
Appending emits two triangles in vertex order `0,1,2 / 1,2,3`; the manager's
`batchBase` field is its advancing write cursor, reloaded for each copy.
The source deliberately retains these copies instead of snapshotting the
quad or cursor, which would change overlap behavior.

Selective cold replay accepts both owners and preserves the affected sprite
setter. Nine state and four append Oracle controls pass, including a moved
local table destination rejection. No unrelated unit was cold-replayed.
A private native fixture passes **31104** full state/Flush cases and **639**
append cases. It compares all six committed manager pages, guarded VM and
buffers, runtime data and complete COM traces. State tests cover every blend,
cache and filter value, empty/nonempty batches, VM/manager/device changes in
callbacks, ignored HRESULT failures and counter wrap. Append tests cover
three byte patterns, three counts and 71 DWORD-aligned overlapping source/
destination arrangements. Original SEC_IMAGE instructions remain untouched;
only seven data table entries are adapted into fixture-owned read-only
storage so they reference the mapped original blocks. Actual GPU output and
arbitrary overlap with manager pointer fields remain untested. Sources,
runner, hashes and complete comparisons are private in
`.analysis/animation-quad-submit/`.


### Integrated finite quad draw validation

The complete `DrawDebugTextVm` chain now passes **64512** native differential
cases with the real state, Flush and append bodies, plus **1536** full-path
cases spanning all three x87 precisions and four rounding modes. All four
snap/color-preservation modes, four gradient modes, eight blends, texture/
vertex/state cache changes, modulation, empty/nonempty batches and ignored
HRESULT failures are exercised. Callbacks change VM flags/colors, the quad,
texture cache, current manager/device and counters during actual COM calls.
Every byte of eight committed manager pages, guarded VM, global quad,
camera/runtime and buffers agrees, as do complete COM and vertex traces.
Uncommitted manager gaps stay inaccessible.

The fixture uses unchanged original SEC_IMAGE instructions, two original
read-only numeric constants and separately adapted read-only table data
(seven state and four draw entries). The first fixture attempt omitted the
half-pixel constant; adding the original data fixed that fixture discrepancy
without source changes. Reproduction, output and input hashes are in
`.analysis/animation-quad-submit/full-draw-runtime*` and
`run-full-draw-runtime.py`. This extends the prior pre-submission tests; it
still does not establish NaN/infinity payload behavior, arbitrary overlapping
manager fields, actual GPU output, full text-entry behavior or exact code.
No accepted source changed, so no further compiler replay was needed for
this evidence-only update.


A bounded VC9 rounding control adds `/fp:fast` and `/QIfist` to the existing
/GL profile and checks explicit float/double floor, ceil and 32/64-bit
integer round trips. The linked output still uses calls or FISTP/FILD;
no FRNDINT is generated. Explicit intrinsic pragmas and double floor
arguments do not close that gap. These are negative controls, not a new
accepted profile; evidence is private in `.analysis/pixel-rounding/`.
A separate constructor/operator-based quad vector emits 1479 bytes with
1381 differing positions and all three fields bound, worse than the current
1199/1089 result. It is not adopted. The baseline comparison has been
restored; constructor source and its complete comparison are retained under
`.analysis/animation-quad/constructor-vector*`. No tracked source or accepted
recipe changed, so no cold replay was needed for these findings.


### Unsnapped quad calculation and real draw path

`CalculateUnsnappedAnimationQuad` at `0x459560` is a complete **1081-byte**
owner, with 269 instructions, fifteen direct local jumps, one RET4 and seven
following INT3 bytes; no tables or EH. Its sole external field is the double
half constant at `0x4A27C0`. It shares the snapped path's local/parent scaling,
alignment, four parent-position reads and final Z overwrite, but preserves
fractional centered coordinates instead of calling floor. The ordinary
source in `AnimationQuadUnsnapped.cpp` naturally receives VM on the stack
and four output pointers in EBX/EDI/ESI/EDX. Complete comparison is
**1081/1098**, all fields bound, **533 differing byte positions**; the full
owner is retained and remains nonexact. The differences include parent
pointer retention and final vector-address formation, not missing code.

The actual `DrawUnsnappedAnimationVm` caller at `0x4599A0` computes the global
quad and submits it through `DrawDebugTextVm` with mode zero. Its complete
**54-byte** primary owner, all twenty instructions, six fields, RET8 and ten
following INT3 bytes are reviewed. Cold replay and eight positive/negative
Oracle controls pass. This is a byproduct of reconstructing the full geometry
path, not evidence that the 1081-byte callee or whole draw chain is exact.
Only this new selector was replayed; older accepted source inputs did not
change.

Private native fixtures pass **12288** direct geometry cases with guarded
VM/parent/vertices and aliases, **24576** integrated geometry/draw/state/
Flush/append cases, and **6144** full-chain precision cases. The chain covers
all sixteen alignment combinations and four parent modes (none, active,
disabled and self), colors/modulation, cache/texture changes, callbacks and
ignored HRESULT failures. The precision suite spans all three x87 precisions
and four rounding modes; the broader chain suite derives some blend/count
values rather than claiming their full Cartesian product. Original code and
three numeric constants are unchanged/read-only; two data tables are adapted
in fixture-owned read-only storage. Complete VM/parent/global quad, eight
manager pages, runtime/camera and buffer bytes plus COM traces agree. Actual
GPU, NaN/infinity payloads and arbitrary manager-field overlap remain open.
Evidence and runners are private under `.analysis/animation-rotated-quad/`
(the directory's initial hypothesis name predates the unsnapped identification).


### Rotated quad calculation and hardware trigonometry

`CalculateRotatedAnimationQuad` at `0x459A60` owns **705 bytes**, with 219
instructions, fifteen local branches, a RET4 and fifteen following INT3
bytes; no tables or EH. VM angle at `+0x2C` optionally adds the parent's angle.
Local/parent scale and XY translation feed per-axis corner offsets, then a
2D rotation; Z is the local position/origin/offset sum and excludes parent Z.
Unlike the two axis-aligned owners, alignment value three leaves uninitialized
local offsets; the source preserves this unsupported case without new guards.

The native computes both trigonometric components with FSINCOS. Ordinary
sin/cos under `/fp:fast` instead emits FCOS/FSIN and changes surrounding
arithmetic, including a negative-half constant absent from target read-only
data. Scoping fast mode to a forced-inline C++ helper still produces CRT
calls after inlining into a precise caller. The maintained source uses one
four-operation x87 numerical primitive (`fld` angle, FSINCOS, store cosine,
store sine), with compiler-owned local storage and no GPR argument contract.
The rest is ordinary C++ under the unchanged profile. This preserves the
actual control-word-dependent operation instead of accepting a different
math backend or hand-writing the owner.

Complete linked comparison is **705/705**, one double-half field bound,
**492 differing byte positions**. Parent retention and FPU scheduling still
differ. Its real 45-byte mode-zero caller at `0x459D30` is diagnostic-zero
with all six fields bound; it is not entered in the exact ledger. An
independent identical native wrapper starts at `0x459D60`; no duplicate
function or match count is manufactured from it. Native differential checks
pass **6912** finite cases across nine defined alignment combinations, four
parent modes, eight samples, eight output-alias arrangements and three x87
precisions. Every VM/parent/vertex/guard byte agrees; source and mapped
original code use the same hardware numerical operation. Actual GPU,
alignment three, special-value payloads and arbitrary field overlap remain
outside this fixture. Sources, runners and comparisons are private under
`.analysis/animation-transformed-quad/`.

Two bounded parent-expression controls for the unsnapped owner retain 1098
bytes and leave 530/531 differences, so neither replaces the 533-difference
baseline. A parent-branch split for the rotated owner expands it to 789 bytes
and is also rejected. Full comparisons and sources remain private, and both
baseline reports are restored. These are not accepted-profile changes.
No previously accepted source input changed; no unrelated cold replay ran.


The real rotated wrapper now also passes **13824** integrated geometry/draw/
state/Flush/append cases and **3456** full-chain precision cases. The primary
suite crosses nine supported alignments, four parent modes, all four colors,
cache/modulation/texture changes, callback mutations and ignored HRESULTs;
blend/count values are derived rather than exhaustively crossed. The precision
suite spans eight angles (signed zeros, small values, float-rounded pi/half-pi
and a larger finite angle), three x87 precisions and four rounding modes.
Complete guarded VM/parent/quad, eight committed manager pages, runtime,
camera, buffers and COM traces agree. Original instructions/constants remain
read-only, with state/draw tables adapted only in fixture-owned read-only
data. Alignment three, special-value payloads, arbitrary field overlaps and
actual GPU output remain excluded. Current source/runner hashes and results
are in `.analysis/animation-transformed-quad/chain-runtime-proof.json`.
This extends behavior evidence without changing source or exactness credit;
no additional compiler replay was needed.


A further pixel-rounding control uses a normal MSVC float-return numerical
primitive with FRNDINT. It compiles without an invented parameter ABI, but
the COFF caller still spills/reloads its scalar arguments and results.
A separate diagnostic batched pixel operation accesses only the real quad,
typed vertex offsets and a public read-only half-pixel constant (payload
checked against `0x4A1D60`). Its complete /GL draw owner is **1592/1616**, with
**102 decoded/resolved fields** (97 external, five local), no unmatched
rounding calls, and **1507 differing byte positions**. That initial control is not exact and
was not adopted; the later typed/current variant below passed native checks.
Sources, compiler output and complete comparison remain private under
`.analysis/pixel-rounding/x87-return-control*`, `quad-batch-control*`,
`build-batch-control.py` and `compare-batch-control.py`. This identifies a
field-complete next candidate; adoption still requires relevant native
checks and selective replay of the affected accepted input closures.


### Unordered Y culling correction

An expanded native fixture found a real source mismatch: with quiet NaN
`0x7FC00001` in vertex zero's Y coordinate, mode zero and a viewport above
the other vertices, the original returns without COM calls while the former
`y0 <= y1 ? y1 : y0` expression issued twelve. The native initial maximum
selects `y0 > y1 ? y0 : y1`, including unordered operands. The maintained
source now uses that expression; finite equivalence was insufficient.

The corrected source passes **61440** one-coordinate cases: 32 binary32
payloads in eight XY slots, inside and four rejection planes, four modes,
three x87 precisions and four rounding modes. Signed zeros, subnormals,
rounding boundaries, large finite values, infinities and quiet/signaling NaNs
are covered. Complete guarded bytes, COM traces and `_statusfp` exception
flags agree. Evidence is private in `.analysis/pixel-rounding/special-*`,
`special-runtime.cpp` and `run-special-runtime.py`. Multiple simultaneous
payload perturbations, arbitrary field overlap and GPU output remain open.
The prior inside-only 12288 cases did not expose the viewport counterexample.

Only the four affected accepted selectors were cold-replayed; all remain
exact with their existing Oracle controls. The finite full-draw, unsnapped
and rotated chain fixtures were refreshed against this source and pass.
This behavioral fix adds no exactness credit. The hardware/ordinary-int
variant described above is now maintained after its relevant native and
selective cold checks; the complete draw owner remains nonexact.


### Current pixel operation verification

After replacing the compatibility rounding helper and restoring the integer
flag interface, all four affected accepted selectors remain cold exact:
sprite selection, quad state, triangle append and the unsnapped wrapper.
Their existing 4/9/4/8 Oracle controls pass. The wrapper recipe binds the
actual new ordinary-int symbol at the same original target address; no
calling-convention or register annotation is invented.

Current-source native tests pass **64512 + 1536** full draw/rounding cases,
**24576 + 6144** unsnapped-chain cases, **13824 + 3456** rotated-chain cases,
and **61440** one-coordinate payload/viewport cases including reported FP
exception flags. The direct snapped/unsnapped/rotated geometry tests and
pre-submission/channel fixture were refreshed for the new header and pass.
The exception tests use masked exceptions; unmasked trap timing, multiple
simultaneous payloads, arbitrary field overlap and actual GPU remain open.
Current reports/hashes are the existing per-area private proof files and
`.analysis/pixel-rounding/special-proof-maintained.json`.

The residual instruction comparison localizes differences to addition operand
selection, temporary lifetime and packed-color register allocation (the
candidate retains the second color where native retains the color mode).
All tables/fields and the full owner remain compared. Do not turn the
remaining size gap into an eight-byte-only claim: 505 positions differ.
Further work should inspect actual color-value/caller structure rather than
force registers or permute local names. No exact ledger count changed.

## Origin review and TH095 reuse routes

The source-owner review closes 76 stale `unknown` origin entries. Their
existing target comparisons, typed source and complete boundary evidence
identify application/engine ownership, independently of whether they match.
This includes the 1866-byte transparent-pixel operation, persistence, scene
workers, message handling, player lifetime and animation lifetime. The two
texture uploads at `0x45E890` / `0x45E930` also gain complete boundary reviews:
147 / 149 bytes, RET4 exits and thirteen / eleven following INT3 bytes.
`source-owner-origin-review` in `origins.csv` refers to this reconciliation;
individual source, comparison and boundary evidence remains in the function
and boundary ledgers. Exact acceptance is unchanged.

A separate target-pinned read-only Ghidra and instruction review establishes
six substantial authored owners. Names below describe observed behavior;
source-family routes do not establish matching types or original TU boundaries.

| TH125 entry | Complete bytes | Observed role | TH095 reference and practical reuse |
| --- | ---: | --- | --- |
| `0x413110` | 17800 | High enemy-script opcode dispatcher | `src/ecl/EclRun*.inl` gives operand and gameplay vocabulary. TH125 dispatches opcodes 256 through 612 in this owner; TH095's complete interpreter is a different partition. |
| `0x454430` | 13288 | Animation instruction execution and VM update | `src/AnmManager.cpp::ExecuteScript` explains script time, interrupt fallback, motion and color updates. TH125 uses separately typed tween records and a different opcode set; reuse the algorithm selectively. |
| `0x430AD0` | 8051 | Photo capture/texture update | TH095 `PhotoStage.cpp::PhotoStageStateView::Update` provides capture-frame, texture publication and display phases. TH125's rotated capture adds masking and geometry paths; its storage owner is distinct from the player camera. |
| `0x433C20` | 6340 | Photo bonus presentation | Repeated flag tests create bonus ANMs and formatted score text. TH095 scoring flags help interpret concepts, but this is presentation rather than the captured-bullet scoring function. |
| `0x441CE0` | 5544 | Scene-selection tick | `SceneSelectUpdate.cpp`, `SceneSelectAssets*` and `ScenePreview.cpp` explain the worker/preview lifecycle. Existing TH125 source and exact worker already provide real local types and dependencies. |
| `0x4437B0` | 5096 | Scene-selection display refresh | Selection changes update animation IDs, score/unlock display and queues. Reuse the TH095 state-flow vocabulary after mapping the TH125 controller's fields. |

The ECL code ends with its sole RET at `0x4172A4`. Three alignment bytes
precede a 152-entry table at `0x4172A8`; the guarded 357-byte opcode index map
at `0x417508` ranges from 0 to 151. Three more alignment bytes precede two
five-entry tables at `0x417670` and `0x417684`. All 162 pointer destinations
are instruction starts inside the 16789-byte code extent. The complete owner
ends at `0x417697`, followed by eight INT3 bytes. Its separate EH action at
`0x495EC0` frees the saved allocation; the GS/EH handler at `0x495ECE` checks
two cookies and uses one-state FuncInfo `0x4AA7D8`. These separate ranges are
recorded as dependencies, without contiguous-owner or exact credit.

The ANM interpreter has 12832 code bytes and a 114-entry table at `0x457650`;
all destinations are internal instruction starts. Its full extent ends at
`0x457817`, followed by eight INT3 bytes. Together these two corrections add
1467 bytes to the provisional inventory. The other four large owners have
no indexed jumps or local tables; all direct destinations are local. Their
returns and following INT3 delimiters were inspected independently of Ghidra's
provisional sizes.

Private evidence: `.analysis/th095-reuse-review.c` and its attested Ghidra
log, `.analysis/review-*.asm`, and `.analysis/reuse-review.py`. TH095 was read
only; no reference build, prefix or analyzer state was touched. The next
implementation should start with a complete capture/scene owner whose TH095
counterpart is confirmed, rather than importing an interpreter wholesale.

### Bullet, camera and result-owner review

The second batch reviews six more substantial owners. Every indexed branch
has a preceding bounded selector. Complete decoding, all direct branch
instruction boundaries, all table destinations, alignment and following INT3
runs were checked against the pinned target. None has local EH actions; the
two result dispatchers retain their real GS checks.

| TH125 entry | Code bytes | Complete bytes | Local data | Source-family route |
| --- | ---: | ---: | --- | --- |
| `0x407900` | 3585 | 3636 | 7/5-entry tables | Per-bullet update; TH095 `BulletManager.cpp` combines related work in its manager loop and separate transform helpers. |
| `0x409200` | 3142 | 3284 | 5-entry table, 64-byte index map, 7/7-entry tables | TH095 `PhotoBulletView::AdvanceTransformProgram`, `0x4062B0`, is the strongest next implementation donor. |
| `0x42D8B0` | 3663 | 3716 | 9/4-entry tables | Result states 13 through 21, including replay filenames, menu choices and photo-bonus display. Consult TH095 `ResultScreen.cpp` after mapping the state IDs. |
| `0x42EB20` | 3688 | 3748 | 7/4/4-entry tables | Result states 22 through 28. This is a separate callable owner, not another range of `0x42D8B0`. |
| `0x437260` | 3635 | 3656 | 5-entry table | Player camera state update; TH095 `UpdatePhotoCamera` provides charge/input/capture vocabulary with different player fields. |
| `0x446B20` | 3259 | 3276 | 4-entry table | Scene-selection submenu navigation and animation changes; route through TH095 front-end selection code. |

The corrected extents add 344 local-data/alignment bytes. The apparent gap
after the result-state tables also contains three real, previously omitted
entries. `0x42E740` is a 130-byte transition finalizer: it sets result state
28, resets the timer, interrupts two VMs, restores animation speed and samples
the clock outside replay mode. `0x42F9D0` and `0x42F9F0` are independent
27-byte predicates for the two state ranges, reading result root `0x4B68C0`.
The known five-byte state forwarder at `0x458840` was missing from the function
and origin inventory despite having a reviewed boundary; it is now present,
with source origin still unknown. None receives source or exact credit.

For `AdvanceBulletTransformProgram`, the target uses index `+0x524`, record
array `+0x52C`, kind at record `+0x10` and an allow-while-active word at `+0x14`.
The signed index check is `<18`; records have 24-byte stride. An inactive kind
ends processing, as does an already-active kind. A zero allow word blocks
when active flags at `+0x508`, except bit `0x400`, are set. Kind `0x80000000`
advances the cursor. TH095 confirms the remaining source vocabulary: vector
and polar acceleration, three direction-change modes, bounce/wrap, waiting,
sprite changes, sound, child patterns and cursor jumps. Its transform flags
and state/timer offsets are reference facts, not TH125 declarations.

TH125 additionally has different angle sentinel handling, sprite metadata
with `0x114` stride, extra movement/tween commands and two independent sprite
reset dispatches. The three full target tables contain 19 pointers; the
64-byte map ranges from 0 to 4. Preserve the full 3284-byte owner and all of
these fields when comparing the new candidate. Do not transplant TH095's
VC7.1 emission locals, profiles, VM size or timer layout.

Private evidence: `.analysis/gameplay-reuse-review.c`, its attested Ghidra
log, `.analysis/gameplay-review.py` and the address-named disassemblies. The
reviewed-origin total is 202 of 2053 provisional inventory rows (9.84%). This
expands the review base; the authored-code denominator remains open.

### Complete bullet-transform source and native behavior

`src/BulletTransform.cpp` now implements the full `0x409200` owner. TH095's
`PhotoBulletView::AdvanceTransformProgram` supplies the scheduling vocabulary;
TH125 supplies every field, kind mask, sentinel band and added operation.
The bullet starts with flags and cull delay, followed by its VM at **+8**.
The VM tail callback at bullet `+0x4BC` and its owner at `+0x4C0` are inside
that VM. Reusing TH095's VM embedding would silently address the wrong fields.

Direction operands at or below -990 preserve the current angle, operands
below +990 pass through, and operands at or above +990 aim at the player.
An unordered operand passes through in the ordinary angle selector. The
immediate velocity operation instead preserves the current angle for an
unordered value, and applies an aimed offset of `value - 999` in its upper
band. Direction-change speed falls back at -999. These are separate rules.
Other TH125 additions include direct velocity changes, position and scalar
tweens, VM mode-bit changes, two sprite-reset paths and new timer operations.
The child descriptor has 0x214 bytes, signed packed color, two counts and the
copied eighteen-record program; a packed high bit requests parent despawn.

The current cold primary-TU PE/MAP/PDB owner is **3364 bytes against 3284**,
with **3058 differing positions**. All 81 candidate fields resolve: 58 external
and 23 owner-relative. The independent native instruction/table scan finds
88 fields, including the same 23 local fields. Actual owner offsets and
external multiplicity differences are retained in the comparison. Both full
sprite dispatches, the five-entry program table and 64-byte map are present;
no local field is masked to obtain agreement. Exact totals are unchanged.
The scalar timer helper is a real out-of-line source dependency, not an
extra accepted owner.

Typed descriptor words matter to VC9's ordinary compilation: the first
partial view used character arrays for unknown descriptor words, introducing
GS checks absent from the target. Replacing those words with integer fields
removes the extra checks under the same default /GS profile. Explicitly
inlining the small angle selector and the two observed sprite dispatches
keeps their code inside the complete owner. This does not establish original
source partitioning. The diagnostic caller currently selects an EBX self
parameter; native enters through ECX and retains self in EBP. Real callers
and dependency bodies must recover that context without register constraints.

The ordinary-COFF source passes **39984 native cases** against the entire
original interpreter. Comparisons cover every bullet byte and both guards,
plus the complete affected sound queue, with thirty operation/default inputs,
four index positions, four active masks, both scheduling controls, initialized
and uninitialized timers, seven finite/sentinel samples and three x87
precisions. The invalid final-record child packet is excluded. The fixture
uses original helpers through their observed private ABIs, original read-only
SEC_IMAGE code and fixture-owned absolute data. Its three switch tables and
the CRT atan2 classification table contain adapted pointers to that read-only
image. No original instructions or game files are modified.

This fixture isolates interpreter behavior: child counts are zero, despawn
uses an inactive-state early return, and animation setup takes its null-script
branch. It does not prove nonempty spawning, live script callbacks, dependency
source fidelity, unmasked FP behavior or whole-game behavior. FP exception
flags are not part of this pass criterion.

Private reproduction and evidence are under `.analysis/bullet-transform/`:
`build.py`, `unit.json`, `compare.py`, `comparison.json`, `runtime.cpp`,
`run-runtime.py` and `runtime-proof.json`. The cold linked receipt is in
`build/match-linked/BulletTransform/linked.receipt.json`. Only these new source
files and their diagnostic caller changed; no accepted selector consumes
them, so unrelated exact units were not replayed.

### Exact pending-sound queue and source dependency integration

`BulletSoundPlayerView::Play` at `0x452AE0` is cold exact across all 123 bytes
and its single metadata field. The `queue-bullet-sound` primary-TU recipe and
eight Oracle controls establish complete acceptance. The positioned variant
at `0x452B60` remains a full 164 / 167-byte candidate, with all thirteen
fields resolved and 141 differing positions. Both bodies share the natural
queue algorithm in `src/BulletSoundQueue.cpp`.

The partial sound view contains twelve pending IDs, twelve signed counts,
and twelve 128-element pan queues. Priority metadata has 20-byte stride and
a signed short at +0xA. The loader at `0x451E70` iterates 69 metadata records;
release at `0x452250` walks the 69 voice entries from `0x4D5258` through
`0x4D58D0` with 24-byte stride. Voice priority is +4 in each record. These
facts establish the 0x2000-byte queue/voice view, not the full sound object.

A negative ID selects a free channel before searching later duplicates.
An existing channel appends only while its signed count is below 128. A new
channel writes its first pan value and increments the old count rather than
resetting it. Priority sign extension is part of the exact result: keeping
the promoted priority as an `int` reproduces the initial MOVSX and its lifetime.
The positioned pan conversion is `int(x * 1000.0 / 192.0)`. A pointer-loop
trial does not recover its complete owner; retain the integer-loop source
and visible differences instead of inventing signed pointer comparisons.

Direct native comparison passes **103488 cases** across separate and global
receivers, first/last holes and duplicates, full queues, counts -1/0/1/126/127/
128/129, signed priority extremes, twenty finite/exceptional float payloads,
three x87 precisions, four rounding modes and both CRT SSE2 conversion paths.
Every queue/voice byte and local guard is compared. The original CRT flag at
`0x4D9774` must agree with the fixture CRT's `__sse2_available`: comparing an
initialized source CRT against a zeroed native mirror produces out-of-range
pan differences. The test sets both flags to zero or one explicitly. FP
exception flags and unmasked traps are outside this result.

The integrated **39984-case** transform comparison now executes the source
sound queues, retaining original bridges for the other dependencies. Its
bounded child/despawn/script domains remain as documented above. Fresh cold
comparison of the transform with these real bodies is **3284 / 3356 bytes**,
**3092 differing positions**, and all **80 candidate fields** bound, including
23 owner-relative fields; native has 88. This supersedes the earlier context's
3364-byte candidate. The changed reference multiplicities remain visible.
Generic receiver specialization and the actual per-bullet caller are still
open context questions; exact sound bytes alone do not establish the original
TU partition or repair the transform owner's register allocation.

Evidence is under `.analysis/bullet-sound/` (`replay.log`, `oracle.log`,
`comparison.json`) and `.analysis/bullet-transform/` (`runtime-proof.json`,
`comparison.json`, refreshed cold receipt under its build directory). The
native proof checks the current source hashes. Only `queue-bullet-sound` was
replayed for acceptance; no older accepted selector consumes these new files.
Current totals are 105 exact owners, 26134 compared bytes and 899 fields.

### Complete per-bullet update and real transform caller

`src/BulletUpdate.cpp` reconstructs the full `0x407900` owner, using TH095's
per-bullet work in `PhotoBulletManagerView::Update` as a semantic reference.
TH125 has its own state dispatch, capture restoration, transform-progress
loop, scaled collisions and death effects. The view now identifies sprite
+0x404, animation activation +0x40C, collision delay +0x500, state +0x512,
scale +0x9FC, despawn timer +0xA00 and lifetime timer +0xA14.

Lifetime advances before the removal flag is tested. A ready state-2 spawn
moves at half speed and can then enter state 1 and move again during the same
tick. The transform loop sums completion results and repeats on nonzero;
its cull-delay decrement and the later common decrement are distinct.
Freezing normal gameplay skips the usual movement/wrapping/counters, while
state 5 has a separate capture reward, restoration and half-movement path.
Death effects allocate and register real VMs, retain document creation count,
convert world coordinates and optionally install a thirty-frame vector tween.

Native comparison found two important capture branches: width **<=16** uses
one reward, and unordered width continues through the 32/64 comparisons into
integer conversion. A NaN width in the tested SSE2 CRT state yields no scatter.
Using equality for the first threshold or reversing the later comparisons
changes RNG consumption even when the bullet's final bytes agree.

| Complete owner/context | Target/candidate bytes | Bound fields | Differing positions |
| --- | ---: | ---: | ---: |
| Update primary TU | 3636 / 3464 | 154, including 14 local | 3421 |
| Transform support in that real caller context | 3284 / 3364 | 83, including 23 local | 3085 |
| Transform standalone primary context | 3284 / 3356 | 80, including 23 local | 3092 |

The update's 3585 instruction bytes, three alignment bytes and 7/5-entry tables
are all compared; native has 159 fields. Source retains two fewer rectangle
call sites and different metadata addressing/lifetimes. The real caller still
does not recover the native ECX entry/EBP self allocation. These complete
mismatches receive no exact credit and do not establish original TU partitioning.

The **37278-case** native proof compares full bullet/guard bytes, five writable
animation-manager pages in otherwise inaccessible storage, the document,
RNG, sound, returned status and critical-depth counters. It spans seven sampled state values,
five despawn ages, normal/frozen operation, sixteen transform-mask inputs,
seven control masks, three game speeds/precisions and both effect settings.
Capture restoration covers all seven sprite dispatch modes plus small, large,
NaN, signed-zero and infinite widths. Both source owners and source sound
queues run; remaining helpers execute original read-only native code through
fixture ABI bridges. Animation scripts are disabled/null, the player is
protected from actual death, and the reward pool is full. Reward positions,
live callbacks, unmasked FP and whole-game behavior remain open. The affected
**39984-case** transform proof was refreshed without repeating unrelated queue
checks. No accepted selector consumes the changed files.

Fixture details matter at the resource boundary: document-header storage ends
at +0x130, while creation count is at +0x130, so its backing allocation must
cover at least 0x134 bytes. RNG uses critical section ten in addition to the
allocation section nine. A VC9 inline-assembly bridge returning an `AnimationVmId`
should capture the native RVO result in a plain word first; the compiler can
alias a class local with its hidden return pointer, changing what LEA addresses.
These are fixture corrections, not reconstructed game workarounds.

Current private evidence is in `.analysis/bullet-update/`: `build.py`, `unit.json`,
`compare.py`, `comparison.json`, `transform-in-caller-comparison.json`,
`runtime.cpp`, `run-runtime.py`, `runtime-proof.json`, `recheck-transform.py`
and `transform-layout-proof.json`. Both cold contexts and proof source hashes
are current. Exact totals remain 105 owners / 26134 bytes / 899 fields.


## Bullet motion owners and exact polar acceleration

`src/BulletMotion.cpp` reconstructs seven complete native owners, using the
TH095 motion algorithms only as a semantic reference. Each TH125 boundary was
checked through both returns, every local branch and the following INT3 gap;
none has a table, shared tail or owner-local EH actions. These are 1755 target
bytes and seven newly classified authored origins.

| Owner | Address | Target/candidate bytes | Bound fields | Differences |
| --- | --- | ---: | ---: | ---: |
| Deceleration | `0x409F70` | 113 / 116 | 4 | 106 |
| Vector acceleration | `0x409FF0` | 270 / 274 | 6 | 259 |
| Speed change | `0x40A100` | 273 / 277 | 6 | 261 |
| Polar acceleration | `0x40A220` | 155 / 155 | 5 | **0** |
| Relative direction | `0x40A2C0` | 308 / 295 | 5 | 250 |
| Absolute direction | `0x40A400` | 302 / 289 | 5 | 245 |
| Aimed direction | `0x40A530` | 334 / 321 | 7 | 307 |

`step-bullet-polar-acceleration` passes canonical selective cold replay and
eight positive/negative linked Oracle checks. All five fields resolve in the
complete primary PDB contribution. The recipe keeps the real UpdateBullet
caller and all motion owners; it does not establish the original TU partition.
Totals are now 106 exact owners, 26289 bytes and 904 fields. Reviewed origin
and boundary coverage is 211 / 2053 provisional candidates (10.28%).

Completion is part of update scheduling: deceleration finishes only after
current frame 16; vector/polar/speed-change finish at their duration. All
return 1 without advancing the timer when complete. The deceleration magnitude
uses fractional time and rounded float intermediate storage. Vector integration
rounds the scaled three-component vector before addition, tests against the
double promotion of `0.0001f`, then conditionally calls the CRT `_CIatan2`.
The source vector owners duplicate the final timer-call site in this context;
the target shares it. This field-count difference is retained.

Directions decelerate from fractional time until the integer interval is met.
On a turn they optionally queue sound, increment completion, change angle,
publish the configured speed and reset the timer. The final turn publishes
velocity and clears its active bit before returning 1 without advancing that
reset timer. Relative angle addition, absolute angle assignment and aimed
angle normalization are distinct operations. LTCG contracts the source sound
call to the singleton owner in this context, omitting the native explicit
sound-object address; the comparisons retain that difference.

The **17640-case** direct native proof compares return values, full bullet
storage/guards and every sound-queue byte across three x87 precision modes and
four rounding modes. It samples finite values, threshold neighbors, signed
zero, subnormal, extreme, infinite and NaN payloads, timer flags, completion
boundaries, repeats and sound queue saturation. The **37278-case** integrated
update proof also passes with the seven source helpers replacing their original
bridges. Original vector/angle/aim/timer dependencies still execute through
fixture ABI bridges; FP exceptions are masked. Existing script/player/reward
fixture limits still apply, and full runtime closure remains open.

The same linked context contains a complete update support candidate of
3636 / 3436 bytes, all 154 source fields bound (14 local), with 3432 differences;
no exact credit. Earlier standalone update evidence remains separate and valid.
Private reproduction: `.analysis/bullet-acceleration/{build.py,unit.json,
compare.py,comparison.json,compare-update.py,update-comparison.json,runtime.cpp,
run-runtime.py,runtime-proof.json,replay.log}`. This pass replayed only the new
polar selector; other exact recipes do not consume these new files.


## Complete single and pattern bullet spawning

The target-pinned TH095 comparison confirms the next reusable owner family.
`src/BulletSpawn.cpp` implements single spawning at `0x4089B0` and its actual
pattern caller at `0x409EE0`. The pool has 2000 usable bullets, one state-6
sentinel and a 0xA34 stride; the previous partial bullet view omitted four tail
bytes. Cursor +0x10, exclusion distance squared +0x60, pool +0x64 and document
+0x4FC0D8 are now named in the manager view.

The single owner has 2059 instruction bytes through five RET20 exits, one NOP,
a nine-entry aim table and a seven-entry sprite table. Every bounded selector,
local branch/table destination and the four following INT3 bytes was reviewed;
its full extent is **2124 bytes**, adding 65 previously omitted bytes. The
pattern caller is a separate complete 136-byte owner with eight following INT3
bytes. Removal `0x407260` also gains an authored-origin and complete 162-byte
boundary review, with both timer resets and fourteen following INT3 bytes;
it still has no independently authored source or exact credit.

TH125 interpolates speed using **count2 - 1**, rather than TH095's count2.
Offset-circle modes include the row angle step. The descriptor stores angle
and angle step at +0x10/+0x14, speed endpoints at +0x18/+0x1C, spawn radius
+0x20, spawn sound +0x204 and transform sound +0x208. The earlier header had
angle/speed names reversed; header order and child-transform assignments were
corrected together, preserving the observed child descriptor bytes. The first
child record supplies speeds; the following record supplies angles.

A single spawn can return 1 for pool exhaustion or -1 for exclusion near the
player. Exclusion occurs after speed, angle and position are published, before
state/timer/VM activation. The pattern caller stops only on 1, so -1 continues
with the same slot and still consumes subsequent random samples. Sound runs
after the loops, including empty or exhausted patterns. Spawn transform kind 2
uses the low signed word of its argument plus seven for animation interrupt,
backs position by four velocities and advances the transform cursor before
running the actual transform program and animation interpreter.

| Complete primary owner | Target/candidate bytes | Bound fields | Differences |
| --- | ---: | ---: | ---: |
| Single spawn | 2124 / 2068 | 55, including 18 local | 1824 |
| Pattern spawn | 136 / 146 | 4 | 140 |

All fields resolve and both source tables remain in the comparison. Native
single spawning has 57 fields, including 18 local. Source RNG calls contract
the global argument; source uint conversion promotes the actual double 2^32
at native `0x4A2800`, while the target reads the equal-valued float at
`0x4A28B8`. Those address, operand-width and multiplicity differences remain
visible. Neither owner enters the match ledger. The same cold graph contains
update support 3636 / 3436 bytes (154 fields; 3432 differences) and transform
support 3284 / 3364 (83 fields; 3085 differences).

**2100 native cases** compare full 0x4FD000-byte manager storage, the document,
RNG, sound queue, immutable pattern and returns across all nine aim modes and
the default, three x87 precisions, negative/empty/multiple counts, early/late
slots, wrap/full pools, exclusion, signed-zero/finite/NaN spawn radius, all
sprite modes and bounded spawn/ordinary transforms. Existing exact source
`NextRandom32` runs with both lock settings. Native angle, VM, timer and
animation dependencies still run through fixture bridges; scripts are null
and callbacks disabled. This is bounded owner evidence, not product closure.
The same fixture also passes 17640 motion and 37278 update cases. The separate
39984-case transform proof is refreshed after the shared-view changes.

Private reproduction is `.analysis/bullet-spawn/`: pinned Ghidra output/log,
address-named disassembly, `review.py`, `boundaries.json`, `build.py`, `unit.json`,
`compare.py`, `comparison.json`, `compare-update.py`, `compare-transform.py`,
`runtime.cpp`, `run-runtime.py`, `runtime-proof.json` and `polar-replay.log`.
Older standalone candidate receipts are historical after the header update;
the new graph and canonical polar receipt are fresh. Only the affected polar
selector was cold-replayed, still exact at 155 bytes/five fields with eight
Oracle controls. Totals remain 106 exact owners / 26289 bytes / 904 fields;
origin/boundary coverage becomes 214 / 2053 candidates (10.42%).


## Remaining bullet motion and edge reflection

`src/BulletMotionExtra.cpp` reconstructs ten complete owners totaling **2643
bytes**. All instructions, direct branches, RET exits, following INT3 gaps,
literals and calls were reviewed against the pinned target. None owns local
switch data, a shared tail or EH actions. The gap at `0x40AA80` contains an
unclaimed three-byte zero-return sequence, separated from wrap-Y by four INT3
bytes and from position tween by thirteen. No absolute/near-call/jump reference
was found; it receives no source, inventory or exact credit.

| Owner | Address | Target/candidate bytes | Bound fields | Differences |
| --- | --- | ---: | ---: | ---: |
| Left reflection | `0x40A680` | 103 / 103 | 4 | 0, diagnostic only |
| Right reflection | `0x40A6F0` | 103 / 103 | 4 | 0, diagnostic only |
| Top reflection | `0x40A760` | 61 / 61 | 0 | **0, accepted** |
| Bottom reflection | `0x40A7A0` | 81 / 81 | 1 | **0, accepted** |
| Bounce | `0x40A800` | 263 / 247 | 8 | 228 |
| Horizontal wrap | `0x40A910` | 166 / 179 | 8 | 165 |
| Vertical wrap | `0x40A9C0` | 188 / 196 | 6 | 139 |
| Position tween | `0x40AA90` | 409 / 411 | 5 | 183 |
| Extra displacement | `0x40AC30` | 207 / 207 | 2 | **0, accepted** |
| Directional offscreen wait | `0x40AD00` | 1062 / 1063 | 28 | 1034 |

Top/bottom reflection and extra displacement pass complete canonical cold
replay and 4/8/8 positive/negative linked checks. The affected polar selector
also remains exact after selective replay and eight controls. Left/right's
anonymous promoted-float pi payloads match actual native data, but have no
unique MAP public for the current canonical symbol contract. They remain
outside the match ledger; no arbitrary nearby-symbol alias is substituted.

TH095 supplies bounce/wrap vocabulary, while TH125 splits four reflection
helpers and supports an edge-mask bit that counts contact without changing
position/angle. Corner contact increments the bounce count once. The +0x7C0
field is speed, now named `bounceSpeed`; values greater than -990 replace the
current speed even when no enabled edge reflects. Wrapping first checks the
whole sprite outside the field, then shifts by field size plus sprite extent.
Only a real crossing subtracts from its timer and queues sound; a qualifying
outside check can still expire an already nonpositive timer without crossing.

Position tween publishes velocity from the actual three-component tween
result minus the previous position, conditionally updates angle and zeros Z.
Completion restores the saved speed and exact target position without ticking
the movement timer. Extra displacement has unusual but verified native
behavior: an active step moves by the scaled vector and resets its own timer
to zero; completion clears **0xA**, retaining its own 0x8000000 flag. Preserve
this behavior rather than substituting the analogous acceleration algorithm.

The 1062-byte wait subtracts time first. With its option enabled and the sprite
fully outside, it normalizes vectors to all four expanded field corners and
compares their signed cross products and forward dot products against the
flight direction. If either side has no eligible forward corner, it expires
early. Preserve the first-corner/nonnegative and later strict-positive tests.
D3DX normalization remains an external dependency; no approximation replaces it.

**37500 native cases** compare returned status, full bullet storage/guards and
sound across three x87 precisions, sampled edge/corner positions, finite,
signed-zero, subnormal, extreme, infinite and NaN values, reflection masks,
initial timer states and tween modes. Original tween/math helpers execute;
source and target share the installed Wine D3DX normalization. Its DLL hash is
recorded, without claiming Windows D3DX fidelity. The same fixture passes
17640 prior motion, 37278 integrated update and 2100 full-manager spawn cases.
Scripts/callbacks, player/reward domains and unmasked FP remain open.

The wider tween coverage exposed two fixture omissions: the original easing
jump table, and the CRT errno path's TLS/import initialization. The fixture
now uses dedicated TLS slots/thread storage and real Get/SetLastError plus
TLS imports. All adaptations affect fixture-owned data; original target
instructions remain mapped read-only. Nonfinite tween cases are retained.

Current evidence is `.analysis/bullet-motion-extra/`: `target.c`/Ghidra log,
address-named disassemblies, `boundaries.json`, `build.py`, `unit.json`,
`compare.py`, `comparison.json`, `compare-update.py`, `compare-transform.py`,
`runtime.cpp`, `run-runtime.py`, `runtime-proof.json` and `replay.log`. Current
update/transform support candidates are 3636 / 3444 bytes (154 fields; 3426
differences) and 3284 / 3364 (83 fields; 3085 differences). Older standalone
receipts/direct transform hashes are historical after the name-only shared
header change. Totals are **109 exact owners / 26638 bytes / 907 fields**;
origin/boundary review is **224 / 2053 (10.91%)**.


## Cancellation, capture selection and callback boundaries

`src/BulletCancel.cpp` reconstructs seven complete target owners, **3307
bytes**, using TH095's capture/despawn algorithms as reference. TH125 adds
rotated rectangle/circle checks, distinct delay filters, real effect VM
allocation/registration and a different proximity score. Every branch, RET
exit, literal/call field and following gap was reviewed; none owns a local
table or EH actions. All candidate address fields resolve.

| Owner | Address | Target/candidate bytes | Fields | Differences |
| --- | --- | ---: | ---: | ---: |
| Begin despawn | `0x40B130` | 522 / 495 | 21 | 474 |
| Begin capture restore | `0x40B340` | 118 / 118 | 1 | **0, accepted** |
| Select captured list | `0x40B3C0` | 334 / 334 | 6 | 6 |
| Radial cancel | `0x40B510` | 638 / 608 | 21 | 443 |
| Radial cancel, delay filter | `0x40B790` | 651 / 621 | 21 | 445 |
| Rotated rectangle cancel | `0x40BA20` | 757 / 727 | 24 | 448 |
| Proximity points | `0x40C010` | 287 / 299 | 7 | 174 |

The restore entry accepts states 1/2, publishes state 5 and resets the despawn
timer; canonical cold replay and eight Oracle controls pass. Despawn instead
publishes state 3 before interrupt callback 1, then optionally creates an effect
and installs a thirty-frame velocity-based tween. The authored existing
`AnimationManagerView::FindVm` now supplies source despawn's actual lookup.
LTCG still contracts its manager argument: the target's explicit animation
manager field is missing in this caller candidate, so no exact credit.

Radial cancellation uses unscaled half-radius plus the caller radius. Its
native predicate is **not greater**, so unordered distance/radius also selects
a bullet; replacing it with `<=` changes NaN behavior. Rectangle cancellation
uses scale times radius, first against the requested rotated rectangle, then
against the playfield. The filtered radial and rectangle entries exclude
nonzero cull delay. Selection instead excludes flag 0x20, preserves pool order
in the +0xA30 list and clears VM flags2 bits 0xC0. It has six instruction-
scheduling differences confined to initial capture-size publication and pool
pointer setup; further register/local-order grinding remains parked.

Cancellation callbacks run before effect creation and the half-step movement;
state 4 and the reset timer follow movement. Radial/rectangular addition order
is retained. Callback tests mutate Z and Y velocity and record the state seen
at callback time. Proximity scoring excludes states 0/3, uses strict radius
comparison, weights sprite width 1/1/2/4 and applies 4/3/2 multipliers at the
inner 2/4/8-radius bands. TH095's corner-based count is a different algorithm.

**3528 native cases** compare all 0x4FD000 manager bytes, document creation
count, five guarded animation-manager pages, sound, returns, callbacks and
critical-depth counters across three x87 precisions. Cases sample all states,
flags/delay filters, finite/nonfinite query fields, first/middle/last pool slots,
effect scripts, initialization flags and both locking settings. Original
allocation, registration, tween and collision helpers execute; source FindVm
runs for source despawn. Scripts remain disabled/null and effect allocations
are bounded to three selected bullets; this does not establish whole-game
closure. Existing 17640 motion, 37500 extra-motion, 37278 update and 2100 spawn
cases also pass in the new fixture. Original instructions stay read-only.

Capture position/size at manager +0x44/+0x50, active count +0x5C, bullet VM
flags2 +0x490 and captured-next +0xA30 are now named. The manager update
`0x408740` (283 bytes), bucket draw `0x408880` (194) and captured-clear
`0x40BD20` (687) gain origin/boundary review without authored source credit.
The update groups six draw buckets, counts retained bullets and advances the
despawn timer after per-bullet update; it remains a useful next actual caller.
Captured-clear still uses the stored axis-aligned capture rectangle, unlike
the rotated list selector.

Registration at `0x4074D5` proves tick callback entry **0x408950**, whose full
40 bytes include the old provisional 0x40896E ten-byte internal block. That
block has no absolute or near-call/jump references, only the callback's local
branches; the inventory row is corrected rather than counted twice. Draw
callback **0x408980**, registered at `0x40752A`, owns 44 bytes and all six
bucket calls under the scene-flag guard. The separate unreferenced six-bucket
code island at 0x408860 remains unclaimed. No callback receives exact credit.

Reproduction is `.analysis/bullet-cancel/`: pinned Ghidra log/output,
address-named disassemblies, `boundaries.json`, `build.py`, `unit.json`,
`compare.py`, `comparison.json`, `runtime.cpp`, `run-runtime.py`,
`runtime-proof.json`, `replay.log` and `lookup-replay.log`. The new restore plus
four affected accepted selectors pass selective cold replay and controls;
only the new producer was replayed again after connecting authored lookup.
Totals are **110 exact owners / 26756 bytes / 908 fields**. Corrected inventory
has 2054 candidates, with **236 / 2054 (11.49%)** origin/boundary reviewed.


## Captured clear and actual reward allocation

`src/BulletCapture.cpp` implements the complete **687-byte** captured-clear
owner at `0x40BD20` and its real **162-byte** retirement dependency at
`0x407260`. TH095's `ClearCapturedBullets` supplies the algorithm vocabulary;
TH125 uses fixed effect script **0x62**, its own palettes, 2000 slots and the
actual VC9 timer/VM layouts. The source clear candidate is **659 bytes** with
all **24** address fields bound and **533** differences. Native has 25 fields;
LTCG still contracts the animation-manager argument to source `FindVm`.
No clear-owner exactness credit is claimed.

Retirement clears state and resets both final timers while preserving upper
flag bits and an already initialized scale pointer. `remove-bullet` passes
complete selective cold replay at **162/162 bytes**, two resolved fields and
eight positive/negative linked Oracle controls. No earlier accepted producer
consumes the new files, so no unrelated cold replay was needed.

Clear computes the stored capture rectangle's half extents, tests the bullet's
unscaled two-component radius and excludes states 0/3, flag 0x20 and nonzero
cull delay. Its outside comparisons are strict; unordered operands do not
exclude a bullet. After retirement it creates/registers the effect, finds the
VM through authored lookup, chooses the target 16/8/4-color palette for widths
<=16/<=32/otherwise, clears captured-next and spawns the reward with the effect
color. NaN width selects the last palette. A null sprite preserves the VM's
initialized default color. Retirement does not dispatch the bullet callback.

**1344 native cases** compare all manager bytes, the document, five guarded
animation-manager pages, guarded 0x3E000-byte reward storage, RNG, sound and
critical-depth counters across three x87 precisions. Actual original reward
allocation runs with free, nearly full, full and wrapping pools, so reward
positions, colors, velocity state, counts and RNG consumption are observed.
Cases sample state/filter combinations, first/middle/last slots, touching
bounds, nonfinite bounds/radii and width thresholds, null sprites and colors
0..3. **28 direct retirement cases** compare full bullets/guards with all seven
sampled states and both timers' initialization flags. Existing 17640 motion,
37500 extra-motion, 3528 cancellation, 37278 update and 2100 spawn cases also
pass using source retirement. Scripts remain null; effect allocations are
bounded to three selected bullets. Other script/VM/reward runtime domains and
Windows/Wine dependency fidelity remain separate.

The reward dependency `0x41FA20` gains complete authored-origin/boundary review:
**464 bytes**, 110 instructions, seven internal branches and two RET4 exits.
All branch targets are local, with no table, shared tail or EH actions. The
separately called direction-vector helper at `0x41FBF0` follows immediately,
without INT3 padding. The owner reserves from a 200-item pool, samples RNG for
velocity, resets the item VM, initializes script 0x4F, publishes color and
increments count; every exit returns zero. It still has no independently
authored source or exact credit. Palette declarations name the actual target
data addresses; complete data placement remains open.

Private reproduction is `.analysis/bullet-capture/`: `clear.asm`, `remove.asm`,
`reward.asm`, `reward-boundary.json`, `build.py`, `unit.json`, `compare.py`,
`comparison.json`, `runtime.cpp`, `run-runtime.py`, `runtime-proof.json` and
`replay.log`. Original instructions stay read-only; only fixture-owned data,
imports and tables are adapted. Totals are **111 exact owners / 26918 bytes /
910 fields**, with **237 / 2054 candidates (11.54%)** origin/boundary reviewed.


## Bullet manager update, bucket drawing and render boundaries

`src/BulletManager.cpp` implements all four complete owners previously
reviewed in the cancellation graph. TH095 supplies the stable six-bucket
algorithm; TH125 retains its own 2000-slot pool, scene gates, timers, layout
and VC9 context. Source contains no register forcing or copied instructions.

| Owner | Target / source bytes | Bound fields | Full differences |
| --- | ---: | ---: | ---: |
| Update `0x408740` | 283 / 283 | 6 | 0 |
| Bucket draw `0x408880` | 194 / 193 | 7 | 158 |
| Tick callback `0x408950` | 40 / 40 | 2 | 0 |
| Draw callback `0x408980` | 44 / 44 | 2 | 2 |

All source address fields bind uniquely and target/source external field
multiplicities agree. `update-bullet-manager` and `tick-bullet-manager` pass
canonical cold replay and eight linked Oracle positive/negative checks each.
The two nonexact draw owners stay candidates; there is no local-order matrix.

Update clears the count and six head/tail arrays, skips state zero and calls
source `UpdateBullet` unless scene bit 0x400 is set. Only retained bullets join
their bucket, in pool order. It rereads `drawBucketIndex` after writing the old
tail's link, terminates next-draw and advances the despawn timer. The fast
scale interval is strict, using float-derived 0.99/1.01 limits; the other path
adds scale to fraction before conversion. These field reads and operand
orders are directly visible in TH125, including NaN-sensitive x87 ordering.
Tick returns early on scene bits 1/4; draw returns early on bit 4, otherwise
visiting six buckets. Draw adds world offsets 320/16, optionally publishes
angle-plus-pi/2 rotation and uniform scale, calls the actual renderer, then
reads next-draw. A renderer changing that link affects traversal.

Physical view names expose bullet next-draw +0x518, bucket +0x528 and manager
heads/tails +0x14/+0x2C without size/offset changes. The six affected earlier
exact selectors were cold-replayed and controlled: polar acceleration,
top/bottom reflection, extra displacement, capture restore and retirement.
Other recipes were not rebuilt. Current full support diagnostics are update
**3636 / 3448 bytes, 154 fields, 3339 differences** and transform
**3284 / 3376, 84 fields, 3050 differences**; neither receives exact credit.

The native fixture passes **2124 manager cases** across three x87 precisions,
including **864 draw cases and 9030 recorded original D3D calls**. It compares
full pools, six stable lists, timers, document/VM/RNG/sound state, event
arguments/payloads, generated quad storage and submission buffers. Cases
include all 2000 live slots with scene-update suppression, removal/capture,
scale thresholds/nonfinite values, callback gates, HRESULT failures and
next-link mutation. Real original renderer, unsnapped geometry, submission
and flush run in renderer mode two against a recording D3D interface. Six
sparse animation-manager pages are guarded. Earlier 17640 motion, 37500 extra
motion, 3528 cancellation, 1344 actual-reward clear, 28 retirement, 37278
update and 2100 spawn cases also pass with the final source. FP exceptions
are masked, scripts disabled/null, player protected and effect allocation
bounded; full renderer modes, backend fidelity and product closure remain open.

Renderer **0x45B920** is a complete **1392-byte** owner: 1279 code bytes,
one NOP, then 21 pointers at 0x45BE20 and seven at 0x45BE74. All 409
instructions, 19 RET exits, bounded selectors and local targets are reviewed;
the next entry follows directly at 0x45BE90. That quad dispatcher owns **104
bytes**: 87 code bytes, one NOP and four pointers at 0x45BEE8; 38 instructions,
three RET exits, then eight INT3 bytes before 0x45BF00. Neither owner has a
shared tail or EH actions. Both gain authored-origin/boundary review, adding
130 bytes previously omitted from the provisional inventory, with no source
or exact credit for either renderer.

Private evidence is `.analysis/bullet-manager/`: primary `build.py`, canonical
`replay-manager.log`, `controls.log`, full `comparison.json`, support comparison
scripts/reports, `review-render.py`, `render-boundaries.json`, renderer ASM and
`runtime.cpp`/`run-runtime.py`/`runtime-proof.json`. Only fixture-owned data,
imports and pointer tables are adapted; original instructions stay read-only.
Totals are **113 exact owners / 27241 bytes / 918 fields**, with
**239 / 2054 candidates (11.64%)** origin/boundary reviewed.


## Reward-pool allocation and live manager boundaries

`src/BulletReward.cpp` reconstructs the whole **464-byte** allocation owner at
`0x41FA20`. TH095's photo-item family supplies the broad pool/RNG/VM pattern;
TH125 has 200 items, cursor/count storage, polar velocity and script 0x4F.
The new partial views pin item stride **0x4F4**, position +0x4C0, velocity
+0x4CC, acceleration +0x4D8, timer +0x4DC and active +0x4F0; items start at
manager +0x14, cursor/count at +0x3DEB4/+0x3DEB8. The +0x4BC word is a
pickup-effect VM ID in the update/draw graph; allocation leaves it unchanged.

The allocator checks count >=200 and scans at most 200 busy items. It
increments cursor while scanning, resets cursor/item base on wrap, then
increments the item pointer. This skips slot zero at the wrap; preserve it.
A successful allocation does not advance the cursor. Count inconsistencies
can exhaust the scan without consuming RNG or publishing an item.

After active/position publication and clearing velocity Z, it converts two
unsigned RNG samples using float conversions and staged float rounding.
Magnitude is `(u / 2^32) * 3 + 1`; angle is `(v / 2^31 - 1) * float(pi)`.
The actual XY polar helper runs FSINCOS and leaves Z untouched. Timer reset
preserves initialized scale pointers/upper flags; the source then clears
acceleration, resets the VM, writes two text bytes to 16, initializes script
0x4F, publishes color and increments count. A null/busy script clears those
VM text bytes again. The function returns zero on every exit, so its former
provisional void declaration is corrected to int.

The complete cold primary source is **457 bytes / 406 differences**. All
source address fields are accounted for: **15 unique real-symbol fields**
and one anonymous promoted-pi literal checked against the target's eight
read-only bytes. That literal lacks a canonical MAP symbol; this is a
complete diagnostic comparison, not exact acceptance. Native has 18 fields;
two RNG-state arguments are contracted by LTCG in the source context. No
register/ABI forcing, byte patches, padding or owner truncation is used.

**2304 direct native cases** pass across three x87 precisions and four
rounding modes. Full 0x3E000 guarded reward storage, bullet-manager storage,
document, six guarded animation-manager pages, RNG and critical depths are
compared, including full/inconsistent/nearly full pools, cursor edges,
slot-zero wrap/scan exhaustion, nonfinite position bits, overlapping input
positions, preserved timer state, RNG seeds/counter wrap and critical-section
flags. Null, busy and nonempty future-timed scripts exercise the actual
original initializer and interpreter; this does not prove other ANM opcodes.
Original XY conversion/reset/init dependencies run; RNG is authored source.
The integrated 1344 captured-clear cases now run source reward allocation.
All previous motion/spawn/cancel/remove/manager/update suites, including 864
draw cases / 9030 D3D events, pass with the new dependency. The eight exact
selectors consuming the changed declaration were selectively cold-replayed
and controlled. Other accepted recipes were not rebuilt; older candidate
receipts that consume the header are historical.

Five complete adjacent owners gain authored-origin/boundary review:

| Entry | Bytes / instructions | Control-flow review |
| --- | ---: | --- |
| Reward update `0x41F3E0` | 1134 / 295 | 29 local branches, one RET4, two following INT3 bytes |
| Reward draw `0x41F850` | 380 / 119 | 23 local branches, one RET, four following INT3 bytes |
| Tick callback `0x41F9D0` | 46 / 18 | Two local branches, two RETs, two following INT3 bytes |
| Draw callback `0x41FA00` | 25 / 7 | One local branch, one RET and a tailcall to the full draw owner, seven following INT3 bytes |
| XY conversion `0x41FBF0` | 30 / 11 | FSINCOS, two products, one RET8, two following INT3 bytes |

None has local tables, shared tails or EH actions. The two callbacks were
missing from the provisional inventory; actual registration stores at
0x41F114/0x41F16C prove their entries and ordinary fastcall task contracts.
Both dereference the scene unconditionally. Tick suppresses scene bits
1/4/0x400, while draw suppresses bit 4. No source/exact credit is claimed for
these five owners. Unreferenced code after the XY helper remains provisional;
it is not added to the inventory merely because it decodes as functions.

The next substantial target is reward update: frames below four only tick;
frames 4..39 drift using `(40 - fraction)/40`, then homing uses the player's
three-dimensional position and target normalization. Collection retires the
item/decrements count, applies TH125 charge thresholds and manager scaling,
plays sound 0x26 unless scene bit 0x200 is set and creates script 0x50 at layer
23. Its VM ID is stored at item +0x4BC. Draw resolves that ID through active/
secondary lists, adjusts the pickup VM towards the player, and draws active
items from timer four. TH095's 20-frame drift/charge fields are not TH125
layout evidence. Full source and runtime equivalence for update/draw remain
open; later fixture work needs player storage through +0x3890.

Private evidence is `.analysis/bullet-reward/`: `build.py`, `unit.json`,
`comparison.json`, `source.asm`, `target.c`, `boundaries.json`, per-owner ASM,
registration disassembly, `runtime.cpp`, `run-runtime.py`, `runtime-proof.json`,
`replay.log` and `controls.log`. Decompiler text/analysis/builds remain private.
Current totals stay **113 exact owners / 27241 bytes / 918 fields**; review
reaches **244 / 2056 provisional candidates (11.87%)**, including the two newly
restored callbacks.


## Complete reward update and exact charge dependency

`src/BulletRewardUpdate.cpp` implements the complete **1134-byte** owner at
`0x41F3E0`, including drift, homing, collection, charging, sound, pickup effects
and timer advancement. Its full primary source is **1020 bytes**, with all
**40** address fields bound and **1022 differences**. Native has 43 fields:
source coalesces the duplicated indexed/fixed charge expressions. It gains
no exact credit. No registers/fictional arguments, code bytes, padding or
owner truncation are used.

Active items below timer four only tick. Timers 4..39 drift using staged float
products and **promoted float 0.025f**, not an exact double 1/40; weight is
`float(40.0 - fraction)`. Later items normalize the player-to-item vector,
scale by the saved acceleration, add to position and increase acceleration
by promoted **0.3f** only while below 8. Collection keeps the original strict
outside tests, so unordered bounds do not exclude the item. It clears active,
decrements count, optionally charges, queues sound **0x26** unless scene bit
0x200 is set, and creates script **0x50** at layer 23. Pickup stores the new
VM ID at item +0x4BC and skips that item's timer tick. Other live items run
their VM before ticking. Every complete update returns one.

For character zero, charging thresholds are **0.35f** with camera flag one
and **0.55f** without; other characters use **0.6f / 0.75f**. Only strictly
lower charge permits an addition. Indexed amount is
`float((photoIndex * double(0.0001f) + double(0.0008f)) * chargeScale)`;
fixed amount is `float(chargeScale * double(0.003f))`. New camera partial view
pins charge +0x37D0, photo index +0x3834, flags +0x3844 and bounds
+0x3880/+0x3884/+0x388C/+0x3890 without changing the lifecycle view.

The real charge dependency at `0x41EFF0` is independently authored in
`src/BulletRewardCharge.cpp`. It adds amount to current charge, stores the
rounded result and clamps only a strictly greater result to one; NaN remains
NaN. The entire **57-byte** primary owner is exact, with its sole global
field at offset two bound to g_PlayerSystem. Cold production completed before
the initial comparator required reviewed metadata; comparison resumed after
registration against the same receipt-verified artifacts. Full formal Oracle
comparison and eight positive/negative controls pass. Boundary review covers
all 16 instructions, one local branch, both RET4 exits and seven following
INT3 bytes. The adjacent getter at 0x41F030 remains separate/provisional.
No earlier accepted recipe consumes this turn's changed/new inputs, so only
`add-bullet-reward-charge` needed a cold producer.

**7200 direct update cases** pass across three x87 precisions and four rounding
modes, comparing complete guarded 0x3E000 reward and 0x4000 player storage,
document, all **65** committed animation-manager pages, RNG, sound and critical
depths. The real pool is expanded to support all **200 pickups in one call**;
full batches test actual allocation, VM initialization and registration.
Samples include drift/homing/frame boundaries, float scale thresholds, signed
zero/subnormal/NaN/infinite values, strict and unordered bounds, character/
photo-index/charge thresholds, manager charge scaling, sound saturation,
registry-ID wrap and both critical-section states. **972** direct charge
cases independently compare full player storage under the same FP modes.

Live nonempty VM scripts are established through the original initializer;
manually setting a script pointer alone left the fixture timer scale null.
Null, busy and future-timed scripts exercise the actual initializer/interpreter
without dispatching arbitrary ANM opcodes. Original D3DX normalization, pool,
VM initialization, registry and interpreter dependencies run against fixture
imports/data; source supplies charge and positioned sound. All previous suites
also pass, including 2304 reward allocations, 1344 captured clears and 2124
bullet-manager cases. Windows/Wine backend fidelity, other opcode/callback
domains and whole-product closure remain open. No original instructions or
game files are modified.

The reward view now names pickupEffectId +0x4BC, chargeScale +0x3DEBC and task
pointers +0x3DEC0/+0x3DEC4, with complete manager size **0x3DEC8**. Previous
allocation-only producer receipts are historical after this header change;
the new runtime proof refreshes allocation and the earlier owners. Private
reproduction is `.analysis/reward-update/`: `build.py`, `unit.json`, complete
`comparison.json`, `source.asm`, `runtime.cpp`, `run-runtime.py`,
`runtime-proof.json`, `charge-boundary.json`, `canonical-charge.json`,
`replay.log`, `controls.log` and `affected-units.json`.
Totals are **114 exact owners / 27298 bytes / 919 fields**; origin/boundary
review is **245 / 2056 provisional candidates (11.92%)**. The reviewed
380-byte reward-draw owner remains the next source frontier.


## Reward draw, registered callbacks and lifecycle EH review

`src/BulletRewardDraw.cpp` supplies all three complete owners:

| Owner | Target / source bytes | Bound fields | Full differences |
| --- | ---: | ---: | ---: |
| Draw `0x41F850` | 380 / 269 | 12 | 369 |
| Tick callback `0x41F9D0` | 46 / 40 | 2 | 46 |
| Draw callback `0x41FA00` | 25 / 25 | 2 | 0 |

Draw and tick remain nonexact. Draw's two extra call fields bind the real
source FindVm owner `0x460B50`; native contains two inline searches. The
registered draw callback passes canonical cold primary replay and eight
positive/negative linked Oracle checks. No earlier accepted recipe consumes
these new files; unrelated selectors were not rebuilt.

Drawing resolves each pickup-effect ID before checking item active or timer.
Missing/zero IDs are cleared; live IDs are resolved again, then receive
player-relative X/Y offsets at VM +0x414/+0x418, using rounded screen-space
player coordinates minus effect position. Active items from timer four publish
origin = position + (320,16,0), retaining the separate 128/192 additions.
The animation-manager pointer is cached across lookup work and refreshed after
each actual renderer call. Tick suppresses scene bits 1/4/0x400; draw suppresses
bit 4. Both callbacks unconditionally dereference the existing scene, matching
target behavior. No null-scene fallback or invented ABI is added.

**5760 native draw/callback cases** pass under three x87 precisions/four
rounding modes, with **59016 recorded original D3D calls** and **1872 cases**
that switch animation manager and player state from a renderer texture call.
Full guarded reward/player storage, both 65-page animation managers, generated
quad/submission storage, global manager identity and every event/payload byte
are compared. Cases cover all 200 items in a batch, active/secondary/head/mid/
tail/missing/high-bit IDs, inactive/pre-four effects, nonfinite inputs, HRESULT
failures and callback gates. A packed payload arena preserves the whole D3D
trace while bounding fixture memory; it supports full 200-quad flushes.
**1152** direct tick callback cases compare real updates, charging, allocation,
registry, sound and critical depths. All previous suites also pass. Actual
original renderer/geometry/submit/flush mode two runs; other renderer modes,
arbitrary ANM opcodes, Windows/Wine fidelity and whole product remain open.

Lifecycle review adds four complete live owners, with target call references
confirmed independently in Ghidra:

| Entry | Bytes / instructions | Boundary / exception evidence |
| --- | ---: | --- |
| Initialize `0x41F0D0` | 209 / 69 | Four branches, one RET4, 15 following INT3 bytes; no EH |
| Destroy storage `0x41F1B0` | 276 / 67 | Six branches, one RET4, 12 following INT3 bytes; one unwind state |
| Create `0x41F2D0` | 198 / 61 | Four branches, two RETs, ten following INT3 bytes; one unwind state |
| Global delete `0x41F3C0` | 28 / 11 | One branch, one RET, four following INT3 bytes; no EH |

Initialization allocates/registers tasks at priorities **0x18/0x1B**, publishes
both task pointers, count zero and charge scale one. Destruction removes both
tasks under critical section zero when required, clears g_BulletRewardManager,
then destroys 200 items. Creation allocates **0x3DEC8**, constructs 200 elements,
clears full storage, sets flag two/publishes the global and initializes tasks;
its explicit initializer-failure path destroys/frees a nonnull manager. Global
delete checks that global and calls destruction/free. Allocation-null behavior
is not silently strengthened by these boundary findings.

Destruction's handler **0x495B1C** uses FuncInfo **0x4AA50C**, unwind map
**0x4AA504**, and a 28-byte action **0x495B00** which destroys 200 elements of
stride 0x4F4 through item destructor 0x41F0A0. Creation's handler **0x495E3B**
uses FuncInfo **0x4AA754**, map **0x4AA74C**, and an 11-byte action **0x495E30**
which frees the saved allocation. Both 27-byte cookie-checking handlers tail
into the VC9 frame handler; both FuncInfo records have one state mapping to
-1, no try blocks or IP map, and flags one. Item constructor 0x41F080 calls
exact VM constructor 0x403240 then clears timer flag one; destructor 0x41F0A0
frees ownedBuffer +0x480 and clears it. These are dependency observations,
not extra source/exact credits. Unreferenced 0x41F3A0 stays provisional.

Private evidence is `.analysis/reward-draw/`: `unit.json`, `build.py`, complete
`comparison.json`, `runtime.cpp`/`run-runtime.py`/`runtime-proof.json`,
`replay.log`, `controls.log`, `affected-units.json`, `lifecycle-xrefs.txt`,
`lifecycle-boundaries.json` and per-owner/handler/action disassembly.
Totals are **115 exact owners / 27323 bytes / 921 fields**; review reaches
**249 / 2056 provisional candidates (12.11%)**. Lifecycle source reconstruction
is the next TH095-family frontier; VC9 layouts, arrays and EH remain TH125-specific.
