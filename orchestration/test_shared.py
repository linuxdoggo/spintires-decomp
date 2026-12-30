import base64
from concurrent.futures import ThreadPoolExecutor
from contextlib import closing
from io import BytesIO
import json
from pathlib import Path
import tempfile
import unittest

import accounts
import coordinator
from remote import Remote
import shared
from test_coordinator import manifest


class SharedTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.keys = self.root / "private"
        accounts.generate(self.keys, "https://example.invalid", ["alice", "riley"])
        self.users = shared.credentials(self.keys / "server-keys.json")
        self.db = self.root / "state.sqlite"
        self.app = shared.application(self.db, self.users)
        self.task = manifest()
        self.task["unit"]["no_sse2"] = True

    def request(self, route, name="alice", expected=200, **data):
        status = []
        raw = json.dumps(data).encode()
        key = self.users.get(name, {}).get("token", "bad")
        get = route.startswith("/")
        auth = "Basic " + base64.b64encode(f"{name}:{key}".encode()).decode() if get else "Bearer " + key
        env = dict(PATH_INFO=route if get else "/v1/" + route, HTTP_AUTHORIZATION=auth,
                   CONTENT_TYPE="application/json", CONTENT_LENGTH=str(len(raw)),
                   REQUEST_METHOD="GET" if get else "POST", QUERY_STRING="")
        env["wsgi.input"] = BytesIO(raw)
        result = b"".join(self.app(env, lambda code, headers: status.append(code)))
        self.assertEqual(int(status[0].split()[0]), expected)
        return result if route == "/" else json.loads(result)

    def test_permissions(self):
        self.request("/", "unknown", 401)
        self.request("/", "alice", 401)
        self.request("/", "alice-reader")
        self.request("claim", "unknown", 401)
        self.request("claim", "alice-research", 403)
        self.request("enqueue", "alice-reader", 403, manifest=self.task)
        args = dict(text="review", tag="test")
        for role in ["alice", "alice-reader"]:
            with self.assertRaises(PermissionError):
                shared.dispatch(self.db, role, self.users[role]["role"], "tool",
                                dict(name="post_message", args=args))

    def test_selection_ranges(self):
        self.request("enqueue", manifest=self.task)
        self.request("ranges", "alice-reader", 403, module="SpinTires.exe")
        self.assertEqual(self.request("ranges", "riley", module="SpinTires.exe"), [[16, 24]])
        self.assertEqual(self.request("ranges", "riley", module="Game.dll"), [])

    def test_notes(self):
        def tool(user, name, args):
            return shared.dispatch(self.db, user, self.users[user]["role"], "tool",
                                   dict(name=name, args=args))
        tool("alice-research", "post_message", dict(text="hello", tag="test"))
        reply = tool("riley-reader", "read_board", {})
        self.assertIn("alice-research", str(reply))
        self.assertIn("hello", str(reply))
        self.assertTrue(tool("alice-research", "post_message",
                             dict(text="x", tag="test", author="riley"))["isError"])

    def test_race_restart_and_lost_response(self):
        task = self.request("enqueue", manifest=self.task)
        self.assertEqual(task, self.request("enqueue", manifest=self.task))
        with ThreadPoolExecutor(2) as pool:
            jobs = list(pool.map(lambda name: self.request("claim", name), ["alice", "riley"]))
        self.assertEqual(sum(bool(job) for job in jobs), 1)
        owner, other = ("alice", "riley") if jobs[0] else ("riley", "alice")
        job = jobs[0] or jobs[1]
        self.app = shared.application(self.db, self.users)
        self.assertEqual(job, self.request("active", owner))
        self.request("claim", owner, 409)
        data = dict(attempt=job["attempt"], receipt=job["receipt"], reason="scored", stopped=True,
                    report=dict(manifest=self.task, scores={"functions": [{"address":"0x10","size":8}]},
                                triage={}))
        self.request("finish", other, 409, **data)
        self.request("finish", owner, 409, **dict(data, receipt="stale"))
        self.request("finish", owner, 409, **dict(data, stopped=False))
        self.request("finish", owner, 409, **dict(data, report=dict(data["report"], manifest={})))
        self.assertEqual(self.request("finish", owner, **data), "review")
        self.request("requeue", owner, task=task)
        new = self.request("claim", other)
        self.assertEqual(self.request("finish", owner, **data), "review")
        self.assertEqual(self.request("active", other), new)
        self.assertNotIn(job["receipt"], str(self.request("/api/status", "alice-reader")))

    def test_local_recovery_record_and_submission(self):
        client = Remote(self.keys / "alice.json")
        def call(action, **data):
            return self.request(action, **data)
        client.call = call
        call("enqueue", manifest=self.task)
        attempt = client.claim()["attempt"]
        client.bind(self.root, "private-session")
        self.assertEqual(client.resume(attempt)["session"], "private-session")
        for name, value in [("task", self.task), ("triage", {"x":{"hint":"check","base":["private"]}}),
                            ("scores", {"functions":[{"address":"0x10","size":8}]})]:
            (self.root / (name+".json")).write_text(json.dumps(value))
        client.finish(attempt, "scored", {"session":"private-session","groups":[]}, self.root)
        with closing(coordinator.connect(self.db)) as db:
            row = db.execute("SELECT * FROM attempts").fetchone()
            self.assertIsNone(row["folder"])
            self.assertNotIn("private", str(dict(row)))
            self.assertNotIn(str(self.root), str(dict(row)))

    def test_profiles(self):
        path = self.keys / "alice.json"
        path.chmod(0o644)
        with self.assertRaises(ValueError):
            Remote(path)
        path.chmod(0o600)
        path.write_text(json.dumps(dict(url="http://example.invalid")))
        with self.assertRaises(ValueError):
            Remote(path)

    def scored_review(self):
        self.request("enqueue", manifest=self.task)
        job = self.request("claim")
        scores = dict(functions=[dict(address="0x10", size=8, percent=100,
                                      raw_exact=True, relocations=0, symbol="?read@Record@@QAEXXZ")])
        self.request("finish", attempt=job["attempt"], receipt=job["receipt"], stopped=True,
                     reason="scored", report=dict(manifest=self.task, scores=scores, triage={}))
        item = dict(decision="committed", reason="approved", gate="passed",
                    branch="automated/matching/review-test", commit_sha="a"*40, patch_sha256="b"*64)
        return dict(attempt=job["attempt"], report=dict(
            fingerprint=coordinator.outcomes.fingerprint(self.task, scores),
            functions={"0x00000010": item}, tokens=321, incomplete=False))

    def test_outcome_permissions_and_retry(self):
        data = self.scored_review()
        self.request("outcomes", "riley", 409, **data)
        self.request("outcomes", "alice-reader", 403, **data)
        self.request("outcomes", "alice-research", 403, **data)
        for _ in range(2):
            self.assertEqual(self.request("outcomes", **data), data["attempt"])
        data["report"]["tokens"] = 400
        self.request("outcomes", expected=409, **data)
        snap = self.request("/api/status", "riley-reader")["outcomes"]
        self.assertEqual((snap["tokens"], snap["committed_bytes"]), (321, 8))
        self.assertEqual(snap["counts"], {"committed":1})
        self.assertIn(b"review-test", self.request("/", "alice-reader"))
        tool = shared.dispatch(self.db, "riley-reader", "reader", "tool",
            dict(name="lookup_function", args=dict(module="SpinTires.exe", va="0x10")))
        self.assertIn("review-test", str(tool))
        self.assertNotIn("receipt", str(tool))
        self.request("requeue", task=1)
        self.request("claim", "riley")
        self.request("outcomes", **dict(data, report=dict(data["report"], tokens=321)))
        self.assertEqual(self.request("/api/status", "alice-reader")["outcomes"]["counts"], {})

    def test_invalid_outcomes_roll_back(self):
        data = self.scored_review()
        report = data["report"]
        original = report["functions"]["0x00000010"]
        for change in (dict(gate="failed"), dict(branch="/home/private"),
                       dict(extra="reply"), dict(decision="miss", reason="miss", gate="not_run",
                       branch=None, commit_sha=None, patch_sha256=None), dict(commit_sha=None)):
            self.request("outcomes", expected=409, attempt=data["attempt"],
                         report=dict(report, functions={"0x00000010":dict(original, **change)}))
        for change in (dict(tokens=-1), dict(functions={}), dict(fingerprint="wrong")):
            self.request("outcomes", expected=409, attempt=data["attempt"], report=dict(report, **change))
        self.assertEqual(self.request("/api/status", "alice-reader")["outcomes"]["tokens"], 0)
        self.request("outcomes", **data)

    def test_superseded_review(self):
        data = self.scored_review()
        self.request("requeue", task=1)
        self.request("outcomes", expected=409, **data)

    def test_publish_requires_own_gated_commit(self):
        data = self.scored_review()
        link = dict(local="a"*40, github="c"*40)
        self.request("publication", expected=409, **link)
        self.request("outcomes", **data)
        self.request("publication", "riley", 409, **link)
        self.request("publication", "alice-reader", 403, **link)
        for _ in range(2):
            self.request("publication", **link)
        self.request("publication", expected=409, local="a"*40, github="d"*40)
        self.assertIn(b"spintires-decomp/commit/" + b"c"*40, self.request("/", "alice-reader"))

    def test_research_is_separate_and_retry_safe(self):
        self.task["retail_sha256"] = "a"*64
        self.request("enqueue", manifest=self.task)
        match = self.request("claim")
        key = dict(module="SpinTires.exe", sha="a"*64)
        self.request("semantic_claim", "alice", 403, va=16, **key)
        self.request("semantic_claim", "alice-reader", 403, va=16, **key)
        self.assertIsNone(self.request("semantic_claim", "alice-research", va=33, **key))
        claim = self.request("semantic_claim", "alice-research", va=16, **key)
        self.assertIsNone(self.request("semantic_claim", "riley-research", va=16, **key))
        report = dict(revision="b"*40, tokens=17, incomplete=False, hypothesis="<script>untrusted</script>",
                      question="What writes it?", facts={"0x00000010":["A"],"0x00000020":["B"]})
        self.request("semantic_finish", "riley-research", 409, report=report, **claim)
        self.request("semantic_finish", "alice-research", 409, report=dict(report,raw="secret"), **claim)
        for _ in range(2):
            self.request("semantic_finish", "alice-research", report=report, **claim)
        self.request("semantic_finish", "alice-research", 409, report=dict(report,tokens=19), **claim)
        self.assertEqual(self.request("active"), match)
        self.assertEqual(self.request("semantic_targets", "alice-research", **key), [])
        result = self.request("semantic_context", "riley", addresses=["0x20"], **key)
        self.assertEqual(result["0x20"][0]["facts"], ["B"])
        other = self.request("semantic_context", "riley", addresses=["0x20"], module=key["module"],sha="c"*64)
        self.assertEqual(other["0x20"], [])
        html = self.request("/", "alice-reader")
        self.assertNotIn(b"<script>", html)
        self.assertIn(b"&lt;script&gt;", html)
        self.assertNotIn(claim["receipt"], str(self.request("/api/status", "alice-reader")))
        reply = shared.dispatch(self.db, "riley-reader","reader","tool",
            dict(name="lookup_function",args=dict(module=key["module"],va="0x20")))
        self.assertIn("unverified_hypothesis", str(reply))

    def test_semantic_active_and_permissions(self):
        self.task["retail_sha256"] = "a" * 64
        self.request("enqueue", manifest=self.task)
        key = dict(module="SpinTires.exe", sha="a" * 64)
        self.request("semantic_active", "alice", 403)
        self.request("semantic_active", "alice-reader", 403)
        self.assertIsNone(self.request("semantic_active", "alice-research"))
        claim = self.request("semantic_claim", "alice-research", va=16, **key)
        active = self.request("semantic_active", "alice-research")
        self.assertIsNotNone(active)
        self.assertEqual(active["job"], claim["job"])
        self.assertEqual(active["receipt"], claim["receipt"])
        self.assertEqual(active["module"], "SpinTires.exe")
        self.assertEqual(active["va"], 16)
        self.assertIsNone(self.request("semantic_active", "riley-research"))
        self.request("semantic_abandon", "alice-research", **claim)
        self.assertIsNone(self.request("semantic_active", "alice-research"))

    def test_multi_claim_and_active_queries(self):
        tasks = []
        for va in (0x401000, 0x402000, 0x403000):
            m = manifest(va, f"exe/match_{va:08x}")
            m["unit"]["no_sse2"] = True
            tasks.append(self.request("enqueue", manifest=m))
        for bad in (0, 5, True, "2"):
            self.request("claim", "alice", 409, max_active=bad)
        j1 = self.request("claim", "alice", max_active=2)
        j2 = self.request("claim", "alice", max_active=2)
        self.assertNotEqual(j1["task"], j2["task"])
        self.request("claim", "alice", 409, max_active=2)
        # Another worker can claim a third SpinTires.exe batch concurrently.
        j3 = self.request("claim", "riley")
        self.assertEqual({j1["task"], j2["task"], j3["task"]}, set(tasks))
        # Default active returns latest; all=True returns all; attempt= selects one.
        self.assertEqual(self.request("active", "alice"), j2)
        self.assertEqual(self.request("active", "alice", all=True), [j2, j1])
        self.assertEqual(self.request("active", "alice", attempt=j1["attempt"]), j1)
        self.assertEqual(self.request("active", "alice", attempt=j2["attempt"]), j2)
        self.assertIsNone(self.request("active", "riley", attempt=j1["attempt"]))
        self.request("active", "alice", 409, attempt=j1["attempt"], all=True)
        # Remote client can resume a specific active attempt among multiple.
        client = Remote(self.keys / "alice.json")
        client.call = lambda action, **data: self.request(action, "alice", **data)
        client.job = j1
        client.bind(self.root, "sess-1")
        client.job = j2
        client.bind(self.root, "sess-2")
        self.assertEqual(client.resume(j1["attempt"])["session"], "sess-1")
        self.assertEqual(client.resume(j2["attempt"])["session"], "sess-2")
