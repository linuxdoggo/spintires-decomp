# Contributor Setup & Workflow Guide (Riley)

This guide covers how the shared decompilation pipeline works and how to either:
1. **Test and merge verified matches** without running any AI workers, or
2. **Run autonomous matching and semantic research** from your own Linux machine against the shared coordinator at `https://sloptires.alice.tf`.

Nothing in this workflow ever pushes directly to `main`. Retail binaries, MSVC9, Albedo sessions, and credentials always stay local on each machine.

---

## How the pieces fit together

```text
  Alice's PC / Riley's PC                        Shared server (sloptires.alice.tf)
  ───────────────────────                        ──────────────────────────────────
  • schedule.py  ──► enqueues unowned batches ──► SQLite queue & claim lock
  • runner.py    ──► claims & compiles offline ──► records scores, review outcomes
  • research.py  ──► investigates RTTI/vtable  ──► stores compact semantic findings
  • publish.py   ──► pushes verified matches   ──► GitHub: automated/verified-matches
```

1. **Matching (`runner.py`)** claims a batch from the coordinator, asks DeepSeek for C++, compiles and verifies exact bytes offline inside Bubblewrap, runs an independent AI reviewer (with bounded repairs if `--repair-rejected` is set), and runs the full `tools/byte_gate.py` check.
2. **Publishing (`publish.py`)** copies verified new matching units/manifests and independently reviewed, non-regressing existing-function improvements onto the shared GitHub branch `automated/verified-matches` (never pushing orchestration scripts or worker history), rebuilds the combined tree, and pushes a fast-forward update.
3. **Semantic research (`research.py`)** runs alongside matching (or standalone) to investigate RTTI, vtables, callers, and field accesses—prioritizing held/rejected functions—and shares compact observations back to the coordinator. Before a matcher uses any shared observation, it rechecks it locally against its own pinned retail binary and ignores unverified model hypotheses.
4. **Dashboard & MCP (`sloptires.alice.tf`)** shows queue state, per-function review outcomes (`committed`, `held`, `rejected`, `miss`), GitHub commit links, token totals, and semantic research reports.

---

## 1. Credentials (private)

Alice will send you three JSON profile files over a private channel:

| File | What it can do |
| --- | --- |
| `riley-reader.json` | Web dashboard login + read-only MCP lookups |
| `riley-research.json` | Semantic research worker (`research.py`) + MCP discovery/board writes |
| `riley.json` | Matching worker (`schedule.py`, `runner.py`, `remote.py`) |

Store them **outside** the repository and lock down permissions (the client tools refuse to run if permissions are too open):

```bash
mkdir -p ~/.config/spin/sloptires
chmod 700 ~/.config/spin/sloptires
# Copy riley.json, riley-research.json, riley-reader.json into ~/.config/spin/sloptires/
chmod 600 ~/.config/spin/sloptires/*.json
```

**Never commit profile files or paste tokens into Git, issues, or chat.**

### Logging into the dashboard

Open `https://sloptires.alice.tf` in your browser and enter HTTP Basic credentials from `riley-reader.json`:
- **Username:** `riley-reader`
- **Password:** the `token` field in `~/.config/spin/sloptires/riley-reader.json`

---

## 2. Testing & merging verified matches (no AI worker required)

All automatically verified matches land on the GitHub branch `automated/verified-matches`. You can inspect them on the dashboard (which links each committed function to its GitHub commit) or compare against `main` on GitHub.

To test a specific revision locally and merge it into `main`:

```bash
git fetch origin
git switch --detach origin/automated/verified-matches
git rev-parse HEAD          # note the exact SHA you are testing
python3 tools/byte_gate.py  # full build + byte verification across all annotated functions
```

Run your normal build/runtime tests on that commit. Once happy with it, merge that tested SHA into `main` using the repository's normal merge workflow (keeping `automated/verified-matches` intact preserves history for future batches).

---

## 3. Running matching & semantic research on your machine

### A. Checkout & local prerequisites (Linux x86_64)

1. Switch to the orchestration branch (or create a worktree for it):
   ```bash
   git fetch origin
   git switch experimental/agent-orchestration
   ```
2. Place the pinned retail binaries (`SpinTires.exe`, `Game.dll`) in `Spintires/`.
3. Install the local matching toolchain (MSVC9, `wibo`, `objdiff-cli`, LLVM) if not already set up:
   ```bash
   bash orchestration/setup-matching.sh /path/to/VCForPython27.msi
   ```
4. Install Bubblewrap (`bwrap`, used by `isolated_score.py` and `review.py` to compile untrusted model output offline), e.g.:
   ```bash
   sudo dnf install bubblewrap   # Fedora (or apt/pacman equivalent)
   ```
   Make sure the local Ghidra analysis exports exist under `analysis/`.
5. Install and sign into `albedo` (OpenCode Go / DeepSeek — see [ALBEDO.md](ALBEDO.md) for setup details), then verify `albedo daemon status` and `albedo models` show `opencode-go/deepseek-v4.1-flash`.
6. Configure your local profile paths and run the health checks via `spin.py`:
   ```bash
   python3 orchestration/spin.py config \
     --worker-profile ~/.config/spin/sloptires/riley.json \
     --research-profile ~/.config/spin/sloptires/riley-research.json \
     --reader-profile ~/.config/spin/sloptires/riley-reader.json \
     --publish true
   python3 orchestration/spin.py doctor
   python3 -m unittest discover -s orchestration
   ```
   (This saves `spintires.workerProfile`, `spintires.researchProfile`, `spintires.readerProfile`, and `spintires.publishVerified` in local `git config`, runs `agents.py doctor` and `agents.py probe albedo`, and checks coordinator reachability without printing tokens.)

### B. Optional: toggling automatic publishing & parallel semantic research

With `spin.py config --publish true` and `--research-profile` set above, `spin.py run` automatically publishes verified matches to `automated/verified-matches` and runs the companion semantic research worker in parallel. You can inspect or change these anytime with `python3 orchestration/spin.py config`, or override on any individual run with `--local-only` or `--no-research`.

### C. Typical day-to-day workflow

1. **Check status** in the terminal (`python3 orchestration/spin.py status`) or on the dashboard (`https://sloptires.alice.tf`) to see queued batches, outcomes, and active claims.
2. **If the queue is empty**, preview and enqueue a new batch of unowned functions with `spin.py enqueue` (step D below).
3. **Run `spin.py run`** with a small `--limit` (e.g. `3`–`4`). It delegates to `runner.py` to claim batches, match & compile offline, run independent AI review (with bounded repair), publish any passing matches to `automated/verified-matches`, and run a semantic research job in parallel.
4. **Check outcomes on the dashboard** (or `spin.py status`):
   - `committed` functions are already pushed to `automated/verified-matches` (linked directly to GitHub).
   - `held` / `rejected` functions are automatically prioritized by `research.py` next and are good targets if you want to inspect or finish them manually.
5. **Test & merge when ready** (section 2 above): fetch `origin/automated/verified-matches`, run `python3 tools/byte_gate.py` + your runtime tests, and merge the tested commit into `main`.

> **Working on manual decomp alongside the bots:** Feel free to keep working on `main` as usual. Before manually claiming a leaf function, check `sloptires.alice.tf` (or MCP `lookup_function`) so you don't duplicate a queued batch. When `publish.py` pushes new matches, it automatically syncs `main` into `automated/verified-matches` before running `byte_gate.py` and stops if there's any conflict.

### D. Common commands

Run all commands from the repository root (`spintires-decomp/`). `spin.py` reads your configured profiles from local `git config` (or accepts `--worker-profile`, `--research-profile`, `--reader-profile` overrides).

**Check queue status & active claims** (no model tokens spent):
```bash
python3 orchestration/spin.py status
```

**Preview & enqueue new batches** (delegates to `schedule.py`; no model tokens spent):
```bash
python3 orchestration/spin.py enqueue --count 12 --batch-size 4 --no-sse2
python3 orchestration/spin.py enqueue --count 12 --batch-size 4 --no-sse2 --enqueue
```

**Run a bounded autonomous matching + review + publish batch** (delegates to `runner.py`; spends model quota; requires a clean checkout):
```bash
python3 orchestration/spin.py run --workers 2 --limit 4
```
- `spin.py run` enables `--skip-rejected`, `--repair-rejected`, and `--auto-commit` by default (pass `--no-auto-commit`, `--local-only`, or `--no-research` to disable).
- `--workers N` (default `1`, up to `4`) runs up to `N` batches concurrently during the matching/compile phase, then feeds all scored outputs into a single combined review, `byte_gate.py`, and GitHub publish pass at the end.
- Each fresh batch reserves its own unique unit name (`exe/match_XXXXXXXX` / `game/match_XXXXXXXX`), so Alice and Riley (and concurrent `--workers`) can match different batches from the same module simultaneously without locking each other out.
- If `spintires.researchProfile` is configured, this also runs 1 semantic research job in parallel (override with `--research-limit N` or `--no-research`).
- If `spintires.publishVerified` is `true`, passing units are rebuilt on `automated/verified-matches`, verified by `byte_gate.py`, pushed to GitHub, and linked on the dashboard.

**Run standalone semantic research** (delegates to `research.py`; 1–10 jobs):
```bash
python3 orchestration/spin.py research --limit 2
```

**Optional: connect your local AI editor/agent to the shared MCP server** (read-only):
```bash
python3 "$PWD/orchestration/project_mcp.py" --remote "$HOME/.config/spin/sloptires/riley-reader.json"
```
(Swap `riley-reader.json` for `riley-research.json` if you want the agent to be able to call `publish_discovery` and `post_message`.)

*(Under the hood, `spin.py` delegates directly to `agents.py`, `schedule.py`, `runner.py`, `research.py`, and `remote.py`, which can still be invoked directly for advanced flags.)*

---

## 4. If a run gets interrupted

Claims never expire automatically—this prevents two machines from double-spending on the same batch.

1. **Inspect any stuck matching or research claims** (prints exact recovery commands):
   ```bash
   python3 orchestration/spin.py recover
   ```
2. **Matching claim stuck:**
   - If a reply was already saved locally, recover and score that attempt without spending more tokens (delegates to `runner.py --recover`, single-worker):
     ```bash
     python3 orchestration/spin.py recover --attempt ATTEMPT_ID
     ```
   - Otherwise, confirm no Albedo session is still running and release that specific claim (delegates to `remote.py block`):
     ```bash
     python3 orchestration/spin.py recover --block ATTEMPT_ID --reason "interrupted"
     ```
3. **Semantic research claim stuck:**
   - If `report.json` was saved locally and only the upload failed (delegates to `research.py --sync`):
     ```bash
     python3 orchestration/spin.py recover --sync JOB_ID
     ```
   - Otherwise, confirm Albedo is idle and release the claim (delegates to `research.py --abandon`):
     ```bash
     python3 orchestration/spin.py recover --abandon JOB_ID
     ```

---

## Deeper documentation

- [SHARED.md](SHARED.md) — server architecture, permissions, backup, and publication details
- [AUTOMATION.md](AUTOMATION.md) — candidate selection, independent review, and repair limits
- [ARCHITECTURE.md](ARCHITECTURE.md) — overall design, semantic reconstruction plan, and module map
