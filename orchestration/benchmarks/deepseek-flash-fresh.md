# First live Albedo reconstruction with host-side scoring

On revision 576758c we chose five non-heuristic SpinTires.exe leaves with
no ownership or previous attempt found in the checked source and project
notes. These are new targets, so comparisons with the [medium benchmark](deepseek-flash-medium.md)
cannot isolate the effect of changing workflows. This is a single run.

## Procedure

```bash
targets=(SpinTires.exe 5aa1a0 5aa890 5baf80 6da9b0 6de960 --no-sse2)
python3 orchestration/fresh.py "${targets[@]}" --effort low --timeout 180
```

Albedo used OpenCode Go DeepSeek V4.1 Flash. The first reply **did not
compile**. It defined five methods outside their structs without declaring
them inside (MSVC9 C2039). It also repeated Ghidra FUN_ labels where the
project expects mangled symbols. For this trial we inserted declarations
from the returned signatures, compiled the unit, and used llvm-nm to replace
the labels with unique compiler symbols by class and method. No function
body changed. These repairs required operator intervention.

```bash
python3 orchestration/fresh.py "${targets[@]}" --source trial.cpp --permute
```

The corrected unit matched 116/278 bytes. No miss qualified for the
[unsigned declaration swap](local-swaps.md). The heap cached a pointer
before the loop, the strided copy skipped temporaries and the height
sample omitted a final x87 store and reload. We sent only the three
misses with compiler diffs to one more Low session. The detached
worktree contained the repaired source and the same exe/trial manifest.

```bash
python3 orchestration/escalate.py --cwd "$worktree" --resume --batch low --timeout 150 exe/trial
```

## Results

| EXE address | Inferred behavior | Bytes | After declaration and symbol repair | After retry |
| --- | --- | ---: | ---: | ---: |
| 0x005aa1a0 | Heap sift up | 51 | 64.3% | 82.0% |
| 0x005aa890 | Take remaining range | 47 | exact | exact |
| 0x005baf80 | Gather four strided floats | 58 | 45.0% | 55.5% |
| 0x006da9b0 | Copy two four-word vectors | 69 | exact | exact |
| 0x006de960 | Scale a 16-bit sample | 53 | 83.3% | 83.3% |

Python compiled nine alternatives. Two improved partial scores. Both
stages yielded the same 116 exact bytes (41.7%). A direct comparison of
each COFF symbol's section bytes with the retail executable confirmed
the two matches at both stages. The final candidate passed the full byte
gate with no regressions across 28,644 baseline annotations.
Field meanings, types and method names
remain hypotheses. Nothing was integrated.

| Low stage | Prompt seconds | Input | Cached | Output | Reasoning | Tokens | Counted USD |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Reconstruction | 48.02 | 15,668 | 12,800 | 10,251 | 8,971 | 25,919 | 0.003972 |
| Batch retry | 86.42 | 14,591 | 12,800 | 17,794 | 16,833 | 32,385 | 0.006590 |

Each session made one matching request with zero model tool calls and
reached verified idle. The two matching turns used 58,304 tokens. Including
two automatic titles gives 61,069 tokens and $0.011112 estimated by Albedo.
Quota consumption was not measured. Prompt time excludes repairs, local
builds, review and stop checks.

The first priority for unattended trials is a reliable source contract.
Require declarations for out-of-class definitions and derive annotation
symbols from compiler output when mapping is unambiguous. Stop for review
on overloads, missing definitions or uncertain ownership. The retry cost
more than the first pass with no new exact bytes, so test a specific new
hypothesis before spending another turn on these misses.
