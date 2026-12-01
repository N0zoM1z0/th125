# TH125 continuation

Bootstrap is working with the Japanese v1.00a target, pinned VC9 RTM tools,
TH125-local Wine prefix and Ghidra project. The operator requested no REA and
explicitly suggested TH10, TH095 and TH12 as references. No other game files
or mutable analyzer/runtime state have been modified.

Four complete owners are strict exact: file existence, both angle helpers,
and the TH125-specific input repeat state (558 bytes, 20 bound relocations).
`config/matches.csv` and generated `PROGRESS.md` contain accepted coverage.
`config/functions.csv` is a provisional Ghidra inventory, not an authored-code
coverage denominator. Whole-game reconstruction remains in progress.

Current work is the photo geometry used by capture owner `0x430AD0`.
`src/PhotoGeometry.cpp` contains natural initial source candidates for
`PhotoPointInRectangle @ 0x464820` (246 bytes) and
`PhotoSegmentsIntersect @ 0x464C30` (505 bytes). Neither is accepted yet.
First comparisons produced 244 and 475 bytes. The first point-helper attempt
mutated arguments; try separate delta locals and the target's conditional
ordering. Segment comparison first differs in spilled temporary placement
and floating comparison branching. Keep full target extents.

Private evidence:

- `.analysis/photo-core.c`: photo initializer/destructor/factory,
  pause/resume, capture update, pixel helper and score presentation hypotheses.
- `.analysis/photo-geometry.c`: six geometric helpers; read assembly before
  accepting floating comparison or custom ABI guesses.
- `.analysis/photo-initial.c`: RNG observations. `0x439650` was an invalid
  exploratory address and has no function evidence.
- `.analysis/exact/`: cold results and compiler logs for accepted owners.
- `.analysis/geometry-probes.*`: bounded source-shape experiments.

Useful commands:

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/replay-exact-units.py --unit file-exists
python3 scripts/replay-exact-units.py --unit add-angles --unit normalize-angle
python3 scripts/replay-exact-units.py --unit input-repeat-state
python3 scripts/ghidra.py decompile .analysis/owner.c 0x00430AD0
python3 scripts/ghidra.py query .analysis/callers.txt callers 0x00464820
python3 scripts/compare-coff-function.py build/match/PhotoGeometry.obj --list-functions --json
```

`docs/KNOWLEDGE_BASE.md` records target-specific layouts and comparison leads.
The next substantial photo owner is `0x430AD0`, covering capture states,
clipping, targets and image surfaces. `0x433C20` presents score bonuses;
it is not the camera charge updater. Recover callers and register arguments
before trying to compile those LTCG bodies.
