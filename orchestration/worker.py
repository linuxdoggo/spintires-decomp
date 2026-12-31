"""One bounded Albedo ACP turn. The daemon owns the turn after submission."""
import argparse
import json
from pathlib import Path
import signal
import sqlite3
import subprocess
import sys
import time

from agents import rpc

MODEL = "opencode-go/deepseek-v4.1-flash"
DB = Path.home() / ".albedo/albedo.sqlite"


def account(session):
    db = sqlite3.connect(DB.as_uri() + "?mode=ro", uri=True, timeout=1)
    try:
        return db.execute(
            "SELECT count(*), max(started_ms), max(finished_ms) "
            "FROM provider_requests WHERE session = ?", (session,)
        ).fetchone()
    finally:
        db.close()


def idle(session):
    data = subprocess.check_output(["albedo", "sessions", "--json"], timeout=4)
    for entry in json.loads(data):
        if entry["id"] == session:
            status = entry["Status"]
            return (status.get("Idle") is True and status.get("Running") is False
                    and not status.get("RunningJobs") and not status.get("KernelJobs"))
    return False


def stop(session, proc):
    # Keep the adapter open while interrupting the daemon independently.
    try:
        subprocess.run(["albedo", "stop", session], timeout=4, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL)
    except (OSError, subprocess.TimeoutExpired):
        pass
    if proc.poll() is None:
        try:
            send(proc, dict(jsonrpc="2.0", method="session/cancel", params=dict(sessionId=session)))
        except OSError:
            pass


def settle(session, proc, cancelled, quiet=4, limit=35):
    deadline = time.monotonic() + limit
    stable = None
    last = None
    if cancelled:
        stop(session, proc)
    while time.monotonic() < deadline:
        try:
            if idle(session):
                counts = account(session)
                if counts != last or stable is None:
                    stable, last = time.monotonic(), counts
                elif time.monotonic() - stable >= quiet:
                    return counts[0]
            else:
                stable = None
                stop(session, proc)
        except (OSError, subprocess.SubprocessError, sqlite3.Error, ValueError, KeyError):
            stable = None
            stop(session, proc)
        time.sleep(1)
    raise RuntimeError(f"Stop unconfirmed for {session}. Check albedo sessions and albedo stop {session}")


def send(proc, data):
    proc.stdin.write((json.dumps(data) + "\n").encode())
    proc.stdin.flush()


def run(cwd, effort, prompt, timeout, model=MODEL, *, reply=None, on_ready=None, on_complete=None, on_idle=None, label=""):
    with subprocess.Popen(["albedo", "acp"], cwd=cwd, stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, stderr=subprocess.DEVNULL) as proc:
        def event(msg):
            if msg["method"] == "session/request_permission":
                send(proc, dict(jsonrpc="2.0", id=msg["id"], result={"outcome": {"outcome": "cancelled"}}))
            update = msg.get("params", {}).get("update", {})
            if reply is not None and update.get("sessionUpdate") == "tool_call":
                raise RuntimeError("Unexpected tool call during a proposal-only turn")
            if update.get("sessionUpdate") == "agent_message_chunk":
                text = update["content"].get("text", "")
                if reply is None:
                    print(text, end="", flush=True)
                else:
                    reply.write(text)

        try:
            rpc(proc, 1, "initialize", {"protocolVersion": 1, "clientCapabilities": {}})
            session = rpc(proc, 2, "session/new", {"cwd": str(cwd), "mcpServers": []})["sessionId"]
            tag = f"[{label}] " if label else ""
            print(f"{tag}session={session} model={model} effort={effort}", file=sys.stderr, flush=True)
            for i, (key, value) in enumerate([("model", model), ("effort", effort)], 3):
                options = rpc(proc, i, "session/set_config_option",
                              dict(sessionId=session, configId=key, value=value))
                selected = {c["id"]: c.get("currentValue") for c in options["configOptions"]}
            if selected.get("model") != model or selected.get("effort") != effort:
                raise RuntimeError("Model or effort selection failed")
            account(session)
            if not idle(session):
                raise RuntimeError("Cannot verify idle state for new session")
            if on_ready:
                on_ready(session)
            start = time.monotonic()
            complete = False
            try:
                result = rpc(proc, 5, "session/prompt", dict(sessionId=session,
                             prompt=[dict(type="text", text=prompt)]), timeout, event)
                complete = result.get("stopReason") == "end_turn"
                if not complete:
                    raise RuntimeError(f"Unexpected stop reason {result.get('stopReason')}")
                if on_complete:
                    on_complete()
            finally:
                elapsed = time.monotonic() - start
                print(f"{tag}elapsed={elapsed:.2f} complete={complete}", file=sys.stderr, flush=True)
                count = settle(session, proc, not complete)
                if on_idle:
                    on_idle(session)
                print(f"{tag}verified idle session={session} requests={count}", file=sys.stderr, flush=True)
            return session
        finally:
            try:
                proc.stdin.close()
                proc.wait(timeout=4)
            except (OSError, subprocess.TimeoutExpired):
                proc.kill()


def interrupted(signum, frame):
    raise KeyboardInterrupt


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cwd", type=Path, required=True)
    parser.add_argument("--effort", choices=["low", "high", "max"], required=True)
    parser.add_argument("--timeout", type=int, required=True)
    parser.add_argument("prompt", type=Path)
    args = parser.parse_args()
    if args.timeout <= 0:
        parser.error("timeout must be positive")
    signal.signal(signal.SIGTERM, interrupted)
    try:
        run(args.cwd.resolve(), args.effort, args.prompt.read_text(), args.timeout)
    except TimeoutError as exc:
        sys.exit(f"Timeout: {exc}")
