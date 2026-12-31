import io
import json
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import improve


SAMPLE_HEADER = """\
#pragma once
struct Pair32 {
    int a;
    int b;
};
"""

SAMPLE_CPP = """\
#include "exe/sample.h"

struct Counter {
    int m_count;
    int m_items[4];
    int Pop();
};

// FUNCTION: SpinTires.exe 0x00401000 ?Pop@Counter@@QAEHXZ size=16
int Counter::Pop() {
    m_count--;
    return m_items[m_count];
}

// FUNCTION: SpinTires.exe 0x00401020 _CopyPair size=24
void CopyPair(Pair32* dst, Pair32* src) {
    dst->a = src->a;
    dst->b = src->b;
}

// FUNCTION: SpinTires.exe 0x00401040 _ExactFn size=8
int ExactFn(int x) {
    return x;
}

// Blocked: 0x00401060 LTCG wall
// FUNCTION: SpinTires.exe 0x00401060 _BlockedFn size=20
int BlockedFn(int x) {
    return x + 1;
}

// FUNCTION: SpinTires.exe 0x00401080 ??_GThunk@@UAEPAXI@Z size=12
// FUNCTION: SpinTires.exe 0x00401090 _AfterThunk size=12
int AfterThunk(int x) {
    return x + 2;
}
"""


def _make_fake_repo(tmp: Path) -> tuple[Path, dict]:
    (tmp / "decomp/include/exe").mkdir(parents=True)
    (tmp / "decomp/src/exe").mkdir(parents=True)
    (tmp / "decomp/build").mkdir(parents=True)
    (tmp / "decomp/include/exe/sample.h").write_text(SAMPLE_HEADER, encoding="utf-8")
    (tmp / "decomp/src/exe/sample.cpp").write_text(SAMPLE_CPP, encoding="utf-8")
    report = {
        "units": [
            {
                "name": "exe/sample",
                "metadata": {"source_path": "src/exe/sample.cpp"},
                "functions": [
                    {"name": "?Pop@Counter@@QAEHXZ", "size": 16, "fuzzy_match_percent": 59.0},
                    {"name": "_CopyPair", "size": 24, "fuzzy_match_percent": 82.5},
                    {"name": "_ExactFn", "size": 8, "fuzzy_match_percent": 100.0},
                    {"name": "_BlockedFn", "size": 20, "fuzzy_match_percent": 12.0},
                    {"name": "??_GThunk@@UAEPAXI@Z", "size": 12, "fuzzy_match_percent": 0.0},
                    {"name": "_AfterThunk", "size": 12, "fuzzy_match_percent": 40.0},
                ],
            }
        ]
    }
    (tmp / "decomp/build/report.json").write_text(json.dumps(report), encoding="utf-8")
    return tmp, report


class ImproveSelectionTests(unittest.TestCase):
    def setUp(self):
        td = tempfile.TemporaryDirectory()
        self.addCleanup(td.cleanup)
        self.root, self.report = _make_fake_repo(Path(td.name))

    def test_select_candidates_orders_and_filters_blockers_and_thunks(self):
        cands = improve.select_candidates(self.root, report=self.report, order="low-score")
        syms = [c["symbol"] for c in cands]
        # ExactFn (100%), BlockedFn (documented blocker), and ??_GThunk (no body) excluded.
        self.assertEqual(syms, ["_AfterThunk", "?Pop@Counter@@QAEHXZ", "_CopyPair"])

        near = improve.select_candidates(self.root, report=self.report, order="near-miss")
        self.assertEqual([c["symbol"] for c in near], ["_CopyPair", "?Pop@Counter@@QAEHXZ", "_AfterThunk"])

        smallest = improve.select_candidates(self.root, report=self.report, order="smallest")
        self.assertEqual([c["symbol"] for c in smallest], ["_AfterThunk", "?Pop@Counter@@QAEHXZ", "_CopyPair"])

        with_blocked = improve.select_candidates(
            self.root, report=self.report, order="low-score", include_blocked=True
        )
        self.assertEqual(with_blocked[0]["symbol"], "_BlockedFn")

    def test_dirty_sources_excluded_unless_allowed(self):
        src = (self.root / "decomp/src/exe/sample.cpp").resolve()
        with patch.object(improve, "dirty_sources", return_value={src}):
            self.assertEqual(improve.select_candidates(self.root, report=self.report), [])
            allowed = improve.select_candidates(self.root, report=self.report, allow_dirty=True)
            self.assertEqual(len(allowed), 3)

    def test_plan_batches_respects_limit_and_batch_size(self):
        cands = [
            {"unit": "exe/a", "module": "SpinTires.exe", "source": "src/exe/a.cpp", "symbol": "s1", "score": 10.0, "size": 10, "address": "0x1", "demangled": "s1"},
            {"unit": "exe/b", "module": "SpinTires.exe", "source": "src/exe/b.cpp", "symbol": "s2", "score": 20.0, "size": 10, "address": "0x2", "demangled": "s2"},
            {"unit": "exe/a", "module": "SpinTires.exe", "source": "src/exe/a.cpp", "symbol": "s3", "score": 30.0, "size": 10, "address": "0x3", "demangled": "s3"},
            {"unit": "exe/a", "module": "SpinTires.exe", "source": "src/exe/a.cpp", "symbol": "s4", "score": 40.0, "size": 10, "address": "0x4", "demangled": "s4"},
            {"unit": "exe/c", "module": "SpinTires.exe", "source": "src/exe/c.cpp", "symbol": "s5", "score": 50.0, "size": 10, "address": "0x5", "demangled": "s5"},
        ]
        batches = improve.plan_batches(cands, limit=2, batch_size=2)
        self.assertEqual([b["unit"] for b in batches], ["exe/a", "exe/b"])
        self.assertEqual([c["symbol"] for c in batches[0]["candidates"]], ["s1", "s3"])
        self.assertEqual([c["symbol"] for c in batches[1]["candidates"]], ["s2"])


class ImprovePromptAndParseTests(unittest.TestCase):
    def setUp(self):
        td = tempfile.TemporaryDirectory()
        self.addCleanup(td.cleanup)
        self.root, self.report = _make_fake_repo(Path(td.name))

    def test_extract_type_context_reads_cpp_and_header(self):
        spans = improve.batch.bodies(SAMPLE_CPP, ["?Pop@Counter@@QAEHXZ", "_CopyPair"])
        ctx = improve.extract_type_context(SAMPLE_CPP, spans, self.root)
        self.assertIn("struct Counter", ctx)
        self.assertIn("struct Pair32", ctx)

    def test_build_prompt_trims_to_budget(self):
        cands = improve.select_candidates(self.root, report=self.report, order="low-score")
        batches = improve.plan_batches(cands, limit=1, batch_size=2)
        b = batches[0]
        syms = [c["symbol"] for c in b["candidates"]]
        spans = improve.batch.bodies(SAMPLE_CPP, syms)
        anns = {c["symbol"]: {"address": c["address"], "size": c["size"]} for c in b["candidates"]}
        big_diff = "TARGET (100B, match=0.0%):\n" + ("  !! mov eax, ebx\n" * 200) + "BASE (100B, match=0.0%):\n" + ("  !! mov ecx, edx\n" * 200)
        diffs = {s: big_diff for s in syms}
        scores = {c["symbol"]: c["score"] for c in b["candidates"]}
        prompt, included = improve.build_prompt(
            b, SAMPLE_CPP, spans, anns, diffs, scores, self.root, max_chars=2600
        )
        self.assertLessEqual(len(prompt), 2600)
        self.assertTrue(included)

    def test_parse_proposals_filters_unsafe_and_quality_issues(self):
        spans = improve.batch.bodies(SAMPLE_CPP, ["?Pop@Counter@@QAEHXZ", "_CopyPair"])
        anns = {
            "?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16},
            "_CopyPair": {"address": "0x00401020", "size": 24},
        }
        reply = '```json\n' + json.dumps({
            "0x00401000": [
                "{ const int n = m_count; m_count = n - 1; return m_items[n - 1]; }",
                "{ volatile int x = m_count; return x; }",
                "{}",
            ],
            "0x00401020": [
                "{ *dst = *src; }",
                "{ __debugbreak(); }",
            ],
            "0x99999999": ["{ return; }"],
        }) + "\n```"
        props, warns = improve.parse_proposals(reply, spans, anns)
        self.assertEqual(len(props["?Pop@Counter@@QAEHXZ"]), 1)
        self.assertEqual(len(props["_CopyPair"]), 1)
        self.assertGreaterEqual(len(warns), 4)


class ImproveEvaluationAndRunTests(unittest.TestCase):
    def setUp(self):
        td = tempfile.TemporaryDirectory()
        self.addCleanup(td.cleanup)
        self.root, self.report = _make_fake_repo(Path(td.name))

    def test_sandbox_command_uses_unshare_all_and_binds_folder(self):
        folder = self.root / "decomp/build/eval-test"
        folder.mkdir(parents=True)
        cmd = improve.sandbox_command(folder, root=self.root)
        self.assertEqual(cmd[0], "bwrap")
        self.assertIn("--unshare-all", cmd)
        self.assertIn("--eval-sandbox", cmd)
        self.assertIn(str(folder), cmd)

    def test_evaluate_trials_accepts_strict_win_and_rejects_regression(self):
        stage = self.root / "stage"
        target = stage / "decomp/src/exe/sample.cpp"
        target.parent.mkdir(parents=True)
        target.write_text(SAMPLE_CPP, encoding="utf-8")
        anns = {
            "?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16},
            "_CopyPair": {"address": "0x00401020", "size": 24},
        }
        base_scores = {"?Pop@Counter@@QAEHXZ": 59.0, "_CopyPair": 82.5}

        def fake_build(_stage, _unit):
            txt = target.read_text(encoding="utf-8")
            if "REGRESS" in txt:
                return target, "SpinTires.exe", anns, {"?Pop@Counter@@QAEHXZ": 100.0, "_CopyPair": 70.0}
            if "const int n = m_count;" in txt:
                return target, "SpinTires.exe", anns, {"?Pop@Counter@@QAEHXZ": 100.0, "_CopyPair": 82.5}
            return target, "SpinTires.exe", anns, dict(base_scores)

        props = {
            "?Pop@Counter@@QAEHXZ": [
                "{ int REGRESS = m_count - 1; m_count = REGRESS; return m_items[REGRESS]; }",
                "{ const int n = m_count; m_count = n - 1; return m_items[n - 1]; }",
            ]
        }
        with patch.object(improve, "build_unit", side_effect=fake_build):
            best_text, best_scores, trials = improve._evaluate_trials_in_stage(
                stage, target, "exe/sample", "SpinTires.exe", anns, SAMPLE_CPP, base_scores, props
            )
        self.assertEqual(best_scores["?Pop@Counter@@QAEHXZ"], 100.0)
        self.assertIn("const int n = m_count;", best_text)
        self.assertFalse(trials[0]["accepted"])
        self.assertIn("regressed", trials[0]["error"])
        self.assertTrue(trials[1]["accepted"])

    def test_run_batch_zero_token_when_pre_permute_solves(self):
        cands = improve.select_candidates(self.root, report=self.report, symbol="?Pop@Counter@@QAEHXZ")
        b = improve.plan_batches(cands, limit=1, batch_size=1)[0]
        src_path = self.root / "decomp/src/exe/sample.cpp"
        improved = SAMPLE_CPP.replace(
            "{\n    m_count--;\n    return m_items[m_count];\n}",
            "{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}",
        )
        propose_called = []

        def fake_propose(*args, **kwargs):
            propose_called.append(args)
            return "sid", "{}"

        def fake_sandbox(folder, root, unit, source_rel, source_text, targets, **kwargs):
            return {
                "module": "SpinTires.exe",
                "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                "scores": {"?Pop@Counter@@QAEHXZ": 100.0},
                "trials": [{"phase": "pre-permute", "symbol": "?Pop@Counter@@QAEHXZ", "accepted": True}],
                "diffs": {},
                "changed": True,
                "candidate_text": improved,
            }

        outcome = improve.run_batch(
            b, root=self.root, apply_wins=True, propose_fn=fake_propose, sandbox_fn=fake_sandbox
        )
        self.assertEqual(propose_called, [])
        self.assertTrue(outcome["applied"])
        self.assertEqual(outcome["exact_bytes_gained"], 16)
        self.assertEqual(src_path.read_text(encoding="utf-8"), improved)
        self.assertTrue((Path(outcome["folder"]) / "candidate.patch").is_file())

    def test_run_batch_patch_only_and_conflict_guard(self):
        cands = improve.select_candidates(self.root, report=self.report, symbol="?Pop@Counter@@QAEHXZ")
        b = improve.plan_batches(cands, limit=1, batch_size=1)[0]
        src_path = self.root / "decomp/src/exe/sample.cpp"
        improved = SAMPLE_CPP.replace(
            "{\n    m_count--;\n    return m_items[m_count];\n}",
            "{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}",
        )
        diff_txt = "TARGET (16B, match=59.0%):\n  !! mov eax, [ecx]\nBASE (16B, match=59.0%):\n  !! dec [ecx]\n"

        def make_sandbox(mutate_disk=False):
            def _sb(folder, root, unit, source_rel, source_text, targets, **kwargs):
                if kwargs["mode"] == "baseline":
                    return {
                        "module": "SpinTires.exe",
                        "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                        "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                        "scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                        "trials": [],
                        "diffs": {"?Pop@Counter@@QAEHXZ": diff_txt},
                        "changed": False,
                        "candidate_text": source_text,
                    }
                if mutate_disk:
                    src_path.write_text(SAMPLE_CPP + "\n// concurrent edit\n", encoding="utf-8")
                return {
                    "module": "SpinTires.exe",
                    "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                    "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "scores": {"?Pop@Counter@@QAEHXZ": 100.0},
                    "trials": [{"phase": "round1", "symbol": "?Pop@Counter@@QAEHXZ", "accepted": True}],
                    "diffs": {},
                    "changed": True,
                    "candidate_text": improved,
                }
            return _sb

        def fake_propose(folder, prompt, timeout, effort, **kwargs):
            return "sid-1", json.dumps({
                "0x00401000": ["{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}"]
            })

        # Patch-only must not touch src_path.
        out_patch = improve.run_batch(
            b, root=self.root, apply_wins=False, propose_fn=fake_propose, sandbox_fn=make_sandbox(False)
        )
        self.assertFalse(out_patch["applied"])
        self.assertEqual(len(out_patch["wins"]), 1)
        self.assertEqual(src_path.read_text(encoding="utf-8"), SAMPLE_CPP)

        # Concurrent disk edit must be detected and not overwritten.
        out_conflict = improve.run_batch(
            b, root=self.root, apply_wins=True, propose_fn=fake_propose, sandbox_fn=make_sandbox(True)
        )
        self.assertFalse(out_conflict["applied"])
        self.assertTrue(out_conflict["conflict"])
        self.assertIn("// concurrent edit", src_path.read_text(encoding="utf-8"))

    def test_run_batch_ai_review_rejection_blocks_apply(self):
        cands = improve.select_candidates(self.root, report=self.report, symbol="?Pop@Counter@@QAEHXZ")
        b = improve.plan_batches(cands, limit=1, batch_size=1)[0]
        src_path = self.root / "decomp/src/exe/sample.cpp"
        improved = SAMPLE_CPP.replace(
            "{\n    m_count--;\n    return m_items[m_count];\n}",
            "{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}",
        )
        diff_txt = "TARGET (16B, match=59.0%):\n  !! mov eax, [ecx]\nBASE (16B, match=59.0%):\n  !! dec [ecx]\n"

        def fake_sb(folder, root, unit, source_rel, source_text, targets, **kwargs):
            if kwargs["mode"] == "baseline":
                return {
                    "module": "SpinTires.exe",
                    "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                    "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "trials": [],
                    "diffs": {"?Pop@Counter@@QAEHXZ": diff_txt},
                    "changed": False,
                    "candidate_text": source_text,
                }
            return {
                "module": "SpinTires.exe",
                "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                "scores": {"?Pop@Counter@@QAEHXZ": 100.0},
                "trials": [{"phase": "round1", "symbol": "?Pop@Counter@@QAEHXZ", "accepted": True}],
                "diffs": {},
                "changed": True,
                "candidate_text": improved,
            }

        def fake_propose(folder, prompt, timeout, effort, **kwargs):
            return "sid-1", json.dumps({
                "0x00401000": ["{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}"]
            })

        with patch.object(
            improve, "ai_review_patch", return_value=("sid-rev", {"verdict": "reject", "issues": ["unclear"]})
        ):
            out = improve.run_batch(
                b, root=self.root, apply_wins=True, ai_review=True, propose_fn=fake_propose, sandbox_fn=fake_sb
            )
        self.assertFalse(out["applied"])
        self.assertEqual(out["review"]["verdict"], "reject")
        self.assertEqual(src_path.read_text(encoding="utf-8"), SAMPLE_CPP)

    def test_run_batch_bounded_refine_runs_once_when_improved(self):
        cands = improve.select_candidates(self.root, report=self.report, symbol="?Pop@Counter@@QAEHXZ")
        b = improve.plan_batches(cands, limit=1, batch_size=1)[0]
        mid_body = "{\n    int n = m_count - 1;\n    m_count = n;\n    return m_items[n];\n}"
        final_body = "{\n    const int n = m_count;\n    m_count = n - 1;\n    return m_items[n - 1];\n}"
        mid_text = SAMPLE_CPP.replace("{\n    m_count--;\n    return m_items[m_count];\n}", mid_body)
        final_text = SAMPLE_CPP.replace("{\n    m_count--;\n    return m_items[m_count];\n}", final_body)
        diff_txt = "TARGET (16B, match=85.0%):\n  !! mov eax, [ecx]\nBASE (16B, match=85.0%):\n  !! dec [ecx]\n"
        calls = []

        def fake_sb(folder, root, unit, source_rel, source_text, targets, **kwargs):
            if kwargs["mode"] == "baseline":
                return {
                    "module": "SpinTires.exe",
                    "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                    "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "trials": [],
                    "diffs": {"?Pop@Counter@@QAEHXZ": diff_txt},
                    "changed": False,
                    "candidate_text": source_text,
                }
            if kwargs["tag"] == "round1":
                return {
                    "module": "SpinTires.exe",
                    "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                    "baseline_scores": {"?Pop@Counter@@QAEHXZ": 59.0},
                    "scores": {"?Pop@Counter@@QAEHXZ": 85.0},
                    "trials": [{"phase": "round1", "symbol": "?Pop@Counter@@QAEHXZ", "accepted": True}],
                    "diffs": {"?Pop@Counter@@QAEHXZ": diff_txt},
                    "changed": True,
                    "candidate_text": mid_text,
                }
            return {
                "module": "SpinTires.exe",
                "annotations": {"?Pop@Counter@@QAEHXZ": {"address": "0x00401000", "size": 16}},
                "baseline_scores": {"?Pop@Counter@@QAEHXZ": 85.0},
                "scores": {"?Pop@Counter@@QAEHXZ": 100.0},
                "trials": [{"phase": "round2", "symbol": "?Pop@Counter@@QAEHXZ", "accepted": True}],
                "diffs": {},
                "changed": True,
                "candidate_text": final_text,
            }

        def fake_propose(folder, prompt, timeout, effort, **kwargs):
            calls.append((kwargs["name"], effort))
            body = mid_body if kwargs["name"] == "round1" else final_body
            return f"sid-{len(calls)}", json.dumps({"0x00401000": [body]})

        out = improve.run_batch(
            b, root=self.root, effort="low", refine=True, apply_wins=True,
            propose_fn=fake_propose, sandbox_fn=fake_sb,
        )
        self.assertEqual(calls, [("round1", "low"), ("round2", "low")])
        self.assertTrue(out["applied"])
        self.assertEqual(out["exact_bytes_gained"], 16)



    def test_partial_local_wins_publish_unless_local_only(self):
        outcome = dict(folder=str(self.root), applied=True, exact_bytes_gained=0)
        for flags, expected in (([], 1), (["--local-only"], 0)):
            with patch.object(improve, "select_candidates", return_value=[{}]), \
                 patch.object(improve, "plan_batches", return_value=[{}]), \
                 patch.object(improve.isolated_score, "preflight"), \
                 patch.object(improve.signal, "signal"), \
                 patch.object(improve.subprocess, "check_output", return_value="a" * 40), \
                 patch.object(improve, "run_batch", return_value=outcome), \
                 patch.object(improve, "format_summary", return_value="summary"), \
                 patch("publish.enabled", return_value=True), patch("publish.publish") as publish:
                self.assertEqual(improve.main(flags), 0)
                self.assertEqual(publish.call_count, expected)
                if expected:
                    publish.assert_called_once_with([], improvements=[self.root], push=True)


if __name__ == "__main__":
    unittest.main()
