# TH12 code reuse leads

TH12 is the stronger engine-code reference for this target. Both executables
use VC9 RTM, and complete target-code scans find many shared code shapes.
TH095 remains useful for camera/gameplay vocabulary; its structures and
compiler profiles cannot be substituted.

The scan verifies both private executable identities, reads TH12 units marked
exact in its match ledger, and compares each complete reference code extent.
Only explicitly described address fields are wildcarded. This produces leads
for source/ABI recovery, not exact TH125 credit. The target must still be
compiled and compared with all fields bound independently.

Run `python3 scripts/scan-th12.py`. This read-only analysis helper additionally
requires the already installed `pefile` package. Full results stay in the
ignored `.analysis/th12-structural-leads.json`.

The bootstrap scan examined 285 reference owners and found 199 structural leads at 153 distinct target entry addresses. Repeated aliases and overlapping extents are not additive coverage.

| TH125 address | Reference bytes | Lead | Source |
| --- | ---: | --- | --- |
| `0x4063a0` | 883 | step-stage-vector-tween | `src/StageTween.cpp` |
| `0x45f1f0` | 811 | decode-animation-chunk | `src/AnimationChunk.cpp` |
| `0x464440` | 764 | evaluate-stage-easing | `src/StageEasing.cpp` |
| `0x45e9d0` | 503 | create-animation-file-texture | `src/AnimationTexture.cpp` |
| `0x44b0f0` | 472 | decompress-archive-data | `src/ArchiveDecompress.cpp` |
| `0x463050` | 466 | load-resource-file | `src/ResourceFile.cpp` |
| `0x44e960` | 418 | main-window-proc | `src/MainWindow.cpp` |
| `0x44b340` | 416 | replay-compression-match-search | `src/ReplayCompressionSearch.cpp` |
| `0x44c020` | 396 | create-text-surface | `src/TextSurface.cpp` |
| `0x465cd0` | 353 | recreate-music-buffers | `src/MusicStream.cpp` |
| `0x44ceb0` | 346 | initialize-text-resources | `src/TextResources.cpp` |
| `0x42a580` | 344 | apply-camera | `src/Camera.cpp` |
| `0x40c170` | 331 | step-animation-float-scalar-tween | `src/AnimationTween.cpp` |
| `0x44a190` | 300 | read-archived-file | `src/Archive.cpp` |
| `0x4632c0` | 297 | write-whole-file | `src/WholeFile.cpp` |
| `0x45ebd0` | 287 | create-animation-embedded-texture | `src/AnimationTexture.cpp` |
| `0x462e10` | 284 | scatter-xor-blocks | `src/ByteCipher.cpp` |
| `0x462f30` | 284 | gather-xor-blocks | `src/ByteCipher.cpp` |
| `0x465590` | 272 | configure-primary-sound-format | `src/MusicStream.cpp` |
| `0x462160` | 267 | poll-joystick-buttons | `src/JoystickButtons.cpp` |

The next owner is `StepStageVectorTween @ 0x4063A0` (883 bytes). Its complete
non-address shape matches TH12, but a first ordinary COFF compile produces
866 bytes and a different return/self ABI. Reproduce TH12's real VC9 LTCG
context: `StageTween.cpp`, `StageEasing.cpp`, and `stage-tween-context.cpp`,
with `/O2 /Ob1 /Gy /MT /EHsc /GL`. Preserve the actual value-return ABI;
do not force it with a fictitious declaration. Private copied source/context
leads are in `.analysis/stage-probe/`.

`EvaluateStageEasing @ 0x464440` illustrates an inventory hazard: its 764-byte
reference extent has a complete structural lead, while Ghidra inventories a
7-byte dispatch wrapper. Review case blocks and the owned table before
reconciling it. The source spelling and matching byte range alone do not
establish a reviewed owner.

After tween recovery, animation decoding (811 bytes), archive decompression,
resource loading and byte-cipher helpers provide concrete engine reuse leads.
Most of these use LTCG and need their caller contexts. Small STL instances
in the scan must be classified as library/compiler code rather than counted
as authored work.
