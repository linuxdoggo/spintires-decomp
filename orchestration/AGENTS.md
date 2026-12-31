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
- **`automated/verified-matches`**: automated output branch for verified new match units/manifests and verified function-body improvements to existing sources. Orchestration code never lives here.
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
- **Route by target:** Use `enqueue` / `run` for fresh unowned functions and `improve` for already-annotated functions below. Do not spawn ad hoc Albedo child sessions for routine batches.
- **Common `spin.py run` flags:** `--local-only` (suppress configured GitHub publication), `--no-research` (skip companion research worker), `--no-auto-commit` (skip local branch commit/publish), `--effort low|high` (Albedo reasoning effort), `--timeout SECONDS` (per-prompt timeout).
- **Enqueue batching:** `enqueue --count N --batch-size B` groups candidates by proximity, so it can produce more than `N/B` batches when candidates are spread across distant addresses.

**Budget discipline:** Always use small, explicit bounds (`--limit`, `--workers 1..4`, `--research-limit 1..10`). **Never** run unbounded loops, cron/daemon retries, or unattended infinite polling against inference endpoints.

## Improving existing functions

Use `spin.py improve` (the front door for `improve.py`) for requests such as “improve three low-match functions.” It reads `decomp/build/report.json` and ranks eligible functions lowest-score first. If the report is missing or stale, refresh it with `python3 tools/decomp_build.py`. Preview before starting inference; preview does not edit sources or make model calls.

```bash
# Try at most three functions, one per unit
python3 orchestration/spin.py improve --preview --limit 3 --batch-size 1
python3 orchestration/spin.py improve --workers 2 --limit 3 --batch-size 1 --no-refine

# Try one specific function and keep the result as a patch for inspection
python3 orchestration/spin.py improve --unit exe/exe_az --symbol '<mangled symbol>' --limit 1 --patch-only
```

- **Bound the work:** `--limit` counts unit batches, not functions; `--batch-size` caps functions per unit (1–4). `--workers` caps concurrency (1–4). For an explicit function count, check the preview and choose bounds that stay within the request. The workflow tries offline permutations first, then uses a bounded tool-less DeepSeek Flash proposal if needed. `--no-refine` disables the optional second proposal turn, which is enabled by default.
- **Choose the output:** A strict score gain with no unit regressions can be applied locally after sandboxed compilation and static screening. This is not a guarantee of byte-exactness or semantic correctness. Use `--patch-only` to inspect the patch first, `--ai-review` to request a separate review before applying, and `--gate` to run the full byte gate after local application. Results and any patch are saved under `decomp/build/improve-*/`. With `spintires.publishVerified=true`, applied improvements (including partial gains) go through `publish.py`. It independently reviews the edits, runs the full gate on the combined shared tree, and requires every changed function to score higher with no regressions anywhere in its unit against a fresh shared-base build. Only the reviewed source changes reach `automated/verified-matches`; the local branch is not committed. Use `--local-only` to apply without publishing. `--patch-only` never auto-publishes.
- **Respect scope:** Dirty source files are skipped by default; do not opt in with `--allow-dirty` without approval. Use `tools/decomp_build.py --unit <unit>` or `--diff-text <unit> '<mangled symbol>'` for local diagnosis. If the target needs signature, layout, or cross-file changes, or the preview cannot honor the request, report that and ask before switching workflows. Do not substitute fresh queue work or interactive agents.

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
