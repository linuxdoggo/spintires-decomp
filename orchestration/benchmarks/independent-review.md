# Independent High review trial

The [automation trial](automation.md) yielded 15 screened functions across
seven translation units. They covered 474 bytes. We replayed those saved
proposals on 02e38a2 with the new review code and asked Albedo for one
DeepSeek Flash High review per rebuilt unit. The prompts included candidate
source, assembly and verification results. No generator transcript, prior
verdict or tool access was supplied. We checked that the stored prompts
could be reproduced and parsed all seven replies against their target sets.

## First pass

| Outcome | Units | Functions | Bytes |
| --- | ---: | ---: | ---: |
| Accepted after both checks | 4 | 6 | 224 |
| Model rejected | 2 | 6 | 153 |
| Model accepted, Python held | 1 | 3 | 97 |

DeepSeek raised a shift-count concern at `0x0077f4b0`. The implementation
uses a variable bit index. The permitted caller range still needs evidence.
The model also flagged an unused external table in the unit containing
`0x007e2ae0`. Removing a missed definition had left a declaration behind.
Both units were withheld in full. A unit-level rejection does not establish
that each of its functions is wrong.

The candidate containing `0x00967420` used a new ChainNode layout.
The existing definition in decomp/include/exe/exe_p.h has different fields.
The model accepted it from the supplied local evidence. A subsequent
repository scan held the entire unit for human review. The name scan is
lexical, so investigate scope and ownership before resolving the collision.

The seven reviewers consumed 108,648 input and 28,688 output tokens,
including title requests. That is 137,336 additional tokens, about 54%
of the 256,455 reconstruction tokens. Provider accounting recorded
0.01893188 counted USD for the reviews. No direct billing or subscription
quota measurement was taken. The original task dashboard tracks the
matching sessions. Review usage is local to the review directory.

## Interpretation

High is another session of the same model family and can repeat a shared
blind spot. Confidence is self-reported. Neither acceptance nor reviewer
agreement proves correctness. No precision estimate is possible from this
small sample without ground truth. Keep independent byte verification,
source checks and a human decision before merging.

## Automatic branch test

On df4f239 we reran just the four eligible units through the complete
automatic integration path. Four fresh High sessions accepted the same
six functions. This repeatability check cost another 73,957 tokens and
0.00784415 counted USD. It is not a routine second pass. No other model
was configured for escalation. The blind second-opinion path was exercised
with a test double.

The accepted subset passed the full combined gate across 28,645 annotated
functions. The new local integration branch contained four separate
commits. All eight added files matched the verified build inputs byte for
byte. Its candidate patch was identical to the first pass after applying
the name-conflict filter. No change was merged or pushed.
