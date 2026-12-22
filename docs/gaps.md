# Unassigned `.text` gaps and unresolved seed targets

Scope: `analysis/SpinTires.exe/gaps.tsv` (3,819 gaps, 80,301 bytes), the
53 large gaps over 200 bytes, and the 29 unresolved targets in
`analysis/SpinTires.exe/seed.log`. RVAs are relative to image base `0x400000`;
all addresses below are RVAs. Byte/instruction checks used `objdump -D -M intel`
on `Spintires/SpinTires.exe` and direct PE `.text` byte inspection.

Result in brief:

- 53 large gaps (>200 bytes) total 18,265 bytes:
  - 18 pure switch tables + case-index byte maps (5,870 B)
  - 13 mixed gaps: switch tables/maps plus real unindexed code (5,790 B)
  - 6 complete unindexed functions (1,861 B)
  - 3 clusters of tiny functions (819 B)
  - 5 orphan/unreachable code blocks inside existing functions (1,530 B)
  - 2 existing-function case-body gaps from missed switches (558 B)
  - 5 import-thunk gaps / thunk+CRT gap (1,517 B)
  - 1 CRT startup code gap (320 B)
- The 29 unresolved seed targets are all RTTI vtable method addresses:
  - 16 are real secondary entry points already swallowed as the second body
    range of an adjustor thunk or conditional dispatcher; split them into their
    own functions.
  - 13 are false positives from RTTI vtable over-read: 11 are dwords below the
    image base (`< 0x400000`) misread as RVAs by the `rtti.py` fallback, and 2
    are valid-looking VAs that land inside existing function bodies rather than
    at function entries.
- Remaining 3,766 small gaps (<=200 bytes, 62,036 bytes) are mostly small
  switch tables/maps, import-thunk fragments, padding, and small code fragments;
  one notable non-code small gap is the float/opaque data block at `007ea1a1`
  (95 bytes: `3.0f, 3.0f, -3.5f`, then high-entropy data).

## Large gaps (>200 bytes)

| RVA | Bytes | Classification | Evidence / sub-RVAs | Recommended next step |
|---|---:|---|---|---|
| `00026930` | 257 | Cluster of tiny functions | entries `26930`, `26950`, `26980`, `269b0`, `269e0`, `26a00` (init/allocation stubs), `26a20-26a31` (clamp helper) | Seed each entry as a function; likely static-init/allocator wrappers. |
| `00066f90` | 331 | Cluster of tiny functions | entries `66f90`, `66fb0`, `66fd0`, `66ff0` (ret 8), `67010`, `67030`, `67050`, `67070`, `67090`, `670b0` (ret 4), `670d0-670db` | Seed entries; likely new/static-init wrappers. |
| `0013bc70` | 231 | Cluster of tiny functions | entries `13bc70`, `13bc90`, `13bcb0`, `13bcd0`, `13bcf0`, `13bd10`, `13bd30` (init/alloc stubs), wrapper `13bd50-13bd57` (`push eax; call 53c660; ret`) | Seed all entries (8 functions); inspect initializer/pointer table. |
| `0016bc59` | 219 | Mixed: table/map + tiny fn | pad 3; table `16bc5c` (21 entries, branch `16b958`) for `FUN_0016b920`; map `16bcb0-16bd2d` (125 B); `cc` pad `16bd2d`; getter `16bd30-16bd34` (`mov eax,[eax+0x10]; ret`) | Model table/map as data; create function at `16bd30`. |
| `0017b6a6` | 240 | Import thunk run | 40 `jmp [IAT]` thunks (`17b6a6-17b796`), IAT slots `beb008-beb924` | Expected import stubs; optionally name from imports. |
| `00193dc6` | 468 | Import thunk run | 78 consecutive `jmp [IAT]` thunks (`193dc6-193f9a`), IAT `beb1ec-beb348` | Expected import stubs; no decompilation needed. |
| `0019451c` | 320 | CRT/startup code | unindexed CRT functions `19451c-19457b` (PE header/MZ/optional-header check) and `19457b-19465c` (PE/global init calls; `ret` at `19465b`); next `19465c` is PE entry stub | Create functions at `19451c` and `19457b`; low priority. |
| `00194c50` | 274 | Import thunks + CRT function | thunks `194c50-194c5c` (IAT `beb480`,`beb484`); pad `8bff`; CRT/GS failure handler `194c5e-194d62` (sets `0xc0000409`, calls `194d62`) | Label thunks; create function at `194c5e`. |
| `001addae` | 308 | Mixed: table/map + unindexed fn | pad `8bff`; table `1addb0` (5 entries, branch `1add7c`) for `FUN_001add40`; map `1addc4-1addf0` (44 B); unindexed function `1addf0-1adee2` | Define table/map data; create function at `1addf0`. |
| `001c55e0` | 250 | Unindexed function | complete function `1c55e0-1c56da` (`ret 4` at `1c56d7`); no direct xrefs found | Create function at `1c55e0`. |
| `001d05f0` | 269 | Mixed: tables + unindexed fn | tables `1d05f0` (4 entries, branch `1d0405`) and `1d0600` (4, branch `1d049c`) for `FUN_001d0340`; unindexed function `1d0610-1d06fd` | Define table data; create function at `1d0610`. |
| `0023080c` | 745 | Mixed: tables/maps + unindexed fn | tables for `FUN_0022ad90`: `23080c` (11, branch `22b14c`) + map `230838` (25 B), `230854` (8, branch `22d67f`), `230874` (7, branch `23046f`); pad `8d4900` at `230851`; unindexed function `230890-230af5` | Add all three switches; label maps data; create `FUN_00230890`. |
| `00231680` | 222 | Unindexed function | complete function `231680-23175e` (`ret 4` at `23175b`); no direct xref found | Create function at `231680`. |
| `00231cc3` | 248 | Existing function case bodies | `231cc3-231dbb` switch case bodies of `FUN_002319b0`; branch `231cbc` uses table `231dec` (7 entries; table follows range end `231dec`) | Add switch `231cbc`/table `231dec` and recompute `FUN_002319b0` body to absorb gap. |
| `002d9340` | 273 | Unindexed function | complete function `2d9340-2d9451` (early `ret` at `2d93dd`, later blocks jump back to loop); no xrefs found | Create function at `2d9340`. |
| `003a84ad` | 543 | Mixed: table + unindexed fn + table | pad 3; table `3a84b0` (16, branch `3a8417`) for `FUN_003a8400`; unindexed function `3a84f0-3a8689` with table `3a868c` (16, branch `3a8581`); pad `8d4900` at `3a8689` | Create function at `3a84f0`; seed both switches; model tables as data. |
| `003d1ed7` | 560 | Mixed: table + unindexed fn | pad `90`; table `3d1ed8` (6, branch `3d1d8f`) for `FUN_003d1c20`; unindexed function `3d1ef0-3d2107` | Define table data; create function at `3d1ef0`. |
| `0041ce4b` | 543 | Mixed: table + 2 unindexed fns | pad `90`; table `41ce4c` (5, branch `41cdba`) for `FUN_0041cd30`; unindexed functions `41ce60-41cf3a` (with own table `41cf3c`, 5 entries, branch `41ced9`) and `41cf50-41d06a`; pad `8bff` at `41cf3a` | Create functions `41ce60`, `41cf50`; seed switch `41ced9`/table `41cf3c`; label `41ce4c` data. |
| `00439247` | 481 | Mixed: tables + unindexed fn | pad `90`; tables `439248` (5, branch `439024`) and `43925c` (5, branch `439123`) for `FUN_00438f60`; unindexed function `439270-439412` with table `439414` (5, branch `4392fc`); pad `8bff` at `439412` | Create function at `439270`; seed three switches; model tables data. |
| `0043a3e5` | 911 | Mixed: tables + unindexed fns | pad 3; tables `43a3e8` (5, branch `43a1c4`) and `43a3fc` (5, branch `43a2c3`) for `FUN_0043a100`; unindexed functions `43a410-43a5ba` (table `43a5bc`, 5 entries, branch `43a49c`) and `43a5d0-43a75e` (table `43a760`, 5 entries, branch `43a64c`); pads `8bff` at `43a5ba`, `43a75e` | Create functions `43a410`, `43a5d0`; seed four switches; model tables data. |
| `004afcd0` | 319 | Unindexed function | complete function `4afcd0-4afe0f` (`ret 4` at `4afe0c`); no direct xref found | Create function at `4afcd0`. |
| `004ba780` | 258 | Import thunk run | 43 thunks (`4ba780-4ba882`), IAT `beb078-beb1dc` | Expected import stubs; optionally name. |
| `004ba965` | 277 | Import thunk run | pad `90` at `4ba965`; 46 thunks (`4ba966-4baa7a`), IAT `beb664-beb770` | Expected import stubs; optionally name. |
| `00507e24` | 229 | Mixed: table + unindexed fn | table `507e24` (11, branch `507d66`) for `FUN_00507d50`; unindexed function `507e50-507f09` (`ret 4` at `507f06`) | Define table data; create function `507e50`. |
| `0052ca50` | 289 | 2 unindexed functions | complete functions `52ca50-52cb2f` (`ret 0xc` at `52cb2d`) and `52cb30-52cb71` (`ret` at `52cb70`); no xrefs found | Create functions at both entries. |
| `0053fcf6` | 255 | Switch table + map (data) | pad `8bff`; table `53fcf8` (35, branch `53f6b6`) for `FUN_0053f650`; map `53fd84-53fdf5` (113 B) | Model data; add switch `53f6b6` if case labels are missing. |
| `0054258e` | 255 | Switch table + map (data) | pad `8bff`; table `542590` (35, branch `5413a3`) for `FUN_00541310`; map `54261c-54268d` (113 B) | Model data; add switch `5413a3` if needed. |
| `005475e9` | 247 | Switch table + map (data) | pad 3; table `5475ec` (34, branch `543433`) for `FUN_00543350`; map `547674-5476e0` (108 B) | Model data; add switch `543433` if needed. |
| `0054d1ee` | 202 | Switch table + map (data) | pad `8bff`; table `54d1f0` (23, branch `54be44`) for `FUN_0054be00`; map `54d24c-54d2b8` (108 B) | Model data; add switch `54be44` if needed. |
| `0054e79e` | 202 | Switch table + map (data) | pad `8bff`; table `54e7a0` (23, branch `54d304`) for `FUN_0054d2c0`; map `54e7fc-54e868` (108 B) | Model data; add switch `54d304` if needed. |
| `00550b27` | 201 | Switch table + map (data) | pad `90`; table `550b28` (23, branch `54fa72`) for `FUN_0054fa30`; map `550b84-550bf0` (108 B) | Model data; add switch `54fa72` if needed. |
| `00552fdc` | 253 | Switch table + map (data) | table `552fdc` (35, branch `551bd2`) for `FUN_00551b60`; map `553068-5530d9` (113 B) | Model data; add switch `551bd2` if needed. |
| `0056d7a8` | 220 | Switch table + map (data) | table `56d7a8` (28, branch `56d280`) for `FUN_0056d230`; map `56d818-56d884` (108 B) | Model data; add switch `56d280` if needed. |
| `0056e58e` | 238 | Switch table + map (data) | pad `8bff`; table `56e590` (32, branch `56e0a0`) for `FUN_0056e040`; map `56e610-56e67c` (108 B) | Model data; add switch `56e0a0` if needed. |
| `0056f537` | 229 | Switch table + map (data) | pad `90`; table `56f538` (30, branch `56eaf4`) for `FUN_0056eaa0`; map `56f5b0-56f61c` (108 B) | Model data; add switch `56eaf4` if needed. |
| `005709ac` | 253 | Switch table + map (data) | table `5709ac` (35, branch `570256`) for `FUN_00570220`; map `570a38-570aa9` (113 B) | Model data; add switch `570256` if needed. |
| `00586946` | 338 | Mixed: table + unindexed fn + table | pad `8bff`; table `586948` (6 entries all `586936`, branch `58692f`) for `FUN_00586920`; unindexed function `586960-586a82` with table `586a84` (5, branch `5869bf`); pad `8bff` at `586a82` | Create function at `586960` (raw ref at `57535f`); seed both switches; model data. |
| `00622465` | 351 | Mixed: table/map + tiny fn | pad 3; table `622468` (16, branch `622401`) for `FUN_006223f0`; map `6224a8-62259f` (247 B); `cc` at `62259f`; tiny function `6225a0-6225c4` (`cmp eax,0x23/0x2d/0x10e` returns 2/0/1) | Label table/map; create function at `6225a0`. |
| `00624737` | 268 | Switch table + map (data) | pad `90`; table `624738` (5, branch `624617`) for `FUN_006245e0`; map `62474c-624843` (247 B) | Model data; add switch `624617` if needed. |
| `00624acd` | 203 | Switch table + map (data) | pad 3; table `624ad0` (9, branch `6249ae`) for `FUN_00624990`; map `624af4-624b98` (164 B) | Model data; add switch `6249ae` if needed. |
| `00626e2b` | 273 | Switch tables + maps (data) | pad `90`; table `626e2c` (4, branch `626b79`) + map `626e3c-626e9a` (94 B) for `FUN_00626af0`; pad `8bff`; table `626e9c` (10, branch `626be8`) + map `626ec4-626f3c` (120 B) | Model both tables/maps data; add both switches. |
| `0063bf3f` | 293 | Mixed: table + unindexed fn + tables | pad `90`; table `63bf40` (8, branch `63bf05`) for `FUN_0063bef0`; unindexed function `63bf60-63c041` (called from `63c534` etc.) with tables `63c044` (4, branch `63bf88`) and `63c054` (4, branch `63bfe3`); pad `8d4900` at `63c041` | Create function `63bf60`; seed three switches; model tables data. |
| `00643061` | 1630 | Switch tables + maps (data) | pad `8d4900` at `643061`; four tables for `FUN_00642aa0`: `643064` (91, branch `642ac3`), `643280` (40, `642d14`), `643404` (54, `642e33`), `6435bc` (29, `642fa6`); maps `6431d0` (174 B), `643320` (226 B), `6434dc` (223 B), `643630` (143 B); pads `8bff`, `8bff`, `90` | Already in `switches.tsv`; model tables/maps as data only. |
| `00643e82` | 316 | Switch table + map (data) | pad `8bff`; table `643e84` (49, branch `643c02`) for `FUN_00643be0`; map `643f48-643fbe` (118 B) | Model data; add switch `643c02` if needed. |
| `0064a989` | 298 | Switch table + map (data) | pad 3; table `64a98c` (10, branch `64a220`) for `FUN_00649e90`; map `64a9b4-64aab3` (255 B) | Model data; add switch `64a220` if needed. |
| `00652556` | 310 | Existing function case bodies | `652556-65268c` case bodies/fallthrough of `FUN_006524d0`; branches `652526`->table `65269c` (2 entries), `65254f`->table `6526ac` (5 entries), tables in adjacent small gap `65269a` | Add switches `652526`/`65254f` and recompute `FUN_006524d0` body to absorb gap; no new function. |
| `006aa229` | 261 | Orphan/unreachable block in fn | `6aa229-6aa32e`; starts 3 NOPs then code; skipped by `jmp 6aa32e` at `6aa224`; no xrefs; uses `FUN_006a9fc0` frame; jumps back at `6aa31e`/`6aa320` | Mark dead/cold code inside `FUN_006a9fc0`; do not seed. |
| `006aa34b` | 317 | Orphan/unreachable block in fn | `6aa34b-6aa488`; skipped by `jmp 6aa488` at `6aa346`; no xrefs; same frame; jumps back at `6aa485` | Mark dead code; no function entry. |
| `006aa560` | 279 | Orphan/unreachable block in fn | `6aa560-6aa677`; skipped by `jmp 6aa677` at `6aa55b`; uses `FUN_006a9fc0` frame (`ebp/edi/ebx`); no xrefs; string/error check then jumps back | Do not seed; annotate as unreachable/cold block. |
| `006f6ef1` | 327 | Switch table + map (data) | pad 3; table `6f6ef4` (42, branch `6f6d0d`) for `FUN_006f6c20`; map `6f6f9c-6f7038` (156 B) | Model data; add switch `6f6d0d` if needed. |
| `006fbe8a` | 373 | Orphan/unreachable code block | nop at `6fbe8a`, code `6fbe8b-6fbfff` falls into epilogue at `6fbfff` already in `FUN_006fbe70`; no branches/pointers into block; uses `FUN_006fbe70` frame/edi setup; skipped by `jmp 6fbfff` at `6fbe85` | Treat as dead/cold block (do not seed); annotate or leave unassigned. |
| `0071fbcd` | 300 | Orphan/unreachable block in fn | `71fbcd-71fcf9` between body ranges of `FUN_0071f9c0`; starts with `jg`, shares parent SEH frame/literals; skipped by `jmp 71fcf9` at `71fbc8`; no branches/pointers in | Treat as unreachable/cold block; do not seed. |
| `00736d70` | 508 | Unindexed function + cold block | complete function `736d70-736f60` (prologue, `ret 4` at `736f5d`); cold/overflow block `736f60-736f6c` writes `0xcb3680=0x32` and jumps back to `736f3d`; raw pointer at `73762b` and rdata refs point to `736d70` | Create function at `736d70`; annotate/fold tail block `736f60`. |

## Unresolved seed targets (29)

All 29 addresses come from RTTI vtable methods (`rtti.json`). SeedFunctions
reports them as unresolved because each is either already inside an existing
Ghidra function body (not at its entry point) or not a valid instruction
boundary.

| VA | RVA | RTTI target (class / slot) | Finding | Recommended next step |
|---|---|---|---|---|
| `0040203b` | `00203b` | `hkAlignSceneToNodeOptions` slot 2/3 (vt `7f44c0`) | Raw slot `0x203b` < image base, misread as RVA by `va_to_rva` fallback; mid-instruction inside `FUN_004018b0` (`fstp` at `402039`) | False positive; fix RTTI fallback, remove slot/target. |
| `0040204c` | `00204c` | `hkVdbCommandWriter` slot 9/11 (vt `814fa4`) | Raw slot `0x204c` < image base; mid-instruction inside `FUN_004018b0` (`fld qword` at `402049`) | False positive; remove trailing slot. |
| `0040204d` | `00204d` | `hkVdbCommandWriter` slot 8/11 | Raw slot `0x204d`; mid-instruction inside `FUN_004018b0` | False positive; remove trailing slot. |
| `0040206f` | `00206f` | `hkVdbCommandWriter` slot 10/11 | Raw slot `0x206f` < image base; instruction boundary but still inside `FUN_004018b0`, not a function entry | False positive; remove trailing slot. |
| `00406272` | `006272` | `hkStdioStreamReader` slot 11/12 (vt `7f17dc`) | Raw slot `0x6272` < image base; mid-instruction of 7-byte `FUN_00406270` | False positive; remove trailing slot. |
| `00406425` | `006425` | `hkpToiCountViewer` slot 2/3 (vt `80acc8`) | Raw slot `0x6425` < image base; lands in epilogue of `FUN_00406390` (offset 149), not an entry | False positive; remove trailing slot. |
| `00406446` | `006446` | `hkCrc32StreamWriter` slot 9/10 (vt `7f03f4`) | Raw slot `0x6446` < image base; mid-instruction inside `FUN_00406430` | False positive; remove trailing slot. |
| `00406949` | `006949` | `hkCrc32StreamWriter` slot 8/10 | Raw slot `0x6949` < image base; mid-instruction inside `FUN_00406930` | False positive; remove trailing slot. |
| `00407025` | `007025` | `hkOstream` slot 2/6 (vt `7f13ac`) | Raw slot `0x7025` < image base; mid-instruction inside `FUN_00407020` SEH prologue | False positive; remove trailing slot. |
| `00407525` | `007525` | `hkOstream` slot 4/6 | Raw slot `0x7525` < image base; instruction boundary inside `FUN_00407500` (offset 37), not an entry | False positive; remove trailing slot. |
| `004a0201` | `0a0201` | `combine::SINGLETON_OBJECT<combine::DRIVE_NAVIGATION>` slot 1/2 (vt `84fc50`) | Raw slot `0xa0201` < image base; boundary inside `FUN_004a01a0` (offset 97); next dwords `0x400`, `0x3ff`, string follow | False positive; remove trailing slot. |
| `00651630` | `251630` | `hkMemorySnapshotProcess` slot 0/2 (vt `7f5810`) | Real scalar deleting-destructor body; already second range of adjustor thunk `FUN_002515c0` (`sub ecx,8; jmp`) | Split into its own function at `251630`; keep/name `2515c0` adjustor thunk. |
| `006a5590` | `2a5590` | `hkpShapeCollection` slot 0/12 (vt `7f6088`) | Deleting-destructor body; second range of adjustor thunk `FUN_002a5550` (`sub ecx,0x10; jmp`) | Split/create function at `2a5590`. |
| `006dc6f0` | `2dc6f0` | `hkpCollisionFilter` slot 0/3 (vt `7f7f60`) | Deleting-destructor body; second range of thunk `FUN_002dc6b0` (`sub ecx,0x14; jmp`) | Split/create function at `2dc6f0`. |
| `0073dc40` | `33dc40` | `hkpConvexPieceShape` slot 0/17 (vt `7fbbd4`) | Deleting-destructor body; second range of thunk `FUN_0033dbf0` (`sub ecx,0x14; jmp`) | Split/create function at `33dc40`. |
| `0073dcb0` | `33dcb0` | `hkpGskBaseAgent` / `hkpGskfAgent` / `hkpPredGskfAgent` slot 8 (vt `7fbc2c`,`7fbc80`,`7faf34`) | Shared method body (zeros fields/loads constant); second range of conditional dispatcher `FUN_0031c550` | Split/create function at `33dcb0`; shared across 3 vtables. |
| `0073f5f0` | `33f5f0` | `hkpGskfAgent` / `hkpPredGskfAgent` slot 10 | Shared method body; second range of dispatcher `FUN_0031c5d0` | Split/create function at `33f5f0`. |
| `0073f630` | `33f630` | `hkpGskfAgent` / `hkpPredGskfAgent` slot 11 | Shared method body; second range of dispatcher `FUN_0031c5f0` | Split/create function at `33f630`. |
| `0073f670` | `33f670` | `hkpGskfAgent` / `hkpPredGskfAgent` slot 12 | Shared method body; second range of dispatcher `FUN_0031c610` | Split/create function at `33f670`. |
| `0075af30` | `35af30` | `hkpPhantomBroadPhaseListener` slot 0/2 (vt `7fdbb8`) | Deleting-destructor body; second range of thunk `FUN_0035a650` (`sub ecx,8; jmp`) | Split/create function at `35af30`. |
| `0075b000` | `35b000` | `hkpBroadPhaseBorderListener` slot 0/2 (vt `7fdbd4`) | Deleting-destructor body; second range of thunk `FUN_0035a660` (`sub ecx,8; jmp`) | Split/create function at `35b000`. |
| `00786653` | `386653` | `combine::combineTerrainPlantListener` slot 6/7 (vt `8527c4`) | Raw slot `0x786653` is a valid VA, but target is mid-basic-block (`call edx`) inside `FUN_003865f0` at offset 99, not a function entry; trailing dword after slot | False positive/over-read; remove or cap vtable length. |
| `0079a810` | `39a810` | `hkpEntityEntityBroadPhaseListener` slot 0/2 (vt `8058d0`) | Deleting-destructor body; second range of thunk `FUN_0039a7d0` (`sub ecx,8; jmp`) | Split/create function at `39a810`. |
| `007cb630` | `3cb630` | `hkpGroupCollisionFilter` slot 0/3 (vt `809428`) | Deleting-destructor body; second range of thunk `FUN_003cb5f0` (`sub ecx,0x14; jmp`) | Split/create function at `3cb630`. |
| `008df4a7` | `4df4a7` | `hkpFirstPersonGun` slot 8/9 (vt `80a268`) | Raw slot `0x8df4a7` is a valid VA, but target is an interior basic block of `FUN_004df200` (offset 359, after `jne` at `4df4a3`), not a function entry | False positive/over-read; remove unless independently proven as a valid interior entry. |
| `00973390` | `573390` | `hkpNullBroadPhaseListener` slot 0/2 (vt `81f668`) | Deleting-destructor body; second range of thunk `FUN_00573290` (`sub ecx,8; jmp`) | Split/create function at `573390`. |
| `00985690` | `585690` | `hkCpuWorldGetClosestPointsCollector` slot 0/2 (vt `81f8b0`) | Deleting-destructor body; second range of thunk `FUN_00585650` (`sub ecx,4; jmp`) | Split/create function at `585690`. |
| `00986450` | `586450` | `hkCpuWorldLinearCastCollector` slot 0/2 (vt `81f930`) | Deleting-destructor body; second range of thunk `FUN_005863e0` (`sub ecx,4; jmp`) | Split/create function at `586450`. |
| `00986ef0` | `586ef0` | `hkCpuWorldRayCastCollector` slot 0/2 (vt `81f9a0`) | Deleting-destructor body; second range of thunk `FUN_00586eb0` (`sub ecx,4; jmp`) | Split/create function at `586ef0`. |

## Small gaps (<=200 bytes)

The remaining 3,766 gaps cover 62,036 bytes. Pattern-based grouping (heuristic):

- 376 gaps / 21,409 B: small switch jump tables and case-index byte maps,
  including the tables already listed in `switches.tsv`.
- 42 gaps / 1,670 B: short import-thunk runs (`jmp [IAT]`).
- 978 gaps / 2,781 B: tiny padding or low-byte data fragments.
- 2,370 gaps / 36,176 B: small code/helper fragments, tiny functions, break
  targets, and mixed table+code cases. Representative examples:
  - `00539f90` (96 B): 4-entry switch table + tiny arithmetic functions and a
    second 4-entry table.
  - `007ea1a1` (95 B): non-code float/table data (`00004040` = `3.0f` twice,
    `0000e0c0` = `-3.5f`, then high-entropy constants); model as readonly data,
    not code.

Recommended next step for small gaps: do not hand-triage each one; run a
pattern-based pass that marks jump tables/maps and thunk runs as data, leaves
padding as data, and only seeds small code candidates that decode to complete
functions or are referenced by branches/tables. In particular, fix the RTTI
fallback before re-seeding to avoid repeating the 13 false targets above.

## Recommended order of work

1. Fix `tools/rtti.py` (`va_to_rva` should not interpret small integers below
   `image_base` as RVAs for this preferred-base PE; also guard vtable over-read
   of trailing/interior slots), then regenerate `rtti.json`, `entry-points.tsv`
   and `seed.log` for the 13 false targets.
2. Split the 16 genuine secondary entries (12 deleting destructors behind
   adjustor thunks + 4 shared `hkpGsk*` methods behind dispatchers) into their
   own functions and name them from their RTTI classes/slots.
3. Add the missing switch tables listed in the large-gap table (most are not in
   `switches.tsv`), and recompute bodies for `FUN_006524d0` (`652556` gap) and
   `FUN_002319b0` (`231cc3` gap) so their case bodies are assigned.
4. Create the unindexed function entries and tiny-function cluster entries
   called out in the table; leave import thunks, CRT helpers, orphan/dead
   blocks, and the mapped switch data unseeded (annotate as data/dead code
   instead).
