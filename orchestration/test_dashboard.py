import base64
from contextlib import closing
import hashlib
from http.client import HTTPConnection
import json
from pathlib import Path
import re
import sqlite3
import tempfile
import threading
import unittest
from urllib.parse import quote

import coordinator as c
import dashboard as d


def make_manifest(va=0x10, size=8, name="exe/a", source=None):
    return {
        "unit": {
            "module": "SpinTires.exe",
            "name": name,
            "source": source or f"src/{name}.cpp",
        },
        "targets": {hex(va): size},
        "revision": "deadbeef",
        "retail_sha256": "abc123",
    }


def make_multi_manifest(targets, name="exe/multi"):
    return {
        "unit": {
            "module": "SpinTires.exe",
            "name": name,
            "source": f"src/{name}.cpp",
        },
        "targets": {hex(va): size for va, size in targets.items()},
        "revision": "deadbeef",
        "retail_sha256": "abc123",
    }


class DashboardTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.db_path = self.root / "state.sqlite"
        self.db = c.connect(self.db_path)
        self.addCleanup(self.db.close)

    def _start_server(self):
        server = d.create_server(self.db_path, port=0)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()

        def stop():
            server.shutdown()
            server.server_close()
            thread.join(timeout=2)

        self.addCleanup(stop)
        return server.server_address

    def _request(self, method, path, headers=None):
        host, port = self._server_addr
        conn = HTTPConnection(host, port, timeout=5)
        try:
            conn.request(method, path, headers=headers or {})
            resp = conn.getresponse()
            body = resp.read().decode("utf-8", errors="replace")
            return resp.status, dict(resp.getheaders()), body
        finally:
            conn.close()

    def _finish_with_scores(self, attempt, worker, manifest, functions, reason="done",
                            usage=None, triage=None, folder_name="run"):
        folder = self.root / folder_name
        folder.mkdir(parents=True, exist_ok=True)
        (folder / "task.json").write_text(json.dumps(manifest))
        (folder / "scores.json").write_text(json.dumps({"functions": functions}))
        (folder / "triage.json").write_text(json.dumps(triage or {}))
        return c.finish(
            self.db, attempt, worker, stopped=True, reason=reason, folder=folder, usage=usage
        )

    def test_loopback_only_readonly_and_security_headers(self):
        self._server_addr = self._start_server()
        host, port = self._server_addr
        self.assertEqual(host, "127.0.0.1")
        self.assertGreater(port, 0)

        status, headers, body = self._request("GET", "/")
        self.assertEqual(status, 200)
        self.assertIn("text/html", headers["Content-Type"])
        self.assertEqual(headers["X-Content-Type-Options"], "nosniff")
        self.assertEqual(headers["X-Frame-Options"], "DENY")
        self.assertEqual(headers["Referrer-Policy"], "no-referrer")
        self.assertEqual(headers["Cache-Control"], "no-store")
        self.assertIn("default-src 'none'", headers["Content-Security-Policy"])
        self.assertIn("Spintires Decomp Coordinator", body)
        self.assertNotIn("http://", body)
        self.assertNotIn("https://", body)

        # HEAD returns headers with empty body.
        status, headers, body = self._request("HEAD", "/")
        self.assertEqual(status, 200)
        self.assertEqual(body, "")

        # Favicon returns 204 cleanly.
        status, _, _ = self._request("GET", "/favicon.ico")
        self.assertEqual(status, 204)

        # Unknown path returns 404.
        status, _, _ = self._request("GET", "/secret")
        self.assertEqual(status, 404)

        # DNS rebinding protection: reject non-loopback Host header.
        status, _, _ = self._request("GET", "/", headers={"Host": "evil.example:8080"})
        self.assertEqual(status, 403)

        # Write HTTP methods are rejected.
        for method in ("POST", "PUT", "PATCH", "DELETE", "OPTIONS"):
            status, headers, _ = self._request(method, "/")
            self.assertEqual(status, 405)
            self.assertEqual(headers["Allow"], "GET, HEAD")

        # Database connection opened by dashboard refuses writes.
        with closing(d.connect_readonly(self.db_path)) as ro:
            with self.assertRaises(sqlite3.OperationalError):
                ro.execute("DELETE FROM tasks")

    def test_hides_local_paths_and_session_details_including_future_columns(self):
        # coordinator v2 already has attempts.folder; also add another extra column.
        self.db.execute("ALTER TABLE attempts ADD COLUMN worktree TEXT")

        secret_db_path = str(self.db_path)
        secret_source = "src/exe/private_secret_unit.cpp"
        secret_active_folder = "/home/dev/secret-active-worktree-98765"
        secret_active_session = "sess-active-ULTRASECRET-1111"
        secret_done_folder = str(self.root / "secret-finished-run-54321")
        secret_done_session = "sess-finished-ULTRASECRET-2222"

        # Active claimed task with future folder column + session.
        m_active = make_manifest(0x10, 16, name="exe/active", source=secret_source)
        c.enqueue(self.db, m_active, ["include/secret_shared_header.h"])
        claimed = c.claim(self.db, "alice")
        self.db.execute(
            "UPDATE attempts SET session=?, folder=?, worktree=? WHERE id=?",
            (secret_active_session, secret_active_folder, secret_active_folder, claimed["attempt"]),
        )

        # Finished review task with folder and session in usage.
        m_done = make_manifest(0x40, 24, name="exe/done", source="src/exe/done_hidden.cpp")
        c.enqueue(self.db, m_done)
        done_claim = c.claim(self.db, "bob")
        usage = {
            "session": secret_done_session,
            "groups": [
                {
                    "kind": "turn",
                    "model": "m",
                    "requests": 1,
                    "input_tokens": 100,
                    "cached_input_tokens": 60,
                    "output_tokens": 20,
                    "reasoning_tokens": 5,
                    "total_tokens": 120,
                    "counted_usd": 0.001,
                }
            ],
        }
        self._finish_with_scores(
            done_claim["attempt"],
            "bob",
            m_done,
            [{"address": "0x40", "size": 24, "percent": 100, "raw_exact": True, "relocations": 0}],
            reason="matched cleanly",
            usage=usage,
            folder_name="secret-finished-run-54321",
        )

        self._server_addr = self._start_server()
        for path in ("/", "/api/status"):
            status, _, body = self._request("GET", path)
            self.assertEqual(status, 200)
            for secret in (
                secret_db_path,
                secret_source,
                "secret_shared_header.h",
                secret_active_folder,
                secret_active_session,
                secret_done_folder,
                secret_done_session,
                "done_hidden.cpp",
            ):
                self.assertNotIn(secret, body, f"Leaked {secret} in {path}")

        # Verify active task metadata itself IS visible.
        status, _, body = self._request("GET", "/api/status")
        snap = json.loads(body)
        self.assertEqual(snap["counts"]["claimed"], 1)
        self.assertEqual(snap["tasks"]["claimed"][0]["active_attempt"]["worker"], "alice")
        self.assertEqual(snap["tasks"]["claimed"][0]["unit"], "exe/active")

    def test_verified_raw_bytes_and_no_double_counting(self):
        # Task 1: two functions; attempt 1 matches 16B raw, attempt 2 matches 16B raw + 32B objdiff with reloc=1.
        m1 = make_multi_manifest({0x100: 16, 0x110: 32}, name="exe/batch1")
        t1 = c.enqueue(self.db, m1)
        a1 = c.claim(self.db, "alice")["attempt"]
        self._finish_with_scores(
            a1,
            "alice",
            m1,
            [
                {"address": "0x100", "size": 16, "percent": 100, "raw_exact": True, "relocations": 0},
                {"address": "0x110", "size": 32, "percent": 80, "raw_exact": False, "relocations": 0},
            ],
            usage={
                "session": "s1",
                "groups": [
                    {
                        "kind": "turn",
                        "model": "m",
                        "requests": 1,
                        "input_tokens": 100,
                        "cached_input_tokens": 80,
                        "output_tokens": 25,
                        "reasoning_tokens": 10,
                        "total_tokens": 125,
                        "counted_usd": 0.002,
                    }
                ],
            },
            folder_name="run1",
        )
        c.requeue(self.db, t1)
        a2 = c.claim(self.db, "alice")["attempt"]
        # Also test unmetered_requests + metered_only: MUST NOT sum both groups and metered_only!
        self._finish_with_scores(
            a2,
            "alice",
            m1,
            [
                {"address": "0x100", "size": 16, "percent": 100, "raw_exact": True, "relocations": 0},
                {"address": "0x110", "size": 32, "percent": 100, "raw_exact": True, "relocations": 1},
            ],
            usage={
                "session": "s2",
                "unmetered_requests": 1,
                "groups": [
                    {
                        "kind": "turn",
                        "model": "m",
                        "requests": 2,
                        "input_tokens": None,
                        "cached_input_tokens": None,
                        "output_tokens": None,
                        "reasoning_tokens": None,
                        "counted_usd": None,
                    }
                ],
                "metered_only": [
                    {
                        "kind": "turn",
                        "model": "m",
                        "requests": 1,
                        "input_tokens": 200,
                        "cached_input_tokens": 150,
                        "output_tokens": 50,
                        "reasoning_tokens": 20,
                        "total_tokens": 250,
                        "counted_usd": 0.005,
                    }
                ],
            },
            triage={"FUN_00000110": {"address": "0x00000110", "hint": "review referents and bytes"}},
            folder_name="run2",
        )

        # Task 2: blocked without usage.
        m2 = make_manifest(0x200, 40, name="exe/blocked")
        c.enqueue(self.db, m2)
        a3 = c.claim(self.db, "bob")["attempt"]
        c.finish(self.db, a3, "bob", stopped=True, reason="timeout before result", usage=None)

        # Task 3: review with missing raw_exact flag must NOT count as verified raw bytes.
        m4 = make_manifest(0x400, 20, name="exe/noflag")
        c.enqueue(self.db, m4)
        a4 = c.claim(self.db, "carol")["attempt"]
        self._finish_with_scores(
            a4,
            "carol",
            m4,
            [{"address": "0x400", "size": 20, "percent": 100}],
            usage=None,
            folder_name="run4",
        )
        # Simulate an imported/legacy row whose usage JSON repeats session "s1"
        # while attempts.session is NULL; dashboard must deduplicate it by usage.session.
        dup_row = json.loads(
            self.db.execute("SELECT result FROM attempts WHERE id=?", (a4,)).fetchone()[0]
        )
        dup_row["usage"] = {
            "session": "s1",
            "groups": [
                {
                    "kind": "turn",
                    "model": "m",
                    "requests": 1,
                    "input_tokens": 100,
                    "cached_input_tokens": 80,
                    "output_tokens": 25,
                    "reasoning_tokens": 10,
                    "total_tokens": 125,
                    "counted_usd": 0.002,
                }
            ],
        }
        self.db.execute(
            "UPDATE attempts SET result=? WHERE id=?",
            (json.dumps(dup_row), a4),
        )

        # Task 4: active claimed.
        c.enqueue(self.db, make_manifest(0x500, 10, name="exe/active"))
        c.claim(self.db, "dave")

        # Task 5: queued (never claimed).
        c.enqueue(self.db, make_manifest(0x300, 12, name="exe/queued"))

        with closing(d.connect_readonly(self.db_path)) as ro:
            snap = d.build_snapshot(ro)

        self.assertEqual(snap["counts"], {"claimed": 1, "review": 2, "blocked": 1, "queued": 1, "total": 5})

        b = snap["bytes"]
        # Only 0x100 (16B) is verified raw exact with 0 relocs — NOT 32B (two attempts),
        # NOT 0x110 (relocation=1), NOT 0x400 (missing raw_exact flag).
        self.assertEqual(b["verified_raw_bytes"], 16)
        self.assertEqual(b["verified_functions"], 1)
        self.assertEqual(b["objdiff_exact_bytes"], 16 + 32 + 20)
        self.assertEqual(b["total_target_bytes"], 16 + 32 + 40 + 12 + 20 + 10)
        self.assertEqual(b["relocation_flagged"], 2)  # 0x110 and 0x400
        self.assertEqual(b["unverified_score_tasks"], 1)

        t = snap["tokens"]
        # s1 (125) + s2 metered_only (250) = 375. Duplicate s1 skipped!
        # cached/reasoning NOT added on top!
        self.assertEqual(t["total_tokens"], 375)
        self.assertEqual(t["input_tokens"], 300)
        self.assertEqual(t["cached_input_tokens"], 230)
        self.assertEqual(t["uncached_input_tokens"], 70)
        self.assertEqual(t["output_tokens"], 75)
        self.assertEqual(t["reasoning_tokens"], 30)
        self.assertEqual(t["requests"], 2)
        self.assertEqual(t["unmetered_requests"], 1)
        self.assertEqual(t["incomplete_attempts"], 2)  # s2 unmetered + a3 no usage
        self.assertFalse(t["is_complete"])
        self.assertAlmostEqual(t["counted_usd"], 0.007)
        self.assertEqual(t["counted_sessions"], 2)
        self.assertEqual(t["duplicate_sessions_skipped"], 1)

        html_out = d.render_html(snap)
        self.assertIn("16 / 130 B", html_out)
        self.assertIn("375+", html_out)
        self.assertIn("review referents and bytes", html_out)
        self.assertIn("Deduplicated 1 repeated session record(s).", html_out)

    def test_malicious_board_and_discovery_text_is_escaped(self):
        xss_text = '<script>alert("xss")</script><img src=x onerror=alert(1)>'
        xss_attr = '"><svg/onload=alert(2)>'
        xss_author = '<b>eve</b>'
        xss_tag = 'tag"<x>'
        sql_text = "'; DROP TABLE messages; --"

        c.notes.post_message(self.db, xss_author, xss_text, xss_tag)
        c.notes.post_message(self.db, "alice", sql_text, "unit/exe")
        c.notes.publish_discovery(
            self.db,
            xss_author,
            xss_text,
            f"evidence {xss_attr} javascript:alert(3)",
            "unit/exe",
        )
        # Non-unverified discovery should NOT appear in Unverified Discoveries.
        self.db.execute(
            "INSERT INTO discoveries (author, text, evidence, tag, status, created_at) "
            "VALUES ('alice', 'already verified secret item', 'ev', 'unit/exe', 'verified', '2026-12-30T00:00:00Z')"
        )

        # Also check malicious worker/reason strings on tasks and results.
        m = make_manifest(0x90, 8, name="exe/<script>")
        c.enqueue(self.db, m)
        attempt = c.claim(self.db, xss_author)["attempt"]
        c.finish(self.db, attempt, xss_author, stopped=True, reason=xss_attr, usage=None)

        self._server_addr = self._start_server()
        status, _, body = self._request("GET", "/")
        self.assertEqual(status, 200)

        # Raw dangerous HTML must NEVER appear unescaped.
        self.assertNotIn("<script>", body)
        self.assertNotIn("<img src=x", body)
        self.assertNotIn("<svg/onload", body)
        self.assertNotIn("<b>eve</b>", body)
        self.assertNotIn("already verified secret item", body)

        # Escaped literal text IS present.
        self.assertIn("&lt;script&gt;alert(&quot;xss&quot;)&lt;/script&gt;", body)
        self.assertIn("&lt;img src=x onerror=alert(1)&gt;", body)
        self.assertIn("&quot;&gt;&lt;svg/onload=alert(2)&gt;", body)
        self.assertIn("&lt;b&gt;eve&lt;/b&gt;", body)
        self.assertIn("&#x27;; DROP TABLE messages; --", body)

        # Tag filter with SQLi/special tag stays parameterized and safe.
        status, _, filtered = self._request("GET", f"/?tag={quote(xss_tag, safe='')}")
        self.assertEqual(status, 200)
        self.assertNotIn("<script>", filtered)
        self.assertIn("&lt;script&gt;", filtered)
        self.assertNotIn("DROP TABLE messages", filtered)

        # Tag filter for unit/exe shows matching message and unverified discovery only.
        status, _, filtered = self._request("GET", "/?tag=unit%2Fexe")
        self.assertEqual(status, 200)
        self.assertIn("DROP TABLE messages", filtered)
        self.assertNotIn("already verified secret item", filtered)

    def test_missing_or_invalid_db_fails_without_creating_file(self):
        missing = self.root / "does-not-exist.sqlite"
        with self.assertRaises(FileNotFoundError):
            d.create_server(missing, port=0)
        self.assertFalse(missing.exists())

    def test_compatible_with_schema_v1_without_folder_column(self):
        v1_path = self.root / "v1.sqlite"
        with closing(sqlite3.connect(v1_path, isolation_level=None)) as db:
            db.executescript(c.SCHEMA + c.notes.SCHEMA + "\nPRAGMA user_version=1;")
        with closing(d.connect_readonly(v1_path)) as ro:
            snap = d.build_snapshot(ro)
        self.assertEqual(snap["counts"]["total"], 0)
        self.assertEqual(snap["bytes"]["verified_raw_bytes"], 0)
        self.assertEqual(snap["tokens"]["total_tokens"], 0)
        self.assertTrue(snap["tokens"]["is_complete"])
        html_out = d.render_html(snap)
        self.assertIn("No active tasks.", html_out)
        self.assertIn("No board messages yet.", html_out)
        self.assertIn("No unverified discoveries yet.", html_out)

    def test_paleo_easter_egg_csp_hash_matches_rendered_script(self):
        self._server_addr = self._start_server()
        status, headers, body = self._request("GET", "/")
        self.assertEqual(status, 200)
        self.assertIn('id="paleo-trigger"', body)

        match = re.search(r'<script id="paleo-mode">([\s\S]*?)</script>', body)
        self.assertIsNotNone(match, "Expected inline paleo-mode script block")
        script_body = match.group(1)
        self.assertNotIn("$", script_body, "Script must not contain $ so Template.substitute preserves CSP hash")

        digest = base64.b64encode(hashlib.sha256(script_body.encode("utf-8")).digest()).decode("ascii")
        csp = headers["Content-Security-Policy"]
        self.assertIn(f"script-src 'sha256-{digest}'", csp)
        self.assertNotIn("script-src 'unsafe-inline'", csp)


if __name__ == "__main__":
    unittest.main()
