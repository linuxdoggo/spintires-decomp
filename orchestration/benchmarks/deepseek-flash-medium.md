# DeepSeek V4.1 Flash on five medium-sized EXE functions

The benchmark uses SpinTires.exe at commit 275ae7a of the decompilation
repository. Each run starts a new Albedo ACP session with OpenCode Go
DeepSeek V4.1 Flash. Albedo confirmed the requested Low or High setting.
Each pair used separate detached worktrees with the same prompt and
retail disassembly. There were two runs per setting on the same functions.
The sample size is five distinct targets.

## Selection and scoring

The candidates were non-heuristic entries in the Ghidra export with no
annotation or prior source attempt found by address. The sample covers
49-byte bounded byte search, 53-byte linked-list reset, 72-byte packed
index update, 47-byte strided float update and 90-byte four-component
multiply-add. All are leaf functions. No interprocedural recovery was needed.

The pre-registered exe/trial unit used MSVC 9.0 SP1 and the normal project
flags with no_sse2 enabled for x87. The prompt allowed three source
iterations per batch plus annotation corrections. The ACP client attempted to cancel
each prompt after five minutes. The model received no reference source or earlier
trial answers. Candidate names, field roles and signedness remain inferred.

A fresh unit build generated objdiff scores. Each annotated symbol's COFF
section was also compared directly with its fixed-length retail byte range.
Only exact matches count toward the 311-byte total. Partial percentages
are objdiff similarity scores and contribute zero exact bytes.

## Verified outcomes

| Address | Bytes | Low 1 | High 1 | Low 2 | High 2 |
|---|---:|---:|---:|---:|---:|
| 0x005b8520 | 49 | Exact | Exact | Exact | Exact |
| 0x005bc970 | 53 | Exact | Exact | Exact | Exact |
| 0x006be5e0 | 72 | 54.8% | Exact | 54.8% | Exact |
| 0x0076f560 | 47 | Exact | Exact | Exact | Exact |
| 0x0079aec0 | 90 | 88.9% | 88.9% | 88.9% | 88.9% |
| Exact bytes | 311 | 149 | 221 | 149 | 221 |

## Recorded usage by run

| Run | Request span (s) | Requests | Input | Cached input | Output | Reasoning | Counted USD |
|---|---:|---:|---:|---:|---:|---:|---:|
| Low 1 | 179.7 | 22 | 976,858 | 929,536 | 32,300 | 24,487 | 0.01756 |
| High 1 | 305.1 | 17 | 712,028 | 556,288 | 36,171 | 31,500 | 0.02804 |
| Low 2 | 299.0 | 22 | 983,209 | 940,800 | 30,833 | 23,755 | 0.01661 |
| High 2 | 628.9 | 59 | 5,733,827 | 5,545,088 | 81,663 | 68,167 | 0.05637 |

The table excludes automatic titles. Cached input is included in input and reasoning in output. The counted USD field is Albedo’s estimate. Actual subscription quota usage is unknown.

Request span runs from the first matching request start through the last
matching request finish. All four initial matching requests had zero cached
input. With automatic titles included, the four sessions recorded 8,590,017
tokens, $0.11895 counted and $0.19825 listed.

## What was available after five minutes

| Run | Last reported exact bytes by 300 s | First report of final score (s) | Tokens in requests started before 300 s |
|---|---:|---:|---:|
| Low 1 | 149 | 136.1 | 1,009,158 |
| High 1 | 221 | 211.9 | 681,477 |
| Low 2 | 149 | 262.8 | 1,014,042 |
| High 2 | 100 | 314.1 | 945,438 |

Times use Albedo tool events relative to the first matching request.
The cutoff column uses completed unit reports. It does not infer a score
for in-flight work. The token column includes the full usage of requests
started before the cutoff, including any that finished later.

The ACP client sent cancellation and closed at 300 seconds on both High
runs. Its shutdown did not enforce a server-side budget. High 1 started one
further request and High 2 started 37 more, accounting for 4,870,052 tokens
in High 2 alone. Both sessions were confirmed idle afterward. The second
pair overlapped the tail of High 1. Diff calls without the unit selector
also triggered unnecessary builds. These timings include tool mistakes,
provider latency and local contention.

## Interpretation

High produced 48% more exact bytes per completed batch. Its advantage came
entirely from the packed index update. Both High implementations extracted
the upper bits first. Both Low implementations computed the lower component
first and ended up with different register allocation. The four-component
multiply-add missed in all four runs. Its first two independent loads
appeared in reverse order. No later retry improved the final exact totals.

Start with Low for these small batches and escalate individual misses.
That routing policy still needs its own test. For a strict time budget,
verify that the session stops and check for additional provider requests.
Use the unit selector on every diff command to avoid a whole-project build.

The first candidate from each effort passed the full byte gate independently,
with no regressions across 28,644 annotated functions. Both repeat candidates
received unit and raw-byte checks. The trial sources remain in separate
worktrees. No game code or baseline changes were integrated.
