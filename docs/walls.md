# Wall taxonomy

When a function refuses to match, classify the gap **in this order** and fix the earliest
class that still differs. Later classes are only worth work once the earlier ones are clean.
Adapted from the `wall-identifier` methodology, specialised for this project's MSVC 9.0
toolchain and its two binaries (`Game.dll`, `SpinTires.exe`).

## 1. Referent wall

The instructions agree but name the wrong thing.

- Wrong global / string / float constant / vtable symbol: fix the declaration or add the
  explicit `// RELOC: <off> DIR32 <symbol>` override (required in `SpinTires.exe`, which
  has no `.reloc` section).
- Wrong struct field: retype the member (signedness, width, enum) until the
  `movzx`/`movsx`/`flds` forms agree. Add a `DECOMP_OFFSET_ASSERT` for every verified field.
- Wrong callee: correct the prototype / mangled name.
- Detection: the same instruction stream but `--diff-text` flags only operand symbols or
  immediate constants; relocation targets differ.

## 2. Inline / call-set wall

The compiler expanded something we wrote as a call, or kept a call we assumed inline.

- Recover the helper with `helper-recovery`: define the `__forceinline` template/helper and
  apply it at every site (precedent: `RbDec`, `RbLeftRotate`, `fill_*`).
- Or the reverse: the target kept a real call (`call <callee>`) where our source inlined.
  Move the body out of line or mark it `__declspec(noinline)`.
- Detection: one side has `call <VA>` where the other has an expanded block; callee VA
  annotated by `tools/decomp_inspect.py`.

## 3. Control-flow wall

Same instructions, different graph shape.

- Branch polarity and order (`if (!x) return;` vs `if (x) { ... } else ...`), early-return
  vs else nesting, loop form (`for`/`while`/`do-while`), duplicated tail blocks, switch
  lowering (jump table vs if-chain), `goto` shapes for merged tails.
- Detection: `--diff-text` shows reordered blocks or a different jump target, often with
  identical instruction multisets.

## 4. Register / schedule wall

Same instructions, same CFG, different register assignment or scheduling. This is the last
resort and the only class where experimentation should be exhaustive but bounded.

- Try: expression association and splitting into named temporaries, declaration order,
  short-circuit spelling, one-local-per-meaning, pointer vs index loops, struct assignment
  vs field copies, `#pragma optimize("g"/"s"/"t"/"y", ...)` sections.
- Precedents: `memcpy` bit-copies for SSE float registers (`havok_math_helpers`),
  non-CSE pointer views (`wave7_c`), `intrin.h` barrier only in the documented
  `dec`-trap position (`PROJECT.md` §5.6).

## 5. LTCG-ABI wall (document and stop)

`Game.dll` and `SpinTires.exe` were built with `/GL` + `/LTCG`, which rewrote internal
calling conventions. In single-TU `cl.exe /c` mode these cannot be expressed with standard
C++ ABIs. Detect:

- a register (`eax`/`esi`/`edi`/`ebx`) read before any write in the callee, i.e. an input
  that no standard convention places there;
- callee-clean `ret N` in source but caller-clean `ret` in the target (or vice versa)
  while stack arguments exist;
- `push esi; call <inner>` vs `mov ecx, esi; call <inner>` for deleting destructors;
- sret pointer arriving in `eax` instead of a stack slot.

Action: document VA, size, current %, the exact differing instruction(s) and the callee VA
in the unit's `.cpp`, restore the best-known source, and move on. A selective `/GL` +
`/LTCG` probe (`tools/ltcg_probe.py`) can confirm a hypothesis; it is not the default build.

## 6. FP / frame / EH convention wall

- **x87 vs SSE2:** `Game.dll` `0x100d0000..0x100e7000` and early exe ranges are x87:
  `"no_sse2": true` (or omit `/arch:SSE2`), and often `/fp:precise` instead of `/fp:fast`
  (`/fp:fast` folds `x / c` into reciprocal multiplies and drops `fstps/flds` roundtrips).
- **Frame pointer:** `/Oy` vs `/Oy-` split per range (`PROJECT.md` §5.2); use
  `#pragma optimize("y", off/on)` sections, and put the pragma *before* the include when a
  compiler-generated deleting dtor needs the frame (`PROJECT.md` §5.7).
- **`/GS`:** security cookie present in target but not base (or reverse): toggle `/GS-`.
- **EH:** `/EHa` vs `/EHsc` changes state stores and scheduling; try `base_flags` alternate.
- Detection: prologue/epilogue shape, `___security_cookie`, `xorps` vs `fldz`, `fdivrp`
  vs `fdiv` memory form, `and esp,-8/-16` aligned frames (LTCG backend artifact).

## Decision procedure

1. Run `match <unit>`, then `diff <unit> <sym>` for the failing function.
2. Write down the **first** differing instruction and classify it with the list above.
3. Apply one lever for that class only; re-run; keep the change only if the score moves
   toward the target (a dip elsewhere in the unit is not a regression).
4. If the class is 5, stop and document. Never force a match with fake code, asm bodies,
   `volatile` carriers or byte arrays.

## Score discipline

Keep three numbers per function where history is available (now that the workspace is a
git repo): **current** (latest build), **best** (best for the current source), **historical**
(best ever). `historical > best` means an earlier source matched better: recover it from
history before inventing anything new. `tools/byte_gate.py` enforces that no function drops
below its recorded baseline.
