# TH125 reconstruction progress

- Function inventory rows: 2,044 (includes provisional and runtime/library entries).
- Reviewed exact source owners: 81.
- Complete compared owner bytes: 20,780.
- Authored-code denominator and whole-product closure: not established.

| Unit | Target | Bytes |
| --- | --- | ---: |
| file-exists | `0x00463230` | 141 |
| normalize-angle | `0x00463B20` | 145 |
| add-angles | `0x00463A80` | 157 |
| input-repeat-state | `0x00465340` | 115 |
| photo-point-in-rectangle | `0x00464820` | 246 |
| photo-segments-intersect | `0x00464C30` | 505 |
| step-stage-vector-tween | `0x004063A0` | 883 |
| evaluate-stage-easing | `0x00464440` | 764 |
| step-stage-fog-tween | `0x00406730` | 737 |
| stage-vector-tween-factor | `0x00406AC0` | 39 |
| stage-fog-tween-factor | `0x00406AF0` | 45 |
| subtract-stage-fog | `0x00406B30` | 61 |
| scale-stage-fog | `0x00406B70` | 64 |
| add-stage-fog | `0x00406BB0` | 61 |
| pack-stage-fog | `0x00406CC0` | 171 |
| decode-animation-chunk | `0x0045F1F0` | 811 |
| create-animation-file-texture | `0x0045E9D0` | 503 |
| create-animation-embedded-texture | `0x0045EBD0` | 287 |
| create-animation-empty-texture | `0x0045ECF0` | 67 |
| create-animation-render-target | `0x0045ED40` | 69 |
| advance-animation-document | `0x0045F110` | 212 |
| store-animation-sprite | `0x0045F760` | 149 |
| load-resource-file | `0x00463050` | 466 |
| decompress-archive-data | `0x0044B0F0` | 472 |
| read-archived-file | `0x0044A190` | 300 |
| scatter-xor-blocks | `0x00462E10` | 284 |
| gather-xor-blocks | `0x00462F30` | 284 |
| find-archive-entry | `0x0044A300` | 53 |
| replay-compression-match-search | `0x0044B340` | 416 |
| replay-compression-delete-private | `0x0044B4E0` | 79 |
| replay-compression-splice-private | `0x0044B530` | 80 |
| replay-compression-replace-private | `0x0044B580` | 134 |
| replay-compression-predecessor | `0x0044B610` | 49 |
| replay-compression-tree-reset | `0x0044B300` | 52 |
| open-shared-file-for-write | `0x004633F0` | 180 |
| write-shared-file | `0x00463570` | 88 |
| close-shared-file-for-write | `0x00463620` | 49 |
| release-best-shot | `0x0042B7D0` | 90 |
| sum-aligned-words | `0x00464030` | 77 |
| pop-scene-asset-queue | `0x00449B00` | 106 |
| push-scene-asset-pointer | `0x00449A80` | 22 |
| push-scene-asset-word | `0x00449AD0` | 22 |
| release-text-surface | `0x0044BF90` | 105 |
| create-text-surface | `0x0044C020` | 396 |
| initialize-text-resources | `0x0044CEB0` | 346 |
| construct-animation-vm | `0x00403240` | 110 |
| reset-animation-vm | `0x00402F50` | 342 |
| allocate-animation-vm | `0x00461570` | 200 |
| construct-animation-vm-array-owner | `0x004033B0` | 186 |
| append-active-animation | `0x00460450` | 123 |
| append-secondary-animation | `0x00460550` | 123 |
| release-animation-id-collection | `0x004032B0` | 231 |
| remove-animation-vm | `0x00460650` | 325 |
| destroy-animation-manager | `0x0045DC90` | 229 |
| construct-animation-manager | `0x0045D1B0` | 2752 |
| register-tick-task | `0x00461730` | 147 |
| register-draw-task | `0x004617D0` | 147 |
| create-callback-task | `0x00461B90` | 82 |
| stop-runtime-thread | `0x004640F0` | 101 |
| start-runtime-worker | `0x0042A1A0` | 127 |
| start-runtime-thread | `0x00464160` | 56 |
| start-suspended-runtime-thread | `0x004641A0` | 56 |
| save-selection-counter | `0x00463D40` | 61 |
| restore-selection-counter | `0x00463D80` | 48 |
| move-selection-counter | `0x00463DB0` | 121 |
| construct-player-system | `0x00435B70` | 189 |
| mark-animation-document-vms | `0x00460E30` | 78 |
| append-log-buffer | `0x00463660` | 211 |
| destroy-animation-document-contents | `0x0045F630` | 243 |
| advance-main-menu-input | `0x0040E170` | 146 |
| refresh-scene-state | `0x0041E230` | 86 |
| initialize-stage-animations | `0x00406190` | 246 |
| tick-scene-message-base | `0x00450C50` | 93 |
| tick-scene-message-fade-in | `0x00451160` | 130 |
| next-random-32 | `0x00463880` | 153 |
| tick-scene-message-linear-shake | `0x00451460` | 265 |
| tick-scene-message-pulse | `0x00451350` | 175 |
| draw-scene-message-rectangle | `0x00450CB0` | 499 |
| flush-animation-draw-batch | `0x00458ED0` | 213 |
| draw-scene-message-gradient-rectangle | `0x00450EC0` | 517 |
| process-scene-asset-queue | `0x00445FF0` | 1587 |


### 2026-12-02 — Transparent-pixel large owner

- `FixAnimationTextureTransparentPixels` (`0x45E050`, 1,866 bytes) now has a complete linked VC9 candidate with the same extent, same 30-byte switch-index table, and matching switch-table base relocations.
- The first format case pointer is exact; the remaining four case destinations drift by `-8`, `-16`, `-20`, and `+2` bytes respectively. The target frame is `0x44`; the current best instruction-sequence candidate uses `0x4C`.
- Scalar/reference helper experiments reproduce the target frame but worsen whole-body instruction alignment, so they remain analysis-only and the existing helper/struct source stays active.
