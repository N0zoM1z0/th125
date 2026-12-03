# TH125 handoff

Start with [AGENTS.md](../AGENTS.md). The goal of the project is a byte-exact
rebuild of the private Japanese TH125 v1.00a executable. **The whole EXE has
not been rebuilt.** Original TU partition, linker layout and runtime fidelity
remain open.

## Verified checkpoint

At source commit `db908e1`, the ledgers record **190 exact owners, 36,369 bytes
and 1,346 resolved address fields**. There are 2,061 inventory candidates, of
which 356 have both origin and boundary review. This is not an authored-code
denominator or a whole-EXE match percentage.

| Question | Where to look |
| --- | --- |
| What is accepted? | `config/matches.csv`, `config/match-units.toml`, generated [PROGRESS.md](PROGRESS.md) |
| What are the reviewed extents and origins? | `config/function-boundaries.csv`, `config/origins.csv`; `config/functions.csv` also contains provisional entries |
| What artifacts are present locally? | `.analysis/handoff-evidence-status.json`; refresh with `scripts/repo-python .analysis/handoff-audit-current.py` if available |
| Where are older findings and fixture limits? | [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) and `git show db908e1:docs/RE_HANDOFF.md` |

The local audit verified all 113 manifest-linked producer receipts. It found
49 runtime proof records with all recorded hashes matching, 92 historical
records, and no missing recorded inputs. These checks do not replay code or
cover unlisted dependencies. Runtime fixtures exercise deliberately bounded
paths; fake API callbacks are not hardware, scheduling or full-game tests.

## Picking up work

```sh
git status --short
python3 scripts/verify-target.py
python3 scripts/progress.py --check
scripts/repo-python scripts/compare-linked-function.py --unit play-bgm-looped
```

The final command checks a retained producer without compiling. If artifacts
are absent in a fresh workspace, follow the [README setup](../README.md#fresh-setup)
and cold-replay only the needed unit. Before target analysis verify the pinned
743,424-byte `resources/th125.exe` (`4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`).
Verify the toolchain on bootstrap or when tool inputs change. Use the pinned
VC9 RTM profile, TH125's own Wine lock/prefix and bounded, serialized CPU-5
jobs. No REA. Keep original resources, Ghidra project, and shared tools intact.

For source edits, select affected units from the recursive
`linked_receipt.contract(unit)['inputs']` closure; inspect the explicit
source/input/object/profile entries for normal COFF units. Run
`replay-exact-units.py --unit NAME` for each affected selector, and use
`test-linked-oracle.py --unit NAME` for linked acceptance controls. Don't run
all units by default. Local commits use `gpt-6.1-sol: ...`; do not push without
permission.

Review complete target extents, fields, owned tables and relevant EH before
acceptance. Derive private register assignments from real compiler context,
not hand-coded ABIs. A bound diagnostic comparison is not acceptance when
any byte differs or the owner is incomplete. Do not execute anchor-linked
comparison binaries; runtime fixtures link their own executables.

## Active frontier: audio command dispatch

`DispatchAudioCommands` at `0x452CE0` owns **1,292 bytes**: 1,260
instruction/alignment bytes plus eight absolute switch destinations. The
inventory previously stopped after the last RET. The command loop advances
a live cursor while shifting entries; it does not restart at the head after
a preload. It resets the continuation flag on each pass at that cursor.
Its other half drains up to twelve pending voice slots, including status
capture before a stop and signed pan averaging before play.

| Candidate | Target / candidate bytes | Bound candidate fields |
| --- | ---: | ---: |
| Dispatcher `0x452CE0` | 1292 / 1292 | 90 |
| Preload `0x452630` | 505 / 503 | 45 |

`BgmDispatchPanReviewed` retains the cold PE/MAP/PDB and full diagnostic
under `build/match-linked/`. Its private recipe is
`.analysis/vm-interrupt/preload-frontier/dispatch-pan-reviewed.json`.
A distinct nonzero divisor guard restores the full dispatcher extent;
the entire switch table agrees and 58 positional differences remain.
The real scene-preview caller keeps the lock index dynamic, restoring
the preload's private registers through its file and error paths. Its
29 positional differences are confined to cache publication.

`LaunchBgmTrack` at `0x452830` is now exact at **277 bytes and 29
resolved fields**. The separate device guard and inline settings check
recover the shared early failure epilogue. The dispatcher supplies the
track slot in the native register without a prescribed ABI. The cold
launch unit passed all eight Oracle checks; its diagnostic string was
compared independently. The private launch fixture passed 2,304
native/source pairs, exercising readiness guards, wake and thread
handle publication (including creation failure), the real memory
factory and constructor, and the resulting PCM and player state.
Thread handles are inert and DirectSound is simulated.

The private dispatcher fixture passed **23,520 native/source pairs**
against the pinned image. It compares the queue/voice backing, player
and stream state, lock depths and fake buffer callbacks. Its 128 archive
cases add successful PCM loads, short reads, cache replacement and
allocation failure to the earlier guarded phases, cached and missing-file
preload, 31-entry queue shifts and effects. It does not start the worker,
run active teardown or rebuild a device buffer. No comparison binary is executed.

The dispatcher's voice playback leaf at `0x4531F0` is exact (200 bytes and
four resolved fields). A compiler ordering barrier preserves the pan store
before the independent master-volume read without emitting an instruction.
The dedicated fixture under `.analysis/sound-effect-playback-runtime/`
rechecked 12,288 native/source pairs across both CRT conversion paths.

Memory-player construction at `0x465990` is now exact: **665 bytes and 11
resolved fields** in `create-memory-bgm-player`; the handler, unwind action
and EH metadata are another **95 bytes and seven fields** compared separately
with `.analysis/vm-interrupt/dispatch-factory-eh.py BgmMemoryFactory`.
Making the factory a device member with a notification-count parameter
lets LTCG specialize the count to sixteen while retaining the overflow
check. The same context puts the output slot in ECX and PCM in EDX with
the device slot on the stack. Distinct COM failure paths and the raw
player allocation cleanup on constructor unwind are retained.
`.analysis/bgm-memory-factory-runtime/run.py` passed **2,048 native/source
pairs** for successful creation, no device, and Create/Query/notify
failures. It checks notification offsets, callback order, copied descriptor
and retained buffer size, allocator state and the initial PCM refill.
Hardware, worker scheduling, allocation exhaustion and exception unwinding
were not exercised.

Two owners shared by dispatch, stream start and the worker are now exact:
`RefillBuffer` at `0x465ED0` (588 bytes, eight fields) and
`ReadBgmStream` at `0x466CD0` (192 bytes, two fields). A stream member
with a separate clamped memory count and snapshots of the PCM base and
length recovers the private register assignments in the real callers.
The refill then matches without changing its COM calls or loop. Both
owners passed selective cold replay and eight Oracle checks each.
The private stream fixture passed 2,048 native/source pairs using file
and memory PCM, count clamps, invalid arguments, buffer restore and
lock failure, repeat, and 8-/16-bit silence. The same fixture now also checks
4,096 pump cases, including overlap guards, wrapped-lock rejection,
loop refill, cursor wrap and stopping after drain. The pump at
`0x4666D0` is still a candidate: the cold `BgmPumpLockReviewed`
comparison emits 541 of 543 target bytes with six resolved fields and
285 positional differences. The two zero stores initialize the lock
pointer outputs, not the PCM read count. The null-checking restore
wrapper recovers the early register saves and failure layout. The
remaining work is scheduling the read loop and the drain/advance blocks.
The shared rewind call in `PrimeBgmStream` at `0x4668F0` now lets VC9
duplicate the tail in the original register order. The complete 228-byte
owner matches with four resolved fields and eight Oracle checks. The
same stream fixture adds 1,024 native/source pairs covering memory and
file priming, restore and refill errors, and rewind. The fixtures do not
use real audio hardware.

Sound-effect loading at `0x4532C0` is exact at **796 bytes and 39
resolved fields**. All seven referenced strings, including the Shift-JIS
diagnostics, were compared independently. The owner reuses prior buffers
with the same sample ID, or waits for a cached WAV and copies its PCM
across both lock regions. The advancing RIFF cursor and the duplicate
branch's saved voice index recover the private compiler context in
`src/SoundEffectLoad.cpp`. The companion `FindSoundWaveChunk` at
`0x452370` remains exact (71 bytes and one resolved call). The private
`.analysis/sound-effect-load-runtime/run.py` fixture passed 520 pairs on
synthetic PCM, including duplicate/create/lock failure and cancellation.
It uses fake buffers and does not test the real device or worker scheduling.

Sound initialization at `0x451E70` has a complete candidate in
`src/SoundEffectInit.cpp`. The cold `SoundInitFailureLayout` diagnostic compares
791 target and candidate bytes with 28 resolved fields and six differences.
The PCM setup and all three epilogues agree. The remaining differences
are the register encodings of four instructions that look up and push
the failed WAV filename at `0x45214E`.
The primary PCM helper at `0x465590` is exact at 272 bytes and three
resolved fields with the typed DirectSound `SetFormat` call.
The private initializer fixture passed 192 native/source pairs with fake
DirectSound and timer callbacks. In addition to cancellation and device
failure it exercises completion of all 69 voices from 58 synthetic PCMs
and a late WAV-load failure with the original filename diagnostic.

## Bullet transform program

`AdvanceBulletTransformProgram` (`0x409200`, 3,284 bytes) now emits
3,288 bytes with 1,688 positional differences. All 88 bound address
fields have native multiplicities across the body and three switch
tables. The skip record bypasses the opcode switch. Passing the payload
angle by reference recovers the x87 reloads, and indexed sprite fields
recover the direct table references. The private cold recipe is
`.analysis/bullet-transform/frontier/main-Maintained.json`.

The fixed interrupt-2 callee at `0x40C480` matches all 45 bytes with no
address fields. Its private ABI comes from the actual transform caller.
It invokes the callback before overwriting the pending interrupt. The
separate **25-byte** variable interrupt at `0x40C660` is also exact.
The real camera caller prevents LTCG from specializing the interrupt to
1 from `UpdateBullet` alone, recovering the ESI VM and DI interrupt
inputs. Both interrupt units replayed exact; the variable unit passed
four Oracle checks. The 37,278 update pairs now use the reconstructed
variable helper. The full `UpdateBullet` owner compares 3,636 target /
3,592 candidate bytes with all 159 address fields bound (14 local) and
matching field multiplicities, but 3,307 positional differences remain.
Indexing the sprite records directly and separating scaled and unscaled
rectangle checks restores the missing references. Using a float scatter
radius with double arithmetic removes the over-aligned stack frame.
The cold recipe is `.analysis/bullet-update/frontier/reviewed.json`.
The related `CheckBulletRectangle` at `0x43A270` is exact at 324 bytes
with five resolved fields and eight Oracle checks. The real update and hit
reaction sources recover the ECX position, EAX size and ESI player
registers. `CheckBulletCircle` at `0x43A3C0` is also exact (207 bytes,
five resolved fields and eight Oracle checks). Reloading the current
player's collision data in the graze branch recovers the native x87
load order. The 548-byte hit reaction still differs. The fixture passes 10,800
direct contact and 384 hit-reaction pairs across all x87 precision and
rounding modes. Hit tests compare the 33 VM creations, timer, and sound
mutations with native animation helpers and null scripts.

`BulletUpdateScatterReviewed` uses both source collision helpers and
the actual scatter RNG and vector sources. The complete extent now
agrees (3,636 bytes), all 159 address fields are bound, and 3,341
positional differences remain. This improves on the collision-only
build; the earlier anchor-only context has fewer positional differences
but lacks these private call conventions. Passing the angle invocation
directly to the vector member lets VC9 place the magnitude on the stack
before invoking the RNG angle helper. The 30-byte vector owner is exact
with four Oracle checks. The three related bounds helpers are also exact
(103, 103 and 93 bytes; 14 resolved fields total). The ordered float
tests preserve the original NaN behavior and deferred Y checks.
The fixture passed 7,920 direct bounds pairs, including inclusive
edges, infinities and NaNs. With these helpers and their wrap/bounce
callers linked, `BulletUpdateBoundsReviewed` emits 3,640 bytes with all
159 fields bound and 3,378 positional differences; it restores the
native ECX position argument. The 63-byte `NextBulletRandomAngle` is
also exact: linking just the real update and RNG consumers preserves
a named pi constant without changing any source or comparator rules.
All six fields resolve, all four literals agree independently, and eight
Oracle checks pass. The fixture compares every 16-bit RNG seed under
twelve x87 modes (786,432 pairs).

The update now snapshots the despawn script before allocating its effect
and computes the embedded VM pointer at each use. In 48 paired cases a
fixture callback changes the script during effect creation; native and
source both initialize the effect with the earlier script. The negative
control that rereads the script after allocation fails. The update
also calls the existing ID resolver directly. The cold
`BulletUpdateEffectReviewed` build compares 3,640 / 3,636 bytes and
3,313 positional differences with all 159 fields bound.

The new scalar tween step supplies the native EDI argument in the caller
and passes 18,720 direct x87 pairs. It covers timed completion, incremental
modes 7/17, cubic mode 8 and easing. Its 39-byte factor helper at
`0x40C370` is exact with one field and eight Oracle checks. The 331-byte
step still differs: it emits 330 bytes with four bound fields and 231
positional differences in the timer reload and cubic scheduling.

The update fixture checks **216 active reward-pool scatter pairs** with
native reward allocation and source random/vector math. It compares
complete reward storage, RNG, bullet, document, and sound across all
x87 precision and rounding modes, including partial fills near capacity.
The full update, transform, and spawn owners are still candidates.
The paired fixture checks 128 direct cases, including callback writes
to the marker. The transform passes 39,984 pairs with source sound and
interrupt code; the update fixture also rechecked 37,278 pairs. The spawn
fixture adds 96 positive-count child cases, comparing parent continuation
and despawn, the full pool (including exhaustion), RNG and sound. Scripts
remain null.

In `SpawnSingleBullet`, the exclusion check rounds only the squared
distance, not the two coordinate differences. The old source rejected
a spawn that the original admits at the same threshold. The corrected
source passes 72 boundary cases across three x87 precisions and four
rounding modes, plus the 2,100 general spawn cases. A fresh complete
comparison is 2,056 against 2,124 target bytes, with 55 bound candidate
fields and 1,796 positional differences; the owner is not exact.

## Other useful frontiers

These measurements describe specific retained builds, not a coverage claim.
See the earlier handoff snapshot for the rest of the candidates and test scope.

| Owner | Remaining difference or lead | Evidence under `.analysis/` |
| --- | --- | --- |
| Packed quad dispatch `0x45BE90` | 104 / 104 bytes, 11 differences due to moved register saves. Fixture uses the same native leaves on both sides. | `vm-interrupt/production-quad-mode-comparison.log`, `animation-quad-by-mode-runtime/` |
| Player destructor `0x435E30` | 465 / 465 bytes, two register-encoding differences, 40 bound fields and 103 exact auxiliary EH bytes. | `PlayerSystemRelease-destructor-*.json` |
| Curved laser capture `0x427350` | Authored capture/split, not exact. Preserve hit-marker and publication order and the manager reload after initialization. | `curved-laser-capture/`, `curved-laser-capture-runtime/` |

## Private storage and history

The handoff moved 131 retired nonmanifest variant build directories into
`.analysis/archives/retired-linked-variants-db908e1.tar.gz`, saving about
70 MiB of allocated storage net. Each archived file was hash-verified before
removing the expanded copy. The inventory is
`.analysis/handoff-cleanup-db908e1.json`. Canonical producers, recorded proof
inputs, recent memory-BGM experiments, analysis sources, original resources,
the target Ghidra database and the tools/prefix were kept.

Inspect an archived variant outside the canonical build tree:

```sh
mkdir -p .analysis/restored-variants
# List paths with tar -tzf first; append a member path to extract just that variant.
tar -xzf .analysis/archives/retired-linked-variants-db908e1.tar.gz \
  -C .analysis/restored-variants
```

An extracted diagnostic is historical; use its retained recipe for a fresh
comparison. The previous stale-camera and compiler-Ghidra archives remain in
`.analysis/archives/`. Older long-form research is in
`git show 60ad237:docs/KNOWLEDGE_BASE.md` and `git show 60ad237:docs/RE_HANDOFF.md`.
Ignored artifacts are local to this workspace; Git only transfers maintained
source, recipes, ledgers and documentation.
