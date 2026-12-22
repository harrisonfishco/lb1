# the last few bytes

What closed (or clearly moved) functions that were already 85% or better. Left: what
the diff shows. Right: what the source was. All seen on the address given.

## constants and globals

- [confirmed] **`fld; fcompp` where the original has `fcomp mem`, or a store that will not
  move past a `fld`**: the `extern` float in .rdata is a literal, `0.5f` (0x005d5e80,
  0x0062fd70, 0x0063f340).
- [confirmed] **A load or store that ours moves past a global**: the file defines the
  global and the original only declared it; make it `extern` (0x005d0ab0, 0x006ab640).
  The other way round: define it `static` with its value (0x0066c3e0).
- [confirmed] **Every field written through a reloaded pointer**: no local; assign the
  global and write `g->field` each time (0x00649e40).
- [confirmed] **A bump allocator**: the global cursor itself is rounded and advanced,
  only the second pointer is a local (0x00431d80).
- [confirmed] **The global tested, the register used**: set the local first, then test
  the global in the `if` (0x006183e0).

## stores

- [confirmed] **`xor ecx, ecx; mov [o+4], ecx` for an immediate 0**: `memset(o, 0, sizeof *o)`
  (0x006cc7f0). A -1 store after a `push`: `memset(&p->mask, -1, sizeof p->mask)`
  (0x0066edc0).
- [confirmed] **Whole-struct copies**: both arms that end in the same store assign the
  whole struct (0x006adc10); a position copied to a local before three subtractions
  (0x006096c0).
- [confirmed] **`fld; or; fadd`**: `f32 *p = &o->hold; t = *p; o->flags |= 2; t += g; *p = t;`
  (0x005d6d10).
- [confirmed] **Flags set in the struct**, `p.flags |= 2; p.flags |= 0x101;`, not through a
  local (0x005f2d70).

## loads

- [confirmed] **The same field loaded again**: no local for it; or take the object pointer
  again from the parameter inside the `if` (0x00411890, 0x00423780). `mov eax, ecx` before
  an inline min/max: the compare goes through a getter, the values through the local
  (0x005b4150).
- [confirmed] **A load that comes late, once in each arm**: the whole chain `row->a.b->c`
  written out in both arms (0x006ab640).
- [confirmed] **The array base loaded before the index is shifted**: `tab[n].field` at every
  use, no `T *e = &tab[n]` (0x00648f60).
- [confirmed] **`test reg, reg` again on a pointer known to be non-null**: test the field
  first, read it into the local afterwards (0x0062fd70).

## loops and branches

- [confirmed] **The base loaded after the loop's count test**: compute `b = base + i * stride`
  in the body, do not step a pointer in the `for` header (0x00643720).
- [confirmed] **The zero register cleared again after a loop**: `&tab[n]; n++`, no
  hand-stepped byte offset (0x00658260).
- [confirmed] **A float `for` with its own variable**: `for (f32 t = cur; t < hi; t += d)`
  (0x004fa900).
- [confirmed] **Early `push esi`, doubled zero stores**: the early returns are branches of one
  `else if` chain with a single `return 0;` at the end (0x0065a100).
- [confirmed] **A jump to the next test instead of the end**: that `if` follows the outer
  block, it is not nested in it (0x005f4730).
- [confirmed] **`x ? 1 : 0` of a call that is itself inlined**: `if (f(b) > 0) return 1; return
  0;` around the matched sibling (0x0060bcd0).

## stack slots and x87

- [confirmed] **`#pragma optimize("", off)` code**: the slots follow the *names* of the locals,
  not their order (0x005908a0, 0x005909e0).
- [confirmed] **A wrong frame size**: a default belongs in the `else` (0x006cf820); a local
  belongs at the top of the function, not in its branch (0x004fe0c0).
- [confirmed] **Two float slots swapped in one branch**: declare the pair once at the top and
  use it the other way round there (0x00596f10).
- [confirmed] **x87 operands in the other order, same instructions**: redundant parentheses on
  one product, `(a * b) + c * d` (0x005129a0), or a factor through an `f64` local
  (0x004fe0c0). Sums written out, `4.5f*s*t + v*t`, not factored (0x004fa900).
- [confirmed] **A value kept in st0 over a join**: `f32 t = c ? NuFmin(x, a) : a; a = t;`
  (0x004e3060).

## inlined code

- [confirmed] **Code with its own null test, pool or copy loop inside**: a real function of
  the file; call it, with constant arguments too (0x007a0020, 0x00513240, 0x00598eb0). The
  difference may be in that function (0x0079f030).
- [confirmed] **A repeated check and store**: a `static __inline` setter `(obj, slot, v)`
  (0x00423780). A getter with its own null check (0x00621e10).
- [confirmed] **Two argument `mov`s swapped before a call to a `static`**: the callee's
  parameters are in the other order; swap them there and at every caller (0x0062b6e0).
