# Albedo capability audit

Local audit on 2026-12-30. The installed Nix package was labelled 1.0.0,
the ACP adapter identified itself as dev, and the running daemon reported
protocol 5 and ACP attachment capability 3. Treat this as a snapshot.
The older local Albedo checkout described protocol 3 and lacked HTTP MCP
in ACP. Use the installed client's contract and a live probe after upgrades.

## The setup to explain to a collaborator

Each computer runs its own Albedo, Python runner and matching tools. The
runner asks for work, gives Albedo one bounded prompt, then checks the
answer locally. A shared coordinator can later hand out tasks and store
short research notes. Albedo Web already provides the conversation viewer.

| Responsibility | Owner |
| --- | --- |
| Provider login, model choice, sessions, transcripts | Each person's Albedo |
| Task context, local builds, verification, stop checks | Python runner on that computer |
| Cross-machine claims, review status, targeted notes | [Shared project coordinator](SHARED.md) |
| Reviewed discoveries and accepted source | Project Git history |

Start with a local queue. A second computer only needs access to a shared
coordinator when the two machines draw from the same pool. Keep daemon
credentials, provider accounts, game files and full transcripts local.
The project server does not need an Albedo installation or operator access.

## What worked

**Web visibility.** All four completed ACP sessions from the
[20-function run](benchmarks/deepseek-flash-sweep.md) appeared in the
daemon response for the web client's default filter. All four had readable
history. Searching by full session ID returned just the intended session
in a spot check. The installed client supports ACP session panes. Its
navigation uses browser state and window-specific popouts. We found no
supported permanent per-session URL. Offer a copy-ID button and let the
operator paste the ID into Albedo Web's session filter. This was checked
against the client source and daemon responses, without a visual UI test.
An empty probe session can be hidden by the default filter.

**Control.** An empty ACP session was created, found with session/list,
disconnected and resumed from a new ACP process with the same workspace
and MCP settings. The adapter advertised model, effort, context window and
compaction strategy selectors. The installed API gives ACP one writer.
Keep the runner responsible for input and cancellation. The CLI can send
prompts to ordinary sessions, but do not assume it can inject prompts into
ACP workers. A closed connection alone is insufficient proof of cancellation.
Keep the [existing stop verification](README.md#stopping-and-measuring-a-turn).

**Usage.** The protocol 5 daemon exposes these read operations. Paths are
relative to the local daemon. Its API requires operator credentials.

| Request | What we verified |
| --- | --- |
| `GET /sessions?children=false&empty=false&limit=200` | Completed ACP sessions are listed. The search parameter accepts a full ID. |
| `GET /sessions/{id}` | Status, model settings and ACP attachment information |
| `GET /sessions/{id}/history` | Saved conversation entries |
| `GET /sessions/{id}/requests` | Per-request provider measurements, including title generation |
| `GET /usage?days=1` | Aggregate usage response |

For the four sessions, observed prompt, completion, cached and reasoning
counts agreed with all eight saved request records. Sum observed prompt
and completion when both are known. The total field was unset. Matching
used 126,511 tokens and titles brought that to 130,238. Cached and
reasoning counts are already included. Keep unknown measurements unknown.
The request response did not contain the counted USD estimates used in our
reports. Keep [the existing reader](albedo_usage.py) for now. If the runner
moves to the API, follow pagination and test cancellation gaps first.

**Personas.** In an isolated Albedo home, a workspace file at
`.albedo/personas/trial.md` with Markdown instructions and name and
description frontmatter imported with `albedo personas reload`. A second
reload reported no change. Export and import into a second workspace
worked. Persona selection was absent from the ACP config selectors.
Our matching sessions start in empty temporary directories. Keep their
short instructions in Python. A repo persona could help an interactive
researcher later.

**Research tools.** A temporary stdio server and a loopback HTTP server
both completed MCP initialization and tool discovery through ACP. The
session resumed with both configurations. No model used a tool. This
was repeated with the project's read-only stdio adapter. A real ACP
session sent `server/discover`, `initialize`, `notifications/initialized`
and `tools/list`. Actual lookup calls were tested with a local protocol client.
The matching path continues to pass an empty server list and aborts on
unexpected tool calls. No MCP service is needed to put notes in a prompt.

## Where the project still needs its own state

**Work list and messaging.** In an isolated home, the work extension
created an open item, accepted an update to active and rejected a stale
update with HTTP 412. A different workspace saw zero items. This is useful
for a local checklist. We found no tested way to reserve a module/address
and overlapping files across independent daemons through it. The mail
queue endpoint returned 404 for one previous ACP trial even though the
session and its history were readable. We did not test message delivery.
Start the project board as tagged notes in the coordinator database.
Include relevant notes at the next task boundary. Avoid background chat
and mirroring every task into Albedo.

**Machine features.** Two disposable homes paired using the local-only
relay setting, recognized each other and returned an empty remote session
list. No real machines were joined. Replication, handoff and failover
were assessed from CLI help only. Replication shares saved session content,
handoff can publish Git changes, and failover requires three paired machines
and prepared standby workspaces. None is needed for two independent runners.

## Local checks

```bash
albedo daemon status
albedo web status
albedo personas list
python3 orchestration/agents.py probe albedo
```

The probe can leave an empty session. To open a private browser client on
a machine where it is stopped, use `albedo web --local`. Treat sign-in
links as private. On this machine the gateway and daemon were already
running. The audit left them in place. No inference prompts were submitted.

## Evidence and limits

The checks used the installed CLI help, the Nix build inputs for the
web client and OpenAPI schema, local protocol responses and the existing
benchmark records. No remote deployment, provider login, live failover,
cross-network access or model-driven research was tested.
