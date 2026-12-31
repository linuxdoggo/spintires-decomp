from collections import defaultdict
from types import SimpleNamespace
import struct
import unittest

import semantic


class SemanticTests(unittest.TestCase):
    def test_graph_uses_image_base_and_deduplicates(self):
        rows = {0x401000:dict(rva="1000", callees="00001010,00001010,00002000"),
                0x401010:dict(rva="1010", callees="")}
        incoming, outgoing = semantic.edges(rows, 0x400000)
        self.assertEqual(incoming[0x401010], {0x401000})
        self.assertEqual(outgoing[0x401000], {0x401010, 0x402000})
        with self.assertRaises(ValueError):
            semantic.edges(rows, 0x10000000)

    def test_table_bytes_and_trailing_nonpointer(self):
        pe = SimpleNamespace(image_base=0x400000, data=bytearray(256), rva_to_off=lambda r:r)
        struct.pack_into("<III", pe.data, 12, 0x400040, 0x401000, 0x1010)
        struct.pack_into("<I", pe.data, 76, 0x400080)
        pe.data[136:140] = b"abc\0"
        table = dict(vtable_rva="10", col_rva="40", type_descriptor_rva="80", mangled="abc",
                     methods=["1000","1010"])
        slots = semantic.tables(pe, dict(vtables=[table]))
        self.assertEqual(list(slots), [0x401000])
        self.assertEqual(slots[0x401000][0][0]["methods"], ["1000"])
        pe.data[16] = 1
        with self.assertRaises(ValueError):
            semantic.tables(pe, dict(vtables=[table]))

    def test_annotation_scope(self):
        index = semantic.Index.__new__(semantic.Index)
        index.module = "SpinTires.exe"
        index.sources = defaultdict(list)
        index.annotations("sample.cpp", "// FUNCTION: Game.dll 0x1000 skip size=2\n"
                          "// FUNCTION: SpinTires.exe 0x402000 read size=4", "checkout")
        self.assertEqual(list(index.sources), [0x402000])
        self.assertEqual(index.sources[0x402000][0]["line"], 2)

    def test_related_priorities_and_bound(self):
        index = semantic.Index.__new__(semantic.Index)
        index.rows = {i:dict(status="ok", bytes=64) for i in range(10)}
        index.describe = lambda va: dict(tables=[dict(methods=["0x1","0x2","0xff"],
            table_literal_candidates=[dict(function="0x3")])],
            callers=["0x2","0x4","0x5"], callees=["0x6","0x7"])
        self.assertEqual(index.related(1), [1,2,3,4,5,6])

    def test_research_separates_turns_and_caps_input(self):
        import tempfile
        from pathlib import Path
        from unittest.mock import patch
        def fake(folder, prompt, timeout, effort):
            (folder/"session.txt").write_text(folder.name)
            return "draft claim"
        with tempfile.TemporaryDirectory() as work, patch("batch.propose", side_effect=fake) as run, \
                patch("runner.usage", return_value={}), patch("builtins.print"):
            semantic.research(Path(work), {"test": 1})
            self.assertEqual(run.call_count, 2)
            self.assertNotIn("draft claim", run.call_args_list[0].args[1])
            self.assertIn("draft claim", run.call_args_list[1].args[1])
            self.assertTrue((Path(work)/"usage.json").exists())
            with self.assertRaises(ValueError):
                semantic.research(Path(work), {"test":"x"*28000})
            self.assertEqual(run.call_count, 2)

    def test_context_rechecks_observations_and_omits_model_text(self):
        import research
        from unittest.mock import Mock, patch
        client = Mock()
        item = {"facts":["RTTI invented", "0x401010 flds [eax+0x10]"], "unverified_hypothesis":"follow me"}
        client.call.return_value = {"0x401000":[item]}
        task = dict(unit=dict(module="Game.dll"), retail_sha256="hash", targets={"0x401000":12})
        evidence = dict(assembly=["401010 flds 0x10(%eax)"],tables=[],callees=[])
        with patch("research.index_for", return_value=SimpleNamespace(sha="hash")), \
                patch("research.describe",return_value=evidence):
            text = research.context(client, task)
            self.assertIn("0x401010 flds", text)
            self.assertNotIn("invented",text)
            self.assertNotIn("follow me",text)
            task["retail_sha256"] = "other"
            self.assertEqual(research.context(client, task), "")

    def test_facts_extracts_memory_accesses_and_caps(self):
        import research
        entry = dict(
            tables=[dict(decorated=".?AVExample@@", table="0x00c00000", slot=2, slot_va="0x00c00008")],
            assembly=[
                "96bae8 cmpb $0x0, 0x4(%eax)",
                "96baee movl 0x18(%ecx), %edx",
                "96baf3 incl 0x1c(%ecx)",
                "96baf6 movl %eax, 0x18(%ecx)",
            ],
            callees=["0x00401000"],
        )
        observed = research.facts(entry)
        self.assertIn("RTTI .?AVExample@@ table 0x00c00000 slot 2 at 0x00c00008", observed)
        self.assertIn("0x96bae8 cmpb access [eax+0x4]", observed)
        self.assertIn("0x96baee movl load [ecx+0x18]", observed)
        self.assertIn("0x96baf3 incl access [ecx+0x1c]", observed)
        self.assertIn("0x96baf6 movl store [ecx+0x18]", observed)
        self.assertIn("Exported callee 0x00401000", observed)

    def test_summarize_normalizes_fenced_multiline_and_long_text(self):
        import json
        import knowledge
        import research
        data = dict(
            revision="a" * 40,
            functions=[dict(va="0x00401000", tables=[], assembly=[], callees=[])],
        )
        long_hyp = "First line.\nSecond\tline. " + ("word " * 130)
        long_q = "Check\r\nthis:\n" + ("q" * 520)
        payload = json.dumps(dict(hypothesis=long_hyp, question=long_q))
        for reply in (
            f"```JSON\n{payload}\n```",
            f"Here is the summary:\n```json\n{payload}\n```\nDone.",
            f"Summary follows: {payload} (end)",
        ):
            report = research.summarize(data, reply, {"draft": {"groups": [{"total_tokens": 12}]}})
            knowledge.validate(report, 0x00401000)
            self.assertEqual(len(report["hypothesis"]), 500)
            self.assertTrue(report["hypothesis"].endswith("..."))
            self.assertNotIn("\n", report["hypothesis"])
            self.assertNotIn("\t", report["hypothesis"])
            self.assertEqual(len(report["question"]), 500)
            self.assertTrue(report["question"].endswith("..."))
            self.assertNotIn("\n", report["question"])
            self.assertNotIn("\r", report["question"])
            self.assertEqual(report["tokens"], 12)
            self.assertFalse(report["incomplete"])

    def test_context_emits_offline_facts_without_coordinator_report(self):
        import research
        from unittest.mock import Mock, patch
        client = Mock()
        client.call.return_value = {}
        task = dict(unit=dict(module="SpinTires.exe"), retail_sha256="hash", targets={"0x00740840": 85})
        evidence = dict(
            assembly=["74084a flds 0x1c(%edx)"],
            tables=[dict(decorated=".?AVhkpSimpleClosestContactCollector@@", table="0x00bfaf7c", slot=1, slot_va="0x00bfaf80")],
            callees=[],
        )
        with patch("research.index_for", return_value=SimpleNamespace(sha="hash")), \
                patch("research.describe", return_value=evidence):
            text_remote = research.context(client, task)
            text_offline = research.context(None, task)
        self.assertIn("hkpSimpleClosestContactCollector", text_remote)
        self.assertEqual(text_remote, text_offline)
