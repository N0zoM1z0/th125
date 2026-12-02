# TH125 handoff

Updated after full single/pattern bullet spawning and native integration verification. The earlier cleanup
baseline is Web checkpoint `b8085b7`.
Read [AGENTS.md](../AGENTS.md) before resuming reconstruction.

## Authoritative state

- `src/BulletSpawn.cpp` now reconstructs complete single/pattern spawning.
  `0x4089B0` includes 2059 code bytes, one alignment byte and both 9/7-entry
  tables: **2124 / 2068 bytes**, all **55** source fields bound (18 local),
  **1824** differences. `0x409EE0` is **136 / 146 bytes**, four bound fields,
  **140** differences. Both remain nonexact; no ledger credit.
- 2100 native spawn cases compare all 0x4FD000 manager bytes, document, RNG,
  sound, descriptor and return values, covering aim modes 0..8/default, pool
  wrap/full, exclusion, offsets, sprite modes and ordinary/spawn transforms.
  Existing exact `NextRandom32` runs in source, with real locking sampled.
  Script and callback behavior remains bounded to null/disabled script cases.
  The same fixture refreshes all 17640 motion and 37278 update cases.
- Spawn inspection corrected descriptor names: angle/step at +0x10/+0x14,
  speeds at +0x18/+0x1C; the child-transform assignments preserve their actual
  bytes. The bullet stride is 0xA34, including four previously unnamed tail
  bytes; the manager has 2000 slots and one sentinel starting at +0x64.
  A separate 39984-case transform proof is refreshed after these view changes.
- Three more origin/boundary reviews include the removal helper. Coverage is
  now **214 / 2053 (10.42%)**. Exact totals remain **106 / 26289 bytes / 904
  fields**. Only affected selector `step-bullet-polar-acceleration` was replayed;
  all 155 bytes/five fields and eight Oracle controls still pass.
- Latest cold source graph/evidence is `.analysis/bullet-spawn/`. Its update
  support is 3636 / 3436 bytes, 154 bound fields, 3432 differences; transform
  support is 3284 / 3364, 83 bound fields, 3085 differences. Older standalone
  receipts are historical after the shared-header update; do not treat their
  hashes as fresh. The new graph and canonical polar receipt are current.
- Seven complete motion owners (`0x409F70` through `0x40A530`, 1755 bytes)
  are authored in `src/BulletMotion.cpp` and origin/boundary reviewed.
  Polar acceleration `0x40A220` is exact: 155 bytes, five resolved fields,
  selective cold replay and eight linked Oracle controls pass. Totals are
  **106 exact owners / 26289 bytes / 904 fields**; review at that checkpoint was **211 / 2053
  (10.28%)**. The other six remain complete nonexact candidates.
- 17640 direct motion cases pass with full bullet/guard/sound comparisons,
  three x87 precisions and four rounding modes, sampled finite/NaN/Inf values,
  timer initialization/completion and queue saturation. The 37278-case update
  proof also passes with all seven source motion helpers replacing native
  bridges. Exceptions remain masked and the prior fixture-domain limits apply.
  Evidence: `.analysis/bullet-acceleration/`; no unrelated selectors replayed.
- Motion completion returns before timer advancement. Direction completion
  resets the timer, publishes final velocity, clears its active bit and returns
  without ticking that reset timer. TH095 supplies semantic vocabulary, not
  TH125 timing or layout. Keep vector branch-tail duplication and singleton
  sound-call contraction visible; do not force the native private ABI.
- New real caller: `UpdateBullet`, `0x407900`, is fully authored in
  `src/BulletUpdate.cpp`. Cold complete primary owner is 3636 / 3464 bytes,
  all 154 candidate fields bound (14 owner-relative), 3421 differences;
  native has 159 fields. Both local dispatch tables remain in the comparison.
- 37278 native cases pass across normal/frozen states, active transformations,
  lifetime/cull timing, scalar scale, seven capture-restore sprite modes and
  real VM allocation/registration/lookup/tween setup. Full bullet/guards,
  five guarded animation-manager pages, document, RNG and sound are compared.
  Player death is protected, animation scripts disabled/null and the reward
  pool full. This is bounded owner verification, not whole-game closure.
- Native testing corrected two capture decisions: widths **<=16** produce
  one reward; NaN width reaches integer conversion and produces no scatter
  in the tested CRT state. The threshold expression must retain unordered
  behavior. Shared layout now names sprite +0x404, activation +0x40C,
  collision delay +0x500, state +0x512, scale +0x9FC and both final timers.
  The affected 39984-case transform proof is refreshed and passes.
- Current operator priority: expand origin/boundary review, then implement
  easier substantial owners using TH095 source as a semantic reference.
  Keep pixel register-allocation work parked. The review classifies 76
  source-backed unknown origins and six newly inspected large authored owners.
  Eight new complete boundary reviews include two missed interpreter tables;
  the inventory expands by 1467 bytes without changing exact totals.
- The next review adds six large gameplay/result owners, 344 more table and
  alignment bytes, and three omitted result helpers. A previously reviewed
  five-byte ANM forwarder is restored to the inventory with origin unknown.
  Origin/boundary coverage at that checkpoint was 204 / 2053 candidates (9.94%).
- New exact dependency: ordinary sound queue `0x452AE0`, 123 bytes and
  one bound metadata field. `queue-bullet-sound` passes selective cold replay
  and eight Oracle controls. Positioned queue `0x452B60` remains a complete
  164 / 167-byte candidate with thirteen bound fields and 141 differences.
- Both queue bodies pass 103488 direct native cases, including signed
  priorities, first-hole/duplicate selection, negative and saturated counts,
  finite/extreme/NaN pan values, three x87 precisions, four rounding modes
  and both CRT SSE2 conversion paths. The 39984-case transform proof now
  uses these real source queue bodies rather than original sound bridges.
- Current substantial owner: `AdvanceBulletTransformProgram`, `0x409200`.
  The complete natural C++ candidate is now in `src/BulletTransform.cpp`,
  using the TH095 scheduling algorithm with TH125's real layout, sentinel
  bands and added operations. Cold primary PE/MAP/PDB comparison is
  3284 / 3356 bytes, all 80 candidate fields bound (23 owner-relative),
  3092 differing positions. Native has 88 fields; differing multiplicities
  and owner offsets remain visible. No match-ledger credit.
- 39984 native cases compare full bullet/guard and sound-queue bytes against
  original read-only code across all tested operations, flags, timer states,
  index boundaries and three x87 precisions. Source sound dependencies and
  original remaining helpers run; child patterns have zero counts, despawn takes its
  inactive-state guard and animation scripts are null. This establishes the
  tested interpreter behavior rather than whole-game fidelity.
- The real update caller is now present, but the coupled diagnostic build
  still selects EBX for the transform self parameter. Native enters through
  ECX and keeps self in EBP. Its complete support owner is 3284 / 3364 bytes,
  83 bound fields and 3085 differences; the standalone primary context above
  remains distinct. Continue with real dependency bodies and source lifetime
  evidence, without forcing registers or hiding complete-owner fields.
- See the final section of [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for the
  large-owner routes and TH095 differences. The full ANM interpreter is
  13288 bytes; the high ECL dispatcher is 17800 bytes, including local data.
  TH095's timer/interpolation layout and monolithic ECL dispatcher cannot be
  transplanted. Bullet transformations, photo capture and scene asset routines
  are stronger initial reuse leads than the changed opcode interpreters.
- Corrected the initial max-Y expression to preserve native unordered
  operand behavior. A quiet-NaN/viewport case previously drew twelve COM
  calls instead of returning. All 61440 single-coordinate payload/viewport
  cases now pass, including FP exception flags. Four affected selectors
  cold-replay exact; finite draw, unsnapped and rotated suites are refreshed.
- Rotated geometry `0x459A60`: complete 705/705 bytes, one bound field and
  492 differences; 6912 direct, 13824 integrated and 3456 precision cases
  pass against original native execution. It preserves
  FSINCOS using four numerical operations on compiler-owned locals.
  Its 45-byte caller at `0x459D30` is diagnostic-zero, without ledger credit.
  Existing accepted inputs and exact totals are unchanged.
- New path: unsnapped geometry `0x459560`, complete 1081/1098 bytes, one
  bound field and 533 differences; native 12288 direct cases plus 24576
  integrated chain and 6144 precision cases pass.
- Its real mode-zero draw wrapper `0x4599A0` is cold exact 54/54 bytes with
  six fields and eight Oracle controls. Only the new selector was replayed;
  older accepted inputs did not change.
- Latest source work: complete text-entry renderer, 3124 target / 3048
  candidate bytes including all four tables; 66 external and 39 local
  fields accounted, not exact. Its real 93-byte sprite/UV setter cold-matches
  with four Oracle controls after selective replay in the expanded context.
- Quad calculation `0x459080`: complete 1181/1199 bytes; all three fields
  bound, 1089 byte positions differ in the full submission context; 12288 guarded
  finite native cases pass.
  Natural /GL inputs agree with the observed ESI/EBX/EDI plus two stack slots;
  prior unresolved-submission context recovered alignment with 576 differences;
  actual state/append bodies change the clobber context and frame again.
- Quad draw `0x458850`: complete 1592/1600-byte candidate, 505 differences.
  All 100 fields resolve (95 external identities/multiplicities match
  independent native scan; five owner-relative); no unmatched rounding calls.
  The source preserves the hardware four-edge operation and ordinary int
  flags. Four affected accepted selectors cold-replay exact with controls.
  All relevant native draw/geometry/chain tests were refreshed and pass,
  including 61440 single-coordinate payload/viewport/FP-status cases.
- New exact dependencies: state `0x4586A0` is 416/416 including all seven
  table entries and 21 fields; append `0x458FB0` is 142/142 with zero fields.
  Nine/four Oracle controls, 31104 state and 639 append native cases pass.
  Only these selectors and the affected sprite setter were cold-replayed.
- Current draw frontier: addition operand/temporary scheduling and packed
  color lifetime. The candidate retains the second color in EBP while
  native retains color mode; no register-forcing workaround is accepted.
  The earlier 1616-byte/private and 1692-byte/fallback cases are historical.
- Latest negative controls: `/fp:fast` plus `/QIfist` and explicit floor
  intrinsic declarations do not generate FRNDINT in VC9 /GL output. A
  constructor-based quad vector worsens the full owner to 1479 bytes and
  is not adopted. Those controls do not alter accepted compiler profiles.
- Camera Apply remains 361/361 with four residual bytes; initialization
  remains 807/806 with all 69 fields bound and 5328 native cases passing.
- Japanese v1.00a target: 743424 bytes, SHA-256
  `4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
- **105 exact owners, 26134 complete compared bytes, 899 resolved fields**.
  Inventory has 2053 rows, including provisional and library entries.
  Authored-code denominator, 100% exactness and whole-product closure are open.
- `config/matches.csv` is the ledger; `config/match-units.toml` contains the
  complete recipes; [PROGRESS.md](PROGRESS.md) is generated. The new photo-repair context and eleven affected older selectors passed
  selective cold replay.
- VC9 RTM 15.00.21022.08. Shared tool payloads are immutable. TH125 owns its
  prefix, heavy-tool lock, Ghidra project and scratch. Use CPU 5, serialized
  bounded jobs, local English `gpt-6.1-sol: ...` commits and no push.
- REA is prohibited. Local scripts/Ghidra are available; IDA is permitted only
  when connected to this exact target. No Factory receipts are required.

## Latest completed work

The 25 Web commits since the prior cleanup add fifteen exact owners and
5187 compared bytes. Full recipes and per-owner fields remain in the manifest:

| Area | Exact owners / bytes |
| --- | ---: |
| Four-corner rectangle `0x450EC0` | 1 / 517 |
| Scene asset worker `0x445FF0` | 1 / 1587 |
| Clamped queue insertion `0x449AB0` | 1 / 25 |
| ANM transparent pixels `0x45E050`, including both tables | 1 / 1866 |
| Best-shot accessor `0x43D1A0` | 1 / 32 |
| Score cleanup/delete/constructor/factory | 4 / 492 |
| Six score-progress queries | 6 / 668 |

The score-data factory's 82-byte EH closure is separately verified without
extra ledger credit. The worker's 22-byte push leaves also remain exact.
The original source partition, API identity of the clamped insertion, whole
runtime and data-placement closure remain open.

The parked score parser `0x43D3E0` has complete target/candidate
367 bytes, seven resolved call fields and seventeen residual instruction bytes.
Unlock rule `0x43DE90` is now exact: 316 bytes and 22 resolved fields. Shared
locked/unlocked returns recover the native flags-dependent tail; all seven
ScoreProgress owners pass selective cold replay. Shared checksum arguments are now
`(data, bytes)`, with all call sites updated.

[scripts/trace-vc9-allocator.py](../scripts/trace-vc9-allocator.py) observes
actual per-function register requests. Parser tracing preserves 367 ordinary
bytes and records thirteen requests/ten cursor updates. A second 197-byte
query trace validates four moved fields through real MAP symbols/addends.
These are compiler diagnostics, not exactness producers. Pinned RVAs, scope,
reproduction and retained evidence are in [VC9_TRACE.md](VC9_TRACE.md).

The earlier uniform rectangle/batch, four message ticks and shared RNG remain
exact. All six ticks and five draw callbacks are authored; exit-mode/phased
shake, five draw callbacks, message destructor/initializer/factory and replay
startup remain complete candidates. The factory runtime fixture uses
`/OPT:NOICF` to retain distinct identical draw-function identities; this fixture
setting does not establish original link flags.

## Resume and verify selectively

```bash
git status --short
scripts/repo-python scripts/verify-target.py
# Read-only check against retained cold artifacts:
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-message-rectangle
```

Run `scripts/verify-toolchain.py` on bootstrap or changed tool inputs.
After edits, derive affected selectors from
`linked_receipt.contract(unit)['inputs']`, which includes recursive quoted
headers. Fixed lists in old logs are historical. Do not default to `--all`.
For a change to `SceneMessageRendering.cpp`, the current group includes the
gradient owner as well:

```bash
taskset --cpu-list 5 scripts/repo-python scripts/replay-exact-units.py \
  --unit draw-scene-message-rectangle --unit flush-animation-draw-batch \
  --unit draw-scene-message-gradient-rectangle \
  --unit tick-scene-message-base --unit tick-scene-message-fade-in \
  --unit tick-scene-message-linear-shake --unit tick-scene-message-pulse \
  --unit next-random-32
```

At this checkpoint `BestShotData.hpp` reaches twenty-one accepted selectors;
`ScoreRecordLoad.cpp` reaches the constructor/factory pair; `ScoreProgress.cpp`
reaches seven owners. Derive the closure again after edits, rather than relying
on these snapshot counts.

Canonical accepted recipes are in the manifest, not private diagnostic
builders. `scripts/test-linked-oracle.py --unit NAME` checks truncated owners,
omitted/overlapping fields, wrong bindings, stale receipts and false primary
ownership. Linked diagnostic EXEs contain non-executable anchors and must not
be run. Only dedicated native fixtures are executable test programs.

## Runtime evidence and freshness

These are bounded differential fixtures, not whole-game validation. Their
sources, runners and hash records remain private under `.analysis/`; current
input-hash status is recorded in `handoff-evidence-status.json`.

| Area / proof prefix | Recorded cases | Scope or freshness |
| --- | ---: | --- |
| `scene-message-render` | 17640 | Current recorded hashes; D3D method/vertex traces, six committed manager pages with inaccessible holes, distinct initial object/global, manager/device/data replacement, ignored HRESULT failures; actual GPU excluded |
| `scene-message` | 15840 | Current; initialization/factory/replay, allocation payloads and callback identity; callbacks not executed |
| `scene-message-tick` | 280368 + 294912 pulse + 197376 RNG | Current; six ticks, all alpha bytes, three x87 precisions, all seeds and real RNG locking |
| `scene-message-lifetime` | 2160 | Current; destructor/delete/all-six-tick dispatch, ownership, alias/null/unlisted tasks, manager replacement, recursive locks; fixture release preserves storage |
| `photo-state-alias` | 3456 | Historical: recorded `BestShotData.hpp` hash changed; original scope was guarded COM/heap readback, not actual GPU output |
| `animation-quad-special` | 61440 | Current; 32 single-coordinate binary32 payloads in eight XY slots, inside/four rejection planes, all modes/precisions/roundings; full bytes/COM traces and FP exception flags; multiple perturbations/GPU excluded |
| `animation-quad-rotated` | 6912 direct + 13824 chain + 3456 precision | Current; nine defined alignments, parent/angle modes, aliases and full COM/buffer traces; all three x87 precisions/four rounding modes; unsupported alignment three, GPU and special payloads excluded |
| `animation-quad-unsnapped` | 12288 direct + 24576 chain + 6144 precision | Current; complete fractional geometry and mode-zero wrapper through real draw/state/Flush/append; all alignment/parent modes, finite precision/rounding, guarded bytes/COM traces; actual GPU excluded |
| `animation-quad-full-draw` | 64512 + 1536 rounding | Current; real state/Flush/append, all blend/color/snap/cache modes, texture and callback mutations, complete COM/buffer traces; three x87 precisions/four rounding modes; GPU and special values excluded |
| `animation-quad-submit` | 31104 + 639 append | Current; full state/Flush COM traces with cache/flag/manager/device mutation and HRESULT failure; 71 append overlap arrangements and counter wrap; actual GPU excluded |
| `animation-quad-draw` | 1536 + 65536 channel pairs | Current; pre-submission cull paths at three x87 precisions/four rounding modes; independent exhaustive channel helper; full draw/GPU excluded |
| `animation-quad` | 12288 | Current new private proof; all alignment/parent modes and eight finite/alias patterns, three x87 precisions; complete VM/parent/vertex/guard bytes; NaNs/infinities and GPU excluded |
| `camera-initialize` | 5328 | Current new private proof; whole 807-byte original vs ordinary COFF source, three camera/guard regions, all aligned flag aliases and three x87 precisions; Apply/GPU excluded |
| `stage-script` | 1440 | Current recorded hashes; signed records and VM initialization early returns; interpreter excluded |
| `scene-clock` | 35280 | Current recorded hashes; deterministic clock adapters and real locks, three x87 precisions; actual sampling excluded |
| `main-menu-tick` | 4608 | Historical: recorded `GameState.hpp` hash changed |
| `player-reset` | 3600 | Historical: recorded `GameState.hpp` hash changed |
| `scene-lifecycle` | 11556 plus timer/state cases | Historical: recorded `GameState.hpp` and `SceneMessage.hpp` hashes changed |

The earlier 25 runtime proof bundles have 21 matching recorded file hashes;
the new camera-initialization bundle separately records its current inputs.
Do not present the four historical bundles as current-source test passes.
A matching hash list itself does not prove unlisted transitive inputs or
broader paths. Re-run only the relevant fixture when changing its scope/inputs.
Earlier VM/task/thread/text/counter proofs and scope notes remain available.

## Remaining owner frontiers

The table gives **last recorded context-specific diagnostics**, not current
cold acceptance. Unaccepted diagnostic binaries were cleaned; rebuild the
relevant owner before relying on its exact size or register schedule. Full
technical findings are consolidated in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).

| Owner | Address | Target / candidate bytes | Remaining issue |
| --- | --- | ---: | --- |
| Positioned text | `0x45F8B0` | 148 / 148 | 52 byte differences; frame and private call scheduling |
| Right-aligned text | `0x45F950` | 225 / 225 | Six fields each, positions differ |
| Centered text | `0x45FA40` | 213 / 213 | Five fields each, positions differ |
| Glyph renderer | `0x45F800` | 173 / 169 | Frame/alignment and argument placement |
| Outlined / solid GDI text | `0x44D040` / `0x44D2C0` | 631 / 637; 523 / 512 | Complete code/field mismatch |
| Alpha inversion / color repair | `0x44C600` / `0x44C290` | 165 / 152; 872 / 847 | Behavior tested; code nonexact |
| Preview consumer | `0x443290` | 1306 / 1281 | 51 fields each; frame 16 versus 12 |
| Score record parser | `0x43D3E0` | 367 / 367 | All seven call fields resolved; 17 remaining byte differences in call scheduling and register allocation |
| Photo loader | `0x43DAF0` | 720 / 705 | Complete owner mismatch |
| Photo upload | `0x43DDC0` | 207 / 207 | Last recorded 13 frame/stack-byte differences |
| Photo save | `0x43D550` | 1440 / 1440 | 72 versus 70 fields; last 744 differences |
| Capture / edge repair | `0x433A50` / `0x43E2C0` | 350 / 351; 809 / 809 | Capture frame difference; edge repair only +0xA0 register-selection byte |
| Replay encoder | `0x44ADD0` | 795 / 793 | Cursor/match-length lifetimes |
| Document animation creation | `0x4607A0` | 386 / 390 | All 18 fields resolved; first 234 bytes agree; remaining owner differs |
| Active/secondary prepend | `0x4604D0/0x4605D0` | 118/118 / 100/100 | Target retains next-node check; private registers differ |
| Normal/positioned VM initialization | `0x453A50/0x453B60` | 270/298 / 257/286 | All five fields each resolved; frames and private calls differ |
| Tick/draw task dispatch | `0x461870/0x4619D0` | 352/280 / 352/280 | Full switch tables; 26/24 fields resolved; 7/6 byte differences; 2160 bounded native cases |
| Task removal | `0x461C40` | 125 / 125 | Sole delete field resolved; ECX/EDX encoding differs in 19 bytes; 1008 bounded native cases |
| Task list clear / locked removal / shutdown | `0x461AF0/0x461BF0/0x461B60` | 106/76/43 / 104/76/43 | All fields resolved; 40/2/4 byte differences in recorded support context; bounded native evidence |
| Task creation/registration wrappers | `0x461CE0/0x461D00/0x461D20/0x461D40` | 31 each / 82/82/90/90 | Recorded context inlines the factory; no exact credit |
| Menu loading worker | `0x43F7F0` | 277 / 275 | All ten fields resolved; 65 differing bytes; frame 0x108 versus 0x104 and constructor/counter scheduling |
| Message exit-mode / shake ticks | `0x451240/0x451570` | 123/361 / 123/335 | All seven/fourteen fields resolved; 50/319 differences; complete guarded native comparisons pass |
| Message initialization / factory | `0x4517D0/0x451720` | 1168/80 / 348/73 | All 54/3 target and 37/3 source fields resolved; 1162/29 differences; task creation wrappers remain out of line |
| Replay scene startup | `0x406290` | 159 / 262 | Historical primary context; real message setup inlines differently |
| Scene clock | `0x44F5F0` | 260 / 272 | All 26 fields resolved; 260 differences; scene support 266 with 206 differences; 35280 guarded native cases |
| Scene lifecycle | `0x41DA00` | 1276 / 1211 | All 94 fields resolved; 1226 differences; 11556 historical bounded native cases; real state refresh |
| Timer addition | `0x463E60` | 96 / 106 | All four fields resolved; 68 differences; 15972 guarded finite native cases |
| Main menu Tick | `0x40D950` | 1196 / 1134 | All 77 fields resolved; 988 differences; 4608 historical bounded navigation/passive cases |
| Primary menu loading worker | `0x40D850` | 109 / 107 | All ten fields resolved; missing entry/exit push/pop ECX; actual escaping thread context did not resolve it |
| Player reset / ID retirement | `0x43ABA0/0x460C90` | 940/66 / 912/64 | All 19/two fields resolved; 890/48 differences; 3600 historical guarded reset cases; private ABI/layout remain open |
| Player initialization | `0x435CA0` | 357 / 363 | All 18 fields resolved; 343 differences; private call/branch layout |
| Player destruction | `0x435E30` | 465 / 465 | All 40 fields resolved; eight register-encoding differences; 103-byte EH closure exact |
| Player factory | `0x436010` | 152 / 150 | All seven fields resolved; 126 differences; frame differs; EH code retains two differences |
| Player data loading | `0x436A90` | 161 / 157 | All four fields resolved; stack alignment and branch placement differ |
| Document creation / slot loading | `0x45EDE0/0x45EFB0` | 454/124 / 450/128 | 20 and 8/9 fields resolved; 94/70 differences; frame and loop layout |
| Active/secondary VM updates | `0x4601E0/0x4602D0` | 228/244 / 223/247 | All 12/11 fields resolved; dynamic stack alignment and call scheduling differ |
| Message draw callbacks | `0x4510D0/0x4511F0/0x451400/0x4512C0/0x451300` | 132/74/81/64/74, equal source sizes | Latest primary render graph: seven stack-layout differences in base, two in each other callback; all fields resolved |
| Message destruction | `0x451C60` | 166 / 166 | Ob2 primary: 19 fields, four call-register differences; Ob1 may outline cleanup |

Prioritize the parser's decompression argument lifetimes and register-request
order. The new text-queue pass is exact; remaining camera frontier
`0x42A6E0` differs in four multiplication operand bytes, with entry renderer
`0x401A10` now a complete 3124/3048-byte candidate. Its geometry callee
`0x459080` is complete and behavior-tested but nonexact; drawing callee
`0x458850` is also authored but nonexact. Its state/append dependencies
`0x4586A0/0x458FB0` are now exact. The finite full draw path is now
validated; field-complete pixel/color scheduling and the remaining geometry/
local scheduling differences are the exactness frontier. The complete unsnapped
geometry at `0x459560` supplies a second 1081/1098-byte comparison with the
same parent/vector scheduling issue. See the knowledge base.
Other remaining relationships include original gradient callers,
message lifecycle, player/scene actions
and interpreter `0x454430`. Main/window/audio startup, large provisional
photo owners, complete data placement and product linking remain open.
Do not repeat parameter/local-order matrices or infer exactness from prefixes.

## Retained reproduction and cleanup

- All 51 manifest-owned linked artifact families and normal COFF artifacts
  remain, including object/PE/MAP/PDB/receipt inputs needed for selective replay.
- Native fixture binaries, sources, proof JSON and logs remain. Their freshness
  is recorded in `.analysis/handoff-evidence-status.json`.
- The current nonexact parser builds `ScoreRecordLoadCurrent` and
  `ScoreParserTrace` are retained. The comparison is
  `.analysis/score-record-load-current-comparison.json`.
- Compiler evidence remains in `.analysis/vc9-allocator-*`,
  `.analysis/score-parser-c2/` and `.analysis/c2-vc9-trace/`. The separate
  `build/ghidra-c2-project` database is retained, as is the game Ghidra project.
- Superseded variant binaries and Python caches are removed; small comparison
  reports, source experiments, decompiles and logs remain. See
  `.analysis/handoff-cleanup-web.json` for exact removed paths and storage.
  Original resources, tools, Wine prefixes and accepted evidence are retained.
- The full pre-cleanup Web documentation remains at Git checkpoint `b8085b7`;
  `74b839c` is the earlier local cleanup. Cross-game scans in
  [TH12_REUSE.md](TH12_REUSE.md) remain historical leads.

No compiler, debugger, fixture or Ghidra analysis job was live during cleanup.
Normal idle TH125 Wine services may remain. No full cold replay or compiler
trace was run for this documentation/storage pass.
