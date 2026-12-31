# A shared queue for Alice and Riley

Both computers ask one server for work. The server keeps SQLite on a
Docker volume. Caddy terminates HTTPS. Your computer runs Albedo, REA
and the compiler. Each runner asks for one batch at a time and stops
at its limit or on an error. Workers can review, commit and publish verified additions automatically. Developers decide what to merge.

Only manifests, worker labels, claim receipts, results, usage summaries,
board messages and discoveries need to travel to the coordinator. Keep
sensitive details out of text fields. Albedo sessions, compiler outputs,
retail binaries, prompt files and replies stay on the worker. As in local
mode, a paid prompt includes disassembly sent to the configured model provider.

## Server setup

Run these commands from the orchestration directory on the Docker host.
Use a dedicated hostname and replace the example origin. Keep data/ private.
Generate credentials once. The command refuses to overwrite an existing
directory. The Docker build context uses an allowlist.

```sh
mkdir -p data
python3 accounts.py data/keys https://matching.example.org alice riley
docker compose up -d --build
curl -i http://127.0.0.1:8780/
```

Expect HTTP 401 without credentials. Compose publishes the application
only on IPv4 loopback. The server key file is mounted read-only and
privately relabeled for SELinux. Its parent directory is mode 0700.
Keep that directory private even when backing it up. The service runs
as UID 10001 and needs read access to that file and write access to /state.

For Caddy on the host, add a site like this and validate before reloading.

```caddyfile
matching.example.org {
    reverse_proxy 127.0.0.1:8780
}
```

If Caddy runs in Docker, attach both services to the same private Docker
network and use `coordinator:8080` as the upstream. Remove the published
port in that setup. Check Caddy's connectivity and SELinux policy on the
target host. Use HTTPS for clients. No Cloudflare or Tailscale dependency.

### Who can do what

Give each person only their own three profile files through a private
channel. Never distribute server-keys.json. Store profiles outside the
checkout in a private directory such as ~/.config/spin and set mode 0600.
Treat each profile as a password. The service derives identity from the
token. The name and role in a client profile are hints for local tools.

| Example profile | Access |
| --- | --- |
| alice-reader.json | Dashboard and read-only research tools |
| alice-research.json | Research reads, new discoveries and board posts |
| alice.json | Enqueue, claim, finish own attempts, requeue reviewed or blocked tasks, research reads |

Open the site and use the reader profile's name and token as the HTTP
Basic username and password. Only readers can log into the dashboard.
CLI and MCP requests use bearer tokens. Avoid putting tokens in URLs,
command arguments, Git or agent prompts. For rotation replace the affected
token in the server file and corresponding profile, then recreate the
container. Preserve account names for outstanding claims.

## On either workstation

Run from the repo root. Both machines need the same revision and local
matching prerequisites. Start with one shared batch. Preparing and
enqueuing it uses no inference. Choose unowned addresses.

```sh
profile="$HOME/.config/spin/alice.json"
python3 orchestration/fresh.py SpinTires.exe 5b7270 5bbee0 5bc7a0 --no-sse2 --remote "$profile"
python3 orchestration/remote.py "$profile" active
```

The following command can spend quota. Run it on either machine using
that machine's worker profile. An empty or conflicting queue exits promptly.
Each fresh batch reserves a unique unit name derived from its lowest target VA
(`exe/match_XXXXXXXX` or `game/match_XXXXXXXX`), so Alice and Riley can match
different batches from the same module simultaneously. One worker identity can
hold up to 4 concurrent claims by passing `--workers N` (`1`–`4`, default `1`);
all scored outputs still go through a single combined review, byte gate, and
publication pass at the end.

```sh
python3 orchestration/runner.py --remote "$profile" --limit 2 --workers 2
```

For research, configure the local stdio MCP server with absolute paths.
It handles MCP negotiation locally and forwards tool calls over HTTPS.
Use the research profile only when posting is intended. Matching turns
continue without MCP access.

```sh
python3 "$PWD/orchestration/project_mcp.py" --remote "$HOME/.config/spin/alice-reader.json"
```

### Parallel semantic research

The coordinator tracks semantic research jobs separately from matching claims,
so a research worker can investigate functions while matchers run. Held and
rejected functions are prioritized first.

```sh
python3 orchestration/research.py --remote "$HOME/.config/spin/alice-research.json" --limit 1
```

To run semantic research automatically alongside a shared matching run, pass
`--research-profile` (and optional `--research-limit 1–10`) to `runner.py`, or
configure a local default for `--auto-commit` runs:

```sh
git config --local spintires.researchProfile "$HOME/.config/spin/sloptires/alice-research.json"
```

Pass `--no-research` to skip the configured companion worker for a single run.
Before including shared observations in a matching prompt, the worker locally
rechecks every observation against its own pinned retail binary and omits
unverified model hypotheses. Dashboard and MCP `lookup_function` expose both
the observations and the labeled unverified hypothesis.

If a research submission is interrupted after completing locally, retry without
new inference via `--sync JOB_ID`, or release an abandoned active claim after
confirming Albedo is idle via `--abandon JOB_ID`. Startup migrates schema
version 4 to 5 while preserving existing attempts and outcomes.

### Function reviews

After upgrading the server, run a worker with independent review enabled.
This example spends model quota and requires a clean checkout.

```sh
python3 orchestration/runner.py --remote "$profile" --limit 4 --workers 2 --skip-rejected --repair-rejected --auto-commit
```

The runner submits scores first. Once review finishes, it reports one
decision per original address, including any successful rework. The dashboard
shows the latest attempt for each function and tracks review and repair
tokens separately. Look up an address with MCP `lookup_function` for its
attempt history. A scored batch retains the queue state `review` even after
the worker reports its decisions.

| Decision | Meaning |
| --- | --- |
| miss | The score failed at least one exactness check. |
| held | Screening, a conflict or unresolved uncertainty needs investigation. |
| rejected | The reviewer objected to the implementation. |
| accepted | Review passed. Check the separate full gate result before integration. |
| committed | The worker reports a successful full gate and a commit on its local branch. |

The server checks worker ownership, attempt freshness, score identity,
address coverage and consistent fields. It trusts workers to run the build
and review. Only short reason categories, symbols, gate status, patch digest,
branch, commit and aggregate usage accompany the scores. Full reviewer text
and patches stay local. Riley needs the Git branch separately to use the code.
A local commit does not imply a push or merge.

If reporting is interrupted, retry from the printed review directory.
The worker saves `outcomes.json` before sending. Replaying the same records
is safe and uses no model quota. Each attempt accepts one immutable report.
For a new review, requeue the task and claim a new attempt.

```sh
python3 orchestration/report_outcomes.py decomp/build/review-EXAMPLE --remote "$profile"
```

For older directories without attempt.json, append `--attempts 1 3`
using the actual attempt IDs in original input order. For local queues use
`--db PATH --worker NAME` instead of `--remote`. Standalone review commands
do not contact a server automatically. Back up the SQLite volume before
upgrading. Startup migrates versions 2 and 3 to 4 while preserving existing attempts.

### GitHub publication

The shared branch is [automated/verified-matches](https://github.com/linuxdoggo/spintires-decomp/tree/automated/verified-matches).
Workers use their own GitHub permissions for the push. The coordinator
does not need repository credentials. Set this once per worker checkout
to publish automatically with `runner.py --remote … --auto-commit`.

```sh
git config --local spintires.publishVerified true
```

Use `--local-only` to skip publication for a run or set the config to
`false` to disable the default. For a single publishing run use
`runner.py --publish`, which also enables independent review, the full
gate and local commits. Offline review and scheduler commands stay local.

The publisher copies reviewed new matching translation units and their unit
JSON files onto the latest shared branch. With publishing enabled,
`spin.py improve` also submits applied body-only edits to existing units.
The publisher rebuilds the combined tree in an offline sandbox. New units
need raw byte exactness; existing edits may be partial but every edited
function must score higher and no function in its unit may regress versus
a fresh shared-base build. Publication requires independent review and a
passing full byte gate. Conflicts or concurrent changes stop publication.
To check a saved improvement without pushing or running review, use
`python3 orchestration/publish.py --improvement decomp/build/improve-…`.
Add `--push` to run independent review and publish.
The push targets only the shared branch and never force-pushes. Local
branches retain the original commits. The dashboard links to the new
GitHub commits after the worker confirms publication.

To retry an interrupted push without new inference, use the saved review
directory. Omit `--push` for a dry run. The second command syncs commit
links for shared attempts and is safe to repeat.

```sh
python3 orchestration/publish.py --push "$review_directory"
python3 orchestration/report_outcomes.py "$review_directory" --remote "$profile"
```

#### Testing and merging

Record the exact revision before testing. The branch may advance while a
build is running. In a clean checkout with local build prerequisites, run the following.

```sh
git fetch origin
git switch --detach origin/automated/verified-matches
git rev-parse HEAD
python3 tools/byte_gate.py
```

Run the usual build and runtime tests. Merge the tested commit into main
using the repository's normal process. If main or the proposed merge
changes, test the resulting tree before merging. Keeping the shared branch
and using a regular merge preserves the history for future batches.

### Interrupted work

1. Stop the original runner and check its Albedo session. Run
   `python3 orchestration/remote.py "$profile" active` and inspect the dashboard.
   A missing active claim may mean the server accepted a result before
   the connection dropped. Check the attempt before doing anything else.
2. Keep the profile's adjacent .attempts directory and the local build
   folder. If a complete reply exists, run
   `python3 orchestration/runner.py --remote "$profile" --recover ATTEMPT_ID`
   on the original machine and revision. This recompiles without inference.
3. If there is no usable reply, first verify no worker is still running.
   Then use `python3 orchestration/remote.py "$profile" block ATTEMPT_ID --stopped --reason "explanation"`.
   This also handles a lost claim response before the runner started.
4. An explicit `python3 orchestration/remote.py "$profile" requeue TASK_ID`
   authorizes another attempt on a future run. Claims never expire automatically.

For a consistent backup use SQLite's backup API inside the container.
Copy the snapshot off the host and protect the server keys separately.

```sh
docker compose exec -T coordinator python -c 'import sqlite3; sqlite3.connect("/state/shared.sqlite").backup(sqlite3.connect("/tmp/backup.sqlite"))'
docker compose cp coordinator:/tmp/backup.sqlite ./data/backup.sqlite
```

Use `docker compose down` to stop without deleting the database volume.
Keep the Compose project name stable across upgrades. Restore only with
workers stopped and reconcile outstanding attempts before starting them.

## Local validation

Two profiles shared a disposable Compose deployment with rootless Podman,
Waitress, SQLite and Caddy using a temporary local CA. Tests exercised
authentication, simultaneous claims, wrong-owner rejection, cross-user
MCP reads and writes, service restart and a failed submission followed by
an idempotent retry. Replaying the [two saved batches](benchmarks/local-queue.md)
through the real isolated compiler reproduced 85 raw-exact bytes and the
original usage totals without calling a model. The replay used saved replies
and usage, so it is not an independent matching benchmark.

Docker Engine on AlmaLinux, the production reverse proxy, SELinux labels
on that host and Riley's actual workstation still need deployment checks.
