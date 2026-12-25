# branches and returns

saga-pc's notes on the same compiler: [`control-flow.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/control-flow.md), [`instruction-order.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/instruction-order.md) (local copy under `ref/saga-pc/docs/compiler/`).

How if/else, ternaries, early returns and boolean expressions decide block layout, epilogue sharing and tail merging.

## early returns and epilogues

- [confirmed] **Duplicate epilogues** (two identical "clear and return 0" tails) mean the
  source had two separate returns; merging them moves callee-saved pushes.
- [confirmed] **`mov eax, 1; cmp [local], eax`** (the constant parked in the return
  register) comes from wrapping the body in `if (flags) { ... } return 1;`; an
  early `if (!flags) return 1;` gives `cmp [local], 1`.
- [open] **Unsolved:** some originals keep a separate epilogue per early return where
  our build merges them (Action_SetPath, CheckGizAIMessage,
  GetNamedAPIObject). Possibly a per-file flag difference; worth testing
  `/Ob`/`/Oy` variants on one of them.
- [confirmed] **`x = NULL; if ... else if ... x = f(); return x;`** gives a separate
  epilogue per branch.
- [confirmed] **`if (!p) return 1; ...`** gives one shared epilogue; wrapping the body in
  `if (p) { ... }` duplicates the return tails (the other direction of the
  epilogue puzzle above).
- [confirmed] **Nested ifs ending in one shared `return 0`** push every callee-saved
  register before the first branch.
- [confirmed] **`if (!a || !b || !c) return 1;` then the body wrapped in `if (obj)`** gives
  the single shared epilogue, and can fix register choice further down
  (EngageBlowup): another angle on the epilogue puzzle.
- [confirmed] **`if (count == 0) { ...; return 1; } return 0;`** gives a separate
  early-out epilogue; `if (!count) return 1;` merges the epilogues.
- [confirmed] **A `1` for the return value sitting in eax early**: give every
  `return 1` exit one tail (wrap the body in `if (first_time) {}`).
- [confirmed] **`if (x) {...; return 1;} return 1;`** puts the early-out epilogue at the
  end.
- [confirmed] **One `return 0` branch with its own epilogue copy** while the others share
  the final epilogue is `if (A) {...} else if (B) { rest }` with a single
  `return 0` at the bottom, not early returns.
- [confirmed] **`G = 1; return 1;`** shares one `mov eax, 1` when the store comes before
  the struct copy (oaInit).
- [confirmed] **Which `return 0` the arms jump to tells an inlined helper from open code**: a body
  with several `return 0` written in the function itself sends its failed tests to the last
  `xor eax, eax` tail; the same body in a `static` helper that gets inlined sends them to the first
  (saga-pc `eduicbProcessSel`, exact written out, two `je` off with the helper; early returns,
  `if`/`else`, `return helper();` and `helper(); return 0;` all gave the same two).

## `||`, `&&` and repeated tests

- [confirmed] **`if (a) return 1; if (b) return 1; return 0;`** lays out differently from
  `if (a || b)`.
- [confirmed] **A spilled local reloaded before the `jne`, not at the join**: the halves of the `||`
  go through a result local, `i32 hit = A; if (hit == 0) hit = B; if (hit) f();` (0x004e29d0).
- [confirmed] **Which copy of a repeated block VC8 keeps**: write every body out in full, no shared
  labels. Flat `if (dir == k) { ..; goto moved; }` statements ending in `return;`, then an
  `else if` chain for the second set, keeps the original's copy (0x00676780).
- [confirmed] **Identical early-out arms merge into the first, the original keeps the second**: drop
  their `return;` and let them fall out of `if (x == 0) {..} else {..}`; the test's sense matters
  (0x006c44b0).
- [confirmed] **`if (a && b) {...}` vs nested `if (a) { if (b) {...} }`** give different
  epilogue-tail order.
- [confirmed] **Separate `if (x) return 0;` lines vs one `||` condition** place the shared
  return tail differently.
- [confirmed] **`if (!g) return 0; obj = g->object; if (!obj) return 0;`** puts the first
  `return 0` early.
- [confirmed] **Nested `if (v >= 28) { if (v < 29) ... }`** avoids the `lea/test/ja`
  range check that `&&` produces.
- [confirmed] **The first half of an `&&` is re-tested on the fall-through** of
  `if (i + 1 >= len && looping) ... else if (i + 1 < len)` (SplinePointAngles).
- [confirmed] **A flag test after the outer `if` on the same flag, not inside it**, leaves no
  instruction of its own; the sign is a fresh `lea` of an address already in a register (0x5d6000).
- [confirmed] **A returning chain wrapped in one `||` condition** puts the `return 0`
  tail last (PlayerToggle_UpdateHint).
- [confirmed] **`if (u && A && B && x > 0.0f) u = 0;`** matched where `u = !(x > 0.0f)`
  did not.
- [confirmed] **A separate `if (p == NULL) return -1;` ahead of an `||` chain** puts
  that epilogue first even when the chain shares its tail.
- [confirmed] **Early `return -1` checks as separate `if`s keep each return inline
  after its test**; one `||` chain moves the return block to the end
  (NewMSituTerrEx, NewPlatInst, NewPlatInstMSitu, AddPickupTerrRot; terrain.c).
- [confirmed] **A test written twice compiles once but moves blocks**: two `continue` tests
  that ours jumps past while the original falls through had a repeat of an earlier
  `if (...) continue;` between them (0x5c09f0). The permuter's `best 100.0` without `exact`
  was this one; try its patch by hand.

- [confirmed] **`jne A; jmp B` where the original has `je B; jmp A`, on a flag tested in two arms**: one `&&`
  chain naming the flag twice, `((x && y) || f) && (f || z ..)`; the second test is threaded away
  (0x0042e500, 97.1 to exact).
- [confirmed] **One `x |= bit` shared by some paths and copied in others**: set `hit = 1` in each path and do
  the work once under `if (hit)` (0x0059ab00, 97.4 to exact).
- [confirmed] **Several `goto cleanup` guards into one exit, split cut differently**: make one guard a nested
  positive `if`, another an `else { goto cleanup; }` (0x0059b990).

## if/else layout and tail merging

- [confirmed] **A small `else` block laid behind the big arm**: set `state` 0/1/2 in the chain, then
  `if (state == 1) {..} else if (state == 2) {..}`; a store ending both inner arms goes once behind them
  (0x0059ab00, 94.5 to 97.4).
- [confirmed] **Identical stores before several returns, all from one scratch register**: one shared store
  at the end (0x006e6920).
- [confirmed] **Branch order is source order.** `x = a; if (c) x = b;` and
  `if (c) return b; return a;` are the same program and different bytes.
- [confirmed] **Two calls in if/else with different string arguments tail-merge** into
  one call with the shared trailing arguments pushed before the branch; a
  `c ? "A" : "B"` argument instead gives `mov eax, str` in each arm.
- [confirmed] **A statement plus `return 0` duplicated in two branches** was written twice
  in the source.
- [confirmed] **A float picked by a branch and stored to one field** is stored in each arm:
  `if (c) p->f = a; else p->f = 1.0f;`. A ternary or a local spills it to the stack
  (0x5f0650, 0x71f290); for a word it gives `movzx` instead of `mov cx` (0x4ce100).
- [confirmed] **`if (a) Play(x); else if (b) Play(x);`**, not `if (a || b) Play(x);`, when the
  argument is loaded on two paths before one shared call (0x5b8390; `End()` in 0x4b4a70).
- [confirmed] **Identical if/else bodies** need the shared global store inside both
  branches, or cl merges them.
- [confirmed] **`goto fail` into a later failure block** reproduces two failure tails
  sharing one block.
- [confirmed] **The same call in both arms (`if (version < 2) f(x); else f(x);`)** folds late and leaves no code,
  but its test and block change which constants and locals get registers far away: 0x731b70, 98.4 to 99.8 from
  one of them. Only the right condition does it: try every live local, and bit tests too (0x72c870, exact:
  `if ((u32)p & 3) f(); else f();` swaps ebx/esi in a later loop, `if (p != NULL)` does not).
- [confirmed] **`cmp reg, edi` where ours has `test reg, reg`** and edi is a zero that is also a variable: give the
  variable a zero that folds late (`size = data != 0 ? start : 0;`) and compare with it (0x731b70).
- [confirmed] **`if (!c) {} else { x; }` for `if (c) x;`** adds a block that disappears late. Same code there, but
  the live ranges around it are cut elsewhere: at 0x5dbd80 it took constant 0 out of esi 0x170 bytes *above*
  the statement. `do { if (!c) break; x; } while (0);`, `if (!c) goto l; x; l:;` and `if (c || c) x;` do the
  same. Try it on every `if` when a constant or a long-lived value has the wrong register.
- [confirmed] **An end label moves the merged tail from the last arm into the first**: `goto done;`
  in the first arm with `done:` at the function's end, for a plain `return;` (0x4cffa0).
- [confirmed] **A flag re-tested where two branches join** is two identical tail-merged
  calls: `if (a && !b) X; else if (a) Y; else X;`.
- [confirmed] **An if/else with two calls in a loop** is tail-merged into one call with
  the `push 0` hoisted (a ternary gives `sete`).
- [confirmed] **`if (d <= step) return target; return cur + step;` in each branch**
  emits the shared `return target` tail first, reached by backward jumps
  (TurnRot). `return (A && B) || (C && D);` as one expression fixed
  RotatingSameDirection.
- [confirmed] **Two branches share a tail only through the variable**: with
  `pause_i_pad != player` (player an i32), cl tail-merged the P0/P1 code;
  a constant in its place kept them apart (LoseHitPoints).
- [confirmed] **Swap the arms with `!( ... )`** when the big arm sits behind the small one;
  the condition stays as it was (0x4c9100). The permuter finds this one by itself.

## tail merging: which copy survives, and reading it backwards

From c2scope [`il_fg.md`](https://github.com/NoahBPeterson/c2scope/blob/main/docs/c2/il_fg.md) s7.

- [confirmed] **Jump against the code falling into its label** (`FgTryTailMerge`): no size limit, the
  falling copy stays, its instructions re-emitted by dependency, so two independent ones come out in a
  fixed order (`if (u64_flags & 7)` always gives `xor ecx,ecx; and eax,7`). A second merge does not turn
  it back, and no spelling of the test does.
- [confirmed] **Jump against jump to one label** (`FgTryCommonTailMerge`): the copy earlier in the
  label's list stays, order kept. It needs more than 20 bytes counted from the first shared instruction
  (exactly 20 blocks it), unless the later copy matched as a whole block.
- [confirmed] **An error tail written N times takes N scratch registers**, one more in the rotation for each
  copy, though all merge later. So the registers *between* two checks tell how many copies stand there. When
  every register is right but the merged tail sits at the first check instead of behind the last `ret`, give
  the last check a `goto fail;` to a block in `if (false) { fail: ...; return -1; }` above the first check
  (0x6f0520: exact from any of 35 places up there; the same block lower down, or shared with the first
  check, is one register off). To find it, put the block at every statement and every one or two checks on it.
- [confirmed] **A shared tail with the wrong instruction order was never merged**: everything from the
  first wrong pair on is one statement after the if/else; calls and stores in a fixed order stay in each
  arm. Failing paths skip it with `T *item = NULL;` in front and `if (item != NULL && ...)` behind
  (0x005f56d0). Moving more out than that changes block pressure and so register priorities.
- [confirmed] **One test per `case`**: `return p != 0 && ...;` in *all* cases, not
  `if (...) return 1; break;` (0x004bee60; only some changed scores 65 to 78).

## values from a condition (`sete`, `?:`, flags)

- [confirmed] **`x = x >> 1 >= 1 ? x >> 1 : 1`** gives store, `jae`, store 1; the `< 1 ? 1 :` form gives `jb`
  (0x006e6920).
- [confirmed] **`cmp eax,-1` kept after an arm that sets a known constant, ours jumps past it**: the
  constant was not assigned but listed like its siblings (`list[n++] = 0x123`); VC8 folds `list[0]` back
  only after it has threaded the jumps (0x0043cd40).
- [confirmed] **`a || b` as 0 or 1 with the 1 first** (`je one; jne zero; one: mov eax,1; jmp; zero: xor
  eax,eax`; ours has the `xor` first): an inline helper with `if ((a || b) != 0) return 1; else return 0;`.
  `return a || b`, `?:` and a plain `if (a || b)` all put the 0 first (0x0040d7a0).
- [confirmed] **`b = (x < 0)`** stores through `al`; `if (x < 0) b = 1; else b = 0;`
  stores immediate bytes.
- [confirmed] **`obj = c ? x : NULL; if (obj) ...`** matches where nested early returns
  don't.
- [confirmed] **`int r = 0; if (f() == x) r = 1; return r;`** gives `xor esi, esi` before
  the call and `lea eax, [esi+1]`.
- [confirmed] **Comparing a saved BOOL after a store** gives `sete`.
- [confirmed] **`xor ecx, ecx; cmp; setne cl; mov al, cl`** is `return arr[i].f != x;` from a `bool`
  function with `arr` declared `volatile`; a `u8` return has no `xor` (0x006e39f0).
- [confirmed] **`sign ? v * sign : v` vs `if (sign) return sign * v; return v;`**
  allocate registers differently.
- [confirmed] **`if (x) return true; return false;`** gives `sete`; `return x == 0;`
  gives neg/sbb.
- [confirmed] **`int r = 0; if (c) {} else r = f(); return r;`** parks the 0 in a
  register also used for the compares.
- [confirmed] **Two constants picked by a flag**: `r = 255; g = 63; if (f) { r = 191;
  g = 31; }` matched; saga's ternaries did not (MenuDrawEndChallenge).
- [confirmed] **`return *found ? true : false;`** matched where `!= NULL` didn't
  (FindFurthestPlayerFromVec).
- [confirmed] **`shr; not; and; or` picking one of two constants by a flag** is `if (flag) x = 1; else x = 5;`,
  not the bit arithmetic spelled out, which narrows the `not` to a byte (0x0042ddb0).

## comparisons and integer spellings

- [confirmed] **`flags & 0x80000000`** gives `jns`; `(i32)flags < 0` gives `jge`.
- [confirmed] **`(u32)x <= 31` and `(u32)x < 32`** compile differently.
- [confirmed] **Two arms ending in the same float-to-short store** stay separate when both
  write `*(u16 *)&p->field = (u16)f(...)`; with `(i16)` casts VC8 merges them
  (0x00472a70).
- [confirmed] **`-1 - id` and `~id`** compile differently.
- [confirmed] **`idx = file - 0x2000`** gives `add -0x2000`; `file -= 0x2000` gives
  `sub`.
- [confirmed] **`(dword & 0x80) != 0` in an `&&` chain** gives `test al, al; jns`.
- [confirmed] **`index > -1` is `cmp -1; jle`; `index >= 0` is `test; jl`.**
- [confirmed] **`cmp count, ebx; jle` in front of a counting loop that already tests it** is
  `if (count > 0)` around the `for` (0x45e190, 0x4641d0, 0x46eee0, 0x473510).
- [confirmed] **Ours keeps a constant 1 in a callee-saved register and the original does not**: write empty
  `else if (x) { }` arms, not `else if (!x && !y) { if ... }` (0x004ed2d0).
- [confirmed] **Scratch registers of a "wrong type" arm**: set `invalid = 1` in the switch and test
  `if (invalid) zero; else {...}` after it (0x0058c560, saga-pc's `rtlCalcLights`).
- [confirmed] **Two bail-out tests that jump to different copies of the epilogue** are two
  `if`s with a `return` each, not one `a || b` (0x57c890, 89 to 25 instructions off).
