"""One copy of what several objects have a copy of: the part of tools/exe.py that joins what src/ keeps apart.

Where src/ splits a file of the original in two, a function often only matches when its file has the other file's
static again: the variable, or a stand-in for the function. Alone every copy matches, but in an exe each file then
works with a variable of its own, or with one element of an array of the other's. The matched functions tell which copies are one thing: their operands in the
original go to one address. This makes all the objects use one of the copies; build/exe-joined.txt lists the others.
The list gets empty when the files are joined (#12). Only symbols change, no code or data is taken from the original.
"""
import struct
from collections import defaultdict

import hybrid
import match
from vc8.coff import DIR32, EXTERNAL, REL32, STATIC, parse

CODE, DATA, END = 0x401000, 0x933000, 0x2A16000


class Object:
    """An object file whose relocations can be given other symbols."""

    def __init__(self, unit, path):
        self.unit, self.path, self.data = unit, path, path.read_bytes()
        _, sections, _, self.table, self.count, skip, _ = struct.unpack_from("<HHIIIHH", self.data)
        self.strings, self.symbols, self.sites = self.table + 18 * self.count, {}, []
        parsed, at = iter(parse(path).symbols), 0
        while at < self.count:
            self.symbols[at] = next(parsed)
            at += 1 + self.data[self.table + 18 * at + 17]
        for k in range(sections):
            head = 20 + skip + 40 * k + 16
            size, content, relocs, _, n, _, flags = struct.unpack_from("<IIIIHHI", self.data, head)
            if flags & 0x01000000 and n == 0xFFFF:
                n, relocs = struct.unpack_from("<I", self.data, relocs)[0] - 1, relocs + 10
            for site in range(relocs, relocs + 10 * n, 10):
                where, symbol, kind = struct.unpack_from("<IIH", self.data, site)
                if kind in (DIR32, REL32):
                    self.sites.append((k + 1, where, symbol, kind, content + where, site))
        self.added, self.new = {}, {}  # {(name, section, value, type): index}, {site: index}
        self.renamed = {}  # {index: name}

    def symbol(self, name, section=0, value=0, kind=0):
        """The index of another external symbol: of something here, or, without a section, of something elsewhere."""
        return self.added.setdefault((name, section, value, kind), self.count + len(self.added))

    def written(self, folder):
        if not self.added and not self.renamed:
            return self.path
        out, strings = bytearray(self.data[:self.strings]), bytearray(self.data[self.strings:])
        struct.pack_into("<I", out, 12, self.count + len(self.added))
        for site, index in self.new.items():
            struct.pack_into("<I", out, site + 4, index)
        for name, section, value, kind in self.added:
            out += struct.pack("<IIIhHBB", 0, len(strings), value, section, kind, EXTERNAL, 0)
            strings += name.encode() + b"\0"
        for index, name in self.renamed.items():
            struct.pack_into("<II", out, self.table + 18 * index, 0, len(strings))
            strings += name.encode() + b"\0"
        struct.pack_into("<I", strings, 0, len(strings))
        path = folder / self.path.name
        path.write_bytes(out + strings)
        return path


def operands(build, objects):
    """{object: {symbol's index: {address in the original: [relocations]}}}, from the matched functions."""
    functions = defaultdict(list)
    for address, (tu, _, f) in build.matched.items():
        functions[tu.src, f.section_idx].append((f.value, address))
    out = {obj: defaultdict(lambda: defaultdict(list)) for obj in objects.values()}
    for src, obj in objects.items():
        for section, where, symbol, kind, content, site in obj.sites:
            start, address = max((f for f in functions[src, section] if f[0] <= where), default=(0, 0))
            if not address:
                continue
            va = address + where - start
            there, = struct.unpack("<I", build.exe.pe.get_data(va - build.exe.base, 4))
            addend, = struct.unpack_from("<I", obj.data, content)
            target = there - addend + (va + 4 if kind == REL32 else 0) & 0xFFFFFFFF
            if CODE <= target < DATA:
                target = build.exe.thunk(target)
                if target not in build.matched:
                    continue
            elif not DATA <= target < END:
                continue
            out[obj][symbol][target].append(site)
    return out


def join(built):
    """The objects of [(unit, path)], with all copies of a thing but one out of use."""
    build = hybrid.load()
    sources = {match.SRC / unit: (unit, path) for unit, path in built if (match.SRC / unit).is_file()}
    objects = {src: Object(unit, path) for src, (unit, path) in sources.items()}
    uses = operands(build, objects)
    defined = {s.name: s for obj in objects.values() for s in obj.symbols.values()
               if s.storage_class == EXTERNAL and (s.section_idx > 0 or s.value)}

    copies = defaultdict(set)  # {address: {(object or None, index or name)}}
    for obj, symbols in uses.items():
        for index, targets in symbols.items():
            s = obj.symbols[index]
            for target in targets:
                copies[target].add((None, s.name) if s.storage_class == EXTERNAL else (obj, index))
    owner = {}
    for address, (tu, _, f) in build.matched.items():
        obj = objects[tu.src]
        owner[address] = (None, f.name) if f.storage_class == EXTERNAL else (
            obj, next(i for i, s in obj.symbols.items() if s == f))

    where = {s.name: (obj, i) for obj in objects.values() for i, s in obj.symbols.items()
             if s.storage_class == EXTERNAL and s.section_idx > 0}
    sizes = {objects[tu.src]: tu.types for tu, _, _ in build.matched.values()}
    around, end = None, 0  # the last variable that is in no other: (address, object, index), and where it ends

    folder, lines = match.BUILD / "exe-joined", []
    folder.mkdir(exist_ok=True)
    for address, found in sorted(copies.items()):
        if address in owner:
            one = owner[address]
        else:
            one = min(found, key=lambda c: (c[0] is not None, c[1] not in defined if c[0] is None else c[0].unit, c[1]))
        offset = 0
        if address >= DATA:
            if address < end:
                offset, one = address - around[0], around[1:]
            elif one[0] or one[1] in where:
                around = address, *(one if one[0] else where[one[1]])
                end = address + (sizes.get(around[1], {}).get(around[1].symbols[around[2]]) or (0,))[0]
        others = found if offset else found - {one}
        if not others:
            continue
        obj, name = one
        if obj:
            s, name = obj.symbols[name], f"_lb1_{address:08x}"
            place = s.section_idx, s.value + offset, s.type
            obj.symbol(name, *place)
        lines.append(f"{address:#x} {name}" + (f" is {s.name}{f' + {offset:#x}' if offset else ''} of {obj.unit}" if obj else "") + "\n")
        for user, symbols in uses.items():
            for index, targets in symbols.items():
                s = user.symbols[index]
                this = (None, s.name) if s.storage_class == EXTERNAL else (user, index)
                if address not in targets or this not in others:
                    continue
                lines.append(f"    not {s.name} in {user.unit}\n")
                if s.section_idx == 0 and not s.value and len(targets) == 1:
                    user.renamed[index] = name  # the linker wants even those that nothing uses
                    continue
                # the only thing the file has it for: then also where the function is not one of the original's
                every = [site[-1] for site in user.sites if site[2] == index] if len(targets) == 1 else targets[address]
                to = user.symbol(name, *place) if user is obj else user.symbol(name)
                user.new.update(dict.fromkeys(every, to))
    (match.BUILD / "exe-joined.txt").write_text("".join(lines))
    done = {obj.unit: obj.written(folder) for obj in objects.values()}
    return [(unit, done.get(unit, path)) for unit, path in built]
