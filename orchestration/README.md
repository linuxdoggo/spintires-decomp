# Experimental worker setup

See the [architecture and benchmark decisions](ARCHITECTURE.md) for the design, current limits and planned experiments.
See the [Albedo capability audit](ALBEDO.md) for what each machine needs and which features were tested.

Run from the repository root with Python 3.10+ on Linux. No additional Python
packages are needed. The commands work independently.

Start with [automatic selection through review](AUTOMATION.md), or use the centralized front-door CLI [`spin.py`](spin.py) (`python3 orchestration/spin.py --help`).
For AI agents working in or operating `orchestration/`, see [`AGENTS.md`](AGENTS.md).
For contributor onboarding (testing/merging verified matches or running a second worker), see [the Riley setup guide](RILEY_SETUP.md).
For read-only function research see the [semantic pilot](ARCHITECTURE.md#read-only-pilot-implemented).
See [Run the local queue](#run-the-local-queue) for one machine or
[the shared service guide](SHARED.md) for two workers behind Caddy.

## Check the checkout

```sh
python3 orchestration/agents.py doctor
```

This reuses the byte gate's retail hash checks and the build's compiler lookup.
Exit status 1 flags missing or mismatched retail files, missing MSVC9, wibo or
objdiff-cli. The checks locate tools without compiling or validating versions.
Client availability and local REA/Ghidra files are informational. Run this in
each worktree since ignored files do not follow a checkout. Keep binaries,
toolchains and credentials local. See tools/analysis-env.sh for analysis paths.

## Try one client at a time

```sh
python3 orchestration/agents.py probe opencode
python3 orchestration/agents.py probe albedo
python3 orchestration/agents.py probe agy
```

Each launches the installed CLI in a temporary directory, sends ACP initialize
and session/new, then closes the connection. No prompt or project files are
sent. Clients can use global settings, contact services, start background
processes or retain empty sessions. A pass establishes session creation only.
Model availability, usage accounting and REA still need separate testing.

For authentication errors, sign in through the official client. If Albedo
reports incompatible protocols, check `albedo daemon status` and `albedo models`.
Coordinate any daemon restart with active users first.

## Look up one function

```sh
python3 orchestration/agents.py context SpinTires.exe 0x005d4630
python3 orchestration/agents.py context Game.dll 0x100b8a40
```

The JSON contains registered source owners, the regression baseline and up to
five literal address excerpts from docs/walls.md and PROJECT.md. The second
example shows the allowed identical-code fold. A null baseline means no entry.
The baseline is a regression floor and can differ from the latest build score.
An empty owner list does not reserve work or establish a valid function.
Follow AGENTS.md, including the independent source ownership search, and use
the existing byte gate for verification.

## Test the helper offline

```sh
python3 -m unittest discover -s orchestration
```

Before automating assignments, compare the same small task on each viable
client in separate worktrees. Record the starting revision, model, cached and
uncached tokens, elapsed time, verified newly exact bytes and regressions.
Review source quality before counting gains.

## Install matching tools on Linux x86_64

From the repository root, place the two retail modules in Spintires/ and run

```bash
bash orchestration/setup-matching.sh /path/to/VCForPython27.msi
```

Use an existing installer matching the SHA-256 in PROJECT.md §2. Omit the
argument if it is in .tools/downloads/ or MSVC9 is already installed. An
explicit MSVC9_DIR should point to the directory containing VC/ or bin/.
The script needs Python 3.11+, curl, tar, xz, and either msiextract or Nix
with flakes. It checks hashes for new downloads, installs wibo and objdiff-cli
in .tools/decomp/, uses the existing LLVM bootstrap, then compiles and
compares game/wheel_listener. No compiler or game files belong in Git.

The small unit works without analysis indexes. For the full build, follow
[the analysis workflow](../docs/analysis.md) after installing the remaining
analysis dependencies with tools/bootstrap.py. Run `python3 tools/byte_gate.py`
to verify the checkout. The single-unit report cannot replace that check.

## Repeat the scheduling trial

Build the diff and review the prompt offline first.

```bash
set -o pipefail
python3 tools/decomp_build.py --unit game/wheel_listener \
    --diff-text game/wheel_listener '??1combineWheelListener@combine@@UAE@XZ' |
    python3 orchestration/triage.py > .tools/triage.txt
cat .tools/triage.txt
```

The optional command below sends the displayed excerpt to OpenCode Go and
uses inference allowance. A temporary working directory keeps the checkout
out of the current directory. It does not sandbox Albedo.

```bash
(
    prompt=$(cat .tools/triage.txt) && test -n "$prompt" || exit 1
    work=$(mktemp -d) || exit 1
    trap 'rmdir "$work" 2>/dev/null || true' EXIT
    cd "$work" || exit 1
    albedo --model opencode-go/deepseek-v4.1-flash --timeout 90s --prompt "$prompt"
)
```

At Wave 53 the 138-byte destructor at Game.dll 0x100b93b0 scores 96.6%.
The retail code stores the EH state before loading ECX. The compiled code
reverses those instructions. Check the reply against the original diff.
A correct classification gives no new matched bytes.

## Measure Albedo usage locally

Run from the orchestration checkout. Pass the directory where the Albedo
session started, even if it is a separate worktree.

```bash
python3 orchestration/albedo_usage.py --worktree /path/to/trial
python3 orchestration/albedo_usage.py --session FULL_SESSION_ID
```

The first command requires exactly one session in that directory. Use
`albedo sessions --json` to identify the full ID when there are several.
The helper reads Albedo's internal SQLite database in read-only mode
(default ~/.albedo/albedo.sqlite, override with --db). It queries accounting
columns only. The schema may change between Albedo releases.

For OpenCode Go DeepSeek Flash, add input and output once. Cached input
is part of input, and reasoning is part of output. Turn totals count the
context each time the provider receives it. They can be much larger than
the context window. Title requests are separate. Missing accounting stays
unknown. An active session can still incur more requests. This measures a
single session and excludes child sessions. The USD fields are Albedo's
reported estimates. They do not measure subscription quota or actual charges.

## Run Low, then escalate only remaining misses

Use a disposable worktree containing the current build script, a registered
unit, and local build prerequisites. The prompt file should describe the
initial task, permitted edits and iteration budget. Each stage starts a new
Albedo ACP session using OpenCode Go DeepSeek V4.1 Flash. These commands
consume inference allowance and give the worker access to local tools.

```bash
python3 orchestration/escalate.py --cwd "$worktree" --timeout 150 --prompt "$task_file" exe/trial
```

To reuse existing Low output, replace `--prompt "$task_file"` with
`--resume`. To inspect the proposed handoff without starting a model, run

```bash
python3 orchestration/handoff.py --cwd "$worktree" exe/trial
```

The coordinator rebuilds the unit, skips High on an exact result, and
otherwise sends only missed symbols, scores and diff excerpts. The new
worker can still read the entire checkout. Handoffs over eight misses or
16,000 characters fail so the caller can split the unit. A copy of Low's
source and the prompt are saved under decomp/build/handoff-* before High
starts. After a successful turn the coordinator rebuilds again, rejects
changed annotations and score regressions, and reports new exact symbols.
Review the diff and run the full byte gate before integration. No automatic
merge or rollback takes place. Inspect interrupted edits before resuming.

Both `--diff UNIT SYMBOL` and `--diff-text UNIT SYMBOL` now select UNIT
implicitly. A conflicting explicit `--unit` is an error. Bare builds and
the full byte gate retain their normal behavior.

### Stopping and measuring a turn

The timeout is in seconds per prompt. It excludes setup, compilation by
the coordinator, and stop verification. The worker logs the full session
ID on stderr. On timeout, interruption or protocol failure, it also calls
`albedo stop` with that ID and sends ACP cancellation. It polls the
daemon for idle status and checks the session's local request counters
for four quiet seconds. An unconfirmed stop fails the run. Check the
reported ID with `albedo sessions read ID --json` and `albedo stop ID`
if intervention is needed. A forced process kill or host crash can bypass
cleanup. No client-side check guarantees an absolute spending cap.

Use `python3 orchestration/albedo_usage.py --session ID` for each stage.
The status check requires Albedo's local database at ~/.albedo/albedo.sqlite.
A worktree separates Git edits but is not a security sandbox.

Cancellation sometimes leaves the last request without token counts.
In that case the tracker preserves unknown totals and also prints
`metered_only` and `unmetered_requests`. Use the recorded subtotal as a
lower bound. It excludes requests missing either input or output counts.

### One-turn proposals with local scoring

To retry an existing unit in a disposable worktree, use

```sh
python3 orchestration/escalate.py --cwd "$worktree" --resume --batch low --timeout 150 exe/trial
python3 orchestration/profile_turn.py FULL_SESSION_ID
```

Use `--batch high` for more reasoning effort. Omit the batch option for
interactive High. Replacing `--resume` with `--prompt FILE` runs the usual
interactive Low reconstruction first. Only the follow-up changes.

The coordinator sends up to four missed definitions and compact diffs
(16,000 characters total) in one prompt. Use simple annotated functions
with a closing brace at column zero. The session starts in an empty
directory and the worker aborts on a reported tool call. This is a guard,
not a sandbox. Only use trusted projects and providers.

The coordinator tries up to three proposed bodies per miss in a temporary
source copy. It compiles the unit without running the resulting code.
It keeps strict improvements with no score loss elsewhere in the unit.
Inspect `results.json` and any improved `candidate.cpp` beside `low.cpp`
in the printed handoff directory. The original source stays in place.
Review semantics and verify retail bytes before integrating a candidate.

The profiler shows matching requests in order, excluding automatic titles.
It groups tool events between request starts using the Albedo session log
(up to 1,000 entries). Result sizes are UTF-8 bytes. Cache hits are part of
input and reasoning is part of output. Missing token counts appear as null.
See the [batch experiment](benchmarks/deepseek-flash-batch.md).

## Fresh reconstruction and local permutations

Run from the checkout containing these scripts. Choose one to five unclaimed
hex addresses in one module (up to 512 bytes total). This example reuses
the medium trial addresses. It will refuse them once owned. Check the
function boundaries and ownership independently. Preparing a task does
not reserve it.

```bash
targets=(SpinTires.exe 005b8520 005bc970 006be5e0 0076f560 0079aec0 --no-sse2)
python3 orchestration/fresh.py "${targets[@]}"
```

The default command uses no model. It checks the retail hashes, looks up
non-heuristic entries in the analysis export, scans annotations for overlapping
owners and writes task.json and prompt.txt under decomp/build/fresh-*.
The prompt includes retail disassembly. Keep task folders local.

To explicitly request one proposal through the configured Albedo provider,
run the following command. This sends the prompt and spends inference quota.

```bash
python3 orchestration/fresh.py "${targets[@]}" --effort low --timeout 150
```

Inspect reply.txt in the printed folder. Save reviewed C++ as trial.cpp.
Verify fields, ABI, symbol names and annotations. Only compile trusted source.
Use the same addresses and flags to recheck ownership and score it offline.

```bash
python3 orchestration/fresh.py "${targets[@]}" --source trial.cpp --repair --permute
```

Scoring creates a new private unit and manifest in a separate task folder.
It requires MSVC9 and one unique annotated symbol with explicit size per
address. Relocation overrides are unsupported. The input file stays intact.

- Optional `--repair` adds the project macro include if missing, moves a
  recognized trailing block of structs and offset assertions before the
  definitions, inserts missing method declarations in simple structs,
  compiles a probe object, and uses llvm-nm to map unique names to emitted
  symbols. See symbols.json and the repaired copy under decomp/src in the task
  folder. Use a unique placeholder per address. Overloads, complex signatures
  and ambiguous mappings require manual review. Omit the option for source
  with established declarations and symbols.
- scores.json records the original objdiff scores and a separate retail
  comparison of individual MSVC9 function sections. The raw byte subtotal
  excludes relocations. Resolve referents independently before accepting a
  relocated match. triage.json records mismatch hints and referent warnings.
- Optional `--permute` tries up to three alternatives per eligible miss.
  The rules swap unsigned declarations, leading member reads, paired field
  loads or their local subtractions. They also try reversing operands in
  commutative unsigned returns and naming a float return temporary.
  Inspect swaps.json, results.json and any candidate.cpp. Review floating
  point rounding and inferred types. A better partial score can also
  produce a candidate. See best/scores.json and best/triage.json for the
  independent candidate rebuild. Check for volatile members or side effects
  before accepting a change in read order.

Before spending quota on a retry of an existing unit, rebuild it and
inspect offline hints with

```bash
python3 orchestration/escalate.py --cwd "$worktree" --resume --triage-only exe/trial
```

This compares the compiled instruction listings for visible changes in
calls, returns, branches, floating-point operations and register usage.
These are hypotheses about mismatches. It does not check semantics or
resolve relocation targets. Review the diff, verify bytes and run the
full gate before integration. No project source or unit is installed.

## Local coordinator

Run from the repository root. The CLI creates a versioned SQLite database
at `orchestration/data/state.sqlite` on first use. The entire directory is
gitignored. Use `--db /path/to/experiment.sqlite` before the subcommand
for a separate local queue. These commands do not call a model or start
a server.

```bash
coord=(python3 orchestration/coordinator.py)
"${coord[@]}" status
"${coord[@]}" enqueue "$task_folder/task.json"
"${coord[@]}" claim alice
"${coord[@]}" lookup SpinTires.exe 005aa1a0
```

Set `task_folder` to the directory printed by `fresh.py`. A task is one
batch. Use `--file include/exe/shared.h` on enqueue to reserve an additional
file relative to decomp/. Repeat the flag as needed. Identical submissions
return the same task ID. Overlapping ranges in another manifest fail.
A claim returns the task ID, a new attempt ID and the manifest, or null
if nothing is available. All current exe/trial batches share a unit and
therefore serialize. Worker names are local labels, not authentication.

Use manual claim only when running the [matching steps](#fresh-reconstruction-and-local-permutations)
yourself. Check revision and ownership first. The automated runner claims
its own work. After confirming the worker is idle, submit the scoring directory
containing task.json, scores.json and triage.json. Its manifest must match
the queued one. The coordinator uses best/ when present. Optional usage
comes from the existing tracker.

```bash
python3 orchestration/albedo_usage.py --session "$session" > "$score_folder/usage.json"
"${coord[@]}" finish "$attempt" alice --stopped --reason "Ready for review" \
    --folder "$score_folder" --usage "$score_folder/usage.json"
```

Use the **attempt ID** from claim for finish. A crash leaves the claim
in status. Inspect the worktree and verify that the session stopped before
using `--stopped`. This is a manual confirmation. To record a blocker
instead of submitting a candidate, omit the folder. Requeue takes the
**task ID** and retains previous attempts.

```bash
"${coord[@]}" finish "$attempt" alice --stopped --reason "Need field offset evidence"
"${coord[@]}" requeue "$task"
```

The queue never merges changes. It stores result summaries and local
artifact paths. Retain the original folders for source review. The board
and knowledge functions can also be exercised locally.

```bash
"${coord[@]}" post alice compiler "Please check the relocation before accepting this match"
"${coord[@]}" board --tag compiler
"${coord[@]}" discover alice compiler "A global relocation needs review" --evidence "SpinTires.exe 0x005a31c0"
"${coord[@]}" search relocation
```

Discoveries start unverified. Board messages are separate from discoveries.
Search checks discovery text and evidence. See [the MCP design](ARCHITECTURE.md#mcp-boundary)
for the local and remote interfaces.

## Run the local queue

Use one checkout on Linux with the matching tools, Albedo signed into
OpenCode Go, Bubblewrap (`bwrap`) and system Python under /usr/bin.
Run from the repo root. These example addresses come from the
[two-batch trial](benchmarks/local-queue.md). Use a new database to repeat it.
Each enqueue prepares one batch without calling Albedo.

```bash
db=orchestration/data/trial.sqlite
python3 orchestration/fresh.py SpinTires.exe 5b7270 5bbee0 5bc7a0 --no-sse2 --enqueue "$db"
python3 orchestration/fresh.py SpinTires.exe 5c0800 5c0820 5c0cd0 --no-sse2 --enqueue "$db"
python3 orchestration/coordinator.py --db "$db" status
```

The next command spends inference quota. It sends disassembly to the
configured provider. It defaults to one batch, DeepSeek Flash Low and
150 seconds per prompt. The limit counts batches. Albedo may also send
a title request. Keep the checkout and toolchain unchanged during a run.

```bash
python3 orchestration/runner.py --db "$db" --worker alice --limit 2
```

The runner checks the sandbox before claiming work. It regenerates and
checks the task, starts Albedo in an empty directory with no project MCP
tools, saves the reply and verifies shutdown. Only the compiler and local
scoring steps run in Bubblewrap with network isolation, read-only inputs
and a private output directory. Generated code is never executed. Inspect
the source, repairs and any best/ candidate before accepting results.
Scoring alone gives no approval to integrate.

The runner stops on an error. Check status and the local attempt folder.
A confirmed failure without a complete reply blocks that task. A retained
claim keeps overlapping work paused. If reply.txt exists and the original
runner has stopped, recover by **attempt ID** on the same machine.

```bash
python3 orchestration/runner.py --db "$db" --worker alice --recover 1
```

Recovery checks Albedo and rebuilds locally without a prompt. If scoring
failed, inspect compile.log. If there is no complete reply, verify shutdown
before manual finish as described above. Requeue explicitly to spend
quota again. Use the same database and worker label throughout.

### See the queue and share notes

```bash
python3 orchestration/dashboard.py --db "$db" --port 8080
```

Open http://127.0.0.1:8080/ and refresh for new results. The dashboard
also serves /api/status. It reads an existing local database and has no
write controls. Stop it with Ctrl+C. Keep the service on loopback.

For a research agent, configure a stdio MCP server with the following
command and absolute paths. Initialize the database with coordinator
status first. The server reads newline-delimited JSON-RPC on stdin.

```bash
python3 "$PWD/orchestration/project_mcp.py" --db "$PWD/$db"
```

By default the database opens read-only for lookup_function,
search_knowledge and read_board. Adding `--author alice` also enables
publish_discovery and post_message. This label is local configuration
and provides no authentication. Keep private details out of free text.
The matcher needs no MCP configuration. For a shared database see [the HTTPS bridge](SHARED.md).
