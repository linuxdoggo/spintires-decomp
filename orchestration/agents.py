"""Local preflight and focused task context for the matching project."""
import argparse
import json
import os
from pathlib import Path
import selectors
import shutil
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import byte_gate
import decomp_build

CLIENTS = ("albedo", "agy", "opencode")


def diagnostic(error):
    # Avoid logging arbitrary provider output or account information.
    if error.get("message") == "Authentication required":
        return "authentication required"
    if (error.get("data") or {}) == {"reason": "daemon_incompatible"}:
        return "client and daemon protocols differ (check albedo daemon status)"
    return f"RPC {error.get('code')}"


def rpc(proc, number, method, params, timeout=30, on_event=None):
    request = dict(jsonrpc="2.0", id=number, method=method, params=params)
    proc.stdin.write((json.dumps(request) + "\n").encode())
    proc.stdin.flush()
    deadline = time.monotonic() + timeout
    pending = b""
    with selectors.DefaultSelector() as selector:
        selector.register(proc.stdout, selectors.EVENT_READ)
        while time.monotonic() < deadline:
            if not selector.select(max(0, deadline - time.monotonic())):
                break
            block = os.read(proc.stdout.fileno(), 65536)
            if not block:
                raise RuntimeError("ACP process closed the connection")
            pending += block
            while b"\n" in pending:
                line, pending = pending.split(b"\n", 1)
                msg = json.loads(line)
                if "method" in msg:
                    if on_event:
                        on_event(msg)
                    continue
                if msg.get("id") != number:
                    continue
                if "error" in msg:
                    raise RuntimeError(f"{method} failed ({diagnostic(msg['error'])})")
                return msg["result"]
    raise TimeoutError(f"{method} timed out")


def probe(client):
    # No project configuration, MCP servers supplied by us, or model prompts.
    with tempfile.TemporaryDirectory() as cwd, subprocess.Popen(
        [client, "acp"], cwd=cwd, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
        stderr=subprocess.DEVNULL,
    ) as proc:
        try:
            hello = rpc(proc, 1, "initialize", {"protocolVersion": 1, "clientCapabilities": {}})
            if hello.get("protocolVersion") != 1:
                raise RuntimeError("unsupported ACP version")
            session = rpc(proc, 2, "session/new", {"cwd": cwd, "mcpServers": []})
            if not session.get("sessionId"):
                raise RuntimeError("missing session ID")
            print(f"OK   {client} ACP handshake and empty session")
        finally:
            proc.stdin.close()
            try:
                proc.wait(timeout=3)
            except subprocess.TimeoutExpired:
                proc.kill()


def doctor():
    errors = []
    byte_gate.check_hash_contract(errors)
    if not errors:
        print("OK   both retail hashes")
    try:
        if decomp_build.detect_compiler()[0] != "msvc9":
            errors.append("compiler fallback is not MSVC9")
    except FileNotFoundError:
        errors.append("MSVC9 missing (.tools/msvc9 or MSVC9_DIR)")
    for tool in (decomp_build.WIBO, decomp_build.OBJDIFF_CLI):
        if not tool.is_file() or not os.access(tool, os.X_OK):
            errors.append(f"missing executable {tool.relative_to(ROOT)}")
    for error in errors:
        print("FAIL", error)
    for client in CLIENTS:
        print("PATH", client, "found" if shutil.which(client) else "missing")
    for path in [".tools/rea/node_modules/.bin/rea",
                 *(f"analysis/{m}/original.gpr" for m in byte_gate.PINNED)]:
        print("FILE", path, "found" if (ROOT / path).exists() else "missing")
    if not errors:
        print("OK   matching prerequisites located")
    return int(bool(errors))


def context(module, va):
    if not 0 <= va <= 0xffffffff:
        raise ValueError("expected a 32-bit virtual address")
    key = f"0x{va:08x}"
    scores = json.loads(byte_gate.BASELINE_PATH.read_text())[module]
    owners = []
    for unit in decomp_build.load_units():
        if unit["module"] != module:
            continue
        src = byte_gate.DECOMP_DIR / unit["source"]
        for entry in decomp_build.parse_annotations(src, module):
            if int(entry["address"], 16) == va:
                owners.append(dict(unit=unit["name"], source=str(src.relative_to(ROOT)),
                                   symbol=entry["symbol"], size_override=entry.get("size")))
    notes = []
    for name in ("docs/walls.md", "PROJECT.md"):
        for n, line in enumerate((ROOT / name).read_text().splitlines(), 1):
            pos = line.lower().find(key)
            if pos >= 0:
                notes.append(dict(file=name, line=n, excerpt=line[max(0, pos-100):pos+220]))
    return dict(module=module, va=key, baseline_percent=scores.get(key),
                owners=owners, allowed_fold=(module, va) in byte_gate.ALLOWED_DUP_VAS,
                references=notes[-5:], reference_count=len(notes),
                instructions="Read AGENTS.md before editing. Check ownership and run tools/byte_gate.py before integration.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("doctor", help="check files and PATH without launching clients")
    commands.add_parser("probe", help="open an empty ACP session").add_argument("client", choices=CLIENTS)
    task = commands.add_parser("context", help="print baseline, registered owners and relevant notes")
    task.add_argument("module", choices=byte_gate.PINNED)
    task.add_argument("va", type=lambda s: int(s, 0))
    args = parser.parse_args()
    try:
        if args.command == "doctor":
            return doctor()
        if args.command == "probe":
            probe(args.client)
        else:
            print(json.dumps(context(args.module, args.va), indent=2, ensure_ascii=False))
    except (OSError, RuntimeError, ValueError, KeyError) as exc:
        print(f"FAIL {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
