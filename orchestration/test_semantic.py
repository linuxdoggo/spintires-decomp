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
