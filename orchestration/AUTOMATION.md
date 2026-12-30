# From unowned functions to a reviewed patch

Run from the repository root after [local setup](README.md#run-the-local-queue).
Python chooses candidates and controls execution. DeepSeek sees one compact
batch per turn. The compiler runs offline. A fresh High session reviews each surviving unit. You decide what to merge.

## Preview and run

Preview selection without calling a model or changing a queue. Preparation
checks the retail binaries and writes local prompt files under decomp/build.

```bash
python3 orchestration/schedule.py --count 15 --batch-size 3 --no-sse2
```

For a standalone run, choose a **new** database. This example spends quota
on up to 15 functions and requests one full build at the end if any
candidate survives. Omit `--gate` to stop after independent unit checks.
The example uses a fixed queue name so rerunning it cannot accidentally
start another paid campaign.

```bash
db=orchestration/data/round-1.sqlite
python3 orchestration/schedule.py --db "$db" --count 15 --batch-size 3 --no-sse2 --run --gate
```

The selector checks the local export against retail code, skips owned
ranges and known blockers, then looks for self-contained leaf functions.
It favors complete instruction boundaries, standard calling conventions,
substantial bodies and few image references. It penalizes duplicate bodies.
It groups nearby addresses or functions that share an RTTI class. Isolated
functions can form a batch of one. Add `--pack` to combine compatible
partial batches across larger distances. It keeps the same target set
and respects size and floating-point constraints. For a first small run
try `--max-size 48 --count 5 --batch-size 5 --pack`. The default ranking
rewards loops and branches, so its top choices can be hard. These are heuristics. Neither the export
nor this pass proves the ABI, source types or original intent.

A batch contains up to five functions and 512 retail bytes. The function
count is an upper bound. The runner uses Low, one prompt per batch and a
180-second prompt timeout. By default `schedule.py --run` also pays for
one DeepSeek High review per surviving unit with a separate 180-second
timeout. Use `--python-only` to skip this step. Each configured second
opinion adds at most one more turn per ambiguous unit.
Albedo can also make title requests. This is not a token or dollar ceiling.
The standalone worker label is `local`. Monitor the same file with
`python3 orchestration/dashboard.py --db "$db"`.

Use `--module Game.dll` for the other module. Choose `--min-size` and
`--max-size` in bytes. Use `--candidates FILE` for a curated list in
priority order, one hexadecimal 0x address per line. The first column
of tools/find_abi_leaves.py output also works. This bypasses ranking.
The supplied list is your responsibility to check for project blockers.
Unknown, heuristic, out-of-range and already reserved entries are filtered.
The final ownership and retail checks still run before any inference.

## Shared and recurring work

The scheduler excludes every range already recorded in the chosen queue,
including failed attempts, local fresh tasks with saved replies, and explicit
eight-digit hexadecimal addresses in the benchmark notes. Unstructured
notes can still be missed.
Repeat `--avoid PATH` for other local queue files. Separate databases
cannot coordinate live reservations. For two machines use **one shared
service** and a worker profile. Do not schedule the same targets locally.

```bash
profile="$HOME/.config/spin/alice.json"
python3 orchestration/schedule.py --remote "$profile" --count 15 --no-sse2 --enqueue
python3 orchestration/runner.py --remote "$profile" --limit 5 --skip-rejected --ai-review
```

The scheduler only enqueues with `--enqueue` or `--run`. A shared runner
claims the next available tasks across the queue. Enqueue rechecks overlaps
transactionally per batch. If another scheduler wins a conflicting claim,
earlier batches stay queued. Preview again before continuing. Update the
server image for the authenticated range lookup before using shared selection.

## Failures and restart

By default a runner stops on an unscorable reply. With `--skip-rejected`
or standalone `--run`, a validation or compile rejection after confirmed
shutdown blocks that batch and allows the next one. Two consecutive
rejections stop the run. Check compile.log before continuing. Timeouts,
transport errors, stale inputs and uncertain shutdown stop the runner.
There is no automatic paid retry.

Inspect `python3 orchestration/coordinator.py --db "$db" status`. For a
held attempt follow [local recovery](README.md#run-the-local-queue) or
[remote recovery](SHARED.md#interrupted-work). Continue unclaimed work
with a new explicit limit. Review all scored batches from the local queue
afterward. The offline review command shown here spends no inference quota.

```bash
python3 orchestration/runner.py --db "$db" --worker local --limit 3 --skip-rejected
python3 orchestration/review.py --db "$db" --gate
```

## Independent review and local commits

See the [feedback trial](benchmarks/reviewer-feedback.md) and
[seven-unit trial](benchmarks/independent-review.md) for reviewer
costs, vetoes and a tested automatic branch run.

Standalone `review.py` and `runner.py --review` retain their offline review
path. Add `--ai-review` for the same paid assessment used by the scheduler.
For example, to review earlier results against the current checkout, run

```bash
python3 orchestration/review.py --db "$db" --revalidate --ai-review --gate
```

Each surviving translation unit gets a fresh empty working directory and
Albedo session. The provider receives only the review instructions, candidate
source, task identity, relevant retail assembly and independent scores in
the review prompt. No generator transcript or reasoning is included.
The client supplies no MCP servers, denies requests for permission and
aborts on tool calls. Do not treat this as OS isolation of the model client.

Read AI-REVIEW.md for the decision, issues, suggestions and rationale.
summary.json counts review tokens separately from the original queue's
reconstruction usage. Per-session evidence and usage stay in critic/ below
each numbered directory. Treat free text from models as untrusted.
Review outcomes apply to the **whole unit**. Only an explicit accept with
at least 0.90 confidence, complete address coverage, no issues and no
human flag passes. Confidence is self-reported. A possible type or symbol
collision with project code or a peer unit holds the candidate even on
acceptance. This scan is lexical and can flag unrelated namespaces.

Malformed verdicts are held. A rejected or held unit stays out of the
patch. Transport or shutdown failures stop the run before publication.
Re-running AI review spends quota again. Supply `--second-model MODEL`
with a different configured Albedo model supporting High for an independent
opinion on ambiguous valid responses. The second model never sees the
first verdict and cannot override a hold. No automatic provider fallback.

### Repairing rejected matches

Add `--repair-rejected` to an AI review, including a scheduled run, to spend
quota on bounded repairs. For example,

```bash
python3 orchestration/review.py --db "$db" --revalidate --ai-review --repair-rejected --gate
```

A fresh High session sees the exact source, assembly and specific issues.
Python permits two proposals per rejected unit. A failed build can get one
retry with the failed diff and reason. A repeated address and issue category
on review, or an unchanged proposal, ends repair. Every proposed unit must
keep its annotated symbols and pass quality, compilation, size, relocation
and byte checks for every target. A new High reviewer sees only the rebuilt
evidence. The original rejection stays in the report.

ABI, layout and unclassified objections stay with developers. When all
objections name individual addresses, Python can also try one independent
subset that excludes them. For a name collision after acceptance, it can
try a subset that no longer defines the disputed names. A split always
requires another build and independent review. An explicit human flag or
unparseable objection prevents automatic repair and splitting.

The budget per rejected batch is two proposals, up to two fresh reviews
of revisions and one review of a split, plus any configured second opinions.
The limit resets on a new invocation. See `review.json` for attempt paths,
held addresses and usage, and `AI-REVIEW.md` for the decision history.
The review total includes repair turns. The original queue record stays
unchanged. No feedback is posted to the shared board automatically.

To authorize automatic commits, use a clean checkout and add `--auto-commit`
to a run, runner or review command. For example,

```bash
python3 orchestration/schedule.py --db orchestration/data/round-2.sqlite \
  --max-size 48 --count 5 --batch-size 5 --pack --no-sse2 --run --auto-commit
```

This enables paid AI review and runs the full gate on the accepted subset.
Only after all checks pass does Git publish a new local branch named
`automated/matching/review-…` from the current HEAD. Each unit gets its
own commit. A temporary index keeps your checkout and staging area intact.
The local integration.json records the branch, base and commits. The
standalone command above leaves the result local. For shared workers see
[GitHub publication](SHARED.md#github-publication). Each run starts
from its own checkout revision and does not include pending work from
other branches. Keep using the same queue or exclude outstanding targets.

## Human approval

Review accepts local score folders or a local queue. A shared service stores
summaries, so use the folders printed on the worker machine. Use
`--revalidate` after a revision change to recheck against the current tree.
Use `--rescore` to replay the original completed replies with current local
repair and permutation rules. This does not prompt a model. The worker's
original measurements remain in the database. Repeat `--db` to prepare
one patch across multiple local queues.

1. Require 100% objdiff, exact raw section bytes and zero relocations.
2. Remove missed definitions and unused simple structures. Screen exact
   subsets in descending order of matched bytes. Checks are conservative
   heuristics. They can miss bad code or reject good code.
3. Recompile the selected subset under its proposed final unit name with
   no automatic repairs. Check raw bytes and objdiff again. Only new files
   are eligible. No existing source or baseline is rewritten.
4. With `--gate`, run tools/byte_gate.py once in a disposable copy and
   verify every new symbol in the combined report and object files.
5. Read REPORT.md, summary.json and candidate.patch in the printed review
   directory. Check semantics, unobserved layout assumptions, ABI, symbol
   names, redundant declarations and unit placement. Temporary names can
   need manual editing even after every automated check passes.

When you have reviewed and approved **all** proposed files, use the digest
printed with the patch. This command regenerates the source, runs the
combined gate again, compares the regenerated patch byte for byte with the
approved patch, then applies it as unstaged new files. It never commits or
pushes. If you only want some batches, rerun review with their score folders
and approve that smaller patch instead.

```bash
python3 orchestration/review.py "$review_directory" --approve "$reviewed_sha256"
```
