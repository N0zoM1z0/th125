# TH125 continuation

Bootstrap is working with the Japanese v1.00a target, pinned VC9 RTM tools,
TH125-local Wine prefix and Ghidra project. The operator requested no REA and
explicitly suggested TH10, TH095 and TH12 as references. No other game files
or mutable analyzer/runtime state have been modified.

Six complete owners are strict exact: file existence, both angle helpers,
TH125-specific input repeat state, and both capture-geometry predicates.
They cover 1,309 bytes and 20 bound relocation fields. `config/matches.csv`
and generated `PROGRESS.md` contain accepted coverage. Whole-game
reconstruction, authored boundary reconciliation and runtime closure remain open.

The next selected owner is `StepStageVectorTween @ 0x4063A0` (883 bytes).
The systematic TH12 scan finds a complete structural lead, but the first
ordinary COFF source produces 866 bytes with a different value-return/self
ABI. Use the real VC9 LTCG context rather than forcing registers. TH12 has
working `ltcg_link.py`, `linked_image.py`, `compare-linked-function.py`,
`linked_receipt.py` and the `step-stage-vector-tween` recipe. Adapt only the
needed lane and keep TH125's prefix/project/targets isolated.

The reference graph uses `StageTween.cpp`, `StageEasing.cpp`,
`StageTween.hpp`, `StageScript.hpp`, `CameraVector.hpp`, and
`probes/stage-tween-context.cpp`; flags are `/TP /O2 /Ob1 /Gy /MT /Isrc
/EHsc /GL`. Private source leads are in `.analysis/stage-probe/`.
Read [TH12_REUSE.md](TH12_REUSE.md) for larger engine leads and the 7-byte
Ghidra wrapper versus 764-byte easing-owner boundary issue. Cross-game
structural matches confer no TH125 exact credit.

Useful commands:

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/replay-exact-units.py --unit photo-point-in-rectangle --unit photo-segments-intersect
python3 scripts/replay-exact-units.py --unit input-repeat-state
python3 scripts/scan-th12.py
python3 scripts/ghidra.py decompile .analysis/owner.c 0x004063A0
python3 scripts/ghidra.py query .analysis/callers.txt callers 0x004063A0
```

Private evidence includes `.analysis/photo-core.c`, `photo-geometry.c`,
`photo-callers.txt`, `photo-initial.c` (RNG), `stage-vector-target.c`, and
`.analysis/exact/` cold results/compiler logs. The geometry frontier is closed:
`PhotoPointInRectangle` is 246/246 and `PhotoSegmentsIntersect` is 505/505.
A bounded source probe identified legitimate reuse of the first orientation
value as swap scratch; no bytes or comparison fields were masked.

The photo update/capture owner `0x430AD0` is 8,051 bytes, with state dispatch,
clipping, targets and image surfaces. `0x433C20` is score-bonus presentation,
not camera charge. Read [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) for their
observed fields and TH095 comparison. Build larger engine/context knowledge
before compiling those LTCG bodies.
