# Experimental worker setup

Run from the repository root with Python 3.10+ on Linux. No additional Python
packages are needed. The commands work independently.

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
