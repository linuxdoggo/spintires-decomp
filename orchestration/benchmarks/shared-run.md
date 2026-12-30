# First shared coordinator trial

On 2026-12-30 one workstation used the HTTPS coordinator to enqueue and
claim three four-function SpinTires.exe batches. The selector used packing,
a 48-byte maximum and no SSE2. The worker ran DeepSeek V4.1 Flash on Low,
then independent High reviews with repairs and local commits enabled.
The workstation used public DNS for the coordinator during a cached local
DNS failure. TLS validation remained enabled.

Out of 452 target bytes, three functions matched 124 bytes exactly.
The other nine missed. Only one function passed every check.

| Address | Bytes | Disposition |
| --- | ---: | --- |
| 0x0096bae0 | 42 | Reviewer accepted. Python held a ListNode collision with two project headers. |
| 0x006c0830 | 43 | Reviewer rejected unchecked shifts and an unsupported array extent. Requires research. |
| 0x00973a30 | 39 | Accepted, rebuilt with the full project and committed to an isolated local branch. |

The initial run automatically integrated the 39-byte function. Batch two
needed manual recovery. A local float rewrite stopped at a nested return
and dropped the rest of the function, invalidating a successful baseline.
We anchored the rewrite at the end of the function and rescored the saved
reply offline. A fourth queue attempt recorded that result without another
model reconstruction. The recovered match was separately reviewed and
excluded. No repair prompts were eligible.

Albedo metered 73,468 reconstruction tokens and 49,914 review tokens,
123,382 in total. The original dashboard tracked scoring only. After the schema upgrade
we backfilled the three outcomes and nine misses using attempts 1, 3 and 4.
The dashboard includes review tokens and still flags the offline replay as
missing usage. That replay ran no inference.
