Unpolished scripts from the overnight matching runs, kept because a
`brain/vc8/` card or `tools/symbols/confirmed.txt` points at them. Run
inside `nix develop` from the repo root, where `orig/` has the exe.

- `thunk.py PREFIX TABLE_VA`: walk a {keyword string, code pointer} table in
  .data (following the incremental-link `jmp` thunks) and print keyword ->
  function address, which names parser callbacks exactly
  (e.g. `thunk.py Action_ 0x93bb98`).
- `kwall.py`: find all such keyword tables in .data and pair their entries
  with Mac names (writes `/tmp/kwmap.txt`, which `kwsumm.py` and `thunk.py`
  read).
- `condtab.py`: walk the AI condition table ({keyword, condition, init}
  triples around 0x93b1b4) and print the entries with no FUNCTION/STUB yet,
  named `Condition_<keyword>[Init]`.
- `kwsumm.py`: rank keyword tables by unannotated callbacks, counting the
  ones ghidra missed (run `kwall.py` first).
- `callers.py ADDR...`: every `e8`/`e9` rel32 caller of ADDR with the
  containing function's bounds (from int3 padding). A register-convention
  static and all its callers are one TU.
- `vtable.py ADDR`: find the vtable(s) holding ADDR (directly or through an
  incremental-link `jmp` thunk) and print every slot resolved. Pair slots
  with the Mac binary's inline emission order to name inline virtuals.
- `rtti.py NAME...`: a class's vtable(s) from its RTTI `.?AV` name, slots
  resolved through thunks.
- `rng.py LO HI`: every function start in a range with size, annotation state,
  our name/file and the pc-names.csv Mac pairing.
- `gizreg.py`: every gizmo `*_RegisterGizmo` (a copy of Default_ADDGIZMOTYPE
  0x960118 plus callback stores) with each callback slot, its address and
  annotation state. The callbacks are statics, referenced directly, so the
  slot names them (GizTorp in `batman/unk_004916c0.cpp` is the worked
  example).
- `sdd.py`: every RTTI class's vtable slot 0 (scalar/vector deleting dtor), the dtor it calls and the annotation state of both (Y = SYNTHETIC); finds SYNTHETIC targets.
- `variants.py FILE ADDR START END VARIANTS`: replace the text of FILE between
  the markers START and END with each `\n====\n`-separated block of VARIANTS in
  turn (END may be `EOF`), run match.py on ADDR and report bytes/diff lines; stops at the first
  full match and keeps it, otherwise restores the file.
- `bytesearch.py HEX...`: every hit of a byte pattern (`??` wildcards) in .text with its containing function; finds inlined copies of a helper by its globals (e.g. `8408b000`).
- `families.py [-a] [-n N] [LO HI]`: groups of byte-identical functions
  (call targets masked; `-a` also masks base-relocated dwords), ranked by
  unannotated bytes, with the already-matched copy's name and file. Finds
  header-static / inline-copy families.
