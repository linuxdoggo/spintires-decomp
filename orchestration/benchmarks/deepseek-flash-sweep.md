# Twenty new EXE functions with offline repair and triage

The starting checkout was 87a6136 plus the orchestration changes accompanying
this report. Four sequential Albedo ACP sessions used OpenCode Go DeepSeek
V4.1 Flash Low with a 180-second timeout each. Each made one matching request,
used no model tools and reached verified idle. No inference retries were made.

The targets came from unclaimed, non-heuristic SpinTires.exe leaf candidates.
Groups A and B have shorter functions. C and D include larger functions and
related code. These are selected examples, not a random sample. The four
address lists below use hexadecimal.

| Group | Addresses | Raw matches before → after | Raw bytes before → after | Available |
| --- | --- | ---: | ---: | ---: |
| A | 5a06c0 5a14a0 5a31c0 5aa0d0 5aa8f0 | 4 → 4 | 120 → 120 | 153 |
| B | 5aae30 5ab4d0 5ab660 5abad0 5ac040 | 2 → 3 | 54 → 81 | 126 |
| C | 77f6c0 784990 789180 7896f0 798830 | 0 → 1 | 0 → 70 | 288 |
| D | 79c610 79c660 79d250 79d290 79fed0 | 3 → 3 | 146 → 146 | 277 |
| Total | 20 distinct targets | 9 → 11 | 320 → 417 | 844 |

## What changed during the experiment

We reviewed each reply before compilation. The final pipeline replayed all
four unedited replies offline with MSVC9 and no SSE2. The starting scores
include automatic source repair. All 20 annotations used placeholders.
The fourth reply omitted the macro include and placed the structures after
the definitions. The repair step learned to handle that layout and simple
constructors during this trial. The [previous trial](deepseek-flash-fresh.md)
also replayed successfully with automatic declarations and symbol mapping.

Two new local rules recovered 97 bytes. At 0x005ac040, loading the list
pointer before the starting total fixed register allocation. At 0x007896f0,
swapping two loads did nothing. Reordering two independent unsigned local
subtractions matched the 70-byte function. We developed these rules after
seeing the misses. Freeze the rules before measuring transfer to new targets.

Objdiff alone reported 12 matches and 450 bytes after permutations. At
0x005a31c0 the compiled operand has a DIR32 relocation against an inferred
global. The retail operand contains 0x00cc0bf4. The raw comparison excludes
this 33-byte function pending referent verification. Treat all sources as
experiments. Types and ownership still need review, and one nonmatching
constructor hardcoded apparent table addresses. No game code was integrated.

The combined four-unit trial passed the full byte gate in a detached
worktree with no regressions across 28,659 annotated functions. The gate
reported the objdiff total, including the unresolved global above.

## Cost and reproducibility

| Group | Prompt seconds | Input | Cached input | Output | Reasoning | Counted USD |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| A | 95.44 | 14,796 | 12,928 | 18,419 | 17,343 | 0.006822 |
| B | 74.88 | 14,464 | 0 | 13,221 | 12,131 | 0.006061 |
| C | 104.14 | 15,615 | 12,800 | 23,498 | 21,140 | 0.008736 |
| D | 57.86 | 15,430 | 0 | 11,068 | 9,718 | 0.005373 |

Matching used 126,511 tokens and 332.32 prompt seconds. With automatic
titles Albedo recorded 130,238 tokens and about $0.02743 counted cost.
This is an estimate. Actual subscription quota usage is unknown. Timing
excludes setup, review, local builds and idle checks.

Follow the [operator guide](../README.md#fresh-reconstruction-and-local-permutations)
with each address list and `--no-sse2`. Use `--effort low --timeout 180`
for a paid proposal. Review the saved reply before using
`--source reply.txt --repair --permute` offline. Compare scores.json with
best/scores.json when present. New proposals may differ.
