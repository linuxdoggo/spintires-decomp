# Reducing DeepSeek Flash handoff overhead

We reused the two Low reconstructions from the [interactive handoff
trial](deepseek-flash-handoff.md). A and B implement the same five
functions differently. Each started with three exact functions (149 of
311 bytes). The only misses were the packed index and accumulator.

## Where the tokens went

Interactive High made 32 matching requests. The two final cancelled
requests lack usage data. Of 922,078 recorded input tokens, 844,288
(91.6%) were cache hits. Reasoning accounted for 32,359 of 41,464
output tokens. The tool loop repeatedly sent the growing conversation.

| Start | First → peak metered input | Tool calls | Failed | Result bytes | Largest result |
|---|---:|---:|---:|---:|---:|
| A | 14,929 → 68,182 | 21 | 3 | 83,460 | 19,948 |
| B | 14,924 → 37,852 | 9 | 0 | 22,165 | 6,658 |

A reread source and build scripts and returned scratch builds and
disassembly to the model. Requests 16–21 alone used 314,322 input tokens.
Tool result sizes measure logged payloads. They cannot establish the exact
number of tokens attributable to each tool.

## One proposal request per starting point

Fresh Albedo sessions used OpenCode Go DeepSeek v4.1 Flash with a 150 s
prompt timeout. We passed both misses together, collected JSON alternatives
and scored them locally with MSVC9. Each batch session finished with zero
tool calls. The table excludes initial reconstruction and automatic title
generation. Seconds cover the prompt only.

| Mode | Start | Seconds | Input | Cached | Output | Reasoning | Counted USD | Exact bytes |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Interactive High | A | 150 | 694,651 | 655,616 | 25,537 | 17,932 | 0.013887 | 149 |
| Interactive High | B | 150 | 227,427 | 188,672 | 15,927 | 14,427 | 0.009561 | 149 |
| Batch High | A | 101.74 | 14,094 | 0 | 15,161 | 14,505 | 0.006726 | 221 |
| Batch High | B | 137.04 | 14,126 | 7,424 | 26,896 | 26,402 | 0.010299 | 149 |
| Batch Low | A | 66.84 | 14,099 | 11,520 | 13,771 | 13,152 | 0.005210 | 221 |
| Batch Low | B | 101.46 | 14,126 | 0 | 19,116 | 18,395 | 0.008153 | 149 |

Across the pair, recorded input plus output fell from at least 963,542 to
70,277 on batch High and 61,112 on batch Low. Albedo's estimated cost fell
from at least $0.02345 to $0.01703 and $0.01336 respectively. The original
cache hit rate explains much of the difference between token and cost savings.
Subscription quota was not measured. Low followed High and cache reuse varied.
Two starts on one unit give limited evidence about other functions.

Both efforts produced identical improved source on A by reversing two local
declarations. Raw object bytes at 0x6be5e0 matched all 72 retail bytes.
The full gate passed on that candidate across 28,644 baseline annotations.
B gained nothing. The accumulator stayed at 88.9% throughout. Byte equality
does not confirm inferred types. No candidate was integrated.

Try batch Low first on small misses. Reasoning still consumed 31,547 of
32,887 output tokens. Reserve further attempts for a specific new hypothesis.
