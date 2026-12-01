# TH125 continuation

The Japanese v1.00a target and VC9 RTM tools are pinned. REA is prohibited by
the operator; use local scripts/Ghidra and only target-attested IDA if needed.
TH125 owns its Wine prefix, project and compiler lock. Other games' shared
immutable tool payloads are read-only references.

The current exact ledger has 22 complete owners, 6,232 compared bytes and 133
resolved address fields. The interpolation family, easing dispatch and seven
ANM decoding/texture/sprite owners pass real VC9 LTCG contexts. See generated
`PROGRESS.md`; whole-game reconstruction and authored coverage remain open.

## Next selected owner

Review `LoadResourceFile @ 0x463050` (466-byte structural lead). Its source is
already present as unaccepted ANM support. Inspect its complete target owner,
callers, archive/runtime views and bindings before a primary-source cold replay.
TH12's manifest supplies context hypotheses, never target addresses or credit.
The ANM-only graph emits a 259-byte resource helper because its callers pass
the disk flag as constant 1; preserve the real archive path in a full caller
graph before comparing the 466-byte target. This smaller support emission is
not a candidate boundary.
Continue with archive decompression at `0x44B0F0` if the resource-loading graph
needs it. Keep one meaningful owner through complete comparison.

The transparent-pixel frontier is documented in `KNOWLEDGE_BASE.md`. Its
complete extent is now correctly 1,866 bytes, including both sparse-switch
tables. Current source is nonexact despite original TH12/TH125 binary reuse.
Do not repeat the broad private local-variable matrices: helper escape,
frame allocation and A8 byte-load scheduling remain open. The two provisional
upload sources differ only in frame/alignment decisions; real target callers
are `0x41EA80` (1,042 provisional bytes) and `0x443290` (1,306). Their source
graph is a more grounded next experiment than forcing compiler/register knobs.

ANM exact contexts are `AnimationChunkDecode`, `AnimationTexture`, and
`AnimationSprite` under `build/match-linked/`. The first also owns the accepted
load-advancement function. `AnimationTransparentPixels.cpp`, resource/error
helpers and upload sources remain unaccepted dependencies/candidates. Changing
any shared supporting source requires replaying the seven affected ANM units;
the unrelated interpolation and COFF cohorts need no automatic rebuild.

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
python3 scripts/replay-exact-units.py --unit decode-animation-chunk --unit advance-animation-document --unit store-animation-sprite --unit create-animation-file-texture --unit create-animation-embedded-texture --unit create-animation-empty-texture --unit create-animation-render-target
python3 scripts/test-linked-oracle.py --unit step-stage-vector-tween --unit step-stage-fog-tween --unit evaluate-stage-easing
python3 scripts/ghidra.py decompile .analysis/resource-file-target.c 0x00463050
```

LTCG outputs are non-runnable diagnostic link contexts with unresolved-symbol
data anchors. Exactness requires fresh source/tool/artifact bindings, complete
primary-TU PDB ownership, all fields and exact local destinations. Shared
`winbind`/NTLM tooling is selected through `.tools/winbind`; no other game's
Wine state is used. `bootstrap-local-tools.py` selects it on a fresh checkout.

Private current results are in `.analysis/exact/`, `animation-chunk-acceptance.log`,
`animation-texture-acceptance.log`, and `animation-leaves-acceptance.log`.
Focused linked controls pass on the new external-field owners and fieldless
sprite; the harness now skips inapplicable field mutations for fieldless
owners. Original target
files, Ghidra project and current `build/match-linked/` contexts must be kept.
The large photo capture owner `0x430AD0` and score presentation `0x433C20`
remain future work; TH095 supplies gameplay leads, while TH12 is the closer
engine/compiler reference.
