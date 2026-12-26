"""Read a COFF object's sections, relocations and symbols.

Stands in for lief.COFF, whose import alone took most of a tools/match.py run.
"""
import struct
from collections import namedtuple
from pathlib import Path

DIR32, REL32 = 0x06, 0x14  # IMAGE_REL_I386_*
SECREL = 0x0B              # IMAGE_REL_I386_SECREL
EXTERNAL = 2               # IMAGE_SYM_CLASS_EXTERNAL
STATIC = 3                 # IMAGE_SYM_CLASS_STATIC
NRELOC_OVFL = 0x01000000

Symbol = namedtuple("Symbol", "name value section_idx type storage_class")
Reloc = namedtuple("Reloc", "address symbol type")
# selection: how the linker treats a second copy of a COMDAT section (1 refuses it, 2 takes any); 0 otherwise
Section = namedtuple("Section", "name content relocations flags selection")
Object = namedtuple("Object", "sections symbols")


def parse(path):
    data = Path(path).read_bytes()
    _, nsecs, _, symoff, nsyms, optsize, _ = struct.unpack_from("<HHIIIHH", data)
    strtab = symoff + 18 * nsyms

    symbols, by_index, selection, i = [], {}, {}, 0
    while i < nsyms:
        raw, value, section, type_, cls, aux = struct.unpack_from("<8sIhHBB", data, symoff + 18 * i)
        if raw[:4] == b"\0\0\0\0":
            start = strtab + int.from_bytes(raw[4:], "little")
            raw = data[start:data.index(b"\0", start)]
        sym = Symbol(raw.rstrip(b"\0").decode("utf-8", "replace"), value, section, type_, cls)
        symbols.append(sym)
        by_index[i] = sym
        if aux and cls == STATIC and not value and not type_:  # a section's own symbol
            selection.setdefault(section, data[symoff + 18 * (i + 1) + 14])
        i += 1 + aux

    sections = []
    for k in range(nsecs):
        head = 20 + optsize + 40 * k
        size, ptr, rptr, _, nrel, _, flags = struct.unpack_from("<IIIIHHI", data, head + 16)
        if flags & NRELOC_OVFL and nrel == 0xffff:  # the first entry holds the real count
            nrel = struct.unpack_from("<I", data, rptr)[0] - 1
            rptr += 10
        relocs = [Reloc(at, by_index.get(s), t)
                  for at, s, t in struct.iter_unpack("<IIH", data[rptr:rptr + 10 * nrel])]
        sections.append(Section(data[head:head + 8].rstrip(b"\0").decode("utf-8", "replace"),
                                data[ptr:ptr + size] if ptr else bytes(size), relocs, flags, selection.get(k + 1, 0)))
    return Object(sections, symbols)


# --- the CodeView debug info (/Z7) --------------------------------------------
# sizes of the built-in types, by the low byte of a type index below 0x1000
PRIMITIVE = {0x08: 4, 0x10: 1, 0x11: 2, 0x12: 4, 0x13: 8, 0x20: 1, 0x21: 2, 0x22: 4, 0x23: 8, 0x30: 1, 0x31: 2,
             0x32: 4, 0x40: 4, 0x41: 8, 0x42: 10, 0x68: 1, 0x69: 1, 0x70: 1, 0x71: 2, 0x72: 2, 0x73: 2, 0x74: 4,
             0x75: 4, 0x76: 8, 0x77: 8}
REAL32, REAL64 = 0x40, 0x41
DATA_RECORDS = (0x110C, 0x110D)  # S_LDATA32, S_GDATA32


def _number(rec, at):
    """A numeric leaf of a type record: (value, where the next field starts)."""
    n = struct.unpack_from("<H", rec, at)[0]
    if n < 0x8000:
        return n, at + 2
    fmt = {0x8000: "<b", 0x8001: "<h", 0x8002: "<H", 0x8003: "<i", 0x8004: "<I", 0x8009: "<q", 0x800A: "<Q"}[n]
    return struct.unpack_from(fmt, rec, at + 2)[0], at + 2 + struct.calcsize(fmt)


def _types(sections):
    """{type index: record from its leaf kind on} and {name: size} of the complete structs."""
    records, complete = {}, {}
    for s in sections:
        if s.name != ".debug$T":
            continue
        data, at, index = s.content, 4, 0x1000
        while at + 4 <= len(data):
            n = struct.unpack_from("<H", data, at)[0]
            rec = records[index] = data[at + 2:at + 2 + n]
            leaf = struct.unpack_from("<H", rec)[0]
            if leaf in (0x1504, 0x1505, 0x1506) and not struct.unpack_from("<H", rec, 4)[0] & 0x80:
                size, name = _number(rec, 10 if leaf == 0x1506 else 18)
                complete[rec[name:rec.index(b"\0", name)]] = size
            at, index = at + 2 + n, index + 1
    return records, complete


def _type(t, records, complete):
    """(size, the float kind it is made of or None) of type index t; None if unknown."""
    if t < 0x1000:
        if t & 0x700:  # a pointer to a built-in type
            return 4, None
        size = PRIMITIVE.get(t & 0xFF)
        return size and (size, t if t in (REAL32, REAL64) else None)
    rec = records.get(t)
    if rec is None:
        return None
    leaf = struct.unpack_from("<H", rec)[0]
    if leaf in (0x1001, 0x1205):  # const/volatile, bit field
        return _type(struct.unpack_from("<I", rec, 2)[0], records, complete)
    if leaf == 0x1002:            # pointer
        # cl leaves the size field 0 in some records: a plain 32-bit pointer
        return (struct.unpack_from("<I", rec, 6)[0] >> 13) & 0x3F or 4, None
    if leaf == 0x1503:            # array
        elem = _type(struct.unpack_from("<I", rec, 2)[0], records, complete)
        return _number(rec, 10)[0], elem and elem[1]
    if leaf == 0x1507:            # enum
        return _type(struct.unpack_from("<I", rec, 6)[0], records, complete)
    if leaf in (0x1504, 0x1505, 0x1506):
        size, name = _number(rec, 10 if leaf == 0x1506 else 18)
        if struct.unpack_from("<H", rec, 4)[0] & 0x80:  # forward reference
            size = complete.get(rec[name:rec.index(b"\0", name)])
        return size and (size, None)
    return None


def data_types(obj):
    """{symbol: (size, float kind or None)} of the variables the debug info describes."""
    records, complete = _types(obj.sections)
    out = {}
    for s in obj.sections:
        if s.name != ".debug$S":
            continue
        targets = {r.address: r.symbol for r in s.relocations if r.type == SECREL}
        data, at = s.content, 4
        while at + 8 <= len(data):
            kind, length = struct.unpack_from("<II", data, at)
            at, end = at + 8, at + 8 + length
            while kind == 0xF1 and at + 4 <= end:  # the symbol records
                n, record = struct.unpack_from("<HH", data, at)
                if record in DATA_RECORDS and at + 8 in targets:
                    found = _type(struct.unpack_from("<I", data, at + 4)[0], records, complete)
                    if found:
                        out[targets[at + 8]] = found
                at += 2 + n
            at = (end + 3) & ~3
    return out
