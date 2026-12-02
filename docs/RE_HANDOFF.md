# TH125 handoff

Prepared 2026-12-02 for transfer to another agent. The reconstruction goal was
cleared by the operator; this checkpoint finishes existing work and cleanup.
Read [AGENTS.md](../AGENTS.md) before resuming reconstruction.

## Authoritative state

- Source checkpoint: `2f8aeed` (`gpt-6.1-sol: match rectangle rendering and animation batch submission`).
- Japanese v1.00a target: 743424 bytes, SHA-256
  `4895ce367f6ab90c6593a94ca0ecfa2aabe7477f0a9b7dd2ee8860327069436c`.
- **94 exact owners, 23863 complete compared bytes, 801 resolved fields**.
  Inventory has 2047 rows, including provisional and library entries.
  Authored-code denominator, 100% exactness and whole-product closure are open.
- `config/matches.csv` is the ledger; `config/match-units.toml` contains the
  complete recipes; [PROGRESS.md](PROGRESS.md) is generated. All 42 retained
  linked producer contexts passed read-only receipt verification at handoff.
- VC9 RTM 15.00.21022.08. Shared tool payloads are immutable. TH125 owns its
  prefix, heavy-tool lock, Ghidra project and scratch. Use CPU 5, serialized
  bounded jobs, local English `gpt-6.1-sol: ...` commits and no push.
- REA is prohibited. Local scripts/Ghidra are available; IDA is permitted only
  when connected to this exact target. No Factory receipts are required.

## Latest completed work

The live VC9 LTCG register allocator is now traceable by exact function name
with `scripts/trace-vc9-allocator.py`. The score parser's 367 ordinary code
bytes remain identical under the debugger; 13 register requests and 10
cursor updates are captured. Its remaining 17 target residual bytes are
localized to decoder argument scheduling and downstream register choices.
See [the knowledge base](KNOWLEDGE_BASE.md#live-vc9-register-request-tracing-2026-12-02)
for the pinned compiler RVAs and reproduction command.

Six score-progress queries now match completely (668 bytes, 18 fields).
The full 316-byte unlock rule is authored as a 324-byte candidate; its
highest-unlocked-group caller is exact independently. The 185-byte
group-attempt query was omitted from the automatic inventory. All 14
preexisting shared-header dependents remain exact.

The real score-data constructor at `0x43D1C0` matches 240/240 bytes
with 15 fields and verified path/name literals. The allocation size is
0x15e1c. All twelve existing shared-header consumers replay exact.
The new-expression factory at 0x43D330 is exact across 96 bytes and
five fields, with a separately verified 82-byte EH closure.

The previously omitted global score-data deletion entry at `0x43D390`
is exact across 38 bytes and four linked fields. Real guarded C++ delete
produces the native conditional ESI save/restore and unconditional global
reset. All eleven shared-header dependents remain exact.

The score-data buffer cleanup at `0x43D2B0` is exact across 118 bytes
and four free fields. The real nested two-character/140-scene lifetime
loop frees raw file and decoded pixel buffers and clears both flags.
Eight linked oracle checks pass; original destructor identity is open.

The best-shot record accessor at `0x43D1A0` now matches 32/32 bytes and
one global field in a bounded LTCG context containing the actual scene
preview caller and photo upload implementation. Eight oracle checks passed.

The ANM transparent pixel fixer at `0x45E050` is exact across 1866 bytes
including the local pointer and selector tables, with seven resolved fields
and seven oracle controls. Ordinary chained RGB clearing and typed packed
neighbor reads reproduce the VC9 frame and all four format loops.

The previously omitted clamped queue insertion at `0x449AB0` is exact
across 25 bytes; four linked oracle controls passed. It replaces the last
slot when full, unlike the rejecting push helpers. Positive capacity is a
precondition; original callers and method identity remain unknown.

The scene asset worker at `0x445FF0` is exact across 1587 bytes and 111
resolved fields; two queue push leaves share its primary translation unit
and independently replay exact. The compiler-selected ABI and exit store
order are reproduced with ordinary C++ and class-inline noinline methods.
Original source partition and whole-game runtime behavior remain open.

The four-corner gradient rectangle at `0x450EC0` is exact: 517 bytes,
14 resolved fields, eight positive/negative oracle checks. The natural C++
implementation lives in `src/SceneMessageGradient.cpp`; the independent-input
probe recovers the target register/stack ABI under VC9 LTCG without register
constraints. Original callers and original TU partition remain unknown.

Pulse tick `0x451350` is exact across 175 bytes/five fields (`04b88dc`).
Uniform rectangle `0x450CB0` and batch Flush `0x458ED0` independently match
499/213-byte primary owners with fourteen/eight fields (`2f8aeed`). Their
cold replay also covered all five affected tick/RNG selectors; 56 oracle
controls passed. Complete boundaries, tables/gaps and every field were reviewed.

All six message ticks and five draw callbacks are authored. Four ticks and
shared NextRandom32 are exact; exit-mode/phased shake and all five draw
callbacks remain nonexact. Destructor is authored but nonexact. Initializer,
factory and replay startup remain complete candidates, including the
initializer's nine-entry table. Matching support/EH code receives no extra
owner credit.

The render context retains a real independent batch-object input and actual
TaskCallback address escape. A minimal graph had incorrectly globalized
Flush's object. Source uses ordinary C++; no register constraints, extra ABI
arguments, machine-byte source, padding or relocation masking were adopted.

The factory fixture now links `/OPT:NOICF`: the identical kind-two/kind-seven
draw bodies otherwise fold to one address and invalidate its explicit callback
identity map. The corrected 15840-case fixture passes with real draw bodies
linked; it does not execute callbacks. This fixture setting does not establish
the original link flags.

## Resume and verify selectively

```bash
git status --short
python3 scripts/verify-target.py
# Read-only check against retained cold artifacts:
python3 scripts/compare-linked-function.py --unit draw-scene-message-rectangle
```

Run `scripts/verify-toolchain.py` on bootstrap or changed tool inputs.
After edits, derive affected selectors from
`linked_receipt.contract(unit)['inputs']`, which includes recursive quoted
headers. Fixed lists in old logs are historical. Do not default to `--all`.
For a change to the current message/render support graph, the related group is:

```bash
taskset --cpu-list 5 python3 scripts/replay-exact-units.py \
  --unit draw-scene-message-rectangle --unit flush-animation-draw-batch \
  --unit tick-scene-message-base --unit tick-scene-message-fade-in \
  --unit tick-scene-message-linear-shake --unit tick-scene-message-pulse \
  --unit next-random-32
```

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
| `photo-state-alias` | 3456 | Current recorded hashes; guarded COM/heap readback, pitch and selection replacement; actual GPU/failure/heap ownership excluded |
| `stage-script` | 1440 | Current recorded hashes; signed records and VM initialization early returns; interpreter excluded |
| `scene-clock` | 35280 | Current recorded hashes; deterministic clock adapters and real locks, three x87 precisions; actual sampling excluded |
| `main-menu-tick` | 4608 | Historical: recorded `GameState.hpp` hash changed |
| `player-reset` | 3600 | Historical: recorded `GameState.hpp` hash changed |
| `scene-lifecycle` | 11556 plus timer/state cases | Historical: recorded `GameState.hpp` and `SceneMessage.hpp` hashes changed |

There are 25 runtime proof bundles; 22 match their recorded file hashes.
Do not present the three historical bundles as current-source test passes.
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
| Scene asset queue leaves | `0x449B00` / `0x449A80` / `0x449AD0` | 106/106, 22/22, 22/22 | All three complete linked-PE cold replays exact with complete PDB owner receipts |
| Transparent-pixel fixer | `0x45E050` | 1866 / 1866 | Switch-index table and two switch-table bases align; five local case targets drift after first case; target frame `0x44`, primary candidate `0x4C`; no exact credit |
| Score record parser | `0x43D3E0` | 367 / 367 | All seven call fields resolved; 17 remaining byte differences in call scheduling and register allocation |
| Photo loader | `0x43DAF0` | 720 / 705 | Complete owner mismatch |
| Photo upload | `0x43DDC0` | 207 / 207 | Last recorded 13 frame/stack-byte differences |
| Photo save | `0x43D550` | 1440 / 1440 | 72 versus 70 fields; last 744 differences |
| Capture / edge repair | `0x433A50` / `0x43E2C0` | 350 / 351; 809 / 863 | Frame and data-flow differences |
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

Useful next evidence lies in the original per-corner rectangle caller graph,
remaining message lifetime/initialization relationships, player/scene action
callees and interpreter `0x454430`. Main/window/audio startup, large provisional
photo owners, complete data placement and product linking remain open.
Do not repeat parameter/local-order matrices or infer exactness from prefixes.

## Retained reproduction and cleanup

- Accepted artifacts: `build/match-linked/` directories referenced by the
  manifest, including complete PE/MAP/PDB/object/receipt families; normal COFF
  artifacts in `build/match/`.
- Native fixtures: `build/probes/` plus `.analysis/run-*-runtime.py`, fixture
  C++, proof JSON and logs. The latest message/render family has fresh proofs.
- Candidate recovery: `.analysis/build-*.py`, `check-*.py`, target descriptors,
  normalized bytes, comparisons, disassembly and read-only decompiles remain.
  Older private builders can describe historical contexts; the manifest is
  canonical for accepted units.
- Recent evidence: `scene-message-render-cold-acceptance.log`,
  `scene-message-render-oracle-controls.log`,
  `scene-message-render-cold-family-comparison.json`,
  `animation-batch-primary-comparison.json`, `scene-message-pulse-*` and the
  four `scene-message*-runtime-proof.json` bundles.
- Cleanup removes only reproducible, unaccepted diagnostic build directories
  and Python bytecode caches: 29 diagnostic directories freed 52.7 MiB.
  `.analysis/handoff-cleanup.json` records exact paths and storage totals.
  Git objects are repacked while preserving commits and reflogs.
  Original resources, shared tools, Wine prefix,
  Ghidra project, accepted artifacts and runtime evidence are retained.
- The previous chronological documentation remains in Git at `2f8aeed`.
  Cross-game scan results in [TH12_REUSE.md](TH12_REUSE.md) are historical leads.

No reconstruction job is left running at handoff. Normal idle Wine services
may remain in the TH125-owned prefix. Do not stop other projects' services.
