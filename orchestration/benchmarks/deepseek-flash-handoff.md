# Does a second session recover missed bytes?

Two fresh Albedo DeepSeek V4.1 Flash High sessions resumed the two saved
Low candidates from the [medium benchmark](deepseek-flash-medium.md).
Each started with three exact functions (149 of 311 bytes). The compiler
identified two misses, the 72-byte packed index update and the 90-byte
floating-point accumulator. Each handoff was about 2.2 KB and contained
the two names, addresses, diff excerpts and task rules. High could read
the full source file in its own worktree. No earlier High answers were supplied.

| High stage | Requests with counts | Input | Cached input | Output | Metered tokens | Counted USD | Exact bytes gained |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 | 21 | 694,651 | 655,616 | 25,537 | 720,188 | 0.01389 | 0 |
| 2 | 9 | 227,427 | 188,672 | 15,927 | 243,354 | 0.00956 | 0 |

Both High turns hit the 150-second limit. Each had one more interrupted
request without usage data. Figures exclude title generation and are lower
bounds. Albedo's counted USD is an estimate. Subscription quota was not
measured. The two High stages added at least 963,542 tokens, including
77,790 uncached input tokens, to the original 2,023,200 Low tokens.

After stopping each worker, a fresh unit build and raw COFF comparison
confirmed 149 exact bytes. Both misses stayed at 54.8% and 88.9%. The
interrupted edits were saved separately and the Low sources restored
and rebuilt. Only the trial unit was compiled. No code was integrated.

The earlier standalone High runs reached 221 bytes after approximately
212 and 314 seconds. Their time budgets and starting context differed.
These trials show no gain from a 150-second blanket retry. They do not
establish that a longer retry or a targeted attempt would fail. Prefer
direct High for known complex cases or a fresh hypothesis for a single
miss. Stop repeating the same instruction-order problem across providers.

## Cancellation checks

The runner called the daemon stop command and sent ACP cancellation
before closing the adapter. Two short tests (2 and 7 seconds) and both
actual handoffs reached verified idle status. No later matching request
started beyond the deadline in any of the four session records. This is
a local check of the wrapper, not a change to the installed Albedo daemon.
