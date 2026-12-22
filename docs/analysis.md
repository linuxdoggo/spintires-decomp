# Static analysis workflow

`opencode.json` starts two project-local REA 7.2.0 MCP connections. `rea_engine`
uses the `SpinTires.exe` project; `rea_game` uses the `Game.dll` project.
Select the corresponding original binary by absolute path in each connection.
The wrappers set Node 24, JDK 25 and Ghidra 12.2 locally. REA opens an analysis
copy of the saved project. A fresh copy of the workspace needs the projects
created first.

```sh
bash tools/rea.sh doctor --provider ghidra --json
opencode mcp list
bash tools/rea.sh SpinTires.exe decompile "$PWD/Spintires/SpinTires.exe" 0xadd6e0 --provider ghidra --json
```

## Layout

- `analysis/<module>/original.gpr` and `original.rep/`: persistent Ghidra project.
- `original.sha256`: identity of the input. The workflow rejects a different build.
- `functions.tsv`: entry RVA, absolute address, inferred symbol, body byte count,
  status, internal callee RVAs and a heuristic flag.
- `pseudocode/<eight-digit-rva>.c`: per-function decompiler output. Warnings,
  unknown calling conventions, indirect branches and bad flow remain. `manual/`
  contains separate hand interpretations for failed routines.
- `rtti.json`: MSVC types, hierarchies, candidate vtables and method RVAs.
  The end of a table is inferred; some adjacent data can look like slots.
- `unwind.tsv`: MSVC `FuncInfo` dispatchers, states, predecessors and cleanup
  RVAs. `tools/eh.py` validates `0x19930522` and the jump to the module's
  `__CxxFrameHandler3` thunk. All 8,084 EXE and 2,101 DLL entry addresses in
  these tables have listings; these include compiler-generated code.
- `ranges.tsv`, `coverage.json`, `gaps.tsv`: Ghidra body intervals and a
  byte-level reconciliation against `.text`. Gaps include jump tables,
  alignment, unassigned branch bodies and unrecognized functions.
- `analysis/functions.sqlite`: SQLite FTS5 index and `routine`, `virtual`, `calls`
  tables. `tools/find.py` uses module-relative addresses. `analysis/interfaces.tsv`
  tracks absolute calls across the module boundary.

## Reproduce from the supplied inputs

Run the bootstrap in the README first. From the project root:

```sh
for module in SpinTires.exe Game.dll; do
    bash tools/analyze.sh "$module" export
    python3 tools/rtti.py "Spintires/$module" -o "analysis/$module/rtti.json"
    bash tools/analyze.sh "$module" seed
    bash tools/analyze.sh "$module" seed --padding
    bash tools/analyze.sh "$module" seed --eh
    bash tools/analyze.sh "$module" incremental
done
python3 tools/coverage.py
for module in SpinTires.exe Game.dll; do
    bash tools/analyze.sh "$module" seed --returns
    bash tools/analyze.sh "$module" switches
    bash tools/analyze.sh "$module" incremental
done
python3 tools/coverage.py
python3 tools/index.py
python3 tools/game_interface.py
```

The first pass uses standard Ghidra analysis. The next pass adds independently
observed virtual entry points and Lua callbacks. The optional `--padding` pass
examines aligned candidate starts following x86 `INT3` padding. Those entries
and the `--returns` starts (aligned gaps between returns) are explicitly
flagged because alignment is not proof of a real function.
`seed.log` records unresolved targets. The two images have different preferred
bases: `0x400000` and `0x10000000` respectively.

`switches` repairs 41 EXE and one DLL indexed jump dispatches (15 unguarded
tables, which get decompiler overrides, plus 26 already-guarded tables whose
bodies and call graphs gain the branch edges). It validates
the branch form, table entries and destination instructions, writes Ghidra
switch overrides and recomputes the containing bodies. `switches.tsv` lists
the individual case destinations in table order, including duplicates.
`incremental` exports new functions and refreshes listings whose body size
changed, retaining previous failures. `export` reruns the full decompiler pass after
changes to names, signatures, or control flow. Refresh the SQLite index
after changes. The scripts do not recreate hand-written notes or listings.
Neither the number of files nor the sum of body sizes measures behavioral
equivalence to the original.

| Module | Indexed | Generated | Hand listings | Heuristic entries | Listings with warnings | Unassigned `.text` bytes |
|---|---:|---:|---:|---:|---:|---:|
| SpinTires.exe | 68,355 | 68,353 | 2 | 38,708 | 9,674 | 80,301 |
| Game.dll | 5,925 | 5,925 | 0 | 300 | 1,790 | 9,472 |

These are counts after the EH, return-gap and switch passes. The EXE seed log still
reports 29 unresolved addresses. See `analysis/interfaces.tsv` for the
134 EXE targets of 1,003 direct code-pointer calls in 422 DLL routines.
