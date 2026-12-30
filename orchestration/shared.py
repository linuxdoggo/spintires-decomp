"""Authenticated project service. Only this process needs the shared SQLite file."""
import argparse
import base64
from contextlib import closing
import hmac
import json
from pathlib import Path
import re
import secrets
import signal
import sqlite3
from urllib.parse import parse_qs

import coordinator as queue
import dashboard
import project_mcp

LIMIT = 128 * 1024
ROLES = ("worker", "research", "reader")


def credentials(path):
    users = json.loads(Path(path).read_text())
    seen = set()
    for name, entry in users.items():
        key = entry["token"]
        if (not re.fullmatch(r"[a-zA-Z0-9_-]{1,48}", name) or entry["role"] not in ROLES
                or not re.fullmatch(r"[a-zA-Z0-9_-]{40,128}", key) or key in seen):
            raise ValueError("Invalid account or duplicate key")
        seen.add(key)
    if not seen:
        raise ValueError("No accounts")
    return users


def identity(users, auth, browser):
    scheme, _, value = auth.partition(" ")
    if browser:
        if scheme.lower() != "basic":
            return None
        try:
            value = base64.b64decode(value, validate=True).decode("ascii")
        except ValueError:
            return None
    elif scheme.lower() != "bearer":
        return None
    for name, entry in users.items():
        if browser and entry["role"] != "reader":
            continue
        expected = (name + ":" if browser else "") + entry["token"]
        if hmac.compare_digest(expected.encode(), value.encode()):
            return name, entry["role"]


def dispatch(path, name, role, action, data):
    if action == "tool":
        author = name if role == "research" else None
        if data["name"] not in {t["name"] for t in project_mcp.tool_definitions(author)}:
            raise PermissionError
        return project_mcp.Server(path, author).call_tool(data["name"], data["args"])
    if action.startswith("semantic_"):
        import knowledge
        with closing(queue.connect(path)) as db:
            if action == "semantic_context":
                addresses = data["addresses"]
                if not isinstance(addresses, list) or not 1 <= len(addresses) <= 5:
                    raise ValueError("Invalid addresses")
                return {a:knowledge.lookup(db, data["module"], int(a,16), data["sha"]) for a in addresses}
            if role != "research":
                raise PermissionError
            if action == "semantic_active":
                return knowledge.active(db, name)
            if action == "semantic_targets":
                return knowledge.targets(db, data["module"], data["sha"])
            if action == "semantic_claim":
                return knowledge.claim(db, name, data["module"], data["sha"], data["va"])
            if action == "semantic_finish":
                return knowledge.finish(db, name, data["job"], data["receipt"], data["report"])
            if action == "semantic_abandon":
                return knowledge.abandon(db, name, data["job"], data["receipt"])
            raise ValueError("Unknown research action")
    if role != "worker":
        raise PermissionError
    with closing(queue.connect(path)) as db:
        if action == "publication":
            return queue.outcomes.publication(db, name, data["local"], data["github"])
        if action == "outcomes":
            return queue.outcomes.record(db, name, data["attempt"], data["report"])
        if action == "ranges":
            return queue.ranges(db, data["module"])
        if action == "enqueue":
            manifest = data["manifest"]
            if type(manifest["unit"]["no_sse2"]) is not bool:
                raise ValueError("Invalid flags")
            return queue.enqueue(db, manifest, data.get("files", []))
        if action == "claim":
            max_active = data.get("max_active", 1)
            if type(max_active) is not int or not 1 <= max_active <= 4:
                raise ValueError("Invalid max_active")
            receipt = secrets.token_hex(16)
            job = queue.claim(db, name, receipt=receipt, max_active=max_active)
            return dict(job, receipt=receipt) if job else None
        if action == "active":
            attempt_id = data.get("attempt")
            all_claims = data.get("all", False)
            if type(all_claims) is not bool:
                raise ValueError("Invalid all flag")
            if attempt_id is not None:
                if type(attempt_id) is not int or all_claims:
                    raise ValueError("Invalid active query")
                row = db.execute("""SELECT attempts.id AS attempt, task, session AS receipt, manifest
                    FROM attempts JOIN tasks ON tasks.id=task
                    WHERE worker=? AND attempts.id=? AND finished IS NULL""",
                                 (name, attempt_id)).fetchone()
                return dict(row, manifest=json.loads(row["manifest"])) if row else None
            rows = db.execute("""SELECT attempts.id AS attempt, task, session AS receipt, manifest
                FROM attempts JOIN tasks ON tasks.id=task
                WHERE worker=? AND finished IS NULL ORDER BY attempts.id DESC""",
                              (name,)).fetchall()
            items = [dict(row, manifest=json.loads(row["manifest"])) for row in rows]
            if all_claims:
                return items
            return items[0] if items else None
        if action == "finish":
            receipt = data["receipt"]
            if not isinstance(receipt, str) or not receipt or data["stopped"] is not True:
                raise ValueError("Missing receipt or shutdown confirmation")
            usage = data.get("usage")
            if usage is not None:
                usage = dict(usage, session=receipt)
            return queue.submit(db, data["attempt"], name, stopped=True, reason=data["reason"],
                                report=data.get("report"), usage=usage, receipt=receipt)
        if action == "requeue":
            return queue.requeue(db, data["task"])
    raise ValueError("Unknown action")


def application(path, users):
    queue.connect(path).close()

    def app(env, start_response):
        def reply(status, value, html=False, extra=()):
            body = value.encode() if html else json.dumps(value, allow_nan=False).encode()
            headers = [("Content-Type", "text/html; charset=utf-8" if html else "application/json"),
                       ("Content-Length", str(len(body))), ("Cache-Control", "no-store"),
                       ("Content-Security-Policy", dashboard.CSP), ("X-Frame-Options", "DENY"),
                       ("X-Content-Type-Options", "nosniff"), ("Referrer-Policy", "no-referrer")]
            start_response(status, headers + list(extra))
            return [body]

        route = env["PATH_INFO"]
        browser = route in ("/", "/api/status")
        user = identity(users, env.get("HTTP_AUTHORIZATION", ""), browser)
        if not user:
            challenge = 'Basic realm="Matching"' if browser else "Bearer"
            return reply("401 Unauthorized", "Authentication required",
                         extra=[("WWW-Authenticate", challenge)])
        try:
            if browser and env["REQUEST_METHOD"] == "GET":
                tag = parse_qs(env["QUERY_STRING"]).get("tag", [None])[0]
                with closing(dashboard.connect_readonly(path)) as db:
                    snapshot = dashboard.build_snapshot(db, tag=tag)
                if route == "/":
                    return reply("200 OK", dashboard.render_html(snapshot), html=True)
                return reply("200 OK", snapshot)
            if not route.startswith("/v1/") or env["REQUEST_METHOD"] != "POST":
                return reply("404 Not Found", "Unknown route")
            size = int(env.get("CONTENT_LENGTH") or 0)
            if not 0 < size <= LIMIT or env.get("CONTENT_TYPE") != "application/json":
                return reply("400 Bad Request", "Expected bounded JSON")
            data = json.loads(env["wsgi.input"].read(size))
            if not isinstance(data, dict):
                raise TypeError
            result = dispatch(path, *user, route[4:], data)
            return reply("200 OK", result)
        except PermissionError:
            return reply("403 Forbidden", "Insufficient permissions")
        except (ValueError, KeyError, TypeError, AttributeError, OverflowError, RecursionError,
                sqlite3.IntegrityError):
            return reply("409 Conflict", "Invalid request or claim conflict. Check active and status.")
        except sqlite3.Error:
            return reply("503 Service Unavailable", "Database unavailable")
    return app


if __name__ == "__main__":
    from waitress import serve
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--db", required=True, type=Path)
    parser.add_argument("--users", required=True, type=Path)
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8080)
    args = parser.parse_args()
    # Python runs as PID 1 in the container. Respect Compose stop requests.
    signal.signal(signal.SIGTERM, signal.default_int_handler)
    serve(application(args.db, credentials(args.users)), host=args.host, port=args.port,
          max_request_body_size=LIMIT, max_request_header_size=16384)
