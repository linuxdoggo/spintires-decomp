#!/usr/bin/env python3
"""Offline MSVC RTTI / vtable inventory for 32-bit PE images.

Reads a PE32 image (for example SpinTires.exe or Game.dll), locates MSVC
RTTI structures (TypeDescriptor, CompleteObjectLocator, ClassHierarchyDescriptor,
BaseClassArray, BaseClassDescriptor), finds every vtable that references a
locator and decodes its virtual method slots.  The result is written to stdout
as deterministic JSON; a short human summary goes to stderr.

The tool is read-only, uses only the Python standard library and does not
require the binary to be loadable or relocatable on the host.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import struct
import sys
from typing import Any, Dict, Iterable, List, Optional, Tuple

SCHEMA = "rtti-inventory/1"
TOOL_NAME = "rtti.py"
TOOL_VERSION = "1.0.0"

# PE section characteristics.
IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_CNT_INITIALIZED_DATA = 0x00000040
IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_READ = 0x40000000
IMAGE_SCN_MEM_DISCARDABLE = 0x02000000

# Sanity bounds used while scanning for RTTI structures.
MAX_TYPE_NAME = 2048
MAX_BASE_CLASSES = 4096
MAX_VTABLE_SLOTS = 4096
MAX_RECORD_ALIGNMENT = 4


class RttiError(Exception):
    """Fatal or structural error raised while reading the image."""


def hx(value: Optional[int]) -> Optional[str]:
    """Format an integer as a lowercase hexadecimal string."""
    if value is None:
        return None
    return "0x%x" % value


def s32(value: int) -> int:
    """Interpret an unsigned 32-bit value as a signed integer."""
    return value - 0x100000000 if value & 0x80000000 else value


# ---------------------------------------------------------------------------
# MSVC decorated type-name demangler (best effort, lossless fallback)
# ---------------------------------------------------------------------------

KIND_BY_CODE = {
    "V": "class",
    "U": "struct",
    "T": "union",
    "W": "enum",
}

PRIMITIVE_TYPES = {
    "C": "char",
    "D": "char",
    "E": "unsigned char",
    "F": "short",
    "G": "unsigned short",
    "H": "int",
    "I": "unsigned int",
    "J": "long",
    "K": "unsigned long",
    "M": "float",
    "N": "double",
    "O": "long double",
    "X": "void",
    "_N": "bool",
    "_J": "__int64",
    "_K": "unsigned __int64",
    "_W": "wchar_t",
    "_D": "__int8",
    "_E": "unsigned __int8",
    "_F": "__int16",
    "_G": "unsigned __int16",
    "_H": "__int32",
    "_I": "unsigned __int32",
    "_L": "__int128",
    "_M": "unsigned __int128",
    "_Q": "__int64",  # MSVC 2015+ spelling
    "_R": "__int64",
    "_S": "unsigned __int64",
    "_U": "unsigned __int64",
}

# Qualifier letters that may follow P (pointer), A (reference) or R.
_POINTER_QUALIFIERS = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"


class DemangleError(Exception):
    pass


class TypeNameDemangler:
    """Best-effort decoder for MSVC type names such as ``.?AVFoo@bar@@``.

    The grammar implemented here covers decorated *type* names (not function
    names): class/struct/union/enum heads, nested scopes, templates, numeric
    literal arguments, anonymous namespaces and the 0-9 name backreferences.
    Anything outside that subset raises :class:`DemangleError`, and the caller
    keeps the original mangled string instead.
    """

    def __init__(self, mangled: str) -> None:
        self.s = mangled
        self.i = 0
        # Every newly seen name fragment occupies the next slot (0..9);
        # digits in the mangled name refer back to earlier fragments.
        self.backrefs: List[str] = []

    # -- helpers ---------------------------------------------------------
    def peek(self, offset: int = 0) -> str:
        pos = self.i + offset
        return self.s[pos] if pos < len(self.s) else ""

    def take(self, count: int = 1) -> str:
        chunk = self.s[self.i:self.i + count]
        if len(chunk) != count:
            raise DemangleError("unexpected end of name")
        self.i += count
        return chunk

    def expect(self, ch: str) -> None:
        if self.peek() != ch:
            raise DemangleError("expected %r at %d" % (ch, self.i))
        self.i += 1

    def add_backref(self, text: str) -> None:
        if len(self.backrefs) < 10:
            self.backrefs.append(text)

    def read_identifier(self) -> str:
        start = self.i
        while self.i < len(self.s) and self.s[self.i] not in "@":
            ch = self.s[self.i]
            if not (ch.isalnum() or ch in "_$?"):
                raise DemangleError("bad identifier character %r" % ch)
            self.i += 1
        ident = self.s[start:self.i]
        if not ident:
            raise DemangleError("empty identifier at %d" % start)
        return ident

    # -- grammar ---------------------------------------------------------
    def decode(self) -> Tuple[str, str]:
        if not self.s.startswith(".?A"):
            raise DemangleError("not a decorated type name")
        self.i = 3
        kind_code = self.take(1)
        if kind_code not in KIND_BY_CODE:
            raise DemangleError("unsupported type kind %r" % kind_code)
        kind = KIND_BY_CODE[kind_code]
        if kind_code == "W":
            # Enum underlying-type digit (e.g. .?AW4Foo@@).
            digit = self.take(1)
            if not digit.isdigit():
                raise DemangleError("bad enum underlying type")
        name = self.parse_name()
        if self.i != len(self.s):
            raise DemangleError("trailing characters at %d" % self.i)
        return kind, name

    def parse_name(self) -> str:
        """Parse a possibly multi-fragment name and render outer scope first."""
        components: List[str] = []
        while True:
            components.append(self.parse_component())
            self.expect("@")
            if self.peek() == "@":
                self.i += 1
                break
            if not self.peek():
                # A top-level templated name may end with a single '@' at the
                # very end of the string on some toolchains.
                break
        return "::".join(reversed(components))

    def parse_component(self) -> str:
        ch = self.peek()
        if not ch:
            raise DemangleError("unexpected end inside name")
        if ch.isdigit():
            self.i += 1
            index = int(ch)
            if index >= len(self.backrefs):
                raise DemangleError("backreference %d out of range" % index)
            return self.backrefs[index]
        if self.s.startswith("?A0x", self.i):
            # Anonymous namespace: ?A0x followed by a hex hash.
            m = re.match(r"\?A0x[0-9a-fA-F]+", self.s[self.i:])
            if not m:
                raise DemangleError("bad anonymous namespace fragment")
            raw = m.group(0)
            self.i += len(raw)
            rendered = "`anonymous-namespace'%s" % raw[4:]
            self.add_backref(rendered)
            return rendered
        if self.s.startswith("?$", self.i):
            self.i += 2
            template_name = self.read_identifier()
            self.expect("@")
            self.add_backref(template_name)
            args: List[str] = []
            while self.peek() != "@":
                if not self.peek():
                    raise DemangleError("unterminated template argument list")
                args.append(self.parse_type())
            rendered = "%s<%s>" % (template_name, ", ".join(args))
            return rendered
        ident = self.read_identifier()
        self.add_backref(ident)
        return ident

    def parse_type(self) -> str:
        ch = self.peek()
        if not ch:
            raise DemangleError("unexpected end while parsing type")
        if ch in ("V", "U", "T"):
            self.i += 1
            return self.parse_name()
        if ch == "W":
            self.i += 1
            # Enum underlying type digit (0-9) precedes the name.
            if not self.peek().isdigit():
                raise DemangleError("bad enum underlying type")
            self.i += 1
            return "enum " + self.parse_name()
        if ch == "$" and self.peek(1) == "0":
            # Numeric literal template argument: $0 followed by digits in
            # [0-9A-P], optionally prefixed with '?' for 64-bit values.
            # The literal is kept verbatim rather than decoded, because the
            # exact encoding is toolchain-specific and not needed here.
            start = self.i
            self.i += 2
            if self.peek() == "?":
                self.i += 1
            if not self.peek():
                raise DemangleError("empty literal")
            while self.peek() and (self.peek().isdigit() or "A" <= self.peek() <= "P"):
                self.i += 1
            if self.i == start + 2:
                raise DemangleError("bad literal")
            return self.s[start:self.i]
        if ch == "P":
            # Pointer: P + cv-qualifier codes + pointee type.
            self.i += 1
            while self.peek() in ("E", "I", "F", "A", "B", "C", "D"):
                # E/I/F are __ptr64/__restrict; A-D are cv-qualifiers.
                self.i += 1
            return self.parse_type() + " *"
        if ch in ("A", "R"):
            # Reference / rvalue reference prefix, followed by cv letters.
            self.i += 1
            while self.peek() in ("E", "I", "F", "A", "B", "C", "D"):
                self.i += 1
            suffix = " &" if ch == "A" else " &&"
            return self.parse_type() + suffix
        if ch == "Q":
            # Array type: Q + dimension/cv codes + element type; rare in RTTI.
            self.i += 1
            while self.peek() and self.peek() in "0123456789ABCDEF":
                self.i += 1
            return self.parse_type() + "[]"
        if ch == "_" and self.peek(1) in PRIMITIVE_TYPES.get("_" + self.peek(1), ""):
            code = self.take(2)
            if code in PRIMITIVE_TYPES:
                return PRIMITIVE_TYPES[code]
            raise DemangleError("unsupported extended primitive %r" % code)
        if ch in PRIMITIVE_TYPES:
            self.i += 1
            return PRIMITIVE_TYPES[ch]
        raise DemangleError("unsupported type code %r at %d" % (ch, self.i))


def decode_type_name(mangled: str) -> Tuple[str, str, bool]:
    """Return ``(kind, display_name, decoded)`` for a mangled type name."""
    try:
        kind, name = TypeNameDemangler(mangled).decode()
        return kind, name, True
    except DemangleError:
        kind = KIND_BY_CODE.get(mangled[3:4], "unknown") if mangled.startswith(".?A") else "unknown"
        return kind, mangled, False


# ---------------------------------------------------------------------------
# PE32 image reader
# ---------------------------------------------------------------------------


class Section:
    __slots__ = (
        "index",
        "name",
        "rva",
        "virtual_size",
        "raw_offset",
        "raw_size",
        "characteristics",
    )

    def __init__(
        self,
        index: int,
        name: str,
        rva: int,
        virtual_size: int,
        raw_offset: int,
        raw_size: int,
        characteristics: int,
    ) -> None:
        self.index = index
        self.name = name
        self.rva = rva
        self.virtual_size = virtual_size
        self.raw_offset = raw_offset
        self.raw_size = raw_size
        self.characteristics = characteristics

    @property
    def executable(self) -> bool:
        return bool(self.characteristics & IMAGE_SCN_MEM_EXECUTE)

    @property
    def discardable(self) -> bool:
        return bool(self.characteristics & IMAGE_SCN_MEM_DISCARDABLE)

    @property
    def mapped_size(self) -> int:
        # RVAs up to the virtual size are mapped.  When the virtual size is
        # zero, fall back to the raw size.
        return self.virtual_size if self.virtual_size else self.raw_size

    def contains_rva(self, rva: int) -> bool:
        return self.rva <= rva < self.rva + self.mapped_size

    def contains_raw_rva(self, rva: int) -> bool:
        return self.rva <= rva < self.rva + self.raw_size

    def to_dict(self) -> Dict[str, Any]:
        return {
            "name": self.name,
            "rva": hx(self.rva),
            "virtual_size": hx(self.virtual_size),
            "raw_offset": hx(self.raw_offset),
            "raw_size": hx(self.raw_size),
            "executable": self.executable,
        }


class PEImage:
    """Minimal read-only PE32 (32-bit) parser sufficient for RTTI analysis."""

    def __init__(self, path: str, data: bytes) -> None:
        self.path = path
        self.data = data
        self.file_size = len(data)
        self.sha256 = hashlib.sha256(data).hexdigest()

        if len(data) < 0x40 or data[:2] != b"MZ":
            raise RttiError("%s: not an MZ executable" % path)
        self.pe_offset = struct.unpack_from("<I", data, 0x3C)[0]
        if self.pe_offset + 24 > len(data) or data[self.pe_offset:self.pe_offset + 4] != b"PE\0\0":
            raise RttiError("%s: missing PE signature" % path)

        coff = self.pe_offset + 4
        (
            self.machine,
            self.number_of_sections,
            _timestamp,
            _symbol_table,
            _symbol_count,
            self.optional_header_size,
            self.characteristics,
        ) = struct.unpack_from("<HHIIIHH", data, coff)

        self.optional_header_offset = coff + 20
        if self.optional_header_offset + self.optional_header_size > len(data):
            raise RttiError("%s: truncated optional header" % path)
        self.magic = struct.unpack_from("<H", data, self.optional_header_offset)[0]
        if self.magic != 0x10B:
            what = "PE32+" if self.magic == 0x20B else "unknown optional header magic %#x" % self.magic
            raise RttiError("%s: only PE32 (32-bit x86 MSVC RTTI) images are supported, got %s" % (path, what))

        oh = self.optional_header_offset
        if self.optional_header_size < 96:
            raise RttiError("%s: optional header too small" % path)
        self.image_base = struct.unpack_from("<I", data, oh + 28)[0]
        self.address_of_entry_point = struct.unpack_from("<I", data, oh + 16)[0]
        self.section_alignment = struct.unpack_from("<I", data, oh + 32)[0]
        self.file_alignment = struct.unpack_from("<I", data, oh + 36)[0]
        self.size_of_image = struct.unpack_from("<I", data, oh + 56)[0]
        self.size_of_headers = struct.unpack_from("<I", data, oh + 60)[0]
        self.number_of_rva_and_sizes = struct.unpack_from("<I", data, oh + 92)[0]

        self.data_directories: List[Tuple[int, int]] = []
        for idx in range(min(self.number_of_rva_and_sizes, 16)):
            off = oh + 96 + idx * 8
            if off + 8 > oh + self.optional_header_size:
                break
            self.data_directories.append(struct.unpack_from("<II", data, off))
        self.relocation_directory = self.data_directories[5] if len(self.data_directories) > 5 else (0, 0)

        sec_table = oh + self.optional_header_size
        if sec_table + self.number_of_sections * 40 > len(data):
            raise RttiError("%s: truncated section table" % path)
        self.sections: List[Section] = []
        for idx in range(self.number_of_sections):
            off = sec_table + idx * 40
            raw_name = data[off:off + 8]
            name = raw_name.split(b"\0", 1)[0].decode("ascii", "replace")
            vsize, rva, rsize, roff = struct.unpack_from("<IIII", data, off + 8)
            chars = struct.unpack_from("<I", data, off + 36)[0]
            self.sections.append(Section(idx, name, rva, vsize, roff, rsize, chars))
        if not self.sections:
            raise RttiError("%s: image has no sections" % path)

        self._validate_sections()

    def _validate_sections(self) -> None:
        for sec in self.sections:
            if sec.raw_size and sec.raw_offset + sec.raw_size > self.file_size:
                raise RttiError(
                    "%s: section %s raw data extends past end of file" % (self.path, sec.name)
                )

    # -- raw access ------------------------------------------------------
    def raw_bytes(self, sec: Section) -> bytes:
        return self.data[sec.raw_offset:sec.raw_offset + sec.raw_size]

    def section_for_rva(self, rva: int) -> Optional[Section]:
        for sec in self.sections:
            if sec.contains_rva(rva):
                return sec
        return None

    def section_for_raw_rva(self, rva: int) -> Optional[Section]:
        for sec in self.sections:
            if sec.contains_raw_rva(rva):
                return sec
        return None

    def executable_section_for_rva(self, rva: int) -> Optional[Section]:
        sec = self.section_for_rva(rva)
        if sec is not None and sec.executable:
            return sec
        return None

    def rva_to_offset(self, rva: int) -> Optional[int]:
        sec = self.section_for_raw_rva(rva)
        if sec is not None:
            return sec.raw_offset + (rva - sec.rva)
        if rva < self.size_of_headers and rva < self.file_size:
            # Header bytes are mapped verbatim at RVA 0.
            return rva
        return None

    def read_bytes(self, rva: int, size: int) -> bytes:
        offset = self.rva_to_offset(rva)
        if offset is None or size < 0 or offset + size > self.file_size:
            raise RttiError("unreadable RVA range %s+%d" % (hx(rva), size))
        sec = self.section_for_raw_rva(rva)
        if sec is not None and (rva - sec.rva) + size > sec.raw_size:
            raise RttiError("RVA range %s+%d crosses raw section end" % (hx(rva), size))
        return self.data[offset:offset + size]

    def read_u32(self, rva: int) -> int:
        return struct.unpack("<I", self.read_bytes(rva, 4))[0]

    def read_u32s(self, rva: int, count: int) -> Tuple[int, ...]:
        if count <= 0:
            return ()
        return struct.unpack("<%dI" % count, self.read_bytes(rva, 4 * count))

    def read_cstr(self, rva: int, max_len: int = MAX_TYPE_NAME) -> Optional[str]:
        offset = self.rva_to_offset(rva)
        if offset is None:
            return None
        sec = self.section_for_raw_rva(rva)
        if sec is None:
            return None
        limit = min(offset + max_len, sec.raw_offset + sec.raw_size, self.file_size)
        end = self.data.find(b"\0", offset, limit)
        if end < 0:
            return None
        raw = self.data[offset:end]
        try:
            return raw.decode("ascii")
        except UnicodeDecodeError:
            return None

    def read_va(self, rva: int) -> Optional[int]:
        """Read a dword that stores an address and return the target RVA.

        On-disk x86 MSVC images store preferred-base virtual addresses in RTTI
        structures and vtable pointers (with base relocations if the image is
        relocatable).  Image-relative values are accepted as a fallback so the
        reader also works on images/dumps where pointers were rebased to RVAs.
        """
        try:
            value = self.read_u32(rva)
        except RttiError:
            return None
        return self.va_to_rva(value)

    def va_to_rva(self, value: int) -> Optional[int]:
        if self.image_base <= value < self.image_base + self.size_of_image:
            return value - self.image_base
        if 0 < value < self.size_of_image:
            return value
        return None

    def rva_to_va(self, rva: int) -> int:
        return self.image_base + rva

    # -- section classes -------------------------------------------------
    def data_sections(self) -> List[Section]:
        """Non-executable, non-discardable sections with file-backed bytes."""
        return [
            sec
            for sec in self.sections
            if not sec.executable and not sec.discardable and sec.raw_size > 0
        ]

    def executable_sections(self) -> List[Section]:
        return [sec for sec in self.sections if sec.executable]

    def is_readable_data_rva(self, rva: int) -> bool:
        sec = self.section_for_raw_rva(rva)
        return sec is not None and not sec.executable and not sec.discardable

    def section_dict(self) -> Dict[str, Any]:
        return {
            "path": self.path,
            "sha256": self.sha256,
            "size_bytes": self.file_size,
            "machine": "x86" if self.machine == 0x14C else hx(self.machine),
            "format": "PE32",
            "image_base": hx(self.image_base),
            "size_of_image": hx(self.size_of_image),
            "entry_point_rva": hx(self.address_of_entry_point),
            "has_base_relocations": bool(self.relocation_directory[0] and self.relocation_directory[1]),
            "sections": [sec.to_dict() for sec in self.sections],
        }


# ---------------------------------------------------------------------------
# RTTI structures
# ---------------------------------------------------------------------------

TYPE_DESCRIPTOR_NAME_RE = re.compile(r"^\.\?A[VUTW][\x20-\x7e]*$")


class TypeDescriptor:
    __slots__ = ("rva", "mangled", "kind", "name", "name_decoded")

    def __init__(self, rva: int, mangled: str) -> None:
        self.rva = rva
        self.mangled = mangled
        self.kind, self.name, self.name_decoded = decode_type_name(mangled)

    def to_ref(self) -> Dict[str, Any]:
        return {
            "name": self.name,
            "mangled": self.mangled,
            "type_descriptor_rva": hx(self.rva),
        }


class BaseClassDescriptor:
    __slots__ = (
        "rva",
        "td_rva",
        "mangled",
        "name",
        "num_contained_bases",
        "mdisp",
        "pdisp",
        "vdisp",
        "attributes",
        "class_hierarchy_rva",
    )

    def __init__(self, **kwargs: Any) -> None:
        for key in self.__slots__:
            setattr(self, key, kwargs[key])

    def to_dict(self, index: int) -> Dict[str, Any]:
        return {
            "index": index,
            "name": self.name,
            "mangled": self.mangled,
            "type_descriptor_rva": hx(self.td_rva),
            "base_class_descriptor_rva": hx(self.rva),
            "mdisp": self.mdisp,
            "pdisp": self.pdisp,
            "vdisp": self.vdisp,
            "is_virtual_base": self.pdisp != -1,
            "num_contained_bases": self.num_contained_bases,
            "attributes": self.attributes,
            "class_hierarchy_rva": hx(self.class_hierarchy_rva),
        }


class ClassHierarchy:
    __slots__ = (
        "rva",
        "signature",
        "attributes",
        "num_base_classes",
        "base_class_array_rva",
        "base_classes",
    )

    def __init__(self, **kwargs: Any) -> None:
        for key in self.__slots__:
            setattr(self, key, kwargs[key])


class CompleteObjectLocator:
    __slots__ = (
        "rva",
        "signature",
        "offset",
        "cd_offset",
        "td_rva",
        "chd_rva",
        "self_rva",
        "hierarchy",
        "col_pointer_refs",
        "vtables",
    )

    def __init__(self, **kwargs: Any) -> None:
        for key in self.__slots__:
            setattr(self, key, kwargs[key])


def find_type_info_vftable(pe: PEImage) -> Tuple[int, int]:
    """Locate the ``??_7type_info@@6B@`` vftable and its TypeDescriptor.

    Returns ``(vftable_rva, type_info_td_rva)``.
    """
    candidates: List[Tuple[int, int]] = []
    needle = b".?AVtype_info@@\x00"
    for sec in pe.data_sections():
        data = pe.raw_bytes(sec)
        pos = 0
        while True:
            idx = data.find(needle, pos)
            if idx < 0:
                break
            pos = idx + 1
            name_rva = sec.rva + idx
            if name_rva < 8:
                continue
            td_rva = name_rva - 8
            if td_rva - sec.rva < 0 or td_rva - sec.rva + 12 > sec.raw_size:
                continue
            try:
                if pe.read_u32(td_rva + 4) != 0:
                    continue
                vftable_va = pe.read_u32(td_rva)
            except RttiError:
                continue
            vftable_rva = pe.va_to_rva(vftable_va)
            if vftable_rva is None:
                continue
            target_sec = pe.section_for_raw_rva(vftable_rva)
            if target_sec is None or target_sec.executable:
                continue
            candidates.append((vftable_rva, td_rva))

    if not candidates:
        raise RttiError(
            "%s: MSVC RTTI not found (no valid .?AVtype_info@@ TypeDescriptor)" % pe.path
        )

    # Deduplicate and prefer the vftable referenced most often as a TypeDescriptor.
    unique = sorted(set(candidates))
    best: Optional[Tuple[int, int, int]] = None
    for vftable_rva, td_rva in unique:
        pattern = struct.pack("<I", pe.rva_to_va(vftable_rva))
        refs = 0
        for sec in pe.data_sections():
            refs += pe.raw_bytes(sec).count(pattern)
        score = (refs, -td_rva)
        if best is None or score > (best[0], -best[1]):
            best = (refs, td_rva, vftable_rva)
    assert best is not None
    return best[2], best[1]


def scan_type_descriptors(pe: PEImage, type_info_vftable_rva: int) -> Dict[int, TypeDescriptor]:
    """Enumerate TypeDescriptor records by their shared type_info vftable pointer."""
    pattern = struct.pack("<I", pe.rva_to_va(type_info_vftable_rva))
    tds: Dict[int, TypeDescriptor] = {}
    for sec in pe.data_sections():
        data = pe.raw_bytes(sec)
        pos = 0
        while True:
            idx = data.find(pattern, pos)
            if idx < 0:
                break
            pos = idx + 1
            if idx % MAX_RECORD_ALIGNMENT:
                continue
            td_rva = sec.rva + idx
            if idx + 12 > sec.raw_size:
                continue
            try:
                spare = pe.read_u32(td_rva + 4)
            except RttiError:
                continue
            if spare != 0:
                continue
            mangled = pe.read_cstr(td_rva + 8)
            if not mangled or not TYPE_DESCRIPTOR_NAME_RE.match(mangled):
                continue
            tds.setdefault(td_rva, TypeDescriptor(td_rva, mangled))
    if not tds:
        raise RttiError("%s: no TypeDescriptor records found" % pe.path)
    return tds


def validate_base_class_hierarchy(
    pe: PEImage,
    chd_rva: Optional[int],
    expected_td_rva: int,
    tds: Dict[int, TypeDescriptor],
) -> None:
    """Validate the ClassHierarchyDescriptor referenced by a base class.

    A BaseClassDescriptor's ``pClassHierarchyDescriptor`` points at the base
    class's own hierarchy, not at the hierarchy of the derived class that
    contains the descriptor.  Check the referenced header and the first base
    entry (which must name the BCD's own type) without recursing through the
    whole hierarchy graph.
    """
    if chd_rva is None or not pe.is_readable_data_rva(chd_rva) or chd_rva % 4:
        raise RttiError("base class hierarchy outside readable data")
    sig, attrs, num, bca_va = pe.read_u32s(chd_rva, 4)
    if sig != 0:
        raise RttiError("bad base class hierarchy signature")
    if attrs & ~0x7:
        raise RttiError("implausible base class hierarchy attributes")
    if num < 1 or num > MAX_BASE_CLASSES:
        raise RttiError("implausible base class hierarchy count")
    bca_rva = pe.va_to_rva(bca_va)
    if bca_rva is None or not pe.is_readable_data_rva(bca_rva) or bca_rva % 4:
        raise RttiError("base class array outside readable data")
    first_bcd_rva = pe.va_to_rva(pe.read_u32s(bca_rva, 1)[0])
    if (
        first_bcd_rva is None
        or not pe.is_readable_data_rva(first_bcd_rva)
        or first_bcd_rva % 4
    ):
        raise RttiError("base class descriptor outside readable data")
    first_td_rva = pe.va_to_rva(pe.read_u32s(first_bcd_rva, 1)[0])
    if first_td_rva not in tds:
        raise RttiError("base class hierarchy references unknown type")
    if first_td_rva != expected_td_rva:
        raise RttiError("base class hierarchy does not start with its own type")


def parse_class_hierarchy(
    pe: PEImage, chd_rva: int, tds: Dict[int, TypeDescriptor]
) -> ClassHierarchy:
    """Parse and validate a ClassHierarchyDescriptor plus its base classes."""
    if not pe.is_readable_data_rva(chd_rva) or chd_rva % 4:
        raise RttiError("class hierarchy outside readable data")
    sig, attrs, num, bca_va = pe.read_u32s(chd_rva, 4)
    if sig != 0:
        raise RttiError("bad class hierarchy signature")
    if attrs & ~0x7:
        raise RttiError("implausible class hierarchy attributes")
    if num < 1 or num > MAX_BASE_CLASSES:
        raise RttiError("implausible base class count")
    bca_rva = pe.va_to_rva(bca_va)
    if bca_rva is None or not pe.is_readable_data_rva(bca_rva) or bca_rva % 4:
        raise RttiError("base class array outside readable data")
    try:
        entries = pe.read_u32s(bca_rva, num)
    except RttiError as exc:
        raise RttiError("base class array truncated: %s" % exc)

    base_classes: List[BaseClassDescriptor] = []
    for entry in entries:
        bcd_rva = pe.va_to_rva(entry)
        if bcd_rva is None or not pe.is_readable_data_rva(bcd_rva) or bcd_rva % 4:
            raise RttiError("base class descriptor outside readable data")
        ptd_va, ncb, mdisp, pdisp, vdisp, battrs, pchd_va = pe.read_u32s(bcd_rva, 7)
        td_rva = pe.va_to_rva(ptd_va)
        if td_rva not in tds:
            raise RttiError("base class descriptor references unknown type")
        chd_ref = pe.va_to_rva(pchd_va)
        validate_base_class_hierarchy(pe, chd_ref, td_rva, tds)
        if ncb > num:
            raise RttiError("implausible contained-base count")
        if battrs > 0xFF:
            raise RttiError("implausible base class attributes")
        mdisp_i, pdisp_i, vdisp_i = s32(mdisp), s32(pdisp), s32(vdisp)
        if abs(mdisp_i) > 0x1000000 or abs(pdisp_i) > 0x1000000 or abs(vdisp_i) > 0x1000000:
            raise RttiError("implausible PMD displacement")
        td = tds[td_rva]
        base_classes.append(
            BaseClassDescriptor(
                rva=bcd_rva,
                td_rva=td_rva,
                mangled=td.mangled,
                name=td.name,
                num_contained_bases=ncb,
                mdisp=mdisp_i,
                pdisp=pdisp_i,
                vdisp=vdisp_i,
                attributes=battrs,
                class_hierarchy_rva=chd_ref,
            )
        )

    return ClassHierarchy(
        rva=chd_rva,
        signature=sig,
        attributes=attrs,
        num_base_classes=num,
        base_class_array_rva=bca_rva,
        base_classes=base_classes,
    )


def scan_complete_object_locators(
    pe: PEImage, tds: Dict[int, TypeDescriptor]
) -> Tuple[List[CompleteObjectLocator], Dict[str, int]]:
    """Find validated RTTICompleteObjectLocator records in non-executable data."""
    stats = {
        "col_candidates_with_supported_signature": 0,
        "col_rejected_type_descriptor": 0,
        "col_rejected_hierarchy": 0,
        "col_rejected_self_pointer": 0,
        "col_rejected_first_base": 0,
    }
    col_rvas = set()
    col_list: List[CompleteObjectLocator] = []
    for sec in pe.data_sections():
        data = pe.raw_bytes(sec)
        # Iterate 4-byte aligned offsets.  The final 20 bytes are handled below.
        limit = len(data) - 20
        for idx in range(0, limit + 1, 4):
            sig, offset, cd_offset, ptd_va, pchd_va = struct.unpack_from("<IIIII", data, idx)
            if sig not in (0, 1):
                continue
            if offset > 0x10000000 or cd_offset > 0x10000000:
                continue
            stats["col_candidates_with_supported_signature"] += 1
            col_rva = sec.rva + idx
            td_rva = pe.va_to_rva(ptd_va)
            if td_rva not in tds:
                stats["col_rejected_type_descriptor"] += 1
                continue
            chd_rva = pe.va_to_rva(pchd_va)
            if chd_rva is None:
                stats["col_rejected_hierarchy"] += 1
                continue
            try:
                hierarchy = parse_class_hierarchy(pe, chd_rva, tds)
            except RttiError:
                stats["col_rejected_hierarchy"] += 1
                continue
            self_rva: Optional[int] = None
            if sig == 1:
                if idx + 24 > len(data):
                    stats["col_rejected_self_pointer"] += 1
                    continue
                pself_va = struct.unpack_from("<I", data, idx + 20)[0]
                self_rva = pe.va_to_rva(pself_va)
                if self_rva != col_rva:
                    stats["col_rejected_self_pointer"] += 1
                    continue
            # MSVC emits the class itself as the first entry of the base class
            # array; this cross-check rejects coincidental data matches.
            if hierarchy.base_classes[0].td_rva != td_rva:
                stats["col_rejected_first_base"] += 1
                continue
            if col_rva in col_rvas:
                continue
            col_rvas.add(col_rva)
            col_list.append(
                CompleteObjectLocator(
                    rva=col_rva,
                    signature=sig,
                    offset=offset,
                    cd_offset=cd_offset,
                    td_rva=td_rva,
                    chd_rva=chd_rva,
                    self_rva=self_rva,
                    hierarchy=hierarchy,
                    col_pointer_refs=[],
                    vtables=[],
                )
            )
    col_list.sort(key=lambda c: c.rva)
    return col_list, stats


def scan_vtables(
    pe: PEImage, col_list: List[CompleteObjectLocator]
) -> Dict[str, int]:
    """Find vtables by locating dwords equal to validated COL addresses.

    The vtable address is the first virtual method slot; the COL pointer lives
    at ``vtable_rva - 4``.  Slots are collected while they resolve into
    executable sections.
    """
    stats = {
        "col_pointer_references_total": 0,
        "col_pointer_references_self": 0,
        "col_pointer_references_not_vtable": 0,
        "vtable_candidate_slots_non_executable_stop": 0,
    }
    col_by_va: Dict[int, CompleteObjectLocator] = {
        pe.rva_to_va(col.rva): col for col in col_list
    }
    col_ptr_slots: Dict[int, List[int]] = {col.rva: [] for col in col_list}

    # Build a map COL VA -> list of data locations containing that dword.
    for sec in pe.data_sections():
        data = pe.raw_bytes(sec)
        for idx in range(0, len(data) - 3, 4):
            value = struct.unpack_from("<I", data, idx)[0]
            col = col_by_va.get(value)
            if col is not None:
                col_ptr_slots[col.rva].append(sec.rva + idx)

    for col in col_list:
        for slot_rva in col_ptr_slots[col.rva]:
            stats["col_pointer_references_total"] += 1
            # The pSelf field of signature-1 locators points at the locator
            # itself and is not a vtable reference.
            if col.rva <= slot_rva < col.rva + 24:
                stats["col_pointer_references_self"] += 1
                continue
            vtable_rva = slot_rva + 4
            sec = pe.section_for_raw_rva(vtable_rva)
            if sec is None or sec.executable:
                stats["col_pointer_references_not_vtable"] += 1
                continue
            methods: List[Dict[str, int]] = []
            slot = 0
            while slot < MAX_VTABLE_SLOTS:
                entry_rva = vtable_rva + 4 * slot
                if not sec.contains_raw_rva(entry_rva):
                    break
                try:
                    value = pe.read_u32(entry_rva)
                except RttiError:
                    break
                method_rva = pe.va_to_rva(value)
                method_sec = (
                    pe.executable_section_for_rva(method_rva)
                    if method_rva is not None
                    else None
                )
                if method_sec is None:
                    if slot > 0:
                        stats["vtable_candidate_slots_non_executable_stop"] += 1
                    break
                methods.append(
                    {
                        "slot": slot,
                        "rva": method_rva,
                        "section": method_sec.index,
                    }
                )
                slot += 1
            if not methods:
                stats["col_pointer_references_not_vtable"] += 1
                continue
            col.col_pointer_refs.append(slot_rva)
            col.vtables.append(
                {
                    "col_pointer_rva": slot_rva,
                    "vtable_rva": vtable_rva,
                    "section": sec.name,
                    "methods": methods,
                }
            )
    return stats


# ---------------------------------------------------------------------------
# Inventory assembly
# ---------------------------------------------------------------------------


def build_inventory(pe: PEImage) -> Dict[str, Any]:
    type_info_vftable_rva, type_info_td_rva = find_type_info_vftable(pe)
    tds = scan_type_descriptors(pe, type_info_vftable_rva)
    col_list, col_stats = scan_complete_object_locators(pe, tds)
    vtable_stats = scan_vtables(pe, col_list)

    cols_by_td: Dict[int, List[CompleteObjectLocator]] = {rva: [] for rva in tds}
    for col in col_list:
        cols_by_td[col.td_rva].append(col)

    # ---- validation / cross-check counters -----------------------------
    method_slots_total = 0
    method_slots_executable = 0
    method_rvas = set()
    vtable_count = 0
    vtable_sections_ok = 0
    methods_per_section: Dict[str, int] = {}

    for col in col_list:
        for vt in col.vtables:
            vtable_count += 1
            vt_rva = vt["vtable_rva"]
            vt_sec = pe.section_for_raw_rva(vt_rva)
            if vt_sec is not None and not vt_sec.executable and not vt_sec.discardable:
                vtable_sections_ok += 1
            for method in vt["methods"]:
                method_slots_total += 1
                rva = method["rva"]
                method_rvas.add(rva)
                msec = pe.executable_section_for_rva(rva)
                if msec is not None:
                    method_slots_executable += 1
                    methods_per_section[msec.name] = methods_per_section.get(msec.name, 0) + 1

    # ---- per-type records ----------------------------------------------
    types_out: List[Dict[str, Any]] = []
    vtables_flat: List[Dict[str, Any]] = []

    for td_rva in sorted(
        tds, key=lambda r: (tds[r].name, tds[r].mangled, r)
    ):
        td = tds[td_rva]
        cols = cols_by_td.get(td_rva, [])
        locators_out: List[Dict[str, Any]] = []
        for col in cols:
            hierarchy = col.hierarchy
            vtables_out: List[Dict[str, Any]] = []
            for vt in col.vtables:
                methods = vt["methods"]
                vtable_obj = {
                    "col_pointer_rva": hx(vt["col_pointer_rva"]),
                    "vtable_rva": hx(vt["vtable_rva"]),
                    "section": vt["section"],
                    "slot_count": len(methods),
                    "methods": [hx(m["rva"]) for m in methods],
                    "method_sections": [pe.sections[m["section"]].name for m in methods],
                }
                vtables_out.append(vtable_obj)
                vtables_flat.append(
                    {
                        "type": td.name,
                        "mangled": td.mangled,
                        "type_descriptor_rva": hx(td_rva),
                        "col_rva": hx(col.rva),
                        "vtable_offset": col.offset,
                        "col_pointer_rva": hx(vt["col_pointer_rva"]),
                        "vtable_rva": hx(vt["vtable_rva"]),
                        "section": vt["section"],
                        "slot_count": len(methods),
                        "methods": [hx(m["rva"]) for m in methods],
                        "method_sections": [pe.sections[m["section"]].name for m in methods],
                    }
                )
            locators_out.append(
                {
                    "col_rva": hx(col.rva),
                    "signature": col.signature,
                    "offset": col.offset,
                    "cd_offset": col.cd_offset,
                    "self_rva": hx(col.self_rva),
                    "class_hierarchy_rva": hx(col.chd_rva),
                    "attributes": hierarchy.attributes,
                    "multiple_inheritance": bool(hierarchy.attributes & 0x1),
                    "virtual_inheritance": bool(hierarchy.attributes & 0x2),
                    "ambiguous_base_classes": bool(hierarchy.attributes & 0x4),
                    "num_base_classes": hierarchy.num_base_classes,
                    "base_class_array_rva": hx(hierarchy.base_class_array_rva),
                    "base_classes": [
                        bcd.to_dict(i) for i, bcd in enumerate(hierarchy.base_classes)
                    ],
                    "has_vtable": bool(vtables_out),
                    "vtables": vtables_out,
                }
            )
        types_out.append(
            {
                "name": td.name,
                "mangled": td.mangled,
                "kind": td.kind,
                "name_decoded": td.name_decoded,
                "type_descriptor_rva": hx(td_rva),
                "has_locator": bool(locators_out),
                "has_vtable": any(loc["has_vtable"] for loc in locators_out),
                "locators": locators_out,
            }
        )

    vtables_flat.sort(key=lambda v: (v["type"], v["mangled"], int(v["vtable_rva"], 16)))

    types_with_vtable = sum(1 for t in types_out if t["has_vtable"])
    types_without_vtable = len(types_out) - types_with_vtable
    types_with_locator = sum(1 for t in types_out if t["has_locator"])
    types_without_locator = len(types_out) - types_with_locator
    types_decoded = sum(1 for t in types_out if t["name_decoded"])
    types_fallback = len(types_out) - types_decoded
    col_with_vtable = sum(1 for c in col_list if c.vtables)
    col_without_vtable = len(col_list) - col_with_vtable
    class_hierarchy_count = len({c.chd_rva for c in col_list})
    base_class_descriptor_count = sum(
        c.hierarchy.num_base_classes for c in col_list
    )
    base_entry_tds = set()
    for col in col_list:
        for bcd in col.hierarchy.base_classes:
            base_entry_tds.add(bcd.td_rva)
    unique_virtual_method_rvas = len(method_rvas)

    all_methods_executable = method_slots_total == method_slots_executable
    all_vtable_sections_ok = vtable_sections_ok == vtable_count

    summary = {
        "types_total": len(types_out),
        "types_with_locator": types_with_locator,
        "types_without_locator": types_without_locator,
        "types_with_vtable": types_with_vtable,
        "types_without_vtable": types_without_vtable,
        "type_names_decoded": types_decoded,
        "type_names_fallback": types_fallback,
        "complete_object_locators": len(col_list),
        "locators_with_vtable": col_with_vtable,
        "locators_without_vtable": col_without_vtable,
        "class_hierarchy_descriptors": class_hierarchy_count,
        "base_class_descriptor_entries": base_class_descriptor_count,
        "distinct_base_types_referenced": len(base_entry_tds),
        "vtables": vtable_count,
        "virtual_method_slots": method_slots_total,
        "unique_virtual_method_rvas": unique_virtual_method_rvas,
        "method_slots_in_executable_sections": method_slots_executable,
        "method_slots_not_executable": method_slots_total - method_slots_executable,
        "method_slots_by_section": {
            name: methods_per_section[name] for name in sorted(methods_per_section)
        },
        "vtables_in_data_sections": vtable_sections_ok,
        "type_info_vftable_rva": hx(type_info_vftable_rva),
        "type_info_type_descriptor_rva": hx(type_info_td_rva),
        "col_scan_filter": {
            k: col_stats[k] for k in sorted(col_stats)
        },
        "vtable_scan_filter": {
            k: vtable_stats[k] for k in sorted(vtable_stats)
        },
    }

    checks = {
        "all_method_slots_executable": all_methods_executable,
        "all_vtables_in_data_sections": all_vtable_sections_ok,
        "method_slots_total": method_slots_total,
        "method_slots_executable": method_slots_executable,
        "method_slots_non_executable": method_slots_total - method_slots_executable,
        "vtable_sections_valid": vtable_sections_ok,
        "every_locator_has_hierarchy": len(col_list) == sum(
            1 for c in col_list if c.hierarchy.num_base_classes >= 1
        ),
        "pointer_encoding": "preferred-base VA on disk (32-bit x86 MSVC RTTI); RVAs emitted",
    }

    inventory: Dict[str, Any] = {
        "schema": SCHEMA,
        "generator": {
            "name": TOOL_NAME,
            "version": TOOL_VERSION,
        },
        "binary": pe.section_dict(),
        "summary": summary,
        "checks": checks,
        "types": types_out,
        "vtables": vtables_flat,
    }
    return inventory


# ---------------------------------------------------------------------------
# CLI
# ---------------------------------------------------------------------------


def print_summary(inventory: Dict[str, Any], stream: Any) -> None:
    binary = inventory["binary"]
    s = inventory["summary"]
    checks = inventory["checks"]
    exec_sections = [sec["name"] for sec in binary["sections"] if sec["executable"]]
    print("rtti.py %s: %s (%s, image base %s, sha256 %s)" % (
        TOOL_VERSION, binary["path"], binary["machine"], binary["image_base"],
        binary["sha256"][:16],
    ), file=stream)
    print(
        "  types: %d total, %d with vtable, %d locator-only, %d without locator; "
        "names decoded %d, fallback %d"
        % (
            s["types_total"], s["types_with_vtable"],
            s["types_with_locator"] - s["types_with_vtable"],
            s["types_without_locator"],
            s["type_names_decoded"], s["type_names_fallback"],
        ),
        file=stream,
    )
    print(
        "  locators: %d (%d with vtable, %d without); hierarchies: %d; base entries: %d"
        % (
            s["complete_object_locators"], s["locators_with_vtable"],
            s["locators_without_vtable"], s["class_hierarchy_descriptors"],
            s["base_class_descriptor_entries"],
        ),
        file=stream,
    )
    print(
        "  vtables: %d; virtual method slots: %d (%d unique RVAs); "
        "in executable sections: %d/%d"
        % (
            s["vtables"], s["virtual_method_slots"], s["unique_virtual_method_rvas"],
            s["method_slots_in_executable_sections"], s["virtual_method_slots"],
        ),
        file=stream,
    )
    print(
        "  executable sections: %s; checks: methods=%s vtables=%s"
        % (
            ", ".join(exec_sections) if exec_sections else "(none)",
            "PASS" if checks["all_method_slots_executable"] else "FAIL",
            "PASS" if checks["all_vtables_in_data_sections"] else "FAIL",
        ),
        file=stream,
    )


def parse_args(argv: Optional[List[str]] = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        prog="rtti.py",
        description=(
            "Offline MSVC RTTI/vtable inventory for 32-bit PE images. "
            "Writes JSON to stdout and a summary to stderr."
        ),
    )
    parser.add_argument("binary", help="path to PE32 image (e.g. Spintires/SpinTires.exe)")
    parser.add_argument(
        "-o", "--output", metavar="PATH",
        help="write JSON to PATH instead of stdout",
    )
    parser.add_argument(
        "--compact", action="store_true",
        help="emit compact single-line JSON (default: indented by 2 spaces)",
    )
    parser.add_argument(
        "--indent", type=int, default=2, metavar="N",
        help="indentation width for JSON output (default: 2; ignored with --compact)",
    )
    parser.add_argument(
        "-q", "--quiet", action="store_true",
        help="suppress the human-readable summary on stderr",
    )
    return parser.parse_args(argv)


def main(argv: Optional[List[str]] = None) -> int:
    args = parse_args(argv)
    try:
        with open(args.binary, "rb") as fh:
            data = fh.read()
    except OSError as exc:
        print("rtti.py: error: cannot read %s: %s" % (args.binary, exc), file=sys.stderr)
        return 2

    try:
        pe = PEImage(args.binary, data)
        inventory = build_inventory(pe)
    except RttiError as exc:
        print("rtti.py: error: %s" % exc, file=sys.stderr)
        return 1

    if args.compact:
        text = json.dumps(inventory, separators=(",", ":"), ensure_ascii=True)
    else:
        text = json.dumps(inventory, indent=max(0, args.indent), ensure_ascii=True)
    text += "\n"

    if args.output:
        try:
            with open(args.output, "w", encoding="utf-8", newline="\n") as fh:
                fh.write(text)
        except OSError as exc:
            print("rtti.py: error: cannot write %s: %s" % (args.output, exc), file=sys.stderr)
            return 2
    else:
        sys.stdout.write(text)
        sys.stdout.flush()

    if not args.quiet:
        print_summary(inventory, sys.stderr)

    checks = inventory["checks"]
    if not (checks["all_method_slots_executable"] and checks["all_vtables_in_data_sections"]):
        print("rtti.py: error: executable-section cross-check failed", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
