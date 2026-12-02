# TH125 handoff

Updated after reward drawing, exact draw callback and lifecycle EH review. The earlier cleanup
baseline is Web checkpoint `b8085b7`.
Read [AGENTS.md](../AGENTS.md) before resuming reconstruction.

## Authoritative state

- Current totals: **115 exact owners / 27323 compared bytes / 921 bound
  fields**. Origin/boundary review covers **249 / 2056 candidates (12.11%)**;
  the full authored-code denominator and whole-product closure remain open.
- `src/BulletRewardDraw.cpp` implements complete draw plus both registered
  reward callbacks. Draw `0x41F850` is **380 / 269 bytes**, **12** bound fields,
  **369 differences**; source keeps two out-of-line authored FindVm calls
  where native inlines lookup. Tick `0x41F9D0` is **46 / 40**, two fields,
  46 differences. Both remain nonexact. Draw callback `0x41FA00` is **25 / 25,
  two fields exact**, with selective cold replay and eight Oracle controls.
- **5760 drawing/callback cases**, **59016 real D3D events** and **1872
  renderer-driven manager/player swaps** pass across three precisions/four
  rounding modes. Compare all reward/player bytes, two **65-page** animation
  managers, quad/submission storage and every event/payload byte; includes
  200-item batches, active/secondary/missing IDs, frame gates, nonfinite values
  and HRESULT failures. **1152** tick scene-gate/real-update cases also pass.
  Earlier integrated suites remain green. Renderer mode two and bounded
  null/future/busy scripts are exercised; other modes/backend/product remain open.
- Each pickup-effect ID is resolved/cleared before testing item active/time.
  Live effects receive player-relative offsets +0x414/+0x418. Manager pointer
  is cached until a renderer call, then refreshed. Both callbacks require an
  existing scene; tick gates bits 1/4/0x400, draw gates bit 4. No earlier exact
  producer consumes the new files, so only the new callback was cold-replayed.
- Four live lifecycle owners gain full origin/boundary review: initialization
  **209**, storage destruction **276**, creation **198**, global deletion **28**
  bytes. Both VC9 handlers, FuncInfo/unwind records and array/free actions are
  inspected; no lifecycle source/exact credit. Evidence: `.analysis/reward-draw/`.
  Next source frontier is this lifecycle, with task priorities 0x18/0x1B,
  200 item constructors/destructors, full manager clearing and failure cleanup.
  Item construction calls exact VM constructor `0x403240` then clears timer
  flag one; item destruction frees ownedBuffer +0x480. Private unreferenced
  helper `0x41F3A0` remains outside the reviewed inventory.
- `src/BulletRewardUpdate.cpp` implements the entire **1134-byte** reward
  update at `0x41F3E0`. Complete primary source is **1020 bytes**, all **40**
  address fields bound, with **1022 differences**; three duplicated charge
  constants are contracted relative to the original 43 fields. It is nonexact.
- Charge dependency `0x41EFF0` is authored in `src/BulletRewardCharge.cpp`:
  **57 bytes / one global field exact**, with a cold primary producer and eight
  linked Oracle controls. The first comparison resumed after registering its
  reviewed metadata; the same verified cold artifacts are retained. Only new
  selector `add-bullet-reward-charge` needed cold build; no earlier accepted
  recipe consumes this turn's files. Evidence: `.analysis/reward-update/`.
- **7200 full reward-update cases** and **972 charge cases** pass under three
  x87 precisions/four rounding modes. They compare all guarded reward/player
  storage, document, **65 VM-manager pages**, RNG, sound and critical depths.
  Full 200-item pickup batches use real pool allocation/initialization/registry;
  normalizing homing uses the same Wine D3DX DLL on both sides. Null/busy/future
  scripts, nonfinite values, unordered bounds, thresholds, counter wrapping,
  saturated sound and timer scales are exercised. Existing integrated suites
  also pass; full ANM-opcode/backend/product closure remains open.
- Reward view names pickup-effect ID +0x4BC, manager charge scale +0x3DEBC
  and task pointers +0x3DEC0/+0x3DEC4; complete manager size is 0x3DEC8.
  Old allocation-only candidate receipts are historical after the view change;
  current runtime proof includes source allocation and all prior owners.
- `src/BulletReward.cpp` implements the complete **464-byte** original
  allocation owner `0x41FA20`: the 200-slot cursor scan (including its slot-zero
  wrap behavior), two RNG samples, polar velocity, timer reset, VM/script 0x4F
  initialization, color publication and count. Its earlier primary source was **457 bytes**,
  with **406 differences**, 15 real-symbol fields and one anonymous pi literal
  attested only for diagnostics. It is nonexact and gains no exact credit.
- **2304 direct reward cases** pass across three x87 precisions and four
  rounding modes, comparing full guarded reward storage, unchanged bullet
  manager, document, six guarded VM pages, RNG and critical depths. Includes
  inconsistent/full pools, wrap/scan exhaustion, aliased position inputs,
  timer flags, busy/null/future scripts and actual original FSINCOS/reset/init.
  Integrated clear now uses authored rewards; all prior suites also pass.
- Review extends over reward update **1134**, draw **380**, XY polar helper
  **30**, and missing registered callbacks **46/25** bytes at
  `0x41F9D0`/`0x41FA00`. Registration stores are `0x41F114`/`0x41F16C`.
  The inventory gained two real entries at that earlier checkpoint; their
  new source/acceptance is described above. The XY helper still lacks source.
  Unlike bullet-manager callbacks, both require an existing scene pointer;
  reward tick also suppresses bit 0x400. Evidence: `.analysis/bullet-reward/`.
- The original reward returns zero on every exit. Its former provisional
  `void` declaration is corrected to `int`; only the eight accepted selectors
  consuming `BulletUpdate.hpp` were cold-replayed and controlled. Earlier
  candidate receipts/proof hashes that consume that header are historical.
- Keep prior register-only draw/capture-selection candidates parked.
- `src/BulletManager.cpp` implements complete manager update, bucket draw and
  both registered callbacks. Update `0x408740` is **283 bytes / six fields**
  exact; tick `0x408950` is **40 / two** exact. Selective cold replay and eight
  positive/negative linked Oracle controls pass for each. Bucket draw remains
  **194 / 193 bytes, seven fields, 158 differences**; draw callback is
  **44 / 44, two fields, two differences**. Keep those candidates parked.
- **2124 native manager cases**, including **864 draw cases / 9030 original
  D3D events**, pass with full manager storage, stable six-bucket lists,
  per-bullet source update, timer scales and scene callback gates. Actual
  renderer/submit/flush mode two runs with HRESULT failures and next-link
  mutation, comparing event payloads, quads and submission buffers. Scripts
  remain null, FP exceptions masked and capture allocations bounded. All
  prior integrated motion/spawn/cancel/capture/update suites also pass.
- Physical names `nextDraw` +0x518, `drawBucketIndex` +0x528 and manager
  head/tail arrays +0x14/+0x2C preserve layout. The six earlier exact producers
  consuming those views were selectively cold-replayed and controlled.
  No unrelated replay. Evidence is `.analysis/bullet-manager/`.
- Renderer `0x45B920` owns **1392 bytes**, including its 21/7-entry tables;
  quad dispatcher `0x45BE90` owns **104**, including four local pointers.
  Both gain complete authored-origin/boundary review, adding 130 previously
  omitted inventory bytes. No renderer source/exact credit or full-mode proof.
  Prior manager-graph update/transform support comparisons were **3636 / 3448,
  154 fields, 3339 differences** and **3284 / 3376, 84 fields, 3050 differences**.
- `src/BulletCapture.cpp` implements complete captured clear (`0x40BD20`,
  **687 / 659 bytes, 24 bound fields, 533 differences**) and retirement
  (`0x407260`, **162 bytes / two fields exact**). Only new selector
  `remove-bullet` needed cold replay; all eight Oracle controls pass.
- **1344** captured-clear cases compare full manager/document/guarded VM,
  guarded reward storage, RNG, sound and critical depths. Real original reward
  allocation now runs with free, nearly full, full and wrapping pools; item
  position/color publication is compared. **28** direct retirement cases and
  all existing integrated suites also pass. Scripts remain null and capture
  effect allocations are bounded to three; this is not whole-game closure.
- Captured clear uses fixed effect script **0x62**, preserves default VM color
  for a null sprite, chooses among the actual 16/8/4-color palettes and clears
  captured-next before spawning the reward. Its axis-aligned outside tests
  retain unordered acceptance. No callback is dispatched during retirement.
- Earlier capture graph is `.analysis/bullet-capture/`; its original reward
  dependency was only boundary-reviewed at that checkpoint. Current reward
  source and its vector-helper review are described above.
  Its earlier candidate graph is historical after the shared view names; the
  affected exact producer is refreshed above. Palette data placement and
  reward exactness and remaining runtime domains remain open.
- `src/BulletCancel.cpp` adds seven complete owners totaling **3307 target
  bytes**: despawn/capture restore, two radial cancellations, rotated rectangle
  cancellation, captured-list selection and proximity points. Restore at
  `0x40B340` is **118 bytes / one field** exact after cold replay and eight
  controls. The other six remain complete nonexact candidates.
- **3528** direct native cases pass with full manager storage, document, five
  guarded VM pages, sound, returns, critical depths and callback side effects.
  Actual allocation/registration/tween and rotated-circle dependencies run;
  source despawn now uses authored `AnimationManagerView::FindVm`. Prior
  17640 motion, 37500 extra-motion, 37278 update and 2100 spawn cases also pass.
- Capture position/size +0x44/+0x50, active count +0x5C, VM flags2 +0x490 and
  captured-next +0xA30 are named without changing physical layout. The five
  affected exact selectors were cold-replayed and controlled; no full replay.
- Manager tick/draw/captured-clear owners gain boundary/origin review. The
  registered tick callback starts at **0x408950**, not provisional 0x40896E;
  that old entry is its internal block. Missing registered draw callback
  **0x408980** is restored. Their complete sizes are 40/44 bytes, with no
  source at that checkpoint; the new source/acceptance is described above.
  This changes the provisional inventory to 2054.
- Cancellation graph/evidence: `.analysis/bullet-cancel/`. Despawn is **522 / 495
  bytes, 21 fields, 474 differences**. Captured selection is **334 / 334,
  six fields, six initial-publication scheduling differences**; keep it parked
  rather than repeating local-order experiments. Update/transform support
  remain 3636/3444 and 3284/3364 bytes, with 3426/3075 differences. The new capture-restore and
  all four affected prior receipts are current; older candidate graphs and
  proof hashes are historical after the view-name changes.
- Operator priority remains origin/boundary review and easier substantial
  owners reusable from TH095. Keep pixel/register micro-grinding parked.
  TH095 supplies algorithms, never TH125 layout, bytes or VC9 profiles.
- `src/BulletMotionExtra.cpp` now covers ten complete owners, **2643 target
  bytes**: four edge reflectors, bounce, both wraps, position tween, extra
  displacement and directional offscreen waiting. All boundaries, direct
  branches, exits, following gaps and address fields were reviewed.
- New accepted selectors: `reflect-bullet-top` **61 bytes / zero fields**,
  `reflect-bullet-bottom` **81 / one**, and `step-bullet-extra-displacement`
  **207 / two**. Their selective cold replay and 4/8/8 linked Oracle controls
  pass. Affected `step-bullet-polar-acceleration` remains **155 / five** exact
  with eight controls; no unrelated selectors were replayed.
- Left/right reflectors are diagnostic-zero at **103 bytes / four fields
  each**, including attested anonymous pi payloads. The canonical comparator
  requires unique symbol binding; these pi literals have no usable MAP name.
  They receive no exact credit. Other complete candidates and source-field
  multiplicities remain visible in the knowledge base and private reports.
- The extra-displacement timer resets to zero on each active step; completion
  clears bits **0xA**, retaining its own active bit. Preserve this native
  behavior. Wraps decrement only on a crossing after the full-sprite outside
  check. `bounceSpeed` replaces the misleading former field name; wrap return
  declarations are now `int`, matching their complete native bodies.
- **37500** direct extra-motion cases pass, comparing full bullet/guards,
  sound and returned status across three x87 precisions, finite/extreme/NaN
  samples, edges, timers, bounce masks and tween modes. Original tween/math
  dependencies run, with the same Wine D3DX normalization on both sides.
  The fixture also refreshes **17640** prior motion, **37278** update and
  **2100** full-manager spawn cases with the new source bodies.
- The fixture initializes the original easing jump table and dedicated CRT
  TLS state/imports, enabling native nonfinite tween/atan2 error paths. Only
  fixture-owned data changes; the mapped original instructions stay read-only.
  FP exceptions are masked. Scripts/callbacks remain disabled/null, player
  death protected and reward storage full; whole-game fidelity is unproven.
- Previous cold graph/evidence: `.analysis/bullet-motion-extra/`. Update support
  is **3636 / 3444 bytes, 154 fields, 3426 differences**; transform support
  is **3284 / 3364, 83 fields, 3085 differences**. That prior diagnostic receipt is historical after the view
  changes. Earlier standalone candidate receipts/proof hashes
  are historical after the shared-header rename; the prior 39984-case direct
  transform suite was not repeated for that name-only change.
- `src/BulletSpawn.cpp` retains complete single/pattern spawning: **2124 / 2068
  bytes, 55 fields, 1824 differences** and **136 / 146, four fields, 140
  differences** in its earlier primary context. Full single ownership includes
  the 9/7-entry tables. Neither is exact. The 2000-slot pool plus sentinel has
  stride 0xA34; descriptor angle/speed offsets and timer completion differences
  are target-specific. Exact source `NextRandom32` runs in the native fixture.
- Earlier rendering, camera, scene and parser candidates remain separate
  frontiers, documented below and in [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md).
  The high ECL dispatcher owns 17800 bytes and the ANM interpreter 13288,
  including local data. Do not infer their whole-source fidelity from the
  smaller exact dependencies or transplant TH095's interpreter partition.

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
