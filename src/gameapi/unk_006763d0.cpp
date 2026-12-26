// gameapi/unk_006763d0.cpp: the Mac's Puzzle file (Puzzle_PreLoad ..
// Puzzle_Draw), real name unknown. It starts at 0x676300 with this file's
// copies of the header statics and ends at 0x678b90.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec_api.h"
#include "anim_unk.h"
#include "gameapi_types.h"
#include "gizmo_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#pragma intrinsic(memcpy)

extern f32 FRAMETIME;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00676300
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00676320
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006763c0
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x006763d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006763d0(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
}

typedef struct PUZZLE_s {
  char name[0x10]; // 0x00
  nuvec_s pos;     // 0x10
  u8 pad1c[0x34 - 0x1c];
  nuvec_s v34; // 0x34
  nuvec_s v40; // 0x40
  f32 f4c;     // 0x4c
  u8 pad50[0x54 - 0x50];
  u16 active : 1;  // 0x54
  u16 visible : 1; // 0x54 bit 1
  u16 solved : 1;  // 0x54 bit 2
  u16 b3 : 3;      // 0x54 bits 3-5
  u16 b6 : 4;      // 0x54 bits 6-9
  u8 pad56[0x5a - 0x56];
  u16 s5a; // 0x5a
  u16 s5c; // 0x5c, angle
  u8 pad5e[0x94 - 0x5e];
} PUZZLE;

typedef struct PUZZLESYS_s {
  PUZZLE *puzzles;        // 0x00
  i32 count;              // 0x04
  nuhspecial_s pieces[9]; // 0x08
} PUZZLESYS;

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name);
int NuSpecialExistsFn(nuhspecial_s *sp);

// GLOBAL: LEGOBATMAN 0x00a958ac
extern nugscn_s *things_scene;
// GLOBAL: LEGOBATMAN 0x00ad2a58
extern nuhspecial_s g_puzzleTarget;
// GLOBAL: LEGOBATMAN 0x00ad2a64
extern nuhspecial_s g_puzzleGlow;

extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);

// FUNCTION: LEGOBATMAN 0x006763f0
void Puzzle_PreLoad(void *world_ptr, void *unused) {
  char name[0x20];
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->puzzle_sys != NULL) {
    i32 i = 0;
    nuhspecial_s *piece = world->puzzle_sys->pieces;
    for (; i < 9; i++, piece++) {
      sprintf(name, "Ac_%d", i + 1);
      if (NuSpecialFind(world->scn140, piece, name, 1))
        NuSpecialSetVisibility(piece, 0);
    }
    if (!NuSpecialExistsFn(&g_puzzleTarget))
      NuSpecialFind(things_scene, &g_puzzleTarget, "Ac_Target", 0);
    if (!NuSpecialExistsFn(&g_puzzleGlow))
      NuSpecialFind(things_scene, &g_puzzleGlow, "Ac_Glow", 0);
  }
}

static f32 g_unk00968a6c = 0.2f;

struct Unk6764f0Obj {
  char pad0[0x50];
  f32 f50;
  u16 f54;
  char pad56[0xc];
  u8 b62[9];
};

// FUNCTION: LEGOBATMAN 0x006764d0
void Unk_006764d0(void *unused, Unk6764f0Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++)
      o->b62[i] = (u8)i;
  }
}

// FUNCTION: LEGOBATMAN 0x006764f0
void Unk_006764f0(void *unused, Unk6764f0Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++) {
      o->b62[i] = (u8)i;
    }
  }
  o->f50 = g_unk00968a6c;
  o->f54 |= 4;
}

struct Unk676750Obj {
  char pad0[0x62];
  signed char b62[9];
  char pad6b[0x8a - 0x6b];
  signed char f8a;
  i32 Check();
};

struct Unk676520Obj {
  u8 pad0[0x62];
  u8 grid[9]; // 0x62
  u8 pad6b[0x8a - 0x6b];
  u8 b8a;
  u8 pad8b;
  u8 b8c;
  u8 b8d;
  u8 b8e;
  u8 b8f;
  u8 pad90;
  u8 b91;
};

// FUNCTION: LEGOBATMAN 0x00676520
static void Unk_FindGridEight(Unk676520Obj *o) {
  if (o != NULL) {
    int row, col, idx = 0;
    for (row = 0; row < 3; row++) {
      for (col = 0; col < 3; col++) {
        if (o->grid[idx] == 8) {
          o->b8a = idx;
          o->b8d = row;
          o->b8f = row;
          o->b8c = col;
          o->b8e = col;
          o->b91 = 0xff;
          return;
        }
        idx++;
      }
    }
  }
}

struct PuzzleItemView0094 {
  char pad0[0x10];
  nuvec_s pos10;
  char pad1c[0x34 - 0x1c];
  nuvec_s pos34;
  char pad40[0x54 - 0x40];
  u16 flags54;
  char pad56[0x94 - 0x56];
};
struct PuzzleSysView0094 {
  PuzzleItemView0094 *items;
  i32 count;
};
struct PuzzleWorldInfoView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleWorldView {
  char pad0[0x52fc];
  PuzzleSysView0094 *puzzle;
};
struct PuzzleObjView {
  char pad0[0x19c];
  nuvec_s pos19c;
};
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
float NuVecXZDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
float NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);

// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;

// FUNCTION: LEGOBATMAN 0x00676580
PuzzleItemView0094 *FUN_00676580(PuzzleWorldInfoView *info, nuvec_s *pos,
                                 f32 *dist_out, nuvec_s *pos_out) {
  f32 best = g_unk00851344;
  PuzzleItemView0094 *found = 0;
  if (info->puzzle == 0 || info->puzzle->items == 0) {
    return 0;
  }
  PuzzleItemView0094 *item = info->puzzle->items;
  for (i32 i = 0; i < info->puzzle->count; i++, item++) {
    f32 d = NuVecDistSqr(pos, &item->pos10, 0);
    if (d < best) {
      best = d;
      found = item;
    }
  }
  if (dist_out != 0) {
    *dist_out = best;
  }
  if (pos_out != 0 && found != 0) {
    NuVecDistSqr(pos, &found->pos10, 0);
    *pos_out = found->pos10;
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x00676650
static PuzzleItemView0094 *FUN_00676650(char *obj) {
  PuzzleWorldInfoView *info =
      (PuzzleWorldInfoView *)WorldInfo_CurrentlyActive();
  if (info == 0 || info->puzzle == 0 || info->puzzle->items == 0) {
    return 0;
  }
  PuzzleItemView0094 *it = info->puzzle->items;
  if (it == 0) {
    return 0;
  }
  f32 best = *(f32 *)(obj + 0xac) * 2.5;
  i32 i;
  i32 found = -1;
  best = best * best;
  for (i = 0; i < ((PuzzleWorldView *)WORLD)->puzzle->count; i++) {
    if (!(it->flags54 & 4) && (it->flags54 & 1) && (it->flags54 & 2)) {
      f32 d = NuVecXZDistSqr(&((PuzzleObjView *)obj)->pos19c, &it->pos34, 0);
      if (d < best) {
        best = d;
        found = i;
      }
    }
    it++;
  }
  if (found != -1) {
    return &((PuzzleWorldView *)WORLD)->puzzle->items[found];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00676740
static void Unk_00676740(PuzzleItemView0094 *item) { item->flags54 |= 4; }

// Keeps Unk_00676740 alive until its callers are in this file.
void Unk_InlineUser_00676740(PuzzleItemView0094 *item) { Unk_00676740(item); }

// FUNCTION: LEGOBATMAN 0x00676750
i32 Unk676750Obj::Check() {
  if (this == 0) {
    return 0;
  }
  for (i32 i = 0; i < 9; i++) {
    if (i != f8a && b62[i] != i) {
      return 0;
    }
  }
  return 1;
}

struct Unk676780Obj {
  char pad0[0x50];
  f32 f50;
  u16 f54;
  char pad56[0x62 - 0x56];
  signed char grid[9]; // 0x62
  char pad6b[0x8a - 0x6b];
  signed char f8a;
  signed char f8b;
  signed char f8c;
  signed char f8d;
  signed char f8e;
  signed char f8f;
  signed char f90;
  signed char f91;
};

// GLOBAL: LEGOBATMAN 0x00968a7c
static i32 g_unk00968a7c = 1;

// Moves the cursor of the sliding puzzle one step (dir 0..3) and swaps the
// piece under it with the picked one. The original takes obj in eax, dir in
// esi (/GL register convention); the same-file caller is Unk_PuzzleShuffle.
// FUNCTION: LEGOBATMAN 0x00676780
static void Unk_PuzzleStep(Unk676780Obj *o, i32 dir) {
  if (o == NULL) {
    return;
  }
  signed char oldc = o->f8c;
  signed char oldb = o->f8d;
  if (g_unk00968a7c != 0) {
    if (dir == 0) {
      o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
      goto moved;
    }
    if (dir == 1) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
      goto moved;
    }
    if (dir == 2) {
      o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
      goto moved;
    }
    if (dir == 3) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
      goto moved;
    }
    return;
  } else {
    if (dir == 0) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
    } else if (dir == 1) {
      o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
    } else if (dir == 2) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
    } else if (dir == 3) {
      o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
    } else {
      return;
    }
  }
moved:
  if (o->f8c == oldc && o->f8d == oldb) {
    return;
  }
  o->f8e = oldc;
  i32 idx = o->f8d * 3 + o->f8c;
  o->f8f = oldb;
  o->f91 = o->grid[idx];
  o->f90 = o->f8a;
  o->f8b = idx;
  o->grid[o->f8b] = o->grid[o->f8a];
  o->grid[o->f90] = o->f91;
  o->f91 = -1;
  o->f50 = 0.0f;
}

struct Unk678170Target {
  char pad0[0x34];
  f32 f34;
  char pad38[4];
  f32 f3c;
};
struct Unk678170Obj {
  char pad0[0x5c];
  f32 f5c;
  char pad60[4];
  f32 f64;
  char pad68[0x9bc - 0x68];
  Unk678170Target *target;
  char pad9c0[0x1440 - 0x9c0];
  f32 f1440;
  char pad1444[4];
  f32 f1448;
};

struct Unk6768e0Obj {
  u8 pad0[0x62];
  u8 dst[9];
  u8 src[4][9];
};

// FUNCTION: LEGOBATMAN 0x006768e0
static void Unk_CopySlot(Unk6768e0Obj *o, u32 slot) {
  if (o != NULL && slot <= 3) {
    o->dst[0] = o->src[slot][0];
    o->dst[1] = o->src[slot][1];
    o->dst[2] = o->src[slot][2];
    o->dst[3] = o->src[slot][3];
    o->dst[4] = o->src[slot][4];
    o->dst[5] = o->src[slot][5];
    o->dst[6] = o->src[slot][6];
    o->dst[7] = o->src[slot][7];
    o->dst[8] = o->src[slot][8];
  }
}

// The reverse of Unk_CopySlot: stores the 9 bytes at +0x62 into slot `slot`.
// FUNCTION: LEGOBATMAN 0x00676940
static void Unk_StoreSlot(Unk6768e0Obj *o, u32 slot) {
  if (o != NULL && slot <= 3) {
    o->src[slot][0] = o->dst[0];
    o->src[slot][1] = o->dst[1];
    o->src[slot][2] = o->dst[2];
    o->src[slot][3] = o->dst[3];
    o->src[slot][4] = o->dst[4];
    o->src[slot][5] = o->dst[5];
    o->src[slot][6] = o->dst[6];
    o->src[slot][7] = o->dst[7];
    o->src[slot][8] = o->dst[8];
  }
}

int qrand(void);

// Random walk of the puzzle cursor: `count` steps, saving the first three
// layouts after the cursor has moved.
// FUNCTION: LEGOBATMAN 0x006769a0
static void Unk_PuzzleShuffle(Unk676780Obj *o, i32 count) {
  Unk676780Obj *p = o;
  i32 saved = 0;
  i32 i;
  if (count > 0 && p != NULL) {
    for (i = 0; i < count; i++) {
      Unk_PuzzleStep(p, qrand() / 21846);
      if (saved < 3 && i > 0) {
        Unk_StoreSlot((Unk6768e0Obj *)p, saved);
        saved++;
      }
    }
  }
}

#define SF_AT(p, o, T) (*(T *)((char *)(p) + (o)))

struct GAMECAMERA_s;
struct GameObject_s;
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *obj);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
struct Unk0062bf50;
struct Unk0062c450Obj;
struct Unk0062c450Target;
struct Unk5f10f0View;
bool IsUnk0062bf50Clear(Unk0062bf50 *p);
Unk0062c450Target *FUN_0062c450(Unk0062c450Obj *o);
i64 GetUnk5f10f0(GameObject_s *p);
u8 *Unk_005f40d0(u8 *obj, u64 need, u64 excl, i32 c, i32 b);
void Hint_SetComplete(i32 id);
i32 ObjLandReady(GameObject_s *obj);
void FUN_0062c880(char *obj, i32 item, i32 flag);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
extern GAMECAMERA_s *GameCam;
// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;
struct AIANTINODE;
AIANTINODE *AIAntinodeCreateSingleFrame(NUVEC *position, f32 radius);
f32 NuVecMagXZ(nuvec_s *v0);

// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x0095f728
extern u32 g_unk0095f728;
// GLOBAL: LEGOBATMAN 0x0095f72c
extern u32 g_unk0095f72c;
// GLOBAL: LEGOBATMAN 0x0095f734
extern u32 g_unk0095f734;
// GLOBAL: LEGOBATMAN 0x00968a70
static f32 g_unk00968a70 = 1.0f;
// GLOBAL: LEGOBATMAN 0x00968a74
static f32 g_unk00968a74 = 0.2f;
// GLOBAL: LEGOBATMAN 0x00960e20
extern i32 g_unk00960e20;
// GLOBAL: LEGOBATMAN 0x00960e24
extern i32 g_unk00960e24;
// GLOBAL: LEGOBATMAN 0x00960e28
extern i32 g_unk00960e28;
// GLOBAL: LEGOBATMAN 0x00961ac8
extern i16 g_unk00961ac8;
// GLOBAL: LEGOBATMAN 0x00ad2a70
static u8 g_unk00ad2a70;

// GLOBAL: LEGOBATMAN 0x0095f740
extern u32 g_unk0095f740;
// GLOBAL: LEGOBATMAN 0x0095f744
extern u32 g_unk0095f744;
// GLOBAL: LEGOBATMAN 0x0095f748
extern u32 g_unk0095f748;
// GLOBAL: LEGOBATMAN 0x0095f74c
extern u32 g_unk0095f74c;
// GLOBAL: LEGOBATMAN 0x00968a78
static f32 g_unk00968a78 = 0.9f;

struct Unk676fc0Part {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x18];
  nuvec_s target; // 0x34
  char pad40[0x10];
  f32 f50;       // 0x50
  u16 b0 : 1;    // 0x54
  u16 b1 : 1;    // 0x54 bit 1
  u16 b2 : 1;    // 0x54 bit 2
  u16 b3 : 1;    // 0x54 bit 3
  u16 b4 : 1;    // 0x54 bit 4
  u16 b5 : 1;    // 0x54 bit 5
  u16 state : 4; // 0x54 bits 6-9
  u16 count : 4; // 0x54 bits 10-13
  u16 b14 : 1;   // 0x54 bit 14
  u16 b15 : 1;   // 0x54 bit 15
  u16 f56;       // 0x56
  u16 f58;       // 0x58
  char pad5a[0x8];
  i8 board[9]; // 0x62
  char pad6b[0x1b];
  i8 cells[4]; // 0x86
  i8 blank;    // 0x8a
  i8 step;     // 0x8b
  i8 x;        // 0x8c
  i8 y;        // 0x8d
  i8 prev_x;   // 0x8e
  i8 prev_y;   // 0x8f
  i8 from;     // 0x90
  u8 piece;    // 0x91
};

#define PAD_AT(o) SF_AT(o, 0x112c, char *)
// A direction counts when it is held or was just pressed.
#define PAD_DIR(o, mask)                                                       \
  (((SF_AT(PAD_AT(o), 0x10, u32) & mask) || (SF_AT(PAD_AT(o), 8, u32) & mask)) \
       ? 1                                                                     \
       : 0)
#define PUZZLE_DEC(v) ((v) - 1 <= 0 ? 0 : (v) - 1)
#define PUZZLE_INC(v) ((v) + 1 < 2 ? (v) + 1 : 2)

// Steps the puzzle `obj` is using (its part at +0x9bc): moves the cursor with
// the pad, then slides the picked piece / plays the solve animation.
// FUNCTION: LEGOBATMAN 0x00676a00
static void FUN_00676a00(char *obj, Unk676fc0Part *part) {
  nuvec_s delta = v000;
  i32 left, right, up, down;
  if (obj != NULL && part != NULL) {
    if (part->b0) {
      NuVecSub((NUVEC *)&delta, (NUVEC *)&part->target, (NUVEC *)&part->pos);
      f32 radius = NuVecMagXZ(&delta);
      AIAntinodeCreateSingleFrame((NUVEC *)&part->pos, radius);
    }
    // Exact, but this spelling is a guess: a release assert that compiles to
    // __assume gives the first pad read its own address value, so that it does
    // not share its load with the later reads. A null pad would crash here.
    char *&pad = PAD_AT(obj);
    __assume(pad != 0);
    left = ((SF_AT(pad, 0x10, u32) & g_unk0095f748) ||
            (SF_AT(PAD_AT(obj), 8, u32) & g_unk0095f748))
               ? 1
               : 0;
    right = PAD_DIR(obj, g_unk0095f74c);
    if (left && right) {
      left = right = 0;
    }
    up = PAD_DIR(obj, g_unk0095f740);
    down = PAD_DIR(obj, g_unk0095f744);
    if (up && down) {
      up = down = 0;
    }
    switch (part->state) {
    case 0:
      if (part->f50 <= 0.0f) {
        i8 ox = part->x;
        i8 oy = part->y;
        if (g_unk00968a7c != 0) {
          if (left) {
            part->x = PUZZLE_DEC(part->x);
            goto stepped;
          }
          if (right) {
            part->x = PUZZLE_INC(part->x);
            goto stepped;
          }
          if (up) {
            part->y = PUZZLE_DEC(part->y);
            goto stepped;
          }
          if (down) {
            part->y = PUZZLE_INC(part->y);
            goto stepped;
          }
          return;
        } else {
          if (left) {
            part->x = PUZZLE_INC(part->x);
          } else if (right) {
            part->x = PUZZLE_DEC(part->x);
          } else if (up) {
            part->y = PUZZLE_INC(part->y);
          } else if (down) {
            part->y = PUZZLE_DEC(part->y);
          } else {
            return;
          }
        }
      stepped:
        if (part->x != ox || part->y != oy) {
          part->prev_x = ox;
          i32 slot = part->y * 3 + part->x;
          part->prev_y = oy;
          part->piece = part->board[slot];
          part->from = part->blank;
          part->step = slot;
          part->f50 = g_unk00968a6c;
        }
      } else {
        part->f50 -= FRAMETIME;
        if (!part->b2) {
          if (part->f50 <= 0.0f) {
            part->board[part->from] = part->piece;
            part->blank = part->step;
            part->board[part->blank] = -1;
            part->f50 = 0.0f;
            part->piece = 0xff;
            if (((Unk676750Obj *)part)->Check()) {
              part->b2 = 1;
              part->f50 = g_unk00968a6c;
            }
          }
        } else if (part->f50 <= 0.0f) {
          part->f50 = 0.0f;
          part->b0 = 0;
        }
      }
      break;
    case 1:
      switch (part->b5) {
      case 1:
        if (part->f50 > 0.0f) {
          part->f50 -= FRAMETIME;
          if (part->f50 <= g_unk00968a78 * 0.5) {
            if (part->step != -1) {
              u8 bit = 1 << part->step;
              if (!(g_unk00ad2a70 & bit)) {
                g_unk00ad2a70 |= bit;
                GameAudio_PlaySfx(0xa2, &part->pos, 0, 0);
              }
            }
          }
          if (part->f50 <= 0.0f) {
            if (part->step == -1) {
              part->f50 = g_unk00968a78;
              part->step = 0;
            } else {
              part->step++;
              if (part->step == (i8)part->count) {
                part->step = 0;
                part->f50 = g_unk00968a70 * 0.5;
                part->b5 = 0;
                part->b14 = 1;
                part->b15 = 0;
                part->x = 1;
                part->y = 1;
              } else {
                part->f50 = g_unk00968a78;
              }
            }
          }
        } else {
          part->b5 = 0;
          part->f50 = 0.0f;
          part->step = 0;
        }
        break;
      case 0:
        if (!part->b14) {
          if (left) {
            i32 ox = part->x;
            part->x = PUZZLE_DEC(part->x);
            if (ox != part->x) {
              goto moved;
            }
          } else if (right) {
            i32 ox = part->x;
            part->x = PUZZLE_INC(part->x);
            if (ox != part->x) {
              goto moved;
            }
          } else if (up) {
            i32 oy = part->y;
            part->y = PUZZLE_DEC(part->y);
            if (oy != part->y) {
              goto moved;
            }
          } else if (down) {
            i32 oy = part->y;
            part->y = PUZZLE_INC(part->y);
            if (oy != part->y) {
            moved:
              GameAudio_PlaySfx(0xa6, &part->pos, 0, 0);
            }
          }
        }
        if (part->f50 > 0.0f) {
          part->f50 -= FRAMETIME;
        }
        if (part->f50 <= 0.0f) {
          if (part->b14) {
            part->b14 = 0;
          }
          if (part->b4) {
            part->f50 = g_unk00968a70;
            part->b4 = 0;
            part->b5 = 1;
            part->f58 = 0;
            part->f56 = 0;
            part->step = -1;
            g_unk00ad2a70 = 0;
          } else if (part->b3) {
            part->b3 = 0;
            part->b15 = 1;
            part->f58 |= 1 << part->cells[part->step];
            part->f50 = g_unk00968a70;
          } else {
            part->f50 = 0.0f;
          }
        }
        if (part->f50 == 0.0f && part->b15) {
          part->b0 = 0;
          part->b2 = 1;
        }
        break;
      }
      break;
    }
  }
}

// Sliding-puzzle player state machine: grabs the puzzle (the character that
// matches g_unk00960564 is the one currently at it), steps its pieces and
// lets go again.
// FUNCTION: LEGOBATMAN 0x00676fc0
void FUN_00676fc0(GameObject_s *obj_, i32 hold) {
  char *obj = (char *)obj_;
  nuvec_s vec = v000;
  WORLDINFO_s *world;
  u32 a;
  u32 b;
  u32 had;
  world = WorldInfo_CurrentlyActive();
  if (obj == NULL || world == NULL || g_unk00960564 == -1) {
    return;
  }
  b = SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f72c;
  a = SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f728;
  had = (SF_AT(obj, 0x1418, u32) >> 0x14) & 1;
  SF_AT(obj, 0x1418, u32) &= 0xffefffff;
  if (SF_AT(obj, 0x9db, i8) == g_unk00960564) {
    Unk676fc0Part *part;
    if ((PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) & 0x100000) !=
        0) {
      i32 slot;
      if (Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 0) == NULL) {
        SF_AT(obj, 0x9db, u8) = 0xff;
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
        return;
      }
      slot = SF_AT(obj, 0x9d0, i16);
      if (SF_AT(SF_AT(SF_AT(obj, 0x50, char *), 0xc, char *), slot * 4, i32) !=
              0 &&
          AnimPlaying((ANIMPACKET_s *)(obj + 8), slot, 1, 0) == NULL) {
        return;
      }
      SF_AT(obj, 0x98c, f32) += FRAMETIME;
      part = SF_AT(obj, 0x9bc, Unk676fc0Part *);
      if (part != NULL && (!part->b2 || part->b0) &&
          (SF_AT(SF_AT(obj, 0x112c, char *), 8, u32) & g_unk0095f734) == 0) {
        if (hold == 0 && b == 0 && a == 0) {
          FUN_00676a00(obj, part);
        } else {
          switch (part->state) {
          case 0:
            if (part->b5 < 3) {
              Unk_CopySlot((Unk6768e0Obj *)part, 2 - part->b5);
              SF_AT(obj, 0x9bc, Unk676fc0Part *)->b5 -= 1;
            } else {
              Unk_006764f0(world, (Unk6764f0Obj *)part);
            }
            break;
          case 1: {
            Unk676fc0Part *p = SF_AT(obj, 0x9bc, Unk676fc0Part *);
            if ((hold != 0 || a != 0 || b != 0) && p->f50 == 0.0f) {
              i32 cell = p->y * 3 + p->x;
              if (cell == p->cells[p->step]) {
                p->f50 = g_unk00968a74;
                p->f56 |= 1 << cell;
                if (p->step == (i8)(p->count - 1)) {
                  p->b3 = 1;
                  GameAudio_PlaySfx(0xa5, &p->pos, 0, 0);
                } else {
                  GameAudio_PlaySfx(0xa3, &p->pos, 1, 0);
                  p->step += 1;
                }
              } else {
                p->b4 = 1;
                GameAudio_PlaySfx(0xa4, &p->pos, 0, 0);
                p->f50 = g_unk00968a70;
              }
            }
            break;
          }
          }
        }
      } else {
        SF_AT(obj, 0x9ed, u8) |= 1;
        SF_AT(obj, 0x9db, u8) = 0xff;
        if (part != NULL) {
          part->f50 = g_unk00968a74;
          part->f58 = 0;
          part->f56 = 0;
          part->step = -1;
          g_unk00ad2a70 = 0;
          part->b4 = 0;
          part->b5 = 1;
        }
      }
      part = SF_AT(obj, 0x9bc, Unk676fc0Part *);
      if (part != NULL && part->b2) {
        Hint_SetComplete(g_unk00960e28);
      }
      if (SF_AT(obj, 0x9db, i8) == -1) {
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      }
      return;
    }
    SF_AT(obj, 0x9db, u8) = 0xff;
    GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
    return;
  }
  if (((i32 (*)(char *, i32))IsUnk0062bf50Clear)(obj, 0x1f) != 0) {
    PuzzleItemView0094 *item = FUN_00676650(obj);
    if (item != NULL) {
      FUN_0062c880(obj, (i32)item, 0x1f);
    }
  }
  if (SF_AT(obj, 0xb64, i32) != 0 && SF_AT(obj, 0xb82, u8) == 0x1f) {
    char *target = (char *)FUN_0062c450((Unk0062c450Obj *)obj);
    if (target != NULL) {
      SF_AT(obj, 0x1418, u32) |= 0x100000;
      if (had == 0) {
        Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 0);
      }
      if (hold != 0 && SF_AT(obj, 0x24d, u8) != 0 &&
          ObjLandReady((GameObject_s *)obj) != 0 &&
          (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)obj) &
           0x100000) != 0) {
        if ((GetUnk5f10f0((GameObject_s *)obj) & 0x100000) == 0) {
          Unk_005f40d0((u8 *)obj, 0x100000, 0, 1, 1);
          return;
        }
        SF_AT(obj, 0x9db, u8) = (u8)g_unk00960564;
        SF_AT(obj, 0x9bc, char *) = target;
        SF_AT(obj, 0x9d0, i16) = g_unk00961ac8;
        SF_AT(obj, 0x98c, f32) = 0.0f;
        NuVecSub((NUVEC *)&vec, (NUVEC *)(target + 0x10),
                 (NUVEC *)(obj + 0x80));
        SF_AT(obj, 0x5a, u16) = (u16)NuAtan2D(vec.x, vec.z);
        Hint_SetComplete(g_unk00960e20);
        Hint_SetComplete(g_unk00960e24);
        GameCam_Blend(GameCam, 1.0f, 0.0f, 1);
      } else {
        SF_AT(obj, 0x1310, u32) |= 0x100;
      }
    }
  }
}

struct PuzzleItem {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x34 - 0x1c];
  nuvec_s target; // 0x34
  char pad40[0x50 - 0x40];
  f32 timer;       // 0x50
  u16 active : 1;  // 0x54
  u16 visible : 1; // 0x54 bit 1
  u16 solved : 1;  // 0x54 bit 2
  u16 b3 : 1;      // 0x54 bit 3
  u16 failed : 1;  // 0x54 bit 4
  u16 showing : 1; // 0x54 bit 5
  u16 type : 4;    // 0x54 bits 6-9
  u16 length : 4;  // 0x54 bits 10-13
  u16 fade_in : 1; // 0x54 bit 14
  u16 finish : 1;  // 0x54 bit 15
  u16 pressed;     // 0x56, one bit per cell
  u16 lit;         // 0x58, one bit per cell
  u16 x_rotation;  // 0x5a
  u16 y_rotation;  // 0x5c
  u16 target_xrot; // 0x5e
  u16 target_zrot; // 0x60
  i8 grid[9];      // 0x62
  char pad6b[0x86 - 0x6b];
  i8 sequence[4];  // 0x86
  i8 empty_cell;   // 0x8a
  i8 step;         // 0x8b
  i8 column;       // 0x8c
  i8 row;          // 0x8d
  i8 old_column;   // 0x8e
  i8 old_row;      // 0x8f
  i8 old_cell;     // 0x90
  i8 moving_piece; // 0x91
  char pad92[2];
};
struct PuzzleSys {
  PuzzleItem *items;
  i32 count;
  nuhspecial_s pieces[9]; // 0x08
};

extern nuvec_s v001;
extern f32 g_unk00a96020;
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxRotateY(numtx_s *m, i32 a);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxPreScaleVU0(numtx_s *m, nuvec_s *s);
void NuMtxPreScaleU(numtx_s *m, f32 s);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix, f32 alpha);
void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                       u32 colour);
void SetLevelLights(void *set, f32 scale);
void FloorTarget_Draw(WORLDINFO_s *world, nuvec_s *position, u16 x_rotation,
                      u16 z_rotation, f32 alpha, f32 scale, i32 object0,
                      i32 object1);

// Draws the puzzles: type 1 is the "repeat the sequence" board (cells glow),
// the others are the sliding puzzle (the empty cell is outlined).
// FUNCTION: LEGOBATMAN 0x006774c0
void Puzzles_Draw(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  nuvec_s min = v000;
  nuvec_s max = v000;
  nuvec_s pos = v000;
  nuvec_s piece_pos = v000;
  nuvec_s dest_pos = v000;
  nuvec_s offset = v000;
  nuvec_s scale = v001;
  PuzzleSys *sys = (PuzzleSys *)world->puzzle_sys;
  PuzzleItem *item = sys->items;
  numtx_s mtx;
  numtx_s box_mtx;
  numtx_s glow_mtx;
  nuhspecial_s *special;
  f32 width;
  f32 height;
  f32 left;
  f32 drop;
  f32 size;
  f32 blend;
  f32 pulse;
  f32 alpha;
  i16 cell;
  i32 row;
  i32 column;
  i32 i;
  NuFmod(g_unk00a96020, 5.0f);
  for (i = 0; i < sys->count; i++, item++) {
    if (item->visible) {
      NuSpecialGetBounds(sys->pieces, &min, &max);
      width = max.x - min.x;
      height = max.y - min.y;
      pos = v000;
      left = 0.0f - width;
      pos.y += height;
      size = width * 6.56168f;
      switch (item->type) {
      default:
        cell = 0;
        offset.x = width;
        drop = -height;
        offset.y = drop;
        for (row = 0; row < 3; row++) {
          pos.x = left;
          for (column = 0; column < 3; column++) {
            special = &sys->pieces[item->grid[cell]];
            if (item->moving_piece != -1 &&
                item->grid[cell] == item->moving_piece) {
              piece_pos.x = (item->old_column - 1) * width;
              piece_pos.y = item->old_row * drop + height;
              blend = 1.0 -
                      (NuCosApprox(-(
                           i32)((1.0f - item->timer * (1.0f / g_unk00968a6c)) *
                                -32768.0)) +
                       1.0) *
                          0.5;
              NuVecSub(&piece_pos, &piece_pos, &pos);
              dest_pos = piece_pos;
              NuVecScale(&piece_pos, &piece_pos, blend);
              NuVecSub(&dest_pos, &dest_pos, &piece_pos);
              NuVecAdd(&piece_pos, &piece_pos, &pos);
              NuVecAdd(&dest_pos, &dest_pos, &pos);
            } else {
              dest_pos = pos;
              piece_pos = pos;
            }
            NuMtxSetRotationX(&mtx, item->x_rotation);
            NuMtxRotateY(&mtx, item->y_rotation);
            NuMtxTranslate(&mtx, &item->pos);
            if (item->moving_piece != -1) {
              if (item->grid[cell] == item->moving_piece) {
                if (!item->solved && item->active) {
                  box_mtx = mtx;
                  NuMtxPreTranslate(&box_mtx, &dest_pos);
                  NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
                }
                box_mtx = mtx;
                NuMtxPreTranslate(&mtx, &piece_pos);
                NuSpecialDrawAt(special, &mtx);
              } else if (cell != item->empty_cell) {
                box_mtx = mtx;
                NuMtxPreTranslate(&mtx, &piece_pos);
                NuSpecialDrawAt(special, &mtx);
              }
            } else if (cell == item->empty_cell) {
              if (!item->solved && item->active) {
                box_mtx = mtx;
                NuMtxPreTranslate(&box_mtx, &dest_pos);
                NuRndrBoundingBox(&min, &max, &box_mtx, 0xff10cfcf);
              }
            } else {
              NuMtxPreTranslate(&mtx, &piece_pos);
              NuSpecialDrawAt(special, &mtx);
            }
            if (cell == 8) {
              special = &sys->pieces[8];
              NuMtxSetRotationX(&mtx, item->x_rotation);
              NuMtxRotateY(&mtx, item->y_rotation);
              NuMtxTranslate(&mtx, &item->pos);
              if (item->solved && item->active) {
                blend =
                    1.0 -
                    (NuCosApprox(-(i32)(item->timer * (1.0f / g_unk00968a6c) *
                                        -32768.0)) +
                     1.0) *
                        0.5;
                offset.z = (max.z - min.z) * blend + 0.0;
              } else if (item->solved && !item->active) {
                offset.z = 0.0f;
              } else {
                offset.z += (max.z - min.z) * 0.5;
              }
              NuMtxPreTranslate(&mtx, &offset);
              NuSpecialDrawAt(special, &mtx);
            }
            pos.x += width;
            cell++;
          }
          pos.y -= height;
        }
        break;
      case 1:
        cell = 0;
        for (row = 0; row < 3; row++) {
          pos.x = left;
          for (column = 0; column < 3; column++) {
            special = &sys->pieces[cell];
            NuMtxSetRotationX(&mtx, item->x_rotation);
            NuMtxRotateY(&mtx, item->y_rotation);
            NuMtxTranslate(&mtx, &item->pos);
            NuMtxPreTranslate(&mtx, &pos);
            alpha = 0.0f;
            if (item->showing) {
              if (item->step != -1 && cell == item->sequence[item->step]) {
                f32 magnitude;
                alpha = NuCosApprox(
                    -(i32)(item->timer * (1.0f / g_unk00968a78) * -32768.0));
                *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                alpha = (1.0f - magnitude) * 0.75 + 0.0;
              }
            } else if (item->pressed & (1 << cell)) {
              if (item->failed) {
                if (item->timer > 0.0f) {
                  f32 magnitude;
                  alpha = NuCosApprox(
                      -(i32)(item->timer * (1.0f / g_unk00968a70) * -32768.0));
                  *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                  alpha = 1.0f - (1.0f - magnitude);
                }
              } else if (item->lit & (1 << cell)) {
                if (item->finish) {
                  if (item->timer > 0.0f) {
                    alpha = (1.0 - (NuCosApprox(-(i32)(item->timer *
                                                       (1.0f / g_unk00968a70) *
                                                       -32768.0)) +
                                    1.0) *
                                       0.5) *
                                0.75 +
                            0.0;
                  }
                } else {
                  alpha += 0.75;
                }
              } else if (item->timer > 0.0f) {
                alpha =
                    (1.0 - (1.0 - (NuCosApprox(-(i32)(item->timer *
                                                      (1.0f / g_unk00968a74) *
                                                      -32768.0)) +
                                   1.0) *
                                      0.5)) *
                        0.75 +
                    0.0;
              } else {
                alpha += 0.75;
                item->lit |= 1 << cell;
              }
            } else if (item->failed) {
              if (item->timer > 0.0f) {
                f32 magnitude;
                alpha = NuCosApprox(
                    -(i32)(item->timer * (1.0f / g_unk00968a70) * -32768.0));
                *(i32 *)&magnitude = *(i32 *)&alpha & 0x7fffffff; // NuFabs
                alpha = 1.0f - (1.0f - magnitude);
              }
            }
            if (item->failed) {
              SetLevelLights(world->rtl_set, alpha);
            }
            NuSpecialDrawAt(special, &mtx);
            if (alpha != 0.0f) {
              scale.y = scale.x = scale.z = size;
              glow_mtx = mtx;
              NuMtxPreScaleVU0(&glow_mtx, &scale);
              scale.x = scale.y = 0.0f;
              scale.z = -0.0005f;
              NuMtxPreTranslate(&glow_mtx, &scale);
              if (item->failed) {
                if ((item->pressed & (1 << cell)) &&
                    item->timer >= g_unk00968a70 * 0.5) {
                  alpha *= 0.75;
                  NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
                }
              } else {
                NuSpecialDrawAtAlpha(&g_puzzleGlow, &glow_mtx, alpha);
              }
            }
            pos.x += width;
            cell++;
          }
          pos.y -= height;
        }
        SetLevelLights(world->rtl_set, 1.0f);
        if (item->active) {
          pos = v000;
          pos.x -= width;
          pos.y += height;
          pos.x += item->column * width;
          pos.y -= item->row * height;
          NuMtxSetRotationX(&mtx, item->x_rotation);
          NuMtxRotateY(&mtx, item->y_rotation);
          NuMtxTranslate(&mtx, &item->pos);
          NuMtxPreTranslate(&mtx, &pos);
          NuMtxPreScaleU(&mtx, size);
          if (item->finish) {
            if (item->timer > 0.0f) {
              pulse = 1.0 -
                      (NuCosApprox(-(i32)(item->timer * (1.0f / g_unk00968a70) *
                                          -32768.0)) +
                       1.0) *
                          0.5;
            } else {
              pulse = 0.0f;
            }
          } else if (item->showing && !item->fade_in) {
            pulse = 0.0f;
          } else if (item->fade_in) {
            pulse =
                1.0 -
                (NuCosApprox((i32)(item->timer * (1.0 / (g_unk00968a70 * 0.5)) *
                                       16384.0 +
                                   32768.0)) +
                 1.0);
          } else if (item->failed) {
            pulse = NuCosApprox(
                        (i32)(item->timer * (1.0f / g_unk00968a70) * 16384.0 +
                              32768.0)) +
                    1.0;
          } else {
            pulse = 1.0f;
          }
          if (NuSpecialExistsFn(&g_puzzleTarget)) {
            NuMtxPreScaleU(&mtx, pulse);
            NuSpecialDrawAt(&g_puzzleTarget, &mtx);
          }
        }
        break;
      }
      if (item->active && !item->solved) {
        FloorTarget_Draw(world, &item->target, item->target_xrot,
                         item->target_zrot, 1.0f, 1.0f, -1, -1);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00678170
i32 FUN_00678170(Unk678170Obj *o) {
  Unk678170Target *t = o->target;
  o->f1440 = (t->f34 - o->f5c) * 5.0;
  o->f1448 = (t->f3c - o->f64) * 5.0;
  return 0;
}

typedef struct PUZZLEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} PUZZLEPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

// GLOBAL: LEGOBATMAN 0x00968a80
static char *Puzzle_OutputName[1] = {"Solved"};

// FUNCTION: LEGOBATMAN 0x006781b0
void *Puzzle_AllocateProgress(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(PUZZLEPROGRESS));
}

// FUNCTION: LEGOBATMAN 0x006781d0
void Puzzle_ClearProgress(void *world, void *progress_ptr) {
  PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

// FUNCTION: LEGOBATMAN 0x006781f0
void Puzzle_StoreProgress(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  Puzzle_ClearProgress(NULL, progress);
  if (world == NULL)
    return;
  PUZZLE *puzzle = world->puzzle_sys->puzzles;
  if (puzzle != NULL) {
    for (i32 i = 0; i < world->puzzle_sys->count; i++, puzzle++) {
      if (i >= 4)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!puzzle->visible)
        progress->visible[word] &= ~bit;
      if (!puzzle->active)
        progress->active[word] &= ~bit;
    }
  }
}

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

extern "C" nuvec_s ShadNorm;
extern f32 g_unk009ca98c;
extern const f64 g_unk00851338;
extern const f64 g_unk00851370;
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
extern "C" void NewTerrPlatformsOff(void);
f32 GameShadow(struct GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);

struct PuzzleView {
  u8 pad0[0x34];
  nuvec_s v34;
  u8 pad40[0x50 - 0x40];
  f32 f50;
  u8 pad54[0x56 - 0x54];
  u16 s56;
  u8 pad58[0x5e - 0x58];
  u16 s5e;
  u16 s60;
  u8 b62[9];
  u8 pad6b[0x86 - 0x6b];
  u8 b86[4];
  u8 pad8a;
  u8 b8b;
  u8 b8c;
  u8 b8d;
  u8 pad8e[2];
  u8 b90;
};

// FUNCTION: LEGOBATMAN 0x00678280
void Puzzle_InitShadow(PUZZLE *puzzle) {
  PuzzleView *v = (PuzzleView *)puzzle;
  char order[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, -1};
  char n = 9;
  NewTerrPlatformsOff();
  f32 h = GameShadow(0, &v->v34, g_unk009ca98c, -1);
  v->v34.y = h;
  if (h != g_unk00851338) {
    v->v34.y = h + g_unk00851370;
    FindAnglesZX(&ShadNorm, &v->s5e, &v->s60);
  }
  *(u16 *)((u8 *)puzzle + 0x54) &= 0x3fdb;
  switch ((*(u16 *)((u8 *)puzzle + 0x54) >> 6) & 0xf) {
  case 1:
    v->f50 = g_unk00968a78;
    *(u16 *)((u8 *)puzzle + 0x54) =
        (*(u16 *)((u8 *)puzzle + 0x54) & 0xd3ff) | 0x1000;
    v->b8c = 1;
    v->b8d = 1;
    v->b8b = 0xff;
    g_unk00ad2a70 = 0;
    for (i32 i = 0; i < 9; i++)
      v->b62[i] = i;
    *(u16 *)((u8 *)puzzle + 0x54) |= 0x20;
    v->b8c = 1;
    v->b8d = 1;
    v->b90 = 0;
    memset(&v->b86[0], -1, 4);
    for (i32 i = 0; i < 4; i++) {
      char k = (char)(qrand() / (0xffff / n + 1));
      v->b86[i] = order[k];
      for (i32 j = k; j < n; j++)
        order[j] = order[j + 1];
      n--;
    }
    v->s56 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00678420
void Puzzles_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  PUZZLEPROGRESS *progress = (PUZZLEPROGRESS *)progress_ptr;
  if (world == NULL)
    return;
  PUZZLE *puzzle = world->puzzle_sys->puzzles;
  if (puzzle != NULL) {
    for (i32 i = 0; i < world->puzzle_sys->count; i++, puzzle++) {
      Puzzle_InitShadow(puzzle);
      if (progress != NULL && i < 4) {
        i32 word = i / 32;
        u32 bit = 1 << (i & 31);
        puzzle->visible = (progress->visible[word] & bit) != 0;
        puzzle->active = (progress->active[word] & bit) != 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006784c0
i32 Puzzles_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  nuvec_s offset = v000;
  PUZZLE *puzzle;
  i32 version;
  i32 count;
  i32 i;

  if (world->puzzle_sys == NULL || world->puzzle_sys->puzzles == NULL ||
      world->puzzle_sys->count != 0)
    return 0;
  version = EdFileReadInt();
  count = EdFileReadInt();
  world->puzzle_sys->count = 0;
  puzzle = world->puzzle_sys->puzzles;
  for (i = 0; i < count; i++, puzzle++) {
    i32 len = EdFileReadChar();
    EdFileRead(puzzle->name, len);
    EdFileReadNuVec(&puzzle->pos);
    puzzle->f4c = EdFileReadFloat();
    puzzle->b6 |= (u8)EdFileReadChar();
    puzzle->s5a = EdFileReadUnsignedShort();
    puzzle->s5c = EdFileReadUnsignedShort();
    if (version >= 3)
      EdFileReadNuVec(&puzzle->v40);
    else
      puzzle->v40 = puzzle->pos;
    if (version >= 4) {
      EdFileReadNuVec(&puzzle->v34);
    } else {
      offset = v000;
      offset.z = 0.35f;
      NuVecRotateY(&offset, &offset, puzzle->s5c + 0x8000);
      NuVecAdd(&puzzle->v34, &offset, &puzzle->pos);
    }
    world->puzzle_sys->count++;
  }
  for (i = 0; i < world->puzzle_sys->count; i++) {
    puzzle = &world->puzzle_sys->puzzles[i];
    puzzle->active = 1;
    puzzle->visible = 1;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00678680
void *Puzzles_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  VARIPTR start = world->buf104;
  world->puzzle_sys = NULL;
  if (world->current_level->max_puzzles > 0) {
    world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
    world->puzzle_sys = (PUZZLESYS *)world->buf104.void_ptr;
    world->buf104.addr += sizeof(PUZZLESYS);
    if (world->puzzle_sys != NULL) {
      memset(world->puzzle_sys, 0, sizeof(PUZZLESYS));
      world->buf104.addr = (world->buf104.addr + 0xf) & ~0xf;
      world->puzzle_sys->puzzles = (PUZZLE *)world->buf104.void_ptr;
      world->buf104.addr += world->current_level->max_puzzles * sizeof(PUZZLE);
      memset(world->puzzle_sys->puzzles, 0,
             world->current_level->max_puzzles * sizeof(PUZZLE));
      return world->puzzle_sys->puzzles;
    }
    world->buf104 = start;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00678740
i32 Puzzle_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  return world != NULL ? world->current_level->max_puzzles : 0;
}

// FUNCTION: LEGOBATMAN 0x00678760
void Puzzle_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                      void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL && world->puzzle_sys != NULL &&
      world->puzzle_sys->puzzles != NULL) {
    for (i32 i = 0; i < world->puzzle_sys->count; i++)
      AddGizmo(gizmo_sys, type_id, NULL, &world->puzzle_sys->puzzles[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x006787c0
char *Puzzle_GetGizmoName(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return (char *)gizmo->object;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006787e0
i32 Puzzle_GetOutput(GIZMO *gizmo, i32 output_index, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL && output_index == 0 &&
      ((PUZZLE *)gizmo->object)->solved)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00678810
char *Puzzle_GetOutputName(GIZMO *gizmo, i32 output_index) {
  if ((u32)output_index <= 0)
    return Puzzle_OutputName[output_index];
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00678830
i32 Puzzle_GetNumOutputs(GIZMO *gizmo) { return 1; }

// FUNCTION: LEGOBATMAN 0x00678840
void Puzzle_Activate(GIZMO *gizmo, i32 active) {
  PUZZLE *puzzle = (PUZZLE *)gizmo->object;
  if (active)
    puzzle->active = 1;
  else
    puzzle->active = 0;
}

// FUNCTION: LEGOBATMAN 0x00678860
void Puzzle_SetVisibility(GIZMO *gizmo, i32 visible) {
  ((PUZZLE *)gizmo->object)->visible = visible;
}

// FUNCTION: LEGOBATMAN 0x00678880
i32 Puzzle_GetVisibility(GIZMO *gizmo) {
  if (gizmo != NULL && ((PUZZLE *)gizmo->object)->visible)
    return 1;
  return 0;
}

struct Unk006788a0Item {
  i16 type; // 0x00
  char pad2[0x16 - 2];
  u8 b16; // 0x16
};
struct Unk006788a0Obj {
  char pad0[0x1fc];
  u8 f1fc;
  char pad1fd[0x9db - 0x1fd];
  signed char b9db;
  char pad9dc[0x1310 - 0x9dc];
  u32 f1310;
};

extern GameObject_s *Player[8];

// FUNCTION: LEGOBATMAN 0x006788a0
i32 Unk_006788a0(Unk006788a0Item *item) {
  if (item->b16 != 0 || item->type == -1)
    return 0;
  for (i32 i = 0; i < 8; i++) {
    Unk006788a0Obj *o = (Unk006788a0Obj *)Player[i];
    if (o != NULL && (o->f1fc & 0x80) != 0) {
      if (g_unk00960564 != -1 && o->b9db == g_unk00960564) {
        if (item->type == g_unk00960e28)
          return 1;
      } else if (o->f1310 & 0x100) {
        if (PlayerItems_GetAllCarriedItemFlags((GameObject_s *)o) & 0x100000) {
          if (item->type == g_unk00960e24)
            return 1;
        } else if (item->type == g_unk00960e20) {
          return 1;
        }
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00678950
void Unk_00678950(void *unused, Unk676780Obj *o) {
  if (o != NULL) {
    for (i32 i = 0; i < 9; i++)
      o->grid[i] = i;
    o->f54 &= 0xfffb;
    o->f50 = 0.0f;
    Unk_PuzzleShuffle(o, 0x40);
  }
}

// FUNCTION: LEGOBATMAN 0x006789c0
void Puzzles_PostLoadUnk006789c0(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  PUZZLESYS *sys = world->puzzle_sys;
  if (sys == NULL)
    return;
  PUZZLE *puzzle = sys->puzzles;
  for (i32 i = 0; i < sys->count; i++, puzzle++) {
    puzzle->b6 = 1;
    switch (puzzle->b6) {
    case 1:
      break;
    default: {
      Unk676780Obj *o = (Unk676780Obj *)puzzle;
      o->f8a = 8;
      o->f8c = 2;
      o->f8d = 2;
      o->f8e = 2;
      o->f8f = 2;
      o->f91 = -1;
      o->f54 &= 0xbfff;
      Unk_00678950(world, o);
      Unk_FindGridEight((Unk676520Obj *)o);
    }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00968a64
static char *Puzzle_Prefix = "PZL_";

// GLOBAL: LEGOBATMAN 0x00968a84
i32 puzzle_gizmotype_id = -1;

// FUNCTION: LEGOBATMAN 0x00678a70
ADDGIZMOTYPE *Puzzle_RegisterGizmo(i32 type_id) {
  // GLOBAL: LEGOBATMAN 0x00ad2a78
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.prefix = Puzzle_Prefix;
  addtype.progress_size = 0;
  addtype.fns.early_update_fn = NULL;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  addtype.name = "Puzzle";
  addtype.fns.get_max_gizmos_fn = Puzzle_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = Puzzle_AddGizmos;
  addtype.fns.draw_fn = Puzzles_Draw;
  addtype.fns.get_gizmo_name_fn = Puzzle_GetGizmoName;
  addtype.fns.get_output_fn = Puzzle_GetOutput;
  addtype.fns.get_output_name_fn = Puzzle_GetOutputName;
  addtype.fns.get_num_outputs_fn = Puzzle_GetNumOutputs;
  addtype.fns.activate_fn = Puzzle_Activate;
  addtype.fns.set_visibility_fn = Puzzle_SetVisibility;
  addtype.fns.get_visibility_fn = Puzzle_GetVisibility;
  addtype.fns.allocate_progress_data_fn = Puzzle_AllocateProgress;
  addtype.fns.clear_progress_fn = Puzzle_ClearProgress;
  addtype.fns.store_progress_fn = Puzzle_StoreProgress;
  addtype.fns.reset_fn = Puzzles_Reset;
  addtype.fns.reserve_buffer_space_fn = Puzzles_ReserveBufferSpace;
  addtype.fns.load_fn = Puzzles_Load;
  addtype.fns.pre_load_fn = Puzzle_PreLoad;
  addtype.fns.post_load_fn = Puzzles_PostLoadUnk006789c0;
  puzzle_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00678b90
void Unk_00678b90(char *unused) {}
