# TH125 technical findings

This is a consolidated technical reference. Current acceptance and totals live
in `config/matches.csv`, `config/match-units.toml` and [PROGRESS.md](PROGRESS.md).
Candidate measurements below are observations from particular compiler
contexts. They require a fresh full comparison before acceptance.
The longer chronological experiment history is preserved in Git, including
`git show 2f8aeed:docs/KNOWLEDGE_BASE.md`.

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
Allocation requests 0xA3F4 bytes. The 8051-byte inventory span at `0x430AD0`
and score-presentation span at `0x433C20` are not reviewed complete owners.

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
`(character % 255)*1000 + scene.index`. The worker emits native IDIV, whereas
preview's division by 1000 is strength-reduced; a global compiler switch is
not a justified fix.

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
bytes, five destinations and a 30-byte sparse map. It remains nonexact despite
cross-game structural similarity. Real uploads/callers are stronger evidence
than additional local-order trials.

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
Per-corner-color rectangle `0x450EC0` (517 bytes) is not authored. Three-byte
identity `0x450EB0` and neighboring no-op/deletion helpers receive no credit.

Factory fixture linking uses `/OPT:NOICF`: kind-two and kind-seven draw
functions are byte-identical but must retain distinct addresses for its
explicit callback-identity comparison. This is fixture behavior, not recovery
of original linker flags. Native tests do not establish actual GPU output,
whole-game behavior, original TU partition or portability.

## 2026-12-02 VC9 C2 COM and per-function compiler trace

The pinned VC9 compiler is C2 15.00.21022.08. A no-PDB diagnostic LTCG
link was run under the TH125 Wine prefix with GDB attached to the linker.
`c2.dll` loads at `0x77710000` in this run. The linker enters the exported
`DllGetObjHandler` at C2 RVA `0x1962A0`; this is the COM factory path, not the
compiler-pass exports. Its returned interface is then exercised through
vtable calls. The observed `I3_3` method at RVA `0x197B70` enumerates the
linker's function list and creates per-function wrapper objects using the
C2 function-object vtable at `0x51054B58`. `I3_2` at RVA `0x197B00` releases
those wrappers. The linker repeatedly calls function-object methods such as
RVA `0x19CBE0` and `0x19CE20`; these are observable in the retained GDB log.

This provides a reproducible route into the actual VC9 C2 object model. It
also prevents a common debugging mistake: setting breakpoints only on
`_InvokeCompilerPass@12` and `_InvokeCompilerPassW@16` misses the linker path
used for this LTCG invocation. The first trace intentionally stops at COM
interface and function-object dispatch; it has not yet isolated the C2
optimizer/allocator pass for `ProcessSceneAssetQueue`. Private evidence and
GDB scripts are in `.analysis/c2-vc9-trace/`.

For the scene worker's remaining two-byte difference, controlled experiments
have been negative: putting `SceneAssetQueue.cpp` in the same translation
unit, using a separate LTCG queue object, switching the method declaration to
`__fastcall`, disabling global optimization for the helper, changing
`/Ob0`/`/Ob2`/`/O1`, reordering the LTCG input objects, and expressing the
second zero argument through a local or `count-count` expression all fail to
restore the target's second `xor edx, edx`. A normal COFF queue helper changes
the internal call ABI and expands the worker to 1,602 bytes. The ordinary
`/O2 /Ob1 /GL` candidate remains 1,585 bytes and retains the exact photo-success
block. The leading hypothesis is a difference in C2's interprocedural
register-clobber knowledge or original LTCG partitioning; this remains
unproven. Additional experiments on the worker-exit tail distinguish two
compiler effects. With both stores non-volatile (including a normal local
cleanup object), C2 schedules the security-cookie load/pop/XOR before the
stores but reverses the independent stores to `workerActive = 0` then
`exitRequested = 1`. With both stores volatile, it preserves the source order
`exitRequested = 1` then `workerActive = 0`, but schedules the cookie setup
after them. Making only the second store volatile preserves store order but
still leaves cookie setup after the stores; making only the first volatile
allows the second non-volatile store to move ahead of it. A destructor/RAII
cleanup does not solve both constraints. `_ReadWriteBarrier()` between the
stores changes the register/frame layout and produces a 1,587-byte function,
but its prologue/epilogue still do not match; reject it as a codegen hack.
Marking the queue helpers `__declspec(noinline)` has no effect. Do not
introduce artificial source expressions, register constraints or assembly
to force the missing instruction.

The three queue leaves have now been independently cold-replayed with the
pinned toolchain and complete PDB ownership: `SceneAssetQueueView::Pop`
(106/106 bytes), `PushPointer` (22/22), and `PushWord` (22/22). Their receipts
are in `.analysis/exact/`; these are genuine exact leaves, separate from the
still-nonexact 1,587-byte worker. The checked-in `scripts/repo-python`
selects a Python interpreter with the hash-pinned Capstone 5.0.6 decoder so
local replay cannot silently fall back to Ubuntu's Capstone 4.0.2.

## 2026-12-02 Scene asset worker: packed photo request and VC9 modulo

`ProcessSceneAssetQueue` (`0x445FF0`, 1,587 target bytes) is an omitted large
owner with a complete manually recovered control-flow candidate. A first
linked VC9 `/O2 /Ob1 /GL` candidate was 1,597 bytes and lowered signed `% 255`
to a multiply/shift sequence. Controlled normal-COFF probes established that
`value % 255` uses the multiply sequence, while a non-volatile local divisor
initialized to 255 uses `cdq; mov reg, 0xff; idiv reg` under the same profile.
A `volatile` divisor also uses `idiv` but adds unnecessary stack traffic.

The source expression matters independently of the arithmetic. Retaining the
packed request word, extracting only `character = code >> 16`, passing
`(code >> 8) & 0xff` and `code & 0xff` directly to `LoadBestShotData`, and
using those same packed-word expressions for the group/scene index recovers
the target's photo-request register schedule. With a normal local
`characterModuloBase = 255`, the linked candidate becomes 1,585 bytes and
matches the target instruction sequence across the photo-success queue
publication (`+0x21E..+0x2FB`), including the `EDI` character, `ESI` scene,
`EBX` group and `idiv edi` sequence. The proof is from the locked VC9 linked
candidate, not an ASM substitution.

This is not yet an exact owner. The current candidate has one fewer
instruction and is two bytes shorter. The remaining instruction-level
residual is concentrated in the mission-queue zero pushes and the worker
exit/security-cookie tail: target emits a second `xor edx, edx` before the
second zero-valued `PushWord`, then computes the cookie in the target order
before writing exit-requested/worker-active. The candidate's LTCG-visible
queue helper and current exit helper produce different scheduling. Keep the
whole 1,587-byte owner open; do not award exact credit from the matched photo
block. The next compiler experiment is to isolate the target worker's C2
per-function compile/IR path and original LTCG partition; the C2 COM dispatch
trace is a starting point, not yet a pass-level explanation.

### VC9 C2 call-clobber experiment (follow-up)

The remaining `xor edx, edx` difference was tested with small, real VC9
`/O2 /Ob1 /GL` C++ probes, cold-linked through the pinned 15.00.21022.08
compiler/linker. This was not inferred from instruction spelling:

- A generic `__fastcall` queue helper built as LTCG, whether in the caller's
  translation unit or a separate `/GL` object, produces the target-like
  `EAX`/`EDX` helper body. The caller reuses the known-zero `EDX` across two
  zero-valued calls and emits only one `xor`.
- With an LTCG caller and a normal COFF helper, VC9 emits a fresh `xor edx,edx`
  before each zero-valued call, but the helper/caller ABI changes to
  `ECX`/`EDX`. That does not match the target's `EAX`/`EDX` call sequence.
- Distinct class types with identical generic helper bodies, `/OPT:ICF`,
  same-TU versus split-TU builds, `/O1`, `/O2`, `/Ox`, `/Ob0`, `/Ob1`, `/Ob2`,
  `/Oi-`, `/Oy-`, `/Gr`, `__declspec(noinline)`, and `__declspec(dllexport)`
  did not produce the target's combination of `EAX`/`EDX` helper ABI plus
  repeated zeroing. Function-pointer probes do repeat the XOR, but retain an
  indirect call and therefore are not target-equivalent.
- The same worker source linked with and without `/DEBUG` remains 1,585 bytes;
  debug-PDB link mode is not the explanation. VC9 RTM LINK rejects
  `/LTCG:OFF` (`LNK1117`), so that proposed switch is unavailable.

The target's Rich header identifies build 21022 and reports mixed inputs
(44 normal C++, 52 LTCG C++, 136 C, 49 MASM records). The pinned RTM compiler
is consistent with the observed build, but the Rich counts do not identify
which input owns this helper. A callee-visibility or LTCG partition boundary
remains a hypothesis, not a proven cause: the target helper is physically
`EAX`/`EDX` and preserves `EDX`, while the candidate's LTCG-visible body lets
C2 prove that preservation and remove the redundant XOR. Do not force the
instruction with inline assembly, volatile padding, or a fake extra call.

The formal queue-leaf cold replays are exact: `Pop` 106/106,
`PushPointer` 22/22, `PushWord` 22/22. The large worker remains 1,585-byte
candidate versus 1,587-byte target and receives no exact credit. A 1,585-byte
prefix is not a valid owner comparison: it truncates the target's final
instruction and cannot replace the complete 1,587-byte PDB-bound extent.

## 2026-12-02 Scene asset worker: VC9 C2 function-record trace and queue leaf replay

The three queue leaves now have independent canonical cold replay receipts:
`PushPointer` at `0x449A80` is 22/22 bytes, `PushWord` at `0x449AD0` is
22/22 bytes, and `Pop` at `0x449B00` is 106/106 bytes. These are exact leaf
wins, not source-symbol-only acceptance.

The large owner `ProcessSceneAssetQueue` remains target 1,587 bytes versus
candidate 1,585 bytes. Its photo-success block remains instruction-identical
through the packed request decode, `idiv edi`, scene stride calculation, and
ready-photo publication. The outstanding 2-byte delta is the second
`xor edx, edx` before the second zero-valued queue push. The normal 32-bit
`PushWord` helper is already exact; the VC9 LTCG candidate is retaining EDX
across the first call because it proves the helper body leaves EDX unchanged.

A controlled 64-bit-return experiment demonstrates this register-liveness
mechanism: changing the helper return type to `long long` makes the worker
1,587 bytes and materializes the second EDX zeroing, but changes the helper
body from the target's 22 bytes to 25 bytes (64-bit return extension). This is
not a valid reconstruction and must not be committed. Other controlled
attempts—free-function helpers, `__declspec(noinline)`, `noalias`, `nothrow`,
volatile method qualification, volatile runtime fields, and disabling global
optimization on the caller—did not recover the target sequence. Keep the
32-bit helper signature and exact 22-byte leaf implementation.

The VC9 C2 dispatch path is now observable under GDB/Wine. The linker obtains
the C2 COM object through `DllGetObjHandler`; its function enumerator exposes
function records, and the linker queries metadata through the C2 function
object methods `FnObj_07`, `FnObj_04`, `FnObj_03`, and `FnObj_06`. A live C2
record was identified by its decorated name
`?ProcessSceneAssetQueue@@YAXXZ`. These methods classify/read metadata and
retrieve the function name; they are not themselves the register allocator
or machine-code generation pass. Do not mislabel metadata enumeration as
compiler-pass tracing. The next investigation must follow the target record's
associated C2 data structures and locate the later code-generation/physical
register allocation stage.

For diagnostic GDB runs, a focused no-PDB LTCG link avoids the linker/PDB RPC
hang while retaining the same pinned VC9 C2 and LTCG code-generation path.
The C2 module base is ASLR-dependent; derive it from `info sharedlibrary`
and use the C2 PE image RVA, not a hard-coded runtime address.

## Four-corner scene-message rectangle (2026-12-02)

`DrawSceneMessageGradientRectangle` at `0x450EC0` has a complete 517-byte
body (161 instructions, final `ret 16`, eleven following INT3 bytes). It
flushes the current animation batch, constructs four XYZRHW/diffuse vertices
in top-left, top-right, bottom-left, bottom-right order, submits a two-primitive
triangle strip and invalidates the same cache as the uniform rectangle. Each
corner has an independent color. The inherited aggregate-position assignments
and chained RHW assignment reproduce the VC9 x87 temporaries. Four color
arguments occupy the stack while LTCG chooses EDI for the rectangle pointer;
the diagnostic stdcall probe retains all five independent source inputs.
The selected full cold replay matched 517/517 bytes with all 14 address fields
resolved and zero differences; eight linked oracle controls passed. There
is no claim that the probe is an original caller or that the original TU
partition or runtime behavior of the full game has been recovered.

## Scene asset worker complete match (2026-12-02)

The previous 1585-byte candidate is superseded. Moving the push methods into
the class definition with inline and noinline preserves their real source
semantics while changing VC9 LTCG's call-clobber treatment. Both independently
match the original 22-byte leaves with the worker as their primary TU. The
ordinary nonvolatile exit assignments in reverse source order compile into
the observed target store order, following the security-cookie setup. The
complete 1587-byte worker cold replay resolves all 111 address fields and
has zero differences; eight oracle controls passed. Both push leaves passed
four controls each. The original source spelling and thread synchronization
semantics beyond this machine-code match are not established.

## 2026-12-02 Animation transparent-pixel fixer: switch owner and stack coloring

`FixAnimationTextureTransparentPixels` (`0x45E050`, 1,866 bytes) is the next
large owner. The pinned VC9 `/O2 /Ob1 /GL` linked candidate also owns exactly
1,866 bytes. The target layout is 1,813 instruction bytes, three bytes of
alignment, a five-entry 20-byte local pointer table at `+0x718`, and a 30-byte
switch-index table at `+0x72C`. The index table bytes match the candidate
exactly. The switch-table base relocations at `+0x51` and `+0x58` also retain
the same owner-relative destinations. There are seven DIR32 fields in total:
those two table bases and the five local case pointers.

The target case starts are `+0x5C`, `+0x1C8`, `+0x38A`, `+0x54A`, and
`+0x6F5`; the current candidate starts are `+0x5C`, `+0x1C0`, `+0x37A`,
`+0x536`, and `+0x6F7`. Thus the first case entry is exact, while later case
blocks accumulate code-size drift. Per-case instruction comparisons after
register normalization and the original candidate's `+8` stack-offset
normalization yield 108/120, 117/130, 119/135, 125/145, and 7/7 matching
instructions respectively. These are diagnostic alignments, not exactness
receipts.

The current source's frame is `0x4C`, versus `0x44` in the target. Source
experiments with scalar reference accumulators and a two-channel sums object
reduce the frame to `0x44` while retaining the 1,866-byte contribution, but
they change register allocation and local stack-slot placement enough to make
the instruction alignment worse. A shared-scratch aggregate makes the
function larger (2,090 bytes) and is rejected. `/Ob0`, `/Ob2`, `/O1`, and
`/Oi-` probes do not explain the target frame/codegen; `/Ob2` retains the same
1,866-byte extent as `/Ob1`.

Keep the current helper/struct source as the best instruction-sequence
candidate for now. The next attack is C2 stack coloring and register
allocation: the target keeps row at `[esp+0x14]`, the locked rect at
`[esp+0x1C]`, and red/green sums at `[esp+0x28]`/`[esp+0x2C]`, while the
candidate's corresponding locals are shifted/recolored. Do not register this
as an exact replay unit until the five local case-pointer destinations and
whole body match; a deliberately failing candidate unit would poison the
exact-only unit registry.

### Alternative queue template experiment

An explicitly instantiated class template, declared in the caller header
and defined in a separate LTCG translation unit, also reproduced the
1587-byte worker in a diagnostic linked comparison. The template experiment
was not retained: a dummy tag and original template identity are unsupported
by target evidence, and the committed class-inline implementation already
replays exactly. The template patch is preserved in private scratch. The
current class-inline worker and affected accepted queue/animation units
were rechecked against the restored sources.

## Scene asset clamped insertion (2026-12-02)

The omitted `0x449AB0` owner loads capacity, clamps count to capacity minus
one when full, inserts a word and returns the incremented count. Positive
valid capacity is required. Its complete 25-byte extent includes the local
branch and sole return; seven following INT3 bytes are outside the owner.
A direct-call and absolute-reference scan found no original callers. The
standalone source name and diagnostic caller do not assert original member
identity. The pinned VC9 LTCG cold replay matches all 25 bytes with no
address fields; four oracle controls pass.

The two runtime critical-section helpers remain one SIB byte short of
exactness: candidate 0x37 versus target 0x3e at offset 31. Equivalent
subscript and pointer expressions canonicalize identically; no exact credit
is claimed.

## ANM transparent pixel owner closed (2026-12-02)

The TH11 exact transparent-pixel study independently suggested chain clearing
and packed-field helper reads as separate hypotheses. TH125 target analysis
was repeated with its fourth A8R3G3B2 case intact. Three controlled VC9 LTCG
links with the existing real texture/chunk/sprite/resource context produced
1874 bytes (chain clearing alone, 0x4c frame), 1834 bytes (typed packed reads
alone, 0x44 frame), and 1866 bytes (both, 0x44 frame). The combined source
recovers all five case starts at +0x5c/+0x1c8/+0x38a/+0x54a/+0x6f5 and all
573 case instructions, including the default exit and table alignment.
The only 21 raw differing byte positions are within the seven independently
checked local address fields; every field retains the target-relative
destination. The fresh canonical cold link from maintained source confirms
1866/1866 bytes and seven resolved fields, with seven oracle controls.
The packed union has a compile-time two-byte size check; no register
constraints, extra ABI arguments, fabricated calls or machine-byte source
are used. Signed pitch division, unchanged alpha, ignored COM results and
unsupported-format cleanup are retained. GPU and whole-game behavior and
original source attribution are not proven.

## Best-shot record accessor (2026-12-02)

The reviewed 32-byte owner at `0x43D1A0` computes the record address from
character times 140 plus scene and the 0xf4 record stride. Compiling the real
scene-preview and upload source alongside the independent-argument probe
recovers EAX character and a stack scene argument without ABI constraints.
The selected canonical cold replay resolves the single g_ScoreData field
and matches all 32 bytes; eight oracle controls pass. The same caller
context leaves the upload's distinct four-byte frame reservation difference
unresolved (207-byte owner in both cases).

## Score-data lifetime cleanup (2026-12-02)

The native 118-byte owner at `0x43D2B0` frees both score-file buffers, then
walks two banks of 140 photograph records. It frees each raw file and pixel
buffer, clears their pointers, and clears the validation and save flags.
The ordinary two-dimensional source loop lets VC9 strength-reduce the
record indexing into an ESI pointer with stride 0xf4, while preserving both
loop counters. Complete cold replay resolves all four free calls and all
118 bytes; eight oracle controls pass. The containing-object deletion
wrapper and original C++ destructor identity are not claimed.

## Score-file record parser (2026-12-02)

The complete 367-byte target owner at `0x43D3E0` has 122 instructions,
14 local branches, two RET4 paths, and seven direct call fields. The new
`ScoreRecordLoad.cpp` reconstructs the T125/version-2 header check, in-place
cipher transform, allocation of four times the decoded length, decompression,
SC/version-0 and ST/version-1 record checksums and copies, stream-length
accounting, and shared invalid-header replacement path. It preserves the
observed absence of additional bounds, allocation, and zero-length checks;
the whole-game runtime is not yet validated.

The first linked candidate measured 354 bytes. Under the pinned VC9 profile,
enabling intrinsic clearing produced 363 bytes. The separately checked common
header-free path and ordinary fixed-size value initialization produced 367
bytes. Both typed record cursor and explicit checksum forms retain that size;
switch dispatch reorders the cases and is worse. The initial full-size source had
30 differing bytes after independently replaying all seven named call fields
in the full 367-byte primary owner. Remaining differences concentrate on
decompression-argument scheduling, the next header load, signature compare
registers, checksum argument scheduling, and the record-copy address register.
The diagnostic uses freshly rebuilt existing scene-assets support objects with
distinct linker input filenames; it is not a cold acceptance of the parser.
Keep the parser outside the exact-only manifest and ledger.

The shared 0x18-byte score-file header now names its observed magic and
version fields and asserts their offsets. All eleven previously accepted
units that transitively include this header were selectively cold-replayed
and remain exact, including the 1587-byte scene-assets worker. The full
repository replay was not run.

## Guarded score-object deletion (2026-12-02)

The previously omitted 38-byte owner at `0x43D390` invokes the reviewed
buffer-release operation, calls the native scalar operator delete and
clears the global pointer even when initially null. A real C++ destructor
uses the existing release helper; ordinary `delete g_ScoreData` emits
38 bytes but saves ESI before testing the global. Explicitly guarding that
delete with `if (g_ScoreData)` makes VC9 save and restore ESI inside the
nonnull path, exactly recovering the complete owner. Snapshotting the
pointer into a local before the guard produces 39 bytes; moving the global
reset into the guard changes branch and store order. These compiled controls
are retained privately, and the canonical cold comparison resolves the two
global references and two direct calls, with eight passing oracle controls.
The compiler-generated deleting-destructor wrapper at `0x43D3C0` is a
separate diagnostic finding, not an additional authored exact owner. All
eleven previous exact units that include the revised header replay exact.

## Score checksum interface and compiler scheduling (2026-12-02)

Controlled real VC9 LTCG builds of the score parser show that reversing
the checksum helper's two ordinary C++ arguments to (data, bytes) recovers
both target checksum argument-load sequences. The helper itself continues
to emit the identical 77-byte body and the same EAX size/ECX data convention.
This is a source signature change, not a register constraint. The alternative
checksum overload was diagnostic only; the maintained source has one
implementation with all ten call sites updated.

Changing the decompression helper's argument order, in contrast, leaves
the parser's argument scheduling unchanged. Capturing its output pointer
locally, assigning it inside the call, or capturing the file header
separately also leaves the original residual unchanged. The revised shared
checksum interface brings the maintained complete parser from 30 to 17
differing bytes, with all seven call fields independently replayed and
the 367-byte extent preserved. Remaining residuals: decompression
argument scheduling at offsets 87--97, header reload at 105/108, record
signature compare at 131/138, record copy address at 187/191.

All nine exact units affected by the real shared interface change were
cold-replayed and their linked oracle tests passed. In particular the
77-byte checksum, 1587-byte scene asset worker, and queue helpers retain
full exactness. Before/after comparison of the nonexact photo loader and
save writer in the existing linked contexts preserves their extents
(705 and 1440) and slightly improves diagnostic instruction correspondence.
Neither receives additional exact credit. Original source declaration
order remains a reconstruction hypothesis.

## Score-data construction (2026-12-02)

The native constructor at `0x43D1C0` is a complete 240-byte owner (61
instructions). TH095's lifecycle supplied a hypothesis, independently
verified against the TH125 allocation, offsets, calls and literals.
The ordinary C++ constructor zeroes the 0x15e1c-byte object, copies the
save-directory prefix, appends the score filename, loads the file, sets
the ST header/version/size, initializes the eight-space profile name and
clears the observed low flag bits and two DWORD fields before parsing.
A real new-expression caller under VC9 /EHsc /Oi yields the original ESI
receiver and EAX return. Both literal payloads are independently verified;
all 15 linked fields, including the seven interior literal references
and bases, are resolved by real source symbols and addends. All eight
oracle controls and twelve affected existing exact units pass. The
constructor's callee parser is still a separate 17-byte residual frontier.
The factory has its own EH funclet/handler/data closure, not credited
merely by matching its 96-byte main body.

## Score-data new-expression factory (2026-12-02)

The ordinary `new ScoreDataView` assignment emits the complete 96-byte
owner at `0x43D330`. Separate cold replay identifies all five fields,
including the compiler-generated static exception handler. The complete
exception closure also matches: eleven bytes at 0x4958A0 for the scalar
delete unwind action, 27 bytes at 0x4958AB for the cookie-checking handler,
and the 44-byte primary-PDB unwind-map/FuncInfo contribution starting at
0x4AA358. The action, handler and data cross-references are independently
resolved using the actual generated functions, operator delete, runtime
cookie check, and C++ frame handler. The one-state unwind map transitions
to -1 and names the real action. No generated closure bytes receive
additional owner credit. Both constructor and factory cold-replay exact
and their sixteen oracle controls pass.

## Score progress and scene unlock queries (2026-12-02)

TH095's scene-selection queries suggested the family, but TH125 independently
uses fourteen scene groups, 140 entries per character, a 0x48-byte score
stride, and separate group-count/availability and unlock-requirement tables.
The captured flag at record offset 0x38 is independently set by the native
score publication path at 0x42E9AA. The accumulated DWORD at record offset
0x20 is provisionally named attemptCount; its exact numeric summation and
physical layout are established, while the complete game meaning is open.

Six real C++ owners cold-match in one producer:
0x43DFD0 (39), 0x43E000 (118), 0x43E080 (58), 0x43E0C0 (197),
0x43E190 (185), and 0x43E250 (71). Their 18 address fields bind the
actual singleton, separate native tables, interior table addends and
unlock function. The previously omitted 0x43E190 owner has two RET12 exits
and no overlap with the surrounding owners. VC9 independently unrolls
the two attempt summations and available-count summation by two; the
maintained source contains ordinary scalar loops, not hand-unrolled code.

The unlock rule at 0x43DE90 has a complete 316-byte target owner. Group 0
always opens; group 13 requires both thresholds; groups other than 12 and
13 require either threshold. Group 12 requires at least one capture in
each of groups 0--11 and the total-capture threshold. The source expresses
the twelve prerequisites explicitly as short-circuit conditions, following
the twelve separate native calls. Initial loop candidate was 171 bytes;
explicit conditions plus early returns produce 324 bytes with the correct
private EAX receiver/ESI group ABI. The six neighboring queries stay exact.
Residuals are final predicate materialization and branch/return merging.
The unlock rule remains a candidate, with no exact credit. All fourteen
previous exact units affected by the score-field header refinement
cold-replay exact; all six new queries pass eight oracle controls each.

## Live VC9 register-request tracing (2026-12-02)

The compiler's real per-function LTCG path is now observable, rather than
only the front-end/COM metadata path. The TH075 VC7.1 cursor dispatch and
update routines provided an instruction-pattern hypothesis, independently
located in TH125's pinned VC9 RTM optimizer. The addresses below are RVAs
from the observed C2 preferred image base 0x51030000, not VC7.1 addresses.
The debugger obtains the actual loaded base at runtime.

| C2 RVA | Observed role |
| --- | --- |
| 0x2262e0 | Current compiler function record; name pointer at record +4 |
| 0x1240d0 | Per-function code-generation phase entry |
| 0x0f7570 | Local register-allocation driver |
| 0x0f7b30 | Register request: stack arguments operand, node |
| 0x1c7600 / 0x1c7660 | Register cursor read / dispatch |
| 0x1c7675 | Cursor update (EAX cursor pointer, EBX selected register ID) |
| 0x223798 / 0x2215c8 | General-purpose cursor pointer / choice table |

The choice table starts with IDs 1, 2, 3, 7, 8, 4, 6, 0. The observed
register choices 1/2/3 are EAX/ECX/EDX respectively. At a request the IR
node opcode is at +4 and source/destination operand pointers at +0x28/+0x2c.
For the score parser, 13 requests and 10 updates occur. Request 2 allocates
EDX for the compressed-size load; request 3 allocates EAX for the following
header reload, leaving the cursor at ECX. Request 4 loads the 0x4353 record
magic into ECX (native target uses EDX); request 6 allocates EDX for the
record address calculation (native uses EAX). Request 7 loads 0x5453 into
ECX as in the target. This identifies the dependent choices instead of
assuming the final register difference originates in the record-copy
expression. The original compiler IR and full original link remain unknown.

Reproduce after a selected cold build:

```sh
scripts/repo-python scripts/trace-vc9-allocator.py --unit construct-score-data --symbol '?LoadScoreRecords@@YGHPAUScoreDataView@@@Z'
```

The opt-in diagnostic verifies the fresh producer receipt and the specific
C2 hash, serializes Wine work through the existing TH125 runner, filters by
exact decorated function name, and writes JSONL under `.analysis/`. It
relinks the real existing objects without PDB generation, under GDB, and
requires the selected ordinary PDB-bounded code range and address to agree.
The 367-byte parser passes raw-byte identity; for a manifest owner whose
linked data sections move, the diagnostic rebinds only exhaustive decoded
fields with the exact existing source symbols/addends to ordinary-link
addresses before comparing every byte. Nonmanifest support owners still
require raw-byte identity. The debugger link
is never an exactness producer. No compiler binary, game image, or register
state is modified. The canonical producer remains untouched.

Independent candidate builds with a local signature snapshot, separate
index variable, bank pointer, pointer subscript rearrangement, or commuted
addition all retain the same 17 parser residual bytes. SDK allocation
annotations, /Oi, /EHsc, and /Ob2 controls likewise leave the residual.
None is adopted. Prioritize the decompression argument lifetimes and
request order before attempting to change the later comparison register.

The 197-byte scene-attempt summation is a second verified trace: omitting
PDB generation moves four real global references by one page, while all
ordinary instructions and field positions remain identical. The
diagnostic validates the four fields through their exact MAP symbols and
manifest addends, then reproduces all 197 ordinary bytes. Six allocation
requests and three cursor updates are recorded. Wrong-symbol, missing-field,
changed-instruction and changed-address controls reject the diagnostic.
No canonical comparator changes or acceptance credit are involved.
