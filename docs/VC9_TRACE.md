# VC9 LTCG tracing

Read-only diagnostic tooling added through Web checkpoint `b8085b7`. Use
`scripts/repo-python` for the hash-pinned decoder and the existing TH125 Wine
runner for serialized CPU-5 work. Trace sources/logs/JSONL remain. The optional
compiler-Ghidra project/cache is byte-verified in
`.analysis/archives/compiler-ghidra-c2.tar.gz`; its expanded directories were
removed. Restore from the repository root with
`tar -xzf .analysis/archives/compiler-ghidra-c2.tar.gz`. Ordinary compiler
tracing uses the retained linked objects and does not require this database.
This is a parked investigation; no compiler tracing is needed for doc edits.

## Current per-function tracing

The compiler's real per-function LTCG path is now observable, rather than
only the front-end/COM metadata path. The TH075 VC7.1 cursor dispatch and
update routines provided an instruction-pattern hypothesis, independently
located in TH125's pinned VC9 RTM optimizer. The addresses below are RVAs
from the observed C2 preferred image base 0x51030000, not VC7.1 addresses.
The debugger obtains the actual loaded base at runtime.

| C2 RVA | Observed role |
| --- | --- |
| 0x2262e0 | Current compiler function record; name pointer at record +4 |
| 0x1240d0 | Per-function code-generation phase entry |
| 0x0f7570 | Local register-allocation driver |
| 0x0f7b30 | Register request: stack arguments operand, node |
| 0x1c7600 / 0x1c7660 | Register cursor read / dispatch |
| 0x1c7675 | Cursor update (EAX cursor pointer, EBX selected register ID) |
| 0x223798 / 0x2215c8 | General-purpose cursor pointer / choice table |

The choice table starts with IDs 1, 2, 3, 7, 8, 4, 6, 0. The observed
register choices 1/2/3 are EAX/ECX/EDX respectively. At a request the IR
node opcode is at +4 and source/destination operand pointers at +0x28/+0x2c.
For the score parser, 13 requests and 10 updates occur. Request 2 allocates
EDX for the compressed-size load; request 3 allocates EAX for the following
header reload, leaving the cursor at ECX. Request 4 loads the 0x4353 record
magic into ECX (native target uses EDX); request 6 allocates EDX for the
record address calculation (native uses EAX). Request 7 loads 0x5453 into
ECX as in the target. This identifies the dependent choices instead of
assuming the final register difference originates in the record-copy
expression. The original compiler IR and full original link remain unknown.

Reproduce after a selected cold build:

```sh
scripts/repo-python scripts/trace-vc9-allocator.py --unit construct-score-data --symbol '?LoadScoreRecords@@YGHPAUScoreDataView@@@Z'
```

A second example traces an accepted query directly:

```sh
scripts/repo-python scripts/trace-vc9-allocator.py --unit count-scene-attempts
```

The opt-in diagnostic verifies the fresh producer receipt and the specific
C2 hash, serializes Wine work through the existing TH125 runner, filters by
exact decorated function name, and writes JSONL under `.analysis/`. It
relinks the real existing objects without PDB generation, under GDB, and
requires the selected ordinary PDB-bounded code range and address to agree.
The 367-byte parser passes raw-byte identity; for a manifest owner whose
linked data sections move, the diagnostic rebinds only exhaustive decoded
fields with the exact existing source symbols/addends to ordinary-link
addresses before comparing every byte. Nonmanifest support owners still
require raw-byte identity. The debugger link
is never an exactness producer. No compiler binary, game image, or register
state is modified. The canonical producer remains untouched.

Independent candidate builds with a local signature snapshot, separate
index variable, bank pointer, pointer subscript rearrangement, or commuted
addition all retain the same 17 parser residual bytes. SDK allocation
annotations, /Oi, /EHsc, and /Ob2 controls likewise leave the residual.
None is adopted. The operator currently prioritizes boundary review and
larger TH095-family owners. If this parser frontier is reopened, investigate
real decompression argument lifetimes/request order rather than local matrices.

The 197-byte scene-attempt summation is a second verified trace: omitting
PDB generation moves four real global references by one page, while all
ordinary instructions and field positions remain identical. The
diagnostic validates the four fields through their exact MAP symbols and
manifest addends, then reproduces all 197 ordinary bytes. Six allocation
requests and three cursor updates are recorded. Wrong-symbol, missing-field,
changed-instruction and changed-address controls reject the diagnostic.
No canonical comparator changes or acceptance credit are involved.


## Earlier metadata path and cautions

The linker enters C2 through `DllGetObjHandler` RVA `0x1962A0`. Enumeration at
`0x197B70`, wrapper release at `0x197B00` and function-object metadata methods
such as `0x19CBE0/0x19CE20` exposed named records, but are not themselves the
register allocator. Breaking only on `_InvokeCompilerPass@12` / `W@16` missed
this LTCG path. Earlier logs are in `.analysis/c2-vc9-trace/`; parser-specific
work is in `.analysis/score-parser-c2/`; the maintained tool creates
`.analysis/vc9-allocator-*` directories with logs, JSONL, MAP and diagnostic EXE.
All loaded module addresses are ASLR-dependent; use the pinned binary's RVAs.

No-PDB debugger links avoid observed PDB/RPC hangs. Validation compares the
selected full ordinary owner, not a shortened target prefix. Rebinding moved
addresses requires the canonical manifest and exact MAP symbols/addends;
unknown support/local/EH movements and non-address instruction changes reject
the trace. Existing positive/negative controls remain diagnostic evidence;
canonical acceptance still uses the original comparator and cold producer.
