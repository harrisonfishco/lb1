# tooling and ghidra pitfalls

make targets, match.py and reloccheck behaviour, annotation markers, and where ghidra and the scripts lie.
Which tool for which step: [`docs/agents.md`](../../docs/agents.md).

- [confirmed] `make new` skips addresses listed in `tools/symbols/skip.txt` when picking at
  random: add the ones you gave up on, with a reason.
- [confirmed] `make match FUNC=0x...` on a STUB test-matches it (`STUB-MATCH` means flip it
  to `// FUNCTION:`); stubs never count otherwise.
- [confirmed] **Ghidra misses many small table-reached functions**: scan for `int3`
  padding between known functions to find their starts, then pair them with
  the Mac order.
- [confirmed] **`make new` can paste a huge saga body into a far-off file**: check where
  it landed before matching.
- [confirmed] **Delete leftover `// TODO LEGOBATMAN` lines** from `make new` when a body
  goes elsewhere; one broke a commit.
- [confirmed] **clang-format sorts `<shellapi.h>` above `<windows.h>`**: keep a comment
  line between them.
- [confirmed] `make match` handles overloads (parameter lists compared), destructors and
  return types on their own line; no `// clang-format off` needed.
- [confirmed] `make match` also parses `operator=`/`operator()` and template members
  (`PushBack<u16>`), and treats `i32`/`int`, `u16`/`short`, `f32`/`float`...
  as the same type when telling overloads apart.
- [confirmed] **Annotation comments are never reflowed** (`CommentPragmas` in
  `.clang-format`): no `// clang-format off` needed around long `SYNTHETIC`
  lines.
- [confirmed] **`variants.py`** (tools/scratch) tries a list of source variants against
  one address and keeps the first full match.
- [confirmed] `make match` reports `MISS` (fails) for an annotated function missing from
  the .obj, e.g. a static nothing references, instead of aborting the file;
  `__declspec(...)` before a definition is skipped. `tools/decomp.py disasm` now
  disassembles to the first int3 or next known start, not ghidra's size.
- [confirmed] `make new FUNC=0x... NAME=SagaName` uses that name when the address has no
  pairing yet; `tools/scratch/bytesearch.py` searches `.text` for a byte
  pattern.
- [confirmed] **A byte match is not enough**: `match.py` also checks every relocation of a
  byte-equal function (globals, callees, struct offsets in addends, `__real@`
  constants, strings, jump tables) and reports a wrong one as a DIFF. It needs the
  objects of every file, so a partial run says it left the check out. `tools/reloccheck.py`
  runs it alone.
- [confirmed] **A STUB marker binds to the next non-preprocessor line**: put it directly
  above the definition (or above its `#if 0`); match.py warns otherwise.
- [confirmed] **Function starts the tools miss**: after a jump table (no int3 gap,
  0x563210) and after a function ending flush on a 16-byte boundary
  (0x578d70); rng.py can also report a mid-function start (0x566a40).
  Check the disassembly before trusting a start.
- [confirmed] **Prototype linkage**: a function the Mac shows unmangled (`_NuFsqrt`) is
  C; declare it `extern "C"` in C++ headers, not a C++ prototype. Moving
  code between C and C++ TUs surfaces these in reloccheck's mismatch line;
  don't let that count grow.
- [confirmed] **Data linkage is invisible to reloccheck**: `extern nuvec_s ShadNorm` in
  a C++ TU references a mangled name while terrain.c defines C `_ShadNorm`;
  check the Mac symbol (`llvm-nm`, unmangled = C) and declare `extern "C"`.
- [confirmed] **Only registers, stack slots or operand order differ**:
  `tools/decomp.py c2trace registers|slots|operands 0x...` traces c2.dll's own
  choices (gdb under wibo); `slots --retail` puts the original's frame next
  to ours (0x004ddc80), and `slots --swap A B` says which reference count
  changes would exchange two slots. `registers --brief NAME NAME@LINE` prints
  only those variables; `--variants` (any view) reads spellings from stdin
  like `tools/decomp.py spell` and prints what each one changes in the report.
