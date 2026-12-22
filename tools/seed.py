"""Emit candidate entry points evidenced by RTTI, Lua registration and x86 padding."""
import csv
import json
import re
import sys
from pathlib import Path
from eh import handlers

folder = Path(__file__).resolve().parents[1] / "analysis" / sys.argv[1]
rtti = json.loads((folder / "rtti.json").read_text())
base = int(rtti["binary"]["image_base"], 16)
targets = {base + int(method, 16): "" for vtable in rtti["vtables"] for method in vtable["methods"]}
if folder.name == "SpinTires.exe":
    # Game.dll calls this selector directly in three separate routines.
    targets[0x767f80] = ""
    # Game.dll RVA 0x7bf00 calls a callback immediately after a RET with
    # no intervening alignment padding (verified in the EXE disassembly).
    targets[0xb34690] = ""
    for rva in ["006cc3c0", "006fb560"]:
        text = (folder / "pseudocode" / (rva + ".c")).read_text()
        for name, addr in re.findall(r'"(C_\w+)",&?(?:LAB|FUN)_([0-9a-f]{8})', text):
            targets[int(addr,16)] = "lua_" + name
if "--eh" in sys.argv:
    addresses = handlers(folder)
    print(folder.name, len(addresses), "MSVC EH entry points")
    for address in addresses:
        targets.setdefault(address, "")
if "--padding" in sys.argv or "--returns" in sys.argv:
    # MSVC fills alignment gaps with INT3. Only propose aligned starts after
    # gaps ending in a return/jump or at least four pad bytes. Never split an
    # existing Ghidra function. Candidates are explicitly marked as heuristic.
    data=(folder.parents[1] / "Spintires" / folder.name).read_bytes()
    text=next(section for section in rtti["binary"]["sections"] if section["name"]==".text")
    offset=int(text["raw_offset"],16)
    code=data[offset:offset+int(text["raw_size"],16)]
    start=base+int(text["rva"],16)
if "--padding" in sys.argv:
    for m in re.finditer(rb"(?:\xc3\xcc+|\xc2..\xcc+|\xcc{4,})(?=[^\xcc\x00])",code,re.S):
        address=start+m.end()
        if address%16==0:
            targets.setdefault(address,"candidate")
if "--returns" in sys.argv:
    # A previous function can end exactly at the aligned boundary. Only
    # consider known gaps ending at another RET; reject likely switch tables.
    def ends_ret(buf):
        return buf.endswith(b"\xc3") or (len(buf)>=3 and buf[-3]==0xc2 and
                                         buf[-2]%4==0 and buf[-1]==0)
    with (folder / "gaps.tsv").open() as gaps:
        for row in csv.DictReader(gaps, delimiter="\t"):
            address=base+int(row["rva"],16)
            i=address-start
            length=int(row["bytes"])
            if address%16 or length<4 or i<3 or not ends_ret(code[i-3:i]):
                continue
            body=code[i:i+length]
            if not ends_ret(body) or start<=int.from_bytes(body[:4],"little")<start+len(code):
                continue
            targets.setdefault(address,"after_ret")
with (folder / "entry-points.tsv").open("w") as out:
    for address, name in sorted(targets.items()):
        print(f"{address:08x}\t{name}", file=out)
