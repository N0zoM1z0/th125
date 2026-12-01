# TH125 findings

Current checkpoint totals and canonical reproduction commands are in
[RE_HANDOFF.md](RE_HANDOFF.md). This file preserves target facts and selected
failed approaches; older candidate sizes are observations from their stated
contexts, not acceptance results. Retired experiment files are archived locally.

## Target and compiler

The supplied RAR contains both `th125.exe` and `th125c.exe`. The selected
Japanese executable identifies itself as v1.00a, is 743,424 bytes, and has
SHA-256 `4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
Its PE image base is `0x400000`, entry is `0x46D115`, and the linker version is
9.0. Rich build 21022 appears in 44 normal C++ and 52 LTCG C++ records, plus
136 C and 49 MASM records. These observations select VC9 RTM as the initial
compiler candidate. The shared, pinned candidate is 15.00.21022.08.

TH12 supplies useful VC9 tooling and source hypotheses. TH10's VC7.1 workflow
and strict COFF comparator are reusable infrastructure; its compiler flags
and target facts are not TH125 evidence. Both normal and LTCG inputs exist.
Original translation units, whole-link flags, data ownership and runnable
product closure remain open.

## Complete source matches

`FileExists @ 0x463230` is a complete 141-byte stdcall owner. It checks runtime
flags `0x4D1260 & 0x8000`, uses file lock `0x4D1510` and depth byte `0x4D1602`,
and opens with `GENERIC_READ`, `FILE_SHARE_READ`, `OPEN_EXISTING`,
`FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN`. IAT entries independently
identify EnterCriticalSection `0x497088`, LeaveCriticalSection `0x49708C`,
CreateFileA `0x49709C` and CloseHandle `0x4970A4`. All 14 COFF relocations are
bound. These globals differ from TH12 and must not retain its addresses.

`AddAngles @ 0x463A80` (157 bytes) and `NormalizeAngle @ 0x463B20` (145 bytes)
retain the shared correction budget and float rounding of TH12's source.
The data operands are doubles holding float-rounded pi `0x4A2798`, two pi
`0x4A2790`, and negative pi `0x4A27D0`. Their observed bytes are
`00000060fb210940`, `00000060fb211940`, and `00000060fb2109c0` respectively.
Each owner has three resolved relocations, including the generated negative
constant. Conditional paths and every return belong to the comparison.

`UpdateInputRepeatState @ 0x465340` is 115 bytes, with no relocations. It scans
32 bits, exposes held state after 8 frames, repeats after 26, then subtracts
8 from the counter. Unlike TH12, TH125 writes the current counter to another
array at `+0x114` for held inputs only. The held mask is at `+0x22C`, so the
view size is `0x230`, not TH12's `0x130`. The second array's consumer semantics
remain unresolved; `heldFrameCopies` describes its observed writes only.

These four units reproduce with `/TP /O2 /Gy /MT /Isrc`. Cold replays compare
all 558 bytes, including 20 explicitly resolved relocation fields.

## Photo-system entry points and TH095 comparison

The target's `photo.anm` string is at `0x49F86C`; its reference in
`0x430400` identifies photo-resource initialization. Allocation in `0x4307A0`
requests `0xA3F4` bytes, calls constructor `0x430370` and initializer
`0x430400`, then destructor `0x430610` on initialization failure.
The process photo pointer is `0x4B68C4`. Destruction visits two animation
VMs at `+0x68` and 30 VMs at `+0x14D8`, with stride `0x4BC`. Resource storage
is at `+0xA3E4`; callback nodes are at `+8`, `+0xC`, and `+0xA7C`.
These layouts come from TH125 instructions and cannot be copied from TH095.

TH095 is useful for camera charge, viewfinder, target counting, bullet capture
and scoring vocabulary. Its `PhotoCameraState`, `PhotoScoreBreakdownView`,
`PhotoGame` and photo-stage owners are leads rather than layout equivalents.
TH125 additionally names both Aya and Hatate in shipped data and references
`player.anm` / `player2.anm`. Its best-shot filename formats have separate
`bs_` and `bs2_` families. Character-specific capture and scoring rules still
need instruction and resource evidence before implementing them.

The inventory reports an 8,051-byte photo update/capture span at `0x430AD0`;
its complete boundary is not yet independently reviewed. It dispatches on
`+0xA3F0`, tests flags `+0xA3EC`, computes capture clipping, calls geometric
helpers, and processes captured surface pixels. The inventory reports 6,340 bytes at `0x433C20`; its observed
behavior is score-breakdown presentation: it tests many bonus
bits and emits corresponding animation/text entries. Its decompiler's
inferred EAX/stack parameters are provisional. Do not name a function from
size or location alone.

`0x464820` tests a point using projections from a shared corner along two
rectangle edges. `0x464C30` tests segment intersections, including a distinct
collinear branch. `0x464FD0` adds an intersection point, using custom EBX/EDI
output pointers. The capture owner calls `0x464820` and `0x464FD0`.
The point helper now matches all 246 bytes and the segment helper all 505,
with no relocations. Explicit delta locals and inclusive conjunctions recover
the point helper's x87 scheduling. The segment helper rejects positive
orientation products, preserves its collinear endpoint ordering, and reuses
the dead first orientation value for endpoint-swap scratch. Separate swap
locals leave exactly four stack-slot byte differences; declaration reorderings,
commuted arithmetic and the tested LTCG context did not remove them. Reusing
the live algorithm scratch naturally eliminates those differences. All returns
and collinear paths remain in the complete comparison.

## RNG and analysis hazards

TH125 retains TH095's `0x9630` XOR and `0x6553` subtract constants. However,
`0x463810` uses an ESI state pointer and a conditional RNG lock at `0x4D15D0`
with depth byte `0x4D160A`, distinct from the file lock. The eight-byte state
still includes a word seed and a generation counter at `+4`.

The 32-bit helper at `0x463880` increments the count twice, stores a rotated
final state, but combines the pre-rotation intermediates in its return.
That differs from blindly composing two TH095 `GetRandomU16()` returns.
`0x463920` contains another complete similar body missed by the initial
Ghidra inventory. Review its callers and function boundary before adding it.
Ghidra also infers implausible return/argument types for several LTCG owners;
assembly and callers decide the ABI.

The initial Ghidra inventory had 2,008 provisional candidates, including
CRT/library functions and overlapping spans. The current 2,010 rows additionally
include the manually recovered scene worker and centered-text owner. Other
omissions may remain. Do not use inventory size as an authored denominator.

## Broader TH12 reuse

See [TH12_REUSE.md](TH12_REUSE.md) for target-pinned complete-extent structural
leads and the now-accepted 883-byte vector-tween owner. The scan does not add exact
credit or supply target bindings.

## Native LTCG interpolation family

The VC9 `/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL` context now reproduces the
883-byte `StepStageVectorTween @ 0x4063A0`, 737-byte `StepStageFogTween @
0x406730`, their 39/45-byte factor helpers, three 61/64/61-byte fog arithmetic
operators, and the 171-byte packed-color writer. All are complete primary-TU
PDB contributions. The vector owner uses EBX for output storage and EDI for
self; fog uses EBX for self and a stack output pointer. Ordinary C++ value
returns plus real caller code recover these conventions without ABI shims.

The vector view is `0x4C` bytes: four three-float vectors, timer at `+0x30`,
duration at `+0x44`, and mode at `+0x48`. Fog values hold start/end, four float
channels and packed color in `0x1C` bytes. Its tween is `0x8C` bytes, with timer
at `+0x70`, duration `+0x84` and mode `+0x88`. The timer itself is `0x14` bytes,
with previous/current/fraction/scale/flags at offsets 0/4/8/C/10. Only these
TH125-observed views were retained; unrelated TH12 stage-script declarations
were omitted.

Fog mode 7 accumulates target into the prior initial value. Mode 17 first
accumulates control2 into initial, then adds target to control2. The first two
operations inline six float additions and `Pack`; the latter uses the actual
out-of-line `operator+`. Reusing TH12's all-inline spelling generated 794
bytes. A natural inline accumulation helper with the ordinary out-of-line
operator recovers the complete 737-byte target, including temporary lifetimes
and operand order. Vector and all direct fog helpers remain exact in that
same cold graph.

`EvaluateStageEasing @ 0x464440..0x46473B` owns its 16-case dispatch, every case
body, alignment and the table at `0x4646FC`. Its complete 764-byte comparison
includes 35 bound fields: 18 references to typed double constants and 17 local
addresses (dispatch plus table entries). All destinations are owned instruction
starts. Ghidra's original 7-byte row was incomplete. The source deliberately
keeps the target's caller-enforced domain of 0..15.

The first linked lane was adapted from TH12: pinned source/tool/artifact
receipts, PE/MAP/PDB owner agreement and exhaustive decoded fields. The
unresolved-symbol data anchors are diagnostic-only and never executed.
Twenty-five real-artifact positive/negative controls pass across vector, fog
and easing; wrong sizes, fields, symbols, producer context, TU ownership and
local destinations are rejected. A wrong external destination differs in the
complete byte comparison. The retained COFF lane also passed a cold two-owner
capture-geometry smoke after the orchestration change.

`AdvanceStageTimer @ 0x463EC0` remains an unaccepted 83-byte candidate. Its
near-unity branch differs by eight bytes: the current unsigned-increment
source returns through LEA/EAX, while the target increments EDX and copies it
to EAX. Simple field-increment spellings did not improve the complete match.
Do not give it exact credit from the already exact callers. Original whole
translation units, runnable link closure and runtime validation remain open.

## Animation chunks and textures

Seven complete ANM owners pass cold VC9 LTCG comparison with
`/TP /O2 /Ob1 /Gy /MT /Isrc /GL`: chunk decoding at `0x45F1F0` (811 bytes),
file/embedded/empty/render-target texture creation at `0x45E9D0` / `0x45EBD0` /
`0x45ECF0` / `0x45ED40` (503/287/67/69 bytes), load advancement at `0x45F110`
(212 bytes), and sprite setup at `0x45F760` (149 bytes). All 53 address fields
are bound; each owner is the complete primary-TU PDB contribution in its
declared context. Ordinary declarations and callers reproduce the native
private register conventions. The sprite helper has no address fields.

The chunk header is 0x40 bytes, version 7, with ushort sprite/script counts
at +4/+6, width/height/format at +A/+C/+E, texture data offset +1C, has-data
byte +20, and continuation offset +24. The document view observes data +108,
sprites/scripts/textures +118/+11C/+120, load state +124 and texture bytes
+12C. It is a partial view, not a recovered full manager layout. Texture
records are 20 bytes and sprites 72 bytes. Sprite setup copies the whole
record, divides rectangle coordinates by texture dimensions for UVs, and
divides rectangle extents by the incoming scale for width/height.

Texture creation uses the runtime at `0x4D0CD0`, D3D device at +8 and the
16-bit format-selection flag at +200. The observed format table at `0x49F998`
is `(0,21,25,23,20,26)` and bytes-per-pixel table at `0x49F9BC` is
`(4,4,2,2,3,2)`. These are independently read target bindings, not yet defined
or claimed as reconstructed data owners. The four D3DX call destinations
were checked through their FF25 import thunks against the named PE imports.
The log buffer is at `0x4B3300`, append helper at `0x463740`, and postload
trace format at `0x4A1F84` is `::postloadAnim : %d, %d\n`.

`ErrorLog.cpp` and its unaccepted dependency views remain provisional
TH12-derived support code. Their presence in exact caller graphs does not
establish their own implementation, layout or runtime correctness. Resource
loading was subsequently verified in its own complete graph, described below.
Unrelated TH12 document-manager offsets and the full-document size assertion
were deliberately omitted. None of these diagnostic links is a runnable game.

## Transparent-pixel frontier

`FixAnimationTextureTransparentPixels @ 0x45E050` owns 1,866 bytes: a
1,813-byte body, three alignment bytes, five 32-bit destinations at `0x45E768`,
and a 30-byte sparse index table at `0x45E77C`. The original analyzer omitted
the last 53 bytes. All table destinations are owned instruction starts, and
all index values select one of the five destinations. There are seven local
address fields. No exact credit has been given to this owner.

The original TH12 and TH125 bodies and tables agree outside those seven
address fields. Current source nevertheless differs: the helper-based
candidate uses a 0x4C frame versus target 0x44, with different accumulator
slots and case positions. Explicit ordinary locals reduce the frame but
still fail the complete comparison. Chained accumulator initialization and
struct/scalar scope variations did not close it. A8R3G3B2 alpha must be tested
as a byte before the packed ushort load; merely replacing it with a word
mask changes code generation. Private experiments are hypotheses only.

The actual TH125 direct callers are `0x45E890`, `0x45E930`, and the accepted
file-texture creator. `AnimationTextureUpload.cpp` recovers the first two as
unaccepted candidates; do not transplant TH12's different loading trio.
Their instruction differences currently reduce to stack-alignment/frame
choices: first upload is 140 versus target 147 bytes; region upload is 154
versus target 149. Target caller evidence identifies `0x41EA80` and `0x443290`
for the first, and `0x443290` for the second. Recover those real source
relationships before changing profiles or attempting further source shapes.

## Resource loading and archive decoding

`LoadResourceFile @ 0x463050` passes all 466 bytes and 36 address fields with
unknown disk/archive mode and output pointers retained by ordinary callers.
The smaller ANM-only graph had specialized it to 259 bytes because every
visible caller used disk mode; that emission was never accepted as an owner.
The full owner includes locking, both input modes, allocation failures and
every return. Its IAT bindings were checked against named PE imports.

Archive state is rooted at `0x4D9478`: entry pointer +0, count +4, diagnostic
filename +8 and virtual stream +C. Entries have 16-byte stride with name,
offset and unpacked size at +0/+4/+8. Resource loading preserves the target's
path behavior, including falling back to the original filename when the
forward-slash search fails after a backslash search. It records archive size
before allocation and ignores the archived-read return when returning its
allocated buffer, as the target does. These quirks are not corrected.

`ReadArchivedFile @ 0x44A190` passes 300 bytes and 12 address fields. The packed
size comes from the next entry's offset. Stream Read/Seek use virtual slots
+8/+18. The byte sum of the stored filename selects one of eight 12-byte
cipher records at `0x4AD210`; key/step/block size/limit are +0/+1/+4/+8.
Uncompressed data can use the supplied destination directly. Compressed data
calls the decoder at `0x44B0F0`; temporary-buffer release and all error paths
belong to the complete comparison.

`DecompressArchiveData @ 0x44B0F0` passes 472 bytes and four address fields.
The target uses a persistent 8 KiB window at `0x4CE900`, resets the cursor to
1, reads bits from the high bit downward, and encodes literals as eight bits.
Matches use a 13-bit offset and four-bit length plus three; offset zero ends
the stream, followed by consumption to a byte boundary. The source preserves
the target's fetch-before-bound-check order and optional output allocation.
The window and cipher table addresses are code bindings; no separate data
owner has been credited. Whole archive extraction and game runtime validation
remain separate work.

`ScatterXorBlocks @ 0x462E10` and `GatherXorBlocks @ 0x462F30` each pass
284 bytes and three address fields. Both preserve the target's partial-block,
odd-byte and limit handling, temporary copy, evolving byte key and two reverse
strided passes. Their complete caller graph retains both directions and all
six transform arguments. The target's AL key input and five stack arguments
come from LTCG optimization of ordinary declarations. `FindArchiveEntry @
0x44A300` passes all 53 bytes and its case-insensitive comparison call.

The six resource/archive owners add 1,859 compared bytes and 59 resolved
fields. Their independent primary-source cold contexts and all 48 focused
positive/negative controls pass. No original source TU partition, complete
archive object size or whole-game link has been inferred from those results.

## Replay compression tree

Six complete owners now pass: match search at `0x44B340` (416 bytes, 19 fields),
delete/splice/replace/predecessor at `0x44B4E0` / `0x44B530` / `0x44B580` /
`0x44B610` (79/80/134/49 bytes, 33 fields together), and reset at `0x44B300`
(52 bytes, four fields). This adds 810 bytes and 56 bindings. The five linked
owners pass 40 focused positive/negative controls. All four tree operations
share one primary-TU cold context; reset also passes its complete normal COFF
comparison. The declared profiles do not prove the original TU partition.

`ReplayCompression.hpp` records the shared 12-byte parent/left/right node view.
The node base is `0x4B68F0`; root at `0x4CE8F8` is the right field of sentinel
node 8192, not independent storage. The shared 8 KiB window is at `0x4CE900`,
four bytes after the 8193-node view. Reset clears the window with `memset @
0x475B00`, then walks all node fields with the target's signed address limit.
It clears the root through its node alias. `ArchiveDecompress.cpp` already
provides the single window definition; future data definitions must preserve
the node/root alias, adjacency and shared encoder/decoder state. Separate data
ownership and a runnable link remain unproved.

Search skips position zero, compares up to 18 wrapped bytes, keeps ties with
`>=`, and replaces an existing node for a full-length match. Otherwise it
descends by the signed byte difference and inserts at an empty child link.
Delete takes the rightmost predecessor in the left subtree when both children
exist. Splice and replacement preserve writes to node zero's parent; adding
null-child guards would change native behavior. Delete's final JMP is an
owned tail transfer to replacement, not an omitted return or shared body.

## Replay encoder frontier

`CompressReplayData @ 0x44ADD0` is a reviewed 795-byte owner with 240
instructions, two returns and 27 independently decoded external address
fields. `ReplayCompressionEncoder.cpp` is a single canonical candidate and
an ordinary supporting caller for the accepted tree/search graph. It is not
accepted itself: the current complete PDB contribution is 793 bytes and the
strict oracle rejects its size. Equal-length earlier 795-byte candidates
also differed in complete byte replay; owner length alone is insufficient.

TH095's `Compress.cpp` supports the LZSS token/data-flow hypothesis: separate
the saved next-match length from this token's dictionary-copy count, set the
latter to one for literals, and assign it after writing a match token. No TH095
VC7.1 profile, backing-name macros or variable-order pragmas were copied.
Moving input-cursor initialization before reset agrees with target load
ordering. Shared versus scoped bit iterators and ordinary local declarations
did not close the current allocation differences. A counted/nonzero countdown
variant emitted 783 bytes; the branch-specific copy count emits 793. Compiling
reset as a normal support object instead of LTCG also leaves the encoder at
793 bytes. Do not repeat those tests without new evidence.

Target callers are `0x43BFC0` (1,727 provisional bytes), with a call at
`0x43C30C`, and `0x43D550` (1,440 provisional bytes), with calls at `0x43D85D`
and `0x43D9B2`. Those starts and call sites were checked by decoding from each
inventory owner. Their Ghidra source hypotheses are private. Recover real
caller/source relationships or the remaining live-variable differences before
another source-shape experiment. No encoder bytes have entered the exact ledger.
The second caller contains `bestshot/bs2_sp_%d.dat` and compresses captured
pixel bytes plus a later serialized block. This makes it a camera-persistence
lead as well as an encoder-context lead; the reconstruction's current replay
name does not imply replay-exclusive use.


## Best-shot persistence

Five complete owners pass independent primary-TU cold replays: write-open at
`0x4633F0` (180 bytes, 17 fields), write at `0x463570` (88, eight), write-close
at `0x463620` (49, six), best-shot release at `0x42B7D0` (90, two), and aligned
word checksum at `0x464030` (77, no fields). They add 484 bytes and 33 bindings;
all 36 focused positive/negative comparator controls pass. The ordinary save
caller retains the target's out-of-line photo writes and inline score writes.
The diagnostic contexts are sufficient compiler recipes, not evidence of the
original TU partition or exact CRT header version. Their `/Oi-` and empty
`_CRTNOALIAS` / `_CRTRESTRICT` definitions model unknown memory effects at CRT
calls without changing tool payloads. The unreviewed read-open source carries
no exact credit.

`BestShotData.hpp` records independently observed partial views. The score
manager holds its file-header pointer at zero, profile at `+8` (0x474 bytes),
280 scene records at `+0x47C` (0x48 stride), and 280 best-shot records at
`+0x533C` (0xF4 stride). Best-shot width/height are at `+0xC/+0xE`, byte
width at `+5` (two or four), half dimensions at `+0x18/+0x1A`, checksum at `+0x90`, comment
at `+0x94` (0x50 bytes), pending-save flag at `+0xE4`, photo index at `+0xE8`,
and owned raw/pixel pointers at `+0xEC/+0xF0`. Release frees both pointers,
zeros them and clears both bytes at `+0xE4/+0xE5`. Meanings of unused fields
remain opaque; TH095's names were not promoted into TH125 facts.

`SaveBestShotData @ 0x43D550` has a complete 1,440-byte target and a nonexact
source candidate. It conditionally reads back captured pixels, copies
capture metadata into a scene score, repairs transparent edges, sets half
width/height fields, computes checksums, and writes the best-shot header,
comment and compressed pixels. The edge operation is not image resizing.
Paths distinguish `bs_`/`bs2_`, EX group 12 and SP group 13. It then serializes
valid scene records plus the profile, compresses them, applies GatherXorBlocks
with key/step/block `0xAC/0x35/0x10`, and writes `scoreth125.dat`. The original
open-failure path leaks its temporary buffers and leaves the changed working
directory; the candidate preserves that behavior. Negative photo indices
still reach the metric reads before the later edge-repair guard.

`CaptureBestShotPixels @ 0x433A50` has a complete 350-byte target; its candidate
currently emits 351 bytes. It allocates width*height*bytesPerPixel, locks an
animation texture surface, copies rows using the D3D pitch, then unlocks and
releases it. The real caller `0x430AD0` passes the texture index in EAX and a
live camera on the stack. Explicit texture/surface locals and conservative
CRT effects recover most data flow, but source has a 12-byte local frame
versus target 16 and different entry allocation. An eight-byte-aligned caller
probe and `/Zi` did not close that gap. Do not add padding or fictional ABI
arguments to force it.

`FixBestShotEdges @ 0x43E2C0` has a complete 809-byte target and an unaccepted
863-byte candidate. It reads from a pixel snapshot, spreads alpha into fully
transparent pixels from four neighbors, and averages neighbor colors for
alpha 254. The lower-neighbor alpha test in the latter branch uses width,
while its RGB address uses stride; retain and recheck this native distinction.
Neither these two helpers nor the save/encoder candidates have exact credit.
The real save graph, debug-information profile and ordinary fastcall encoder
declaration all leave the encoder at 793 bytes. A forced-inline tree-delete
helper also restores only 793; an ordinary inline helper stays out of line.


The capture timestamp is now independently identified: `0x431723` calls the
CRT `_time64 @ 0x46C594` with `camera + 0xA88 + photoIndex*0xEC + 0x1C`.
The CRT reads GetSystemTimeAsFileTime and writes both low/high result words.
The paired writes into scene-record `+0x2C/+0x30` therefore preserve a 64-bit
timestamp, represented with four-byte alignment. The other copied DWORD at
capture `+0x2C` / scene `+0x3C` remains semantically unresolved.

Repeated indexed access, the complete checksum expression and native scene
serialization loops now produce a 1,440-byte save candidate. The target has
72 independently decoded address fields; source has 70 and fails the strict
exhaustive-field check. Target reloads character/current-scene indices after
the first metadata write; source still reuses its scene address. Equal owner
length is not acceptance. Ordinary same-TU and cross-TU scene getters, a
four-byte memcpy and its intrinsic form did not recover the native reloads.
The separate getter remained a call; the memcpy form adds a real call under
`/Oi-`. These are rejected diagnostics, not additional canonical candidates.

Keep `probes/byte-cipher-context.cpp` in the storage recipes: without the
existing dynamic transform caller, LTCG removes GatherXorBlocks' constant
key/step/block inputs from the save path. Retaining it restores the native
six-argument relationship. This does not prove the original caller/TU graph.
Declaring readback as an ordinary camera member also leaves it at 351 bytes;
no fictional parameters or stack padding were introduced. The best-shot
storage/checksum exact owners were cold-replayed again after these changes.


## Photo-file loading and preview

`PhotoFileHeaderView` now separates the shared 0x94-byte serialized prefix
from both runtime record types. Native capture copies exactly this prefix to
the selected best shot; saving writes it before the 0x50-byte comment. The
byte at `+5` is bytes per pixel, not an RGB component count: the preview
selects A8R8G8B8 (21) for four bytes and A4R4G4B4 (26) otherwise. Capture
initialization selects two or four from its animation texture's byte width.
The byte at best-shot `+0xE5` is named `pixelsValidated`: release clears it,
successful file validation sets it, and preview upload tests it.

`LoadBestShotData @ 0x43DAF0` is a complete 720-byte owner with 29 independently
bound fields. Its current source emits 705 bytes and is not exact. It maps
(group, scene) through the table at `0x4B0A9C`, releases the existing buffers,
and uses the same six path forms as saving. Missing files clear the scene's
photo metric and 64-bit timestamp. A present file supplies the 0x94-byte
header, 0x50-byte comment and LZSS payload. Validation requires format code 5
and matching photo/scene checksums. The photo sum includes the stored header
checksum, then subtracts that value before comparison. Invalid data leaves
owned buffers available for the next release; it does not gain new cleanup
or early bounds checks. Every path after entering the save directory restores
the return directory; the initial zero-timestamp rejection does not change it.

`UploadBestShotPixels @ 0x43DDC0` has a complete 207-byte comparison with three
bound fields. Its current source also emits 207, but 13 bytes differ, all due
to the four-byte local-frame difference and derived stack offsets. Native has
24 local bytes, source 20; integer instructions and register choices now
agree. The function gets surface zero of texture slot one, conditionally
uploads validated pixels with a shared RECT and filter 2, then releases the
surface. Its initial metadata uses a saved manager pointer, while pixel data
uses the reloaded global manager. `/arch:SSE2` and `/EHsc` do not change the
remaining mismatch. A real texture-slot argument specialized to one, and an
ordinary manager member declaration, also leave that frame gap. Grouping real
locals into a state object instead introduces an aligned EBP frame and extra
stores (226 bytes); that rejected experiment was removed. No padding or
fictional parameters were retained. Ordinary cdecl capture emits a plain RET
and 349 bytes, which rejects the target's RET 4.

A diagnostic that exposes both global-index addresses restores the save
function's two index reloads, but emits 1456 bytes and an extra camera-pointer
load. Direct address references were not found in the bounded code/data scan;
the diagnostic is not a recovered original caller. Direct index-write probes
leave the canonical save at 1440 bytes and 70 fields. A raw integer metric view
also failed and was discarded. Keep the canonical typed accesses and recover
actual source relationships instead of repeating local/ABI matrices.

## Packaged score sample

The operator archive's `全开档/scoreth125.dat` is 7511 bytes, SHA-256
`90992e9d05a7c273928d168b75e4a09eea05f844f5c627bd474fa45994a64778`.
A private bounded reader applies the recovered scatter cipher and LZSS
algorithm: the `T125` header describes 7487 packed bytes and 16692 decoded
bytes. The result has 216 SC records of 0x48 bytes plus one ST profile of
0x474 bytes. All 217 record checksums pass. Each character has 108 records;
both index sets exactly match the EXE's scene definitions.

The 14 observed group pointers reference 0x74-stride records with
(index, group, scene) equal to `(group*10+scene, group, scene)`. Their counts
are 6,6,8,7,8,8,7,8,8,8,8,8,9,9. This explains the sparse 140-slot bank per
character and maximum valid index 138. Three inter-group DWORDs are nonzero
and remain untyped; do not assume one contiguous packed definition array.
This is sample-format validation, not a native runtime or byte-exact claim.
The original save and decoded data stay private under `.analysis/`.

## Omitted scene asset worker

Following the loader reference at `0x44623B` recovered an owner absent from
the bootstrap inventory: `ProcessSceneAssetQueue @ 0x445FF0..0x446622`, 1587
bytes. All 364 instructions, 64 local branch destinations and its sole return
were checked; padding precedes the next owner. A read-only Ghidra session
created the function in memory, decompiled the complete extent, and explicitly
discarded project changes. Inventory and boundary records retain it. The
complete source candidate is now `src/SceneAssets.cpp`; it remains nonexact.

The worker reads a queued group/scene/character code, calls the photo loader,
publishes a ready-scene code and loads face/mission assets under runtime
critical sections. The loader's actual direct caller had been missed by
linear scans limited to inventory rows. Preview upload is called at
`0x443624` inside `0x443290`. This worker and the real preview consumer are
stronger next source-graph leads than synthetic caller experiments. TH095's
scene-asset worker and preview supply algorithm leads; its VC7.1 allocator
padding and local-name tricks were not copied.

The partial TH125 scene view has flags at 0x65E0, 16-slot queues with count
at +0x40 and capacity at +0x44, photo requests/evictions at 0x65EC/0x6634,
and completed photo codes at 0x6680. Four data/size queues start at 0x66C8,
followed by mission requests at 0x67E8/0x6830 and completed missions at
0x6878. Face requests are a distinct three-element queue at 0x68C0; its
count is at 0x68CC, completed count at 0x68DC, data at 0x68E0 and sizes at
0x68EC. These are observed offsets, not a recovered allocation size.

Work priority is faces, photos, then mission images. An idle pass sleeps
one millisecond; publication waits sleep ten. Lock index four uses critical
section 0x4D1540 and byte depth 0x4D1604. Constant-index calls inline, while
mission publication calls the generic runtime lock helpers. Stop checks use
runtime flags 0x180, scene flags 0x20 and runtime +0x7FC; exit writes one
there before clearing +0x800. The source orders these two writes explicitly;
this does not establish an atomic pair or a join protocol.

Preserve the unusual paths: a failed face load still advances its completed
count; photo eviction runs even when its queue is empty; cancellation breaks
a publication wait but still publishes the pending result. A successful photo
publishes `(character % 255) * 1000 + scene.index`, and failure publishes -1.
Positive missions load a second image numbered request+100. Negative missions
publish zero secondary data/size using the word-push helper. Both mission
request queues are consumed even if the primary image fails to load.

`SceneAssetQueue.cpp` retains the three actual out-of-line operations. Pop
shifts all fifteen following slots and leaves the last slot unchanged, even
when removing the sole item. Empty pop returns zero; full push returns -1;
successful push returns the new count. Pointer and word push have identical
native bodies but distinct call targets. The ready-photo push is inlined in
the worker. Do not replace these with a library container that changes these
observable edge cases.

The complete worker target has 111 independently bound address fields.
Its source now has the native 0x114-byte local frame, but remaining differences
include signed remainder strength reduction versus native IDIV, branch-tail
sharing, register allocation and completion-store/cookie scheduling. A primary
`/Os` experiment outlined much of the body and was rejected. Inline and
separate-translation-unit constant-divisor helpers still strength-reduced the
remainder; neither was retained. Generic lock helpers are also nonexact (one
commuted SIB byte in an earlier 37-byte candidate). No padding, register ABI
changes, masked acceptance or shortened owner is used.

## Scene preview consumer and animation interrupts

`ConsumeSceneAssets @ 0x443290..0x4437A9` is a complete 1306-byte owner:
355 decoded instructions, 55 internal branches, four RET 4 paths, and INT3
padding after the last return. All 51 address fields have independent target
bindings in `.analysis/consume-scene-assets-unit.json`. The complete source
candidate is `ScenePreview.cpp`; it has no exact credit.

The consumer prioritizes completed faces, then missions, then photos. Each
pass consumes one item and returns one, or returns zero when idle. Only a
queue containing exactly one item uploads; earlier completed items are freed
and discarded. Faces upload to texture three with format one and preload it.
Nonnegative missions upload both images to texture two, overlaying the second
starting at row 32; negative missions upload only the primary image. Both
paths consume all five mission/data/size queues. These are observed TH125
paths, not copies of TH095's larger combined menu-update function.

Face data and sizes are shifted together under lock four. Its unlock calls
the generic runtime helper; mission/photo unlocks inline. The face buffer is
freed before locking. When the last face/mission is consumed, animation IDs
at +0xF4C/+0xF48 receive immediate interrupt four. The shared scene view now
exposes the document at +0x10, selected scene index at +0xE9C and the observed
animation-ID prefix at +0xEA0 through index 0x6A; all previous offsets remain
unchanged. The complete ID-array and scene-object extents remain open.

For the last photo, native code clears prior detail animations before testing
the completion code. Failure sends immediate interrupt three. Success splits
the code into character/scene using division/remainder by 1000, uploads texture
one, sets comment animation interrupt one, creates script 0x6A on layer 0x17,
draws its stored comment using color 0x008FDFEF, then sends preview interrupt
two. Flag 0x40 draws metrics at (396,96,0), using the queued character and the
view's selected scene index. The native comment is the variadic format string;
the candidate preserves that call rather than inserting a format conversion.
`GetBestShotRecord @ 0x43D1A0` confirms the 140-slot banks and 0xF4 stride.
`SceneAnimation.cpp` retains the real script/ID helper at 0x4400E0; its document
creation callee accepts a nullable position and remains unreconstructed.

`AnimationVmLookup.cpp` and `AnimationVmInterrupt.cpp` implement the real
lookup and both interrupt dispatch paths. Lookup rejects ID zero and searches
manager lists at +0x88D6C0 and +0x88D6C8. A VM's child-chain next/previous is
`+0x14/+0x18`; the older source label `childInterruptMode` is provisional.
Its pending short interrupt is +0x3CC and callback +0x49C. Indirect native
callback calls establish VM in ECX and sign-extended interrupt in EDX, matching
the ordinary fastcall callback type. Dispatch invokes the callback before
storing the interrupt, and propagates along the child chain when previous is zero.
The immediate variant also advances each VM. The interpreter at 0x454430,
document creation and photo-detail presentation remain external native
dependencies; the text pipeline is now authored below. There is no runnable
product closure.

Ghidra reports 34 callers of interrupt setting and nine of immediate dispatch.
Dynamic compile-only probes preserve varying interrupt codes, manager pointers
and script indices. With only the preview caller, LTCG wrongly specializes
interrupt one, the global manager and script 0x6A. Free-function/member lookup
forms generated the same body; no artificial parameters or forced register
conventions were retained. Initial consumer builds emitted 1301 bytes/51 fields
without runtime definitions and 1293/50 with over-specialized dependencies.
Neither passed. Supplying the real photo consumer still leaves upload's full
207-byte body with the same 13 frame/stack-offset differences (20-byte local
frame versus native 24); changing the caller alone did not solve it.
The consumer keeps the primary queue reference across freeing and popping
and places the idle photo return after its positive branch. With the complete
text/resource graph, the handoff cold result is 1281 bytes/51 fields against
1306/51; it remains rejected, with local frame 12 versus 16 and different
callee argument placement/branch scheduling. The
native consumer strength-reduces division by 1000 using 0x10624DD3, while the
worker uses IDIV for 255. Constant-division behavior is therefore not uniformly
disabled across this target; recover the local source/link context instead of
assuming a global optimization switch will fix the worker.

## Right-aligned sprite text

The former provisional centered-text declaration at `0x45F950` is actually
right-aligned sprite text. All 225 bytes (68 instructions, three branches)
are reviewed, including the unsigned half-advance calculation and its emitted
float-conversion branch. `AnimationVmText.cpp` uses a 128-byte variadic buffer,
default height 17, VM byte +0x4A4, sprite pointer +0x3FC, solid-text bit four
of +0x488 and visible bit zero of +0x484. Its x coordinate is sprite width
minus `((height-1)*byteLength)>>1`. Font and spacing are genuine inputs, not
the formerly guessed x/y offsets. TH12 supplies the closest source algorithm;
TH125's VM offsets are eight bytes higher and the solid bit differs.

`SpriteText.cpp` and `TextSurfaceRendering.cpp` implement complete native
owners at 0x45F800 (173), 0x44D040 (631) and 0x44D2C0 (523). Height at most
zero defaults to 17; positive heights through eight return without drawing.
Sprite RECT coordinates truncate through the ordinary float-to-int helper.
Both GDI paths clamp height to 17. Outlined text draws four shadow offsets
and a foreground pass. Solid text fills the workspace's 16-bit color first.
TH125's solid path supports the same double-byte spacing loop and y=2 as
the outlined foreground; TH12's solid implementation lacks that spacing path
and uses y=0. Preserve this real version difference.

The partial workspace at 0x4B3180 has format/width/height/imageBytes/pitch/DC/
pixels at +0x100/+0x104/+0x108/+0x10C/+0x110/+0x114/+0x120. Four independently
located HFONT globals retain numbered source aliases. Initialization now
identifies fonts zero/two as MS Gothic and one/default as MS Mincho, using the
original CP932 face-name strings. Upload uses level zero, filter four, a source width of twice the
destination width plus 22 capped to 1024, and height twice the glyph height
plus two. It preserves unchecked GDI/D3D results and restores the selected
font twice. Source font selection and upload helpers inline into each owner;
the target has no helper calls at those sites.

`TextSurfacePixels.cpp` implements alpha inversion at 0x44C600 (165) and
transparent-neighbor coloring at 0x44C290 (872). Inversion handles formats
21/25/26; coloring handles 21/26 and leaves alpha unchanged. Four opaque
neighbors contribute averaged RGB. The 16-bit coloring branch additionally
halves the averaged channels; the one-bit inversion clears the whole pixel
when its resulting alpha is zero. These observed behaviors were retained.

A private native differential harness passed 864 comparisons of both return
values and complete guarded buffers, covering formats 21/25/26/99, widths
0/1/2/7, heights 1/2/5, several row counts and random/zero/opaque patterns.
The original EXE has no relocations. The harness maps its unchanged image,
executes only these two call-free, locally branching owners, and supplies their
absolute workspace inside a harness-owned buffer. No game entry point or GDI
function runs, and no code is patched. Initial preferred-base/workspace mapping
attempts stopped before calling the functions. Padded fixtures require matching
front guards: the horizontal cursor advances by width, while vertical reads
use pitch. The original file hash was reverified after the successful run.
Reproduce with `.analysis/run-text-pixels-runtime.py`; the source, log and
input/artifact hashes are `.analysis/text-pixels-runtime.cpp`,
`text-pixels-runtime.log` and `text-pixels-runtime-proof.json`. This proves the
bounded pixel fixtures, not whole-game runtime fidelity or byte exactness.

All six target descriptors are independently decoded in
`.analysis/text-pipeline-target-units.json`. Current target/source sizes are
225/225, 173/169, 631/637, 523/512, 165/152 and 872/847 respectively. The text
owner still fails exhaustive field positions: its float constant/conversion
are at 154/161 versus source 141/148, despite six fields on both sides. The
others also remain unaccepted. A logical argument-order/branch-order experiment
did not fix the text owner and was removed; do not infer original signatures
from private LTCG stack order. The complete consumer with the real variadic
method emits 1281 bytes/51 fields versus 1306/51. These rendering candidates
have no exact credit; the separate lifecycle family below is now exact.


## Positioned and centered text

`FormatText @ 0x45F8B0..0x45F943` is the reviewed 148-byte positioned formatter
(40 instructions, no branches). It passes the VM's raw text-height byte to
the renderer, which supplies the default for zero. Its x coordinate is an
explicit input. Height is captured before `vsprintf`, matching the observed
read order even if formatting aliases VM storage. With that correction the
complete source emits 148 bytes and four fields, but still differs at 52 byte
positions; it is not exact. Right-aligned/centered sizes remain 225/213 with
six/five fields and their field-position mismatches remain.

`FormatCenteredText @ 0x45FA40..0x45FB14` was omitted from the initial inventory.
Its full 213 bytes contain 66 instructions and two local branches, followed
by eleven INT3 bytes before 0x45FB20. A read-only recovery created the function
in memory, asserted this complete extent and discarded analyzer changes.
It defaults height to 17, truncates sprite width to int, divides that signed
integer by two, then subtracts the unsigned quarter advance
`((height-1)*byteLength)>>2`. This differs from right alignment's float
subtraction followed by truncation. All three methods use 128-byte variadic
buffers and set the visible bit after the renderer call.

The centered candidate emits 213 bytes with five fields but fails their exact
positions. Supplying these real additional callers did not fix the existing
right-aligned method's field schedule. All three have independently bound
contracts in `.analysis/format-family-target-units.json`; none is exact.

## Exact text-resource lifecycle and data

`ReleaseTextSurface @ 0x44BF90`, `CreateTextSurface @ 0x44C020`, and
`InitializeTextResources @ 0x44CEB0` pass complete independent cold primary-TU
comparisons: 105/396/346 bytes and 14/18/24 resolved fields. All 24 focused
positive/negative controls pass. Source is `TextSurface.cpp`, `TextResources.cpp`
and `TextSurfaceData.cpp`. This adds 847 exact bytes and 56 fields; the total
is 45 owners, 10382 bytes and 337 fields. Whole-product closure remains open.

Creation first releases the old DC/bitmap, searches the six-format table plus
sentinel, builds a 108-byte BITMAPV4HEADER, and creates a 1024 by -65 top-down
DIB. Its published height and cleared byte count use 64 rows. Format 22/24 uses
BI_RGB; the others use the observed bit masks. Release only clears the known
fields when the DC is nonzero and leaves pitch/imageBytes unchanged. Preserve
the unchecked DC/selection results and the unsupported-format sentinel path.

Initialization tries A4R4G4B4 then A8R8G8B8, fills the 256-byte noise prefix,
and creates four SHIFTJIS fonts: MS Gothic 32/normal, MS Mincho 32/semibold,
MS Gothic 15/bold and MS Mincho 15/bold. The RNG state is at 0x4D091C, with a
16-bit seed and count at +4. Its inline XOR/subtract/rotate operation uses
critical-section index ten when runtime flag 0x8000 is set. The source retains
the post-unlock seed reload. Font destruction belongs to other unreconstructed
shutdown code; releasing the DIB does not delete the fonts.

The data provider compiles as normal COFF in these accepted recipes. Making
it LTCG specialized the creator to 381 bytes; normal data initially produced
392. Preserving pixel/byte-count lifetimes before publishing the previous
bitmap/format recovers the full 396-byte owner. This is a sufficient compiler
context, not proof of the original TU partition. The initialized workspace
prefix, format table, CP932 names, RNG and font zero-initialized storage match
nine target spans totaling 508 bytes. Original complete data ownership and
product address placement remain separate questions.

After the shared header changed, the isolated native pixel test was rebuilt
and all 864 comparisons passed again. `.analysis/text-pixels-runtime-proof.json`
binds the current source, header, harness, log and artifacts. No GDI or game
entry point was exercised by this test. Accepted lifecycle logs are
`.analysis/text-resource-cold-acceptance.log` and
`.analysis/text-resource-oracle-controls.log`; the data check is
`.analysis/text-surface-data-comparison.json`.

## Document animation creation frontier

`AnimationCreation.cpp` authors the complete 386-byte owner at `0x4607A0`.
It locks runtime section nine, increments document +0x130, allocates a VM,
conditionally assigns layer +0x20, sets flags2 bit one and assigns position
at +0x438. Flag one adds double-precision offsets 128 then 192 to x and 16
to y. A missing position is zeroed only when flag eight is clear; the other
paths retain the target's unchecked pointer use. Flag eight selects the
positioned initializer. Flags two/four select prepend/secondary registration;
secondary creation clears flags2 bits six/seven after registration.
Creation and registration now return a four-byte `AnimationVmId` by value.
This expresses the observed result-buffer use through VC9's ordinary class
return mechanism; the former explicit primitive-output arguments are gone.
The nominal original class remains a hypothesis. No private register ABI is
declared in source, and the real `CreateSceneAnimation` caller uses this API.

`AnimationVmRegistration.cpp` authors all four complete list owners at
`0x460450/0x4604D0/0x460550/0x4605D0` (123/118/123/118 bytes). The embedded
node is at VM +4, with next/previous at +8/+C. Manager head/tail pairs are
+0x88D6C0/+0x88D6C4 and +0x88D6C8/+0x88D6CC; the ID counter is +0x89730C.
These are separate partial views; the VM allocator's full 0x4BC-byte layout
and manager ownership remain open. Registration skips ID zero, stores the VM
ID and reloads the counter for the output, retaining possible alias effects.

All five extents, local branches, returns and following INT3 gaps were reviewed
against the pinned target. No switch tables or EH actions occur in these
owners. The creation candidate remains 390 bytes with 18 resolved fields and
143 differing or missing bytes. Both append registrations now match all 123
bytes and their one global field, as described below. Each prepend candidate
is 100 bytes against target 118, with its one field resolved but 80 differing
or missing bytes: it loses the target's next-node check and chooses different
private registers. The graph now includes
the real pool allocator, constructor and reset. The interpreter and other
unresolved diagnostic anchors still prevent running this linked image.

`AnimationVmInitialize.cpp` supplies the real initializers at `0x453A50` and
`0x453B60` (270/298 complete bytes, five fields each). Invalid script pointers
or busy documents clear all 0x4BC VM bytes. Otherwise they reset the VM,
publish document/script indices and pointers, initialize the script timer,
clear visibility and execute the interpreter once. The normal initializer
then resets x/y scale to one; the positioned initializer instead copies the
input into origin +0x42C before execution and retains script-written scale.
Both update manager +0xA0 and transition flags2 mode 0x80 to 0x40 only when
that mode remains after execution. The common setup is explicitly inlined
because the target contains it within both complete owners, with no helper
call. Their cold candidates are 257/286 bytes with all five fields resolved
but 242/279 differing or missing bytes. Frames and private calls remain open.

The expanded graph reproduces creation's first 234 bytes, including all
position paths, after resolving its address fields; the full owner still
fails. Do not truncate the comparison at this prefix. Initializer argument
forwarding, registration and the lock epilogue remain different. Fresh
read-only recovery confirms reset `0x402F50` preserves layer and position
across clearing the VM; its 342-byte body and constructor hypothesis are
retained in `.analysis/animation-vm-reset.c` and `owner-00402f50.asm`.

`AnimationVmReset.cpp` now authors that full reset owner. It restores six
unit-valued float fields, an identity matrix at +0x304, the +0x3C4 sentinel,
low flags word, script timer, ten duration fields and both embedded nodes.
Opaque regions remain opaque; the duration names and other unreviewed field
meanings remain provisional. The source emits 342 bytes with its one
memset field resolved. Ordinary inlined node `Reset` operations, alongside
the timer/tween clears, recover the complete target store schedule: all 342
bytes now agree. Independent primary-TU cold acceptance is described below.

The isolated VC9 runtime fixture passed 3072 complete guarded-buffer comparisons
against the unchanged original reset and constructor, 1536 cases each, using
their reviewed scalar memset path.
It covers eight initial patterns, six layers, eight coordinate bit patterns
(including signed zero, infinities and NaNs) and four word-aligned positions.
Both implementations operate on the same fixture address in successive runs,
so self-pointers compare without normalization. The original image is mapped
read-only; its memset dispatch flag is supplied in harness-owned zero-filled
storage. Preferred-base and allocation attempts stopped at layout checks
before target execution. No imports, alternate CRT path or game entry point
execute from the target. Reproduce with
`.analysis/run-animation-vm-reset-runtime.py`; hashes and output are in
`.analysis/animation-vm-reset-runtime-proof.json`. This is bounded behavior
evidence, not byte equality or whole-game execution.

`AnimationVmPool.cpp` authors the complete 200-byte allocator at `0x461570`.
Target pool slots start at manager +0xBC with 4096 entries of 0x4BC bytes;
occupancy bytes and signed cursor are at +0x4BC0BC/+0x4BD0BC. A free first
slot is marked without reset. Otherwise it advances modulo 4096 and either
resets/marks the second slot or constructs a heap VM and resets it. The final
cursor advance occurs on every path. The heap-null path still calls reset
with null, matching the unchecked original. Expressing both occupied-slot
branches positively recovers the target's branch order and three separate
reset calls. The former 190-byte candidate still missed the target's EBP/ESI
pointer lifetimes. A member-reset form and an explicit nonthrowing constructor
did not fix that gap and were discarded. Recovering the real array-owner
callbacks below reproduces all 200 bytes and six fields under ordinary
`/EHsc /GL`, including heap/null paths. Independent primary-TU cold replay
and eight linked oracle controls pass. No register or exception-contract
annotations are needed.

A separate native fixture passes 90 complete guarded-pool comparisons of the
first/second free-slot paths, including returned pointers and every byte of
the 0x4BD0C0-byte pool view plus guards. It covers three initial patterns,
cursors 0/1/17/4094/4095, three layers and both free-slot positions. The source
and original operate on the same pool address in successive runs; pointer
fields are not normalized. Target manager and scalar-memset dispatch globals
reside in fixture-owned storage. The first-two-slot precondition excludes heap
allocation, construction, target imports and game entry. Heap-path behavior
remains untested. Reproduce with `.analysis/run-animation-vm-pool-runtime.py`;
source/artifact hashes and output are `.analysis/animation-vm-pool-runtime-proof.json`.

## Exact VM lifecycle

`AppendActiveAnimation @ 0x460450` and `AppendSecondaryAnimation @ 0x460550`
pass independent primary-TU cold comparisons: 123 bytes and one resolved
manager-pointer field each. The ID counter at +0x89730C now uses the same
four-byte value wrapper as the return type, with ordinary increment and zero
test operations. This retains the native reread/second-increment sequence
when wraparound reaches zero. The two list views preserve the independently
observed head/tail offsets. Registration retains the target's owner/next/
previous initialization order. No private register annotations are used.
The nominal original ID/list types remain hypotheses.

All eight affected accepted units were cold-replayed after adding the removal
fields below. Seven linked units pass 56 positive/negative controls; the
constructor passes nine COFF controls. Results are
`.analysis/animation-vm-removal-family-cold-acceptance.log` and
`.analysis/animation-vm-removal-family-oracle-controls.log`.

The four original registration entries also pass 360 complete guarded native
comparisons against compiled source. These cover three byte patterns, five
list shapes, six counter values including 0x7FFFFFFF/0x80000000/0xFFFFFFFF,
and all active/secondary append/prepend operations. The full 0x897310-byte
manager prefix, five VMs and guards compare without pointer normalization;
the inactive list is checked too. Both implementations operate on the same
fixture addresses in successive runs. Target code has no calls or imports
and its entry point does not execute. Reproduce with
`.analysis/run-animation-registration-runtime.py`; hashes and output are
`.analysis/animation-registration-runtime-proof.json`. Prepend has behavior
evidence but no exact credit.

`AnimationVmConstruct.cpp` matches all 110 bytes at `0x403240` under normal
VC9 COFF `/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc`. The sole relocation at +89
resolves to the original memset at `0x475B00`. An official cold
`--unit construct-animation-vm` replay and nine focused positive/negative
controls pass, including wrong call destination, missing/misbound relocation,
wrong extent/entry and wrong target identity.

The constructor first clears bit zero of twelve timer flag words, then zeroes
all 0x4BC bytes and sets sprite index +0x3EC to -1. These pre-memset member
actions are retained through ordinary timer constructors, including ten
opaque tween payloads and the event timer at +0x3D0. No credit is assigned to
the small generated helper constructors. Payload meanings and the nominal VM
class remain open. The normal COFF owner does not establish the original TU
partition: the earlier all-`/GL` variant was 106 bytes and used a private
ESI input, whereas the target constructor takes ordinary ECX and preserves ESI.
The real array owner passes constructor/destructor addresses to the compiler's
array-construction helper. That address escape preserves the standard callback
ABI naturally: the all-LTCG creation/reset/pool graphs now also emit the full
110-byte constructor. The separate COFF acceptance remains valid; neither
recipe establishes the original TU partition.

`ResetCreatedAnimationVm @ 0x402F50` passes an independent primary-TU cold
`--unit reset-animation-vm` replay: 342 bytes, one resolved memset field at
+45, and eight focused linked oracle controls. The constructor was also
replayed after the shared view changed. The runtime fixture was rebuilt
and all 3072 lifecycle cases pass against current source. The current reset/pool
recipes include the real array owner and use one all-LTCG `/EHsc` profile,
replacing the earlier normal-constructor/pool-without-EH workaround. That
underspecified graph had produced a spurious 251-byte EH pool candidate.

`AnimationVmArrayOwner.cpp @ 0x4033B0` passes its complete independent cold
186-byte comparison with nine fields, including its compiler-generated EH
handler. The physical view has seven timer member initializers, eight VMs at
+0x1CC, three VMs at +0x27D4, and a 0x377C-byte final clear followed by flags
bit one. Its nominal gameplay type and opaque fields remain open.

The EH review resolves and compares all 27 bytes of the cleanup funclet,
27 bytes of its security-check/frame-handler thunk, and 44 bytes of FuncInfo
and unwind-map data. The sole unwind state destroys the first eight VMs when
construction of the second array fails; partial second-array cleanup belongs
to the runtime iterator. No EH action was omitted. These 98 auxiliary bytes
receive no additional ledger credit. `AnimationVmDestroy.cpp` supplies the
34-byte callback at `0x403140`, conditionally freeing owned buffer +0x480 and
clearing it; it also matches in context and receives no separate credit.

The next gap contains six INT3 bytes, a previously omitted eight-byte flag
initializer at `0x403470`, then eight INT3 bytes. Its complete AND/RET body is
recorded separately in inventory/boundaries, with no source or exact credit.
The inventory now has 2035 rows. Accepted coverage is 70 owners, 16816 bytes
and 561 resolved fields, including the task/thread family below. VM heap,
array-owner and collection-release runtime execution remain unverified;
the bounded 3072 lifecycle, 90 free-slot, 360 registration and 720 removal cases pass.

Reset acceptance and controls are `.analysis/animation-vm-reset-cold-acceptance.log`,
`.analysis/exact/reset-animation-vm.json` and
`.analysis/animation-vm-reset-oracle-controls.log`. Use the official targeted
replay and `scripts/test-linked-oracle.py --unit reset-animation-vm` to reproduce.
Current four-unit cold results and all 24 linked controls are in
`.analysis/vm-creation-family-cold-acceptance.log` and
`.analysis/vm-creation-family-oracle-controls.log`. The array EH closure is
`.analysis/animation-vm-array-eh-comparison.json`; reproduce its strict resolved
comparison with `.analysis/check-animation-vm-array-owner.py`.

Acceptance and controls are retained in
`.analysis/animation-vm-constructor-cold-acceptance.log`,
`.analysis/exact/construct-animation-vm.json` and
`.analysis/vm-constructor-oracle-controls.json`. Reproduce the negative controls
with `.analysis/check-vm-constructor-controls.py`; they change only private
descriptor data, never target or compiled code.

Reproduce with `.analysis/build-animation-creation.py` and
`.analysis/check-animation-creation.py`. Full contracts and comparison output
are `.analysis/animation-creation-target-units.json` and
`.analysis/animation-creation-comparison.json`; read-only decompiler evidence
is `.analysis/document-animation-graph.c`. Changes to `AnimationCreation.hpp`
now affect twelve accepted lifecycle/registration/collection/task owners and require their targeted replays.
The reset/pool/registration recipes bind the full creation/lifecycle graph.
Creation, two prepend registrations and two script initializers remain candidates; support functions
do not inherit lifecycle credit. No unrelated exact units were replayed.
The preview consumer's last rebuild used the registration and array-callback
graph before the update-view expansion below. That diagnostic emitted 1281
bytes with 51 fields against target 1306/51, not exact. Its build log is
`.analysis/scene-preview-removal-graph-build.log`.

## Animation ID collection release

`ReleaseAnimationIdCollection @ 0x4032B0` passes a complete independent
primary-TU cold comparison: 231 bytes, all six fields resolved, and eight
positive/negative linked controls. The 0x18-byte prefix view frees and clears
buffers +0x10/+0x14, processes the first `count - 1` ID slots, then frees and
clears the ID array at +8 and buffer +0x0C. Count and unknown +4 remain intact.
Each nonzero ID is searched in active then secondary lists. A matching VM
gets flags bit 29; when its child-chain previous pointer is zero, following
chain nodes get the same flag. Each slot address is captured before those flag writes,
then cleared through that address. Reloading the array pointer afterward
produced 251 bytes; preserving the observed dataflow reproduces all 231 bytes
without register annotations or padding. The nominal owning class is open.

Reproduce with `.analysis/build-animation-id-collection.py`,
`.analysis/check-animation-id-collection.py` and the official
`--unit release-animation-id-collection` replay. Evidence is
`.analysis/animation-id-collection-cold-acceptance.log` and
`.analysis/animation-id-collection-oracle-controls.log`. Heap release has not
been executed in a differential fixture. The following gap has nine INT3
bytes, a previously omitted 12-byte getter at `0x4033A0` that tests bit zero
at global-pointer +0x3C, then four INT3 bytes. The getter's complete body is
recorded in inventory/boundaries with no source or exact credit.

## VM removal

`AnimationVmRemovalManagerView::RemoveVm @ 0x460650` matches its complete
325-byte owner, 108 instructions and three resolved calls. Both pool and heap
returns and all local branches were reviewed; eleven INT3 bytes separate it
from creation. A minimal primary-TU `/O2 /Ob2 /EHsc /GL` graph with the real
destructor naturally reproduces the inline release and private ESI input.
`/Ob1` left destructor calls and emitted 289 bytes. No private-register annotations, code
padding or target modifications were needed; the original TU partition stays open.

Removal updates all four list endpoints before calling VM callback +0x498,
then unlinks the global node using the callback's current links. If child-link
previous +0x18 is null, it walks the following chain, clears parent +0x3C and
marks flags bit 29. It then unlinks that node. Pointers inside the 4096-slot
pool clear their occupied byte and run the destructor; external pointers use
ordinary C++ delete. The shared VM view now names parent and removal callback.
The older runtime-view `childInterruptMode` name at +0x18 denotes the physical
previous pointer; nominal types and broader hierarchy semantics remain open.

The new fixture passes 720 complete guarded comparisons: three initial byte
patterns, slots 0/1/17/4094/4095, eight list shapes, three child-chain states,
and callback absent/present. The callback observes endpoint changes and mutates
links. The complete manager prefix, five extra VMs, guards, return and callback
count compare at identical reused addresses without pointer normalization.
Owned buffers are null and VMs are pooled, excluding heap/import execution.
Reproduce with `.analysis/run-animation-vm-removal-runtime.py`; current source
and artifact hashes are in `.analysis/animation-vm-removal-runtime-proof.json`.
All three earlier VM native fixtures were rebuilt after the shared view changed.

Builders/checkers are `.analysis/build-animation-vm-removal.py` and
`.analysis/check-animation-vm-removal.py`. The official
`--unit remove-animation-vm` cold result and eight controls are also included
in the eight-owner family logs above. The array EH closure was rechecked in
full; its auxiliary code/data and destructor still receive no separate credit.

## VM update lists and tick callbacks

`UpdateActive @ 0x4601E0` and `UpdateSecondary @ 0x4602D0` now have complete
source candidates. Each has 68 decoded target instructions, one return and
a twelve-byte INT3 gap. All 12/11 address fields resolve independently;
the current `/Ob2 /EHsc /GL` primary-TU graph emits 223/247 bytes against
228/244. Complete comparisons remain nonexact. A separate primary-only `/Oy-`
trial with unchanged support profiles emits 226/256 bytes and still lacks
the target's dynamic eight-byte stack alignment. It was not adopted. No local
padding, fabricated arguments or private-register annotations were added.

The manager has update count +0xB8 and 33 real VM layer sentinels at
+0x88D6D0, corroborated by the native manager destructor's array count.
Active update clears the first 31 draw chains; secondary clears the last two
and resets the shared count. Every visited VM increments that count, including
removed VMs. Both capture the next global node before dispatch and append
survivors through VM render-next +0x1C. Active removes on flags bit 29, a
nonzero update callback +0x490 result, or a nonzero interpreter result.
Secondary ignores the callback result and normalizes surviving layers to
31/32. Callback mutations can change which layer receives a survivor.
The shared view now names these fields and declares the interpreter's tested
integer result; the older text/interrupt view still ignores that result.

The initial inventory omitted the real callbacks at `0x45FD80` (46 bytes,
two fields, two returns) and `0x45FDB0` (10 bytes, one field). Read-only Ghidra
recovery checked their complete extents and discarded analyzer changes. The
active callback skips update when the optional pointer at `0x4B6898` leads to
flags +0x60 with bit one and either bit zero or bit two set. Secondary always runs.
`AnimationVmUpdateCallbacks.cpp` authors both; their support contributions are
31/5 bytes and receive no primary-owner exact credit. Other functions in this
large inventory gap remain open.

The new native fixture passes 1944 full guarded manager comparisons across
three initial byte patterns, four direct/tick entries, six empty/single/mixed
lists, three callback modes and null/all eight low-bit gate combinations.
It covers live, retired and null-script VMs, callback return differences,
callbacks that change next links/layers, and preserved traversal of the
previously captured next node. Pool slots include 0/17/4094/4095. Source and
target reuse identical addresses; return values and callback counts compare
alongside every manager byte and guards without pointer normalization.
The source fixture reuses unchanged native interpreter null-script and frozen
early returns. Locks stay disabled, owned buffers stay null and VMs are pooled;
script opcodes, heap, imports and game entry are outside this fixture.

Reproduce with `.analysis/build-animation-vm-update.py`,
`.analysis/check-animation-vm-update.py` and
`.analysis/run-animation-vm-update-runtime.py`; hashes/output are retained in
`.analysis/animation-vm-update-runtime-proof.json`. The shared layout's eight
accepted owners pass targeted cold replay and all 65 focused controls in
`.analysis/animation-vm-update-layout-cold-acceptance.log` and
`.analysis/animation-vm-update-layout-oracle-controls.log` (constructor controls
remain separate). Existing VM native fixtures were rebuilt after the change.
The array EH code/data closure remains exact and uncredited separately.

## Manager destructor

`AnimationVmRemovalManagerView::~AnimationVmRemovalManagerView @ 0x45DC90`
passes independent primary-TU cold comparison: all 229 bytes and nine fields.
Its body drains active then secondary lists using captured next nodes. Ordinary
member destruction handles 33 layer VMs, one standalone VM at +0x4BD180, then
4096 pool VMs. The standalone VM's owned-buffer field is +0x4BD600; the middle
EH action calls the same VM destructor at +0x4BD180. This supplies direct type
evidence beyond the normal-path free. The native constructor also constructs
that VM and clears 0x897318 bytes. Construction recovery below extends the
authored physical view through that extent, including ID counter +0x89730C
and two opaque trailing words.

The initial direct node-field spelling emitted 227 bytes. An ordinary inline
node accessor preserves the observed callsite dataflow and reproduces all
229 bytes under `/Ob2 /EHsc /GL`. The original nominal class/API and TU
partition remain open. The accessor receives no separate exact credit.

All three unwind actions compare completely: pool-array cleanup (30 bytes),
standalone-VM cleanup (14), and layer-array cleanup (27), plus the 27-byte EH
handler. The primary PDB contributes exactly 60 bytes of FuncInfo and unwind
data. States 0/1/2 retain the pool/standalone/layer cleanup chain. Every code and
data address is resolved; these 158 auxiliary bytes receive no extra credit.
The preceding three-byte identity helpers at `0x45DC70` and `0x45DC80`, with
their thirteen-byte INT3 gaps, are separately inventoried without source or
exact credit. Eleven INT3 bytes follow the complete destructor.

Reproduce with `.analysis/build-animation-manager-destroy.py`,
`.analysis/check-animation-manager-destroy.py` and the official
`--unit destroy-animation-manager` replay. Results are
`.analysis/animation-manager-destroy-cold-acceptance.log`,
`.analysis/animation-manager-destroy-oracle-controls.log` and
`.analysis/animation-manager-destroy-comparison.json`. Only the new destructor
and existing removal owner needed cold replay; their 16 controls pass.
Seven unaffected VM cold contexts were revalidated without compilation after
the disjoint manifest addition. Their producer contracts and hashes remain
unchanged apart from the manifest's global metadata hash.

Native manager teardown remains unverified. A private fixture exited before
target execution when the original image's preferred address span could not
be reserved, including in a small bootstrap before fixture CRT initialization.
The iterator's absolute VM callback addresses require the original mapping.
Existing removal/update native fixtures were rebuilt for the new standalone
member; heap and exception
unwinding are still outside their scope.

## Manager construction and task registration

`AnimationVmRemovalManagerView::AnimationVmRemovalManagerView @ 0x45D1B0`
passes a complete primary-TU cold comparison: 2752 bytes and all 129 fields.
Its 4096 pooled VMs, standalone VM and 33 layer VMs construct before the
0x897318-byte clear. It initializes two quad templates, cache bytes and four
binding IDs, resets all pool VMs, registers 31 callback tasks and clears the
device vertex shader. The SDK confirms vtable +0x170 is `SetVertexShader`.
The physical view now names the four 0x28-byte bindings, cache +0x4BD63C and
trailing counter/words. Meanings of opaque fields and nominal types stay open.

Both 24-byte and 28-byte quad vertex views retain position/color storage while
the constructor assigns RHW and UVs. Their 96/112-byte globals at
`0x4D8C70/0x4D8CD0` are loader-zero virtual data in both images. These 208 bytes
match separately; this does not establish whole-product data placement.
The first complete constructor comparison differed in 196 bytes because
chained assignments wrote independent fields in reverse order. Explicit
sequential initialization reproduces the full owner with ordinary `/Ob2 /EHsc /GL`.

The constructor's three unwind actions (30/14/27 bytes), 27-byte handler and
60-byte primary FuncInfo/unwind contribution all compare exactly. Cleanup
destroys the remaining layer, standalone and pool members; partial array
cleanup belongs to the runtime iterator. These 158 auxiliary bytes receive no
extra credit. Constructor/reset/destructor support bodies (110/342/34 bytes)
also match fully in this graph without duplicate credit.

`RegisterTickTask @ 0x461730` and `RegisterDrawTask @ 0x4617D0` pass independent
primary-TU cold comparisons: 147 bytes and nine fields each. The 0x24-byte
task has a flag wrapper, three callbacks, an intrusive node at +0x14 and
context at +0x20. Registration captures the global manager before invoking
and clearing initialization callback +0x0C, then inserts by signed priority
before equal-priority nodes under critical section zero. Initialization's
return is propagated after insertion, including nonzero values. Empty-list
insertion preserves an incoming stale next pointer, matching the native path.

The new fixture passes 1152 complete guarded comparisons: three initial
patterns, two lists, eight shapes, six priorities including INT_MIN/INT_MAX,
and four initialization modes. It covers duplicate priorities, changed node
ownership, callback replacement of the pending list and changes to the global
manager pointer. Both manager buffers, eight tasks, callback counts, return
and guards compare at identical reused addresses. Locks/imports stay disabled.
Reproduce with `.analysis/run-callback-task-registration-runtime.py`; current
hashes/output are `.analysis/callback-task-registration-runtime-proof.json`.

Official five-unit replay and all 40 controls are retained in
`.analysis/animation-manager-construction-cold-acceptance.log` and
`.analysis/animation-manager-construction-oracle-controls.log`. Complete
comparisons are `.analysis/check-animation-manager-construct.py`,
`.analysis/check-callback-task-registration.py` and
`.analysis/check-animation-manager-data-support.py`. Seven unaffected VM cold
contexts were revalidated without recompilation; the two affected native VM
fixtures were rebuilt. Constructor heap/GPU execution and exception unwinding
remain unverified. The 31 callback entries are address-bound declarations;
their remaining implementations have no source/exact credit from this owner.

The task dispatch inventory's former 313/256-byte bodies omitted their switch
tables. Reviewed local table targets give complete extents of 352 bytes
(313 + three alignment bytes + nine pointers) and 280 bytes (256 + six pointers).
These extents now replace the provisional inventory spans. Retained evidence is
`.analysis/callback-task-dispatch-table-extents.json`.

## Task dispatch and removal candidates

`CallbackTaskDispatch.cpp` authors both complete dispatchers, including tick
restart, retry while active, early returns, the pause/remove callback and draw
dispatch's smaller result switch. Null callback tasks do not increment the
count; disabled tasks do. Each callback runs outside critical section zero;
the lock is reacquired before interpreting its result. The shared traversal
cursor at +0x48 allows callbacks and removal to change the pending node.
Tick pause state is +0x4C. Result seven and paused tick execution invoke the
remove callback without unlinking; result zero invokes actual removal.

`CallbackTaskRemoval.cpp` searches both sentinel-rooted lists by node owner,
updates a matching traversal cursor, and unlinks only nodes with a previous
pointer. It clears the task callback; owned flag bit zero additionally deletes
the task. The real task destructor clears callback/initialize/remove fields;
removal does not invoke the remove callback. Node ownership can differ from
the task containing the node. Nominal class/API boundaries remain provisional.

Independent primary `/GL` comparisons cover 352/280/125 bytes with all 26/24/1
fields resolved diagnostically. They retain 7/6/19 differing bytes. Removal's
differences exchange ECX/EDX; dispatch also has swapped zero/one return blocks
and their table destinations. The strict oracle rejects changed local offsets;
these owners have no exact credit. A genuine two-argument member `__fastcall`
declaration did not prevent LTCG from choosing the alternate private register
assignment; it was discarded. Do not repeat register/prototype matrices or
introduce dummy parameters, byte patches or reduced table extents.

The native fixture passes 1008 removal cases (three patterns, two lists, six
shapes, seven selected owners and four cursor positions) and 2160 dispatch
cases (three patterns, two lists, six shapes, ten return values and six callback
modes). It covers null/not-found/sentinel owners, detached previous links,
aliasing node ownership, retry/restart, disabled callbacks, changed next node,
global-manager replacement, pause and removal-callback mutation. Both manager
buffers, eight tasks, contexts, trace, returns and guards compare at identical
reused addresses. The original image stays read-only; the two absolute switch
tables are instantiated as rebased data in fixture BSS. No target code is
patched. Heap ownership and locks remain excluded.

Reproduce with `.analysis/build-callback-task-dispatch.py`,
`.analysis/build-callback-task-removal.py` and
`.analysis/run-callback-task-runtime.py`; current comparisons/proof have the
corresponding `check-` and `callback-task-runtime-proof.json` names. The task
destructor changes only three accepted input closures: manager construction
and tick/draw registration. Their targeted cold replay and 24 controls pass;
the 1152 registration cases were rebuilt. Logs are
`.analysis/callback-task-runtime-affected-cold-acceptance.log` and
`.analysis/callback-task-runtime-affected-oracle-controls.log`.

Gap review after removal found a 23-byte deleting helper at `0x461CC0` and
four 31-byte creation/registration wrappers at `0x461CE0/0x461D00/0x461D20/0x461D40`.
Read-only Ghidra recovery below now records these complete bodies in inventory,
without exact credit. The wrappers call creation at `0x461B90`, then tick/draw
registration with active mask `0x2` set/cleared.

## Task creation, cleanup callers and worker-thread stop

`CreateCallbackTask @ 0x461B90` passes independent primary cold comparison of
all 82 bytes and the sole allocation field. It constructs a 0x24-byte task,
sets owned flag `0x1`, assigns the callback and clears initialization/removal
callbacks. Context stays untouched. The compiler-emitted null-allocation branch
is included; allocation failure remains unverified. Normal owned-heap paths
have the separate controlled-allocation evidence below.

`RuntimeThreadView::Stop @ 0x4640F0` independently matches all 101 bytes and
three Win32 imports. A nonzero handle sets exit-request +0x0C and clears active
+0x10, waits 200ms, repeats those stores and sleeps 1ms on timeout, then closes
the handle and clears handle/procedure. A zero handle leaves all storage alone.
Failed waits still take the close/reset path. The view's opaque words and
the original CRT creation body remain open.

The native stop fixture passes 72 complete guarded cases: three patterns,
six handle states and four procedure values. It uses null/invalid/closed handles,
signaled events, completed threads and delayed events with real Win32 APIs.
Handle closure, LastError and the full physical buffer compare. Original code
is read-only; only fixture IAT data binds the actual Win32 functions.
Reproduce with `.analysis/run-runtime-thread-stop-runtime.py`; proof is
`.analysis/runtime-thread-stop-runtime-proof.json`.

Shutdown at `0x461B60` stops the shared main-runtime thread at +0x7F0, sets
pause, dispatches tick removal callbacks, then clears both lists. That thread's
exit/active fields coincide with already observed scene-worker +0x7FC/+0x800.
`MainRuntime.hpp` stays unchanged. List clear at `0x461AF0` captures each next
node before locked removal and skips null owners. Locked removal at `0x461BF0`
also skips a null task. These 106/76/43-byte owners remain candidates: current
support bodies are 104/76/43 bytes with all 9/9/5 fields resolved and 40/2/4
byte differences. Runtime construction at `0x4616F0` initializes both sentinel
tasks and pause, leaving the traversal cursor untouched; its 57-byte candidate
has 19 register-encoding differences. No support body gains exact credit.

The expanded fixture passes 4686 complete guarded cases: the prior 3168
dispatch/removal cases plus six constructors, 1008 locked removals, 288 list
clears and 216 shutdowns. It covers null node owners and changed cursors;
shutdown's thread handle is zero. Code stays read-only and switch data is
rebased in fixture BSS. Heap ownership and locks remain excluded. Reproduce
with `.analysis/run-callback-task-lifetime-runtime.py`; current hashes/output
are `.analysis/callback-task-lifetime-runtime-proof.json`.

Read-only Ghidra verifies eleven complete bodies totaling 612 bytes. Nine were
missing from inventory: constructor, shutdown, factory, locked removal, deleting
helper and four registration wrappers. The factory and thread stop alone enter
the exact ledger. The wrappers are 31 bytes each in the target, but the current
compiler inlines the factory and emits 82/82/90/90 bytes. Actual caller recovery
preserves the previous dispatch/removal differences; do not repeat ABI matrices.

Official targeted replay and 16 controls are retained in
`.analysis/callback-task-lifetime-cold-acceptance.log` and
`.analysis/callback-task-lifetime-oracle-controls.log`. Builders/checkers are
`.analysis/build-callback-task-lifetime.py`, `.analysis/check-callback-task-lifetime.py`,
`.analysis/build-runtime-thread-stop.py` and `.analysis/check-runtime-thread-stop.py`.
The existing 57 accepted producer recipes and their input bytes are unchanged;
no unrelated owners needed compilation. The new two accepted recipes bind the
complete caller graph, so future changes to its candidate support sources must
replay `create-callback-task` and `stop-runtime-thread`.

## Controlled task heap execution

`.analysis/run-callback-task-heap-runtime.py` passes 4320 guarded cases across
three allocation patterns, the factory/four wrappers, four deletion routes,
six signed priorities, four list shapes and three contexts. It compares the
complete initialized task, complete payload immediately before free, callback
counts and complete guarded manager/list buffers. The deletion routes are the
native deleting helper, direct removal, list clear and a zero dispatch result.
Every phase allocates/frees exactly once and checks both 64-byte heap guards.

Original factory/registration/dispatch/removal/deleting code remains read-only.
Its original `operator new`, CRT malloc and CRT free also execute their normal
success path. The fixture sets CRT heap mode `1` at `0x4DA8D8` and supplies a
private Win32 heap through `0x4B5FC4`. IAT data for `HeapAlloc/HeapFree` binds
guarded adapters; the source's fixture-only new/delete use the same adapters.
Allocation is preseeded so untouched flags/context storage can be compared.
Independent dynamic addresses are translated only in audited task owner/link
and manager cursor fields, preserving full byte comparisons elsewhere. This
is runtime correspondence; the exact code comparator and ledger are unchanged.

Current inputs, artifacts and output are in
`.analysis/callback-task-heap-runtime-proof.json`. This proves the bounded
owned-task paths with controlled allocation, including the previously missing
heap branch in removal. It does not prove allocation failure/new handlers,
small-block heap modes, exception handling, CRT startup, locks or whole-product
heap behavior. The four wrappers and deleting helper gain no exact credit.
No product inputs changed, so this evidence update needs no cold replay.

## Worker and thread startup

`StartRuntimeWorker @ 0x42A1A0` independently matches all 127 bytes and four
fields. It enters critical section six, stops the thread at runtime +0x7F0,
stores the entry procedure, resets exit/active state and invokes `_beginthreadex`
with a null parameter. It leaves the critical section and returns zero even
when creation returns a null handle. Flag tests are repeated on leave.

`RuntimeThreadView::Start/StartSuspended @ 0x464160/0x4641A0` each pass complete
independent primary comparisons of 56 bytes and two fields. Suspended creation
passes flag four; immediate creation passes zero. Both stop the previous handle
before writing procedure +0x18, active one and exit-request zero. These stores
remain even on creation failure. The parameter is a separate stack argument.
The former `context` name for +0x18 was incorrect and is now `procedure`; its
offset and size are unchanged. Destructor/vtable evidence also identifies the
first word as the vtable pointer (`ThreadInf`, table `0x4A2260`). Nominal class
and original no-argument callback boundaries remain provisional.

The early context only called immediate start with a null parameter, allowing
LTCG to specialize it to 51 bytes. Actual callers at `0x40DC50/0x43FBA1` pass
their owning object. Adding a normal non-null-capable caller in the probe keeps
the genuine API input live and reproduces all 56 bytes without profile/ABI
workarounds. Resume's 15-byte body and one IAT field also match in support;
it receives no separate exact credit.

The 336-case native fixture varies three patterns, immediate/suspended/main
worker start, lock flag, previous handle, parameter, procedure and success/failure.
Original owner code stays read-only. A page-guard exception at the original
`_beginthreadex` dependency entry redirects that call to a fixture adapter;
the source uses the same adapter. It records all six real CRT arguments and
pre-call thread/critical state, then creates a real Win32 thread or returns
scripted failure. No machine bytes are changed. Successful suspended threads
must remain unentered until native/source resume, receive the right parameter,
exit with the expected code, and close through stop. Full guarded runtime
states compare, translating only the independent handle/thread-ID outputs.
This verifies the owner protocol under controlled CRT substitution, not the
original CRT thread startup. Code at the guarded dependency is checked unchanged.

Five affected cold replays and all 40 controls pass. Reproduce with
`.analysis/build-runtime-thread-start.py`, `.analysis/check-runtime-thread-start.py`,
`.analysis/build-runtime-thread-create.py`, `.analysis/check-runtime-thread-create.py`
and `.analysis/run-runtime-thread-start-runtime.py`. Proof is
`.analysis/runtime-thread-start-runtime-proof.json`; cold/control logs use the
same prefix. The 72 stop, 4686 task-lifetime and 4320 heap cases were rebuilt for
the corrected procedure field. No unrelated owner needed compilation.

Read-only Ghidra reviews nine bodies totaling 332 bytes. Inventory gains the
missing suspended start, resume, exit-request helper and two actual thread-entry
wrappers at `0x40D840/0x43F7E0`; tiny helpers/wrappers remain uncredited.
The entry wrappers call workers at `0x40D850` (109 bytes) and `0x43F7F0`
(277 bytes). The latter is now authored below; the former remains open.

## Menu loading worker candidate

`MenuLoadWorker.cpp` authors the actual 277-byte worker at `0x43F7F0` and its
eight-byte no-argument entry at `0x43F7E0`. The physical menu view is 0x2E4
bytes, with filename table +0x34, selection +0x114, cursor/count +0x1EC/+0x1F4,
parser +0x2D8, released resource +0x2DC and loaded buffer +0x2E0. It formats
the selected filename, releases the previous object through slot +0x14, clears
the old buffer, loads the new file and allocates a 0x1098-byte parser view.
The observed parser table is `SptResourceInf::vftable @ 0x49EA78`; only its
address/leading dispatch slot are bound, with no table-data or parser-method
implementation credit.

The parser construction sequence assigns that table and two trailing words,
then clears the entire 0x1098 bytes. The worker subsequently loads its dispatch
pointer from the cleared first word. This suspicious native sequence is
preserved, not repaired; do not claim successful runtime behavior or replace
the indirect call without stronger evidence. After the call, it stores parser
count, initializes the cursor to zero (or count minus one for negative count)
and sets state one. The source uses the two real arguments observed at each
`__thiscall` dispatch, without dummy ABI inputs or synthetic virtual slots.

The complete primary candidate is 275 bytes with all ten fields resolved;
65 bytes differ. The target reserves 0x108 stack bytes versus 0x104, schedules
the table store between argument pushes, and copies the final count through
ECX before EAX. No frame padding or forced-register workaround was introduced.
The first 247-byte spelling had an out-of-line constructor under the established
resource `/Ob1` profile; the ordinary in-class constructor reproduces the
observed inline allocation path. The eight-byte wrapper matches in context
and receives no separate exact credit. Both remain outside the exact ledger.

Reproduce with `.analysis/build-menu-load-worker.py` and
`.analysis/check-menu-load-worker.py`; full fields/results are
`.analysis/menu-load-worker-units.json` and `.analysis/menu-load-worker-comparison.json`.
Target/candidate assembly and read-only decompile use the same prefix. No
existing accepted producer input changed, so no unrelated cold replay is needed.

The cursor is part of the larger counter used by actual callers at
`0x40D850/0x43F9A0`, which call move at `0x463DB0`. That 121-byte body uses
count +8, wrap +0xD0, a skipped-index list at +0x90 and skipped count +0xD4.
Save/restore at `0x463D40/0x463D80` expose two sixteen-entry history arrays at
+0x0C/+0x4C and history depth +0x8C. Retained assembly is
`.analysis/owner-context-00463db0.asm`. The complete counter is now authored
and compared below. The menu embeds that view at +0x1EC, retaining parser
+0x2D8 and total view size 0x2E4. Rebuilding the whole worker retains the same
275-byte candidate and 65 differing bytes. Do not repeat local-order matrices.

## Selection-counter movement and history

`SelectionCounter.cpp` independently cold-matches complete save/restore/move
owners at `0x463D40/0x463D80/0x463DB0`: 61/48/121 bytes. All instructions,
local branch destinations, returns and adjacent gaps are reviewed; these
owners have no external address fields, calls, tables or EH actions. The
0xD8-byte physical view names index +0, count +8, sixteen-entry history arrays
+0x0C/+0x4C, history depth +0x8C, sixteen skipped indices +0x90, wrap +0xD0
and skipped count +0xD4. Word +4 remains opaque.

Move ignores nonpositive counts. Otherwise it applies the delta, repeatedly
wraps or clamps into range, and retries the same delta if that index is in
the skipped list. A nonzero wrap word, including negative values, enables wrap.
There is no iteration limit or fallback. Some inputs cycle indefinitely; the
source retains that behavior. Save writes the current index/count at history
depth, increments and saturates depth at fifteen, then clears skipped count.
Restore decrements depth, clamps it to zero, loads that history entry and clears
skipped count. In particular, save at depth fifteen writes slot fifteen while
leaving depth fifteen; the next restore selects slot fourteen. Empty restore
still loads slot zero. No corrective stack policy was invented.

The first save candidate was 63 bytes with an extra depth load. Completing the
history-depth clamp before clearing skipped count emits the native 61-byte
sequence under the same ordinary `/O2 /Ob2 /EHsc /GL` profile. Move and restore
matched on their first complete comparison. No ABI, register or padding
workaround is used. Three targeted cold replays and all 12 controls pass;
no existing accepted producer input changed.

The native fixture passes 80865 complete guarded comparisons at identical
reused addresses: 76470 move cases, 1200 saves, 1275 restores and 1920 composed
save/move/restore sequences. A separate modulo/clamp finite-state projection
predicts terminating moves and identifies 12630 cycle inputs among 89100
generated move states; those cycles are not executed. Cases cover negative
and zero counts, multiple wraps, out-of-range starts, zero/positive/negative
deltas, duplicate/out-of-range skipped entries, negative skipped counts,
history saturation and integer boundary payloads in history. Arithmetic
overflow and out-of-storage history accesses remain outside runtime coverage.
Original code stays read-only and invokes no target imports or game entry.

Reproduce with `.analysis/build-selection-counter.py`,
`.analysis/check-selection-counter.py` and `.analysis/run-selection-counter-runtime.py`.
Current hashes/output are `.analysis/selection-counter-runtime-proof.json`;
cold/control logs use the same prefix. The accepted recipe has an isolated
counter input closure. Future counter changes replay `save-selection-counter`,
`restore-selection-counter` and `move-selection-counter`, and rebuild the
dependent menu candidate when relevant.

## Primary menu resource-loading worker

`MainMenuWorker.cpp` authors the complete worker at `0x40D850` and no-argument
entry at `0x40D840`. It captures global menu `0x4B6784`, calls four factories,
passes the selected filename to factory `0x410A20`, then calls `0x41B780`.
Factory return values are ignored. It reads the current file global
`0x4B678C`, follows its +0x9C count-descriptor pointer, copies descriptor +8
into the menu counter, moves by one then minus one, sets state one and returns
zero. The player factory at `0x436010` is now connected to its authored lifetime
family below. The other five factories retain caller-facing declarations;
their bodies and EH actions remain unreconstructed and uncredited.

The menu prefix now retains thread +0x10, state +0x30, filename table +0x34,
file count +0x38 and three counters +0x3C/+0x114/+0x1EC. The selected filename
is the +0x114 counter index. Tick recovery extends the observed prefix to
0x798 bytes, including position +0x784 and flags +0x794; allocation size remains open. The actual UI caller at `0x40DC50` passes this menu as the
thread parameter and `0x40D840` as entry. The probe includes that genuine
address-escaping launch with the already authored thread API. The entry keeps
its observed no-argument form; no unused callback parameter is fabricated.

Complete primary comparison covers target 109 bytes versus source 107, with
all ten fields resolved. The native entry/exit has an extra `push/pop ecx`
pair; remaining instructions agree after accounting for that offset shift.
This produces 99 raw differing/missing bytes. The entry wrapper is 10 versus
8 bytes. Adding the actual escaping launch did not change those observations.
No reserve slot, register constraint or synthetic ABI was introduced. Native
callee-stack requirements remain a lead, not a proven cause or fix.

All three counter support bodies match their 61/48/121 bytes in this caller
graph, without extra credit. The six factory allocation/initialization paths
are not executed by a runtime fixture. Full original resource loading and
worker runtime remain unverified; code-only diagnostic images are not runnable.

Reproduce with `.analysis/build-main-menu-worker.py` and
`.analysis/check-main-menu-worker.py`; complete fields/results are
`.analysis/main-menu-worker-units.json` and `.analysis/main-menu-worker-comparison.json`.
Read-only Ghidra also inspects the factory caller interfaces in
`.analysis/main-menu-worker.c`. The direct-probe comparison is retained before
the genuine launch context was added. No accepted producer input changed,
so no additional cold replay is needed. Follow real factory implementations
and their unwind actions next; do not insert frame padding or repeat ABI matrices.


## Player construction and connected lifetime owners

Following the primary menu factory at `0x436010` reaches the player system:
initialization selects `player.anm` or `player2.anm`, loads slot seven, then
loads `player.sht`. The complete constructor `0x435B70..0x435C2C` is now exact
from natural C++ member construction followed by clearing all 0x3898 bytes
and publishing `g_PlayerSystem` at `0x4B68C8`. All 189 bytes and eight fields
pass independent primary-TU cold replay and eight oracle controls. The
compiler profile follows the same-target VM array owner, not another game.

The physical view retains a VM at +0x18, data pointer +0x644, timers at
+0x648/+0x65C, 128 records of stride 0x3C beginning +0x670, and a nested effects
member +0x2484. Its four VMs start +0x24CC, followed by four timers +0x37D4.
The nested member is established by the real destructor unwind action, which
adds +0x2484 and calls `0x435C80`; a flat array layout would miss this EH fact.
Constructor EH action `0x495910` (11 bytes), handler `0x49591B` (27), and
FuncInfo `0x4AA3B8` plus its preceding unwind table (44) are fully rebased and
zero-difference compared, with precise primary PDB data ownership. These 82
auxiliary bytes and matching VM destructor support receive no extra credit.
The omitted seven-byte flag helper at `0x435C30` and 58-byte nested constructor
at `0x435C40`, including their INT3 gaps, are inventoried without exact credit.

Initialization `0x435CA0` (357), destructor `0x435E30` (465), factory
`0x436010` (152) and player data loader `0x436A90` (161) have complete read-only
Ghidra extents. The teardown either releases document slot seven when the
runtime mode +0x564 is nonzero, or marks matching VMs in both lists via
`0x460E30`; it does not free the document in the latter path. It removes three
owned tasks and frees the data buffer before implicit member destruction.
These connected owners remain unaccepted; player resource/heap runtime is
unverified. Reproduce the accepted owner with its explicit selector and
`.analysis/check-player-construct-eh.py`; retained evidence uses the
`player-construct-*` prefix. No previous accepted producer input changed.


The real document marker `0x460E30..0x460E7D` is now an accepted 78-byte
primary owner, with no address fields, EH actions or jump tables. Both loops
cache the next node before reading the VM, compare document +0x400 and OR bit
29 in flags +0x484. This read order reproduces the complete owner without
register constraints. Targeted cold replay and four linked oracle controls
pass. A native fixture passes 1125 complete differential cases: empty through
four-node lists, mixed/null document identities, existing flag bits and three
memory patterns. Only the manager head page is committed; all other manager
pages are inaccessible, and the complete page/eight guarded VM buffers are
compared. No target imports, heap/GPU calls or game entry point are executed.
Reproduction/evidence uses `.analysis/*animation-document-marks*`. No previous
accepted producer input changed; no unrelated units were replayed.


The player initialization failure call is ordinary `AppendLog` at `0x463660`,
not `AppendErrorLog` at `0x463740`. Its 8192-byte stack scratch contrasts with
the error logger's 512 bytes, and it does not set the +0x2004 error flag.
`LogBuffer.cpp` now reproduces the complete 211-byte owner and all 12 address
fields from an independent primary TU. The stack probe, cookie check, both
lock sections, internal loop alignment and sole return are included; no EH
or jump tables were omitted. Targeted cold replay and eight oracle controls
pass. Runtime formatting/locking is unverified. Reproduction and evidence use
`.analysis/*log-buffer*`; only `append-log-buffer` required replay.


Document contents destruction `0x45F630..0x45F722` is independently exact as
all 243 bytes with eight resolved fields. It returns immediately for null
data +0x108. Otherwise it marks document VMs, releases each COM texture and
its source allocation, then frees/clears textures, sprites, scripts, the
previously missing extra pointer +0x134, and chunk data. The physical storage
view is 0x138 bytes. Its complete owner includes the six-byte loop alignment
at `0x45F65A`; the read-only Ghidra body excludes this unreachable alignment,
so instruction review explicitly includes it. No shared tail, EH action or
jump table was omitted. Targeted cold replay and eight controls pass; heap/GPU
execution remains unverified. Reproduction/evidence uses
`.analysis/*animation-document-destroy*`. The existing marker recipe and other
accepted producers were unchanged and did not require replay.


The connected player lifetime and document loaders are now authored as full
natural C++ candidates. The current primary initialization context uses
`.analysis/build-player-initialize.py`; comparisons in
`player-initialize-family-comparison.json` resolve every target and candidate
field. Initialization is 363 versus 357 bytes (18 fields; 343 differences),
destruction 465/465 (40; eight differences), factory 150/152 (seven; 126),
and shot-data loading 157/161 (four; 157). Document creation is 450/454
(20; 94) and slot loading 128/124 (nine/eight; 70). No candidate is credited.
The eight destructor differences are six call-register encodings at the three
actual task-removal calls, plus two register encodings for the VM array
argument. No ABI parameters, register constraints or padding were introduced.

Destructor EH actions `0x495AC0/0x495ACB`, handler `0x495AD8` and FuncInfo
`0x4AA4E0` plus its two-state unwind table compare exactly: 51 code and 52
data bytes. Factory unwind/handler `0x495F90/0x495F9B` retain two code-byte
differences; its 44 data bytes at FuncInfo `0x4AA888` and preceding table match.
Every auxiliary field is resolved; these results grant no exact owner credit.
Two omitted three-byte zero-return neighbors at `0x435E10/0x435E20` and their
13-byte INT3 gaps are inventoried without source or exact credit.

Shot data has a 0x24-byte header, count at +2, two axis speeds +0x14/+0x18 and
computed diagonal speeds +0x1C/+0x20. The cosine argument is float-rounded
PI/4 widened to double. Eight-byte slots from +0x24 are rebased in place, then
0x38-byte shot records are scanned until a negative signed-short sentinel.
The source preserves the apparently unused scan. Player filenames, CP932
failure text and the loader-zero character selector match five data spans
(89 uncredited bytes). This is data comparison, not resource execution.

Document creation rejects indices >=32, loads raw data, allocates/caches a
zeroed 0x138 object before testing the data result, counts linked chunks and
allocates texture/sprite/script arrays. Its partial failure cleanup is retained.
Slot loading returns an existing cached pointer or marks a newly loaded file
busy and waits with Sleep until clear/runtime flags allow exit. The trace
callee at `0x461690` is an actual one-byte RET, implemented without credit.
No logger stub substitutes for a missing body. The player's three callbacks
still have genuine declarations only; reset `0x43ABA0` is now authored below. Full resource,
heap, GPU and player runtime remain unverified.

`MainMenuWorker.cpp` now calls the authored `CreatePlayerSystem` and its full
resource graph. The complete worker remains 107/109 bytes with all ten fields
resolved and 99 raw differences; thread entry remains 8/10. Its real escaping
launch and counter support are retained. The independent accepted constructor,
marker, ordinary logger and document destructor recipes are unchanged by this
caller-context work. Rebuild only affected selectors when their inputs change.


Player reset `0x43ABA0..0x43AF4B` now has natural C++ for all 940 target bytes.
The current primary candidate is 912 bytes, with all 19 address fields resolved
and 890 raw differences; no exact credit. A component helper initially stayed
out of line and produced a 551-byte candidate with an unmatched call. Keeping
the one-use effects cleanup directly in the actual reset owner removes that
foreign boundary. The profile follows the same-target accepted ID collection
release (`/Ob1`). No ABI/register constraints or padding were introduced.
ID retirement `0x460C90` is also authored (target 66, candidate 64, two fields,
48 differences); lookup remains a complete 73/79-byte candidate. Later changed
inputs use a three-object diagnostic relink; that is not a cold receipt.

The player view now exposes state +0x10, extents +0x5D4, position +0x5F8,
fixed coordinates +0x604/+0x608, four speeds +0x60C, animation ID +0x2470 and
effect scale +0x3878. Effects hold nine IDs +0x1C and two more +0x40/+0x44.
Reset sets state one, assigns timer0 to -1 and timer1 to zero, retires all twelve
IDs, resets/reinitializes the standalone VM, sets X/Y to 0/400 and fixed X/Y
to 0/51200, converts four speeds times double 128 to integers, then assigns
timer0 to -1 again. Three shot-header extents are halved into equal X/Y values
with Z=5. Position Z and surrounding storage stay untouched. The repeated
timer assignment and unused surrounding fields are preserved.

The native fixture passes 3600 full guarded comparisons across ID/list shapes,
duplicates/child modes, timer flags, finite speed/extent values and both VM
initialization early returns. It executes the original reset, retirement,
lookup, VM reset and scalar memset/x87 conversion paths. Standard absolute
COFF data symbols bind source time-scale/manager globals to fixture-owned
storage at their native addresses; no output bytes or target code are patched.
The original interpreter page is inaccessible and the source interpreter
adapter aborts if reached. Full player, script, heap and GPU runtime remain
unverified. Reproduce with `.analysis/run-player-reset-runtime.py`; strict
source/target fields are in `player-reset-family-comparison.json`.

Refining only POD fields preserves the accepted 189-byte player constructor:
its explicit unit cold replay, eight controls and 82-byte EH closure pass.
The omitted 30-byte timer predicate at `0x43AF50`, including both returns and
two following INT3 bytes, is inventoried without source/exact credit.
A structural reference scan finds four other reset call sites at `0x40D9E5`,
`0x40DB45`, `0x41DAD3`, `0x41DC8B`, besides initialization, and no literal
absolute pointer occurrences. These are leads for recovering real callers;
the scan does not prove that no indirect call exists.


The menu's real input update `0x40E170..0x40E201` is now independently exact:
all 146 bytes, including three internal loop-alignment bytes, with no address
fields, EH actions or jump tables. Cold primary replay and four oracle
controls pass. Its +0x218 saved state belongs to the same 0x234-byte input
view rooted at `0x4D8DA0`; treating `0x4D8FB8` as a separate source global
would break the caller's data aliasing. Counters +0x94 and cached counters
+0x194 each have 32 unsigned words. Held bits start at count eight; repeated
bits start at 26, then subtract eight. Releasing a key clears its current
counter and preserves its cached value. Pressed/released masks use the XOR
of saved current/previous masks. Primary input storage is not changed.

The native fixture passes 22032 complete guarded cases over four alignments,
all bit positions, differing primary/saved masks, threshold boundaries,
unsigned wrap and stale cached counters. No imports, game entry point or
code modifications are involved. The strict compare includes Ghidra's
three-byte unreachable alignment hole rather than shrinking the owner.
Reproduce with the explicit `advance-main-menu-input` selector and
`.analysis/run-main-menu-input-runtime.py`; all evidence uses the
`main-menu-input-*` prefix. Its isolated header avoids dependencies on the
larger menu layout. Accepted coverage is now 70 owners and 16816 bytes;
these local exact units still do not establish whole-product closure.


Following the real reset references recovers `MainMenuWorkerView::Tick` at
`0x40D950..0x40DDFB`. Its full 1196-byte target has a 1134-byte primary
candidate, all 77 fields resolved and 988 differences. State zero enumerates
`../../data/*.ecl` twice to allocate/copy filenames, configures three counters
and position 0/32/0. State one navigates those counters, tears down/restarts
the real loading worker or resets subsystems and starts a selected script
with an 80-byte parameter block. State four copies/advances nested input and
can disable task pairs/reset the player and other systems. All other states
return one unchanged. Invalid Find handles and allocation/failure behavior
are preserved; no new recovery checks replace native behavior.

The three counters start at +0x3C, +0x114 and +0x1EC; +4 is the previous index,
explicitly captured before moving. Only their three accepted units needed
cold replay after this POD field refinement. All 12 controls pass, as do the
existing 80865 guarded terminating cases; 12630 cyclic move inputs remain
classified without execution. The filename descriptor retains its entry
pointer at +0x8C with eight-byte entries. The menu prefix ends at +0x798;
this does not establish the original allocation size or constructor.

A 4608-case native fixture compares complete guarded menu/input storage and
return values for navigation, passive saved-input updates and no-action
states. It uses the actual native counter, input update and cookie helpers;
action dependencies in the source adapter abort if entered. Enumeration,
confirmation actions, loading threads, spawning and full script execution are
excluded. This proves the nested input alias in those paths, not the entire
menu's runtime. Remaining lifecycle/action dependencies have genuine
caller-facing declarations only. No fixture or candidate receives exact
owner credit. Reproduce with `.analysis/run-main-menu-tick-runtime.py`;
complete fields are `main-menu-tick-family-comparison.json`. Diagnostic
relinks compile only changed inputs, and resolve strong implementations before
old weak aliases; no cold acceptance is inferred from those relinks.
The actual caller context still leaves reset at 912/940 bytes and the worker
at 107/109; no parameter/ABI matrices or padding were used.


Scene lifecycle `0x41DA00..0x41DEFB` is authored as one complete owner,
including both real player-reset calls. The primary candidate is 1207 bytes
against 1276, with all 94 address fields resolved and 1220 differences; no
exact credit. It handles loading/replay cleanup, fresh/replay scene startup,
task enabling, animation interrupts, demo transitions and timer advancement.
After the animation interrupt callback, the source clears the captured ID
slot, preserving behavior if the callback replaces its global owner.

The shared state at `0x4B3058` spans 0xC0 bytes: character selection +0x34,
frame counters +0x68/+0x6C, four-byte-aligned double clock +0x8C, timer +0xA8
and flags +0xBC. Initial words +0x4C/+0x80 are one; all other bytes are zero.
Player initialization now uses that physical root. Six state/string spans
match 284 bytes without credit. No accepted producer includes these changed
headers. The reset (3600 cases) and menu Tick (4608) native fixtures were
rebuilt; the new lifecycle fixture passes 11556 complete guarded passive,
demo-input, status and early-return cases using actual timer/zero-handle Stop
code. Startup, clock, cleanup, heap, audio, spawning and state refresh are
untested. Evidence uses `scene-lifecycle-*` and `game-state-data-*` prefixes.

The script-spawn owner `0x410240` was undercounted by the initial inventory:
581 code bytes are followed by three internal LEA alignment bytes, five
jump-table entries and a 53-byte index map, ending at `0x4104D0` (657 complete
bytes). Fifteen following INT3 bytes separate the next function. It reads the
80-byte parameter block as scalar words at +0xC/+0x10/+0x14/+0x18/+0x1C and
copies 12 words from +0x20. Typing these actual words removes a false
character-array GS cookie in the scene caller; no compiler security flag was
disabled. Spawn itself still has only a genuine declaration, without credit.

AdvanceStageTimer remains 83/83 bytes with 12 differences in the increment
register sequence; all four fields resolve. One natural member-update/return
formulation in a private overlay retained eight exact tween owners but made
the timer comparison worse (14 differences). It was rejected without changing
tracked source. The 59-byte setter matches as support only, without credit.


The scene state's actual refresh at `0x41E230..0x41E285` is now exact as an
independent primary TU: all 86 bytes and three fields, plus ten following
INT3 bytes outside the owner. Only `refresh-scene-state` needed cold replay;
all eight positive/negative controls pass. It increments both unsigned frame
counters, adds -1 through the actual timer helper, and clamps negative time
to zero with previous=-1. A clear initialization flag first installs the
default scale; an already initialized timer preserves its existing scale.
The condition reads the state's timer member; reset operations use its cached
subobject. Ordinary source types/ABIs suffice; no register constraints were used.

Timer addition `0x463E60..0x463EBF` is fully authored as a 106-byte candidate
against 96, all four fields resolved, 68 differences. It has no initialization
guard. Outside the near-unit scale interval, the multiplication is rounded to
float before the separate addition/conversion. No exact credit. The extended
native fixture passes 15972 complete guarded additions and 15972 state updates
over finite scales/deltas/fractions, threshold neighbors, four alignments,
initialization flags and counter wrap. The original 11556 lifecycle cases now
also exercise actual refresh when enabled; startup/clock/cleanup/heap/audio/
spawn paths remain excluded. Linking those real dependencies changes the full
scene primary to 1223/1276 bytes, all 94 fields resolved, 1191 differences.
Its source and table boundaries are reviewed without additional exact credit.
Accepted coverage is now 71 owners, 16902 bytes and 564 resolved fields.


Scene clock `0x44F5F0..0x44F6F3` is now a complete 260-byte candidate owner,
with both returns and twelve following INT3 bytes reviewed in read-only Ghidra
and disassembly. The independent primary is 272 bytes with all 26 fields
resolved and 260 differences. Its real scene-call context removes explicit
stack realignment (266 bytes, 206 differences), but retains different local
slots and floating comparison scheduling. No ABI/type/local-order matrices,
frame padding or code patches were used; no exact credit.

The physical runtime view extends to frequency +0xB20 and origin +0xB28,
rooted at the same `g_MainRuntime`; it does not establish the full allocation
size. Lock/depth index five is conditional on flag 0x8000. A separate double
at `0x4D3830` is the minimum sample. Frequency != 0 uses signed 64-bit counter
difference divided by frequency, updates the minimum if lower, then returns
sample-minus-minimum. The fallback converts unsigned timeGetTime to double,
compares its raw milliseconds to that same minimum, then returns
`(milliseconds - minimum * 1000.0) / 1000.0`. Preserve that unusual formula.
The unsigned high-bit conversion and lock-call rounding are observable.

The native fixture passes 35280 complete guarded comparisons, including
bitwise double returns, API order/depth traces, both sampling branches, large
and negative signed counter inputs, unsigned tick boundaries, finite minima,
byte-depth wrap and three x87 precisions. Deterministic clock adapters feed
both unchanged target instructions and source; only the source clock TU's
import spellings are adapted in this private fixture. Lock adapters invoke
actual Win32 critical-section procedures. All bindings/IAT cells live in the
fixture workspace; the mapped target is unchanged. Actual clock sampling,
clock initialization and full-game timing remain unverified.

The 11556-case scene fixture now includes actual clock calls with those
adapters, exercising the start-time write before the frame-zero early exit;
its heavy startup/replay, cleanup, audio and spawn paths remain excluded.
Scene stays 1223/1276 with all 94 fields resolved and 1191 differences. The
loader-zero minimum adds an eight-byte uncredited data span: seven state/
string spans now match 292 bytes. No accepted producer changed, so no cold
replay was required for this clock checkpoint. Evidence uses `scene-clock-*`;
full caller evidence remains `scene-lifecycle-*`.


Stage animation initialization `0x406190..0x406285` is independently exact:
246 complete bytes, including four LEA alignment bytes omitted by Ghidra's
body, and all three fields. Only `initialize-stage-animations` needed cold
replay; eight controls pass. The captured manager at `0x4B6778` is the stage
script owner, distinct from replay at `0x4B6774`. It enables three task flags,
marks each object at +3, traverses records from +0x1C until a negative opcode,
resets/initializes consecutive 0x4BC VMs and stores their short indices.
Record size and script are signed shorts. Script/document reads precede VM
reset; width +0x4A5 is written before height +0x4A4. Current frame +0x4C is
finally copied from +0x1C, even for a nonpositive object count.

The 1440-case native fixture compares complete guarded stage/object/record/
VM/task/document/script/input storage. It covers signed empty counts, variable
record lengths, multiple objects, task aliases, timer flags and both actual VM
initialization early returns. The interpreter page is inaccessible and source
entry aborts. Script interpretation, invalid/cyclic strides and short VM-index
wrap remain excluded. DelayStageScene is 103/103 bytes with three resolved
fields and 26 differences; ResetSceneInput is 51/67, six fields, 49 differences,
including both indexed absolute array bases. Neither receives exact credit.

The real scene caller now links these implementations: 1208/1276 bytes, all
94 fields resolved, 1225 differences; its 11556-case bounded fixture passes.
The controller pointer is renamed `g_SceneController`, avoiding the older
photo scene-index declaration's conflicting C++ identifier. Accepted coverage
is 72 owners, 17148 bytes and 567 fields. Reproduction uses `stage-script-*`;
`scene-startup.c` and its read-only recovery retain the wider dependency leads.


Message initialization `0x4517D0` includes 1129 code bytes, three LEA alignment
bytes and nine jump entries at `0x451C3C`, ending at `0x451C5F` (1168 bytes).
The initial inventory omitted the table. All cases create active tick tasks
at priority 15; kinds 0/2/3/4/5/6/7 also create draw tasks at the last argument's
priority. Kinds 1/8 retain the previous draw pointer. Kind 3 writes +0x18=255.
The tick removal callback is then installed, time is assigned zero/previous
-1 with conditional scale initialization, and shared argument fields are set.
Invalid kinds retain the existing tick pointer and still execute that tail;
a zeroed fresh message would fault. No extra validation was introduced.

The primary source is 348/1168 bytes, all 54 target and 37 source fields
resolved, 1162 differences. It uses the real task creation/registration graph;
wrappers remain out of line unlike the target. One natural local-inline helper
trial also stayed out of line and introduced eleven foreign calls; it was
rejected. No forced ABI, padding or byte edits were used. The 0x44 factory
`0x451720` returns its allocated pointer (73/80 bytes, three fields, 29
differences); its timer flag clear before zero-fill is preserved. Replay
startup `0x406290` captures its owner before creation, creates kind two with
draw priority eleven, sets delay 30 and flag two (262/159 bytes, eleven/six
fields, 259 differences). No owner in this family receives exact credit.

The native fixture passes 15840 guarded initializer/factory/replay cases over
all nine kinds, invalid direct kinds with a valid existing tick, signed
priorities, timer flags, existing list shapes and three byte patterns. Both
sides canonicalize callback/remove pointers by an explicit twelve-function
identity map; callback execution is excluded, and this normalization supplies
no byte-acceptance evidence. Whole message/replay storage, all allocation
payloads/guards, lists, six existing tasks, runtime and allocation order agree.
Original CRT normal-heap-mode-one and real registration execute using fixture
allocation adapters. Globals/IAT/rebased jump cells are fixture-owned data;
no target image/code is changed. Failure, actual heap ownership, locks and
callbacks remain unverified. The wider scene is now 1211/1276, all 94 fields
resolved, 1226 differences; its bounded 11556 cases still pass.

Six absent callbacks at `0x450C50/0x451160/0x451240/0x451300/0x451400/0x451570`
are recovered read-only with complete local branches and their following gaps.
Two omitted neighbors are also reviewed: delete helper `0x451770` (19 bytes)
and exit-mode/timer reset `0x451790` (59). All eight are inventoried without
source/exact credit; callback bodies remain genuine declarations. Evidence
uses `scene-message-*`, `scene-startup.c` and `message-callback-*.asm`. Future
work can follow the tick/alpha/shake and renderer relationships from these
bodies rather than repeating inline/local-order experiments. The photo
character/scene scalars still need unifying with GameState +0x34/+0x54.


Photo character `0x4B308C` and current scene `0x4B30AC` are now reads of
GameState +0x34/+0x54, sharing the player's actual state root. The obsolete
`g_ActiveCharacter`/integer `g_CurrentScene` declarations are removed. The
0xC0 root's initializer and offsets remain byte-identical; its 192 bytes plus
the minimum-clock's eight loader-zero bytes compare exactly without credit.
Only the eight best-shot/queue selectors and `refresh-scene-state` needed cold
replay; all nine remain exact and 56 positive/negative controls pass.

The new guarded readback fixture passes 3456 cases across finite dimensions,
three pixel widths, padded pitch, both characters and texture indices. COM/
heap adapters alter selection after allocation and selection/manager after
LockRect, exercising cached manager versus reloaded global fields. Entire two
score managers, state, camera/document/texture entries, buffers and event traces
agree. Original CRT uses a minimum one-byte heap request and fifteen forward
memcpy jump cells; only fixture data is initialized/rebased. No target code is
changed. Real GPU, failures and actual heap ownership are excluded. Readback
remains 351/350 bytes (twelve fields, 314 differences); save remains 1440/1440
(72/70 fields, 744 differences). Neither receives exact credit. Reproduction
and current proofs use `photo-state-*`; no full save-I/O claim is made.


Message fade-out `0x450C50` and fade-in `0x451160` now independently match
all 93/130 bytes and four/five fields. Their actual initializer stores the
function addresses as TaskCallback pointers; the producer includes that real
escaping context. The global abort word is `0x4D0910`. Fade-out clamps negative
alpha and returns seven at duration; fade-in reaches alpha 255, runs until
signed wrapping duration+2, and pauses advancement for controller bits zero/two.
Exit-mode `0x451240` still advances without the global abort test; its +0x2C
mode selects an eight-frame fade. It remains 123/123 bytes, seven fields,
50 differences. Shake `0x451570` is 335/361, fourteen fields, 319 differences.
It checks controller flags, advances time before testing phase boundaries,
uses unsigned decay-end conversions, and samples both camera offsets through
the shared random state. All fields are resolved; neither candidate is credited.

NextRandom32 `0x463880..0x463918` is independently exact as a primary TU:
153 bytes, eight fields, both conditional critical-section-ten paths. It
increments calls by two, applies the ushort XOR/subtract/rotate recurrence
twice and returns the two pre-rotation scrambled halves. The final rotated
seed is stored. This is the same `g_TextRandomState` used by text noise, whose
16-bit helper returns the rotated seed instead. No duplicate random state was
introduced. Abort/state data add twelve loader-zero bytes without code credit.
The neighbor `0x463920..0x4639B8` is byte-identical, with seven following INT3
bytes; its distinct caller/API role is unresolved and it receives no source
or exact credit. Read-only recovery is `message-random.c`.

Only the three new exact selectors needed cold replay; all 24 controls pass.
The native fixture executes all four complete tick owners in 188496 guarded
cases over finite phases, abort/controller flags, scales and three x87
precisions. It compares complete message/controller/runtime/shared-RNG storage.
Another 197376 cases cover every 16-bit seed, counter/depth wrap and actual
Win32 locking. Nonfinite/overflowing float conversions and selected invalid
zero-divisor shake states remain excluded. No target code is changed.
The factory/replay fixture was also rebuilt with the four real tick bodies
linked; its 15840 cases still do not execute callbacks. Renderer, cleanup and
task-dispatch integration remain open. Evidence uses `scene-message-tick-*`
and `random-32-primary-*`. Exact coverage is now 75 owners, 17524 bytes and
584 fields; original TU partition and whole-product closure remain unproven.


Message lifetime now uses genuine task cleanup. The complete `0x451C60` owner
is 166 bytes, sole return at `0x451D05`, followed by ten INT3 bytes; no hidden
EH, table or shared tail. It reads tick +8 and the manager before the first
lock, then reloads draw +0xC and the manager after tick removal. The natural
C++ destructor is also 166 bytes, all 19 fields resolved, with four differences
from the private LTCG call-register assignment to RemoveTask. Do not force
registers to erase them. The null-safe `0x4516E0` delete callback is 27 bytes
with both fields resolved and diagnostic zero difference; it remains
uncredited support. Existing task RemoveTask does not invoke remove callbacks.
Dispatcher captures next before calling a task, so a return-seven callback can
remove its own task and message without a subsequent access to that task.

Kind-one `0x451460` is the complete 265-byte shake owner (seven following
INT3 bytes). It advances time before the duration test, wraps value1-value0,
rounds multiply/divide/add through three float assignments, and draws both
camera offsets using shared NextRandom32 modulo three. The complete primary
Ob2 diagnostic is zero difference with all eleven fields; official cold
acceptance remains pending. Kind-four `0x451350` is complete at 175 bytes
(one following INT3), reads the top color byte before abort, fades unsigned
alpha, decrements the repeat count and resets its timer before continuing.
Its natural candidate is 181 bytes/five resolved fields/41 differences.
Neither has EH or local tables. Full Ob2 support can inline the timer into
kind-six (202/123, ten source/seven target fields, 136 differences); this is a context
change, not a newly accepted owner or original TU-partition evidence.

The expanded six-tick fixture passes 280368 guarded cases over three x87
precisions; its 197376 shared-RNG cases still pass. A separate 2160-case
fixture executes complete original destruction, removal, all six tick bodies
and the 352-byte dispatcher including its nine jump entries. It compares whole
guarded message/task/manager/neighbor/controller/runtime/random storage and
free order, with every ownership combination, null/alias/unlisted slots,
manager replacement during first free, real recursive Win32 locking and byte
depth wrap. Original CRT normal free paths use fixture HeapFree bindings.
Release preserves storage for comparison; this does not prove actual heap
ownership. Only fixture data cells are rebased, no target code/image is
changed. Draws, allocation failure and whole-game closure remain excluded.
Evidence uses `scene-message-lifetime-*` and `scene-message-six-ticks-*`.

The gaps immediately around destruction also contain two separate uncredited
entries: `0x451700..0x451712` (delete-and-return-pointer, thirteen following
INT3 bytes) and an isolated RET at `0x451D10` (fifteen following INT3 bytes).
Their caller/API roles remain unresolved; neither is folded into a neighboring
owner or implemented for trivial match credit.


Kind-one linear shake `0x451460` is now accepted across all 265 bytes and
all eleven fields as a complete public primary PE/MAP/PDB owner. Its Ob1
producer contract is identical to the fade ticks' just-replayed context:
same source, recursively hashed inputs, profiles, supports, entry, tools and
linked artifact family. The official comparator validates that cold receipt;
no redundant compile or source change was needed. Eight positive/negative
oracle controls pass. No helper or neighboring RET receives credit. Current
coverage is 76 exact owners, 17789 bytes and 595 fields; the authored-code
denominator, original TU partition and whole-product closure remain open.
Evidence: `scene-message-linear-shake-cold-comparison.json` and
`scene-message-linear-shake-oracle-controls.log`.


Pulse tick `0x451350` now matches the complete 175-byte primary owner and all
five fields. Expressing repeat exhaustion directly before the alpha-zero
write reproduces the original memory comparison and shared return path;
there is no padding or ABI change. Targeted replay of the five related units
passes with 40 positive/negative controls. In addition to the six-tick matrix,
294912 guarded pulse cases cover every alpha byte, finite VC9 conversions,
repeat reset and x87 control-word preservation at three precisions. The 2160
lifetime/dispatch cases pass again. Exact coverage is 77 owners, 17964 bytes
and 600 fields; whole-product closure remains open. Evidence uses
`scene-message-pulse-*` and the refreshed `scene-message-tick-runtime-proof.json`.


The full rectangle renderer `0x450CB0..0x450EA2` and batch submission
`0x458ED0..0x458FA4` now independently match as cold primary owners: 499/213
bytes, fourteen/eight resolved fields. The first minimal call graph had
incorrectly specialized Flush's real object input to g_AnimationManager.
Retaining that independent object input and the real initializer's escaping
TaskCallback addresses reproduces both complete owners naturally. Interfaces
retain real rectangle/color/object inputs; no register assignments are forced.
The same animation-manager root at 0x4D0CB4 is used, with a narrow physical
view covering cache bytes +0x4BD648..4F, pending quads +0x4BD6A8 and batch
base/begin pointers +0x83D6AC/B0. No duplicate manager state is introduced.

Flush tests the captured object's pending count but uses the reloaded global
manager for the stage-mode cache. It submits triangle lists with 28-byte
vertices, increments captured-object drawCalls at +0xAC, reloads batchBase
after the device call and clears pending quads. Rectangle construction occurs
after flushing, uses a four-vertex XYZRHW/diffuse strip with 20-byte vertices,
selects diffuse color/alpha, sets inverse-source-alpha destination blending,
and invalidates the reloaded manager's cache before restoring texture-stage
operations. Device pointers reload between COM calls. The base draw callback
flushes before viewport setup, preserves viewport MinZ/MaxZ and reads message
color after SetViewport. Other callbacks use the observed inset bounds;
pulse masks value1's high color byte, while other draws OR value0 unmasked.
All five are complete candidates: base 132 bytes/seven differences, the other
74/81/64/74-byte owners each have two stack-allocation differences. None is
credited. The separate 517-byte per-corner-color renderer at 0x450EC0 remains
unimplemented; the intervening three-byte identity entry at 0x450EB0 remains
unclassified and receives no credit.

Seven related units pass cold replay and 56 positive/negative controls.
The 17640-case native render fixture captures full D3D state/viewport/vertex
traces, six complete committed manager pages with inaccessible holes,
guarded message/rectangles/buffers and full runtime/device state. Cases cover
an initial global manager distinct from Flush's object, empty/pending batches,
cache modes, colors, callback-driven manager/device/data replacement, counter
wrap and ignored HRESULT failures. Only fixture-owned constants, globals and
COM data are bound; original code/image is read-only. Actual GPU output,
unseen manager storage and whole-game closure remain open. Exact coverage is
79 owners, 18676 bytes and 622 fields. Reproduce with `scene-message-render-*`
and `animation-batch-primary-*` evidence; generated progress is updated.
