"""Recover 32-bit MSVC FuncInfo dispatchers and their cleanup funclets."""
import csv
import hashlib
import json
import re
import struct


def handlers(folder):
    meta = json.loads((folder / "rtti.json").read_text())["binary"]
    data = (folder.parents[1] / "Spintires" / folder.name).read_bytes()
    if hashlib.sha256(data).hexdigest() != meta["sha256"]:
        raise ValueError(f"{folder.name}: RTTI image mismatch")
    base = int(meta["image_base"], 16)

    def section(name):
        desc = next(s for s in meta["sections"] if s["name"] == name)
        start = int(desc["raw_offset"], 16)
        length = min(int(desc[k], 16) for k in ("raw_size", "virtual_size"))
        return base + int(desc["rva"], 16), data[start:start+length]

    text, code = section(".text")
    rdata, tables = section(".rdata")
    # jmp [__CxxFrameHandler3] thunks verified in these two images.
    thunk = {"SpinTires.exe": 0xbc21d2, "Game.dll": 0x100eac6c}[folder.name]
    if code[thunk-text:thunk-text+2] != b"\xff\x25":
        raise ValueError("Unexpected frame handler thunk")

    def read(address, fmt):
        if not 0 <= address-rdata <= len(tables)-struct.calcsize(fmt):
            raise ValueError(f"Bad EH table address {address:x}")
        return struct.unpack_from(fmt, tables, address-rdata)

    def rva(va):
        return f"{va-base:08x}" if va else ""

    targets = set()
    with (folder / "unwind.tsv").open("w") as out:
        rows = csv.writer(out, delimiter="\t", lineterminator="\n")
        rows.writerow(["dispatcher", "func_info", "state", "to_state", "cleanup"])
        # mov eax,offset FuncInfo; jmp __CxxFrameHandler3
        for match in re.finditer(rb"\xb8(.{4})\xe9(.{4})", code, re.S):
            if text+match.end()+int.from_bytes(match[2], "little", signed=True) != thunk:
                continue
            info = int.from_bytes(match[1], "little")
            magic, count, unwind = read(info, "<IiI")
            if magic != 0x19930522 or not 0 <= count <= 65535:
                raise ValueError(f"Invalid FuncInfo {info:x}")
            dispatcher = text+match.start()
            targets.add(dispatcher)
            for state in range(count):
                previous, action = read(unwind+state*8, "<iI")
                if not -1 <= previous < state:
                    raise ValueError(f"Invalid unwind edge at {info:x}")
                if action:
                    if not text <= action < text+len(code):
                        raise ValueError(f"Invalid cleanup address {action:x}")
                    targets.add(action)
                rows.writerow([rva(dispatcher), rva(info), state, previous, rva(action)])
    return targets
