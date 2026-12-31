# Orchestration Agent Guide

High-signal reference for AI agents operating or modifying `orchestration/` on `experimental/agent-orchestration`.

## Architecture Overview

```text
  Local Worker (Alice / Riley)                     Shared Coordinator (https://sloptires.alice.tf)
  ────────────────────────────                     ───────────────────────────────────────────────
  • Retail binaries, MSVC9, wibo, objdiff,         • SQLite queue, claim locks, review outcomes,
    Ghidra exports, Albedo sessions, credentials     token accounting, notes, semantic facts
  • Compiles & verifies untrusted C++ offline      • Serves web dashboard (/ & /api/status),
    inside Bubblewrap (network-isolated)             worker/research JSON RPC (/v1/*), and MCP
  • Pushes ONLY verified match files to GitHub:
      automated/verified-matches  ──(human test + merge)──►  main
```

- **Local worker**: owns all inference (`albedo`), compilation (MSVC9 + `wibo`), byte verification (`objdiff-cli` + `tools/byte_gate.py`), and GitHub publishing.
- **Shared coordinator (`sloptires.alice.tf`)**: thin authenticated HTTP service (`shared.py`) backed by SQLite. Never compiles code, never holds retail binaries or Albedo sessions, and never pushes to GitHub.
- **`automated/verified-matches`**: automated output branch containing *only* verified `decomp/src/.../match_*.cpp` and `decomp/units.d/match_*.json` files. Orchestration code never lives here.
- **`main`**: human-curated branch. Automation never pushes directly to `main`.

## Module Map

| File | Responsibility |
| --- | --- |
| `spin.py` | Front-door CLI (`config`, `doctor`, `status`, `enqueue`, `run`, `improve`, `research`, `recover`) delegating to the scripts below |
| `improve.py` | Local bounded single-turn DeepSeek Flash pipeline for improving already-implemented non-100% functions in `decomp/src/` |
| `agents.py` | Local preflight (`doctor`), ACP client probe (`probe albedo`), and address context lookup |
| `selector.py` / `schedule.py` | Offline candidate ranking, overlap exclusion, and batch planning/enqueueing |
| `fresh.py` / `batch.py` / `worker.py` / `albedo_usage.py` | Prompt preparation, single-turn proposal & body-span parsing, bounded Albedo ACP execution + confirmed shutdown, token accounting |
| `isolated_score.py` / `repair.py` / `permute.py` / `diagnose.py` | Bubblewrap-sandboxed MSVC9 compilation, symbol repair, local permutations, and triage |
| `runner.py` | Bounded worker loop (`--workers 1..4`, `--limit N`), crash recovery (`--recover`), companion research |
| `review.py` / `quality.py` / `critic.py` / `feedback.py` | Exact-subset extraction, static quality screening, independent AI review, bounded feedback repair |
| `integration.py` / `publish.py` / `report_outcomes.py` | Local branch commit, `automated/verified-matches` sync/gate/push, GitHub SHA reporting |
| `semantic.py` / `research.py` | Offline RTTI/vtable/caller/field evidence extraction and bounded semantic research worker |
| `remote.py` | HTTPS client for `/v1/*` coordinator RPC (enforces `chmod 600` profiles, no redirects) |
| `coordinator.py` / `notes.py` / `outcomes.py` / `knowledge.py` | SQLite state machine for tasks/attempts, board/discoveries, review outcomes, semantic facts |
| `shared.py` / `dashboard.py` / `dashboard.html` / `project_mcp.py` | Authenticated coordinator server, web dashboard & `/api/status`, and MCP tool bridge |

## Operating the Pipeline (`spin.py`)

Run from the repository root (`spintires-decomp/`). Profile paths are stored in local `git config` (`spintires.workerProfile`, `spintires.researchProfile`, `spintires.readerProfile`, `spintires.publishVerified`):

```bash
python3 orchestration/spin.py config                              # inspect local profile config
python3 orchestration/spin.py doctor                              # preflight + coordinator reachability
python3 orchestration/spin.py status                              # queue counts, outcomes, active claims (-v lists tasks)
python3 orchestration/spin.py enqueue                             # preview batches (auto-detects x87 vs SSE2; no tokens spent)
python3 orchestration/spin.py enqueue --enqueue                   # reserve batches on coordinator (add --no-sse2 / --sse2 to override)
python3 orchestration/spin.py run --workers 2 --limit 4           # bounded match + review + publish (fresh functions)
python3 orchestration/spin.py improve --preview --limit 3         # preview existing low-match candidates (0 tokens)
python3 orchestration/spin.py improve --workers 2 --limit 3       # bounded single-turn improvement of existing functions
python3 orchestration/spin.py research --limit 2                  # bounded semantic research
python3 orchestration/spin.py recover                             # inspect stuck claims & recovery cmds
```

- **GitHub CLI first:** Use `gh` for GitHub operations it supports, including PRs, reviews, issues, and remote checks. `gh` cannot upload an existing local commit, so the verified-match publisher uses Git transport for that step.
- **Verified matches:** Keep automatic publishing enabled for collaboration (`spin.py config --publish true`). Normal runs use `publish.py` through the runner to publish only independently reviewed, byte-gated matches to `automated/verified-matches`. Use `--local-only` only when asked to skip publication. Do not recreate gated commits via the GitHub API or push directly to `main`.
- **Use `spin.py` for routine matching & low-match batches:** Treat requests such as “improve N low-match functions” as requests for `python3 orchestration/spin.py improve` (existing non-100% functions in `decomp/src/`, ranked lowest-first by default, applying verified non-regressing wins via Bubblewrap-sandboxed single-turn DeepSeek Flash proposals). Use `spin.py enqueue` / `spin.py run` for fresh unmatched retail functions from the coordinator queue. Do not call `agents.self.spawn()` for routine batches unless the user explicitly requests manual parallel agents. If the pipeline cannot target the requested functions or honor the requested scope, ask before switching workflows.
- **Common `spin.py run` flags:** `--local-only` (suppress configured GitHub publication), `--no-research` (skip companion research worker), `--no-auto-commit` (skip local branch commit/publish), `--effort low|high` (Albedo reasoning effort), `--timeout SECONDS` (per-prompt timeout).
- **Enqueue batching:** `enqueue --count N --batch-size B` groups candidates by proximity, so it can produce more than `N/B` batches when candidates are spread across distant addresses.

**Budget discipline:** Always use small, explicit bounds (`--limit`, `--workers 1..4`, `--research-limit 1..10`). **Never** run unbounded loops, cron/daemon retries, or unattended infinite polling against inference endpoints.

## Strict Boundaries & Invariants

1. **Never commit secrets or local artifacts:** Never commit profile JSONs (`~/.config/spin/...`), API tokens, SQLite databases (`orchestration/data/`), retail binaries (`Spintires/`), MSVC9/toolchains (`.tools/`), or build outputs (`decomp/build/`). Never print tokens or profile file contents in logs or CLI output.
2. **Never push directly to `main`:** Verified matches publish only to `automated/verified-matches` via `publish.py` after passing `tools/byte_gate.py`. Orchestration changes stay on `experimental/agent-orchestration` until reviewed.
3. **Never inject unverified model hypotheses into matcher prompts:** `research.context()` must only pass facts locally rechecked against the pinned retail binary; model-authored hypotheses/questions remain advisory for human/research review only.
4. **Keep `project_mcp.py` read/notes-only on the public server:** On `shared.py`, MCP tools expose only read lookups (`lookup_function`, `search_knowledge`, `read_board`) for `reader` accounts and note/discovery writes (`publish_discovery`, `post_message`) for `research` accounts—never shell execution, file writes, or queue mutations.
5. **Claims never auto-expire:** Interrupted claims stay active until explicitly recovered (`spin.py recover --attempt ID` / `--sync JOB`) or released after confirming Albedo is idle (`--block ID --reason ...` / `--abandon JOB`).

## Verification & Deployment

Run the full offline orchestration test suite before committing:

```bash
python3 -m unittest discover -s orchestration
```

**Server container files (`orchestration/Dockerfile`):**
The deployed coordinator image on `sloptires.alice.tf` packages exactly these 8 files:
- `knowledge.py`
- `outcomes.py`
- `coordinator.py`
- `notes.py`
- `dashboard.py`
- `dashboard.html`
- `project_mcp.py`
- `shared.py`

Changes to any of these 8 files require rebuilding/redeploying the container via the `electrical-fire` infrastructure repo (do not modify `electrical-fire` unless explicitly tasked). Client-only scripts (`spin.py`, `runner.py`, `schedule.py`, `research.py`, `review.py`, `publish.py`, etc.) take effect locally without a server rebuild.
