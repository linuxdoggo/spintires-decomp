# Spintires Matching Decompilation Environment

This directory hosts a matching-decompilation pipeline for `Game.dll` and `SpinTires.exe`, modeled on modern `objdiff` / `reccmp` x86 MSVC workflows (such as `isle` and `gt4-decomp`).

## Original Toolchain Fingerprint

Inspecting the PE headers and Rich Header of the supplied binaries:

- **Architecture:** 32-bit x86 (`PE32`, `IMAGE_FILE_MACHINE_I386`)
- **Compiler / Linker:** **Visual Studio 2008 SP1 (MSVC 9.0)**
  - `cl.exe` **15.00.30729.01** (`Utc1500_CPP` build `30729`, 207 C++ objects in `Game.dll`)
  - `link.exe` **9.00.30729.01** (Linker `9.0`)
- **Optimization:** `/O2 /arch:SSE2` (with LTCG/custom register conventions on some internal static helpers; virtual methods and exports follow standard MSVC `__thiscall`/`__cdecl`/`__stdcall` ABI).

## Quick Start

Run a full build + `objdiff-cli` verification report across `decomp/units.json` and `decomp/units.d/*.json` (includes duplicate-VA warnings and deduplicated progress vs `analysis/Game.dll/functions.tsv` and PE `.text`):

```sh
python3 tools/decomp_build.py
```

Build and report only a single unit (without touching or failing on other in-progress units):

```sh
python3 tools/decomp_build.py --unit game/dxut_control
```

Print a readable assembly diff or JSON diff for a single function:

```sh
python3 tools/decomp_build.py --diff-text game/dxut_control '?SetEnabled@CDXUTControl@@UAEX_N@Z'
python3 tools/decomp_build.py --diff game/dxut_control '?SetEnabled@CDXUTControl@@UAEX_N@Z'
```

Launch the interactive **`objdiff` GUI** (auto-rebuilds when you edit `.cpp`/`.h` files):

```sh
.tools/decomp/objdiff -p decomp
```

## MSVC 9.0 SP1 Toolchain (`.tools/msvc9/`)

Exact **MSVC 9.0 SP1 (`cl.exe` 15.00.30729.01, `link.exe` 9.00.30729.01)** is installed in `.tools/msvc9/` (extracted from `VCForPython27.msi`, SHA-256 `070474db76a2e625513a5835df4595df9324d820f9cc97eab2a596dcbc2f5cbf`) with full `VC/bin`, `VC/include`, `VC/lib`, `WinSDK/Include`, and `WinSDK/Lib` trees. `tools/decomp_build.py` detects `.tools/msvc9/VC/bin/cl.exe` (or `.tools/msvc9/bin/cl.exe`, or `$MSVC9_DIR`) automatically and invokes it on Linux via `.tools/decomp/wibo`.

If `.tools/msvc9/` is absent, `tools/decomp_build.py` falls back to `.tools/llvm-mingw/bin/clang++ --target=i386-pc-windows-msvc` (expect minor codegen differences such as `movzx` vs `mov al`).

## Verified Compiler Flags (`Game.dll`)

`tools/decomp_build.py` invokes `cl.exe` with these baseline flags:

```text
/nologo /c /O2 /Oi /Gy /GR /EHsc /MD /arch:SSE2 /fp:fast
```

**Important frame-pointer finding (`/Oy` vs `/Oy-`):** Scanning `push ebp; mov ebp, esp` prologues across `Game.dll` (`analysis/Game.dll/functions.tsv`) shows two distinct regions:

- **`0x1000xxxx..0x1007xxxx` (~15–20% `push ebp`):** inline/header COMDATs and functions compiled with default **`/O2`** (`/Oy`, frame pointer omission enabled).
- **`0x1008xxxx` (~45% `push ebp`):** linker boundary.
- **`0x1009xxxx..0x100dxxxx` (~65–80% `push ebp`):** core `.cpp` translation units compiled with **`/O2 /Oy-`**.

For units targeting `0x1009xxxx..0x100dxxxx`, pass `/Oy-` per unit via `decomp/units.d/<unit>.json`:

```json
{
  "units": [
    {
      "name": "game/my_unit",
      "module": "Game.dll",
      "source": "src/game/my_unit.cpp",
      "flags": { "msvc9": ["/Oy-"] },
      "complete": false
    }
  ]
}
```

For x87-only units such as DXUT (`0x100da000..0x100e7000`, which has 0 SSE2 `xmm` instructions and uses `__ftol2_sse` because MSVC 9.0 has no `/arch:IA32` override), set `"no_sse2": true` in the unit JSON to omit `/arch:SSE2` (or `"base_flags": {"msvc9": [...]}` to replace the default flag list completely).

Verified on `game/dxut_control` (`cl.exe 15.00.30729.01`): default flags match 16/17 functions (158/180B, 87.8%, including `ContainsPoint` and `UpdateRects` with IAT relocations); the sole mismatch (`SetTextColor` at `0x100db910`) hits 100.0% with `/Oy-`, while the `0x1000fed0..0x1000ff10` inline methods hit 100.0% with default `/Oy`.

### `/GL` + `/LTCG` under `wibo`

`cl.exe /GL` and `link.exe /LTCG` both run cleanly under `.tools/decomp/wibo`. However, `objdiff` diffs individual COFF `.obj` files compiled with `cl.exe /c`, whereas MSVC 9.0 only performs `/LTCG` interprocedural calling-convention specialization inside `link.exe`. Consequently, deleting destructors in `Game.dll` that show a single extra `push esi` before `call <inner_dtor>` (e.g. 91.7% / 31B and 93.3% / 34B matches such as `0x10019070`, `0x1008ac80`, `0x100b9d70`) reflect `/LTCG` rewriting `<inner_dtor>` from `__thiscall` (`ecx`) to a stack-passed `this` (`ret 4`). Those are confirmed toolchain-level ABI differences, not missing flags.

## COFF Relocations (`tools/decomp_extract.py`)

`tools/decomp_extract.py` emits valid 32-bit x86 COFF relocations (`IMAGE_REL_I386_DIR32` = `0x06`, `IMAGE_REL_I386_REL32` = `0x14`) with zeroed operand bytes (or explicit `addend`):

- **Auto-detected:**
  - `ff 15 <va>` / `ff 25 <va>` IAT calls/jumps → `DIR32` to `__imp__<import_name>`
  - `e8 <rel32>` / `e9 <rel32>` / `0f 8x <rel32>` leaving the function → `REL32` to same-unit symbol, `functions.tsv` name, or `sub_<va>`
  - Remaining PE `.reloc` (`IMAGE_REL_BASED_HIGHLOW`) fixups in `Game.dll` (vtables, globals, constants) → `DIR32` to resolved symbol or `dat_<va>`
- **Manual override:** Because `objdiff-cli` compares relocation symbol names strictly (e.g. `__imp__SetRect@20` vs `__imp__SetRect`), attach `// RELOC:` comments directly below a `// FUNCTION:` line:

  ```cpp
  // FUNCTION: Game.dll 0x100da0e0 ?UpdateRects@CDXUTControl@@UAEXXZ size=33
  // RELOC: 0x1b DIR32 __imp__SetRect@20
  ```

  Syntax: `// RELOC: [+]<offset> <DIR32|REL32|DIR32NB|SECREL|0xXX> <symbol> [addend=<int>]`.

## Workflow for Adding Functions

1. **Locate a function** in `analysis/Game.dll/` (or `analysis/SpinTires.exe/`) using `python3 tools/decomp_inspect.py --module Game.dll --vtable <Class>` / `--func <VA> --size <N>`, `python3 tools/find_abi_leaves.py --range <START_VA> <END_VA>` (finds clean unmatched non-vtable standard-ABI leaf functions), `python3 tools/find.py`, and `analysis/<module>/rtti.json`.
2. **Verify struct layout first** in `decomp/include/` using `DECOMP_OFFSET_ASSERT` and `DECOMP_SIZE_ASSERT`.
3. **Annotate the function** in `decomp/src/<unit>.cpp` using:
   ```cpp
   // FUNCTION: Game.dll 0x1000fe90 ?OnFocusIn@CDXUTControl@@UAEXXZ size=5
   ```
   (Add `// RELOC:` lines right below if an auto-detected relocation symbol name needs overriding, e.g. stdcall `@N` suffix or mangled vtable name.)
4. **Register new `.cpp` files** in `decomp/units.json` or a drop-in manifest under `decomp/units.d/<name>.json`.
5. **Iterate with `python3 tools/decomp_build.py --unit <name>` and `--diff-text`** until the function reaches `100.0%` (`MATCH`).
