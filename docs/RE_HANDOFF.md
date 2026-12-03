# TH125 handoff

Read [AGENTS.md](../AGENTS.md) first. The laser base and all three derived
constructors are exact, as is the playfield margin check used by capture.
The broader capture/split owner remains open.

## Authoritative state

| Item | State |
| --- | ---: |
| Complete exact owners | **190** |
| Accepted owner bytes / resolved fields | **36369 / 1346** |
| Origin and boundary reviewed | **356 / 2061 candidates (17.27%)** |
| Manifest-linked producer families | **113**, receipts current |
| Runtime proof records | **49 recorded-hash current / 92 historical** |
| Missing recorded proof inputs | **0** |

Acceptance is defined by `config/matches.csv` and `config/match-units.toml`;
origins/extents are separate ledgers. Reviewed candidates, source counts and
runtime cases are not exact coverage. The full game has not been rebuilt;
100% exactness, original TU/link partition and whole-product fidelity remain open.

The target is the private Japanese `resources/th125.exe`, 743424 bytes, SHA-256
`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
Use VC9 RTM, CPU 5, TH125's own Wine prefix/lock and bounded jobs. No REA;
IDA only when connected to this exact target. Keep originals, toolchains,
prefixes and databases intact. Local English commits use `gpt-6.1-sol: ...`;
never push without an explicit request.

## Animation script operands

The integer read and float/integer destination resolvers at
`0x4541F0`, `0x4542D0` and `0x454380` are exact, including their
switch tables and the first two index maps (477 bytes, 46 fields).
The float resolver truncates before dispatch; both destinations
return the original operand address for unrecognized values. The
integer reader's random selector `10022` uses `flags2 & 2` to choose
between the adjacent RNG states. The probe follows the interpreter's
masked argument paths; this does not reconstruct the interpreter.

The three float RNG wrappers at `0x4639F0`, `0x463A20` and
`0x40F470` are exact (134 bytes, 11 fields). They draw once, and the
scaled signed result narrows the signed unit draw before multiplying
by the range. Their float operand reader at `0x453FB0` is also
exact (568 bytes, 48 fields), including the 26-entry switch table.
Separate calls in the angle selector let VC9 merge the branch tails
with the native pi push and x87 reload order.
`.analysis/animation-script-float-runtime/` compared
49,152 pairs over both CRT conversion paths and 12 x87 modes each.
It used synthetic VM/camera values and both RNG states with locking
disabled. Wrong RNG selection and wrong angle range both fail case 12.

The quad point helper at `0x4543F0` is exact (52 bytes, two double
constants): divide by 640/480, narrow both components, then clamp
negative results only. The local fixture compared 12,288 pairs across
12 x87 precision/rounding combinations, including raw special values,
exception bits, stack depth and output canaries. The wrong-height
control fails case 5. It does not exercise GPU projection.

Indexed sprite binding at `0x4538C0` is exact (395 bytes, one double
constant). It rejects unloaded or busy documents, writes the low
16 bits of the index to the VM but uses the full index for lookup,
then updates UVs, dimensions and three matrices. The guarded local
fixture compared 9,216 pairs over 12 x87 modes; truncating the index
fails case 11, and using texture width for the Y scale fails case 3.
It uses synthetic sprites and does not exercise drawing.

The packed quad dispatcher at `0x45BE90` writes four consecutive
12-byte vectors, not four render vertices. Modes 0/1 select snapped
and rotated geometry; 2/3 share the unsnapped path; higher modes
leave the output alone. The source switch table and all three call
paths match. VC9 moves the three register saves after the range guard
instead of before it. All 12,288 native-leaf dispatch pairs passed
(all 32 mode values); rotating mode 3 fails case 97. This compares
the dispatch, not the three nonexact leaf implementations.

## Background audio command queue

`EnqueueBgmCommand` at `0x4536A0` is exact (151 bytes, eight fields).
It inserts into the first of 31 writable slots and never fills slot 31,
which the consumer can shift down. It copies the command name through
the first NUL and resets the phase. Enter and leave each test the live
locking flag. The guarded fixture compared 4,096 pairs with fake lock
callbacks, including a callback that fills the original free slot.
Writing to slot 31 fails case 32; caching the lock flag fails case 161.
Playback and the consumer at `0x452CE0` are outside this proof.

The worker entry `0x4535E0` is exact (177 bytes, seven fields) in
the thread-creation context with the actual pump as normal COFF.
It drains the message queue even after WM_QUIT, pumps only when an
event wakes a playing player, and clears the pumping flag on the
newly loaded player after the call. The local fixture compared
1,024 pairs with fake wake/message callbacks and both real pump
bodies restricted to the write-overlap guard. Stopping the drain
at WM_QUIT fails case 1; clearing a cached player fails case 9.
It does not exercise real scheduling, PCM refill, or a player
becoming null during the pump.

`PauseBgmPlayback` at `0x4663F0` is exact (117 bytes, two fields).
A missing buffer table leaves resume-pending untouched; an inactive
player with a table clears it. Active pause returns the buffer Stop
result, saves the sought stream's file position, then reloads the
stream for conditional close. Across 2,048 pairs with fake COM/file
calls, merging both reject paths fails case 2 and closing the stale
stream fails case 13.

The file opener `0x466A20`, clip loader `0x466B10` and resume
`0x466470` are exact (433 bytes, 14 fields). The looped pump context
keeps the real seek mode argument live. The retail trace at
`0x466DF0` is a real no-op and gets no exact credit. Resume clears
its pending flag before reload and attempts Play even after reload
failure. The `bgm-clip-runtime` fixture compared 4,096 pairs across
open, clip load, resume and selection with fake file/COM callbacks,
including format and buffer replacement.
Caching the format fails case 129; abandoning resume on reload
failure fails case 2066. No real archive or audio device was used.

Track lookup `0x4523C0` is exact (215 bytes, four fields including
the GS cookie and check). It uses the last forward slash, or the
last backslash only if there is no forward slash. The name comparison
is bytewise and stops at the empty-name sentinel; a miss returns
track 0. The guarded fixture compared 4,096 pairs. Reversing separator
precedence fails case 99; ignoring case fails case 483. Named track
selection `0x4525E0` is exact (69 bytes, eight fields). It rejects
a missing player, then loads the chosen track at offset zero and
ignores the load result. Always selecting track 0 fails integrated
case 3089. The actual retail trace at `0x453840` is a no-op and
gets no exact credit.

Buffer rebuild `0x465CD0` is exact (353 bytes, six fields), and the
16 referenced bytes of `IID_IDirectSoundNotify` also match. It
releases old buffers through the live table and creates replacements
with 16 notifications each at the last byte of their segment.
The fixture compared 2,048 pairs under fake DirectSound callbacks,
including table and count replacement and Create/Query/Notify errors.
Using segment boundaries fails case 17; clearing a stale slot fails
case 1169. No allocation exhaustion or physical device was tested.

Native RTTI names identify `CSound` and `CStreamingSound`. The base
destructor at `0x465E40` and their two vtable-backed deleting owners
at `0x465CB0` and `0x466580` are exact (199 bytes, nine relocations)
with normal VC9 COFF and `/Ob2`. They release through the live buffer
table, close only an owned file stream, and free the player only when
delete bit 0 is set. Both vtable paths passed 2,048 paired cases.
Skipping invalidation fails case 257; clearing a stale table fails
case 129. The unreferenced 11-byte derived destructor body is not
credited. This does not establish the original RTTI or link layout.

The `CSound` and `CStreamingSound` constructors at `0x465C30` and
`0x466550` are exact (167 bytes, five fields) in the streaming
factory context. VC9 specializes the base count to one buffer.
The constructor publishes the base vtable and stream, refills,
rewinds the live buffer regardless of the refill result, and clears
playing/resume state. The derived constructor publishes its own
vtable and zeros the four streaming counters. Across 2,048 paired
cases with the real refill bodies and fake DirectSound, skipping
refill fails case 1 and rewinding a stale buffer fails case 129.
No allocation-failure or actual audio path was exercised.

`StopPlayerCameraSound` at `0x452C50` is exact (133 bytes, six
fields). Negative indices stop all 69 voices immediately, saving
only the playing bit and reloading the buffer after its status call.
Nonnegative indices mark a pending stop at the first hole or matching
ID. The local 4,096-pair fixture uses fake DirectSound methods;
skipping voice 68 and stopping a stale buffer both fail case 1.

Its dispatcher shares the play leaf at `0x4531F0`: stop, rewind,
set pan, apply cubic attenuation (or explicit mute), then play with
the live metadata flags. The candidate matches the native FP and
call sequences, but schedules the master-volume test before rather
than after publishing pan. The fixture compared 12,288 pairs across
both CRT conversion paths and 12 x87 modes with fake DirectSound
callbacks. A stale buffer fails case 2 and a quadratic curve fails
case 3. No audio device or real thread scheduling was exercised.

## Latest implemented frontier

These are complete **nonexact** owners; measurements describe retained cold
contexts, not original whole-link recovery. Their diagnostic producers
are retained under `build/match-linked/`.

| Source / target | Target / source bytes | Differences / bound fields | Private evidence |
| --- | ---: | ---: | --- |
| `AnimationDocumentLoad.cpp`, resource factory `0x45EDE0` | 454 /450 | 84 /20 | `.analysis/laser-manager/` |
| `BgmFade.cpp`, fade step `0x42B620` | 255 /245 | 191 /8 | Same |
| `SoundEffectPlayback.cpp`, play voice `0x4531F0` | 200 /200 | 10 /4 | `.analysis/vm-interrupt/production-sound-play-comparison.log` |
| `BgmBufferRefill.cpp`, PCM refill `0x465ED0` | 588 /575 | 547 /8 | Same |
| `BgmStreamRead.cpp`, stream read `0x466CD0` | 192 /167 | 180 /2 | Same |
| `BgmStreamPrime.cpp`, reset/rewind `0x4668F0` | 228 /225 | 179 /4 | Same |
| `BgmStreamPump.cpp`, ring refill `0x4666D0` | 543 /545 | 514 /6 | Same |
| `PlayerDestroy.cpp`, `0x435E30` | 465 /465 | 2 /40 | `.analysis/PlayerSystemRelease-destructor-*.json` |
| `AnimationVmInterrupt.cpp`, immediate delivery `0x460C10` | 128 /113 | 127 /4 | `.analysis/VmInterruptRetire-460c10-*.asm` |
| `LaserManagerUpdate.cpp`, traversal `0x420220` | 296 /292 | 252 /6 | Same |
| Same, tick callback `0x420380` | 92 /87 | 89 /6 | Same |
| `CurvedLaserInitialize.cpp`, `0x425240` | 1490 /1305 | 1438 /27 | `.analysis/curved-laser-initialize/` |
| `AnimationBulletInitialize.cpp`, `0x453C90` | 246 /233 | 225 /4 | Same |
| `CurvedLaserPointSelect.cpp`, `0x426610` | 122 /134 | 131 /2 | Same; both motion TUs linked |
| `CurvedLaserMotionFirst.cpp`, `0x425E90` | 1065 /1105 | 1023 /12 | Same |
| `CurvedLaserMotionNext.cpp`, `0x4262C0` | 846 /857 | 747 /9 | Same |
| `CurvedLaserUpdate.cpp`, `0x4258E0` | 1456 /1409 | 1181 /32 | Same; two native references to 1.0 omitted |
| `CurvedLaserCapture.cpp`, `0x427350` | 1189 /1155 | 1076 /30 | `.analysis/curved-laser-capture/` |
| `LaserFactory.cpp`, `0x420400` | 208 /207 | 157 /7 | `.analysis/laser-construction/` |
| `LineLaserBounce.cpp`, `0x421160` | 974 /884 | 931 /29 | Same |
| `PhotoIntersection.cpp`, `0x464FD0` | 353 /346 | 188 /4 | Same |
| `PhotoPointCapture.cpp`, `0x464740` | 218 /221 | 184 /3 | Same |
| `CurvedLaserDraw.cpp`, `0x426690` | 911 /903 | 835 /39 | `.analysis/laser-draw/` |
| `AnimationQuadByMode.cpp`, packed quad dispatcher `0x45BE90` | 104 /104 | 11 /8 | `.analysis/vm-interrupt/production-quad-mode-comparison.log` |
| `AnimationVertexDraw.cpp`, strip `0x45B3C0` | 294 /301 | 298 /11 | `.analysis/animation-vm-vertices/` |
| Same, fan `0x45B820` | 246 /234 | 239 /10 | Same |
| `AnimationVmMode7.cpp`, draw `0x45A9C0` | 534 /544 | 506 /19 | `.analysis/animation-vm-mode7/` |
| Same, world helper `0x45A830` | 344 /363 | 350 /6 | Same |
| `AnimationVmMode6.cpp`, `0x45A1A0` | 1668 /1728 | 1637 /48 | `.analysis/animation-vm-mode6/` |
| `AnimationVmMode8.cpp`, `0x45ABE0` | 1411 /1429 | 1342 /29 | `.analysis/animation-vm-mode8/` |
| `AnimationVmDraw.cpp`, `0x45B920` | 1392 /1292 | 1333 /58 | `.analysis/animation-vm-draw/` |

Current runtime records, with their own dependency/domain limits:

| Proof directory under `.analysis/` | Paired cases | Distinguishing scope |
| --- | ---: | --- |
| `laser-manager-runtime` | 42240 | 12 precision/rounding processes; 38400 prior cases plus 3072 published-player releases and 768 failed laser initializations |
| `bgm-runtime` | 67584 | 12 precision/rounding processes; 49152 prior pairs plus 6144 each for stream priming, seeking and ring pumping |
| `vm-lookup-runtime` | 16384 | 10240 prior pairs plus 2048 each for the three script-child queries on guarded live roots |
| `animation-texture-clear-runtime` | 4096 | Guarded pitched clears and reentrant COM surface replacement |
| `laser-construction-runtime` | 64512 | 12 precision/rounding processes; 46080 factory/reflection cases with authored constructors and controlled initializers, plus 18432 direct intersection cases |
| `curved-laser-initialize-runtime` | 26112 | Prior 21504 initialization/ANM/motion pairs plus 4608 slot-2 updates with controlled action virtuals |
| `curved-laser-capture-runtime` | 39936 | 12 precision/rounding processes; slot 6, authored base/curved constructors and point checks, native animation/reward/CRT, controlled slot-1 split callbacks |
| `laser-draw-runtime` | 16896 | 24 math/precision/rounding processes; ribbon, head, raw FP, FP status/control and replaced point pages made NOACCESS |
| `animation-vm-vertices-runtime` | 3200 | Strip/fan guards, cache/root/device callbacks, raw payloads and unsigned count boundaries |
| `animation-vm-mode7-runtime` | 20352 | Per-vertex fog, shared matrices and post-submit RHW |
| `animation-vm-mode6-runtime` | 70656 | Fog/geometry reject effects plus retained mode-eight/dispatcher/photo cases |
| `animation-vm-mode8-runtime` | 39936 | Matrices/anchors/UV caches and callback-sensitive reloads |
| `animation-vm-draw-runtime` | 18432 | All encoded dispatcher modes and real photo callers |

Each directory retains `runtime-proof.json`, runner, fixture and negative controls.
Matching recorded hashes means the listed inputs match; it does not cover
unlisted inputs or establish GPU output, Windows parity or arbitrary programs.
The current audit is `.analysis/handoff-evidence-status.json`. The latest
bullet/reward cumulative proof is `.analysis/reward-draw/runtime-proof.json`;
its scope is separate from the newer laser/render proofs. Other camera/photo
families are indexed in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).

Critical implemented facts to preserve:

- Laser head writes **origin +0x42C**, preserving position +0x438. The initial
  wrong-field version fails case 1. Explicit angle pre-wrap matters with the
  bounded normalizer. U narrows after wide reciprocal addition; the early-step
  mutant fails at PC53 case 257 but is insensitive at PC24.
- Laser submission callbacks can replace count/threshold/point/vertex roots.
  Reload before head traversal; cached old points fault at case 514 after retirement.
- Mode-six owns its four-entry table: 1650 code bytes +2 alignment +16 table.
  Fixed camera supplies fog threshold/RGB; current camera supplies the span.
- Mode-seven uses fixed-camera position, preserves alpha, keeps submitting at
  full fog and resets RHW **after** submit. Its helper adds cached X/Y but replaces Z.
- Mode-eight anchor three preserves cached translation; V-only UV changes do
  not invalidate the target cache. Preserve late Z/sprite/global-root reloads.
- Fan has no strip-style leaf alpha/activity gate. It loads texture after state
  callbacks and flushes the current global manager. Strip's final stage-cache
  store reloads the global root after the API calls.

## BGM volume and fade

`SetBgmFadeVolume` at `0x4662E0` is exact (125 bytes, four fields) with
the fade caller supplying EAX/ECX under LTCG. Preserve the x87 float
narrowings in the quadratic master gain and the fixed -10000 mute path.
A linear-gain mutant fails case 2. The nonexact fade step visits modes
1, 2, 4, 3 and reloads the player after a buffer callback; keeping the
old player fails case 530. Paired tests observe callback arguments, state
and FP status/control, not actual audio output.

Playback stop at `0x466360` (129 bytes, one field) and worker shutdown at
`0x452980` (154 bytes, four fields) are exact together. Stop reloads each
buffer after its Stop callback before rewinding and ORs both results.
Shutdown posts quit before waiting, retries failed waits, closes both
worker handles and reloads the player for release. Rewinding a stale
buffer fails case 1091; omitting the worker wait fails case 1542. The
fixture controls handle operations and does not test thread scheduling.

The lost-buffer restore helper at `0x466120` (93 bytes, one Sleep import)
and buffer rewind at `0x4664C0` (52 bytes, no address fields) are exact in
the looped-start caller context. Restore checks status, then calls Restore
twice per retry: only a lost result from the first call sleeps, and only
the second result ends the loop. Rewind visits all buffers and ORs their
results. A single-Restore mutant fails case 2051; discarding earlier
rewind results fails case 2593. Idle lookup at `0x466180` (100 bytes,
one rand call) is also exact. Using the COM virtual call recovers the
ordering around the local status initialization. This helper reloads the
selected slot after GetStatus and uses one random draw when it finds no
idle slot. Seeded native/source CRT pairs verify that fallback; forcing
slot zero fails case 2433. Looped start `0x466250` is now exact
(133 bytes, five fields). Linking the real sound constructors with
the variable-repeat refill caller and fade paths recovers the refill's
EBX player argument. Looped start clears the fade before applying
volume and sets playback flags before Play. This does not match the
refill body itself.

The authored refill handles one locked region and either reads more
copies of the clip or fills its tail with silence (`0x80` for 8-bit PCM).
An empty first read fills the whole region with silence even when repeat
is set. Read and lock failures return without Unlock; an Unlock failure
does not change the return. The stream reader debits the requested byte
count before the file callback, even for short or failed reads. Direct
pairs cover memory and controlled file inputs and all three paths now
run on the recovered-buffer start. Debiting actual bytes fails case 3141;
omitting repeat fails case 3618; omitting recovery refill fails case 2945.
Neither read nor refill is exact. The fixture uses synthetic PCM and
file callbacks, not DirectSound devices or a real BGM archive.

`SeekBgmStream` at `0x466BE0` is exact (236 bytes, six fields) in its clip
selection and ring-pump context. A positive loop point takes priority over
the explicit file offset; memory-backed streams use the loop point or
start, never the explicit offset. After SetFilePointer, the file paths
reload the clip metadata and compute remaining bytes without checking
the seek result. Ignoring the file loop point fails case 4705; caching
the old metadata fails case 4961.

The stream prime resets four playback fields, restores the primary
buffer, conditionally refills it, resets the stream and rewinds the live
buffer. The ring pump guards the write-cursor window, rejects split lock
regions, seeks to the loop point on short reads and advances the ring
position modulo its size. It writes silence while draining and stops
once the playback count reaches the clip length. A stale prime buffer
fails case 4145; skipping ring wrap fails case 5329. Both callers remain
nonexact; the constructor and looped-start matches do not establish
their codegen or the refill body.

## Animation VM lookup

`FindAnimationVm` at `0x460B50` is exact (79 bytes, no address fields).
Passing the existing `AnimationVmId` value type preserves the native
stack argument; the scalar trial placed the ID in ECX. The native lookup
rejects ID zero before touching either list, returns the first active
match and only then searches the secondary list. A secondary-first
mutant fails case 6. The raw-ID member shares the same traversal for
older producer contexts. Older proofs recording the former lookup
source remain historical until rerun.

`SetAnimationInterruptById` at `0x460BA0` (102 bytes, two fields) and
`RetireAnimationVmById` at `0x460C90` (66 bytes, two fields) are exact.
The typed ID also preserves the stack argument in both wrappers.
Interrupt delivery sign-extends the callback argument and latches the
pending interrupt afterward, then uses the current child mode and links.
Retirement sets bit 29 without callbacks. Zero-extending the interrupt,
caching the parent child mode, and retiring only the parent fail cases
2050, 2066 and 4097 respectively. The immediate wrapper reloads the
child VM before calling the interpreter. That wrapper remains nonexact:
the candidate lacks the native aligned frame. The paired fixture uses
the native interpreter's inactive-script path only.

`ResolveAnimationVmId` at `0x460EA0` (21 bytes), value-ID placement at
`0x460CE0` (49 bytes), and reference-ID placement at `0x461020` (45 bytes)
are exact, with two fields each. The resolver returns the VM and clears
only stale IDs. Both setters write the three raw position words at +0x438
and never read coordinates on lookup failure. The dialog caller context
and a local typed ID snapshot recover the reference setter's registers.
Paired tests cover inaccessible coordinates on misses, duplicate IDs,
signed zero, infinities, NaNs and subnormals. Clearing live IDs and
omitting Z fail cases 5122 and 7170 respectively.

`ShowAnimationVm` at `0x460F90` and `HideAnimationVm` at `0x460FD0`
are exact (64 bytes and two fields each). They set or clear bit 1
of the flags word without touching other bits, propagate only to
direct children, and skip propagation when child mode is nonzero.
The fixture detects ignoring that mode (case 8202) and clearing the
whole flags word (case 9218). The adjacent 15-byte handle-retirement
wrapper at `0x461010` has no observed incoming reference and is not
credited.

The three script-child queries at `0x4613D0`, `0x461410` and `0x461460`
are exact (53/75/38 bytes, 0/2/3 fields). The pointer query skips the
root for wildcard `-1` unless its script matches exactly; the ID query
accepts the first entry for `-1`, including the root. Script indices
are sign-extended, not compared as truncated requests. Returning the
root in both cases fails case 10245; skipping it in the ID query fails
case 12293. Tests use valid roots: the native handle queries clear a
missing root ID but still enter the traversal and can fault.

## Animation texture clear

`ClearAnimationTexture` at `0x4611F0` is exact (115 bytes, one memset
call). The scene-list callers acquire level zero, read its height, clear
`Pitch * Height` bytes of the full lock, then unlock and release the
live surface. The guarded fixture uses fake COM outputs that can
replace the surface during the calls or clear it during UnlockRect.
A width-based clear fails case 2 and locking the original surface
after replacement fails case 17. No real device is exercised.

## Laser manager lifecycle

`CreateLaserManager` at `0x420170` is exact (106 bytes, seven fields).
The 0x494-byte object constructs the sentinel at +0x10, then clears the
whole manager, seeds the ID at 0x10000 and publishes the global.
`InitializeLaserManager` at `0x41FF80` is exact (250 bytes, 11 fields).
It loads `bullet.anm` in slot 6, registers tick/draw at 0x16/0x1D and
installs the sentinel tail. Binding a reference to the destination
member before loading recovers the native EBP setup. The player/photo
callers recover ECX/EBX for the load and ESI/EBX for task registration.
On a synthetic archive miss the loader publishes an empty slot, and
the initializer clears its document pointer, logs and returns without
registering tasks. Omitting the log fails case 3457. The destructor at
`0x420080` is exact (231 bytes, 21 fields). It removes both callback tasks,
caches traversal next before virtual release, and unlinks using each node's
live neighbors.

`LoadAnimationDocumentSlot` at `0x45EFB0` is exact (124 bytes, eight fields)
in that combined context. A cached document returns without clearing its
busy counter; the reset mutant fails case 2. A new document sets busy and
checks runtime flags before each sleep. The immediate slot-23 loader at
`0x45ED90` is also exact (69 bytes, five fields). The texture/chunk probe
recovers EDI for synchronous `AdvanceAnimationDocument` calls and preserves
the filename-in-ECX factory call in both loaders. The factory itself still
differs (454 target / 450 source bytes, 84 differences, 20 fields bound):
the scan setup now matches; the final loop omits the first native null
test and folds the repeated test into pointer addition. Direct factory and
uncached preload pairs cover multiple chunks, absent archive entries,
bad chunk versions, rejected slot indices and the ordered busy/flags wait.
The missing-entry path publishes a zeroed document before returning null.
Moving publication after the data check fails case 2561; skipping wait
rechecks fails case 2567. Archive reads remain native on both sides, and
the sleep adapter is deterministic.

`LoadAnimationChunkSource` at `0x45F030` is exact (221 bytes, 12 fields)
in the mixed document/texture context. Its native factory caller recovers
the file in ECX and index in EBX. The paired fixture now executes the
authored parser for uncached loads and tests it directly across all eight
fixture texture records: version failure, embedded and reserved names,
and a real read or miss against a synthetic file. Writing the size into
texture zero fails case 2695; opening a reserved name fails case 2690.
Synchronous decode and GPU work remain outside this proof.

The document queue pump at `0x45F520` is exact (135 bytes, four fields).
It processes at most one busy document, lowest slot first, and returns
-1 on a failed advance. The fixture pairs empty, idle, successful advance
without decoding, and version failure; skipping slot zero and ignoring
decode failure fail cases 2817 and 2881. The pending-destroy path is not
exercised: the native code reloads the just-cleared slot before the flag
store and can fault. The independent discard at `0x45F5F0` is exact
(51 bytes, two fields); it has no observed incoming reference, but its
cleanup/reload/delete sequence also occurs inline in teardown callers.
The fixture covers invalid and empty slots, null source data and
reentrant texture Release callbacks that replace or clear the slot.
Deleting the stale pointer fails case 3078; excluding slot 31 fails case
3197. This fixture does not run the queue's post-discard flag store.

The task-removal callee at `0x461C40` is also exact (125 bytes, one field)
in normal COFF. The native ABI is manager in ECX and task in EDX, which
conventional member fastcall preserves. All-LTCG experimental links
reversed those registers even with the declaration. Linking the exact
normal object as support recovers both calls in the destructor and
preserves the exact factory. This does not prove the original TU split.
The same support cuts the player destructor to two differences: the
address of the four effect VMs goes through ECX rather than EAX before
the vector destructor call. All 40 owner fields and 103 auxiliary EH
bytes were compared. The 1536 normal-path pairs cover task removal,
document unload versus marking and buffer frees; omitting document
marking fails case 2945, and leaking player data fails case 2953.
The body remains nonexact, and exception unwinding was not executed.

The standalone published-player release at `0x4360D0` is exact (28 bytes,
three fields). It retains the instance across destruction, which clears
the global, then frees the original allocation. The paired fixture
covers empty, live and repeated release and checks that publication and
all six owned buffer fields are clear before the heap free. Freeing the
cleared global or freeing before destruction fails case 3201. The real
release caller and document-marking caller also give a smaller linked
context that reproduces the destructor's two remaining differences and
its 103 exact auxiliary EH bytes. Local-pointer, early-return and
explicit inline effects-destructor variants did not change those bytes.

All 15 previously accepted units that include the changed task header
still match. Direct callback runtime suites and the manager fixture were
rerun; other proofs recording that header are historical until rerun.

The same normal-COFF support matches the full tick dispatcher at
`0x461870` (352 bytes, 26 fields), draw dispatcher at `0x4619D0`
(280 bytes, 24 fields), and locked removal wrapper at `0x461BF0`
(76 bytes, nine fields). Keep both jump tables in their owning dispatcher:
the zero-result block precedes the one-result block in native order.
The 76-byte wrapper duplicates the inline lock path and has no observed
incoming reference. The list clear at `0x461AF0` (106 bytes, nine fields)
caches next before deleting the current task. The standalone shutdown at
`0x461B60` (43 bytes, five fields) is also exact: stop the worker, set paused,
dispatch tick, then clear tick and draw. Its manager-first clear calls
naturally recover the native root/manager argument placement. The
standalone shutdown has no observed incoming reference; the clear helper
also has two calls in the main runtime teardown.

The draw callback at `0x4203E0` (25 bytes) and its separately delimited
tail-called traversal at `0x420350` (45 bytes) are exact. The callback tests
scene flag 4; the traversal caches next before virtual drawing and skips
state 1. The traversal and both callback entries were missing from Ghidra's
function inventory; they were added after full span and xref review. The
tick callback at `0x420380` and update at `0x420220` are not exact. Tick
blocks scene bits 1, 4 and 0x400; bit 2 still updates with a temporary zero
global scale. Update checks the remove byte with unsigned wrap, then state 1,
then the virtual update result. Removal caches the traversal successor but
unlinks using live neighbors after virtual release, decrements count and
repairs the tail. Survivors advance the startup timer and set +0x7D.

The paired fixture uses the cached animation-document path and observes
task links, whole heap/object memory, callback order and FP state. Stale
teardown links fail case 5, not restoring the global scale fails case 517,
and loading the draw successor after the callback fails case 1029. It uses
controlled laser virtuals. A synthetic missing archive entry exercises
initialization failure, not physical disk or texture decode failure.

## Curved-laser capture and layout

RTTI proves **`LaserCurveInf` derives from `LaserDataInf` at offset zero**.
The vtable starts at `0x49EF6C`; 22 contiguous function entries are observed.
Draw is slot 3. Native allocation in the split path is **`0xFF8`**, not `0xFBC`.
The old draw view/test buffer is intentionally only the accessed prefix.

| Observed member / operation | Address / offset |
| --- | --- |
| Base timer / current age | +0x3C /+0x40; the draw view calls +0x40 `headThreshold` |
| Derived configuration | +0x454, 0x1E8 bytes |
| Body / head VM | +0x63C /+0xAF8, each 0x4BC |
| Points / vertices pointers | +0xFB4 /+0xFB8 |
| Embedded 0x3C-byte action node | +0xFBC through +0xFF7 |
| Base constructor | `0x41FE10`, 123 exact bytes / 3 fields; startup timer at +0x14, 18 stride-0x34 timed records from +0x84, trailing timer at +0x438 |
| Curve constructor | `0x420560`, 62 exact bytes / 5 fields; EAX input, base ctor, derived vtable, config clear, two VM ctors |
| Line constructor | `0x4204D0`, 62 exact bytes / 5 fields; line vtable at `0x49EF0C` |
| Infinite constructor | `0x420510`, 73 exact bytes / 6 fields; infinite vtable at `0x49EFCC`, 8.0f at config +0x2C, leaves +0x65C..+0x65F untouched |
| Factory | `0x420400`, 208 reviewed bytes; config in EDI, kind on stack; line/infinite/curve allocate 0xFB4/0xFD8/0xFF8 bytes |
| Virtual slot 0 | `0x426A20`, command interpreter; boundary/table review still required |
| Virtual slot 1 | `0x425240`, initialization and action-chain copy; 1490 bytes, complete nonexact candidate |
| Virtual slot 4 | `0x425880`, 96 exact bytes / 3 fields; releases action chain and both buffers |
| Virtual slot 2 | `0x4258E0`, per-frame update; 1456 bytes, complete nonexact candidate |
| Virtual slot 6 | `0x427350`, rectangle capture/split, 1189 reviewed bytes |

The constructor comparisons use the factory as support. VC9 LTCG chooses
native ESI for the base constructor and EAX for the three derived
constructors without fixed-register declarations. RTTI identifies the base
vtable at `0x49EEAC`; the base stores it before zeroing its storage. Each
derived constructor then installs its own vtable, initializes the config and
constructs its two VM members. The standalone factory itself is not exact.
Its seven observed calls are from `0x421160` (four) and `0x413110` (three).
The first is line-laser virtual slot 17. Its candidate tests the predicted tip,
checks all four strict edge conditions, and can publish two new lines at a
corner. Flag 0x10 suppresses spawning without suppressing the reflection
result or sound. Adding the authored reflection caller to the straight factory
probe did not change the factory's 207-byte producer or recover EDI. In the
paired runtime fixture the initializers are callbacks: they inspect publication
and can swap the global manager, raise the original manager's ID, or change
the parent reflection flags. Returning the pre-callback ID fails case 52;
omitting the vertical reflection's angle negation fails case 1961. Neither
caller is exact and native virtual initialization is outside this proof.

The intersection helper `0x464FD0` now has a full nonexact candidate. Its
reflection context naturally selects EBX/EDI for the two outputs, but local
slots and block placement differ. It uses the exact segment orientation body
and the exact `GetLineEquation` (`0x465140`, 105 bytes, one threshold field).
The near-vertical test rounds the X delta to float; slope and intercept use
the wider deltas. The intersection calculates Y without reusing the rounded
X, even if the two output addresses alias. The rounded-X control fails case
4006. See the complete cold comparison and native xrefs in
`.analysis/laser-construction/`.

Slot 6 has a full candidate. Its reward-margin dependency
`LaserCapturePosition::OutsidePlayfield` at `0x4283A0` is exact: 93 bytes and four
resolved constant references. All four field edges are inclusive; unordered
comparisons fall through. The slot-6 probe takes the member's address to
preserve the indirect-call ABI. The current comparison binds all 30 candidate
address fields; one outlined curve constructor call replaces five native
inline address fields. Bindings to semantic counterparts do not recover the
native LTCG register calls. Slot 6 is not accepted. Its runtime fixture
compares allocations, animation/reward state, the unshifted points, the complete
published split and config, and FP status/control. It does not exercise native
slot-1 initialization: the callback checks list publication, and can swap the
manager or change the parent for later splits. Omitting the manager reload
fails case 20; omitting the run offset from the new start frame fails case 7.
Slot 4 deletes the copied action nodes in order and frees the vertices
before the points. It zeroes both buffer pointers but leaves the embedded
action link untouched; the caller subsequently deletes the laser. The
clear-link control fails case 1538.

Slot 1 copies the full config, initializes body and head in order, allocates
vertices before points, applies the spawn-origin offset, and deep-copies the
supplied action chain or seeds the embedded default. It samples each point at
`startFrame - index`. A shared-chain mutant fails case 2 and a fixed-frame
mutant fails case 3. The runtime fixture checks the authored versus native
color-hook pointer and return separately before canonicalizing that pointer
in the object snapshot. This color callback at `0x428130` is exact (19 bytes,
no address fields): it finds the owner through VM +0x4B8 and returns its
signed saved color +0x1F0. The authored bullet ANM start preserves the
existing VM on valid scripts and clears it on busy or missing scripts.
Adding a reset to the valid branch fails case 6. The cold curve caller
naturally supplies ESI/EAX/ECX to this dependency, but the stack frame differs.

The point selector at `0x426610` is authored and nonexact. It dispatches the
first matching action, inclusive at start and exclusive at end, and ignores
unordered comparisons. An inclusive-end mutant fails case 69. The
following-point leaf at `0x4262C0` is authored and nonexact: straight,
scalar or vector acceleration, and two substeps for turning motion.
Truncating instead of flooring the frame fails case 9. Direct pairs also
cover output aliasing the previous point. The first-point leaf at
`0x425E90` is likewise authored and nonexact. It integrates forward from
the action's origin; the turning branch advances whole steps, then applies
the remaining fraction. Dropping that remainder also fails case 9. The
slot-1 runtime now uses both authored motion leaves. Polar, remaining ANM
leaves, normalization, sound and CRT remain native in this proof. Complete
comparisons and xrefs are under `.analysis/curved-laser-initialize/`.

Slot 2 re-reads the action mask after each virtual call, resamples points
from current age and resets negative-age points to the spawn state. It
retires when the countdown/flag bypass is inactive and all points are out
of bounds. Survivors scan segments starting at accumulated distance 16,
then tick the head and the two base timers. The stale-mask and fixed-age
controls both fail case 1794. The 4608 update pairs suppress lethal
contact and leave the head script inactive. They compare state and FP
control/status except the denormal flag, which differs in 4140 pairs:
the native polar path adds an unspecified scratch Z that the contact
leaf does not read. This does not establish FP-environment equivalence.
The unreferenced 89-byte copy body at `0x425820` is not promoted; slot 1
contains the equivalent copy inlined twice. The polar helper at `0x428400`
is exact (30 bytes, no address fields) in the linked slot-2 context. It uses
one x87 `FSINCOS`, scales the wide results before narrowing and leaves Z
untouched. The update fixture now uses that authored leaf; the other
curve paths in this fixture still call native polar.

The rotated-point predicate now has its own full candidate. The x87 operation
order and three address fields correspond, but temporary stack displacements
still differ. The comparisons reject unordered coordinates and include the
rectangle's edges; the Y dot product is evaluated only after X passes.
Both the comparison and native instruction xrefs are in
`.analysis/curved-laser-capture/`; RTTI evidence is in
`.analysis/curved-laser-layout/`. Slot zero is not established as a destructor.

Observed capture behavior to guide, not replace, that review:

- The optional gate returns when its flag argument and +0x44C are both nonzero.
  Allocate a byte mask and create effects for hit points whose original index
  is divisible by three, not every third hit. Effect script is
  `2*signed_short(+0x46E)+0x135`, layer 0x17, through the bullet document.
  Reward margin is 32.
- Leading captured markers are shifted; the source point array is not moved.
  Advance the timer with its native near-one scale test. Short retained spans
  mark the object; sufficiently long unhit runs become new curves.
- Split configuration copies 0x1E8 bytes, changes point count, disables sound,
  points to the embedded action chain and sets start frame from the current timer.
- Capacity is 0x100. Next ID increments then applies the signed 0x10000 floor.
  Allocate 0xFF8, construct, publish ID/previous/next/tail/count, then call virtual
  initialize. Reload the manager after that call. Preserve original failure behavior.

Do not promote adjacent unreferenced UV/render code from structural scans.
See `.analysis/animation-vm-vertices/unreferenced-neighbors.txt`. Projection
`0x459D90` remains native; anchor-three stack behavior remains unresolved.

## Resume and validate selectively

```bash
git status --short
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/compare-linked-function.py --unit draw-bullet-reward-callback
```

The last command checks a retained canonical receipt without rebuilding.
For source edits, derive affected selectors from
`linked_receipt.contract(unit)['inputs']`, including quoted headers, then run
`replay-exact-units.py --unit NAME` for those selectors. Do not default to `--all`.
For normal COFF units, also inspect their explicit source/input/object/profile
entries in the manifest. Run `verify-toolchain.py` on bootstrap or changed tool
inputs. Zero-difference
acceptance requires the complete cold owner, every bound field and controls.
The operator prioritizes substantial owners/origin review; local register and
pixel-order matrices remain parked.

For a changed nonmanifest candidate, use its retained `.analysis/.../build.py`
first, verify its receipt, then run its comparator. Runtime scripts build separate
executable fixtures; diagnostic anchor EXEs are not runnable programs. Negative
control build directories were cleaned and are regenerated by their runners.
Baseline runtime object families remain for the copy-based runners.

Docs-only checks: diff review and `python3 scripts/progress.py --check`.
No reconstruction source or verified tool input changed during this cleanup.

## Storage and research history

Cleanup saved **19197952 allocated bytes (18.3 MiB)**, counting removed artifacts
minus the replacement archive. File hashes/reasons are in
`.analysis/handoff-cleanup-current.json`; the older cleanup record is
`.analysis/handoff-cleanup-f095757.json`.

- Disposable negative-control builds, Python bytecode and a duplicate generator
  check were removed. Sources, logs, decompiles, proof JSON and baseline objects remain.
- Six **stale nonmanifest** camera producers were byte-verified into
  `.analysis/archives/stale-camera-linked-60ad237.tar.gz`: update, animations,
  charge, move, shot-start and shot-release. Their old measurements are historical.
  Extract into an isolated scratch directory, preserving the archive paths,
  or cold-build the relevant recipe. For inspection:

  ```bash
  mkdir -p .analysis/restored-stale-camera
  tar -xzf .analysis/archives/stale-camera-linked-60ad237.tar.gz -C .analysis/restored-stale-camera
  ```
- All 70 canonical producer families and current frontier candidate producers remain.
  `ScoreRecordLoadCurrent` is retained as an unreceipted historical diagnostic.
- Original resources, the main Ghidra project, shared tools and Wine prefix are intact.
  Earlier compiler-Ghidra scratch remains in `compiler-ghidra-c2.tar.gz` in the
  same archive directory; ordinary runtime checks do not need it.

Long-form research before this cleanup is preserved in Git:
`git show 60ad237:docs/KNOWLEDGE_BASE.md` and
`git show 60ad237:docs/RE_HANDOFF.md`. Older counts and “current” statements in
those snapshots apply to their checkpoint, not this workspace. They are not a
work queue or an acceptance ledger.
