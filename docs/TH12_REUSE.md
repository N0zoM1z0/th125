# TH12 code reuse leads

Historical lead list. Current acceptance and priorities are in the ledgers and
[RE_HANDOFF.md](RE_HANDOFF.md); this scan is not a work queue or a match ledger.

TH12 is the stronger engine-code reference for this target. Both executables
use VC9 RTM, and complete target-code scans find many shared code shapes.
TH095 remains useful for camera/gameplay vocabulary and source shapes
(parameter orders, member functions, control flow); its layouts and VC7.1
compiler profiles cannot be substituted.

The scan verifies both private executable identities, reads TH12 units marked
exact in its match ledger, and compares each complete reference code extent.
Only explicitly described address fields are wildcarded. This produces leads
for source/ABI recovery, not exact TH125 credit. The target must still be
compiled and compared with all fields bound independently.

Run `scripts/repo-python scripts/scan-twins.py` (optionally `--reference th12`,
`th11` or `th128`). It aligns every exact reference owner with TH125 inventory
starts of the same size, masks address-valued fields, and classifies leads as
A (identical masked bytes) or B (identical instruction shape). For each lead it
reads the reference's linkage offsets from TH125 to draft target values. The
results stay in the ignored `.analysis/twin-leads.json`. `pefile` is required.

The preserved bootstrap snapshot examined 285 reference owners and found 199
structural leads at 153 distinct target entry addresses. It is historical;
TH12 may have progressed since that scan. Repeated aliases and overlapping
extents are not additive coverage. Current TH125 acceptance is in
`config/matches.csv`, not in this table.

| TH125 address | Reference bytes | Lead | TH12 reference source |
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

Vector and fog interpolation are now complete TH125 matches. The real VC9
LTCG caller context reproduces the 883-byte vector owner; normal COFF had
produced 866 bytes with a different ABI. Fog required a TH125-specific source
refinement: inline accumulation and a separate out-of-line addition operation
recover all 737 bytes. These are accepted target results, rather than credit
from the cross-game scan.

`EvaluateStageEasing @ 0x464440` is now a reviewed 764-byte owner: 700 bytes of
code/alignment plus a 64-byte table. The original Ghidra row described only its
7-byte dispatch. All 16 destinations were checked against owned instruction
starts, and all 35 fields passed strict replay. `config/functions.csv` and the
reviewed boundary row now contain the complete extent.

`DecodeAnimationChunk @ 0x45F1F0` now passes all 811 bytes and 15 bound fields.
Four texture-creation owners, document load advancement and sprite setup also
pass cold complete comparisons in the same ordinary C++ caller graph. These
seven owners add 2,098 compared bytes and 53 resolved address fields.

The transparent-pixel owner at `0x45E050` is now an accepted complete
1866-byte TH125 owner, including both local tables and seven bound fields.
Its earlier source mismatch is superseded by maintained chained RGB clearing
and typed packed neighbor reads. Cross-game resemblance alone did not accept
it. Outstanding leads include window handling, text drawing and audio.
Text surface release/create/initialization are exact; text drawing remains
unaccepted. Resource loading, archived-file reading, decompression, both
block-XOR
directions and archive lookup have subsequently passed six independent
primary-source comparisons, adding 1,859 bytes with 59 bound address fields.

Compression search, four tree operations and reset now add another 810 exact
bytes and 56 bound fields in six complete owners. The actual 795-byte encoder
remains an unaccepted candidate; the retained source emits 793 bytes. TH095
helps identify token and dictionary-copy variable roles, while TH125 target
instructions decide acceptance. Its best-shot serialization caller is also
a camera-persistence lead. Most remaining shared owners use LTCG and need
their caller contexts. Small STL instances
in the scan must be classified as library/compiler code rather than counted
as authored work.

The positioned and centered formatters are also now authored. The centered
owner at `0x45FA40` was recovered from a gap in the bootstrap inventory. Read
`RE_HANDOFF.md` and the generated `PROGRESS.md` for current acceptance and
remaining differences; this scan snapshot is historical.
