"""Find unclaimed SpinTires.exe functions matching an already-100%-MATCH template
by exact raw bytes, REL32-masked bytes, or >=10 B identical prefix.

usage: python3 tools/twin_scan.py <lo_va_hex> <hi_va_hex> [out.tsv]

Columns: candidate_VA, size, template_VA, hex_body.
Note: the body-size cap is 4096 B (earlier /tmp scanners capped at 128 B and
missed entire large-body families such as the 41 x 334 B NVAPI entry points).
"""
import csv, json, re, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parent.parent
pe = (ROOT / 'Spintires/SpinTires.exe').read_bytes()
meta = json.loads((ROOT / 'analysis/SpinTires.exe/rtti.json').read_text())['binary']
sec = next(s for s in meta['sections'] if s['name'] == '.text')
trva = int(sec['rva'], 16)
code = pe[int(sec['raw_offset'], 16):int(sec['raw_offset'], 16) + int(sec['raw_size'], 16)]
rows = list(csv.DictReader((ROOT / 'analysis/SpinTires.exe/functions.tsv').open(), delimiter='\t'))
ann = set()
for p in (ROOT / 'decomp/src/exe').glob('*.cpp'):
    for m in re.finditer(r'^// FUNCTION: SpinTires\.exe 0x([0-9a-fA-F]+)', p.read_text(errors='replace'), re.M):
        ann.add(int(m.group(1), 16))
MAX_BODY = 4096

def body(va, n):
    rva = va - 0x400000
    o = rva - trva
    if o < 0 or o + n > len(code): return b''
    return code[o:o+n].rstrip(b'\xcc')

def relmask(b):
    out = bytearray(b); i = 0
    while i < len(out):
        op = out[i]
        if op in (0xe8, 0xe9) and i + 5 <= len(out):
            out[i+1:i+5] = b'\x00'*4; i += 5
        elif op == 0xff and i + 2 < len(out) and out[i+1] in (0x15, 0x25, 0x35) and i + 6 <= len(out):
            out[i+2:i+6] = b'\x00'*4; i += 6
        elif op == 0xb8 and i + 5 <= len(out):
            out[i+1:i+5] = b'\x00'*4; i += 5
        elif op in (0xc7, 0x81) and i + 2 < len(out) and (out[i+1] & 0xc7) == 0x05 and i + 10 <= len(out):
            out[i+2:i+10] = b'\x00'*8; i += 10
        else: i += 1
    return bytes(out)

lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
tpl = {}
for r in rows:
    va = int(r['address'], 16); n = int(r['bytes'])
    if va not in ann or not (5 <= n <= MAX_BODY): continue
    b = body(va, n)
    if len(b) >= 5 and (b[-1] in (0xc3, 0xc2) or (b[0] == 0xff and b[1] == 0x25)):
        tpl.setdefault((len(b), b), va)
        tpl.setdefault((len(b), relmask(b)), va)
cands = []
for r in rows:
    va = int(r['address'], 16); n = int(r['bytes'])
    if va in ann or not (lo <= va <= hi) or not (5 <= n <= MAX_BODY): continue
    b = body(va, n)
    t = tpl.get((len(b), b)) or tpl.get((len(b), relmask(b)))
    if t is None and len(b) >= 10:
        for (sz, tb), tv in tpl.items():
            if sz == len(b) and tb[:10] == b[:10]: t = tv; break
    if t is not None: cands.append((va, len(b), t, b.hex()))
cands.sort()
out = Path(sys.argv[3]) if len(sys.argv) > 3 else Path('/tmp/opencode/twins.tsv')
out.write_text('\n'.join(f'{a:08x}\t{n}\t{t:08x}\t{h}' for a, n, t, h in cands) + '\n')
print(f'range {lo:x}..{hi:x}: {len(cands)} candidates -> {out}')
