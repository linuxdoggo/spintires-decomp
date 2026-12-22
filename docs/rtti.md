# MSVC RTTI / vtable inventory (`tools/rtti.py`)

Offline, read-only analyzer for 32-bit x86 MSVC RTTI in PE images. It needs only
the Python standard library, does not load or execute the target, and works on
the original files in `Spintires/`.

## Usage

```sh
python3 tools/rtti.py Spintires/SpinTires.exe -o analysis/SpinTires.exe/rtti.json
python3 tools/rtti.py Spintires/Game.dll   -o analysis/Game.dll/rtti.json
```

Without `-o`, the JSON document is written to stdout. A short summary is written
to stderr unless `-q/--quiet` is given. Output is indented by two spaces by
default (`--indent N` overrides it; `--compact` emits one line). Exit status is
nonzero if the analysis fails or either executable-section cross-check fails.

## What is recovered

The tool parses PE32 section headers and the minimum RTTI structures needed to
walk the MSVC class hierarchy graph:

- `TypeDescriptor` (`.?AV...@@`) records, found through the shared
  `??_7type_info@@6B@` vftable pointer.
- `CompleteObjectLocator` (COL) records (signature 0 and signature 1 with its
  self-pointer), validated against the TypeDescriptor and ClassHierarchy graph
  and against the first base entry naming the class itself.
- `ClassHierarchyDescriptor` (CHD) and `BaseClassArray` records.
- `BaseClassDescriptor` (BCD) records with their PMD displacements, attributes
  and contained-base counts.
- Virtual method slots: every dword pointer to a validated COL in data sections
  identifies a vtable whose slots are decoded while they point into executable
  sections.

### Base-class hierarchy validation

Each BCD has its own `pClassHierarchyDescriptor` pointing at the hierarchy of
**that base class**, not necessarily the hierarchy of the derived class being
parsed. Requiring every BCD to point back to the outer class's CHD incorrectly
rejects derived classes with base classes (previously only 109/30 vtables were
found).

For every BCD the tool validates its referenced CHD independently: aligned and
readable in non-executable, non-discardable data; valid signature `0`,
attributes, positive base count and base-class-array pointer; and a first base
entry whose TypeDescriptor matches the BCD's own type. This rejects coincidental
data matches without forcing all BCDs onto one CHD.

## JSON schema (`rtti-inventory/1`)

Top-level keys:

- `schema`, `generator` (`name`, `version`)
- `binary`: path, SHA-256, size, machine, PE format/base/size, entry point,
  relocation presence and section table
- `summary`: totals and cross-check counters
- `checks`: executable-method and data-vtable checks
- `types`: per-TypeDescriptor records, including locator/hierarchy data and
  nested `vtables`
- `vtables`: flat list of every vtable with type/COL/vtable RVAs, slot count,
  method RVAs and method sections

All addresses in the JSON are RVAs formatted as lowercase hexadecimal strings.
The `type_names_decoded` count reports names rendered by the built-in best-effort
MSVC type-name demangler; undecodable names fall back to the original mangled
string (`name_decoded: false`).

## Current results

| Image | Types | Decoded names | COLs / vtables | Vtable slots | Unique method RVAs |
|---|---:|---:|---:|---:|---:|
| `Spintires/SpinTires.exe` | 956 (931 with vtable) | 925 | 1160 | 7491 | 4027 |
| `Spintires/Game.dll` | 140 (130 with vtable) | 119 | 153 | 895 | 297 |

Both images pass the checks that every vtable lives in a data section and every
decoded method slot resolves into an executable section.

## Limitations

- PE32/x86 images only; PE32+ and non-MSVC RTTI are not supported.
- On-disk pointers are expected in preferred-base VA form (with RVAs accepted
  as a fallback); relocated/dumped memory images are not reconstructed.
- Symbol/class names outside the supported mangled-name grammar remain in
  mangled form; no attempt is made to infer original source names.
- The analysis is static and does not execute constructors or resolve virtual
  calls; virtual method RVAs are reported as found in the vtable slots.
