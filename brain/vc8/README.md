# VC8 codegen habits

What VC8 (MSVC 2005 SP1) does, and how to make it emit the original's bytes.
Find the card for what your diff looks like. Add what you learn to the right
card with the address you saw it at, tagged as in [`../README.md`](../README.md).

[saga-pc](https://github.com/opensagadev/saga-pc) decompiles TCS PC with the
same compiler and flags. Its notes, which explain VC8 from the compiler's own
internals (`c2.dll`), are shared by the TT Games decompilations in
[`tools/decomp-tools/notes/`](../../tools/decomp-tools/notes/README.md). They
are deeper than these cards, so read them first; each card links its matching
note. Keep the cards for what's specific to LEGO Batman or not covered
there, and offer the shared notes what's new to them.

Open the one section (`##` heading) that fits your diff, not the whole card.

`tools/decomp.py idiomscan 0x...` tags each differing spot with an entry of
[`idioms.md`](../../tools/decomp-tools/notes/idioms.md), the shared
catalogue of source spellings: grep it for the tag, don't read it whole.

| Your diff shows | Read |
|---|---|
| a few instructions off, above 85% | [`near-miss.md`](near-miss.md): sections by diff: constants and globals, stores, loads, loops and branches, stack slots and x87, inlined code |
| a value loaded twice, or not; store order; `lea` or indexing; registers swapped | [`reloads-and-addressing.md`](reloads-and-addressing.md): a value is reloaded, or kept when it should not be; order of stores and assignments; memset runs and `or reg, -1`; address computation: `lea`, indexing, pointer locals; register allocation from expression spelling |
| different blocks, extra or shared epilogues, `jcc` sense, `sete`/`sbb` | [`branches-and-returns.md`](branches-and-returns.md): early returns and epilogues; `\|\|`, `&&` and repeated tests; if/else layout and tail merging; values from a condition (`sete`, `?:`, flags); comparisons and integer spellings |
| anything on the x87 stack, float constants, `test ah` | [`x87.md`](x87.md): constants and literals; compares and branches on floats; operand and load order; operand order rules (VC8 /O2 lab); spills, reloads and temporaries; conversions and intrinsics |
| arguments in other registers or on the stack, `ret N` | [`calling-conventions.md`](calling-conventions.md): when a static gets a register convention; `ebx` and arguments that should be on the stack; which register or stack slot an argument takes; matching a caller whose callee is elsewhere or unwritten; `this`, imports and members |
| a call ours has and the original not, or the reverse; TU boundaries | [`inlining-and-tu.md`](inlining-and-tu.md): inlined helpers and `__forceinline`; empty debug functions and varargs hooks; what VC8 knows about the rest of the file; header statics and stand-ins; translation unit boundaries |
| frame size or stack slots | [`locals-and-frame.md`](locals-and-frame.md) |
| registers tied, or a constant in a register on one side only | [`reloads-and-addressing.md`](reloads-and-addressing.md): registers swapped: the allocator's priority |
| a `/GS` security cookie | [`gs-cookie.md`](gs-cookie.md) |
| flag words, bitfields, globals, struct layouts | [`structs-bitfields-globals.md`](structs-bitfields-globals.md) |
| loop shape, switches, search loops | [`loops-and-switch.md`](loops-and-switch.md) |
| constructors, vtables, EH frames | [`classes-vtables-eh.md`](classes-vtables-eh.md) |
| parser tables and callbacks to name | [`tables-and-callbacks.md`](tables-and-callbacks.md) |
| vendored code, per-file flags, code C cannot produce | [`third-party-and-flags.md`](third-party-and-flags.md) |
| a tool or marker behaving oddly | [`tooling.md`](tooling.md) |
