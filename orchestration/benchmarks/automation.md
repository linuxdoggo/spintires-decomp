# Automatic selection and patch preparation trial

The trial used base a16b634 plus the automation changes in the working tree.
Ten Albedo sessions used OpenCode Go DeepSeek Flash Low for SpinTires.exe
with no_sse2. Each session made one turn and one title request. All ten
reached review without automatic paid retries. There were 40 distinct
functions and 1,581 target bytes across three disposable local databases.

| Input | Functions | Batches | Raw exact functions | Raw exact bytes | Tokens with titles |
| --- | ---: | ---: | ---: | ---: | ---: |
| Filtered ABI leaf list | 30 | 6 | 14 | 436 / 959 | 163,621 |
| Automatic ranking, 16–100 bytes | 5 | 3 | 0 | 0 / 422 | 67,789 |
| Automatic ranking, 16–48 bytes, packed | 5 | 1 | 1 | 44 / 200 | 25,045 |

All figures in this table reflect the original attempts. Albedo recorded
155,342 input tokens including 12,800 cached, and 101,113 output tokens
including 91,088 reasoning. Total usage was 256,455 tokens with no
unmetered requests. The provider reported 0.0492525 counted USD. Direct
subscription quota and actual billing changes were not measured.

The first sample used a local list of standard-ABI candidates filtered
against earlier notes and saved attempts. The other ten came directly
from the export and retail instruction checks. Ranking favored substantial
functions with loops and branches. The top five were 62–99 bytes and had
several control-flow differences. For the last five a preview needed four
batches at the normal proximity threshold. Packing kept the exact same
target set in one batch. Only the packed version ran. The samples differ
in size, structure and difficulty. These observations cannot establish
a causal effect of packing on accuracy or a savings percentage.

## Review and offline replay

The original 15 raw matches covered 480 bytes. Replaying all saved replies
after adding the signed-local guard rule produced one additional 19-byte
match at `0x008cb5e0`. Inverting an early return preserved both paths and
changed the compiler's conditional branch direction. This is a post-hoc
improvement on a known miss. It needs independent measurement on new tasks.

Screening excluded the 25-byte `0x00788b50` candidate. The stride alone
did not justify its eight inferred words and it lacked field assertions.
The other four functions from that batch rebuilt successfully without
that layout. This left 15 candidates covering 474 bytes in seven proposed
units. The review yield was about 58 candidates per million tokens.
No candidate has been accepted into game source. Check inferred types,
field meanings, unused parameters, structure names and whether declarations
belong in existing units before integrating anything.

## Targets in submission order

The [operator guide](../AUTOMATION.md) explains how to replay saved
proposals. Each line below was one turn. These addresses are recorded
so later schedulers can avoid repeating this experiment.

### Filtered input

- `0x005aa910` `0x0073d440` `0x00762d50` `0x007697d0` `0x007697f0`
- `0x0077f4b0` `0x007828d0` `0x00783090` `0x00788b50` `0x007911a0`
- `0x0079ff20` `0x007e2ae0` `0x007fcd00` `0x007ff280` `0x0089a4c0`
- `0x0089a690` `0x008cb5e0` `0x008cb740` `0x008d4c80` `0x008d4e30`
- `0x008fade0` `0x008fae00` `0x008fd700` `0x008fd720` `0x008fd750`
- `0x00939830` `0x009398a0` `0x009673f0` `0x00967420` `0x00967960`

### Ranked

- `0x0076f720`
- `0x008fefe0` `0x008ff060` `0x00900b80`
- `0x005bf580`

### Packed

- `0x0044e920` `0x005a8ea0` `0x005ac110` `0x00751d20` `0x00789750`
