# TH125 continuation

The Japanese v1.00a target and VC9 RTM tools are pinned. REA is prohibited by
the operator; use local scripts/Ghidra and only target-attested IDA if needed.
TH125 owns its Wine prefix, project and compiler lock. Other games' shared
immutable tool payloads are read-only references.

The current exact ledger has 15 complete owners, 4,134 compared bytes and 80
resolved address fields. The vector/fog interpolation family and the complete
easing dispatch are closed through real VC9 LTCG contexts. See generated
`PROGRESS.md`; whole-game reconstruction and authored coverage remain open.

## Next selected owner

Recover `DecodeAnimationChunk @ 0x45F1F0` (811 bytes), the largest remaining
complete structural lead in the TH12 scan. Use TH12's `decode-animation-chunk`
recipe in `~/coding/codex_ida/th12-reconsctruction/th12/config/match-units.toml`.
Its primary source is `AnimationChunk.cpp`; supports include transparent-pixel,
texture and sprite sources, `animation-texture-context.cpp`, error logging and
resource loading. Copy only the necessary declared inputs, review TH125 layouts
and callees, and derive bindings from this target before acceptance.

The target hypothesis is `.analysis/animation-chunk-target.c`. It checks chunk
version 7, dispatches to render-target/empty/file/embedded texture helpers at
`0x45ED40` / `0x45ECF0` / `0x45E9D0` / `0x45EBD0`, and registers sprites at
`0x45F760`. Logging is at `0x463740`; decompiler register/parameter guesses
still need assembly and caller review. The structural
scan (`scripts/scan-th12.py`) supplies leads, never exact credit. Start with the
first complete source/context and compare early. Reuse the working local LTCG
lane; do not add another build system or force private registers through a fake
calling convention.

## Exact interpolation context

`src/StageTween.cpp`, `StageEasing.cpp`, `StageTween.hpp`, `StageTimer.hpp`,
`CameraVector.hpp` and the two `probes/stage-*-context.cpp` files retain the
current graph. Flags are `/TP /O2 /Ob1 /Gy /MT /Isrc /EHsc /GL`.
`StepStageVectorTween` is 883/883; `StepStageFogTween` is 737/737. Natural inline
fog accumulation plus the ordinary out-of-line addition preserves target
operator boundaries and temporary lifetimes. Six direct factor/arithmetic/
packing owners also pass in the same graph.

The easing owner is 764/764, including its 64-byte table and all 16 cases.
Its 35 fields include 17 exact local addresses. The old Ghidra 7-byte wrapper
boundary was replaced in the canonical inventory and reviewed boundary table.
The source/view layout and failed source-shape leads are summarized in
`KNOWLEDGE_BASE.md`.

The 83-byte `AdvanceStageTimer @ 0x463EC0` remains nonexact (eight branch bytes;
LEA/EAX versus target INC EDX/MOV EAX). Its source keeps defined unsigned
increment arithmetic. Do not count the helper from callers' exact results.

## Reproduction

```bash
python3 scripts/verify-target.py
python3 scripts/verify-toolchain.py
python3 scripts/replay-exact-units.py --unit step-stage-vector-tween --unit step-stage-fog-tween --unit stage-vector-tween-factor --unit stage-fog-tween-factor --unit subtract-stage-fog --unit scale-stage-fog --unit add-stage-fog --unit pack-stage-fog
python3 scripts/replay-exact-units.py --unit evaluate-stage-easing
python3 scripts/test-linked-oracle.py --unit step-stage-vector-tween --unit step-stage-fog-tween --unit evaluate-stage-easing
python3 scripts/ghidra.py decompile .analysis/owner.c 0x0045F1F0
```

LTCG outputs are non-runnable diagnostic link contexts with unresolved-symbol
data anchors. Exactness requires fresh source/tool/artifact bindings, complete
primary-TU PDB ownership, all fields and exact local destinations. Shared
`winbind`/NTLM tooling is selected through `.tools/winbind`; no other game's
Wine state is used. `bootstrap-local-tools.py` selects it on a fresh checkout.

Private current results are in `.analysis/exact/`, `stage-family-acceptance.log`
and `linked-oracle-checks.log`. Twenty-five linked positive/negative controls
and the affected two-owner COFF orchestration smoke passed. Original target
files, Ghidra project and current `build/match-linked/` contexts must be kept.
The large photo capture owner `0x430AD0` and score presentation `0x433C20`
remain future work; TH095 supplies gameplay leads, while TH12 is the closer
engine/compiler reference.
