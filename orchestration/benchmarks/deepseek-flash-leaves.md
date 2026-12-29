# DeepSeek V4.1 Flash on five unclaimed EXE functions

Starting point was d5ba980 on the experimental orchestration branch.
Albedo ACP used OpenCode Go with Low and High selected through the effort setting.
Each pair ran concurrently in separate detached worktrees with separate sessions.
The prompt, retail disassembly, default MSVC9 flags, pre-created exe/trial
manifest and three-iteration source budget were identical. The model wrote
the C++ and annotations and ran the unit build. The timer covered the ACP
prompt through end of turn, excluding setup and independent verification.

The sample intentionally favors short integer leaf functions. No function
had a source annotation or a recorded attempt found by address in this
checkout. All five are non-heuristic entries in the Ghidra export.
The selection excludes known compiler walls and cannot predict whole-game throughput.

| SpinTires.exe VA | Observed behavior | Bytes |
|---|---|---:|
| 0x0044eaf0 | Clear two fields | 9 |
| 0x005abb00 | Return an indexed element | 13 |
| 0x0073d530 | Advance an index or return -1 | 16 |
| 0x007fd7f0 | Store a value and forward it if a peer exists | 20 |
| 0x005bc810 | Sum a linked list | 26 |

## Results

All four unit rebuilds matched 5/5 functions and 84/84 bytes. For each
build, a separate check located the annotated external symbols in MSVC's
COFF object and compared the full section bytes with the retail PE at
the five addresses. All 20 comparisons passed. Only 84 bytes are unique.

| Pair | Effort | Seconds | Requests | Input | Cached input | Output | Reasoning | Counted USD |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | Low | 32.61 | 10 | 195,125 | 184,320 | 4,585 | 2,114 | 0.002955 |
| 1 | High | 42.58 | 8 | 161,868 | 137,984 | 6,931 | 4,815 | 0.004893 |
| 2 | Low | 49.02 | 15 | 355,443 | 327,424 | 6,581 | 3,908 | 0.005480 |
| 2 | High | 46.58 | 7 | 177,019 | 139,520 | 8,260 | 6,392 | 0.006600 |

The table includes matching turns only. Cached tokens are included in input
and reasoning in output. Including automatic titles, Albedo recorded 918,890
tokens, $0.02027 counted and $0.03378 listed. These are Albedo estimates.
No subscription quota data was available from these counters.

Low averaged 40.8 seconds and High averaged 44.6 seconds. Low had 46% fewer
reasoning tokens and 27% lower counted cost across the two runs, despite
using 59% more total tokens. It made 25 requests versus 15 and benefited
from cached context. The first request had 11,520 cached tokens for Low
and 256 for High in pair 1. Both started with zero cached tokens in pair 2.
In that second pair, High was 2.4 seconds faster and Low cost 17% less.

For similar small leaves, start with Low and check the compiler result.
Test harder functions separately before adopting a general routing rule.
The runs disagree on some type choices, including signedness and whether
a byte is a flag. Each candidate needs caller and layout evidence before
integration. No trial source was merged or used to update the baseline.

The first Low candidate also passed the full byte gate. The EXE went
from 26,713 to 26,718 exact functions and from 686,851 to 686,935 matched
bytes in that worktree. There were no regressions across 28,644 annotated
functions. The other three builds received unit and raw byte checks only.
