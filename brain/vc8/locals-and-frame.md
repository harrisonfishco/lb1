# locals and the stack frame

saga-pc's notes on the same compiler: [`stack-frames.md`](https://github.com/opensagadev/saga-pc/blob/main/docs/compiler/stack-frames.md) (local copy under `ref/saga-pc/docs/compiler/`).

Stack frame size, local ordering, dead parameter slots, and how local declarations change stores and addressing.

- [confirmed] **Only stack slots differ: count the references first**. `tools/c2trace.py slots NAME
  --retail` prints each value's reference count beside the original's stack operands. Split a reused
  local (or join two) until the counts agree (`--swap A B`: which count changes exchange two
  slots), then swap neighbouring stores for the last tied pair
  (0x004ddc80).
- [confirmed] **Two slots swapped at equal size and refs** (c2.dll `CollectStackElements` /
  `AddStackElement`; 29 of 29 ties predicted in 6 exact functions): the variable whose *last*
  reference comes first gets its slot first. Order: blocks in list order, instructions in order,
  sources before destinations; declaration order, names and first use play no part. Refs are counted
  after register allocation but before scheduling and before equal arms merge, so code written twice
  counts twice. A swap is thus rarely about statement order: look for a struct that is really two
  scalars (0x00593600) or two locals that are one variable. Swapped slots of *spilled* values follow
  the register allocator's piece numbers, which any earlier temporary shifts: `noise[i]` with `i++`
  in the loop header instead of a hand-written pointer and countdown (0x005c6660).
- [confirmed] **The slot sort can be replayed exactly** (frame over 0x80 bytes). `QSortColors` in c2.dll is a
  K&R quicksort: middle slot `(low + high) / 2` as pivot, a slot moves forward only when its key is strictly
  greater, key `count * 1000 / size` in integers over the whole slot (all values that share it). Parameter
  slots are left out. Input order: slots as they were made, from values sorted by size ascending, then count
  descending, then earlier last reference. Replayed to our own order in 0x4208f0 (25 slots), 0x440fd0,
  0x6afa10, 0x480420 and 0x5394e0.
  - By hand: `tools/c2trace.py slots 0x... --retail` gives refs, sizes and slot numbers. Equal keys are
    permuted by the pivot swaps, so a tie depends on every slot, not only on the two that are swapped.
  - What to change: raise or lower counts in the replay until retail's order comes out, then look for source
    that adds that reference. A slot cannot have fewer references than retail's asm shows operands; it can
    have more, because the count is taken before equal tails are merged (`shadow = 1` in two arms, one
    store in the asm).
  - [likely] In 0x4208f0 (`terrain_mask` against `terrain_moved`) the smallest such change is one more merged
    reference to `shadow_grounding` and one to `terrain_moved`'s slot. No source form found yet: still a stub.
- [confirmed] **A vector the original keeps on the stack, ours forwards away**: build
  `Vec v(1, 1, 1, 1)`, then `v.x *= <the whole f64 product>` per component; the second write keeps
  the slot. A named `f32` factor adds a store and reload (0x00516e90).
- [confirmed] **Two 16-byte locals in swapped slots**: declare them as one array, `f32 ends[2][4]`;
  order and names change nothing (0x00516e90). Try on any swapped pair of equal size.
- [confirmed] **Extra stack frame (`sub esp, N`) in a small maths function** means
  address-taken locals, i.e. a same-TU helper like `NuVecSub(&tmp, ...)` was
  inlined, not hand-written temporaries.
- [confirmed] **Dead parameter home slots get reused for locals**, and which local lands
  there is not declaration order.
- [confirmed] **Local initialisers are stored in declaration order, floats first.**
  Reordering declarations fixes the store order.
- [confirmed] **Local declaration order** decides `mov ebx, 1` vs `lea ebx, [ebp+1]` and
  the order initial values are stored.
- [confirmed] **Frame order of local structs** follows neither declaration order nor
  names; try an array (`nuvec_s v[2]`, OpponentAngle).
- [confirmed] **A float spill slot between two vectors** is a `nuvec_s` local with only x
  and z used (MaulShouldRunAway).
- [confirmed] **Action prologues**: initialise every local (`x = NULL; y = 1;`) before
  the `flags` check.
- [confirmed] **An address-taken local in an inner scope** reuses a dead parameter's
  home slot.
- [confirmed] **Struct/matrix locals at function scope vs an inner block** change how
  their stores interleave with argument pushes (and can stop a tail call).
- [confirmed] **Dead locals matter**: an unused `T *p = &arr[i];` flipped base/index order
  in the addressing (Signals_Load); dead initialisers in front of a pointer do too (0x632a00).
- [confirmed] **Unexplained gaps between vectors**: a 16-byte aligned vector class with operators, and
  locals of one kind as one array (`ends[2][2]`, `cnt[2]`) (0x5aa370).
- [confirmed] **Same-named vectors are one per branch or one at function scope**; the frame size tells which
  (0x632a00, 0x480420).
- [confirmed] **A local in the wrong slot can be an existing variable reused** (`acceleration` also holds
  gravity, 0x4cffa0).
- [confirmed] **A body repeated in `if` / `else if`** adds the one reference that orders the rest (0x4d9330).
- [confirmed] **Locals split into an inner block can share a stack slot** (NuFrameEnd).
- [confirmed] **An initialised local array shares a later array's slot** unless its address is taken
  (0x64a130).
- [confirmed] **Type a parameter as the struct**, not as a `void *` copied to a local of that type
  (0x6afa10).
- [confirmed] **Float locals landing in dead parameter slots** mean the source used
  scalar floats, not a NUVEC (SplinePointAngles).
- [confirmed] **`x &= 10; if (x == 8)`** masks the parameter register in place;
  repeating `(x & 10)` copies it first (DrawRectRGBA).
- [confirmed] **A vector copy local at function scope** fixed store interleaving
  (GizSpinner_Find).
- [confirmed] **`nuvec_s *p = &v[i - 1]; NuVec4Set(dst, p->x, p->y, p->z, 1)`** gives the
  y/z stack temporaries (DrawRopeCurvedDC).
- [confirmed] **A 16-byte aligned local array** is `__declspec(align(16)) f32 a[32][4]`.
- [confirmed] **`i32 size = n * sizeof(T); memset(p, 0, size); addr += size;`**: without
  the local, `n` is reloaded after the memset (Game_Configure).
- [confirmed] **A ternary `d = c ? a : b` and an if/else assignment get different frame
  slots.**
- [confirmed] **A dead pointer local** (`AIPATHINFO *path_info`) moved a store ahead of
  a test (UpdateLastSafePosition).
- [open] **Dead parameter slots hold locals**: when the original's frame is smaller
  than ours, it is reusing an unused parameter's stack slot for a local
  (RotateVec, FullDeflectSize). Still open; reuse the parameter as the
  variable if it is dead.
- [confirmed] **VC8 reuses a dead pointer parameter's slot for a float local by itself**
  once the rest matches (RotateTerrain, DeRotatePoint). RotateVec still
  doesn't: the original loads `source` into esi between two NuSinApprox
  calls, freeing the slot.
- [confirmed] **Porting saga-pc's C++ to C, keep a mid-function declaration in an
  inner block at the same point**: `{ NUVEC local = *position; ... }` matched,
  while hoisting `local` to the top moved the `position` parameter load one
  instruction later (NewShadowHandelEx 0x577320; NewShadowEx 0x56b0a0, which
  declares it at the top in saga-pc too, matched at function scope).
- [confirmed] **Frame 4 bytes short and every later slot 4 low**: an address-taken count declared inside
  its `if` block shares a slot with a dead local. Declared at function scope it gets its own (0x0040d7a0).
- [confirmed] **A 12-byte vector result with a 4-byte hole behind it**, and an operator that writes `x`, `y`,
  `z` straight through the hidden pointer in an aligned frame: it returns a 16-byte class with an empty
  constructor (`NUVEC4 out; ...; return out;`), so `w` is never written (0x004a35f0, caller 0x004a40f0).
- [confirmed] **Every instruction right, dozens of slots off, around a call inlined twice**: both results go
  to one local declared at the top (`f32 d;`), not to a block local at each call (0x0065f4b0).
- [confirmed] **One slot off between a loop index and a float read in the loop**: no local for the float. `if ((f32)p->at[i] < best) best = (f32)p->at[i];` lets VC8 make the temporary itself (0x0063d1f0).
