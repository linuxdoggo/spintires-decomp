# Spintires Matching Decompilation — Project Handoff (`PROJECT.md`)

> Last updated after **Wave 53** (+378 exact functions, +11,512 B across both modules). Targets are `Spintires/SpinTires.exe` and `Spintires/Game.dll`, both verified function-by-function with the `msvc9` 9.0 SP1 pipeline. See §6 for the unit-by-unit change log and §10 for the Git checkpoint and next steps.

This repository focuses on one effort:

1. **`decomp/`** — **Byte-exact matching C++ decompilation** of the original 32-bit x86 `Game.dll`, compiled with **exact MSVC 9.0 SP1 (`cl.exe 15.00.30729.01`)** under `wibo` and verified function-by-function with `objdiff-cli`. The same pipeline now also covers `SpinTires.exe` (see §1).

---

## 1. Pinned Target Binaries

| Binary | SHA-256 | Size | Arch / Linker | CRT / Key Imports | `.reloc` | Status |
| --- | --- | ---: | --- | --- | --- | --- |
| `Spintires/Game.dll` | `41b430bb4bd163fdfa6a8ac94b819491a6775870c27d6b5ef33b7381797df119` | 1,360,384 B | PE32 x86, Linker `9.0`, Base `0x10000000` | `MSVCR90.dll`, `MSVCP90.dll`, `d3dx9_43.dll`, `steam_api.dll`, `DINPUT8.dll` | Present | **Active** |
| `Spintires/SpinTires.exe` | `30a68bf819f9f88e769d3c01b5142b800af918b31037aab35d7ecf23a65c9257` | 9,526,272 B | PE32 x86, Linker `9.0`, Base `0x00400000` | `MSVCR90.dll`, `MSVCP90.dll` | Stripped | **Active** (Wave 10: 6 units, 393 MATCH, 11,631 B) |

- **`Game.dll` Rich Header fingerprint:** `Utc1500_CPP` build `30729` (207 C++ objects), `link.exe 9.00.30729.01` (**Visual Studio 2008 SP1 / MSVC 9.0 SP1**).
- **`Game.dll` PDB path (debug dir):** `H:\Work_Spintires\Spintires Source\SpintiresDLL\Game\Game.pdb`.
- **`Game.dll` code totals:**
  - `analysis/Game.dll/functions.tsv`: **5,925** indexed functions, **944,552 B**
  - PE `.text` `VirtualSize`: **984,743 B** (`0x000f06a7`)
- **`SpinTires.exe` code totals:**
  - `analysis/SpinTires.exe/functions.tsv`: **68,355** indexed functions, **7,704,027 B**
  - PE `.text` `VirtualSize`: **8,298,496 B**
- **Pre-built static analysis** under `analysis/Game.dll/` (and `analysis/SpinTires.exe/`): `functions.tsv`, `rtti.json` (140 types, 153 vtables, 895 slots), `unwind.tsv`, `pseudocode/<rva>.c`, `ranges.tsv`, `gaps.tsv`, `coverage.json`, `analysis/functions.sqlite`.

---

## 2. Installed Toolchain (Local to `.tools/`)

| Tool | Path | Version / Origin |
| --- | --- | --- |
| MSVC 9.0 SP1 | `.tools/msvc9/VC/bin/cl.exe` (+ `link.exe`, `c1xx.dll`, `c2.dll`, `mspdb80.dll`, `VC/include`, `VC/lib`, `WinSDK/`) | `15.00.30729.01 for 80x86`, extracted from official archived `VCForPython27.msi` (3,196 files, 0 missing; SHA-256 `070474db76a2e625513a5835df4595df9324d820f9cc97eab2a596dcbc2f5cbf`) |
| `wibo` | `.tools/decomp/wibo` | `1.3.0` (Linux x86_64) — runs 32-bit `cl.exe` / `link.exe` natively on Linux |
| `objdiff-cli` | `.tools/decomp/objdiff-cli` | `3.8.3` — headless COFF diffing & progress reports |
| `objdiff` GUI | `.tools/decomp/objdiff` | Linux x86_64 visual diff UI |
| `llvm-objdump` | `.tools/llvm-mingw/bin/llvm-objdump` | Used by `tools/decomp_inspect.py` & `tools/find_abi_leaves.py` |

*(No Wine required for `decomp/`. `tools/decomp_build.py` auto-detects `.tools/msvc9/VC/bin/cl.exe` or `$MSVC9_DIR` and falls back to `clang++ --target=i386-pc-windows-msvc` only if MSVC 9.0 is absent.)*

---

## 3. Decompilation Scripts & Commands

| Script | Purpose |
| --- | --- |
| [tools/decomp_build.py](tools/decomp_build.py) | Extracts target `.obj`s, compiles base `.obj`s with `wibo` + `cl.exe`, writes `decomp/objdiff.json`, runs `objdiff-cli report generate`, prints per-unit match table + **deduplicated** `Game.dll` progress + duplicate-VA warnings. |
| [tools/decomp_extract.py](tools/decomp_extract.py) | Slices functions from `Spintires/Game.dll` (or `SpinTires.exe`) into 32-bit x86 COFF `.obj` files (one `.text` section per function, matching `/Gy`). Emits `IMAGE_REL_I386_DIR32` (`0x06`) and `IMAGE_REL_I386_REL32` (`0x14`) relocations with zeroed operands (auto-resolving `ff 15`/`ff 25` IAT calls, `e8`/`e9`/`0f 8x` calls/jumps, and PE `.reloc` `HIGHLOW` fixups). |
| [tools/decomp_inspect.py](tools/decomp_inspect.py) | Disassembles a function (`--func <VA> [--size N]`) or RTTI vtable (`--vtable <Class>`) with inline IAT (`USER32.dll!SetRect`, etc.) and `functions.tsv` callee annotations. |
| [tools/find_abi_leaves.py](tools/find_abi_leaves.py) | Read-only scanner listing clean, unmatched, non-vtable leaf functions in a VA range (`--range 0xSTART 0xEND`), filtering out vtable slots, non-leaf calls, and obvious LTCG custom-reg (`eax`/`esi`/`edi`/`ebx` read-before-write) inputs. |
| [tools/find.py](tools/find.py) | Searches `analysis/functions.sqlite` (FTS5 index across both binaries). |

### Common Commands

```sh
# Full build + deduplicated progress report across all 121 units
python3 tools/decomp_build.py

# Build & report a single unit in isolation (safe during parallel edits)
python3 tools/decomp_build.py --unit game/dxut_control

# Side-by-side readable assembly diff for one symbol
python3 tools/decomp_build.py --unit game/dxut_widgets --diff-text game/dxut_widgets '?UpdateRects@CDXUTSlider@@UAEXXZ'

# Machine-readable JSON diff for one symbol
python3 tools/decomp_build.py --diff game/dxut_control '?SetEnabled@CDXUTControl@@UAEX_N@Z'

# Launch live auto-rebuilding visual diff GUI
.tools/decomp/objdiff -p decomp

# Inspect a Game.dll vtable or function
python3 tools/decomp_inspect.py --module Game.dll --vtable CDXUTControl
python3 tools/decomp_inspect.py --module Game.dll --func 0x100da0e0 --size 33

# Find clean unmatched standard-ABI non-vtable leaf functions
python3 tools/find_abi_leaves.py --range 0x10050000 0x10070000 --min-size 8 --max-size 260 --limit 80
```

---

## 4. Unit Registration & Annotation Format

- Base manifest: `decomp/units.json` (contains `game/dxut_control`).
- Drop-in per-unit manifests: **`decomp/units.d/*.json`** (loaded automatically in sorted order so parallel workers never conflict editing a shared manifest). Example:

```json
{
  "units": [
    {
      "name": "game/my_unit",
      "module": "Game.dll",
      "source": "src/game/my_unit.cpp",
      "no_sse2": false,
      "flags": { "msvc9": ["/GS-"] },
      "complete": false
    }
  ]
}
```

- Supported unit options: `"no_sse2": true` (omits `/arch:SSE2`), `"flags": {"msvc9": [...]}` (appended flags), `"base_flags": {"msvc9": [...]}` (replaces default flags).
- Function annotations inside `decomp/src/game/*.cpp`:

```cpp
// FUNCTION: Game.dll 0x1000fed0 ?ContainsPoint@CDXUTControl@@UAEHUtagPOINT@@@Z size=23
// RELOC: 0x0e DIR32 __imp__PtInRect@12
int CDXUTControl::ContainsPoint(POINT pt) { ... }
```

  - `size=<N>` is optional (defaults to `analysis/Game.dll/functions.tsv`); specify it explicitly when `functions.tsv` stops early before `retl` / `int3` padding.
  - `// RELOC: <offset> <DIR32|REL32> <symbol> [addend]` overrides an auto-detected COFF relocation symbol (required when `objdiff-cli` checks strict mangled/stdcall names like `__imp__SetRect@20` vs `__imp__SetRect`).
- Struct verification macros in [decomp/include/decomp_macros.h](decomp/include/decomp_macros.h): `DECOMP_SIZE_ASSERT(type, expected)` and `DECOMP_OFFSET_ASSERT(type, field, expected)` (MSVC 9.0-compatible, since VS 2008 predates C++11 `static_assert`).

---

## 5. Critical Compiler Flag & LTCG Findings

These findings are empirically verified against `Spintires/Game.dll`:

1. **Default MSVC 9.0 SP1 flags** (`tools/decomp_build.py`):
   `/nologo /c /O2 /Oi /Gy /GR /EHsc /MD /arch:SSE2 /fp:fast`
2. **Frame pointer omission split (`/Oy` vs `/Oy-`):**
   - `0x1000xxxx..0x1007xxxx` (most game/UI code) uses **`/Oy`** (default under `/O2`, ~15–20% `push ebp; mov ebp, esp`).
   - `0x1009xxxx..0x100dxxxx` (Havok listeners, DXUT, STL/library objects) uses **`/Oy-`** (~65–80% `push ebp; mov ebp, esp`).
   - Within a single `.cpp` spanning both ranges, wrap sections with `#pragma optimize("y", off)` / `#pragma optimize("y", on)`.
3. **DXUT & Lua 5.1.4 use x87 (`"no_sse2": true`):**
   - `0x100d0000..0x100e7000` has **0 SSE2 `xmm` instructions** (587 x87 instructions, 6 `__ftol2_sse` calls) vs 17,374 `xmm` instructions in `0x10001000..0x100d9fff`.
   - MSVC 9.0 has no `/arch:IA32` flag to negate `/arch:SSE2`; pass `"no_sse2": true` in `units.d/*.json`.
4. **`/GS-`:** Used by several game/dialog/DXUT units (already set in their `units.d/*.json`).
5. **`/GL` + `link.exe /LTCG` confirmed in `Game.dll` (Wave 5 finding):**
   - Both `cl.exe /GL` and `link.exe /LTCG` run cleanly under `wibo` (`rc=0`).
   - `Game.dll` was built with Whole Program Optimization (`/GL` + `/LTCG`), which rewrites internal helper calling conventions to custom registers (`eax`/`edx`/`esi`/`edi`) or stack-passed `this` (`ret 4`).
   - In particular, **all 10 identical `91.7%` (31 B) and `93.3%` (34 B) deleting destructors** differ by literally **one instruction**: `push esi; call <inner_dtor>` instead of `mov ecx, esi; call <inner_dtor>`. Standard single-TU `cl.exe /c` (COFF `.obj` mode for `objdiff`) never runs `/LTCG`, so do not waste time chasing compiler flags on those deleting dtors.
6. **RB-tree `dec` trap tail-merge solved (Wave 7):**
    - Every `std::_Tree` iterator `dec` (106 B) has three `__debugbreak()` traps; the target keeps **two separate** `int3; ret` blocks, but single-TU MSVC 9 tail-merges the last trap into the first (`jne` backwards, 104 B) — the entire 93.8% diff at 7 sites (`game_helpers` ×3, `wave7_a` ×2, `wave7_b` ×1, `wave7_c` ×1).
    - Fix (pure C++, zero emitted bytes): add `_ReadWriteBarrier()` (`<intrin.h>`) after the third `__debugbreak()` in the `dec` body. This prevents the tail-merge and yields exact 106 B at all 7 sites. It is the one sanctioned compiler-barrier use in `decomp/`; do not generalize it to `volatile`/asm scheduling hacks.
7. **Wave 8 matching tricks (verified):**
    - **`Unwind@` guard stubs** (13 matched, `0x100e..0x100f`): body is `mov eax,[g]; and eax,-2; mov [g],eax; ret`. Spell as a value-returning `return g &= 0xFFFFFFFEu;`; a void `g &= ~1u;` lets MSVC fold to a single `and [g],-2`. Declare `g` as an `extern` global pinned by `// RELOC:` (several stubs share one guard global).
    - **UTF-16 length helpers** (`0x100bff20`, `0x100c0350`): put `++src` inside each BMP branch and the surrogate `else` branch instead of one shared increment after the chain; MSVC then lays out the `add eax,3` tail inline exactly like the target.
    - **Non-CSE field reloads**: two pointer-to-pointer views derived from the same field address (no `volatile`, no barriers) reproduce target reloads, e.g. `0x1006b740`.
    - **`/Oy-` via pragma before the include**: a compiler-generated deleting dtor takes the frame-pointer prologue only if `#pragma optimize("y", off)` precedes the header include (`hkMotorReferencedObject` 53 B MATCH).
    - **Switch-table functions**: a function's COMDAT section includes its `mov edi,edi` alignment plus jump/byte tables, so `size=` must cover them (e.g. `CDXUTComboBox::HandleKeyboard`, 326 B code → 451 B section MATCH) and the tables' DIR32 entries need `RELOC:` lines naming `cl.exe`'s `$LN...` labels.
    - **`/EHa` vs `/EHsc`**: set via `base_flags` when the target's EH state stores/scheduling only match with `/EHa` (e.g. `DIALOG_PLAY::ServerResponded`, 97.3%).

8. **`SpinTires.exe` (Wave 10 findings, no PE `.reloc`):**
    - Call/jmp (`e8`/`e9`/`0f 8x`) and IAT (`ff 15`/`ff 25`) references are auto-resolved by `tools/decomp_extract.py`; **data references are raw immediates**. Fix per site with an explicit `// RELOC: <off> DIR32 <symbol>` line (explicit RELOCs can *add* relocs) plus an `extern` global of the matching type, or a literal-address dereference (`*reinterpret_cast<T*>(0x00c12345)`) for one-offs.
    - **`/fp:precise` is required in the early exe ranges** (`0x0040..0x004b`), unlike the `/fp:fast` default for `Game.dll`: the target keeps source-order FP math, `fld/fdivrp` reciprocal forms and float roundtrips (`fstps/flds`). Set via `base_flags` in `units.d/exe_*.json`.
    - **No `/arch:SSE2` in x87-heavy exe ranges**: omit the arch flag (or `"no_sse2": true`) when target code is x87.
    - Exe-wide backend traits observed: `add eax,-1` instead of `sub eax,1` (136 sites in the exe vs 0 in `Game.dll`); abundant LTCG custom-register copy loops (`src` ECX / `end` EDX / `dst` EAX, caller-clean `ret`).
    - `/OPT:ICF` duplicates exist in the exe too (e.g. `0x40b5c0≡0x40b300`, 5 noted in `exe_a`): dedupe VAs by grep before claiming.
    - **Magic-division shift trap:** `0x2AAAAAAB` with `sar 1` is division by **12**; the same constant serves `/6` (no sar), `/12` (sar 1), `/24` (sar 2), `/48` (sar 3) — derive the shift and divisor together.
    - Ref-decrement helpers match via `m_refs += -1` (not `--m_refs`): the target's `add eax,-1` is emitted only by the `+= -1` spelling.
    - The `0x0057xxxx` NVAPI code is `/Od`-compiled: wrap with `#pragma optimize("", off)`; residual `/Od` stack-slot numbering is a name-hash artifact, not source-controllable.
    - `__thiscall` cannot be declared on a free function: model a thiscall callee as a member of its owning class, or as `__fastcall(void* self)` (one register arg, no push) with a pinned `// RELOC: <off> REL32 @FUN_xxxx@4`.
    - Unwallable FP idioms seen in the exe: `FUCOMI`+`FCMOV*` x87 selects and `fxam`-based NaN tests are never emitted by MSVC 9.0 SP1 from C++ (verified across flag/source permutations) - document as blocked, do not force.
    - **Return-value recovery from the epilogue:** `mov eax, ecx` prologues mean the function returns `this` (or the out pointer); an out-parameter function whose target loads the destination first is usually a struct returned by value (hidden sret pointer in `eax`). Writing `return out;` / `return this;` reproduces the register choice.
    - **Aligned frames:** `and esp,-16` with a small `sub esp` and only part of the local touched reproduces from a `__declspec(align(16))` local (Havok-style `Vec4`), including its forced frame pointer; a 64-byte struct copy in the target is often four successive 16-byte member copies.
    - **Bit-preserving idioms:** `float` to `int` bit copies need a `FloatBits` union (`m_f`/`m_u`) to get integer moves instead of `flds/fstps`; `neg; sbb; inc` is MSVC's `== 0` (not `!= 0`); `(n & 0x3fffffff) * 16` keeps the mask where `<< 4` folds it away.
    - **RELOC provenance:** explicit `// RELOC:` offsets must be derived from the **target** instruction stream (PE bytes), never from the base object - a wrong offset silently corrupts the extracted target.

9. **LTCG verification mode (Wave 18):**
    - With the declaration corrected to caller-clean (`__cdecl`) and the natural parameter order, `/GL`+`/LTCG` reproduces the target's custom register allocation for the caller-clean `ret` family: **7/8 probe targets MATCH** (`fill_48`, `fill_24`, `fill_28`, `fill_rope52`, `uninit_fill_n_28`, `uninit_fill_n_48`, `iscleared`) vs 2/8 with exact single-TU declarations.
    - The residual before the fix was exactly one instruction (`mov ecx,[ebp+8]` vs `mov eax,[ebp+8]`): under `__cdecl` the first declared parameter is always at `[ebp+8]`, so the target proves which parameter was declared first.
    - Caller shapes (`ctx`, `multi`, export) are inert; `/OPT:REF|ICF|NOREF` are inert; LTCG only rewrites *internal* symbols.
    - It is not hermetic and never converts callee-clean to caller-clean: it verifies source, it does not build the project.
    - Wave 19 candidate sweep: 4 of 7 refuted with evidence (`copy64_init`, `FUN_00bda3c0`, `FUN_004fb8a0`, `FUN_004c31e0`), the 2 deleting dtors confirmed blocked (no `push esi` under LTCG), `DialogAchievementsMsg::MsgProc` a lower bound (94.5%, callee 1 KB unreconstructed), `iscleared` re-confirmed MATCH. Policy in §8 item 3: probe only caller-clean `ret` targets with a parameter-order hypothesis; never callee-clean `ret N`, parameterless x87 helpers, or compiler-generated dtors.

---

## 6. Current Status (After Wave 53)

### Wave 53 audit

`SpinTires.exe` gained **326 exact functions / 9,924 B**; `Game.dll` gained **52 / 1,588 B**. The full build covers **146 units and 28,639 unique VAs**; 371 new annotation ranges were checked against `functions.tsv` addresses/sizes and for overlaps, and no non-allow-listed duplicates were introduced. Seven pre-existing functions also reached 100% (`w43_leaf2` four functions, `w52_leaves` three), and eleven existing near-matches improved with zero regressions.

| Unit | Exact delta | Changes |
| --- | ---: | --- |
| `exe/w43_leaf2` | +4 / 324 B | Match `C975070::Call` (`0x00975070`, 41 B), `C5d43f0::Call` (`0x005d43f0`, 39 B), `_FUN_006f66b0` (96 B), and `_FUN_006f5f00` (148 B). `C5d43f0` uses a conditional expression to preserve the EAX/EDX chain; `_FUN_006f66b0` reads the second scale from `b[1]` and unrolls both four-element loops; `_FUN_006f5f00` uses a derived `pa = a + 4` view for the final product. `C5a44b0::Call` improves 92.800% → 95.200% after loop unrolling. |
| `exe/w52_leaves` | +3 / 1,688 B | Match `HkVec4Pair::setMul` (`0x009c6a40`, 669 B), `chooseBestChild710` (`0x00662be0`, 710 B), and `initMotionStatePos` (`0x0079b760`, 309 B). `HkVec4::setMul4` and the quaternion helpers use pointer loops; `initMotionStatePos` copies `m_60` from `m_70`. Near-match improvements: `setInverse` 91.291% → 97.493%, `setMulInvA` 90.889% → 98.261%, `calcAabbCenter` 90.068% → 96.539%, `applyPointImpulseBox` 98.000% → 99.878%, `setRotated` 95.987% → 97.424%, `calcAabb` 95.872% → 95.986%, `setMulInvB` 87.990% → 92.263%, and `Push16Vec::Push` 92.690% → 93.103%. |
| `exe/exe_aw` | — | `Float12::Add` (`0x00a03500`): use local self/derived source pointers; 99.474% → 99.737% (one x87 FADD commute pair remains). |
| `exe/w43_leaf0` | — | `_w43_5aa7a0` (`0x005aa7a0`): correct the two shifted-mask steps; 92.759% → 99.655% (final integer-add association remains). |
| `exe/w53_leaves_a` | +19 / 1,104 B | New x87 unit: 19 TLS bump-allocation wrappers (`0x0064d150`–`0x00982c30`), parameterized by per-site element scale, reading `g_W53_TlsIndex` and calling `GrowHook` on overflow. |
| `exe/w53_leaves_b` | +17 / 1,773 B | New x87 unit: 17 TLS-arena-backed vector initializers (`0x005b4160`–`0x00a00f80`) with `ReserveHdr` fields and rounded allocation calls (`Arena105Method::Alloc`). |
| `exe/w53_leaves_c` | +26 / 1,221 B | New x87 unit: container growth/resize families (`ResizeWith`, `GrowGlobal`, `ReserveSimpleGlobal`, `ReserveSimple` at `0x00408cf0`–`0x008db6c0`) sharing `FUN_005973d0`. |
| `exe/w53_leaves_d` | +26 / 1,070 B | New x87 unit: TLS allocator free helpers (`TlsFree2<Size>`), 13 vftable-store/free `ctor` bodies, four `Tidy` bodies, and nine scalar-deleting `Destroy` wrappers. |
| `exe/w53_leaves_e` | +17 / 551 B | New x87 unit: four `Run` pointer-forwarding wrappers, five `Call` wrappers, six intrusive-pointer `Assign` helpers, one three-word `Assign`, and one refcounted `Assign`. |
| `exe/w53_leaves_f_a` | +52 / 505 B | New x87 unit: tiny standard-ABI getters, setters, field masks, and simple arithmetic leaves across `0x0040..0x0096`. |
| `exe/w53_leaves_f_b` | +13 / 696 B | New x87 unit: 32-bit byte-rotate, global 8-word block copies, indexed field updates, size alignment, scale/offset arithmetic, and packed bit extraction. |
| `exe/w53_leaves_f_c` | +11 / 164 B | New x87 unit: x87 float getters/setters and compact initializers (`0x00525640`–`0x009f3a20`). |
| `exe/w53_leaves_f_thunks` | +138 / 828 B | New x87 unit: 138 `/OPT:ICF` copies of the `std::basic_string` destructor tail-jump thunk at `0x00413390` (6 B each). |
| `game/w53_game_leaves` | +31 / 1,106 B | New Game.dll unit (`/GS-`): `std::bad_alloc`/`logic_error`/`out_of_range`/`length_error` dtors and copy ctors, six `std::string`/`wstring` member-destructor thunks, singleton/tag wrappers, `MapHolder::addLow/addHigh`, `_wcsicmp` comparator, save-ID reader, and allocation/format helpers. |
| `game/w53_game_leaves_hi` | +3 / 158 B | New Game.dll unit (`/Oy- /GS-`): a `std::string::resize` wrapper (`0x100a1e20`), syntax-depth guard (`0x100cc100`), and float-threshold predicate (`0x100ac1c0`). |
| `game/w53_game_singleton_dtors` | +14 / 252 B | New Game.dll unit: explicit instantiations of the `SINGLETON_OBJECT<T>` non-deleting destructor template (`0x100119a0`–`0x100b30d0`). |
| `game/w53_game_singleton_getters` | +4 / 72 B | New Game.dll unit: singleton getters recovering the enclosing dialog from the `+0x28` singleton base subobject (`0x10006c60`, `0x10013df0`, `0x1001b010`, `0x1001b030`). |

Wave 53 also updates `README.md`, the Wave 53 Git handoff below, and `decomp/gate_baseline.json` after verification against Wave 52. The full build retains the same three pre-existing compiler warnings (`MSVC exception` header `strcpy_s` C4985 and two `exe_n` C4355) and the one allow-listed `0x100b8a40` fold. Lead probes on `exe/w51_havok59` (`quatToRotation` stack-slot coloring and `setTransformedPosQB` x87 load order) and `setInverseA/B` expression grouping did not change their scores; all remain documented near-matches.

### Wave 52 audit

`SpinTires.exe` gained **24 exact functions / 7,361 B**; `Game.dll` gained **3 / 234 B**. The build covers 133 units and 28,268 unique VAs. The 41 new annotation ranges were checked for overlaps; 236 changed relocation annotations were checked against retail operand boundaries.

| Unit | Exact delta | Changes |
| --- | ---: | --- |
| `exe/exe_ak` | +1 / 703 B | Instantiate `chooseBestChild<1>` at `0x00889bd0` from the matched BVH template. |
| `exe/exe_g`, `exe/exe_y` | — | Rework heightfield vector conversion and multiplication in `hk_ray_w38.h`, using references to individual integer lanes. Pin the FP constants and square-root calls in three `collideSpheres` bodies (`0x004c4120`, `0x0070dae0`, `0x0070e2d0`); now 97.79%, 97.47%, and 97.47%. |
| `exe/w51_havok59` | +1 / 272 B | Add lane and column views and adjust quaternion/transform helper scheduling. `dot4_4vs4` (`0x00599fb0`) matches. |
| `exe/w51_leaves8c` | +4 / 2,079 B | Match both matrix-add bodies (`0x00a021e0`, `0x00a03960`), the box initializer (`0x0070cb80`), and the matrix/vector product (`0x00a02a70`). Refactor matrix/quaternion helpers; retain the independently scheduled `Mat3::SetMulB` at its Wave 51 score (97.06%) after the shared helper lowered it. |
| `exe/w52_leaves` | +18 / 4,307 B | New x87 unit: 40 bodies / 15,214 B. Exact work includes four TLS span wrappers, three nested-vector destructors, two allocator tail forwarders, two BVH metrics, and six vector/motion routines plus TLS bump allocation. The forwarders at `0x00595d60`/`0x005b7960` match with unsigned size/alignment arguments and a returned allocation pointer. Source/header, manifest, and objdiff registration are tracked. |
| `game/ctrl_a` | — | Pin both `ScrollView::SetValue` call operands; the EDI receiver remains an ABI mismatch. |
| `game/dialogs_gameplay` | — | Correct cargo-event relocations, use the recovered cargo vector for the checked lookup, and model the control ID in EDX in `DIALOG_LOAD_AREA::OnClose`. Keep the actual focus, kiosk and dialog arguments explicit: callees at `0x100da200`, `0x10013450`, and `0x100e2db0` read ESI, and `0x100199c0` expects the vector in EAX and index in ECX. A no-argument declaration for the kiosk check gave a misleading exact score. |
| `game/dxut_helpers` | +1 / 87 B | Match the wide-string copy worker at `0x100da7f0`; correct two Lua call operands and the Lua array tally store order. |
| `game/w47_a` | — | Correct the reset helper call operand and allocator callback declaration; `0x1004a540` reaches 94.62%. |
| `game/w47_b` | +2 / 147 B | Match the executable allocator wrapper (`0x10092e90`) and `VirtualAlloc` wrapper (`0x10088820`). Fix the scratch-copy helper signature and retain the explicit ESI receiver in the model for `0x1005bcc0`. At `0x10094e80`, the destructor loop at `0x10095530` receives the end iterator in EDI; replacing an empty-argument stand-in with a real end argument gives a 75.82% near-match. |
| `game/w47_c` | — | Correct allocator dispatch and call relocations; `0x100a5610` reaches 89.23% and `0x100b5250` reaches 99.26%. |
| `game/wave9_c` | — | Correct the `GetKeyState` IAT relocation and reconstruct the keyboard selection range; `0x100deda0` reaches 88.79%, with the custom `ShowItem` argument still unresolved. |

Wave 52 also updates `README.md`, the Wave 52 Git handoff below, and `decomp/gate_baseline.json` after verification against Wave 51.

### Wave 51 audit (`SpinTires.exe`)

| Work | New exact functions | Exact bytes gained |
| --- | ---: | ---: |
| `exe/w51_havok59`: quaternion multiplication and inverse transforms | 5 | 2,178 B |
| `exe/w51_leaves8c`: matrix subtraction, transform constructors, Jacobian evaluation, event queue trimming, and orthogonal projection | 13 | 3,820 B |
| `exe/exe_r`: tagged-capacity vector destruction, resizing, and insertion | 22 | 2,885 B |
| `exe/exe_w`: compiler-emitted adjustor thunks and x87 square-root wrapper | 22 | 186 B |
| Other existing exe units: relocation operands, TLS allocation and forwarding, constructors, BVH child selection, and x87 scheduling | 32 | 3,399 B |
| **Total** | **94** | **12,468 B** |

- Registered 42 new function VAs: 41 in the two new units and the `0x006dc6b0` adjustor thunk in `exe_w`. Checked all 42 for overlapping annotated ranges. `0x006dc6b0` is referenced by the secondary-vtable slot at `0x00bf7f28` and subtracts `0x14` from `this` before jumping to `0x006dc6f0`. Thunks that jump to the same primary method share its declaration.
- In `exe_af`, the two 82 B initializers (`0x007e1a20`, `0x007e7480`) use a two-word zeroed field. `memset` on that field keeps the zeroing after the vtable stores, reproducing the retail schedule.
- In `w51_leaves8c`, `OrthProj::AddOrth` matches with a named projected vector. The matrix add at `0x00a021e0` still differs at the `fld`/`fadd` operand order for lane `+0xb0`. `w51_havok59`'s `quatToRotation` (`0x0059bd40`) first differs on the x87 spill to `[esp+0x40]` versus `[esp+0x30]`. These remain near-matches.
- The TLS wrappers at `0x0084dc20` and `0x00852eb0` share index `0x00cba834` and allocator `0x00c9d034`. Both reach 99.75%; the remaining difference starts at `lea esi, [edx+0xf]` versus `lea ecx, [edx+0xf]` for the rounded allocation size.

#### Wave 51 change log by unit

Unit names below map to `decomp/src/exe/<unit>.cpp`; related headers are in `decomp/include/exe/`. The delta counts newly exact functions and bytes, including functions already annotated in Wave 50.

| Unit | Exact delta | Changes |
| --- | ---: | --- |
| `exe_aa` | — | `VtFloat80::Init_ab70` at `0x0075ab70`: use the retail epsilon constant and correct the vtable relocation operand; 25.00% → 33.33%, with the x87 store still scheduled early. |
| `exe_ac` | +1 / 351 B | `AcInit351::Init`: fix both sets of table relocation offsets and preserve the order of the field and final array-element stores. |
| `exe_ae` | +1 / 15 B | `TwoF` at `0x007d3b70`: use the shared float epsilon literal and its single constant-pool relocation. |
| `exe_af` | +8 / 840 B | Fix the two `Ctor82` VA/template pairings, call operand, and zeroed field; correct the two `Reserve70` caller-clean signatures; match two `Destroy100Host` loops and two `Make168` routines. Two 96 B siblings at `0x007ef2c0`/`0x007f0dc0` reach 80.90%. Both `Make64` factories retain their Wave 50 score (84.33%) after the store-order probe. |
| `exe_ai` | +1 / 257 B | Reconstruct `0x0085ab30` as a two-argument wrapper with an inlined TLS-backed span constructor/destructor, direct `TlsGetValue`, and a caller-clean fill call. |
| `exe_am` | — | `VtblBig::Init_8cd490`: reconstruct the byte and word arguments and pin the vtable operand; 50.44% → 54.91%. |
| `exe_an` | +2 / 96 B | Correct vtable relocation offsets and initialization order for `VtblWide`; the six `0x008fdb80`–`0x008fe380` family members reach 94.38%. |
| `exe_ao` | — | Correct flag-store order and the `AoValPushB` call operand at `0x0090f920`; 74.19% → 86.15%. |
| `exe_at` | — | Use typed vector accesses for the impulse calculation at `0x009a21d0` (99.85%); fix both constant relocations at `0x009a1f10` (76.02%). `Mat4::Eval` remains 99.77%. |
| `exe_au` | +2 / 433 B | Correct x87 operand and temporary order in the projection helpers; `0x009c7420` and `0x009c7950` match, `0x009c7a00` reaches 96.16%. |
| `exe_aw` | +4 / 241 B | Recover the TLS bump allocator's returned cursor and member slow paths, including `TlsGetValue` and slow-call operands. |
| `exe_b` | — | Correct the global and compiler constant-pool operands in `0x0042fd50`; 62.11% → 87.00%. |
| `exe_bf` | — | Correct the call operands and preserve the two null checks at `0x00b29f80`; 87.50%, with only `push ecx`/`pop ecx` absent. |
| `exe_o` | +1 / 44 B | Correct both call operands in `Clear8N<0>` at `0x005c6970`. |
| `exe_p` | +1 / 703 B | Reverse the two vector-add operand orders in shared `hk_bvh_w38.h`; `chooseBestChild<0>` at `0x005f4e50` matches. |
| `exe_q` | +7 / 258 B | Correct `TlsGetValue` operands in six forwarders and the helper call in `GrowVec42::Reserve`. |
| `exe_r` | +22 / 2,885 B | Reconstruct nested vector resize/clear/release loops, tagged capacity and allocator dispatch, ownership release, and insertion return values. Also correct the holder push ABIs, `FlaggedCmp` branch/call, and clear-range indexing; `0x00632f50`, `0x0063ae40`, `0x00638d50`, and `0x0063af20` remain partial. |
| `exe_s` | +2 / 51 B | Correct the `TLS_Forward28` mangled name and import operand; recover the `InitPair_e540` output type and relocation operand. |
| `exe_u` | +1 / 60 B | Construct the two-pointer local in `F1B0` at `0x0069c1b0` and pin the actual call operand. |
| `exe_w` | +22 / 186 B | Group 21 compiler-generated adjustor thunks by primary method, including one new VA; use the compiler's `__CIsqrt` expansion at `0x006c0da0`. |
| `exe_y` | +1 / 50 B | Reconstruct `0x007054f0` as a multiple-inheritance constructor with an intermediate base vtable store. |
| `w44_fam2` | — | Correct both TLS-backed buffer wrappers' argument order, shared TLS/allocator referents, and alloc/free fast and slow paths; 99.75% apiece. |
| `w51_havok59` | +5 / 2,178 B | New unit: 19 annotations / 7,244 B covering quaternion, matrix, and rigid-body math/initialization. Five exact inverse-transform and quaternion-multiply functions. |
| `w51_leaves8c` | +13 / 3,820 B | New unit: 22 annotations / 9,124 B covering larger math leaves, constructors, event trimming, and projection. |

Both new units use MSVC 9 x87 (`no_sse2`, `/fp:precise`) and have source, layout headers, manifests in `decomp/units.d/`, and checked-in `decomp/objdiff.json` registrations. The full build and old-baseline gate passed across 132 units and 28,227 unique VAs, with the three existing compiler warnings and one allow-listed Game.dll fold. The audited baseline was then refreshed in `decomp/gate_baseline.json`, and `README.md` was synchronized with the coverage below.

### December 20–25 Campaign (Waves 21–37)

Systematic shape-twin scanning (`tools/` scripts + `/tmp/opencode/twin_scan.py`), family-fix propagation, descending-size large-body analysis, and Wave 37 unclaimed-cluster mining raised the exe from `173,905` to **`568,859` exact bytes** (`2.096%` → **`6.855%`** of `.text`; `8,499` → **`25,230`** matched functions), and Wave 37 opened `game/wave37_vtables` to lift `Game.dll` from `11,690 B` / `256` functions to **`12,753 B` / `287` functions** (`1.295%` of `.text`, `1.350%` of `functions.tsv`). All 93 unit builds and `python3 tools/byte_gate.py` pass with no regressions or unexpected duplicate VAs.

Key verified source idioms that cracked whole families: `AllocVtbl` external-symbol view of `0x00c9d034`, non-CSE `T* const* slotView = &slot; **slotView = ...;` (refuted the 55 B push-family "LTCG wall" — 85+ functions), explicit int-returning `__thiscall` vtable slot dispatch, polymorphic `__thiscall` TLS `+0x2c` allocator context, `fill8Loop` guard-clause + named loop pointers, zero-initialized 4-byte struct by value (`xor eax,eax; mov [g],eax`), named `bool` local before out-store, reversed trailing stores, and `float* p1 = m1->m;` pointer aliases for x87 commutes.

The largest unclaimed bodies (18–45 KB) are provably blocked in single-TU MSVC 9 under project rules: `FUCOMI`/`FCMOV` selects, `__alloca_probe` + multi-KB opaque scratch layouts, `/GS-` cookie-free FS:[0] EH frames, and LTCG custom-register callees (EAX/ECX/EDX/ESI/EDI live-ins). The largest repeated family (2,335 × 10 B `_CxxFrameHandler3` stubs, 23,350 B) is linker-emitted `.xdata$x` code with an EAX FuncInfo protocol unreachable from legal C++.

### Wave-by-Wave Progress (`Game.dll`, `msvc9` `15.00.30729.01`)

| Wave | Focus | Unique 100% MATCH | Exact Bytes | Total Reconstructed |
| --- | --- | ---: | ---: | ---: |
| W1 | Toolchain + `CDXUTControl`, widgets, collision, wheel listener | 40 / 48 | 915 B | 1,692 B |
| W2 | `scene_objects`, `game_controls`, extended DXUT controls | 75 / 104 | 2,349 B | 4,300 B |
| W3 | `dxut_lists`, `dialogs_menu`, `dialogs_gameplay` | 106 / 162 | 3,368 B | 7,141 B |
| W4 | Medium/large DXUT, Havok motors, dialogs (+4,367 B) | 106 / 185 | 3,368 B | 11,508 B |
| W5 | Pure C++ polish + `/GL` `/LTCG` probe | 112 / 185 | 3,826 B | 11,511 B |
| **W6** | **Non-vtable leaf/helper blocks (`0x1007..0x100e`)** | **155 / 251** | **6,225 B** | **16,263 B** |
| **W7** | **Low leaves (`0x1000..0x1006`, `0x100a`) + polish (`dec` barrier fix, solver clamps)** | **197 / 290** | **9,240 B** | **18,910 B** |
| **W8** | **High leaves (`0x1007..0x100f`) + near-match polish (UTF, `wave7_c`, `ui_medium`, `gameplay_medium`)** | **251 / 339** | **11,207 B** | **20,251 B** |
| **W9** | **Large vtable methods (`DIALOG_*`, `CDXUT*`) + `/GL` `/LTCG` probe** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W10** | **`SpinTires.exe` bootstrap (`0x0040..0x004b`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W11** | **`SpinTires.exe` breadth (`0x004c..0x0057`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W12** | **`SpinTires.exe` breadth (`0x0058..0x0063`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W13** | **`SpinTires.exe` breadth (`0x0064..0x006f`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W14** | **`SpinTires.exe` breadth (`0x0070..0x00a5`, 27 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W15** | **`SpinTires.exe` breadth (`0x00a6..0x00b1`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W16** | **`SpinTires.exe` breadth (`0x00b2..0x00bd`, 6 units; Game.dll unchanged)** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W17** | **`SpinTires.exe` last code range (`0x00be..0x00bf`) + Game.dll near-match polish; Game.dll unchanged** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W18** | **LTCG verification mode + inventory + Game.dll fuzzy polish; no new exacts** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W19** | **LTCG candidate probe + residue-note sweep (602 notes); no new exacts** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W20** | **Weak-unit refill (`exe_av`, `exe_bg`, `exe_be`, `exe_bf`, `exe_bh`) + `fill_*` polish; Game.dll exacts unchanged** | **256 / 351** | **11,690 B** | **23,142 B** |
| **W49** | **Controller-only campaign: `dxut_medium` +2 MATCH (+390 B), `ctrl_c` purecall (+6 B); all 64 unowned controller vtables surveyed** | **431 / 551** | **20,643 B** | **34,181 B** |
| **W50** | **Idiom propagation (`dxut_widgets` +158 B), Game.dll `w50_bodies` (+333 B), exe twins (+1,162 B), exe_av RELOC-offset fix (+942 B)** | **436 / 559** | **21,134 B** | **34,951 B** |
| **W51** | **Exe math, container and ABI reconstruction** | **436 / 559** | **21,134 B** | **34,951 B** |
| **W52** | **Wide-string copy worker and two allocator wrappers** | **439 / 559** | **21,368 B** | **34,951 B** |
| **W53** | **Exact leaf mining and near-match polish across both modules** | **491 / 611** | **22,956 B** | **36,539 B** |

### Aggregate Coverage

- **Raw (all 146 units):** `27,205 / 28,640` functions MATCH, `709,810 / 852,005 B` (`83.3%`)
- **Unique (`Game.dll`):** **`491 / 611` functions MATCH, `22,956 / 36,539 B` (`62.8%`)**, 1 expected duplicate VA
  - vs `analysis/Game.dll/functions.tsv` (5,925 funcs / 944,552 B):
    - Exact 100.0% match: **`22,956 / 944,552 B` (`2.430%`)**, **`491 / 5,925` functions (`8.29%`)**
    - Reconstructed (exact + near-match): **`36,539 / 944,552 B` (`3.869%`)**, **`611 / 5,925` functions (`10.31%`)**
  - vs PE `.text` `VirtualSize` (984,743 B): `22,956 / 984,743 B` (`2.331%`) exact
- **Unique (`SpinTires.exe`):** **`26,713 / 28,028` functions MATCH, `686,851 / 815,463 B` (`84.2%`)**, 0 duplicate VAs
  - vs `analysis/SpinTires.exe/functions.tsv` (68,355 funcs / 7,704,027 B): `686,851 / 7,704,027 B` (`8.915%`) exact, `26,713 / 68,355` functions (`39.08%`)
  - vs PE `.text` `VirtualSize` (8,298,496 B): `686,851 / 8,298,496 B` (`8.277%`) exact
- **Layout assertions across 127 headers (excl. `decomp_macros.h`):** **8,611 `DECOMP_OFFSET_ASSERT`**, **675 `DECOMP_SIZE_ASSERT`**

### Per-Unit Breakdown

| Unit | Config | Exact / Total B | Exact % | MATCH | Header Asserts (O/S) | Contents |
| --- | --- | ---: | ---: | ---: | ---: | --- |
| `game/dxut_control` | default | 180 / 180 B | **100.0%** | 17 / 17 | 29 / 4 | `CDXUTControl` base methods |
| `game/scene_objects` | default | 698 / 888 B | **78.6%** | 17 / 21 | 14 / 14 | `FLARE`, `MODEL_ATTACHMENT`, `OCCLUSION_QUERY`, `ROPE_*`, `RESOURCE_TEXTURE`, `DRIVE_NAVIGATION`, `TRUCK_STATION`, `VIDEOMEMORY_OBJECT` |
| `game/game_helpers` | `/GS-` | 1,243 / 1,243 B | **100.0%** | 18 / 18 | 19 / 6 | Non-vtable `0x1007..0x1009`: `OrbitCamera_OnMouseMove`, `isInsideFrustum`, 5 RB-tree rotates, 3 RB-tree `dec` iters (**MATCH** Wave 7 via `_ReadWriteBarrier`, §5.6) |
| `game/dxut_helpers` | `no_sse2`, `/Oy- /GS-` | 1,175 / 1,876 B | **62.6%** | 19 / 25 | 43 / 11 | Non-vtable `0x100d..0x100e`: Lua 5.1.4 (`lua_cleartable` 231B, `luaD_correctstack` 142B, `lua_computesizes` 125B), DXUT helpers, `CDXUTScrollBar::cap` |
| `game/dxut_widgets` | `no_sse2`, `/Oy-` | 429 / 760 B | **56.4%** | 9 / 11 | 16 / 5 | `CDXUTSlider`, `CDXUTButton`, `CDXUTCheckBox`, `CDXUTControlScroller` |
| `game/dxut_lists` | `no_sse2`, `/Oy- /GS-` | 671 / 1,262 B | **53.2%** | 10 / 17 | 23 / 5 | `CDXUTStatic`, `ProgressBar*`, `ListBox*`, `ComboBox` (`OnHotkey` 95B), `EditBox` (`UpdateRects` **342B MATCH**) |
| `game/game_controls` | `/GS-` | 545 / 1,043 B | **52.3%** | 15 / 28 | 24 / 11 | `PICTURE_CONTROL_WITH_TOOLTIP`, `VEHICLE_PREVIEW_*`, `GAME_LEVEL_CONTROL`, `GUI_DIALOG`, `DIALOG_LANGUAGE`/`ADS`/`MESSAGEBOX` |
| `game/dialogs_menu` | `/GS-` | 465 / 907 B | **51.3%** | 21 / 28 | 18 / 11 | `STAR_CONTROL`, `DIALOG_ACHIEVEMENT*`, `DIALOG_CHOOSE_*`, `DIALOG_GAME_MENU`, `DIALOG_MOD_PICKER`, `DIALOG_MAIN_MENU`, `DIALOG_PLAY` |
| `game/collision` | default | 154 / 302 B | **51.0%** | 5 / 7 | 16 / 7 | `hkpCdBodyPairCollector`, `SINGLE_COLISION_DETECTOR`, `COLLISION_DETECTOR_WITH_SYSTEM_ID_WHITELIST` |
| `game/dialogs_gameplay` | default | 272 / 675 B | **40.3%** | 5 / 13 | 18 / 9 | `DIALOG_RECEIVING_STATION`, `DIALOG_LOCKED_GARAGE`, `DIALOG_FUEL_STATION`, `DIALOG_CARGO_SOURCE_BASE`, `DIALOG_KIOSK`, `DIALOG_LOAD_AREA` |
| `game/dxut_controls_ext` | `no_sse2`, `/Oy- /GS-` | 263 / 680 B | **38.7%** | 5 / 8 | 23 / 4 | `CDXUTPictureButton`, `CDXUT3StatePictureButton`, `CDXUTScrollBar` |
| `game/wheel_listener` | `/Oy- /GS-` | 152 / 450 B | **33.8%** | 9 / 13 | 47 / 14 | `combineWheelListener` (MI `0x7c`B + 3 adjustor thunks), `EXE_VEHICLE_WHEEL_PARAMS` (`0x134`B), `VEHICLE_WHEEL_PARAMS` (`0x188`B) |
| `game/havok_math_helpers` | default | 875 / 1,636 B | **53.5%** | 13 / 23 | 18 / 7 | Non-vtable `0x100b..0x100c`: `zlib_init_block` (117B), `zlib_bi_reverse` (23B), `utf32_to_utf8_len` (67B), `utf16le/be_to_utf8_len` (**MATCH** Wave 8, §5.7), `emit_rel_jmp`, 5 vtable inits, solver helpers (`clamp_solver_material`, `solve_friction_clamp` **MATCH**); remaining `fill_*` are `ret` vs `ret 4` LTCG-blocked |
| `game/wave7_a` | `/GS-` | 878 / 878 B | **100.0%** | 12 / 12 | 19 / 4 | `0x1000..0x1001` leaves: RB rotates/`dec`/`inc` (nodes `+0x0F/+0x11/+0x1D`), `set_two_fields`, `WaveException` copy ctor, `debug_output` |
| `game/wave7_b` | default | 809 / 809 B | **100.0%** | 12 / 12 | 39 / 8 | `0x1003..0x1005` leaves: RB Node11/15 pair, `@FUN_*` fastcall leaves, `DeletingDtor` |
| `game/wave7_c` | `/GS-`, `/Oy-` pragma (`0x100a`) | 960 / 960 B | **100.0%** | 15 / 15 | 49 / 22 | `0x1006`+`0x100a` leaves/helpers: RB Node45 pair, `CreateEventW` wrapper, stdcall shim; `0x1006b740` and `0x100a9c90` **MATCH** Wave 8 (non-CSE views, §5.7) |
| `game/wave8_a` | `/GS-` | 320 / 320 B | **100.0%** | 6 / 6 | 21 / 3 | `0x1007..0x1009` leaves/helpers: 3 RB `inc` iterators (88B, tsv 87), 3 non-leaf helpers; other leaves in range are LTCG custom-reg blocked |
| `game/wave8_b` | `/Oy-` | 189 / 189 B | **100.0%** | 10 / 10 | 14 / 3 | `0x100b..0x100c`: stdcall `E_NOTIMPL` stubs, zlib init/malloc/free thunks, CRT commit helper; `__SEH_epilog4` documented blocked (fs:[0] asm) |
| `game/wave8_c` | `no_sse2`, `/Oy- /GS-` | 193 / 247 B | **78.1%** | 14 / 15 | 1 / 1 | `0x100d..0x100e`: 13 `Unwind@` guard stubs + global store (**MATCH**, §5.7); `0x100d4770` 94.8% (caller-clean `ret` epilogue); 2 `CDXUTListBox` helpers LTCG-blocked |
| `game/wave8_d` | default | 585 / 585 B | **100.0%** | 18 / 18 | 4 / 4 | `0x100f` `.text` tail: 8 `Unwind@` stubs, global pair/block copies, bitfield clear |
| `game/wave9_a` | `/GS-` | 16 / 78 B | **20.5%** | 2 / 4 | 10 / 0 | `DIALOG_CONTROLS`/`DIALOG_SETTINGS` adjustor thunks **MATCH**; deleting dtors 91.7% (LTCG stack-`this`); 5 large methods blocked (`0x100dbff0`, `0x100e0c00`, `0x1005e1a0` custom cc) |
| `game/wave9_b` | `no_sse2`, `/Oy- /GS-` | 451 / 896 B | **50.3%** | 1 / 2 | 28 / 1 | `CDXUTComboBox::HandleKeyboard` **MATCH** (451 B section incl. switch tables, §5.7); `CDXUTComboBox::OnHotkey` 84.6%; 5 blocked (DXUT custom-cc callees) |
| `game/wave9_c` | `no_sse2`, `/Oy- /GS-` | 0 / 652 B | 0.0% | 0 / 2 | 12 / 1 | `CDXUTListBox::HandleKeyboard` 48.9%, `CDXUTControl::Refresh` 74.2%; `ListBox::Render`/`HandleMouse`, `STAR_CONTROL::Render` blocked |
| `game/wave9_d` | `/GS-`, `/EHa` | 16 / 261 B | **6.1%** | 2 / 3 | 7 / 2 | `DIALOG_PLAY` adjustor thunks **MATCH**; `ServerResponded` 97.3%; 4 blocked (`0x100dbff0` EAX-this/EDI/ret 4) |
| `game/wave9_e` | `/GS-` | 0 / 1,004 B | 0.0% | 0 / 1 | 17 / 0 | `DIALOG_LOAD_AREA::OnConfirm` 52.4%; `OnSelectionChanged` + `contactPointCallback` blocked (hidden wstring ESI return, XMM/EDI custom inputs) |
| `exe/exe_a` | `no_sse2`, `/fp:precise` | 3,316 / 3,475 B | **95.4%** | 144 / 147 | 118 / 15 | `0x0040..0x0041`: RB rotates, x87 Vec4 ops, magic-division accessors, quaternion init, hk vtable stores, 21 span accessors |
| `exe/exe_b` | `no_sse2`, `/fp:precise` | 1,795 / 1,795 B | **100.0%** | 53 / 53 | 55 / 5 | `0x0042..0x0043`: 14 RB rotates, container accessors, magic-div counters, x87 `set_scale` (double divisor) |
| `exe/exe_c` | `no_sse2`, `/fp:precise` | 1,873 / 2,011 B | **93.1%** | 48 / 51 | 89 / 6 | `0x0044..0x0045`: 16 RB rotates, guarded counters, s64 setters, bitfield clears, vtable inits |
| `exe/exe_d` | `no_sse2`, no `/fp:fast` | 2,170 / 2,500 B | **86.8%** | 57 / 61 | 34 / 6 | `0x0046..0x0047`: 16 RB rotates, x87 Vec4 math (`add/sub/msub/fma/cross`), magic-div family, span shifts |
| `exe/exe_e` | default | 1,032 / 1,032 B | **100.0%** | 33 / 33 | 46 / 0 | `0x0048..0x0049`: magic-div `GetCount` family, intrusive-list splices, guarded globals with RELOC pins |
| `exe/exe_f` | `no_sse2`, `/fp:precise` | 1,445 / 1,858 B | **77.8%** | 58 / 60 | 44 / 11 | `0x004a..0x004b`: fastcall leaves, pool count getters, RB rotates, thiscall setters/inits |
| `exe/exe_g` | `no_sse2`, `/fp:precise` | 1,614 / 1,634 B | **98.8%** | 56 / 57 | 27 / 0 | `0x004c..0x004d`: span accessors, element counts, Vec4 x87 ops, tree splices, refcount helpers, corner-table init/lookup |
| `exe/exe_h` | `no_sse2`, `/fp:precise` | 1,195 / 1,310 B | **91.2%** | 46 / 49 | 25 / 2 | `0x004e..0x004f`: array-size accessors, element counts (÷6..232), grid accessors, x87 Vec4 scale/normalize, matrix transform (ICF pair) |
| `exe/exe_i` | `no_sse2`, `/fp:precise` | 3,083 / 3,297 B | **93.5%** | 118 / 120 | 66 / 7 | `0x0050..0x0051`: spans, nil probes, guarded ref-decrements (`m_refs += -1`), magic-div counts, 17 scalar deleting dtors, 24 global cleanup helpers |
| `exe/exe_j` | `no_sse2`, `/fp:precise` | 3,460 / 3,618 B | **95.6%** | 144 / 146 | 74 / 12 | `0x0052..0x0053`: ICF accessor families, refcount guards, 23 pool-allocation dispatchers, operator new/delete thunks, TLS accessors |
| `exe/exe_k` | `no_sse2`, `/fp:precise` | 792 / 815 B | **97.2%** | 32 / 33 | 54 / 1 | `0x0054..0x0055`: `>>N` accessors, magic-div counts (÷12..108), 3rd splice-template copy, global-vector helpers, x87 float→byte |
| `exe/exe_l` | `no_sse2`, `/fp:precise`, `/Od` pragmas (`0x57`) | 7,484 / 8,624 B | **86.8%** | 270 / 295 | 165 / 2 | `0x0056..0x0057`: 67 empty bodies, COM stubs, lock-guarded singleton getters, NVAPI load/unload + `/Od` wrapper family, pool dispatchers |
| `exe/exe_m` | `no_sse2`, `/fp:precise` | 2,712 / 3,186 B | **85.1%** | 102 / 108 | 50 / 6 | `0x0058..0x0059`: Havok vector/matrix helpers (`setMul`, `setMulAdd`, `setTranspose` MATCH), allocator headers, pool containers; `fxam`/SEH blocked |
| `exe/exe_n` | `no_sse2`, `/fp:precise` | 3,431 / 3,575 B | **96.0%** | 207 / 211 | 279 / 0 | `0x005a..0x005b`: record ctors, flag-mask getters, `At()` accessors (4/8/12-byte), fluent setters, tagged pointers, 4 RELOC pins |
| `exe/exe_o` | `no_sse2`, `/fp:precise` | 5,602 / 6,006 B | **93.3%** | 354 / 370 | 55 / 2 | `0x005c..0x005d`: 58 tagged inits, flag accessors, vtable installers, container helpers, static-guard singleton getter |
| `exe/exe_p` | `no_sse2`, `/fp:precise` | 2,139 / 3,050 B | **70.1%** | 81 / 93 | 169 / 0 | `0x005e..0x005f`: LCG steps, SSO ctors, x87 vector helpers, 16-byte block copies, `RangeInit` clones; `FUCOMI`/`FCMOV` selects blocked |
| `exe/exe_q` | `no_sse2`, `/fp:precise` | 4,399 / 5,256 B | **83.7%** | 245 / 269 | 378 / 0 | `0x0060..0x0061`: tagged triples, 30+ element accessors, erase-at-index, hash selectors, static-init guards, bulk copy/fill |
| `exe/exe_r` | `no_sse2`, `/fp:precise` | 1,751 / 2,727 B | **64.2%** | 60 / 82 | 188 / 5 | `0x0062..0x0063`: vector helpers over global allocator, intrusive-list `Pop` + refcount release, TLS dispatchers, deleting-dtor shapes |
| `exe/exe_s` | `no_sse2`, `/fp:precise` | 4,207 / 4,668 B | **90.1%** | 238 / 252 | 448 / 0 | `0x0064..0x0065`: float/word setters, `PushBack`, table getters, 16-byte copies; 2 functions mis-paired by duplicate `.text` names (base bytes identical) |
| `exe/exe_t` | `no_sse2`, `/fp:precise` | 1,890 / 2,880 B | **65.6%** | 92 / 105 | 73 / 19 | `0x0066..0x0067`: float accessors, cache fill/update, chain/node accessors, `MulAdd2`; `fcmov` minimum blocked |
| `exe/exe_u` | `no_sse2`, `/fp:precise /GS-` | 2,383 / 3,049 B | **78.2%** | 71 / 80 | 118 / 7 | `0x0068..0x0069`: vector destroys/ctors, forwarder wrappers, scalar deleting dtors, polymorphic inheritance chains |
| `exe/exe_v` | `no_sse2`, `/fp:precise` | 1,462 / 2,131 B | **68.6%** | 84 / 95 | 121 / 1 | `0x006a..0x006b`: matrix ops (99%), vtable inits, tag-word getters/setters, table accessors; 11 `fcmov` selects blocked |
| `exe/exe_w` | `no_sse2`, `/fp:precise` | 6,580 / 8,036 B | **81.9%** | 539 / 603 | 9 / 3 | `0x006c..0x006d`: dense standard-ABI leaf/template families; recovered from a worker with an empty report (2 unfinished functions dropped) |
| `exe/exe_x` | `no_sse2`, `/fp:precise` | 2,453 / 2,786 B | **88.0%** | 214 / 224 | 43 / 4 | `0x006e..0x006f`: container/bit-span/field-view families, out-pointer helpers; 14 `fcmov` selects blocked |
| `exe/exe_aa` | `no_sse2`, `/fp:precise` | 10,737 / 11,439 B | **93.9%** | 628 / 644 | 201 / 0 | `0x0074..0x0075`: buffer-release dtors, 124 empty stubs, tagged inits, vector `At`/`Reset` |
| `exe/exe_ab` | `no_sse2`, `/fp:precise` | 5,544 / 6,682 B | **83.0%** | 301 / 326 | 134 / 9 | `0x0076..0x0077`: header sentinels, capacity getters, vtable installers, packed half-float pairs, copy loops |
| `exe/exe_ac` | `no_sse2`, `/fp:precise` | 3,495 / 3,947 B | **88.5%** | 183 / 194 | 219 / 1 | `0x0078..0x0079`: range ctors, SSO ctors, stdcall header helpers, flag getters, vector ops |
| `exe/exe_ad` | `no_sse2`, `/fp:precise` | 2,955 / 3,884 B | **76.1%** | 140 / 155 | 249 / 0 | `0x007a..0x007b`: ICF clusters, SSO initializers, 14-function bit-reader family, tree walkers, bump allocators |
| `exe/exe_ae` | `no_sse2`, `/fp:precise` | 5,170 / 5,746 B | **90.0%** | 267 / 275 | 208 / 1 | `0x007c..0x007d`: 275/280 leaves claimed, MI-modelled vtable ctors, push/erase idioms |
| `exe/exe_af` | `no_sse2`, `/fp:precise` | 3,536 / 3,741 B | **94.5%** | 233 / 240 | 289 / 0 | `0x007e..0x007f`: accessors across 7 strides, polymorphic ctors (60 RELOC-pinned), fill/copy loops |
| `exe/exe_ag` | `no_sse2`, `/fp:precise` | 1,823 / 2,485 B | **73.4%** | 82 / 93 | 173 / 10 | `0x0080..0x0081`: ICF-heavy ctors/getters, table accessors; copy-ctor vs struct-assign distinction |
| `exe/exe_ah` | `no_sse2`, `/fp:precise` | 4,142 / 5,507 B | **75.2%** | 301 / 317 | 122 / 8 | `0x0082..0x0083`: 317 annotated incl. 112 tiny leaves, epilogue-state return recovery, aligned frames |
| `exe/exe_ai` | `no_sse2`, `/fp:precise` | 1,132 / 1,738 B | **65.1%** | 49 / 53 | 68 / 2 | `0x0084..0x0085`: view init, gather copies, forwarders, TLS release, sqrt/fabs clones |
| `exe/exe_aj` | `no_sse2`, `/fp:precise` | 2,032 / 2,206 B | **92.1%** | 45 / 48 | 23 / 6 | `0x0086..0x0087`: x87 matrix-multiply family (670 B), broadcasts, TLS dtors, span releases |
| `exe/exe_ak` | `no_sse2`, `/fp:precise` | 2,045 / 2,102 B | **97.3%** | 184 / 186 | 68 / 6 | `0x0088..0x0089`: record ctors/accessors, element-table views, vtable pin/query pairs |
| `exe/exe_al` | `no_sse2`, `/fp:precise` | 3,715 / 3,715 B | **100.0%** | 227 / 227 | 11 / 7 | `0x008a..0x008b`: 227 MATCH via one template per shape, ICF families, singleton helpers |
| `exe/exe_am` | `no_sse2`, `/fp:precise` | 4,659 / 5,642 B | **82.6%** | 262 / 284 | 121 / 3 | `0x008c..0x008d`: range triples, ring buffer, intrusive refcount/smart-pointer helpers, 20+ vtable ctors |
| `exe/exe_an` | `no_sse2`, `/fp:precise` | 6,332 / 7,932 B | **79.8%** | 368 / 403 | 101 / 6 | `0x008e..0x008f`: 69 empty-range ctors, capacity-mask getters, 24 vtable ctors |
| `exe/exe_ao` | `no_sse2`, `/fp:precise` | 3,736 / 5,082 B | **73.5%** | 190 / 228 | 60 / 0 | `0x0090..0x0091`: 34 three-word ctors, packed-length accessors, polymorphic node ctors, float-bit classification |
| `exe/exe_ap` | `no_sse2`, `/fp:precise` | 2,918 / 3,669 B | **79.5%** | 162 / 175 | 94 / 0 | `0x0092..0x0093`: sentinel initializers, mask getters, stride accessors (2–144), block copies |
| `exe/exe_aq` | `no_sse2`, `/fp:precise` | 2,407 / 2,824 B | **85.2%** | 114 / 120 | 102 / 9 | `0x0094..0x0095`: mediator ctors, vector push/release families, TLS release dispatchers, sqrt wrappers |
| `exe/exe_ar` | `no_sse2`, `/fp:precise` | 1,399 / 1,930 B | **72.5%** | 82 / 91 | 102 / 0 | `0x0096..0x0097`: fill/copy helpers, accessors, vtable inits (worker report was garbled; unit verified clean) |
| `exe/exe_as` | `no_sse2`, `/fp:precise` | 2,312 / 2,312 B | **100.0%** | 107 / 107 | 174 / 7 | `0x0098..0x0099`: hkArray headers, fill/copy helpers, buffer cursors, RTTI-verified collector vtables |
| `exe/exe_at` | `no_sse2`, `/fp:precise` | 350 / 350 B | **100.0%** | 15 / 15 | 11 / 0 | `0x009a..0x009b`: record writers (float/byte union), sqrt/rsqrt/fabs wrappers |
| `exe/exe_au` | `no_sse2`, `/fp:precise` | 1,089 / 1,256 B | **86.7%** | 83 / 84 | 71 / 0 | `0x009c..0x009d`: small-method block, Vec3 math, count-scaled offsets, swizzle copies |
| `exe/exe_av` | `no_sse2`, `/fp:precise` | 3,448 / 5,247 B | **65.7%** | 91 / 103 | 165 / 20 | `0x009e..0x009f`: fabs/int-add helpers, timer/tag family, `Tri` ctors, char-class table |
| `exe/exe_aw` | `no_sse2`, `/fp:precise` | 1,944 / 2,699 B | **72.0%** | 97 / 110 | 89 / 3 | `0x00a0..0x00a1`: `Init` families, byte swaps incl. `PHYSFS_swap*` helpers |
| `exe/exe_ax` | `no_sse2`, `/fp:precise` | 405 / 405 B | **100.0%** | 20 / 20 | 21 / 0 | `0x00a2..0x00a3`: flagged getters, cursor pops, span sizes, NaN helpers, string compare |
| `exe/exe_ay` | `no_sse2`, `/fp:precise` | 264 / 410 B | **64.4%** | 10 / 11 | 21 / 2 | `0x00a4..0x00a5`: sparse-range reset/get/set helpers, node release, key compare, wstring validate |
| `exe/exe_az` | `no_sse2`, `/fp:precise` | 373 / 373 B | **100.0%** | 10 / 10 | 15 / 10 | `0x00a6..0x00a7`: handler-release, `FloatTarget` copy, key comparator, tracked-buffer contains (sparse) |
| `exe/exe_ba` | `no_sse2`, `/fp:precise` | 1,145 / 1,338 B | **85.6%** | 23 / 25 | 28 / 0 | `0x00a8..0x00a9`: holder accessors, sqrt/inv-sqrt ICF twins, 9x global cleanup, interface registration |
| `exe/exe_bb` | `no_sse2`, `/fp:precise` | 601 / 601 B | **100.0%** | 10 / 10 | 13 / 1 | `0x00aa..0x00ab`: COM factory/interface layouts, 6-bit pack with `align(64)` doubles, `Chain::ReleaseAll` |
| `exe/exe_bc` | `no_sse2`, `/fp:precise` | 649 / 762 B | **85.2%** | 17 / 18 | 23 / 2 | `0x00ac..0x00ad`: dot-basis, float compares, sqrt CRT copies, singleton release, 2D grid teardown |
| `exe/exe_bd` | `no_sse2`, `/fp:precise` | 428 / 428 B | **100.0%** | 26 / 26 | 31 / 1 | `0x00ae..0x00af`: COM release pairs, SSO string/container layouts, aligned-double `_CIsqrt`, flag setters |
| `exe/exe_be` | `no_sse2`, `/fp:precise` | 514 / 1,173 B | **43.8%** | 10 / 16 | 36 / 2 | `0x00b0..0x00b1`: field compares, vtable release/device helpers, threshold updates, fieldwise inequality |
| `exe/exe_bf` | `no_sse2`, `/fp:precise` | 761 / 1,831 B | **41.6%** | 18 / 29 | 27 / 2 | `0x00b2..0x00b3`: helper families, `WideCopy` ICF copies, forwarders |
| `exe/exe_bg` | `no_sse2`, `/fp:precise` | 274 / 441 B | **62.1%** | 7 / 10 | 25 / 2 | `0x00b4..0x00b5`: config resets, `_time64`, guarded call (sparse; 0 scanner leaves) |
| `exe/exe_bh` | `no_sse2`, `/fp:precise` | 254 / 909 B | **27.9%** | 8 / 17 | 6 / 5 | `0x00b6..0x00b7`: sqrt/inv-sqrt frames, saturating global update, `strchr` + string append |
| `exe/exe_bi` | `no_sse2`, `/fp:precise` | 97 / 97 B | **100.0%** | 2 / 2 | 6 / 1 | `0x00b8..0x00b9`: Lua 5.1 runtime views (`lua_pushlstring` + GC, float thunks) |
| `exe/exe_bj` | `no_sse2`, `/fp:precise` | 511 / 775 B | **65.9%** | 10 / 13 | 19 / 5 | `0x00ba..0x00bb`: state toggles, bump arena, checked walks, `InterlockedDecrement` release, `FloatBits`+`IntVec3` twin |
| `exe/exe_bk` | `no_sse2`, `/fp:precise` | 15,242 / 16,841 B | **90.5%** | 462 / 503 | 0 / 0 | `0x00bc..0x00bd`: static-init guards, table copies, x87 constant triplets, static-init ctor calls, `atexit` registrations, `D3DXVec3Normalize`, string ctors |
| `exe/exe_bl` | `no_sse2`, `/fp:precise` | 1,275 / 1,275 B | **100.0%** | 59 / 59 | 3 / 2 | `0x00be..0x00bf`: global copies, static-list registration, pointer stores, x87 record clears, 12-word matrix init |
| `exe/exe_y` | `no_sse2`, `/fp:precise` | 3,801 / 4,087 B | **93.0%** | 173 / 180 | 95 / 0 | `0x0070..0x0071`: array init/clear families, 21 accessors (10 strides), vtable inits, block copies |
| `exe/exe_z` | `no_sse2`, `/fp:precise` | 2,123 / 2,319 B | **91.5%** | 77 / 82 | 100 / 6 | `0x0072..0x0073`: word/byte setters, span accessors, table getters, matrix update, 20+ vtable ctors |
| `game/w53_game_leaves` | `/GS-` | 1,106 / 1,106 B | **100.0%** | 31 / 31 | 0 / 0 | std exception dtors/copy ctors, string member-destructor thunks, wrappers, map increments, comparator, save-ID reader |
| `game/w53_game_leaves_hi` | `/Oy- /GS-` | 158 / 158 B | **100.0%** | 3 / 3 | 0 / 0 | string resize wrapper, syntax-depth guard, float-threshold predicate |
| `game/w53_game_singleton_dtors` | default | 252 / 252 B | **100.0%** | 14 / 14 | 0 / 1 | `SINGLETON_OBJECT<T>` non-deleting destructor instantiations |
| `game/w53_game_singleton_getters` | default | 72 / 72 B | **100.0%** | 4 / 4 | 0 / 0 | singleton getters downcasting the `+0x28` base subobject |
| `exe/w53_leaves_a` | `no_sse2`, `/fp:precise` | 1,104 / 1,104 B | **100.0%** | 19 / 19 | 0 / 0 | 19 TLS bump-allocation wrappers parameterized by element scale |
| `exe/w53_leaves_b` | `no_sse2`, `/fp:precise` | 1,773 / 1,773 B | **100.0%** | 17 / 17 | 0 / 0 | TLS-arena vector initializer wrappers |
| `exe/w53_leaves_c` | `no_sse2`, `/fp:precise` | 1,221 / 1,221 B | **100.0%** | 26 / 26 | 0 / 0 | container growth/resize families sharing `FUN_005973d0` |
| `exe/w53_leaves_d` | `no_sse2`, `/fp:precise` | 1,070 / 1,070 B | **100.0%** | 26 / 26 | 0 / 0 | TLS free helpers, vftable-store `ctor`s, `Tidy` bodies, `Destroy` wrappers |
| `exe/w53_leaves_e` | `no_sse2`, `/fp:precise` | 551 / 551 B | **100.0%** | 17 / 17 | 0 / 0 | pointer-forwarding `Run`/`Call` wrappers and intrusive `Assign` helpers |
| `exe/w53_leaves_f_a` | `no_sse2`, `/fp:precise` | 505 / 505 B | **100.0%** | 52 / 52 | 0 / 0 | tiny standard-ABI getters, setters, field masks, and arithmetic leaves |
| `exe/w53_leaves_f_b` | `no_sse2`, `/fp:precise` | 696 / 696 B | **100.0%** | 13 / 13 | 0 / 0 | byte-rotate, global block copies, indexed field updates, alignment/bit leaves |
| `exe/w53_leaves_f_c` | `no_sse2`, `/fp:precise` | 164 / 164 B | **100.0%** | 11 / 11 | 0 / 0 | x87 float accessors/setters and compact initializers |
| `exe/w53_leaves_f_thunks` | `no_sse2`, `/fp:precise` | 828 / 828 B | **100.0%** | 138 / 138 | 0 / 0 | `/OPT:ICF` copies of the `std::basic_string` destructor tail-jump thunk |
| `game/dxut_medium` | `no_sse2`, `/Oy- /GS-` | 0 / 1,981 B | 0.0% | 0 / 8 | 1 / 1 | Medium DXUT render/input (57.9–98.6% fuzzy; `CheckBox::HandleMouse` 98.6%, `Button::HandleMouse` 97.6%; Wave 7: all 8 verified LTCG custom-cc blocked — see header note in `dxut_medium.cpp`) |
| `game/ui_medium` | `/GS-` | 101 / 1,282 B | **7.9%** | 1 / 7 | 36 / 7 | Medium dialog `MsgProc`/updates; `ModPickerUpdate::updateButtons` **MATCH** (101B, `ret 4` signature), `VehiclePreviewAnimatedLayout::UpdateRects` 96.2% (register coloring only); rest LTCG custom-cc-blocked |
| `game/gameplay_medium` | default | 53 / 1,104 B | **4.8%** | 1 / 8 | 39 / 9 | `hkMotorReferencedObject` deleting dtor **MATCH** (53B, `/Oy-` before include, §5.7); 4 `hkp*ConstraintMotor::clone` (70.2–93.5%), `drawPreview` 82.3%, `OnReceive` 67.5%, `CanReceive` 71.5% |

### Known Exceptions & Verified `functions.tsv` Truncations

- **1 expected duplicate VA (`/OPT:ICF` fold):** `0x100b8a40` (3 B `ret 4`) shared by `game/dxut_control` (`CDXUTControl::Render`) and `game/wheel_listener` (`hkpContactListener::collisionAddedCallback`). Zero accidental duplicates anywhere else.
- **16 verified `functions.tsv` size truncations** (explicit `size=` overrides in `.cpp`, confirmed via `llvm-objdump` / `tools/decomp_inspect.py` before `int3` padding):
  - `0x10010bf0` (`DIALOG_ACHIEVEMENT_ENTRY::UpdateRects`): real **116 B** (`functions.tsv` says `113`)
  - RB-tree `dec` iterators (7 sites: `0x1007c430`, `0x10081580`, `0x1008dce0`, `0x100094c0`, `0x10009530`, `0x1004be10`, `0x100624d0`): real **106 B** (`functions.tsv` says `104`)
  - RB-tree `inc` iterators `0x100095a0`, `0x10009620`, `0x10081700`, `0x1008daf0`, `0x1008db50` and fastcall leaves `0x10061670`, `0x100650d0`, `0x1004b9c0`: real **88 B** (`functions.tsv` says `87`)

---

## 7. Quality Rules & Conventions

When adding or editing units in `decomp/`:

1. **Pure clean C++ only:** Zero `__asm`/`_asm`, `__declspec(naked)`, `__emit`, `__declspec(allocate)`, hardcoded code byte arrays, `volatile` scheduling hacks, or fake stubs.
2. **Real ABIs only:** Only annotate functions matching standard C++ calling conventions (`__cdecl`, `__stdcall`, `__thiscall`, `__fastcall`). Skip LTCG custom-reg (`eax`/`esi`/`edi`/`ebx` input) functions in single-TU `.obj` mode unless documenting them as evidence.
3. **Deduplicate VAs:** Before adding a `// FUNCTION: Game.dll 0x...`, verify no other `.cpp` under `decomp/src/` already owns that VA.
4. **Assert layouts:** Add `DECOMP_OFFSET_ASSERT` and `DECOMP_SIZE_ASSERT` for every new/updated struct or class field verified from disassembly.
5. **Isolate new units:** Add new translation units via `decomp/units.d/<name>.json` rather than editing `decomp/units.json`.
6. **Verify before committing:** Run `python3 tools/decomp_build.py` (must succeed cleanly with `msvc9`, zero warnings, and zero unexpected duplicate VAs).
7. **Git workflow:** `main` tracks `origin/main` on [GitHub](https://github.com/linuxdoggo/spintires-decomp). Inspect the working tree and preserve any in-progress edits before syncing or starting a wave. Commit the verified source, manifests, `decomp/objdiff.json` when the unit roster changes, baseline, and progress notes; push `main` to `origin` without rewriting history. Retail binaries and `/decomp/build/` are ignored.

---

## 8. Suggested Next Steps

1. **Remaining clean non-vtable leaves** (use `tools/find_abi_leaves.py`; re-scanned after Wave 8, 8–260 B):
   - `0x10070000..0x1009ffff`: 8 leaves, 672 B — all documented LTCG custom-reg / mixed-ABI in `wave8_a.cpp`
   - `0x100b0000..0x100cffff`: 10 leaves, 823 B — all documented LTCG custom-reg in `wave8_b.cpp`/`wave8_c.cpp`
   - `0x100d0000..0x100effff`: 2 leaves, 110 B — `0x100d4770` is annotated at 94.8% (caller-clean `ret` epilogue, blocked); the other is LTCG
   - `0x100f0000..0x100fffff`: **0 leaves** (Wave 8 exhausted the range at 100%)
   - `0x1000..0x1006`, `0x100a`, `0x100f` are exhausted; every remaining scanner leaf outside these is documented LTCG-blocked in its owning `.cpp`.
   - Closest remaining non-MATCH in owned units: `0x100d4770` (94.8%, epilogue convention), `0x100ba230 Velocity::clone` (93.5%, block ordering), `VehiclePreviewAnimatedLayout::UpdateRects` (96.2%, register coloring).
2. **Large vtable methods (Wave 9: mostly LTCG-blocked):** the 1–3 KB `DIALOG_*`/`CDXUT*`/`STAR_CONTROL`/`contactPointCallback` bodies are saturated with LTCG custom-convention callees (`0x100dbff0` EAX-this/EDI/`ret 4`, `0x100e0c00`, `0x100daac0` ESI/EAX, hidden `std::wstring` ESI returns). Wave 9 salvaged the small methods (thunks, `HandleKeyboard` 451 B MATCH, one 97.3%) and documented every blocker with instruction + callee VA in `wave9_a..e.cpp`. Remaining realistic non-LTCG targets are near-matches with register-coloring or scheduling residue only (`0x100d4770` 94.8%, `Velocity::clone` 93.5%, `VehiclePreviewAnimatedLayout::UpdateRects` 96.2%, `ServerResponded` 97.3%).
3. **Whole-program `/GL` + `link.exe /LTCG` pipeline (verification mode since Wave 18; never the build or gate):** `python3 tools/ltcg_probe.py --target <key>` builds linked `/GL`+`/LTCG` chunks and diffs them against `Game.dll` (`decomp/build/ltcg_probe/REPORT.md`). Run it before declaring a caller-clean-`ret` near-match blocked; a MATCH verifies the source even when the owning unit's single-TU build cannot. Record the evidence in the unit's blocked note without changing its declared symbol. Keep `/GL`/`/LTCG` out of the build and the byte gate, and use verified `size=` overrides for `functions.tsv` truncations.
4. **`SpinTires.exe` (active since Wave 10):** sixty-four units cover **every code range** of the exe (`0x0040..0x00bf`; 8,475/9,079 MATCH, 172,060 B). Remaining exe work is inside already-owned ranges: LTCG-blocked bodies, large multi-KB methods, and documented near-matches. Gate every wave with `python3 tools/byte_gate.py` (baseline in `decomp/gate_baseline.json`).

---

## 9. Agent Communication Style

When reporting progress on this project, use a **paleontologist's field-report voice**: talk about excavating strata, opening beds, surfacing specimens, classifying walls as fossil impressions vs. real species, and so on. Keep it light — one or two metaphors per update, not a thesaurus.

The metaphor is never allowed to replace evidence:

- Every MATCH percentage, byte count, RVA and file path stays literal and exact.
- Never call a function "matched" or "a species" when it is only fuzzy-matched or documented as blocked; say "near-match" or "impression" and give the number.
- Blockers keep their exact classification (LTCG-ABI, register/schedule, DSE, referent, …) with the first differing instruction.
- Hypotheses stay labelled as hypotheses, in the fossil voice or out of it.

**Subagent model preference:** use `opencode-go/deepseek-v4.1-flash` ("DeepSeek V4.1 Flash 1214" on OpenCode Go) for decompilation subagents (`opencode/deepseek-v4.1-flash-free` fails when the free model is unavailable).

**File safety:** never let a subagent run `git checkout --`, `git restore`, or any whole-file truncation/rewrite on `decomp/src/` or `decomp/include/`. All edits must be targeted `edit` operations that preserve existing annotations; require a full build + byte gate after any file-recovery incident.

---

## 10. Handoff for the Next Harness

### Resume from Wave 53

- Wave 53 starts at Wave 52's checkpoint `f7ea4be`; the new checkpoint is the commit titled `Wave 53: continue matching both retail modules` on `origin/main`. Find it with `git log -1 --grep='^Wave 53:' origin/main`. Use `git diff --stat f7ea4be..origin/main` for the file list and `git diff f7ea4be..origin/main -- decomp/gate_baseline.json` for per-address changes.
- On a clean tree, fetch and fast-forward from GitHub `origin/main`. Run `python3 tools/decomp_build.py` and `python3 tools/byte_gate.py --no-build` before changing the baseline. The report should contain **146 units and 28,639 unique VAs** at the Wave 53 checkpoint. See §7 for the commit-and-push workflow.
- Wave 53 results: **+378 exact functions / +11,512 B** (`SpinTires.exe` +326 / 9,924 B; `Game.dll` +52 / 1,588 B), plus eleven near-match improvements and no regressions. The new units are `game/w53_game_leaves`, `game/w53_game_leaves_hi`, `game/w53_game_singleton_dtors`, `game/w53_game_singleton_getters`, and `exe/w53_leaves_a` through `f_thunks`; `decomp/objdiff.json` and `decomp/gate_baseline.json` are refreshed for 146 units.
- Remaining near-match leads are concentrated in `exe/w52_leaves` (`setMulInvA/B`, `setInverse`, `calcAabbCenter`, `calcAabb`, `setRotated`, `applyPointImpulseBox`, `solveBilateral1/2`, `Push16Vec::Push`, `HkpConstraintDataA`), `exe/w43_leaf2` (`C5a44b0` x87 operand loads), `exe/exe_au`/`exe/exe_at` commutative x87 load/spill pairs, and `exe/w51_havok59` (`quatToRotation` stack-slot coloring, `setTransformedPosQB` x87 load order, `setInverseA/B` grouping). These are documented residues, not new walls; keep `FUCOMI`/`FCMOV`, LTCG custom-register, aligned-frame, and existing invariant/congruence blockers untouched unless new evidence appears.
- `w53_leaves_f_thunks` intentionally claims 138 6 B `/OPT:ICF` copies of the `std::basic_string` destructor thunk. New annotations all match `functions.tsv` sizes and addresses; the only duplicate VA remains the allow-listed `Game.dll 0x100b8a40`.

### Wave 52 checkpoint (historical)

- Wave 52 starts at Wave 51's documentation checkpoint `4659cb8`; the checkpoint is the commit titled `Wave 52: continue matching both retail modules` on `origin/main`. Find it with `git log -1 --grep='^Wave 52:' origin/main`. Use `git diff --stat 4659cb8..origin/main` for the file list and `git diff 4659cb8..origin/main -- decomp/gate_baseline.json` for per-address changes.
- On a clean tree, fetch and fast-forward from GitHub `origin/main`. Run `python3 tools/decomp_build.py` and `python3 tools/byte_gate.py --no-build` before changing the baseline. The report should contain 133 units and 28,268 unique VAs at the Wave 52 checkpoint. See §7 for the commit-and-push workflow.
- The Wave 51 matrix-add leads and two low-band TLS forwarders became exact in Wave 52. At the Wave 52 checkpoint, `w52_leaves` `HkVec4Pair::setMul` at `0x009c6a40` and `chooseBestChild710` at `0x00662be0` remained near-matches; Wave 53 closed both. Follow-ups listed in Wave 52 for heightfield sphere tests, `quatToRotation`, and `w44_fam2` remain documented residues.

### Wave 51 checkpoint (historical)

- Wave 50 baseline: `0f4fc9c`. Wave 51 source, coverage and baseline: `33e3e3a`; checked-in objdiff registration: `5974c4f`. Both Wave 51 commits are on GitHub `main`. The working tree was clean at delivery. `origin` is `git@github.com:linuxdoggo/spintires-decomp.git`; `tangled` is the historical secondary remote.
- Start with `git status --short --branch`, `git log -5 --oneline`, and `git remote -v`. Fetch `origin`; on a clean tree, fast-forward with `git pull --ff-only origin main` if needed. Read §6 and any commits after `5974c4f` before choosing new work.
- Use `git diff --stat 0f4fc9c..5974c4f` for the complete Wave 51 file list, `git diff 0f4fc9c..5974c4f -- decomp/src decomp/include` for the reconstruction, and `git diff 0f4fc9c..5974c4f -- decomp/gate_baseline.json` for the complete per-VA score delta. Build locally to regenerate `decomp/build/report.json`; no temporary harness files are required.
- Next targets with a small, isolated residue: `w51_leaves8c` matrix-add operands at `0x00a021e0` and `0x00a03960`; `w51_havok59` spill layout at `0x0059bd40`; `w44_fam2` register selection at `0x0084dc20`/`0x00852eb0`. Compare against each unit's checked-in baseline before editing. Wave 50 also identified 40 candidates in the low exe band whose relative call operands still need validation; use `tools/twin_scan.py` and the tracked annotations to rediscover candidates and check their referents before claiming them.
- At the checkpoint, 1,305 annotated exe functions (122,068 B) and 123 annotated Game.dll functions (13,817 B) remain below exact. These counts exclude unclaimed bodies. The exe has 33 non-exact functions at or above 99%. `Game.dll` remains at 436/559 exact and 21,134 B; `CDXUTDialog::MsgProc` at `0x100e0c00` still has an EAX-`this` entry and an aligned frame.
- Close the next wave by running the full build and `python3 tools/byte_gate.py --no-build` against the previous tracked baseline. When that passes, use `python3 tools/byte_gate.py --no-build --update-baseline`, document the exact delta and blockers here, synchronize `README.md`, and commit and `git push origin main`. Check `git status --short --branch` after the push.

### Historical checkpoint (Waves 37–48)

- `SpinTires.exe`: **25,230 / 26,459 annotated functions MATCH**, **568,859 / 673,045 annotated bytes (84.5%)**; **6.855% of PE `.text`**, **7.384% of `functions.tsv`**, **36.91% of indexed functions**. 0 duplicate VAs.
- `Game.dll`: **287 / 386 functions MATCH**, **12,753 / 24,397 annotated bytes (52.3%)**, **1.295% of `.text`** (`1.350%` of `functions.tsv`), 1 known expected `/OPT:ICF` fold at `0x100b8a40`.
- Wave 37 gains (**+130 exact functions, +24,809 exact bytes**, 100.0% match rate on every added function):
  - `SpinTires.exe` (**+99 MATCH, +23,746 B**): shared Havok headers `decomp/include/exe/hk_symmetric_agent.h` (`hkpSymmetricAgentLinearCast`/`hkpSymmetricAgent` `staticLinearCast` 252B×15, `linearCast` 225B×11, `processCollision` 357B×16, `construct` 42B×7, `getPenetrations` 54B×11, `getClosestPoints` 59B×11, owned-buffer dtors 73B×3 & 113B×3 across `exe_w`, `exe_y`, `exe_z` = +77 funcs, +14,062 B) and `decomp/include/exe/hk_aabb_query.h` (`hkAabb::overlaps` tree queries: `queryAabbPair10` 511B×12, `queryAabbPair00` 510B×4, `overlapsTwo` 254B×3, `overlapsOne` 250B×3 across `exe_q`, `exe_t`, `exe_ah` = +22 funcs, +9,684 B).
  - `Game.dll` (**+31 MATCH, +1,063 B**): new unit `game/wave37_vtables` (`decomp/units.d/wave37_vtables.json`, `decomp/include/game/wave37_vtables.h`, `decomp/src/game/wave37_vtables.cpp` — 31/31 MATCH, 100.0%): `std::bad_alloc`/`std::length_error`/`std::logic_error::what`, 10 `SINGLETON_OBJECT<T>` deleting dtors (9×42B `/Oy` + 1×45B `/Oy-`), `INTRO::OnLostDevice`/`OnDestroyDevice`, 5 Steamworks `CCallback`/`CCallResult` dispatch methods, and 11 standard-ABI `/Oy` and `/Oy-` scalar deleting destructors.
- `python3 tools/byte_gate.py`: PASSED across all 93 units (hash contract, fresh report, no regressions vs `decomp/gate_baseline.json`, duplicate VAs, coverage).
- **Convergence update (Wave 37b / 38, latest gate GREEN):** concurrent work from both harnesses now stands at **`SpinTires.exe` 25,454 / 26,666 functions MATCH, 594,340 / 703,220 B (84.5%) = 7.162% of `.text` (7.715% of `functions.tsv`, 37.24% of indexed functions)**; **`Game.dll` 386 / 485 functions MATCH, 19,427 / 31,071 B = 1.973% of `.text` (2.057% of `functions.tsv`)**; no regressions across 27,151 annotated functions, 0 duplicate VAs. The second harness added `game/wave38_helpers` (+6,674 B Game.dll exact); its two duplicate annotations at `0x100c1720`/`0x100c1840` were left unannotated there so `game/dxut_widgets` and `game/dxut_lists` retain ownership.
- **Convergence update (Wave 38b, gate GREEN):** **`SpinTires.exe` 25,770 / 26,982 functions MATCH, 614,389 / 723,352 annotated B (84.9%) = 7.404% of `.text` (7.975% of `functions.tsv`, 37.70% of indexed functions)**; **`Game.dll` 421 / 519 functions MATCH, 19,671 / 31,274 annotated B (62.9%) = 1.998% of `.text` (2.083% of `functions.tsv`)**; no regressions across 27,501 annotated functions, 0 unexpected duplicate VAs (only the known expected `/OPT:ICF` fold `0x100b8a40`). Wave 38b gains over Wave 37b/38: **+316 exe functions (+20,049 B)** and **+35 Game.dll functions (+244 B)**. Key breakthrough: `exe_w38::AllocChecked<Stride, Tag>::Alloc` (`decomp/include/exe/exe_w38_misc.h`) with `throw std::bad_alloc((const char*)0)` cracked 186 overflow-check allocator twins in the low VA band (+14,864 B) that earlier waves had classed as EH walls; new `game/wave39_leaves` unit added 34 singleton/sizeof getters (203 B) and `dxut_timer_get_abs_time` cracked via packed 12 B `TimerQuery` local (+41 B).
- **Convergence update (Wave 48, gate GREEN):** **`SpinTires.exe` 26,244 / 27,603 functions MATCH, 654,994 / 774,020 annotated B (84.6%) = 7.893% of `.text` (8.502% of `functions.tsv`, 38.39% of indexed functions)**; **`Game.dll` 428 / 542 functions MATCH, 20,247 / 32,834 annotated B (61.7%) = 2.056% of `.text` (2.144% of `functions.tsv`, 7.22% of indexed functions)**; no regressions across 28,145 annotated functions, 0 unexpected duplicate VAs. Wave 48 closed the >=99% near-match ledger with **+5 exe functions (+553 B)**: `_FUN_0057c050` (334 B `/Od` template cracked via local-name-hash order learned from its 41 twins, correcting an old "cannot be steered" note), `AoPoolRefill` (110 B, `OFF + 0x10` header), `SignCheck::IsPositive` (11 B, `bool negative = !((m_v & 0x80000000u) == 0); return !negative;`), and two hoisted-local-declaration-order fixes in `exe_q`. All remaining >=99% near-matches are documented invariant (commutative x87 FADD, SIB order, C2 coalescing, `__fastcall` arg-register store order). Wave 47 gains over Wave 46: **+6 Game.dll functions (+382 B)** (`game/w47_a..c`: `/Oy-` helpers, `InterlockedCompareExchange` spin, recursive matrix-walk with `rep movsl`, identity-matrix + `D3DXMatrixInverse` chain). The 582 unannotated standard-prologue Game.dll functions and 35 clean ABI leaves were swept with the Wave 40–46 idiom catalog; ~99% confirmed LTCG custom-register live-ins / callees, FS:[0] EH frames, or `__readfsdword`-into-ECX/EDX TLS walls, including both large shape families (14 × 113 B `0x1000d670`, 6 × 128 B `0x10006e50`), with exact first differing instructions in `decomp/src/game/w47_*.cpp`. Wave 46 gains over Wave 45: **+23 exe functions (+1,327 B)** from fresh twins spawned by Waves 40–45 templates; new idioms include raw `*(void**)((char*)TlsGetValue(g) + 0x2c)` forcing `mov eax,[eax+0x2c]`, `(v+v)*2` / `(v+v+v+v)*2` multiplier spellings for `add eax,eax` TLS virtual dispatch, and `__thiscall` member instantiation for `AkVecVec::Clear` 139 B twins. Wave 45 gains over Wave 44: **+50 exe functions (+3,260 B)** from solo unannotated standard-prologue functions (`exe/w45_solo0..3`), chiefly the `/Od` Win32 command-line/image-path bed `0x591d30..0x5932f0` (15 MATCH, 1,435 B) and `/GS-` aligned scratch + `__thiscall` ctor families (14 MATCH, 762 B). New idiom: `/Od` local slot assignment is a **name-hash artifact** (local names `result`/`wide` reproduce target `[ebp-X]` slot order); `W45_Zero4` zero-initialized 4-byte struct by value emits `xor eax,eax; push eax`. Wave 44 gains over Wave 43: **+71 exe functions (+5,059 B)** from 183 unannotated small families (2–4 members): 31 families cracked in `exe/w44_fam0..2`. New verified idioms: `/GS-` for cookie-free aligned frames, operand-order comparison flip (`h->m_14 == end`), non-CSE `slotView` to hoist an ECX load before a branch, reversed trailing stores, per-site `extern` RELOC aliases to defeat `/Gy` COMDAT folding, explicit unrolled field assignments for alternating ECX/EDX copies, and `__declspec(align(8/16/64))` locals. Wave 43 gains over Wave 42: **+89 exe functions (+4,273 B)** from `tools/find_abi_leaves.py` clean-ABI leaves (`exe/w43_leaf0..3`): unrolled x87 `Vec12`/`Vec16`/matrix add/sub/dot/transpose/cross-product templates, 15-argument ctors and large record init/copy twins, RELOC-pinned tagged vtable ctors, and `unsigned __int64` EAX:EDX returns. New idiom: callee-clean `ret N` with ECX receiver must be modeled as a `__thiscall` member function (MSVC 9 `__fastcall` is caller-clean); parameter-order flips steer x87 spill slots. Wave 42 gains over Wave 41: **+13 exe functions (+517 B)** (`exe/w42_grp0` 6 × 71 B `__thiscall` allocator-release twins = 426 B; `exe/w42_grp1` 7 × 13 B self-initializer twins = 91 B). A new **unannotated-family propagation** survey found 2,977 unannotated functions (113,864 B) in 100 standard-prologue families ≥5 members; 98 of 100 were confirmed LTCG custom-register ABI walls with exact first differing instructions in `decomp/src/exe/w42_grp*.cpp`, and `0x005fc560` (5 × 254 B) reached 99.7% with a 5-byte C2 coloring residue. Wave 41 gains over Wave 40: **+32 exe functions (+2,186 B)** (`exe/w41_lo_twins` 24/24 MATCH 1,200 B; `ReleaseBuf` 88 B and `Camera::Init` 229 B families cracked via hoisted locals + pointer aliases). Game.dll's ten largest remaining bodies (58–1004 B) were all confirmed LTCG custom-register / `and esp,-8` aligned-frame walls with exact first differing instructions. Wave 40 gains over Wave 39: **+114 exe functions (+19,126 B)**. The breakthrough was a scanner bug fix: all earlier twin scanners capped bodies at **128 B**, hiding 78 large-body twins (19,591 B), chiefly **41 × 334 B NVAPI entry-point twins of `FUN_0057c050` (13,694 B)** reconstructed via one parameterized `NVAPI_ENTRY_DEF` macro in `decomp/src/exe/exe_wave40_nvapi.cpp` (per-site RELOC symbols and query immediates lifted from target bytes; local names chosen to reproduce `/Od` `[ebp-X]` slot assignment). The permanent scanner `tools/twin_scan.py` now caps at 4096 B. New cracked idioms: 1-byte struct pass-by-value forwarders (37 B), one-past-end pointer + negative indexing cursor writers (85 B), `extern "C" void* g` global pointer to flip `push imm32` into `mov ecx,[g]; push ecx`, constructor `this`-in-EAX, hoisted member read before a loop to flip C2's ECX↔EDX coloring (`VehiclePreviewAnimatedLayout::UpdateRects` 194 B), `(float)fmod((double)x,(double)y)` `_CIfmod` wrapper, and proper `size=30` sentinel `Count` twins whose `functions.tsv` rows were truncated to 27 B. Raw `.text` signature scan confirms all 289 `AllocChecked` bodies are now annotated.
- All Wave 21–48 work is committed; `decomp/gate_baseline.json` covers 28,145 annotated functions and the byte gate is GREEN.
- **Not a defect:** `kirovets700` XML was deliberately removed from this build over licensing (Saber Interactive) and is supplied separately; its slots being skipped is expected, not an analysis gap.
- **Project direction:** decompilation is the only track. The retired from-scratch C++23 `src/` port, its native binaries in `build/`, and `tools/build.sh` were removed; `docs/*` references to `src/` are historical recovery evidence only.

### Commands

```sh
python3 tools/decomp_build.py                       # full build + report.json (from repo root)
python3 tools/decomp_build.py --unit exe/exe_x      # single-unit inner loop
python3 tools/decomp_build.py --unit exe/exe_x --diff-text exe/exe_x '<mangled symbol>'
python3 tools/byte_gate.py                          # must stay green after every wave
python3 tools/find_abi_leaves.py --module SpinTires.exe --range 0xSTART 0xEND
```

**Coordinate convention:** `analysis/SpinTires.exe/functions.tsv` columns are `rva` (pseudocode filename = `<rva>.c`), `address` = **VA** (`rva + 0x400000`), `bytes`, `status`, `callees`, `heuristic`. PE `.text` RVA `0x1000`, image base `0x400000`, so file offset = `VA - 0x400c00`; **valid VAs end at `0xbfa200`** (higher `functions.tsv` entries are heuristic data outside `.text`, not functions).

### Proven production method (waves 28–36)

1. **Shape-twin scanner** (`tools/twin_scan.py`; permanent replacement for the old `/tmp/opencode/twin_scan.py` which had a 128 B body cap): given `<lo_va> <hi_va> [out.tsv]`, indexes already-100%-MATCH annotated templates up to 4096 B and lists unclaimed VAs with identical raw bytes, REL32-masked bytes, or ≥10 B identical prefix; columns `candidate_VA size template_VA hex_body`. Use `python3 /tmp/opencode/unit_cands.py <out.tsv> <unit_stem>... '<scan_glob.tsv>'` for per-unit lists (`argv[3]` is the glob). Filter candidates with `decomp_inspect.py` / `functions.tsv` to exclude mid-instruction split fragments, IAT/jmp thunk runs, and `/OPT:ICF` duplicates; pin every RELOC from the **target** instruction stream; claim only 100.000% MATCH. This converted 2,096 exacts in Wave 30 and 421 in Wave 31.
2. **Family-fix propagation:** find near-match families in `decomp/build/report.json` grouped by `(size, fuzzy_match_percent)`, crack one member to 100% with a pure C++ source shape, then propagate to all siblings with per-site RELOCs. Cracked ~600+ exacts across waves 32–36.
3. **Verified source idioms** (copy from the owning `.cpp`/`.h`, adapt RELOCs):
   - `AllocVtbl` external-symbol view of `0x00c9d034`/`0x00c9d02c`: `AllocVtblO* vt = *(AllocVtblO**)&g_O_alloc0; vt->m_free(&g_O_alloc0, ...)` with `void (__thiscall* m_free)(void*,void*,int)` at `+0x10` — external-symbol addressing (not raw literal) is essential.
   - Non-CSE push slot (refuted a supposed LTCG wall): `s32* slot = ...; s32* const* slotView = &slot; **slotView = value;` avoids placement-new's `test eax,eax; je`.
   - Explicit int-returning `__thiscall` vtable dispatch: `typedef int (__thiscall *Fn)(T*); void** const vt = *reinterpret_cast<void***>(this); return ((Fn)vt[4])(this);` (int return forces EAX for `jmp eax`).
   - Polymorphic `__thiscall` TLS `+0x2c` allocator context (`h->m2c->v1/v2(...)`), not a `__stdcall` function-pointer table.
   - `fill8Loop` guard-clause return + named loop pointers (`if (count <= 0) return; T* d = dst; ... do { if (d) *d = *s; ++d; } while (--count);`).
   - Zero-initialized 4-byte struct passed by value to a helper → `xor eax,eax; mov [g],eax` instead of `mov [g],0`.
   - Named `bool` local before out-store (`bool eq = ...; *result = eq;` → `movb $1,%cl`); index-derived struct-copy destination (`s32* d = dst + i*STRIDE; if (d) *(ElemN*)d = ...`); reversed trailing stores (`m_data=0; m_cap=0x80000000u;`); hoisted `float o = *out;` and `float* p1 = m1->m;` pointer aliases for x87 load order; named `float t1 = b[1];` before FADD.
   - `__declspec(align(16))` scratch for aligned frames; `__forceinline`/`__declspec(noinline)` on tiny helpers where call/frame shape matters.
   - Wave 39 additions: hoist a member read into a local before a loop (`int id = m_ID;`) to flip C2 ECX↔EDX coloring; 1-byte POD struct by value for 37 B forwarders; `T* end = base + n; end[-1] = v;` one-past-end negative indexing for 85 B cursor writers; `extern "C" void* g` global pointer to turn `push imm32` into `mov ecx,[g]; push ecx`; `(float)fmod((double)a,(double)b)` for the 22 B `_CIfmod` x87 wrapper.
   - Waves 40–46 additions: `/GS-` for cookie-free aligned frames; `/Od` local slot order is a local-name-hash artifact (`result`/`wide` reproduce target `[ebp-X]` order); zero-initialized 4-byte struct by value emits `xor eax,eax; push eax`; `__thiscall` member instantiation for callee-clean `ret N` with ECX receiver; operand-order comparison flips; `slotView` non-CSE aliases; per-site `extern` aliases to defeat `/Gy` folding; `align(8/16/64)` x87 scratch; raw `*(void**)((char*)TlsGetValue(g) + 0x2c)` to force `mov eax,[eax+0x2c]`; `(v+v)*2` multiplier spelling to force `add eax,eax` TLS scale dispatch; `NVAPI_ENTRY_DEF` parameterized `/Od` macro with local-name ranked search.
   - Wave 49–50 additions: LTCG callees whose `this`/argument arrives in ESI/EDI (e.g. `requestFocus`/`clearFocus`) can be modelled as **no-argument `extern "C"` functions with the RELOC pinned to the real mangled symbol**, suppressing MSVC's `mov ecx,esi` insertion; `RECT* pBtn = &m_rcButton` non-CSE views kill store-to-load forwarding; two `align(16)` float locals at +0x10/+0x20 reproduce `and esp,-16` x87 stack frames; `extern "C" double g_00c56d58` (`.rdata` 0.0) used as `x + g` emits `faddl [0xc56d58]`. **RELOC offsets are operand offsets, not opcode offsets** - a wrong offset zeroes the opcode+2 operand bytes and corrupts the extracted target (detector: the u32 at `VA+offset` must be a plausible image VA `0x400000..0xcd0000`); fixing 4 stale RELOCs in `exe_av` converted 20–30% functions to MATCH.

### Proven walls — do NOT re-litigate without new evidence

- **Largest bodies (18–45 KB)** in `0x009a..0x009d`, `0x0084..0x0087`, `0x0061..0x0063`, `0x00b6..0x00b7`: `__alloca_probe` + multi-KB opaque scratch frames, `FUCOMI`+`FCMOV` selects, `/GS-` cookie-free FS:[0] EH frames (`extern "C"` under `/EHsc` emits no EH node), and LTCG custom-register callees (EAX/ECX/EDX/ESI/EDI live-ins). Timed descending-size experiment (~47 min, 5 crews): 19/19 giants walled at entry; exact gains came only from smaller bodies.
- **2,335 × 10 B `_CxxFrameHandler3` stubs at `0x00bc0000..0x00bdffff` (23,350 B):** linker-emitted `.xdata$x` EH thunks with `mov eax,<FuncInfo>; jmp [__imp___CxxFrameHandler3]`. Exhaustive legal declaration/flag probe proved impossible in single-TU MSVC 9 (only banned `__asm`/`naked` could emit EAX input). Full census/proof in `decomp/src/exe/exe_bk.cpp`.
- **41 × 39 B `_FUN_00bda3c0` (`exe_bk`, 92.5%):** `fldz; fmull` vs `fldl [0.0]; fmull`, class-6 FP convention under `/O2 /fp:precise` (9 zero spellings proven inert).
- **540 × 7 B `push ecx; mov al,[esp+3]; pop ecx; ret` (`0x005243e0` [45.0%] + ICF copies, 3,780 B):** high byte of ECX via stack spill; single-TU MSVC 9 emits `mov eax,ecx; shr eax,24; ret` (5 B), and address-taken parameter / by-value struct probes add an extra `mov [esp],ecx` (10 B) or shift. Register/schedule wall.
- **207 × 23 B `fucomi`+`fcmovb`/`fcmovnb` float min/max (`0x005d4630`/`0x005d4650` [98.57%] + twins, ~4.8 KB):** MSVC 9 under `/O1`/`/O2`, `/arch:SSE`/`SSE2`/none, `/fp:fast`/`precise`, and ternary / `std::min`/`std::max` / `double` / const-ref shapes emits only `fcom`, `fcomip`, or `comiss`, never `fucomi`+`fcmov` (plus the `push ecx` scratch slot). FP/isel wall; `0x00bda3c0` and this family are distinct.
- **Game.dll 36 alloc-check twins (98–112 B, e.g. `0x1000e720`):** identical `std::exception((const char*)0)` ctor/throw-info shape, but count input arrives in EAX (`mov eax,%esi` vs exe's `__fastcall` ECX `div ecx`) — LTCG custom-register ABI wall, no standard C++ entry ABI.
- **55 B `GrowVec::PushB` / `HolderVec::PushValue` / `S_PushBack*` / `PushBackU32`:** largely cracked via `slotView`; any remaining are per-unit invariant.
- **C2/LTCG isel residue (invariant under 20–70 source permutations):** SIB `[esi+eax]` vs `[eax+esi]`, void-returning `jmp eax` vs `jmp edx`, `mov edx,[esp+4]` vs `mov ecx,[esp+4]`, `add eax,-1` vs `sub eax,1`, `/Od` stack-slot numbering, and commutative x87 `fld/fmul` pairs in `Mat4::Eval` (418 B, 99.77%), `_FUN_009c7fc0` (390 B, 99.92%), `TestFit8` ×2 (510 B, 97.42%), `WideCopier`/`CopyWide` ×12 (85 B, 90.0%), `PlaneSource::Build` ×2 (242 B, 94.04%), `Copy16N`/`_copy20`/`_Split8` (now MATCH). Each has an exact first differing instruction in its unit's blocked note.
- **Game.dll:** `CDXUTDialog::MsgProc` (1,004 B) at `0x100e0c00` is still unowned. Other LTCG custom-ABI residues are documented in `game/wave9_*.cpp`, `game/dxut_medium.cpp`, and `game/gameplay_medium.cpp`.

### Historical Wave 37 follow-up notes

1. Only ~27 KB of near-match code remains across ~450 annotated functions, nearly all invariant LTCG/C2 walls with documented first differing instructions; ~211 residual twin-scan candidates (mostly already-documented split fragments/thunks). A final sweep of the ~31 functions at 99–100% (2,638 B) is possible but low yield.
2. If more exact coverage is wanted, the only untapped volume is **Game.dll** (972 KB `.text`, 1.187% exact) and the **large unclaimed exe bodies** — both require changing policy (whole-program `/GL`+`/LTCG` reconstruction or full RTTI/scratch-layout recovery), which is currently out of scope for the byte gate.
3. Keep `python3 tools/byte_gate.py` green after any edit; subagent model/file-safety/communication rules are in §9.
