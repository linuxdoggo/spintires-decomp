from pathlib import Path
import shutil
import struct
import tempfile
import unittest
from unittest.mock import patch

import fresh
import selector


def _cand(
    va,
    size=48,
    *,
    cc="__thiscall(4)",
    ret_imm=4,
    has_ebp=False,
    has_x87=False,
    has_sse=False,
    has_branch=True,
    has_loop=True,
    has_int3=False,
    img_refs=0,
    n_insns=14,
    n_compute=8,
    has_mem=True,
    aligned16=True,
    clean_pad=True,
    vtable_classes=(),
    body=None,
    dup_index=0,
    score=None,
):
    base = selector.Candidate(
        va=va,
        size=size,
        cc=cc,
        ret_imm=ret_imm,
        has_ebp=has_ebp,
        has_x87=has_x87,
        has_sse=has_sse,
        has_branch=has_branch,
        has_loop=has_loop,
        has_int3=has_int3,
        img_refs=img_refs,
        n_insns=n_insns,
        n_compute=n_compute,
        has_mem=has_mem,
        aligned16=aligned16,
        clean_pad=clean_pad,
        vtable_classes=tuple(vtable_classes),
        body=body if body is not None else va.to_bytes(4, "little") + b"\xc3",
        dup_index=dup_index,
    )
    computed = selector.score_candidate(base) if score is None else score
    return selector.Candidate(**{**base.__dict__, "score": computed})


def _fake_pe(path: Path, image_base: int, text_rva: int, text_bytes: bytes) -> None:
    """Write a minimal valid 32-bit PE with one .text section."""
    e_lfanew = 0x80
    opt_size = 0xE0
    raw_ptr = 0x200
    raw_size = ((len(text_bytes) + 0x1FF) // 0x200) * 0x200
    buf = bytearray(raw_ptr + raw_size)
    buf[0:2] = b"MZ"
    struct.pack_into("<I", buf, 0x3C, e_lfanew)
    buf[e_lfanew : e_lfanew + 4] = b"PE\x00\x00"
    struct.pack_into("<H", buf, e_lfanew + 6, 1)  # NumberOfSections
    struct.pack_into("<H", buf, e_lfanew + 20, opt_size)  # SizeOfOptionalHeader
    struct.pack_into("<I", buf, e_lfanew + 24 + 28, image_base)  # ImageBase
    sec_off = e_lfanew + 24 + opt_size
    buf[sec_off : sec_off + 5] = b".text"
    struct.pack_into("<IIII", buf, sec_off + 8, len(text_bytes), text_rva, raw_size, raw_ptr)
    buf[raw_ptr : raw_ptr + len(text_bytes)] = text_bytes
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(buf)


class SelectorUnitTests(unittest.TestCase):
    def test_validation_and_empty_count(self):
        self.assertEqual(selector.select("SpinTires.exe", [], count=0, batch_size=3), [])
        self.assertEqual(selector.select("Game.dll", ((0x10, 0x10),), count=0, batch_size=1), [])
        with self.assertRaises(ValueError):
            selector.select("Unknown.dll", [], count=0, batch_size=1)
        for bad_kwargs in (
            dict(count=-1, batch_size=1),
            dict(count=True, batch_size=1),
            dict(count=1, batch_size=0),
            dict(count=1, batch_size=False),
            dict(count=0, batch_size=1, min_size=0, max_size=10),
            dict(count=0, batch_size=1, min_size=20, max_size=10),
        ):
            with self.assertRaises(ValueError):
                selector.select("SpinTires.exe", [], **bad_kwargs)
        for bad_excl in ([(20, 10)], [(-1, 5)], [(1,)], [(True, 10)]):
            with self.assertRaises(ValueError):
                selector.select("SpinTires.exe", bad_excl, count=0, batch_size=1)

    def test_interval_merge_and_overlap(self):
        merged = selector.normalize_excluded((r for r in [(30, 40), (10, 20), (18, 25), (50, 50)]))
        self.assertEqual(merged, [(10, 25), (30, 40)])
        starts = [s for s, _ in merged]
        self.assertFalse(selector.overlaps_any(merged, starts, 0, 10))
        self.assertTrue(selector.overlaps_any(merged, starts, 9, 11))
        self.assertTrue(selector.overlaps_any(merged, starts, 24, 26))
        self.assertFalse(selector.overlaps_any(merged, starts, 25, 30))
        self.assertTrue(selector.overlaps_any(merged, starts, 28, 35))
        self.assertFalse(selector.overlaps_any(merged, starts, 40, 60))

    def test_owned_and_documented_blocker_loading(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "decomp/src/exe/unit_a.cpp"
            src.parent.mkdir(parents=True)
            src.write_text(
                "// Blocked LTCG-ABI leaves in this range:\n"
                "//   0x00401040 (24B): EAX live-in\n"
                "//   0x00401060 (32B): caller-clean ret\n"
                "\n"
                "// Benign note mentioning 0x00401080 as a nearby helper.\n"
                "// FUNCTION: SpinTires.exe 0x00401000 ?Owned@@YAXXZ size=20\n"
                "void Owned() {}\n"
                "// FUNCTION: Game.dll 0x10001000 ?OtherMod@@YAXXZ size=16\n"
                "void OtherMod() {}\n",
                encoding="utf-8",
            )
            (root / "PROJECT.md").write_text(
                "- Proven wall: 0x004010a0 `fucomi`+`fcmov` select cannot be matched.\n"
                "- Matched cleanly: 0x00401080.\n",
                encoding="utf-8",
            )
            index = {
                0x00401000: dict(bytes="20"),
                0x00401040: dict(bytes="24"),
                0x00401060: dict(bytes="32"),
                0x00401080: dict(bytes="28"),
                0x004010A0: dict(bytes="23"),
            }
            with patch.object(selector, "ROOT", root):
                self.assertEqual(selector.load_owned_ranges("SpinTires.exe", index), [(0x401000, 0x401014)])
                blockers = selector.load_documented_blockers("SpinTires.exe", index)
                self.assertEqual(blockers, {0x00401040, 0x00401060, 0x004010A0})
                self.assertNotIn(0x00401080, blockers)

    def test_analyze_leaf_clean_abi_and_alignment_nops(self):
        # Clean __thiscall(4) loop with callee-saved push/pop, alignment NOP, partial reg write.
        insns = [
            (0x401000, b"\x56", "pushl\t%esi"),
            (0x401001, b"\x8b\x74\x24\x08", "movl\t0x8(%esp), %esi"),
            (0x401005, b"\x8b\xff", "movl\t%edi, %edi"),
            (0x401007, b"\x8a\x01", "movb\t(%ecx), %al"),
            (0x401009, b"\x3c\x41", "cmpb\t$0x41, %al"),
            (0x40100B, b"\x74\x02", "je\t0x40100f <.text+0xf>"),
            (0x40100D, b"\x89\x31", "movl\t%esi, (%ecx)"),
            (0x40100F, b"\x5e", "popl\t%esi"),
            (0x401010, b"\xc2\x04\x00", "retl\t$0x4"),
        ]
        info = selector.analyze_leaf(insns, 0x401000, 19, 0x400000, 0xD00000)
        self.assertIsNotNone(info)
        self.assertEqual(info["cc"], "__thiscall(4)")
        self.assertEqual(info["ret_imm"], 4)
        self.assertTrue(info["has_branch"])
        self.assertFalse(info["has_loop"])
        self.assertEqual(info["img_refs"], 0)

        # Clean x87 comparison leaf using fnstsw %ax (must not flag eax as live-in).
        x87_insns = [
            (0x401100, b"\xd9\x01", "flds\t(%ecx)"),
            (0x401102, b"\xd8\x5c\x24\x04", "fcomps\t0x4(%esp)"),
            (0x401106, b"\xdf\xe0", "fnstsw\t%ax"),
            (0x401108, b"\xf6\xc4\x41", "testb\t$0x41, %ah"),
            (0x40110B, b"\x0f\x94\xc0", "sete\t%al"),
            (0x40110E, b"\xc2\x04\x00", "retl\t$0x4"),
        ]
        x87_info = selector.analyze_leaf(x87_insns, 0x401100, 17, 0x400000, 0xD00000)
        self.assertIsNotNone(x87_info)
        self.assertEqual(x87_info["cc"], "__thiscall(4)")
        self.assertTrue(x87_info["has_x87"])

    def test_analyze_leaf_rejects_ltcg_walls_and_bad_boundaries(self):
        # 1. EAX live-in after a branch (missed by straight-line-only scanners).
        eax_after_branch = [
            (0x402000, b"\x85\xc9", "testl\t%ecx, %ecx"),
            (0x402002, b"\x74\x02", "je\t0x402006"),
            (0x402004, b"\x89\x01", "movl\t%eax, (%ecx)"),
            (0x402006, b"\xc3", "retl"),
        ]
        self.assertIsNone(selector.analyze_leaf(eax_after_branch, 0x402000, 7, 0x400000, 0xD00000))

        # 2. EDX-only input without ECX.
        edx_only = [
            (0x402010, b"\x8b\x02", "movl\t(%edx), %eax"),
            (0x402012, b"\xc3", "retl"),
        ]
        self.assertIsNone(selector.analyze_leaf(edx_only, 0x402010, 3, 0x400000, 0xD00000))

        # 3. LTCG caller-clean stack arg with ECX/EDX live-in (retl instead of retl $0x4).
        caller_clean_ltcg = [
            (0x402020, b"\x8b\x44\x24\x04", "movl\t0x4(%esp), %eax"),
            (0x402024, b"\x03\xc1", "addl\t%ecx, %eax"),
            (0x402026, b"\x03\xc2", "addl\t%edx, %eax"),
            (0x402028, b"\xc3", "retl"),
        ]
        self.assertIsNone(selector.analyze_leaf(caller_clean_ltcg, 0x402020, 9, 0x400000, 0xD00000))

        # 4. Leading /hotpatch CRT prologue.
        hotpatch = [
            (0x402030, b"\x8b\xff", "movl\t%edi, %edi"),
            (0x402032, b"\x55", "pushl\t%ebp"),
            (0x402033, b"\x8b\xec", "movl\t%esp, %ebp"),
            (0x402035, b"\x5d", "popl\t%ebp"),
            (0x402036, b"\xc3", "retl"),
        ]
        self.assertIsNone(selector.analyze_leaf(hotpatch, 0x402030, 7, 0x400000, 0xD00000))

        # 5. Wall-6 unwallable instructions (fcmov, fs:, aligned frame) and trailing int3.
        for insns, sz in (
            ([(0x402040, b"\xda\xc1", "fcmovb\t%st(1), %st"), (0x402042, b"\xc3", "retl")], 3),
            ([(0x402050, b"\x64\xa1\x00\x00\x00\x00", "movl\t%fs:0x0, %eax"), (0x402056, b"\xc3", "retl")], 7),
            ([(0x402060, b"\x83\xe4\xf0", "andl\t$-0x10, %esp"), (0x402063, b"\xc3", "retl")], 4),
            ([(0x402070, b"\x33\xc0", "xorl\t%eax, %eax"), (0x402072, b"\xcc", "int3")], 3),
            ([(0x402080, b"\xe8\x00\x00\x00\x00", "calll\t0x402085"), (0x402085, b"\xc3", "retl")], 6),
        ):
            self.assertIsNone(selector.analyze_leaf(insns, insns[0][0], sz, 0x400000, 0xD00000))

        # 6. Inline comment hex should not inflate img_refs.
        with_comment = [
            (0x402090, b"\xc7\x01\x3c\x03\xbf\x00", "movl\t$0xbf033c, (%ecx) # imm = 0xBF033C"),
            (0x402096, b"\xc3", "retl"),
        ]
        info = selector.analyze_leaf(with_comment, 0x402090, 7, 0x400000, 0xD00000)
        self.assertIsNotNone(info)
        self.assertEqual(info["img_refs"], 1)

    def test_ranking_prefers_clean_nontrivial_self_contained_work(self):
        nontrivial = _cand(0x410000, 72, has_branch=True, has_loop=True, n_compute=10, img_refs=0)
        trivial_stub = _cand(0x410100, 16, has_branch=False, has_loop=False, n_insns=3, n_compute=0, has_mem=False)
        with_reloc = _cand(0x410200, 72, has_branch=True, has_loop=True, n_compute=10, img_refs=2)
        with_x87 = _cand(0x410300, 72, has_branch=True, has_loop=True, n_compute=10, has_x87=True)
        dup_copy = _cand(0x410400, 72, has_branch=True, has_loop=True, n_compute=10, dup_index=1)
        self.assertGreater(nontrivial.score, trivial_stub.score)
        self.assertGreater(nontrivial.score, with_reloc.score)
        self.assertGreater(nontrivial.score, with_x87.score)
        self.assertGreater(nontrivial.score, dup_copy.score)

    def test_pack_respects_fp_and_size_limits(self):
        cands = [_cand(1, 200), _cand(2, 200, has_sse=True), _cand(3, 100, has_x87=True),
                 _cand(4, 150), _cand(5, 40)]
        groups = [[1], [2], [3], [4], [5]]
        self.assertEqual(selector.pack_batches(cands, groups, 3), [[1, 2, 5], [3, 4]])
        self.assertEqual(groups, [[1], [2], [3], [4], [5]])

    def test_grouping_nearby_related_and_caps(self):
        # Cluster A (0x500000..0x500200): 3 nearby funcs, two sharing a vtable.
        # Cluster B (0x700000): distant isolated func with high score.
        # SSE func near Cluster A should not mix with an x87 seed.
        cands = [
            _cand(0x500000, 60, vtable_classes=("Foo",), score=180),
            _cand(0x500100, 50, vtable_classes=("Foo",), score=140),
            _cand(0x500200, 50, score=135),
            _cand(0x700000, 70, score=175),
        ]
        batches = selector.group_batches(cands, count=4, batch_size=3)
        self.assertEqual(batches, [[0x500000, 0x500100, 0x500200], [0x700000]])

        # Enforce hard 512-byte and 5-function batch caps even if batch_size > 5.
        big = [_cand(0x600000 + i * 0x100, 100, score=180 - i) for i in range(6)]
        batches = selector.group_batches(big, count=6, batch_size=10)
        self.assertEqual(len(batches[0]), 5)
        self.assertEqual(sum(len(b) for b in batches), 6)
        for batch in batches:
            self.assertLessEqual(len(batch), 5)
            self.assertLessEqual(len(batch) * 100, 512)

        # Byte cap splits 3 x 200B into 2 (400B) + 1 (200B).
        heavy = [_cand(0x610000 + i * 0x200, 200, score=150 - i) for i in range(3)]
        self.assertEqual(
            selector.group_batches(heavy, count=3, batch_size=5),
            [[0x610000, 0x610200], [0x610400]],
        )

        # Never mix x87 and sse in the same batch.
        fp_mix = [
            _cand(0x620000, 40, has_x87=True, score=160),
            _cand(0x620080, 40, has_sse=True, score=155),
        ]
        self.assertEqual(
            selector.group_batches(fp_mix, count=2, batch_size=3),
            [[0x620000], [0x620080]],
        )

    def test_synthetic_end_to_end_exclusions(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            image_base = 0x00400000
            text_rva = 0x1000
            # Build a .text section with clean 0xCC padding and 20B functions at 0x20 strides.
            text = bytearray(b"\xcc" * 0x400)
            clean_body = b"\x90" * 19 + b"\xc3"
            slots = [
                (0x1000, "ok", "0", "", True),   # clean candidate A (should be selected)
                (0x1020, "ok", "0", "", True),   # owned in decomp/src -> excluded
                (0x1040, "ok", "0", "", True),   # caller excluded -> excluded
                (0x1060, "ok", "0", "", True),   # documented blocker -> excluded
                (0x1080, "ok", "1", "", True),   # heuristic=1 -> excluded
                (0x10A0, "bad", "0", "", True),  # status!=ok -> excluded
                (0x10C0, "ok", "0", "", False),  # multi-range in ranges.tsv -> excluded
                (0x10E0, "ok", "0", "", True),   # unwind.tsv -> excluded
                (0x1100, "ok", "0", "", True),   # switches.tsv -> excluded
                (0x1120, "ok", "0", "", True),   # after_ret entry point -> excluded
                (0x1140, "ok", "0", "", True),   # suspect non-padding next byte -> excluded
                (0x1160, "ok", "0", "", True),   # clean candidate B nearby A (should be grouped)
            ]
            for rva, *_ in slots:
                off = rva - text_rva
                text[off : off + 20] = clean_body
            # Corrupt post-end padding for 0x1140 so next byte is 0x5e (pop esi), not 0xcc/0x90.
            text[(0x1140 - text_rva) + 20] = 0x5E

            _fake_pe(root / "Spintires/SpinTires.exe", image_base, text_rva, bytes(text))

            adir = root / "analysis/SpinTires.exe"
            adir.mkdir(parents=True)
            func_lines = ["rva\taddress\tname\tbytes\tstatus\tcallees\theuristic"]
            range_lines = ["rva\tbegin\tend_exclusive"]
            for rva, status, heur, callees, single in slots:
                va = image_base + rva
                func_lines.append(f"{rva:08x}\t{va:08x}\tFUN_{va:08x}\t20\t{status}\t{callees}\t{heur}")
                if single:
                    range_lines.append(f"{rva:08x}\t{rva:08x}\t{rva + 20:08x}")
                else:
                    range_lines.append(f"{rva:08x}\t{rva:08x}\t{rva + 10:08x}")
                    range_lines.append(f"{rva:08x}\t{rva + 12:08x}\t{rva + 20:08x}")
            (adir / "functions.tsv").write_text("\n".join(func_lines) + "\n", encoding="utf-8")
            (adir / "ranges.tsv").write_text("\n".join(range_lines) + "\n", encoding="utf-8")
            (adir / "unwind.tsv").write_text("dispatcher\tfunc_info\tstate\tto_state\tcleanup\n000010e0\t00009000\t0\t-1\t\n", encoding="utf-8")
            (adir / "switches.tsv").write_text("function\tbranch\ttable\tcase_index\ttarget\n00001100\t00001104\t00009100\t0\t00001108\n", encoding="utf-8")
            (adir / "entry-points.tsv").write_text("00401120\tafter_ret\n", encoding="utf-8")
            (adir / "rtti.json").write_text('{"vtables": []}', encoding="utf-8")

            src = root / "decomp/src/exe/existing.cpp"
            src.parent.mkdir(parents=True)
            src.write_text(
                "// Blocked LTCG leaf: 0x00401060\n"
                "// FUNCTION: SpinTires.exe 0x00401020 ?Owned@@YAXXZ size=20\n"
                "void Owned() {}\n",
                encoding="utf-8",
            )

            def fake_disasm(_pe_path, spans):
                out = {}
                for start, end in spans:
                    out[start] = [
                        (start, b"\x8b\x41\x04", "movl\t0x4(%ecx), %eax"),
                        (start + 3, b"\x03\x41\x08", "addl\t0x8(%ecx), %eax"),
                        (start + 6, b"\x90" * (end - start - 7), "nop"),
                        (end - 1, b"\xc3", "retl"),
                    ]
                return out

            with patch.object(selector, "ROOT", root), \
                    patch.object(selector.decomp_inspect, "ROOT", root), \
                    patch.object(selector, "_disassemble_candidates", side_effect=fake_disasm):
                batches = selector.select(
                    "SpinTires.exe",
                    [(0x00401040, 0x00401054)],
                    count=5,
                    batch_size=3,
                    min_size=16,
                    max_size=100,
                )
            self.assertEqual(batches, [[0x00401000, 0x00401160]])


class SelectorRealIndexTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.available = all(
            (selector.ROOT / "Spintires" / mod).is_file()
            and (selector.ROOT / "analysis" / mod / "functions.tsv").is_file()
            for mod in selector.MODULES
        )

    def test_real_spintires_exe_and_fresh_prepare(self):
        if not self.available:
            self.skipTest("Retail binaries or analysis exports unavailable")
        batches = selector.select("SpinTires.exe", [], count=9, batch_size=3, min_size=16, max_size=100)
        self.assertEqual(
            batches,
            selector.select("SpinTires.exe", [], count=9, batch_size=3, min_size=16, max_size=100),
        )
        self.assertGreater(len(batches), 0)
        self.assertEqual(sum(len(b) for b in batches), 9)

        index = selector.decomp_inspect.load_tsv("SpinTires.exe")
        seen = set()
        first_excluded = []
        for batch in batches:
            self.assertTrue(1 <= len(batch) <= 3)
            self.assertEqual(batch, sorted(batch))
            self.assertLessEqual(sum(int(index[va]["bytes"]) for va in batch), 512)
            for va in batch:
                self.assertIs(type(va), int)
                self.assertNotIn(va, seen)
                seen.add(va)
            folder, _, sizes, prompt = fresh.prepare("SpinTires.exe", batch, no_sse2=True)
            try:
                self.assertEqual(sorted(sizes), batch)
                self.assertLessEqual(len(prompt), 24000)
            finally:
                shutil.rmtree(folder, ignore_errors=True)
        for va in batches[0]:
            first_excluded.append((va, va + int(index[va]["bytes"])))

        next_batches = selector.select(
            "SpinTires.exe", first_excluded, count=6, batch_size=3, min_size=16, max_size=100
        )
        next_vas = {va for b in next_batches for va in b}
        self.assertTrue(next_vas.isdisjoint(batches[0]))

    def test_real_game_dll_and_fresh_prepare(self):
        if not self.available:
            self.skipTest("Retail binaries or analysis exports unavailable")
        batches = selector.select("Game.dll", [], count=5, batch_size=3, min_size=16, max_size=100)
        self.assertEqual(
            batches,
            selector.select("Game.dll", [], count=5, batch_size=3, min_size=16, max_size=100),
        )
        index = selector.decomp_inspect.load_tsv("Game.dll")
        for batch in batches:
            self.assertTrue(1 <= len(batch) <= 3)
            self.assertEqual(batch, sorted(batch))
            self.assertLessEqual(sum(int(index[va]["bytes"]) for va in batch), 512)
            folder, _, sizes, prompt = fresh.prepare("Game.dll", batch, no_sse2=False)
            try:
                self.assertEqual(sorted(sizes), batch)
                self.assertLessEqual(len(prompt), 24000)
            finally:
                shutil.rmtree(folder, ignore_errors=True)


if __name__ == "__main__":
    unittest.main()
