"""Index generated pseudocode for cross-module source and call-site searches."""
import csv
import json
import re
import sqlite3
from pathlib import Path

root = Path(__file__).resolve().parents[1] / "analysis"
db = sqlite3.connect(root / "functions.sqlite")
db.executescript("""
DROP TABLE IF EXISTS routine;
DROP TABLE IF EXISTS calls;
DROP TABLE IF EXISTS source;
CREATE TABLE routine(
    module TEXT, rva TEXT, address TEXT, name TEXT, bytes INTEGER, status TEXT,
    warnings INTEGER, heuristic INTEGER, PRIMARY KEY(module, rva)
);
DROP TABLE IF EXISTS virtual;
CREATE TABLE virtual(module TEXT, type TEXT, vtable TEXT, slot INTEGER, rva TEXT);
CREATE INDEX methods ON virtual(module, rva);
CREATE TABLE calls(module TEXT, caller TEXT, callee TEXT, PRIMARY KEY(module, caller, callee));
CREATE INDEX callers ON calls(module, callee);
CREATE VIRTUAL TABLE source USING fts5(module UNINDEXED, rva UNINDEXED, name, pseudocode,
                                      tokenize="unicode61 tokenchars '_'");
""")
for module in ("SpinTires.exe", "Game.dll"):
    folder = root / module
    with (folder / "functions.tsv").open() as f, db:
        for table in json.loads((folder / "rtti.json").read_text())["vtables"]:
            db.executemany("INSERT INTO virtual VALUES (?,?,?,?,?)",
                ((module, table["type"], table["vtable_rva"], i, f"{int(addr,16):08x}")
                 for i, addr in enumerate(table["methods"])))
        for row in csv.DictReader(f, delimiter="\t"):
            rva = row["rva"]
            src = folder / "pseudocode" / (rva + ".c")
            text = src.read_text() if row["status"] == "ok" else ""
            manual = folder / "manual" / (rva + ".c")
            if not text and manual.is_file():
                text = manual.read_text()
                row["status"] = "manual"
            if row["status"] == "ok" and not text.strip():
                raise ValueError(f"{src} is empty")
            warnings = re.findall(r"/\* WARNING:", text)
            db.execute("INSERT INTO routine VALUES (?,?,?,?,?,?,?,?)",
                       (module, rva, row["address"], row["name"], row["bytes"],
                        row["status"], len(warnings), int(row.get("heuristic",0))))
            db.execute("INSERT INTO source VALUES (?,?,?,?)", (module, rva, row["name"], text))
            db.executemany("INSERT OR IGNORE INTO calls VALUES (?,?,?)",
                           ((module, rva, c) for c in row["callees"].split(",") if c))
    print(module, "indexed, exported, manual, with warnings, heuristic starts:", db.execute(
        "SELECT count(*),sum(status='ok'),sum(status='manual'),sum(warnings>0),sum(heuristic) FROM routine WHERE module=?",
        (module,)).fetchone())
db.close()
