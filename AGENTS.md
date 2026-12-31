# Matching decompilation: agent guide (Spintires)

Reconstruct original source so **MSVC 9.0 SP1** (`cl.exe 15.00.30729.01`) with the original flags emits object code matching the retail binary byte for byte, function by function. Correct structure outranks any score: classes, types, ownership, storage, control flow, calling conventions and referents.

The point of the project is source a reader can understand. Matching bytes prove the source is faithful; they don't make it readable. Would a programmer on the original team have typed this? Source that matches through tricks is not a match.

Targets: `Spintires/Game.dll` (base `0x10000000`) and `Spintires/SpinTires.exe` (base `0x00400000`). Both are gitignored and never committed.

Choose the workflow before launching workers:

- **Improve functions that already have annotated source:** Start with `python3 orchestration/spin.py improve --preview`, then run `spin.py improve` with explicit bounds. Use `--unit` and `--symbol` for a named target. Verified, non-regressing score gains are applied locally by default and independently reviewed and byte-gated for publication when publishing is enabled. Use `--local-only` to skip publication or `--patch-only` to leave source unchanged.
- **Match new, unowned retail functions:** Use `spin.py enqueue` and `spin.py run`. This is the shared queue and publishing workflow, not the existing-function repair path.
- **Diagnose a specific mismatch without inference:** Use `match` and `diff` below. If `spin.py improve` cannot handle the requested scope (for example, a header or layout change), report the blocker and ask before switching to manual edits or spawning agents.

See [the existing-function workflow](orchestration/AGENTS.md#improving-existing-functions) for bounds, review, and verification.

## Project adapter

| verb | meaning | this project's command |
|---|---|---|
| `build` | compile every unit, compare every annotated function | `python3 tools/decomp_build.py` |
| `match <unit>` | compile and compare one unit (the inner loop) | `python3 tools/decomp_build.py --unit <unit>` |
| `diff <unit> <sym>` | side-by-side disassembly: compiled vs retail | `python3 tools/decomp_build.py --diff-text <unit> '<mangled symbol>'` |
| `report` | refresh the progress report | `decomp/build/report.json` (written by `build`) |
| `gate` | checks that must stay green | `python3 tools/byte_gate.py` (hash contract, fresh report, no regressions vs baseline, no unexpected duplicate VAs) |
| `disasm <va>` | retail assembly with IAT/callee annotations | `python3 tools/decomp_inspect.py --module <module> --func <va> --size <n>` |
| `class <name>` | vtable and hierarchy evidence | `analysis/<module>/rtti.json`, `python3 tools/find.py --class-name '<name>'` |
| `leaves <range>` | clean unmatched standard-ABI leaves | `python3 tools/find_abi_leaves.py --range <start> <end>` |
| `permute` | the permuter | none available; hand-iterate register/schedule residue last |
| `rules` | the code rules | `PROJECT.md` §7 and `docs/walls.md` |

- **Toolchain:** MSVC 9.0 SP1 `cl`/`link` under `wibo` (`.tools/msvc9`, `.tools/decomp/wibo`); `objdiff-cli` 3.8.3; `llvm-objdump`.
- **Annotations:** `// FUNCTION: <Game.dll|SpinTires.exe> 0x<VA> <mangled symbol> [size=N]`, optionally followed by `// RELOC: <offset> <DIR32|REL32> <symbol> [addend=..]` lines.
- **Units:** `decomp/units.d/<name>.json`; sources in `decomp/src/{game,exe}/`; headers in `decomp/include/{game,exe}/`.
- **Policies:** comparing against retail is the verification; matching work runs no test suites. Generated output goes to `decomp/build/` (gitignored).

## Wall taxonomy

Classify the gap in this order, and fix the earliest class that still differs:
**referent → inline/call-set → control flow → register/schedule → LTCG-ABI (document and stop) → FP/frame/EH conventions.**
The full taxonomy with detection signatures is in [docs/walls.md](docs/walls.md).

## Rules (short form)

- Pure clean C++ only: no `__asm`, `__declspec(naked)`, `__emit`, hardcoded code byte arrays, `volatile` carriers or fake stubs. The single sanctioned barrier is `_ReadWriteBarrier()` after the third `__debugbreak()` trap in RB-tree `dec` bodies (`PROJECT.md` §5.6).
- Real ABIs only (`__cdecl`/`__stdcall`/`__thiscall`/`__fastcall`). One VA has one owner: grep `// FUNCTION:` for a VA before claiming it.
- Add `DECOMP_OFFSET_ASSERT`/`DECOMP_SIZE_ASSERT` for every verified struct field.
- Never leave a function worse than found; a blocked function is documented with its exact differing instruction, not forced.
