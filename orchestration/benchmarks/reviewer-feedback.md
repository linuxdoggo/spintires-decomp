# Reworking nine held functions

On 2026-12-30 we replayed the three held batches from the
[independent review trial](independent-review.md). All nine original
functions were byte-exact. DeepSeek V4.1 Flash ran through Albedo on High,
with fresh sessions for reviews and repairs. Each changed unit had to pass
the isolated MSVC9 build, raw bytes, symbol sizes, relocation checks and
another independent review.

| Initial concern | Recovered | Outcome |
| --- | ---: | --- |
| Unchecked variable shift | 3 of 4, 83 bytes | Both rewrites scored 83.33% on the shift. Excluding 0x0077f4b0 preserved the other three functions. |
| Unused global | 2 of 2, 51 bytes | One feedback turn removed the unsupported extern declaration. |
| Conflicting ChainNode layout | 2 of 3, 63 bytes | Isolated the two ValueStorage methods. Keep 0x00967420 for layout research. |

The third reviewer said accept while also reporting a concrete issue with
the unused constructor at 0x00967420. Python held the entire unit. We added
support for splitting out unaffected functions in this case and ran that
split separately on the saved verdict. We then rebuilt the three accepted
units together, checked that each source was identical to its reviewed copy
and passed the full byte gate for **7 functions and 197 bytes**.

Albedo metered 76,208 tokens for three initial reviews, 55,850 for three
repair turns and 57,490 for three blind reviews of new candidates. Total
189,548 tokens including session overhead, excluding original reconstruction.
The two unsuccessful shift rewrites consumed 40,239 tokens. Five of seven
recoveries came from splitting alone. This small selected trial supports
keeping retries bounded. It does not measure success relative to starting
over without feedback.
