# reloads, CSE and addressing

saga-pc's notes on the same compiler: [`registers.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/registers.md), [`instruction-order.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/instruction-order.md), [`symbol-ids.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/symbol-ids.md) (local copy under `ref/saga-pc/docs/compiler/`).

When VC8 reloads memory or keeps it in a register, how expression spelling changes register allocation, and addressing-mode choices.

## a value is reloaded, or kept when it should not be

- [confirmed] **Distinct globals don't alias**: writing each field of `tab[count]` keeps
  `count` in a register; going through a pointer may not.
- [confirmed] **A pointer walk (`obj++`)** strength-reduces; `Obj[i]` reloads `Obj` after
  every call.
- [confirmed] **Check then reload**: `if (p->x == 0) return; obj = p->x;` gives
  `cmp [mem], 0` followed by a reload of the field.
- [confirmed] **The same array access written twice** (`a->p->arr[i] != 0 &&
  a->p->arr[i]->f`) gives "cmp [mem], 0 then reload"; a local gives one load.
  Swapping a repeated expression for a local (or back) is a cheap first try
  on a register-allocation diff.
- [confirmed] **A function pointer tested then called** is copied to a local first.
- [confirmed] **Check-then-reload**: write the chain out at every use
  (`packet->pe4->ai`, `WORLD->x`, `CDataList[model].name_id` in GameObj_GetName);
  caching it in a local doesn't match.
- [confirmed] **Copy a global pointer into a local** to stop it being reloaded (the
  opposite of check-then-reload: try both). For a table it also keeps the loop's
  compare value in a register.
- [confirmed] **A field reloaded right after a store to it** means an opaque call (e.g.
  `memset`) came between.
- [confirmed] **A matrix local at function scope** (not in an inner block) keeps a
  check-then-reload of `world->table` (Draw3DObjectMtx).
- [confirmed] **The indexed element written out in each branch** (no pointer local)
  gives a separate `lea` per branch (TrueHeroBarActive).
- [confirmed] **A static is aliasable once the TU takes its address anywhere**:
  `TerrPoly = &TerrPolyInfo` in one function made two others reload around
  byte stores; they only matched with that function in the file (terrain.c).
- [confirmed] **Global pointer vs local copy decides registers both ways**: `CurTerr->`
  at every use fixed ebx/esi in AddPickupTerrRot, NewPlatPickupInst needed
  the local; `TerI->f` vs `query->f` flipped an fld/fadd (DeRotatePoint).
- [confirmed] **`volatile` on what a global pointer points to** (`static volatile T *g;`),
  not on the pointer or a field, reloads per half and fixes the store order
  (0x6d8ed0, 0x6dca60). It looks like a register or scheduling difference. Use it
  only where saga-pc declares it so.
- [confirmed] **The guard's load is read again for the first use inside**: take the field's address in a
  local (`T **pp = &p->field; x = (*pp)->y;`), which stops VC8 reusing the value tested (0x005b99c0).
- [confirmed] **Every access re-walks the whole chain from the root**: no pointer locals, write the full
  path each time (0x006addf0, 0x006ad960).
- [confirmed] **A pointer tested apart from the block that fills it**: declare it at function scope as
  `NULL`, assign under one `if`, test it in a separate one (0x00451150).

## order of stores and assignments

- [confirmed] **Chained assignment stores right to left**: `a = b = c = 0` stores `c`
  first (GameAISysReset), `a = b = call()` writes `b` first (Game_Configure), and the
  order of the names decides which slot is stored first (0x6990b0). Two plain adjacent
  stores to externs can also come out reversed (NuSpecialClearShadowLights).
- [confirmed] **Mixed signedness stops CSE**: 0xff stores share one register only when
  every target is `i8` -1 (AddGameObject).
- [confirmed] **A store written in BOTH arms of an if/else counts twice** for register
  allocation (VC8 allocates before it merges identical code): the stored value picks up
  an extra reference and takes the higher-priority register, leaving a single-use old
  value as the scratch; the two identical stores then merge into one above the branch.
  This is the lever for a swapped old/value register diff — write the store in both arms
  and drop the `previous` local. TextInputSetKeyboardOverride 0x51f370 (saga-pc
  `SetKeyboardUiOverride`, PCInput.cpp:1678) needed it to get the original's
  `value`->ecx / old byte->edx; casts, types and compare order alone did not move it.
  A `return` counts the same way: `return 1;` closing the last `if` block as well as the
  function, though VC8 merges the two (0x0045fdf0; saga-pc's twin was a register off without it).
  A shared tail written in both arms (`g = 0; BackupMenu();`) does it for a constant: 0 took EBX from the
  byte constant 1 (0x00497c60).

- [confirmed] **`obj->a = v; obj->pos = v;` with the full path** keeps the stores interleaved; a pointer local
  forces them into order (0x00663fb0).
- [confirmed] **`right`/`bottom` of a RECT built from globals, one register pair swapped**: `right = w;
  bottom = h;` first, then `right += left; bottom += top;` (0x0052d450).

## memset runs and `or reg, -1`

- [confirmed] **`memset(&node, 0, 8)`** is the `xor eax; mov; mov` that zeroes a list link.
- [confirmed] **`or eax, -1` stored as a dword and `al` as a byte** comes from an i32 -1
  and an i8 -1; a u8 0xff is not CSE'd with them.
- [confirmed] **`memset(p, 0, n)`** gives the runs of stores from one zeroed register.
- [confirmed] **`memset(p, 0xff, n)`** compiles to `or ecx, -1` (a second one right after
  reuses it as `or ecx, ecx`); memsets of <= 0x20 bytes are inlined, 0x40 is
  a call. If the original store function has a clear's stores inline where
  ours calls Clear, write the memsets in the store function.
- [confirmed] **Progress clears with `or eax, -1` before the 0 store** are
  `p[0] = 0; memset(&p[1], 0xff, 8)`.

## address computation: `lea`, indexing, pointer locals

- [confirmed] **`p->u64 |= X` through a global pointer** recomputes the address; copying
  the pointer to a local first gives `[eax+0x58]/[eax+0x5c]`.
- [confirmed] **`list += i`** reuses the cached pointer's register; `p = &list[i]` does
  not.
- [confirmed] **Drop a pointer local for `arr[i].f`** to get `cmp [mem]` instead of `lea`.
- [confirmed] **`T *p = &arr[i]; f(&p->f)`** gives add + lea; `arr[i].f` folds into one
  lea.
- [confirmed] **`if (...) { T *p = &arr[i]; if (fn(p->f)) { ...; continue; } }`** gives
  the separate `lea` + `mov [+0x10]` (LoadGizmoSys).
- [confirmed] **`((T *)List)[i].f` loads the global before the index**; `(T *)(List + i * n)`
  the other way round (0x49b2e0, 0x49a810).

## registers swapped: the allocator's priority

- [confirmed] **`eax` and `ecx` swapped through a whole small `void` function**: it returns a value nobody
  uses. `return -1;` after storing -1 everywhere keeps the -1 in `eax` and moves the pointer to `ecx`; the
  path that returns nothing leaves no code (0x006115a0). Try it before any spelling of the stores.
`tools/c2trace.py registers 0x...` ends with each register that differs, who holds ours and retail's, and
the priority gap. The rules are saga-pc's, traced in c2.dll
([Variables: priority, then a fixed register order](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/registers.md#variables-priority-then-a-fixed-register-order)):
higher priority chooses first and takes the first free of EAX, ECX, EDX, ESI, EDI, EBX, EBP (across calls:
ESI, EDI, EBX, EBP). Priority is the sum over basic blocks of cost x pressure x loop weight where the value
is referenced, minus pressure x weight where it only lives through; declaration order plays no part.

- [likely] The same in numbers, from [c2scope](https://github.com/NoahBPeterson/c2scope) (MIT;
  [`regalloc.md`](https://github.com/NoahBPeterson/c2scope/blob/main/docs/c2/regalloc.md) s3.2): priority of
  `v` = sum over blocks using `v` of `2 * refs * P * w`, minus `P * w` for each block `v` only lives through;
  `w` = 2^loop depth, `P` = distinct candidates used in that block, constants included.
- [confirmed] **Equal priority**: within one block the value *defined* first wins; across blocks the one
  defined in the later block; declaration order and web number count only if that ties too. Break a
  tie with one candidate more or fewer (2 x refs x w each) in a block where the two have different
  reference counts, not by reordering declarations (5 of 5 ties at 0x005a3510, 3 of 3 at 0x0057e1d0).
- [confirmed] **When a constant gets a register**: it needs two uses, or one in a loop. Benefit = uses
  beside a memory operand with a displacement, times `w`, minus the load; `var = 0` counts only if
  `var` is spilled. At 0 or less it stays an immediate (0x005a3510, 0x0057e1d0); above 0 it takes the
  first free register at its turn. A callee-saved register that also holds a variable anywhere in the
  function is not given back, even at benefit 1 (0x00731b70).
- [confirmed] **Two values with tied priority**: re-read a global instead of its local copy, or the full
  member path instead of a local; each read moves the priority (0x00581730).
- [confirmed] **`ebx`/`esi` swapped between a static and the local filled with it**: assign the static first
  and the local from it, `dbg = expr; grid = dbg;` (0x0058cc00).
- [confirmed] **Pointer, counter and `n` in rotated registers**: `n = 0` moved from just before the loop to
  the start of the enclosing `if` takes one candidate out of the loop's entry block (0x00638900).
- [confirmed] **The numbers add up as written**: in 0x006115a0 (22 stores of -1 through `this`) `this` has
  132 = 2 x 22 x 3 and the constant 66 = 1 x 22 x 3 (a constant costs 1 where a register can replace an
  immediate or memory operand). Retail gives the constant EAX, which needs it first; separate statements,
  a loop and `memset` do not do it (0x006115a0, open).
- [confirmed] **The spelling of a byte increment changes nothing**: `x += 1`, `++x`, `x++`, `x = x + 1`,
  `i8` for `u8` and array indexing all leave the constant 1 the same candidate (0x00497c60).
- [confirmed] **One local reused for two lifetimes scores the same** as two locals: each lifetime is its own
  candidate (0x004fdfa0).
- [confirmed] 0x00497c60: retail has 0 in EBX, not the byte constant 1 (priority -4 against -13): the closing
  statements written in both arms give 0 the extra references (see the both-arms entry above).
- [confirmed] **A store after an `if` may be written in both arms**: `if (a) { ...; g = 0; } else { g = 0; }`
  gave 0 its register before the byte constant 1; the same store once after the `if` did not (0x00497c60).
- [confirmed] **A bool condition compared with 0**: `if ((a && b && c) != 0) x = 1; else x = 0;` builds the
  flag differently from `if (a && b && c)` (0x0040ca00).
- [confirmed] **A helper used by one file may be `static`**, and an address read twice may be written out twice
  instead of kept in a local; both together closed 0x0049d190.

## register allocation from expression spelling

- [confirmed] **Argument pushes are reused** across consecutive calls with identical
  trailing arguments, and `add esp` is deferred over several calls: call order
  in the source must be exact.
- [confirmed] **`s = s + NuStrLen("x") + 1; f(s);`** and `f(s + NuStrLen("x") + 1)`
  allocate registers differently.
- [confirmed] **Caching a global per branch** (`list = alloc_list;` /
  `list = head->succ; alloc_list = list;`) keeps it in a register across a
  call.
- [confirmed] **`value += NuStrLen(key) + 1; f(value);`** gives `lea r, [value+len+1]`;
  a helper returning the pointer gives the swapped form.
- [confirmed] **A u64 sum into a new local** (`sum = *total + amount`), not
  `amount += *total` (IncreaseScore).
- [confirmed] **`y + (qrand() * k + c)`** matched; `qrand() * k + c + y` did not
  (GizSpinner_PushFail).
- [confirmed] **Writes through a global vertex cursor**: NuPrim2DAddXYZ matched writing
  `(*g)->f` at every use, NuPrim2DAddUV needed a local pointer. Try both.
- [confirmed] **A field or call result read before the other arguments and the callee
  pointer** was a local assigned in the statement before the call. Written inside the
  argument list, VC8 moves other loads ahead of it (`void *next = geometry->next;` in
  0x00721e50 and 0x00721ff0, `bolt` in 0x004d57f0).
- [confirmed] **A member loaded after a call in the same comparison** needs the call's
  result in a local first: `i32 ix = Get(); if (menu != &menus[1] + ix)`. With the call
  inside the comparison the member is loaded before it (0x00516830).
- [confirmed] **An argument that is the field just stored**: pass `p->f` again, not the
  global or local it came from (0x64b1f0).
- [confirmed] **eax and ecx swapped around two adjacent player globals**: declare one array and read
  `Player[0]` / `Player[1]` at each use, no pointer local (0x004fdfa0).
- [confirmed] **An argument re-read from the stack where ours keeps it in a register**: in one switch
  case write `items[idx].field`, in the others `it->field` (0x004e8430).
