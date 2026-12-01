# TH125 reconstruction

Reconstruct the private Japanese `resources/th125.exe` pinned in
`config/target.toml`. Never modify or commit original game files, decompiler
output, analyzer databases, toolchains, Wine prefixes or scratch builds.
The operator explicitly requested no REA. Use local scripts and Ghidra;
use IDA only when connected to this exact target. No Factory receipts are
required. Keep shared tool payloads immutable and all mutable state TH125-local.

Read `docs/RE_HANDOFF.md`, inspect Git status and preserve existing work.
Use the short loop: inspect target, write natural C/C++, compile early, compare
the complete owner including every relocation, retain useful findings and
commit a coherent checkpoint. Stay on a meaningful owner through its complete
comparison; do not inflate counts with stubs or trivial generated functions.

TH12's VC9 infrastructure is the closest current toolchain reference.
TH095 is a photo-gameplay reference; TH10 supplies the workflow and comparator.
Other games suggest hypotheses, never TH125 layouts, bytes or exactness.
Do not transplant VC7.1 profiles into this VC9 target. `/GL` inputs exist;
normal COFF matches do not establish the original TU partition or whole link.

Only a cold, complete, target-pinned zero-difference comparison with every
relocation resolved may enter `config/matches.csv`. Never mask relocations for
acceptance, shrink an owner to hide mismatches, copy machine bytes into source,
force registers with fictional ABIs, insert inert padding or patch code.
Structural scans and decompiler prototypes are provisional. Review missing
functions, gaps, jump tables, shared tails and EH actions before claiming them.
Whole-product closure, runtime fidelity and portability remain separate facts.

Run `python3 scripts/verify-target.py` before target analysis.
Run `python3 scripts/verify-toolchain.py` on bootstrap or changed tool inputs.
For source changes, use explicit affected `--unit` selectors with
`scripts/replay-exact-units.py`; `--all` is suitable only for this initial small
baseline or a demonstrated broad impact. Compiler jobs are serialized with
TH125's own lock, Wine prefix, one CPU and bounded execution. Do not touch
other games' prefixes, projects, worktrees or Wine servers.

Keep tracked code, manifests and useful English documentation small. No new
frameworks or repetitive audit/report gates. Documentation changes need only
diff review. Update generated `docs/PROGRESS.md` when match ledgers change.
Keep `.analysis/` scratch, `build/` artifacts and `ghidra-project/` private.
Create local English commits with the operator's `gpt-6.1-sol: ...` prefix;
never push without an explicit request.
