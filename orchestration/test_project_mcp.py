from contextlib import closing
import json
import os
from pathlib import Path
import select
import subprocess
import sys
import tempfile
import time
import unittest

import coordinator as c
import notes
import project_mcp

PROJECT_MCP = Path(__file__).with_name("project_mcp.py")


def manifest(va=16, name="exe/a"):
    return dict(
        unit=dict(module="SpinTires.exe", name=name, source=f"src/{name}.cpp"),
        targets={hex(va): 8},
        revision="base",
        retail_sha256="hash",
    )


class StdioClient:
    def __init__(self, db, author=None):
        command = [sys.executable, str(PROJECT_MCP), "--db", str(db)]
        if author is not None:
            command += ["--author", author]
        self.proc = subprocess.Popen(
            command,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        self.buffer = b""
        self.stderr = b""
        self.closed = False

    def send_raw(self, payload):
        data = payload if isinstance(payload, bytes) else payload.encode("utf-8")
        self.proc.stdin.write(data)
        self.proc.stdin.flush()

    def send(self, message):
        self.send_raw(json.dumps(message) + "\n")

    def read(self, timeout=5):
        deadline = time.monotonic() + timeout
        fd = self.proc.stdout.fileno()
        while b"\n" not in self.buffer:
            remaining = deadline - time.monotonic()
            if remaining <= 0:
                raise TimeoutError("timed out waiting for server response")
            ready, _, _ = select.select([fd], [], [], remaining)
            if not ready:
                raise TimeoutError("timed out waiting for server response")
            chunk = os.read(fd, 65536)
            if not chunk:
                raise EOFError("server closed stdout")
            self.buffer += chunk
        line, self.buffer = self.buffer.split(b"\n", 1)
        return json.loads(line.decode("utf-8"))

    def request(self, request_id, method, params=None):
        message = {"jsonrpc": "2.0", "id": request_id, "method": method}
        if params is not None:
            message["params"] = params
        self.send(message)
        response = self.read()
        if response.get("id") != request_id:
            raise AssertionError(f"response id {response.get('id')!r} != {request_id!r}")
        return response

    def notify(self, method, params=None):
        message = {"jsonrpc": "2.0", "method": method}
        if params is not None:
            message["params"] = params
        self.send(message)

    def call_tool(self, request_id, name, arguments=None):
        params = {"name": name}
        if arguments is not None:
            params["arguments"] = arguments
        response = self.request(request_id, "tools/call", params)
        self.assert_no_transport_error(response)
        return response["result"]

    @staticmethod
    def assert_no_transport_error(response):
        if "error" in response:
            raise AssertionError(f"unexpected RPC error: {response['error']}")

    @staticmethod
    def tool_json(result):
        if result.get("isError"):
            raise AssertionError(f"tool returned error: {result['content']}")
        return json.loads(result["content"][0]["text"])

    def close(self):
        if self.closed:
            return self.stderr
        self.closed = True
        try:
            self.proc.stdin.close()
        except OSError:
            pass
        try:
            self.proc.wait(timeout=3)
        except subprocess.TimeoutExpired:
            self.proc.kill()
            self.proc.wait()
        self.stderr = self.proc.stderr.read()
        self.proc.stdout.close()
        self.proc.stderr.close()
        return self.stderr


class ProjectMcpTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.db = self.root / "state.sqlite"

    def client(self, author=None):
        client = StdioClient(self.db, author=author)
        self.addCleanup(client.close)
        return client

    def test_read_only_server_does_not_create_database(self):
        result = project_mcp.Server(self.db).call_tool("read_board", {})
        self.assertTrue(result["isError"])
        self.assertFalse(self.db.exists())

    def seed_attempts(self):
        with closing(c.connect(self.db)) as db:
            task = c.enqueue(db, manifest())
            secret_folder = self.root / "folder-secret"
            secret_best = secret_folder / "best"
            secret_best.mkdir(parents=True)
            (secret_folder / "task.json").write_text(json.dumps(manifest()))
            (secret_best / "scores.json").write_text(json.dumps({
                "functions": [{"address": "0x10", "size": 8}],
                "raw_log": "scores-secret-raw-log",
            }))
            (secret_best / "triage.json").write_text(json.dumps({
                "raw_log": "triage-secret-raw-log",
            }))
            for index in range(7):
                attempt = c.claim(db, f"worker-secret-{index}")["attempt"]
                usage = {
                    "session": f"session-secret-{index}",
                    "folder": str(secret_folder),
                    "groups": [{
                        "kind": "turn",
                        "model": "model-name",
                        "requests": 1,
                        "input_tokens": 10,
                        "output_tokens": 5,
                        "total_tokens": 15,
                        "outcomes": {"ok": 1},
                    }],
                }
                if index == 6:
                    c.finish(
                        db, attempt, f"worker-secret-{index}", stopped=True,
                        reason="R" * 500, folder=secret_folder, usage=usage,
                    )
                else:
                    c.finish(
                        db, attempt, f"worker-secret-{index}", stopped=True,
                        reason=f"blocked reason {index}", usage=usage,
                    )
                    c.requeue(db, task)

    def test_initialize_ping_and_read_only_discovery_without_database(self):
        client = self.client()
        response = client.request(1, "initialize", {
            "protocolVersion": "2024-11-05",
            "capabilities": {},
            "clientInfo": {"name": "albedo-test", "version": "1"},
        })
        self.assertNotIn("error", response)
        result = response["result"]
        self.assertEqual(result["protocolVersion"], "2024-11-05")
        self.assertEqual(result["serverInfo"]["name"], project_mcp.SERVER_NAME)
        self.assertTrue(result["capabilities"]["tools"])
        self.assertFalse(Path(self.db).exists())

        client.notify("notifications/initialized")
        pong = client.request("pong-id", "ping")
        self.assertEqual(pong["result"], {})

        listed = client.request(2, "tools/list", {})["result"]["tools"]
        self.assertEqual(
            [tool["name"] for tool in listed],
            ["lookup_function", "search_knowledge", "read_board"],
        )
        for tool in listed:
            self.assertEqual(tool["inputSchema"]["type"], "object")
            self.assertTrue(tool["inputSchema"]["properties"])
            self.assertTrue(tool["annotations"]["readOnlyHint"])
            self.assertFalse(tool["inputSchema"]["additionalProperties"])
        self.assertFalse(Path(self.db).exists())

        fallback = client.request(3, "initialize", {"protocolVersion": "1999-01-01"})
        self.assertEqual(fallback["result"]["protocolVersion"], project_mcp.DEFAULT_PROTOCOL)
        self.assertEqual(client.close(), b"")

    def test_lookup_is_sanitized_bounded_and_omits_paths_sessions_logs(self):
        self.seed_attempts()
        client = self.client()
        raw = client.call_tool(1, "lookup_function", {
            "module": "SpinTires.exe",
            "va": "0x00000010",
        })
        self.assertFalse(raw["isError"])
        text = raw["content"][0]["text"]
        data = json.loads(text)
        self.assertTrue(data["found"])
        self.assertEqual(data["module"], "SpinTires.exe")
        self.assertEqual(data["va"], "0x00000010")
        self.assertEqual(data["state"], "review")
        self.assertEqual(data["unit"], "exe/a")
        self.assertEqual(data["targets"], [{"va": "0x00000010", "size": 8}])
        self.assertEqual(data["attempt_count"], 7)
        self.assertTrue(data["attempts_truncated"])
        self.assertEqual(len(data["attempts"]), project_mcp.MAX_ATTEMPTS)
        latest = data["attempts"][0]
        self.assertTrue(latest["closed"])
        self.assertTrue(latest["candidate"])
        self.assertEqual(latest["usage"]["groups"][0]["total_tokens"], 15)
        self.assertEqual(latest["usage"]["groups"][0]["requests"], 1)
        self.assertTrue(latest["reason"].endswith("... [truncated]"))
        self.assertLessEqual(
            len(latest["reason"]),
            project_mcp.MAX_REASON_CHARS + len("... [truncated]"),
        )
        for forbidden in (
            "session-secret", "worker-secret", "scores-secret", "triage-secret",
            "folder-secret", str(self.root), "raw_log", "session", "worker",
            "folder", "scores", "triage",
        ):
            self.assertNotIn(forbidden, text)

        missing = client.call_tool(2, "lookup_function", {
            "module": "Game.dll", "va": 32,
        })
        self.assertEqual(
            client.tool_json(missing),
            {"found": False, "module": "Game.dll", "va": "0x00000020"},
        )

        for bad_args in (
            {"module": "other.dll", "va": "0x10"},
            {"module": "SpinTires.exe", "va": "xyz"},
            {"module": "SpinTires.exe", "va": -1},
            {"module": "SpinTires.exe"},
            {"module": "SpinTires.exe", "va": "0x10", "extra": True},
        ):
            failed = client.call_tool(3, "lookup_function", bad_args)
            self.assertTrue(failed["isError"], bad_args)
        self.assertEqual(client.close(), b"")

    def test_search_and_board_are_filtered_and_bounded(self):
        long_text = "needle " + "t" * (notes.MAX_TEXT - len("needle "))
        long_evidence = "e" * notes.MAX_EVIDENCE
        with closing(c.connect(self.db)) as db:
            special = notes.publish_discovery(
                db, "alice", long_text, long_evidence, "unit/exe",
            )
            other = notes.publish_discovery(
                db, "bob", "needle in another tag", "short evidence", "unit/game",
            )
            messages = [
                notes.post_message(db, "alice", f"message {index}", "unit/exe")
                for index in range(30)
            ]
            other_message = notes.post_message(db, "bob", "other message", "unit/game")

        client = self.client()
        raw = client.call_tool(1, "search_knowledge", {
            "query": "needle", "limit": 1000,
        })
        text = raw["content"][0]["text"]
        result = json.loads(text)
        self.assertEqual(result["limit"], project_mcp.MAX_ITEMS)
        self.assertTrue(result["limit_clamped"])
        self.assertLessEqual(result["count"], project_mcp.MAX_ITEMS)
        self.assertEqual([item["id"] for item in result["items"]],
                         [other["id"], special["id"]])
        clipped = result["items"][1]
        self.assertTrue(clipped["truncated"])
        self.assertTrue(clipped["text"].endswith("... [truncated]"))
        self.assertTrue(clipped["evidence"].endswith("... [truncated]"))
        self.assertLessEqual(
            len(clipped["text"]),
            project_mcp.MAX_TEXT_CHARS + len("... [truncated]"),
        )
        self.assertLessEqual(
            len(clipped["evidence"]),
            project_mcp.MAX_EVIDENCE_CHARS + len("... [truncated]"),
        )

        filtered = client.tool_json(client.call_tool(2, "search_knowledge", {
            "query": "needle", "tag": "unit/game",
        }))
        self.assertEqual([item["id"] for item in filtered["items"]], [other["id"]])
        self.assertFalse(filtered["limit_clamped"])

        board_raw = client.call_tool(3, "read_board", {"limit": 1000})
        board_text = board_raw["content"][0]["text"]
        board = json.loads(board_text)
        self.assertEqual(board["limit"], project_mcp.MAX_ITEMS)
        self.assertTrue(board["limit_clamped"])
        self.assertEqual(board["count"], project_mcp.MAX_ITEMS)
        ids = [item["id"] for item in board["items"]]
        self.assertEqual(ids, sorted(ids, reverse=True))
        expected_ids = [item["id"] for item in sorted(
            [*messages, other_message], key=lambda row: row["id"], reverse=True,
        )[:project_mcp.MAX_ITEMS]]
        self.assertEqual(ids, expected_ids)
        self.assertNotIn("evidence", board["items"][0])

        board_filtered = client.tool_json(client.call_tool(4, "read_board", {
            "tag": "unit/game",
        }))
        self.assertEqual(
            [item["text"] for item in board_filtered["items"]],
            ["other message"],
        )

        for name, args in (
            ("search_knowledge", {"query": "needle", "limit": 0}),
            ("search_knowledge", {"query": "needle", "limit": True}),
            ("search_knowledge", {"query": "needle", "extra": 1}),
            ("search_knowledge", {}),
            ("read_board", {"limit": -1}),
            ("read_board", {"tag": ""}),
        ):
            failed = client.call_tool(5, name, args)
            self.assertTrue(failed["isError"], (name, args))
        self.assertEqual(client.close(), b"")

    def test_read_only_mode_does_not_expose_write_tools(self):
        client = self.client()
        for name, args in (
            ("publish_discovery", {"text": "t", "evidence": "e", "tag": "x"}),
            ("post_message", {"text": "t", "tag": "x"}),
        ):
            response = client.request(1, "tools/call", {
                "name": name, "arguments": args,
            })
            self.assertEqual(response["error"]["code"], -32602)
        self.assertFalse(Path(self.db).exists())
        self.assertEqual(client.close(), b"")

    def test_author_mode_enables_writes_with_fixed_author(self):
        client = self.client(author="  alice  ")
        listed = client.request(1, "tools/list", {})["result"]["tools"]
        self.assertEqual(
            [tool["name"] for tool in listed],
            ["lookup_function", "search_knowledge", "read_board",
             "publish_discovery", "post_message"],
        )
        by_name = {tool["name"]: tool for tool in listed}
        self.assertNotIn(
            "author", by_name["publish_discovery"]["inputSchema"]["properties"],
        )
        self.assertNotIn(
            "author", by_name["post_message"]["inputSchema"]["properties"],
        )

        published = client.call_tool(2, "publish_discovery", {
            "text": "A relocation needs review",
            "evidence": "SpinTires.exe 0x005a31c0",
            "tag": "compiler",
        })
        self.assertFalse(published["isError"])
        row = json.loads(published["content"][0]["text"])
        self.assertEqual(row["author"], "alice")
        self.assertEqual(row["status"], "unverified")

        posted = client.call_tool(3, "post_message", {
            "text": "Looking for the field offset",
            "tag": "unit/exe",
        })
        row = json.loads(posted["content"][0]["text"])
        self.assertEqual(row["author"], "alice")

        forged = client.call_tool(4, "publish_discovery", {
            "text": "forged", "evidence": "none", "tag": "x", "author": "bob",
        })
        self.assertTrue(forged["isError"])
        self.assertIn("fixed", forged["content"][0]["text"])
        missing = client.call_tool(5, "publish_discovery", {
            "text": "incomplete", "tag": "x",
        })
        self.assertTrue(missing["isError"])
        empty = client.call_tool(6, "post_message", {"text": " ", "tag": "x"})
        self.assertTrue(empty["isError"])

        with closing(c.connect(self.db)) as db:
            discoveries = db.execute("SELECT author, text FROM discoveries").fetchall()
            messages = db.execute("SELECT author, text FROM messages").fetchall()
        self.assertEqual([tuple(r) for r in discoveries],
                         [("alice", "A relocation needs review")])
        self.assertEqual([tuple(r) for r in messages],
                         [("alice", "Looking for the field offset")])
        self.assertEqual(client.close(), b"")

    def test_invalid_author_is_rejected_at_startup(self):
        result = subprocess.run(
            [sys.executable, str(PROJECT_MCP), "--db", str(self.db),
             "--author", "   "],
            input=b"", capture_output=True, timeout=5,
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn(b"--author", result.stderr)
        self.assertFalse(Path(self.db).exists())

    def test_protocol_errors_notifications_and_blank_lines(self):
        client = self.client()

        client.send_raw(b"not json\n")
        response = client.read()
        self.assertEqual(response["id"], None)
        self.assertEqual(response["error"]["code"], -32700)

        client.send_raw(b"\xff\n")
        self.assertEqual(client.read()["error"]["code"], -32700)

        for raw, code in ((b"[]\n", -32600), (b"42\n", -32600)):
            client.send_raw(raw)
            response = client.read()
            self.assertEqual(response["id"], None)
            self.assertEqual(response["error"]["code"], code)

        response = client.request(1, "unknown/method")
        self.assertEqual(response["id"], 1)
        self.assertEqual(response["error"]["code"], -32601)

        response = client.request(2, "tools/call", {"arguments": {}})
        self.assertEqual(response["error"]["code"], -32602)
        response = client.request(3, "tools/call", {
            "name": "no_such_tool", "arguments": {},
        })
        self.assertEqual(response["error"]["code"], -32602)
        response = client.request(4, "tools/call", {
            "name": "read_board", "arguments": [],
        })
        self.assertEqual(response["error"]["code"], -32602)
        response = client.request(5, "initialize", [])
        self.assertEqual(response["error"]["code"], -32602)
        response = client.request(6, "tools/call", {
            "name": "read_board", "arguments": {"limit": 1},
        })
        self.assertIn("result", response)

        client.send({"jsonrpc": "2.0", "id": 7})
        self.assertEqual(client.read()["error"]["code"], -32600)
        client.send({"jsonrpc": "2.0", "id": [1], "method": "ping"})
        response = client.read()
        self.assertEqual(response["id"], None)
        self.assertEqual(response["error"]["code"], -32600)

        client.notify("notifications/cancelled", {"requestId": 99})
        client.notify("unknown/notification", {})
        client.send_raw(b"\n   \n")
        pong = client.request(8, "ping", {})
        self.assertEqual(pong["result"], {})

        self.assertEqual(client.close(), b"")

    def test_initialized_notification_gets_no_response_before_tools(self):
        client = self.client()
        client.notify("notifications/initialized", {})
        response = client.request(1, "tools/list", {})
        self.assertIn("result", response)


if __name__ == "__main__":
    unittest.main()
