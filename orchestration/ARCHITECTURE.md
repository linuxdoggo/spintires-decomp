# Architecture for coordinated Spintires matching

The goal is to let collaborators run bounded, independent matching tasks
for hours, pause them, and resume on another day without paying to rediscover
the same facts. A fresh worker should know who owns a function, what evidence
exists, what failed, and how to verify its answer. A reviewer should be able
to reproduce a result without opening the model conversation.

**The long-term goal is readable, moddable source.** Someone changing a
gameplay rule should be able to find the responsible subsystem, follow its
data and understand the consequences of an edit. Address-named files are
temporary homes for verified functions. [Semantic reconstruction](#semantic-reconstruction-during-matching)
can start as soon as evidence supports a useful claim.

**The branch supports local and shared queues.** A Python CLI stores batches,
claims, attempts, discoveries and board messages in SQLite. You can provide
targets or let the [scheduler](AUTOMATION.md) choose batches within a
function limit. A local runner claims work, asks Albedo once
per batch, checks shutdown, compiles in isolation and records the result.
DeepSeek High can review screened candidates in independent sessions. A read-only dashboard and a stdio MCP adapter
use the same database. The [shared service](SHARED.md) has been tested
locally with two clients. See the [operator guide](README.md) for commands
that work today. [AGENTS.md](../AGENTS.md), [PROJECT.md](../PROJECT.md)
and [the wall taxonomy](../docs/walls.md) govern matching and source quality.

## Why benchmark one worker first?

A coordinator multiplies the cost of each retry and each tool mistake.
Before adding concurrency, we need to know which work a model should do,
which work Python can do locally, and when to stop. The experiments used
Albedo ACP and OpenCode Go DeepSeek V4.1 Flash. Low and High refer to
reasoning effort on that model.

| Experiment | Observation | Implication for the design |
| --- | --- | --- |
| [Five short leaves](benchmarks/deepseek-flash-leaves.md) | Both efforts matched all 84 bytes on both runs. | Start simple work on Low. A higher effort setting needs a reason. |
| [Five medium functions](benchmarks/deepseek-flash-medium.md) | Low matched 149/311 bytes and High 221/311. One packed index update accounted for the difference. A timed-out session kept issuing requests. | Classify each miss separately. Verify worker shutdown before releasing work. |
| [Interactive Low → High](benchmarks/deepseek-flash-handoff.md) | Two 150-second High retries added zero exact bytes for at least 963,542 tokens. | Avoid automatic retries of every miss with a fresh interactive session. |
| [Batched proposals](benchmarks/deepseek-flash-batch.md) | Across two retries, Low used 61,112 tokens and High 70,277. Each recovered the same 72 bytes on one starting source and gained nothing on the other. | Give the model compact evidence once and let the host compile alternatives. Test Low first for this kind of retry. |

The medium, handoff and batch experiments reuse the same five targets. Only the first
two measure reconstruction from scratch. Batch Low cut recorded retry
tokens by about 94% and estimated cost by about 43% versus interactive
High. Most interactive input was cached. Cancelled requests had incomplete
usage records and subscription quota consumption remains unknown. These
figures cannot predict whole-project throughput.

An [offline replay](benchmarks/local-swaps.md) reproduced the 72-byte win
with a local declaration swap. This validates the mechanism on a known case.
Its usefulness on unseen work remains open.

The [first live reconstruction](benchmarks/deepseek-flash-fresh.md) needed
manual declaration and annotation repairs before it matched 116/278 bytes.
A Low retry added no exact bytes. Validate the source contract before
scheduling unattended runs. A controlled comparison with interactive Low
on the same fresh targets remains open.

The [20-function trial](benchmarks/deepseek-flash-sweep.md) replayed four
live Low replies with automatic repair. Local permutations increased raw
matches from 9 to 11. Both winning rules were developed on the sample.
Keep a separate raw comparison and flag relocations for referent review.
One perfect objdiff score masked an unresolved global.

## Target workflow

Use a flat pool of DeepSeek peers. Python owns the queue and execution
limits. An optional Astra advisor can help the team decide where to spend
effort. Routine work continues when its quota runs out.

```text
Developers <--> optional Astra advisor
    ^               | priorities, warnings, research requests
    |               v
    |         Python coordinator <--> durable queue and budgets
    |               | claims, task briefs, targeted updates
    |               v
    |         DeepSeek peers <-----> shared evidence and message board
    |               | proposals
    |               v
    |         unit build + objdiff --> record result, retry or park
    |               | candidate
    +--------- review and full byte gate
```

[Letta's swarm study](https://www.letta.com/blog/studying-swarm-architectures/)
compared three harnesses on inference optimization and memory synthesis.
Workers sharing a board could warn peers about failed hypotheses mid-run.
Programmed workflows offered tighter cost control. The tasks and harnesses
differ from ours. Test whether targeted updates save enough duplicate
investigation to cover their cost before enabling continuous messaging.

**Roles persist. Sessions are disposable.** A role defines responsibilities,
allowed tools and expected output. One session handles one task or a small
group sharing source and evidence. These roles can run sequentially.

- **Researcher** uses REA, Ghidra exports, existing source and retail
  disassembly to resolve questions such as a field offset or call target.
  It records the evidence, uncertainty and affected functions.
- **Matcher** receives a bounded task and proposes readable C++ consistent
  with the evidence. It identifies unresolved assumptions and the first
  remaining difference.
- **Consolidator** (proposed) turns reviewed findings into small source
  changes, updates annotations and unit registrations, and records which
  functions depend on each change.
- **Reviewer** checks structure, types, ownership, calling convention and
  referents against independent evidence. A byte match alone cannot
  establish any of these. Developers test and decide which published revision to merge.

The coordinator owns assignment, budgets, cancellation, build selection
and result storage. Model clients provide reasoning and proposals. A
client change should leave task identity, evidence and verification intact.
Albedo is the [tested path](ALBEDO.md). Treat other clients and models as candidates
until their supported automation interfaces, usage reporting, cancellation
and results have been checked.

### Optional advisor and developer oversight

Start with manual reviews. Python compiles a short briefing since the last
review showing verified progress, consumption, stalled attempts, disputed
evidence and blockers shared by several targets. Include links to evidence
so the advisor can inspect specific claims. Keep routine success messages
out of the briefing.

Astra can suggest priorities, request research, flag questionable source
to developers or propose a deterministic tool for a recurring failure.
Record each recommendation with affected targets, evidence and a stop
condition. Python checks ownership and budgets before dispatching any
resulting task. Developers resolve project-wide policy changes and approve
integration. An advisor report cannot bypass the gate.

Later, test scheduled reviews and triggers such as conflicting type
evidence, several functions blocked on one layout or repeated unexplained
failures. Combine related alerts, deduplicate unchanged blockers and cap
consultations per day. With the advisor disabled, queue unresolved questions
for developers and keep independent work moving.

## What exists in the checkout

| Component | Current responsibility |
| --- | --- |
| [schedule.py](schedule.py) and [selector.py](selector.py) | Preview unowned targets, skip prior attempts and enqueue local or shared batches. |
| [semantic.py](semantic.py) | Query callers, callees, source annotations and retail-checked vtable links. Optionally request two scoped research turns. |
| [knowledge.py](knowledge.py) and [research.py](research.py) | Store shared semantic research claims and compact findings separately from matching claims, run bounded companion research workers alongside matching, and locally recheck observations before adding them to matcher prompts. |
| [feedback.py](feedback.py) | Optionally give specific objections to a fresh worker, preserve exact matches, isolate unrelated functions and require a blind review of every change. See [repair limits](AUTOMATION.md#repairing-rejected-matches). |
| [review.py](review.py) and [quality.py](quality.py) | Screen source, rebuild exact subsets, prepare patches and apply only with human approval after a combined gate. |
| [runner.py](runner.py) and [isolated_score.py](isolated_score.py) | Dispatch bounded fresh batches and compile replies offline with Bubblewrap. |
| [dashboard.py](dashboard.py) | Show local task progress, usage, trial scores and notes on loopback. |
| [project_mcp.py](project_mcp.py) | Give local researchers three reads and two optional writes over stdio. |
| [coordinator.py](coordinator.py) and [notes.py](notes.py) | Persist local task claims, results, usage, discoveries and board messages. |
| [outcomes.py](outcomes.py) and [report_outcomes.py](report_outcomes.py) | Store worker-reported function decisions, gate results, local Git references and review usage by scored attempt. Expose them through the dashboard and MCP. [Recovery and trust model](SHARED.md#function-reviews). |
| [publish.py](publish.py) | Copy verified additions onto the shared GitHub branch, rebuild the combined tree and push a fast-forward update. Developers test and merge the exact revision. |
| [critic.py](critic.py) and [integration.py](integration.py) | Review surviving units in fresh High sessions, hold collisions and optionally publish gated local commits. |
| [agents.py](agents.py) and [setup-matching.sh](setup-matching.sh) | Check local prerequisites, probe clients, look up addresses and bootstrap matching tools. A probe only establishes session creation. |
| [worker.py](worker.py) | Run a bounded Albedo prompt, handle interruption and check for idle status and quiet request counters. |
| [escalate.py](escalate.py), [handoff.py](handoff.py) and [triage.py](triage.py) | Start or resume a reconstruction, build one unit and extract compact evidence for misses. |
| [fresh.py](fresh.py) and [permute.py](permute.py) | Prepare unclaimed targets, optionally request one source proposal, score reviewed source privately and try bounded local swaps. |
| [repair.py](repair.py) and [diagnose.py](diagnose.py) | Repair simple declarations and compiler symbols, check individual raw sections and classify visible differences before a retry. |
| [batch.py](batch.py) | Request up to three bodies per miss for up to four misses, compile in a temporary copy and save an improved candidate for review. |
| [albedo_usage.py](albedo_usage.py) and [profile_turn.py](profile_turn.py) | Inspect session accounting and associate request growth with preceding tool events. |

The default follow-up is still interactive High. Use `--resume --batch low`
for the cheaper retry experiment. The escalation batch mode needs existing
annotated definitions. It leaves the worker source unchanged. An interactive
worker can edit its worktree. Neither a worktree nor a tool-call guard
provides a security sandbox.

## Coordination and recovery design

1. **Identify and claim.** Key work by retail module and virtual address.
   Record the retail hash, base revision, unit and files the worker may edit.
   Check source annotations independently before assignment. An empty
   context lookup cannot establish ownership. Reserve overlapping units or
   shared headers for one writer even when function addresses differ.
2. **Prepare.** Create an isolated worktree, provision ignored prerequisites
   locally and run the doctor there. Capture starting scores for existing
   code. Give each attempt a session ID, time limit and retry allowance.
3. **Run and check.** Use unit-only builds and diffs in the inner loop.
   Compare all functions in the unit. Reject regressions and unexpected
   changes to existing annotations. Preserve the starting source, candidate,
   scores, usage and reason for stopping.
4. **Recover.** On timeout, request cancellation and verify idle status.
   If verification fails or the host crashes, hold the claim for inspection.
   Reconcile the session and worktree before reassigning it. Never assume
   an expired timer stopped provider spending.
5. **Review and integrate.** Recheck ownership and the current base before
   combining candidates. Review readable source and verify retail bytes.
   Run [the full gate](../tools/byte_gate.py) on the combined tree before
   integration. Record the accepted revision or the reason for rejection.

### What the local coordinator does today

[coordinator.py](coordinator.py) queues a fresh manifest as a single task
so a five-function model turn counts once. Lookup by any target returns
the same attempt history. SQLite serializes claims across local processes.
A claim holds its unit, source and any explicitly listed shared files.
The trial unit name is reused by fresh batches, so they run one at a time.
Before prompting, the runner records the Albedo session and local working
folder on the attempt. It saves a complete reply before checking for idle.
A confirmed timeout blocks the task. An uncertain stop or an interruption
during scoring retains the claim. Recovery checks idle and stable request
counts, regenerates the manifest and scores a saved reply without inference.
A missing reply requires manual resolution. There is no automatic paid retry.
A submitted batch waits for review even if every byte matches.

[notes.py](notes.py) keeps unverified findings with evidence and stores
short messages by tag. The local database is ignored by Git. Promote
reviewed discoveries to the appropriate project documentation in Git.
Keep large artifacts in local build folders. Back up the database separately
if the history matters. It cannot be reconstructed from Git alone.

## One project service and three ways to use it

The design goal is that either developer can explain the complete path
from a claimed task to a reviewed candidate. Keep one set of ordinary
Python functions. The CLI calls them directly for one machine.
For a shared queue [shared.py](shared.py) calls them on the server
and [remote.py](remote.py) connects over HTTPS. SQLite stays on the server.
Each account holds one active claim. The server stores a random receipt
in place of the Albedo session ID. The runner stores the actual ID and
build folder beside its private profile before sending a prompt.

```text
Local runners via API    Developers via dashboard    Research agents via MCP
          |                         |                        |
          +-------------------------+------------------------+
                                    |
                    Python coordinator and notes
                                    |
                                 SQLite
```

The server owns claims and shared notes. Each machine keeps its own
Albedo account, REA, worktrees, compiler, retail files and transcripts.
Albedo Web handles local conversations. The project dashboard can show
task state and usage. Session IDs stay in the local CLI. Keep the two machines independent
until there is one shared claim authority. Never sync an active SQLite
file through Git or run two independent queues over the same targets.

### MCP boundary

The local stdio adapter exposes three reads by default. A fixed local
author enables both writes in local mode. Shared mode forwards individual
tool calls over HTTPS. The server grants writes only to research tokens,
derives authorship from the account and denies researchers queue control.
MCP negotiation stays on the workstation.

| Local tool | Who uses it | Purpose |
| --- | --- | --- |
| `lookup_function` | Readers | Get status, prior results and blockers for a module and address |
| `search_knowledge` | Readers | Find tagged observations and evidence |
| `read_board` | Readers | Read recent messages by tag |
| `publish_discovery` | Authorized researchers | Submit a hypothesis with evidence for review |
| `post_message` | Authorized researchers | Ask a question or notify relevant peers |

Begin with read access. Enable the two writes explicitly for researchers,
derive authorship from the authenticated identity, and treat retrieved
notes as untrusted evidence. Strip local paths and session details from
remote results. Keep assignment, budget controls, shell access, verification
and integration outside MCP. Reviewers and the optional advisor can start
read-only. A researcher can combine the project tools with local REA.
The batch matcher receives a compact brief from Python with no MCP calls.

## Shared knowledge without a growing prompt

Use two channels. Durable records preserve evidence across sessions.
A lightweight board delivers questions, corrections and unblock notices
to peers working on the affected symbol, type or subsystem. Python routes
updates at task boundaries or before the next retry. A worker can publish
a finding without waiting for a lead to summarize it. A message carries
a reference to evidence and its confidence. Promote verified discoveries
into durable records and invalidate superseded claims.

Keep project rules short and retrieve evidence by module, address, symbol,
type and mismatch class. Store an observation once with its provenance,
scope and confidence. Link attempts to it. Keep hypotheses separate from
verified facts and recheck stale evidence when the source or toolchain
changes. A new task should receive only the relevant records, current source,
retail evidence and a compact diff.

For example, the [batch trial](benchmarks/deepseek-flash-batch.md) gives
a future matcher a useful record for `SpinTires.exe 0x006be5e0`. Extracting
the upper bits before computing the lower component matched all 72 bytes
on one reconstruction. Preserve the source revision and successful diff
alongside that observation. The second starting source did not improve,
so this is a lead for related register allocation problems, never a global
rewrite rule.

For a blocked function, record the first differing instruction, attempted
changes, observed results and what new evidence could unblock it. Route
unresolved referents or layouts to research. Consider a bounded local
permuter for register or scheduling differences only after structure is
understood. The current rules cover simple declaration order,
field reads, paired arithmetic, signed integer guards and selected return
expressions. See the [automation trial](benchmarks/automation.md) for what
survived the source checks and combined build. Review
inferred types and possible side effects before accepting any rewrite. Stop at documented compiler walls.

## Semantic reconstruction during matching

Matching asks whether the compiler reproduces a function. Semantic
reconstruction asks what the function means, which object it belongs to
and how other code uses it. Track these questions independently. An exact
function can have a provisional name. An unmatched function can reveal a
field's purpose through a configuration key, a call site or a diagnostic
string. Even complete byte coverage would leave ambiguities about original
names, types and intent.

### Read-only pilot (implemented)

[semantic.py](semantic.py) builds an in-memory relationship index from
the pinned retail PE, local Ghidra export, RTTI inventory and C++ annotations.
It also reads pending match files from the locally cached
`origin/automated/verified-matches` ref when available. It never fetches.
Each query recomputes the index. The default command is offline.

```sh
python3 orchestration/semantic.py SpinTires.exe 0x00973a30 --related
```

Supply one VA with `--related` to include up to five other functions,
preferring virtual methods in the same table, possible table installers,
then exported callers and callees. Or supply up to six explicit VAs.
All output addresses are virtual addresses. Queries show at most eight
tables per function and twelve literal candidates per table. Literal sites
point to operand bytes and can be coincidental. Disassemble the enclosing
instruction before treating a hit as evidence.

The index checks the binary hash, converts exported call targets from RVAs
and verifies the MSVC locator, decorated type name and slot pointers against
the PE. A small trailing data word mistaken for an RVA ends the table.
A conflicting pointer fails the query. These checks do not prove which
object is passed at an indirect call or whether a method is inherited.

Add `--research` to send the selected assembly and metadata to two
separate Albedo High turns. The reviewer sees the draft and is asked to
challenge it. Each turn has a 240-second timeout and no tool access.
Evidence is limited to 28,000 JSON characters and each function to 4,096
bytes. Prompts, replies, usage and evidence remain under the printed
`decomp/build/semantic-*` directory. This path does not write to the
shared database, modify source, publish branches or automatically approve
claims. See the [five-function trial](benchmarks/semantic-pilot.md).

### From a query to reviewed source (proposed)

Start with one read-only Python command and the existing discovery store.
Reuse the researcher and reviewer roles sequentially. No new service or
continuously running model is needed.

1. **Index the evidence.** Identify a function by retail binary hash, module
   and virtual address. Keep source revision, unit, symbol and path as
   changeable attributes. Parse the source annotations and the local
   `functions.tsv` export, converting RVAs to VAs with the module image base.
   Invert the callee lists to find potential callers. Add available RTTI,
   vtable slots, string references and verified field accesses. Preserve
   where each observation came from. Missing edges are unknown.
2. **Choose one question.** Prioritize a disputed layout that blocks
   several matches or a cluster with independent evidence of a shared
   object. Gather a small set of callers, callees, readers and writers,
   including unmatched code. Nearby addresses and identical offsets can
   suggest leads. Require evidence that the base pointers refer to the
   same object before sharing a type.
3. **Record and challenge a claim.** Use `publish_discovery` with a stable
   module/address tag. Put the proposed meaning, affected addresses,
   evidence locations, competing explanations and the next check in the
   discovery. A reviewer checks the referenced instructions and looks for
   counterexamples such as a different field width or an adjusted
   `this` pointer. Keep uncertain names provisional. Promote supported
   findings into reviewed Git documentation or declarations. Feed those
   findings into related matching tasks immediately.
4. **Consolidate incrementally.** Start with a descriptive method or field
   name. Extract a shared declaration once multiple uses support its layout.
   Move related methods into a class or subsystem unit when ownership is
   clear. Preserve address annotations, update mangled symbols, layout
   assertions, includes and unit manifests, and remove superseded definitions
   in the same change. Keep existing unit boundaries where compiler flags or
   inlining make a move unsafe.
5. **Verify the change.** Reserve affected files and addresses. Compare
   before and after builds of all dependent units, including users of
   changed headers. Require every previous exact match to stay exact,
   check relocations and their referents, and run the full byte gate.
   Review the semantic evidence separately. If a move changes code
   generation, keep the evidence and defer the move. Use a separate
   developer-reviewed branch for edits and deletions. The automated
   publisher only accepts new match files.

### Pilot case · what are the four samples?

The [published getSamples unit](https://github.com/linuxdoggo/spintires-decomp/blob/7128dd2ee3ac723f3238f284ae60eb26ba74fc4e/decomp/src/exe/match_00973a30.cpp)
matches 39 bytes at `SpinTires.exe 0x00973a30`. Reproduce the observation
with the local retail image.

```sh
python3 tools/decomp_inspect.py --module SpinTires.exe --func 0x00973a30 --size 39
```

The function follows a pointer at `this + 0x10` and copies four floats
from offsets `0x10`, `0x70`, `0xd0` and `0x130` into consecutive output
slots. The export lists no direct caller. The retail virtual table gives
us a different way to find the surrounding code.

| Evidence | What it establishes |
| --- | --- |
| Table `0x00c1f684`, zero-based slot 2 | The target appears in the table for `hkKdTreeCollidableRayBundleCaster`. |
| [Initializer at 0x00973a10](../decomp/src/exe/exe_ar.cpp#L1541) | It installs the same table and clears the pointer at offset `0x10`. The current source calls this object `VtZero4`. |
| Slot 1 at `0x00973d70` | It walks four destinations, 96 bytes apart, and compares each candidate against 1.0 and the stored float at record offset `0x10`. |
| [Copy helper at 0x00525e90](../decomp/src/exe/exe_j.cpp#L536) | On the accepted path it copies the candidate float into that same field. |

This connects a matched accessor to an unmatched method and existing
placeholder types. The values plausibly represent closest hit fractions
for four rays. Keep that interpretation provisional until a consumer or
initialization path establishes their units and meaning. The access pattern
alone cannot justify a complete class layout. The first consolidation
candidate is a shared partial declaration for the initializer and accessor,
after checking the calling conventions and users of both provisional types.

### Progress and modding

Report semantic progress alongside exact bytes. Count functions with
reviewed roles, shared layouts backed by multiple uses, functions moved to
named units and previously blocked matches unlocked by a finding. Track
unresolved conflicts and stale claims. A rename alone earns no credit.
For the pilot, success means another developer can reproduce the evidence
and explain which questions remain open.

Keep the matching source reproducible with the original compiler. A
separate native or modding branch can adopt the reviewed names and layouts,
add extension points and change behavior under runtime tests. Preserve the
module/address mapping so fixes can travel between the two codebases. This
is a proposed division of work. It does not require waiting for a complete
game build to start researching individual systems.

## Rollout and measurement

1. **Test initial reconstruction.** Compare batched and interactive Low
   on fresh targets with identical evidence, flags and budgets. Include
   the cost of failures, validation and retries. Keep effort and provider
   fixed when measuring tool overhead.
2. **Exercise the local queue.** The [two-batch trial](benchmarks/local-queue.md)
   covers sequential dispatch and recovery. Next, exercise concurrent live
   workers on disjoint units and measure contention.
3. **Evaluate routing.** Compare a targeted High retry or another supported
   model against stopping. Require a new hypothesis or new evidence and
   measure incremental verified bytes per additional cost and elapsed time.
4. **Measure collaboration.** Compare isolated workers, selective retrieval
   and retrieval with targeted peer updates on related functions. Hold
   model, targets and budget fixed. Track duplicate work and unblocked
   functions. Test manual advisor reviews separately before automating them.
5. **Reproduce on a second machine.** Target Fedora with system Nix. Verify
   the same tool versions, retail hashes and sample result. Keep credentials,
   retail files, compiler files and local session logs out of Git. A pinned
   Nix environment remains a deployment goal.

Track unique reviewed exact bytes and functions, regressions, elapsed time,
tool failures, cached and uncached input, output, estimated cost and any
directly observed quota change. Count reasoning within output and cached
input within input. Mark incomplete usage as a lower bound. Keep trial
matches separate from integrated progress.

Add each new comparison under [benchmarks/](benchmarks/) and update the
decision it informs here. Keep setup and command details in the README.
