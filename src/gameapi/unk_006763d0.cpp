// gameapi/unk_006763d0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gizmo_unk.h"

// FUNCTION: LEGOBATMAN 0x006763d0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_006763d0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// The rest of this TU is the Mac's Puzzle file (Puzzle_PreLoad ..
// Puzzle_Draw; Puzzle_RegisterGizmo at 0x678a70); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include <stddef.h>
#include <string.h>
#pragma intrinsic(memcpy)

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
  PUZZLE *puzzles; // 0x00
  i32 count;       // 0x04
  u8 pad8[0x74 - 8];
} PUZZLESYS;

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

// GLOBAL: LEGOBATMAN 0x00ab056c
extern nuvec_s v000;

extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);
void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

extern nuvec_s ShadNorm;
extern f32 g_unk009ca98c;
extern const f64 g_unk00851338;
extern const f64 g_unk00851370;
extern f32 g_unk00968a78;
extern u8 g_unk00ad2a70;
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

struct Unk6768e0Obj {
  u8 pad0[0x62];
  u8 dst[9];
  u8 src[4][9];
};

// GLOBAL: LEGOBATMAN 0x00968a7c
extern i32 g_unk00968a7c;

// Stand-in for 0x00676780 (lives in sfx_unk.cpp): gives FUN_00678950 its
// register convention.
static void Unk_PuzzleStep(Unk676780Obj *o, i32 dir) {
  if (o == NULL) {
    return;
  }
  signed char oldc = o->f8c;
  signed char oldb = o->f8d;
  if (g_unk00968a7c != 0) {
    if (dir == 0) {
    dec_c:
      o->f8c = o->f8c - 1 > 0 ? o->f8c - 1 : 0;
    } else if (dir == 1) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
    } else if (dir == 2) {
      goto dec_d;
    } else if (dir == 3) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
    } else {
      return;
    }
  } else {
    if (dir == 0) {
      o->f8c = o->f8c + 1 < 2 ? o->f8c + 1 : 2;
    } else if (dir == 1) {
      goto dec_c;
    } else if (dir == 2) {
      o->f8d = o->f8d + 1 < 2 ? o->f8d + 1 : 2;
    } else if (dir == 3) {
    dec_d:
      o->f8d = o->f8d - 1 > 0 ? o->f8d - 1 : 0;
    } else {
      return;
    }
  }
  if (o->f8c == oldc && o->f8d == oldb) {
    return;
  }
  i32 idx = o->f8d * 3 + o->f8c;
  o->f8e = oldc;
  o->f8f = oldb;
  o->f91 = o->grid[idx];
  o->f90 = o->f8a;
  o->f8b = idx;
  o->grid[idx] = o->grid[o->f8a];
  o->grid[o->f90] = o->f91;
  o->f91 = -1;
  o->f50 = 0.0f;
}

// Stand-in for 0x00676940 (lives in sfx_unk.cpp): gives FUN_00678950 its
// register convention.
static __declspec(noinline) void Unk_StoreSlot(Unk6768e0Obj *o, u32 slot) {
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

static __forceinline void Unk_PuzzleScramble(Unk676780Obj *o, i32 count) {
  i32 saved = 0;
  for (i32 n = 0; n < count; n++) {
    Unk_PuzzleStep(o, qrand() / 21846);
    if (saved < 3 && n > 0) {
      Unk_StoreSlot((Unk6768e0Obj *)o, saved);
      saved++;
    }
  }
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
unsigned __int64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
// GLOBAL: LEGOBATMAN 0x00960564
extern i32 g_unk00960564;
// GLOBAL: LEGOBATMAN 0x00960e20
extern i32 g_unk00960e20;
// GLOBAL: LEGOBATMAN 0x00960e24
extern i32 g_unk00960e24;
// GLOBAL: LEGOBATMAN 0x00960e28
extern i32 g_unk00960e28;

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
    Unk_PuzzleScramble(o, 0x40);
  }
}

// Stand-in for 0x00676520 (lives in sfx_unk.cpp): gives
// Puzzles_PostLoadUnk006789c0 its register convention.
static void Unk_FindGridEight(Unk676780Obj *o) {
  if (o != NULL) {
    int row, col, idx = 0;
    for (row = 0; row < 3; row++) {
      for (col = 0; col < 3; col++) {
        if (o->grid[idx] == 8) {
          o->f8a = idx;
          o->f8d = row;
          o->f8f = row;
          o->f8c = col;
          o->f8e = col;
          o->f91 = -1;
          return;
        }
        idx++;
      }
    }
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
      Unk_FindGridEight(o);
    }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x00968a64
static char *Puzzle_Prefix = "PZL_";

void Puzzles_Draw(void *world, void *unused, f32 dt);
void Puzzles_Reset(void *world, void *unused, void *progress);
void *Puzzles_ReserveBufferSpace(void *world);
i32 Puzzles_Load(void *world, void *unused);
void Puzzles_X25Unk006763f0(void);
void Puzzles_PostLoadUnk006789c0(void *world, void *unused);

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
  addtype.fns.pre_load_fn = (GIZMOPOSTLOADFN)Puzzles_X25Unk006763f0;
  addtype.fns.post_load_fn = Puzzles_PostLoadUnk006789c0;
  puzzle_gizmotype_id = type_id;
  return &addtype;
}

// FUNCTION: LEGOBATMAN 0x00678b90
void Unk_00678b90(void) {}
