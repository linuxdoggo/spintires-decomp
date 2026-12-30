# Semantic pilot · four floats from a ray bundle

On 2026-12-30 we investigated the 39-byte accessor from the [shared
trial](shared-run.md). The goal was to identify its role without requiring
a matched implementation of the surrounding methods.

## Reproduce

From the repository root, the first two commands use local evidence. The
last sends the five selected functions to two Albedo sessions and uses quota.

```sh
python3 orchestration/semantic.py SpinTires.exe 973a30 --related
python3 tools/decomp_inspect.py --module SpinTires.exe --func 0x00973d70
python3 orchestration/semantic.py SpinTires.exe 973a30 973a10 973d70 974430 525e90 --research
```

The first query selected the getter, two table siblings and the function
containing the table address. We added the copy helper manually from the
sibling's callees. The automatic expansion was tested separately after the
two model trials. REA confirmed the retail image hash but its xref provider
was unavailable. We used the Ghidra export and local PE bytes for the links.

## Evidence checked against the pinned EXE

- No exported direct call targets RVA `0x00573a30`. Virtual dispatch is
  sufficient to explain why an accessor might lack direct references.
- The MSVC type descriptor at VA `0x00caa04c` contains the decorated name
  `.?AVhkKdTreeCollidableRayBundleCaster@@`. The table at `0x00c1f684`
  points through its preceding locator to this descriptor. Slot 2 at
  `0x00c1f68c` contains little-endian bytes `30 3a 97 00`.
- At `0x00973a14` the code installs the table. The embedded pointer starts
  at `0x00973a16`. This distinction matters when citing instructions.
  The initializer clears the member at offset 16. The getter dereferences
  that member, so we still need to find where it receives a usable pointer.
- In slot 1, `0x00973d82` saves the incoming object pointer in EDI.
  The loop at `0x009741e8` tests whether a candidate float is below 1.0.
  At `0x009741f8–0x00974210` it compares that candidate with the stored
  value at `[this+0x10] + destinationOffset + 0x10`. For ordered values
  it keeps the smaller candidate. The call at `0x0097421a` copies the
  accepted field via `0x00525eac–0x00525eaf`.
- At `0x009742c4–0x009742d4` destination offsets advance by 96 bytes
  up to 384 exclusive. The separate candidate pointer advances by 80.
  This accounts for all four addresses in the getter. A per-ray closest
  hit fraction is a useful hypothesis. Neither the original method name
  nor the field's physical units have been established.

## What the two passes contributed

Both used DeepSeek V4.1 Flash High as researcher and reviewer in separate
sessions. The reviewer saw the draft. Counts include auxiliary requests.

| Evidence and instructions | Research | Review | Observation |
| --- | ---: | ---: | --- |
| Table metadata and assembly | 23,942 | 24,860 | Described the getter, missed the related update loop and treated the RTTI name as a guess. |
| Added raw slot bytes, provenance, pending annotation and explicit tracing question | 25,914 | 26,339 | Identified the loop, stride and copy. Reviewer distinguished the two comparisons. |

The second reviewer proposed a minimum allocation of `0x254` bytes. It
added the last record offset twice. The getter's final read ends at
`0x120 + 0x10 + 4 = 0x134` exclusive. A separate four-byte store at
record offset `0x50` can reach `0x174` exclusive on the last iteration.
Neither establishes the allocation size. Check address arithmetic directly
before promoting a model claim.

These two samples changed several inputs at once. They support testing
evidence labels and targeted questions on more functions. They do not
measure a general improvement rate. No source was renamed and no discovery
was promoted automatically.

## Parallel shared pilot

After deploying schema v5 (`knowledge.py`) to the shared coordinator, we
backfilled job 1 (`SpinTires.exe 0x00973a30`, 52,253 metered tokens) and ran a
companion research worker concurrently with a shared matching batch
(`runner.py --research-profile`, task 4 attempt 5).

- **Research job 2 (`SpinTires.exe 0x0096bae0`, previously held for a `ListNode`
  name collision):** Completed in two High turns totaling **41,298 metered
  tokens** while matching ran in parallel. The index linked `0x0096bae0` to
  slot 2 (`0x00c1f570`) of the `hkpMoppDefaultSplitter` virtual table
  (`0x00c1f568`), and the reviewed hypothesis described it as prepending to one
  of two counted intrusive chains selected by `byte [arg+0x4]`.
- **Concurrent matching batch (task 4 attempt 5):** Attempted three functions
  (`0x0054d140`, `0x0054d160`, `0x00780d10`), recorded misses and review
  outcomes without interfering with the research claim.
- **Follow-up improvement:** Job 2's stored facts initially captured only RTTI
  and callee entries because `research.facts()` only extracted x87 loads/stores;
  we extended `facts()` to also record `mov`/`inc`/`cmp` base-register memory
  accesses for subsequent jobs.
