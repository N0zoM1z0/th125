# TH125 continuation

The Japanese v1.00a target and VC9 RTM tools are pinned. REA is prohibited by
the operator; use local scripts/Ghidra and only target-attested IDA if needed.
TH125 owns its Wine prefix, project and compiler lock. Other games' shared
immutable tool payloads are read-only references.

The current exact ledger has 42 complete owners, 9,535 compared bytes and 281
resolved address fields. The interpolation family, easing dispatch and seven
ANM decoding/texture/sprite owners plus six resource/archive owners pass real
VC9 LTCG contexts. Six compression search/tree/reset owners and five best-shot storage/checksum
owners have also passed. Three scene-asset queue owners now pass in the full
worker/load/storage linked context.
See generated
`PROGRESS.md`; whole-game reconstruction and authored coverage remain open.

## Next selected owner

The worker's real main-thread consumer is now fully authored in
`src/ScenePreview.cpp`, with real lookup/interrupt and scene-script dependencies
in `AnimationRuntime.hpp`, `AnimationVmLookup.cpp`, `AnimationVmInterrupt.cpp`,
`SceneAnimation.cpp`, and `BestShotAccess.cpp`. The reviewed consumer at
`0x443290..0x4437A9` has 1306 bytes, 355 instructions, 55 internal branches,
four returns, and 51 independently bound address fields. It remains nonexact;
the current cold candidate is 1281 bytes with 51 fields and a 12-byte local
frame, versus the target's 16-byte frame. None of these new owners is in the
exact ledger. Read the preview/interrupt
section of `KNOWLEDGE_BASE.md` before changing the graph.

Reproduce with `.analysis/build-scene-preview.py`, then
`.analysis/check-scene-preview.py` and `.analysis/diff-scene-preview.py`.
Full diagnostic artifacts are `build/match-linked/ScenePreview`; the target
contract is `.analysis/consume-scene-assets-unit.json` and private input/artifact
bindings are `.analysis/scene-preview-candidate-receipt.json`. Current comparison
and instruction-shape diagnostics are `scene-preview-text-comparison.log` and
`scene-preview-text-instruction-diff.txt` under `.analysis/`. Incremental relinks
in `build/probes/ScenePreviewDiagnostic` are diagnostics only, never acceptance.

The actual consumer context still emits the best-shot upload's 207-byte body
with the same thirteen frame/stack-offset mismatches. Target generic VM lookup
keeps the ID on the stack; the current 73-byte source promotes it to a register
versus native 79. Immediate interrupt dispatch's native 128-byte owner aligns
ESP to eight, while its current source does not. The interpreter at 0x454430
is still external. Recover source/callee relationships rather than adding frame
padding, extra arguments or forced registers. The formerly guessed centered
text call is now the real right-aligned `AnimationVmView::FormatRightAlignedText`
method, with complete glyph/GDI/pixel dependencies. See the text frontier below.

The shared scene header now exposes document/selection/animation-ID fields
without changing any previous offsets. Its three affected exact queue owners
cold-replayed in `.analysis/scene-preview-queue-acceptance.log`; all twelve
focused checks passed in `.analysis/scene-preview-queue-oracle-controls.log`.
The older ANM/archive/storage contexts do not include this scene header, so no
unrelated replay was needed. New preview sources are not yet dependencies of
the accepted queue recipe.

## Sprite text frontier

`AnimationVmText.cpp`, `SpriteText.*`, `TextSurface.hpp`,
`TextSurfaceRendering.cpp`, `TextSurfacePixels.cpp`, and
`probes/animation-vm-text-context.cpp` retain the complete six-owner text
pipeline. All six extents, branches and address bindings are reviewed. No
text owner is exact: target/source sizes are 225/225, 173/169, 631/637,
523/512, 165/152 and 872/847. In particular the 225-byte method has six fields
on both sides but different float-constant/conversion offsets (154/161 versus
141/148); equal lengths do not establish a match.

Private reproduction is `.analysis/build-animation-vm-text.py`, then
`.analysis/check-animation-vm-text.py` and `.analysis/check-text-pipeline.py`.
The latter writes `.analysis/text-pipeline-target-units.json`; the first
method's complete primary-TU contract is
`.analysis/format-right-aligned-sprite-text-unit.json`. The pixel support TU is
normal COFF; the others use VC9 LTCG. An attempted logical parameter/branch
reordering did not fix the method and was removed. Keep the real source inputs.
An additional real glyph-renderer caller is the provisional 148-byte formatter
at 0x45F8B0. Recover its complete body and arguments next; supplying actual
formatting callers is preferable to more private argument-order experiments.

The two pixel functions passed 864 isolated native differential comparisons.
Reproduce with `.analysis/run-text-pixels-runtime.py`; its proof and limitations
are in `KNOWLEDGE_BASE.md`. The original image is mapped unchanged, only the
two reviewed call-free owners execute, and the game entry point never runs.
The harness's workspace is a test fixture, not reconstructed product placement.
GDI/texture runtime closure remains open. Current tracked changes affect no
existing exact recipe inputs; no unrelated exact cohort required rebuilding.

## Scene asset worker frontier

Continue the complete source worker `src/SceneAssets.cpp` against
`0x445FF0..0x446622` (1587 bytes), registered as `ProcessSceneAssetQueue`.
It was completely absent from the
bootstrap inventory. The code has 364 instructions, 64 checked local branch
targets, one return, and the actual photo-load call at `0x44623B`. The complete
read-only Ghidra hypothesis is `.analysis/scene-asset-worker-target.c`;
`.analysis/scene-asset-worker-boundary.json` retains the independent boundary
check. `.analysis/decompile-scene-asset-worker.py` can reproduce that private
recovery without persisting analyzer changes. The inventory has 2009 rows.

TH095's `SceneSelectAssets.cpp` supplied an algorithm lead. The TH125 partial
view, queue API, lock boundaries and failure/cancellation paths are now in
`SceneAssets.hpp`, `SceneAssetQueue.cpp`, and `SceneAssetRuntime.*`; the worker
implements all three asset paths. The generic lock helpers remain nonexact.
`MainRuntime.hpp` exposes observed exit/active fields at +0x7FC/+0x800 without
changing any previous offsets or the partial view size. Read the scene-worker
section of `KNOWLEDGE_BASE.md` for publication edge cases and rejected compiler
experiments before making changes.

Private reproduction is `.analysis/build-scene-assets.py`, followed by
`.analysis/check-scene-assets.py` and the diagnostic
`.analysis/diff-scene-assets.py`. The checker independently binds all 111
target fields and requires the complete primary-TU PDB owner. The source
has the native 0x114-byte local frame but emits 1597 bytes with 110 fields;
the 1587-byte target has 111 fields. The final cold comparison is recorded in
`.analysis/scene-assets-final-comparison.log`, with private input/artifact
bindings in `.analysis/scene-assets-final-candidate-receipt.json`. Do not count it
or the generic runtime locks from their presence in a linked context.
Keep the plain source remainder; constant-divisor helper and `/Os` experiments
did not reproduce the target. Actual consumer `0x443290` is still a useful
next graph lead, alongside concrete differences in this full worker.

The queue acceptance log is `.analysis/scene-assets-cold-acceptance.log`:
three new primary owners plus fourteen existing units affected by the runtime
view all cold-replayed exactly. The new fieldless owners passed twelve focused
controls in `.analysis/scene-asset-queue-oracle-controls.log`. Changing the
worker/runtime/load/storage/archive support graph requires replaying all three
queue units. Changing `MainRuntime.hpp` additionally affects the seven ANM
owners, resource load/lookup and five accepted storage owners; select those
explicitly rather than rebuilding unrelated interpolation/compression units.

The photo loader's complete 720-byte
target has 29 fields; current source is 705 and strict comparison rejects its
size. Private reproduction is `.analysis/build-best-shot-load.py` followed by
`check-best-shot-load.py`. No loader exact credit.

`BestShotUpload.cpp` matches the native integer instruction/register sequence
and all three linkage positions, but its complete 207-byte comparison still
has 13 differing bytes from local frame 20 versus target 24. All are frame
allocation or derived stack offsets. Keep the plain real locals. `/EHsc`,
`/arch:SSE2`, a texture-slot parameter specialized to one, and a manager member
method did not fix it. A real-local aggregate instead added alignment and
stores and was removed. The actual consumer is `0x443290` (call `0x443624`).

## Save dependency frontier

`SaveBestShotData @ 0x43D550` is the complete 1,440-byte persistence
owner in `src/BestShotSave.cpp`. The current recipe emits 1,440 bytes but
fails exhaustive fields: 70 source versus 72 target. No save match unit or
exact credit. `.analysis/save-best-shot-data-target-unit.json` independently
binds all 72 target fields; `.analysis/check-best-shot-save.py` retains the
strict diagnostic against `build/match-linked/BestShotSave`.
The two missing global loads follow the first metadata write. Target then
recomputes the current scene index before copying the 64-bit timestamp;
source still reuses the scene address. Getters/copy variants did not fix it.
The scene serialization loop now has the target checksum-pointer progression.
Keep the dynamic cipher probe to prevent constant argument specialization.
Do not equate equal owner lengths with a match.

## Encoder dependency frontier

`CompressReplayData @ 0x44ADD0` is a reviewed 795-byte owner with 240
instructions and 27 independently decoded fields. The single source candidate
is `src/ReplayCompressionEncoder.cpp`, sharing `ReplayCompression.hpp` with the
now-exact search/tree family. Current complete PDB size is 793, so there is no
encoder match unit or exact credit. Keep the whole 795-byte target boundary.

Private current candidate artifacts are in `build/match-linked/ReplayCompressionEncoder`.
`.analysis/compress-replay-data-target-unit.json` has the independently derived
target field positions/bindings; the `*-current-unit.json` diagnostic describes
candidate positions, which may differ and cannot substitute for target fields.
`.analysis/compare-replay-encoder-instructions.py` displays instruction-shape
differences for diagnosis only. No masked score is an acceptance result.

Target loads the input cursor before reset, keeps match length in ESI across
the outer loop, and spills the output base. Current code instead retains the
output base and uses different live slots/registers. TH095 confirms distinct
next-match and current-token copy counts; its backing-name/var-order tricks
and VC7.1 profile were not copied. The current ordinary branch-specific copy
count emits 793 bytes. Nonzero countdown and normal-versus-LTCG reset support
were tried without a match; see `KNOWLEDGE_BASE.md` before repeating them.

Real callers are `0x43BFC0` (1,727 provisional bytes; call `0x43C30C`) and
`0x43D550` (1,440; calls `0x43D85D` / `0x43D9B2`). The latter contains best-shot
serialization and is a useful camera-persistence lead. Their target-attested
Ghidra hypotheses are `.analysis/replay-encoder-game-callers.c`; caller scanning
and instruction decoding are in `replay-encoder-callers-scan.json`. Recover real
source relationships or a concrete remaining data-flow difference next.

Resource loading now passes its complete 466-byte primary owner; the ANM-only
259-byte specialized emission was never accepted. Archived-file reading,
472-byte LZSS decoding, both 284-byte block transforms and 53-byte lookup also
pass independent cold comparisons. The code binds an 8 KiB window at `0x4CE900`
and cipher rules at `0x4AD210`; separate data ownership and runtime extraction
remain open. The exact sources and recipes are already retained locally.

Compression family acceptance uses `ReplayCompressionMatchSearch` and one
`ReplayCompressionTreeOps` linked context, plus the normal 52-byte reset COFF
owner. The node/root alias is important: `0x4CE8F8` equals node 8192's right
field in the view at `0x4B68F0`. The existing decoder owns the sole source
window definition at the observed `0x4CE900` binding. Independent data placement
and product runtime closure remain open. Changing the shared compression header
or encoder support requires selecting these six affected units, plus any other
recipe that actually includes the changed input; do not rebuild unrelated cohorts.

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
load-advancement function. `AnimationTransparentPixels.cpp`, error
helpers and upload sources remain unaccepted dependencies/candidates. Changing
shared inputs requires selecting affected owners across the ANM/archive graphs;
the unrelated interpolation and COFF cohorts need no automatic rebuild.

## Best-shot source graph

`BestShotSave.cpp`, `BestShotLoad.cpp`, `BestShotUpload.cpp`,
`BestShotData.hpp`, `PhotoPixelReadback.cpp`,
`PhotoPixelRepair.cpp`, `SharedFile.cpp`, `SharedFileWrite.hpp`,
`AlignedChecksum.hpp`, and `probes/best-shot-save-context.cpp` retain the real
save-pipeline candidate and its TH125 views. The five accepted storage owners
are in `BestShotSave` and `SharedFile` cold contexts. Their final replay log is
`.analysis/storage-shared-header-acceptance.log`; `.analysis/storage-shared-header-oracle-controls.log`
records all 36 focused controls. Changing any support source in either recipe
requires replaying those five explicit units. Earlier compression recipes do
not include these new storage sources.

The save/capture/edge targets remain 1440/350/809 bytes, with candidates
1440/351/863 at this checkpoint. No exact credit. The capture target's local
frame is 16 bytes versus source 12; the row-copy body is much closer than its
entry register/global-load ordering. Its actual large photo-update caller is
`0x430AD0`, has an eight-byte-aligned frame and keeps the camera live after
capture. An aligned small caller, `/Zi`, and ordinary fastcall encoder test
failed to change the remaining gaps. No phantom arguments/padding were used.
Read the persistence section in `KNOWLEDGE_BASE.md` before further changes.
Scene metadata now uses a four-byte-aligned 64-bit timestamp, independently
identified from the native time call. The save candidate still caches the
current scene address across the first metadata write; recover the native
alias-sensitive reloads next. The target still performs metric reads for negative photo
indices before its repair guard. Preserve failure-path leaks/cwd behavior.

The shared `PhotoFileHeaderView` is 0x94 bytes. Its byte `+5` is
`bytesPerPixel` (two or four), and E5 in the runtime best-shot record is
`pixelsValidated`. Scene definitions have the observed 0x74 stride. The new
load/upload sources are unaccepted candidates and are not extra dependencies
of the five accepted storage recipes. Do not rebuild unrelated families.

A private reader validated the packaged full-unlock save: 216 scene records
plus one profile, all 217 checksums valid. Each character's 108 scene indices
matches the EXE's 14 definition groups. Reproduce with
`.analysis/inspect-operator-score.py`; its sample hash and limits are in
`KNOWLEDGE_BASE.md`. The sample is private; this is data-format validation,
not a game-runtime result.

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
python3 scripts/replay-exact-units.py --unit load-resource-file --unit read-archived-file --unit decompress-archive-data --unit scatter-xor-blocks --unit gather-xor-blocks --unit find-archive-entry
python3 scripts/replay-exact-units.py --unit replay-compression-match-search --unit replay-compression-delete-private --unit replay-compression-splice-private --unit replay-compression-replace-private --unit replay-compression-predecessor --unit replay-compression-tree-reset
python3 scripts/test-linked-oracle.py --unit step-stage-vector-tween --unit step-stage-fog-tween --unit evaluate-stage-easing
python3 scripts/test-linked-oracle.py --unit replay-compression-match-search --unit replay-compression-delete-private --unit replay-compression-splice-private --unit replay-compression-replace-private --unit replay-compression-predecessor
python3 scripts/replay-exact-units.py --unit open-shared-file-for-write --unit write-shared-file --unit close-shared-file-for-write --unit release-best-shot --unit sum-aligned-words
python3 scripts/test-linked-oracle.py --unit open-shared-file-for-write --unit write-shared-file --unit close-shared-file-for-write --unit release-best-shot --unit sum-aligned-words
python3 scripts/replay-exact-units.py --unit pop-scene-asset-queue --unit push-scene-asset-pointer --unit push-scene-asset-word
python3 scripts/test-linked-oracle.py --unit pop-scene-asset-queue --unit push-scene-asset-pointer --unit push-scene-asset-word
python3 scripts/ghidra.py decompile .analysis/replay-compression-encoder-target.c 0x0044ADD0
```

LTCG outputs are non-runnable diagnostic link contexts with unresolved-symbol
data anchors. Exactness requires fresh source/tool/artifact bindings, complete
primary-TU PDB ownership, all fields and exact local destinations. Shared
`winbind`/NTLM tooling is selected through `.tools/winbind`; no other game's
Wine state is used. `bootstrap-local-tools.py` selects it on a fresh checkout.

Private current results are in `.analysis/exact/`, `animation-chunk-acceptance.log`,
`animation-texture-acceptance.log`, and `animation-leaves-acceptance.log`.
The next six owners' logs are `resource-file-acceptance.log`,
`archive-owners-acceptance.log` and `archive-cipher-acceptance.log`; all 48
focused controls passed. Their graph-local recipes use `ResourceFile`,
`ReadArchivedFile`, `ArchiveDecompress`, `ByteCipher` and `ArchiveLookup`
under `build/match-linked/`.
The compression family's current source/header/caller graph was cold-replayed
in `.analysis/replay-compression-final-acceptance.log`; all six owners pass.
Its five linked owners pass 40 focused positive/negative controls. The encoder
candidate remains outside both the manifest and exact ledger.
Focused linked controls pass on the new external-field owners and fieldless
sprite; the harness now skips inapplicable field mutations for fieldless
owners. Original target
files, Ghidra project and current `build/match-linked/` contexts must be kept.
The large photo capture owner `0x430AD0` and score presentation `0x433C20`
remain future work; TH095 supplies gameplay leads, while TH12 is the closer
engine/compiler reference.
