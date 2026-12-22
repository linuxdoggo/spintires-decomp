"""Search decompiled routines by term, or inspect a module:RVA and its neighbors."""
import argparse
import sqlite3
from pathlib import Path

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("query", help="FTS5 expression or e.g. Game.dll:000352d0")
parser.add_argument("--limit", type=int, default=25)
parser.add_argument("--class-name", action="store_true", help="Look up virtual methods by C++ type name")
args = parser.parse_args()
path = Path(__file__).resolve().parents[1] / "analysis/functions.sqlite"
db = sqlite3.connect(path.as_uri() + "?mode=ro", uri=True)
if args.class_name:
    for module, rva, name, table, slot in db.execute("""
            SELECT module, rva, type, vtable, slot FROM virtual WHERE type LIKE ?
            ORDER BY module,type,vtable,slot LIMIT ?""", ("%"+args.query+"%",args.limit)):
        print(f"{module}:{rva} {name}  {table}[{slot}]")
elif ":" not in args.query:
    for module, rva, name, snippet in db.execute("""
            SELECT module, rva, name, snippet(source,3,'[',']','...',12)
            FROM source WHERE source MATCH ? ORDER BY rank LIMIT ?""", (args.query, args.limit)):
        print(f"{module}:{rva} {name}  {' '.join(snippet.split())}")
else:
    mod, address = args.query.split(":", 1)
    key = mod, f"{int(address, 16):08x}"
    row = db.execute("SELECT pseudocode FROM source WHERE module=? AND rva=?", key).fetchone()
    if not row:
        raise SystemExit("No function at that RVA")
    for label, src, dst in [("Callers", "callee", "caller"), ("Callees", "caller", "callee")]:
        print(label + ":", " ".join(r[0] for r in db.execute(
            f"SELECT {dst} FROM calls WHERE module=? AND {src}=? ORDER BY {dst}", key)))
    print(row[0])
