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
