// gameapi/unk_00649780.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "vtxtc1_unk.h"
// The rest of this TU is the Mac's TightRope file (TightRopes_Load ..
// TightRopes_RegisterGizmo 0x64ac10); callbacks named by their
// RegisterGizmo slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/numtx.h"
#include <stddef.h>
#include <stdlib.h>

struct Unk649e40Mtl {
  char pad0[0x40];
  u32 attrib;
  char pad44[0x70 - 0x44];
  f32 f70;
  u16 tex_id;
};

u16 g_unk00966a74[2] = {0xffff, 0xffff};
u16 *g_unk00966a78 = g_unk00966a74;
f32 g_unk00966a7c = 0.004f;
i32 g_unk00966a80 = 60;
static Unk649e40Mtl *g_unk00ad11d4 = 0;

static f32 NuFabs(f32 f);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVecZeroInline(f32 *v);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct TIGHTROPE_s {
  nuvec_s position; // 0x00
  nuvec_s end;      // 0x0c
  nuvec_s v18;      // 0x18
  nuvec_s v24;      // 0x24
  nuvec_s dir;      // 0x30
  char name[0x10];  // 0x3c
  u16 s4c;          // 0x4c
  u16 s4e;          // 0x4e
  u16 s50;          // 0x50
  u16 s52;          // 0x52
  u8 b54;           // 0x54
  u8 b55;           // 0x55
  i8 b56;           // 0x56
  u8 pad57;
  f32 length;     // 0x58
  u16 angle;      // 0x5c
  u8 visible : 1; // 0x5e
  u8 active : 1;  // 0x5e bit 1
  u8 steep : 1;   // 0x5e bit 2
  u8 users;       // 0x5f
  f32 appear;     // 0x60
} TIGHTROPE;

typedef struct TIGHTROPEPROGRESS_s {
  u32 active[1];  // 0x00
  u32 visible[1]; // 0x04
} TIGHTROPEPROGRESS;

extern i32 g_unk009604ec; // tightrope special moves
extern i32 g_unk009604f0;
extern i32 g_unk009604f4;
extern f32 FRAMETIME;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);
void PlaySfx(char *name, nuvec_s *position);
void AddLevelSfxFromName(char *sfx_name, i32 *sfx_ids, i32 *sfx_count,
                         i32 max_sfx);
extern "C" i32 EdFileReadInt(void);
extern "C" char EdFileReadChar(void);
extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);

i32 TightRopes_Load(void *world_ptr, void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count == 0) {
    i32 version = EdFileReadInt();
    world->tightrope_count = EdFileReadInt();
    for (i32 i = 0; i < world->tightrope_count; i++) {
      EdFileRead(world->tightropes[i].name, 0x10);
      EdFileReadNuVec(&world->tightropes[i].position);
      EdFileReadNuVec(&world->tightropes[i].end);
      if (version >= 4) {
        EdFileReadNuVec(&world->tightropes[i].v18);
        EdFileReadNuVec(&world->tightropes[i].v24);
      } else {
        NuVecZeroInline(&world->tightropes[i].v18.x);
        NuVecZeroInline(&world->tightropes[i].v24.x);
      }
      if (version >= 2) {
        world->tightropes[i].s4c = EdFileReadUnsignedShort();
        world->tightropes[i].s4e = EdFileReadUnsignedShort();
        world->tightropes[i].s50 = EdFileReadUnsignedShort();
        world->tightropes[i].s52 = EdFileReadUnsignedShort();
        world->tightropes[i].b54 = EdFileReadUnsignedChar();
        world->tightropes[i].b55 = EdFileReadUnsignedChar();
        if (version >= 3)
          world->tightropes[i].b56 = EdFileReadChar();
      }
    }
    return 1;
  }
  return 0;
}

void *TightRopes_ReserveBufferSpace(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  world->tightropes = NULL;
  world->tightrope_count = 0;
  if (world->current_level->max_tightropes > 0) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
    world->tightropes = (TIGHTROPE *)world->buffer_ptr.void_ptr;
    world->buffer_ptr.addr +=
        world->current_level->max_tightropes * sizeof(TIGHTROPE);
  }
  return world->tightropes;
}

static void TightRope_Reset(TIGHTROPE *rope) {
  NuVecSub(&rope->dir, &rope->end, &rope->position);
  rope->angle = NuAtan2D(rope->dir.x, rope->dir.z);
  f32 len = NuVecMag(&rope->dir);
  rope->length = len;
  NuVecScale(&rope->dir, &rope->dir, 1.0f / len);
  rope->visible = 1;
  rope->active = 1;
  rope->appear = 0.0f;
  rope->users = 0;
  if (NuFabs(rope->dir.y) > 0.3f)
    rope->steep = 1;
  else
    rope->steep = 0;
}

void TightRope_Release(GameObject_s *obj) {
  if (obj->character_context != -1 &&
      (obj->character_context == g_unk009604ec ||
       obj->character_context == g_unk009604f0 ||
       obj->character_context == g_unk009604f4)) {
    if (obj->techno != NULL && ((TIGHTROPE *)obj->techno)->users > 0)
      ((TIGHTROPE *)obj->techno)->users--;
  }
}

void TightRopes_Reset(void *world_ptr, void *unused, void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    TightRope_Reset(rope);
    if (progress != NULL && i < 32) {
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      rope->visible = (progress->visible[word] & bit) != 0;
      rope->active = (progress->active[word] & bit) != 0;
    }
  }
}

struct Unk649b90World {
  char pad0[0x51cc];
  char *ropes;
  i32 rope_count;
};

char *FUN_00649b90(void *pos, Unk649b90World *world, i32 *out_j, f32 *out_d) {
  f32 best_d = 1e9f;
  char *rope = world->ropes;
  char *best = 0;
  i32 best_j = -1;
  for (i32 i = 0; i < world->rope_count; i++, rope += 0x64) {
    for (i32 j = 0; j < 2; j++) {
      f32 d = NuVecDistSqr((nuvec_s *)pos, (nuvec_s *)(rope + j * 0xc), 0);
      if (d < best_d) {
        best_d = d;
        best = rope;
        best_j = j;
      }
    }
  }
  if (out_j != 0) {
    *out_j = best_j;
  }
  if (out_d != 0) {
    *out_d = best_d;
  }
  return best;
}

TIGHTROPE *FUN_00649c50(GameObject_s *o, WORLDINFO_s *world,
                        nuvec_s *position) {
  TIGHTROPE *rope = world->tightropes;
  f32 width = (f32)(o->radius * 3.0);
  nuvec_s origin = o->collision_position;
  nuvec_s offset;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    if (!rope->visible || !rope->active)
      continue;
    if (rope->appear > 0.0f)
      continue;
    offset.x = origin.x - rope->position.x;
    offset.z = origin.z - rope->position.z;
    NuVecRotateY(&offset, &offset, -rope->angle);
    if (offset.z >= -0.04f && offset.z <= rope->length + (f64)0.04f &&
        offset.x >= -width && width >= offset.x) {
      offset.x = 0.0f;
      offset.y = (rope->end.y - rope->position.y) * (offset.z / rope->length) +
                 rope->position.y;
      f32 delta = offset.y - origin.y;
      f32 distance;
      *(i32 *)&distance = *(i32 *)&delta & 0x7fffffff;
      if (distance < o->height) {
        if (position != NULL) {
          f32 margin = (o->p54->game_character->flags13c & 0x10000000) != 0
                           ? o->height
                           : o->radius;
          if (offset.z > rope->length - margin)
            offset.z = rope->length - margin;
          else if (margin > offset.z)
            offset.z = margin;
          NuVecRotateY(position, &offset, rope->angle);
          position->x += rope->position.x;
          position->z += rope->position.z;
        }
        return rope;
      }
    }
  }
  return NULL;
}
struct numtl_s *NuMtlCreate3D(i32 count);
struct numtl_s;
void NuMtlUpdate(numtl_s *mtl);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

void FUN_00649e40(void *a, u32 *cursor, i32 *c) {
  g_unk00ad11d4 = 0;
  if (a != 0) {
    *cursor = (*cursor + 15) & ~15;
    i32 tex = ((i32 (*)(void *, u32 *, i32))NuTexRead)(a, cursor, *c);
    if (tex == 0) {
      g_unk00ad11d4 = 0;
      return;
    }
    g_unk00ad11d4 = (Unk649e40Mtl *)NuMtlCreate3D(1);
    g_unk00ad11d4->f70 = 1.0f;
    g_unk00ad11d4->attrib = (g_unk00ad11d4->attrib & 0xfffe20d0) | 0x22010;
    g_unk00ad11d4->tex_id = (u16)tex;
    NuMtlUpdate((numtl_s *)g_unk00ad11d4);
  }
}

extern GameObject_s *Player[8];

i32 FUN_00649ec0(void) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  TIGHTROPE *rope = world->tightropes;
  if (rope == 0)
    return 0;
  i32 i;
  for (i = 0; i < 2; i++) {
    GameObject_s *obj = Player[i];
    if (obj != 0 && (obj->flags1fc & 0x1000) && (obj->flags1fc & 0x80) &&
        (obj->character_context == g_unk009604ec ||
         obj->character_context == g_unk009604f0 ||
         obj->character_context == g_unk009604f4))
      return 1;
  }
  for (i = 0; i < world->tightrope_count; i++, rope++) {
    for (i32 j = 0; j < 2; j++) {
      if (rope->active) {
        if (Player[j] != 0 && (Player[j]->flags1fc & 0x1000) &&
            (Player[j]->flags1fc & 0x80) && Player[j]->b257 == 0 &&
            (NuVecDistSqr(&rope->position, &Player[j]->collision_position, 0) <
                 2.25f ||
             NuVecDistSqr(&rope->end, &Player[j]->collision_position, 0) <
                 2.25f))
          return 1;
      }
    }
  }
  return 0;
}

void TightRopes_EarlyUpdate(void *world_ptr, void *unused, f32 dt) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPE *rope = world->tightropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
    if (rope->active && rope->appear > 0.0f) {
      rope->appear = rope->appear - FRAMETIME * 1.5;
      if (rope->appear < 0.0f)
        rope->appear = 0.0f;
    }
  }
}

void TightRopes_LateUpdate(struct Unk64a070World *w, void *unused0,
                           f32 unused1);
void TightRopes_Draw(struct Unk64a130World *world, void *unused0, f32 unused1);

struct Unk64a070World {
  char pad0[0x51cc];
  TIGHTROPE *ropes;
  i32 count;
};
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;

void TightRopes_LateUpdate(Unk64a070World *w, void *unused0, f32 unused1) {
  TIGHTROPE *rope = w->ropes;
  if (rope == NULL)
    return;
  for (i32 i = 0; i < w->count; i++, rope++) {
    rope->users = 0;
    if (rope->active) {
      GameObject_s *o = Obj;
      for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
        if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) && o->b257 == 0 &&
            o->character_context != -1 &&
            (o->character_context == g_unk009604ec ||
             o->character_context == g_unk009604f0 ||
             o->character_context == g_unk009604f4) &&
            o->tightrope == rope) {
          rope->users += 1;
        }
      }
    }
  }
}

// Tightrope drawing (TightRopes_Draw): endpoint models, a camera-facing ribbon
// through the characters hanging on each rope.
struct nuhspecial_s;
struct numtx_s;
struct Unk64a130Vtx {
  nuvec_s p; // 0x00
  nuvec_s n; // 0x0c
  u32 col;   // 0x18
  f32 u, v;  // 0x1c
};
struct Unk64a130World {
  char pad0[0x51cc];
  TIGHTROPE *ropes;
  i32 count;
};
extern i32 g_unk0096661c;
extern nuvec_s g_unk00969604;
extern numtx_s numtx_identity;
extern i16 g_unk00961a88;
extern i16 g_unk009618d0;
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void MtxCalcCheapFaceY(f32 *m, f32 *pos);
void AddVariableShotDebrisEffect(i32 effect, nuvec_s *pos, i32 a, i16 b, i16 c);
i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix,
                         void *material);

i32 NuRndrLine3d(void *vertices, void *material, void *unused);

void TightRopes_Draw(Unk64a130World *world, void *unused0, f32 unused1) {
  Unk64a130Vtx strip[132];
  Unk64a130Vtx line[66];
  nuvec_s *pos[64];
  f32 dist[64];
  numtx_s mtx;

  nuvec_s d, h;
  i32 k;
  i32 idx;
  TIGHTROPE *rope = world->ropes;
  if (rope == NULL)
    return;
  for (idx = 0; idx < 66; idx++)
    line[idx].col = 0xffffffff;
  for (i32 i = 0; i < world->count; i++, rope++) {
    for (k = 0; k < 2; k++) {
      if (rope->visible || (rope->b56 != 0 && k < 1)) {
        i32 id =
            (i16)((&rope->b54)[k] != 0 ? g_unk00966a78[1] : g_unk00966a78[0]);
        if (id != -1) {
          if (WORLD->lev_objs[id].active != 0) {
            NuMtxSetRotationX(&mtx, (&rope->s4c)[k]);
            NuMtxRotateY(&mtx, (&rope->s50)[k]);
            NuMtxTranslate(&mtx, &(&rope->position)[k]);
            NuSpecialDrawAt(&WORLD->lev_objs[id].special, &mtx);
          }
        }
      }
    }
    if (!(rope->active && rope->visible))
      continue;
    i32 n = 0;
    if (g_unk009604ec != -1) {
      GameObject_s *o = Obj;
      for (idx = 0; idx < HIGHGAMEOBJECT; idx++, o++) {
        if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) &&
            (o->character_context == g_unk009604ec ||
             (g_unk009604f0 != -1 && o->character_context == g_unk009604f0) ||
             (g_unk009604f4 != -1 && o->character_context == g_unk009604f4)) &&
            (g_unk00961a88 == -1 || o->context_animation != g_unk00961a88) &&
            (g_unk009618d0 == -1 || o->context_animation != g_unk009618d0) &&
            o->tightrope == rope) {
          pos[n] = (o->p54->game_character->flags13c & 0x80000) ||
                           o->tightrope->steep
                       ? &o->lower_position
                       : &o->upper_position;
          dist[n] = NuVecDist(pos[n], &rope->position, NULL);
          n++;
          if (n == 64)
            break;
        }
      }
    }
    if (n > 1) {
      for (i32 pass = 0; pass < n - 1; pass++) {
        for (i32 k = 0; k < n - 1; k++) {
          if (dist[k] > dist[k + 1]) {
            nuvec_s *tp = pos[k];
            f32 td = dist[k];
            pos[k] = pos[k + 1];
            pos[k + 1] = tp;
            dist[k] = dist[k + 1];
            dist[k + 1] = td;
          }
        }
      }
    }
    NuVecSub(&d, &rope->end, &rope->position);
    f32 u = 0.0f;
    f32 step = NuVecMag(&d) / 0.1f;
    NuVecScale(&h, &d, 0.5f);
    NuVecNorm(&h, &h);
    MtxCalcCheapFaceY(&mtx.m00, &h.x);
    NuVecMtxTransform(&h, &g_unk00969604, &mtx);
    NuVecNorm(&h, &h);
    NuVecScale(&d, &h, g_unk00966a7c);

    NuVecAdd(&strip->p, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
    strip->n.x = 0.0f;
    strip->n.y = 0.0f;
    strip->n.z = -1.0f;
    strip->col = 0xffffffff;
    strip->u = strip->v = 0.0f;
    NuVecSub(&strip[1].p, &(&rope->position)[rope->appear > 0.0 ? 1 : 0], &d);
    strip[1].n.x = 0.0f;
    strip[1].n.y = 0.0f;
    strip[1].n.z = -1.0f;
    strip[1].col = 0xffffffff;
    strip[1].u = 0.0f;
    strip[1].v = 1.0f;
    idx = 2;
    for (k = 0; k < n; k++) {
      u += step;
      NuVecAdd(&strip[idx].p, pos[k], &d);
      strip[idx].n.x = 0.0f;
      strip[idx].n.y = 0.0f;
      strip[idx].n.z = -1.0f;
      strip[idx].u = u;
      strip[idx].v = 0.0f;
      strip[idx].col = 0xffffffff;
      idx++;
      NuVecSub(&strip[idx].p, pos[k], &d);
      strip[idx].n.x = 0.0f;
      strip[idx].n.y = 0.0f;
      strip[idx].n.z = -1.0f;
      strip[idx].u = u;
      strip[idx].v = 1.0f;
      strip[idx].col = 0xffffffff;
      idx++;
    }
    u += step;
    if (rope->appear > 0.0) {
      NuVecSub(&h, &rope->position, &rope->end);
      step = 1.0f - rope->appear;
      NuVecAddScale(&h, &rope->end, &h, step);

      NuVecAdd(&strip[idx].p, &h, &d);
      NuVecSub(&strip[idx + 1].p, &h, &d);
      AddVariableShotDebrisEffect(
          *(i32 *)(*(char **)((char *)WORLD->debris_sys + 8) +
                   g_unk0096661c * 0x14),
          &h, 8, 0, 0);
    } else {
      NuVecAdd(&strip[idx].p, &rope->end, &d);
      NuVecSub(&strip[idx + 1].p, &rope->end, &d);
    }
    strip[idx].n.x = 0.0f;
    strip[idx].n.y = 0.0f;
    strip[idx].n.z = -1.0f;
    strip[idx].col = 0xffffffff;
    strip[idx].u = u;
    strip[idx].v = 0.0f;
    idx++;
    strip[idx].n.x = 0.0f;
    strip[idx].n.y = 0.0f;
    strip[idx].n.z = -1.0f;
    strip[idx].col = 0xffffffff;
    strip[idx].u = u;
    strip[idx].v = 1.0f;
    // The line rope of LEGO Star Wars TCS, compiled out here: only its colour
    // loop above and the stack space of `line` are left in the original.
    if (0) {
      line->p = rope->position;
      for (k = 0; k < n; k++)
        line[k + 1].p = *pos[k];
      line[n + 1].p = rope->end;
      for (k = 0; k <= n; k++)
        NuRndrLine3d(&line[k], g_unk00ad11d4, NULL);
    }
    NuRndrTriStrip3dClip(strip, n * 2 + 4, &numtx_identity, g_unk00ad11d4);
  }
}

void TightRope_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo != NULL && gizmo->object != NULL) {
    TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
    rope->active = active != 0;
    if (active) {
      rope->appear = 1.0f;
      PlaySfx("TightRope_App", &rope->position);
    }
  }
}

void TightRope_SetVisibility(GIZMO *gizmo, i32 visible) {
  if (gizmo != NULL)
    ((TIGHTROPE *)gizmo->object)->visible = visible != 0;
}

i32 TightRopes_GetMaxGizmos(void *world_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world != NULL)
    return world->current_level->max_tightropes;
  return 0;
}

void TightRopes_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                          void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  for (i32 i = 0; i < world->tightrope_count; i++) {
    if (NuStrLen(world->tightropes[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->tightropes[i]);
  }
}

char *TightRope_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((TIGHTROPE *)gizmo->object)->name : NULL;
}

i32 TightRope_GetOutput(GIZMO *gizmo, i32 a, i32 b) {
  TIGHTROPE *rope = (TIGHTROPE *)gizmo->object;
  if (rope->visible && rope->active)
    return 1;
  return 0;
}

char *TightRope_GetOutputName(GIZMO *gizmo, i32 output) { return "Active"; }

i32 TightRope_GetNumOutputs(GIZMO *gizmo) { return 1; }

void *TightRopes_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(TIGHTROPEPROGRESS));
}

void TightRopes_ClearProgress(void *world, void *progress_ptr) {
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->active[0] = 0xffffffff;
    progress->visible[0] = 0xffffffff;
  }
}

void TightRopes_StoreProgress(void *world_ptr, void *unused,
                              void *progress_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  TIGHTROPEPROGRESS *progress = (TIGHTROPEPROGRESS *)progress_ptr;
  if (progress == NULL)
    return;
  TightRopes_ClearProgress(NULL, progress);
  if (world != NULL && world->tightropes != NULL) {
    TIGHTROPE *rope = world->tightropes;
    for (i32 i = 0; i < world->tightrope_count; i++, rope++) {
      if (i >= 32)
        break;
      i32 word = i / 32;
      u32 bit = 1 << (i & 31);
      if (!rope->visible)
        progress->visible[word] &= ~bit;
      if (!rope->active)
        progress->active[word] &= ~bit;
    }
  }
}

void TightRopes_AddLevelSfx(void *world_ptr, void *unused, i32 *sfx_ids,
                            i32 *sfx_count, i32 max_sfx) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world->tightrope_count != 0)
    AddLevelSfxFromName("TightRope_App", sfx_ids, sfx_count, max_sfx);
}

ADDGIZMOTYPE *TightRopes_RegisterGizmo(i32 type_id) {
  static char *name = "TightRope";
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.name = name;
  addtype.prefix = "";
  addtype.progress_size = sizeof(TIGHTROPEPROGRESS);
  addtype.fns.get_max_gizmos_fn = TightRopes_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = TightRopes_AddGizmos;
  addtype.fns.early_update_fn = TightRopes_EarlyUpdate;
  addtype.fns.late_update_fn =
      ((void (*)(void *, void *, f32))TightRopes_LateUpdate);
  addtype.fns.draw_fn = ((void (*)(void *, void *, f32))TightRopes_Draw);
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.get_gizmo_name_fn = TightRope_GetGizmoName;
  addtype.fns.get_output_fn = TightRope_GetOutput;
  addtype.fns.get_output_name_fn = TightRope_GetOutputName;
  addtype.fns.get_num_outputs_fn = TightRope_GetNumOutputs;
  addtype.fns.activate_fn = TightRope_Activate;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = TightRope_SetVisibility;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.get_pos_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.allocate_progress_data_fn = TightRopes_AllocateProgressData;
  addtype.fns.clear_progress_fn = TightRopes_ClearProgress;
  addtype.fns.store_progress_fn = TightRopes_StoreProgress;
  addtype.fns.reset_fn = TightRopes_Reset;
  addtype.fns.reserve_buffer_space_fn = TightRopes_ReserveBufferSpace;
  addtype.fns.load_fn = TightRopes_Load;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = TightRopes_AddLevelSfx;
  return &addtype;
}

// Keeps the player's position on the rope: moves pos onto the rope line, clamps
// the distance along it to [lim, length - lim] (a is the walk direction) and
// reports whether the clamped position is out of range. The original takes pos
// in esi and the rope in edi (registers the caller sets up).
static i32 FUN_0064ad30(nuvec_s *origin, f32 a, GameObject_s *obj, nuvec_s *pos,
                        TIGHTROPE *rope) {
  nuvec_s tmp;
  f32 d;
  f32 lim;

  NuVecSub(pos, pos, &rope->position);
  d = NuVecDot(pos, &rope->dir);
  if (obj != NULL) {
    if ((obj->p54->game_character->flags13c & 0x10080000) == 0x10000000)
      lim = obj->height;
    else
      lim = obj->radius;
  } else {
    lim = 0.1f;
  }
  if (a > 0.0f && d > rope->length - lim)
    d = (f32)((rope->length - lim) + 0.1f);
  else if (a < 0.0f && lim > d)
    d = (f32)(lim - 0.1f);
  NuVecScale(pos, &rope->dir, d);
  NuVecAdd(pos, pos, &rope->position);
  NuVecSub(&tmp, origin, &rope->position);
  d = NuVecDot(&tmp, &rope->dir);
  if (a < 0.0f && lim >= d || a > 0.0f && rope->length - lim <= d)
    return 0;
  return 1;
}

void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

static void TightRope_PlaySfx(GameObject_s *obj) {
  if (obj->flags1fc & 0x80) {
    GameAudio_PlaySfx(0x1d, &obj->collision_position, 0, 0);
    return;
  }
  if (obj->b254 != 0)
    GameAudio_PlaySfxAndSetVolume(0x1d, &obj->lower_position, 0.5f);
}

struct GAMEPAD_s;
struct CHARACTERMODEL_s;
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
f32 PushingTowardsAngle(u16 input_angle, u16 direction);
f32 AnimSpeedZ(CHARACTERMODEL_s *model, i32 animation);
void Unk005cf920(GameObject_s *obj);
extern i16 g_unk00961a7c;
extern i16 g_unk00961a80;
extern i16 g_unk00961a84;
extern const f32 g_unk00851120;

// Walks the player along a tightrope for one frame; flag != 0 is the
// non-input (auto-walk) variant that releases the rope when blocked.
static i32 FUN_0064aed0(GameObject_s *o, i32 flag) {
  i32 ret = 1;
  if ((!(*(f32 *)((char *)o->p112c + 0x28) > 0.0f) && !o->tightrope->steep) ||
      (g_unk00961a7c != -1 && o->context_animation == g_unk00961a7c)) {
    if (flag == 0 && !o->tightrope->steep) {
      o->context_animation = g_unk00961a80;
    }
  } else {

    nuvec_s old = o->launch_origin;
    f32 *pos = &o->launch_origin.x;
    f32 input;
    if (o->tightrope->steep) {
      nuvec_s dir = o->tightrope->dir;
      if (dir.y > 0.0f) {
        input = -1.0f;
      } else {
        input = 1.0f;
      }
    } else {
      input = PushingTowardsAngle(GamePad_InputAngle(o, o->p112c),
                                  o->tightrope->angle);
    }
    f32 sine = NuCosApprox(g_unk00966a80 * 0x10000 / 0x168);
    f32 speed;
    i32 moving = 0;
    if (input > sine && g_unk00961a84 != -1) {
      o->movement_facing_angle = o->tightrope->angle;
      input = 1.0f;
      if (flag == 0) {
        if (!o->tightrope->steep) {
          o->context_animation = g_unk00961a84;
          speed = AnimSpeedZ(o->p50, o->context_animation);
        } else {
          speed = 2.0f;
        }
      } else {
        speed = o->p54->game_character->run_speed;
      }
      moving = 1;
    } else if (input < -sine && g_unk00961a84 != -1) {
      o->movement_facing_angle = o->tightrope->angle + 0x8000;
      input = -1.0f;
      if (flag == 0) {
        if (!o->tightrope->steep) {
          o->context_animation = g_unk00961a84;
          speed = AnimSpeedZ(o->p50, o->context_animation);
        } else {
          speed = 2.0f;
        }
      } else {
        speed = o->p54->game_character->run_speed;
      }
      moving = 1;
    }
    if (!moving) {
      if (flag == 0 && !o->tightrope->steep) {
        o->context_animation = g_unk00961a80;
      }
    } else {
      nuvec_s step;
      NuVecScale(&step, &o->tightrope->dir, speed * input * FRAMETIME);
      NuVecAdd((nuvec_s *)pos, (nuvec_s *)pos, &step);
      ret = FUN_0064ad30(&o->collision_position, input, o, (nuvec_s *)pos,
                         o->tightrope);
      if (flag == 0) {
        if (!o->tightrope->steep && pos[0] == old.x &&
            o->launch_origin.y == old.y && o->launch_origin.z == old.z) {
          o->context_animation = g_unk00961a80;
        }
      } else if (ret == 0) {
        TightRope_Release(o);
        o->flags1310 |= 0x1000000;
        i32 saved = o->context_animation;
        *(u8 *)&o->character_context = 0xff;
        Unk005cf920(o);
        o->context_variant_flags &= 0xffff7fff;
        o->flags1310 |= 0x8000;
        o->context_animation = saved;
      }
    }
  }
  return ret;
}

struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
void GameObjectOrigin(GameObject_s *object);

f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
i32 RotDiff(u16 current, u16 target);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void Hint_SetComplete(i32 id);
extern i16 g_unk00961a7c, g_unk00961a80, g_unk00961ad4, g_unk00961b1c;
extern nuvec_s v010;
extern i32 g_unk00960dac;
extern nuvec_s v000;
extern i32 g_unk009604ec, g_unk009604f0;

struct Flags9e4_64b1f0 {
  u32 low : 11;
  u32 b11 : 1;
};

static i32 FUN_0064b1f0(GameObject_s *o, WORLDINFO_s *world, i32 check) {
  nuvec_s pos;
  TIGHTROPE *rope = FUN_00649c50(o, world, &pos);
  if (rope != 0) {
    if (check && (*(u8 *)((char *)o + 0x1313) & 1))
      return 0;
    o->character_context = (u8)g_unk009604ec;
    o->tightrope = rope;
    ((Flags9e4_64b1f0 *)&o->b9e4)->b11 =
        ((o->p54->game_character->flags13c & 0x80000) != 0 || rope->steep) ? 1
                                                                           : 0;
    if (rope->steep) {
      o->context_animation = g_unk00961ad4;
    } else if (g_unk00961a7c != -1 && o->p50->animations[g_unk00961a7c] != 0 &&
               ((o->p54->game_character->flags13c & 0x80000) == 0 ||
                (o->upper_position.y - o->lower_position.y) * 0.25 +
                        o->lower_position.y <
                    pos.y)) {
      o->context_animation = g_unk00961a7c;
      o->context_timer =
          AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 1);
    } else {
      o->context_animation = g_unk00961a80;
    }
    if ((i8)(u8)o->character_context == g_unk009604f0 &&
        o->p50->animations[g_unk00961b1c] != 0) {
      o->context_animation = g_unk00961b1c;
    }
    o->launch_origin = pos;
    TIGHTROPE *current;
    if (abs(RotDiff(o->tightrope->angle, o->movement_facing_angle)) <= 0x4000) {
      current = o->tightrope;
      o->movement_facing_angle = current->angle;
    } else {
      current = o->tightrope;
      o->movement_facing_angle = current->angle + 0x8000;
    }
    o->f988 = NuVecXZDist(&pos, &current->position, 0);
    current = o->tightrope;
    f32 square =
        current->dir.x * current->dir.x + current->dir.z * current->dir.z;
    i32 slope = NuAtan2D(o->tightrope->dir.y, NuFsqrt(square));
    NuVecRotateX(&pos, &v010, -slope);
    current = o->tightrope;
    NuVecRotateY(&pos, &pos, current->angle);
    FindAnglesZX(&pos, &o->saved_pitch, &o->saved_roll);
    if ((o->p54->game_character->flags13c & 0x10000000) != 0 &&
        !o->tightrope->steep) {
      pos.x = pos.z = 0.0f;
      pos.y = o->upper_position.y - o->lower_position.y;
      NuVecRotateZ(&o->v964, &pos, o->saved_roll);
      NuVecRotateX(&o->v964, &o->v964, o->saved_pitch);
      NuVecSub(&o->v964, &pos, &o->v964);
    } else {
      o->v964 = v000;
    }
    rope->users++;
    if (g_unk00960dac != -1 && (o->b1fc & 0x80))
      Hint_SetComplete(g_unk00960dac);
    return 1;
  }
  return 0;
}

struct Flags64b500 {
  u32 low : 5;
  u32 skip : 1;
};
i32 FUN_0064b500(GameObject_s *object, nuvec_s *position) {
  object->lower_position = *position;
  object->upper_position = *position;
  object->collision_position = *position;
  object->upper_position.y += object->height;
  object->lower_position.y -= object->height;
  if (FUN_0064b1f0(object, (WORLDINFO_s *)WORLD, 0) != 0) {
    object->position.x = object->collision_position.x;
    object->position.z = object->collision_position.z;
    if ((object->p54->game_character->flags13c & 0x80000) != 0 ||
        ((TIGHTROPE *)object->techno)->steep) {
      object->position.y =
          object->launch_origin.y - object->bottom1524 * object->scale;
    } else {
      object->position.y =
          object->launch_origin.y - object->top1528 * object->scale;
    }
    u32 origin_flag = (object->flags1310 >> 5) & 1;
    object->flags1310 &= ~0x20;
    GameObjectOrigin(object);
    ((Flags64b500 *)&object->b1310)->skip = origin_flag;
    return 1;
  }
  return 0;
}

void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
f32 AnimDuration(i32 id, i32 anim, f32 a, f32 b, i32 c);
void ResetAnimPacket(struct ANIMPACKET_s *packet, i32 animation);

void PlayJumpSfx(GameObject_s *object_, i32 type);
i32 RotDiff(u16 current, u16 target);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);
void Hint_SetComplete(i32 id);
TIGHTROPE *FUN_00649c50(GameObject_s *o, void *world, nuvec_s *pos);
void FUN_005cf760(GameObject_s *obj, i32 type, i32 sfx);
i32 FUN_005cfe60(struct GameObject_s *obj_, i32 action);
i32 FUN_005cfdc0(GameObject_s *obj);
void FUN_005cf890(GameObject_s *obj, f32 y, i32 a);
struct ANIMPACKET_s;
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
extern i32 g_unk0096049c;
extern i16 g_unk00961a80;
extern i16 g_unk00961ad4;
extern i16 g_unk00961b1c;
extern i32 g_unk00960dac;
extern u32 g_unk0095f730;
extern i32 (*g_unk00ab08a4)(char *);
extern i32 (*g_unk00ab08a8)(char *);

struct Flags1414_64b630 {
  u32 low : 17;
  u32 attach_ropes : 1; // 0x20000
};
// TightRope_MoveCode: attach to a rope when airborne over one, walk it,
// jump off or fall off it.
void FUN_0064b630(GameObject_s *o, i32 jump) {
  if (g_unk009604ec == -1)
    return;
  u8 cl = (u8)o->character_context;
  i32 who = (i8)cl;
  if (who != g_unk009604ec &&
      (cl == 0xff || (who != g_unk009604f0 && who != g_unk009604f4))) {
    if (o->ground_flags != 0) {
      o->flags1310 &= 0xfeffffff;
      return;
    }
    f32 velocity_y = o->velocity.y;
    if (!(velocity_y <= 0.0f))
      return;
    if (g_unk00961a80 == -1 || o->p50->animations[g_unk00961a80] == 0)
      return;
    if (cl != 0xff) {
      if (g_unk0096049c == -1 || who != g_unk0096049c)
        return;
      if (!(o->context_timer >= 0.1f))
        return;
      u8 b = o->action_movement_state;
      if (b == 3 || b == 4 || b == 8)
        return;
    }
    if (!(o->b1fc & 0x80) && !((Flags1414_64b630 *)&o->b1414)->attach_ropes)
      return;
    if (FUN_0064b1f0(o, (WORLDINFO_s *)WORLD, 1) == 0)
      return;
    o->external_force.z = 0.0f;
    o->big_jump_animation = 0;
    o->external_force.y = 0.0f;
    TightRope_PlaySfx(o);
    return;
  }
  o->b15c2 = 2;
  i16 walk = g_unk00961a7c;
  if (walk == 0 || o->context_animation != walk)
    o->external_force.y = FRAMETIME + o->external_force.y;
  if (who == g_unk009604ec && !o->tightrope->steep && o->f1270 >= 0.25f &&
      g_unk00ab08a4 && g_unk00ab08a4((char *)o) && g_unk00ab08a8 &&
      g_unk00ab08a8((char *)o))
    o->flags130c |= 0x1000000;
  if ((*(u32 *)((char *)o->p112c + 8) & g_unk0095f730) &&
      !((i8)(u8)o->character_context == g_unk009604ec &&
        ((g_unk00961a88 != -1 && o->context_animation == g_unk00961a88) ||
         (g_unk009618d0 != -1 && o->context_animation == g_unk009618d0)))) {
    TightRope_Release(o);
    o->flags1310 |= 0x1000000;
    *(u8 *)&o->character_context = 0xff;
    GameCam_Blend(0, 0.5f, 0.0f, 1);
  } else if ((i8)(u8)o->character_context == g_unk009604ec) {
    if ((g_unk00961a88 != -1 && o->context_animation == g_unk00961a88) ||
        (g_unk009618d0 != -1 && o->context_animation == g_unk009618d0)) {
      TIGHTROPE *rope = o->tightrope;
      o->context_timer = FRAMETIME + o->context_timer;
      if (o->velocity.y <= 0.0f) {
        if (FUN_0064b1f0(o, (WORLDINFO_s *)WORLD, 0) != 0) {
          TightRope_PlaySfx(o);
        } else if (o->ground_flags != 0) {
          TightRope_Release(o);
          o->flags1310 |= 0x2000;
          if (!(g_unk009618d0 != -1 && o->context_animation == g_unk009618d0) ||
              FUN_005cfe60(o, -1) == 0)
            FUN_005cfdc0(o);
          o->flags1310 &= 0xffffdfff;
        }
      }
      if ((i8)(u8)o->character_context == g_unk009604ec &&
          o->tightrope == rope) {
        FUN_0064aed0(o, 1);
        o->f988 =
            NuVecXZDist(&o->collision_position, &o->tightrope->position, 0);
      }
    } else if (jump && !o->tightrope->steep &&
               (o->p54->game_character->flags13c & 0x80000)) {
      TightRope_Release(o);
      if ((o->b1fc & 0x80) && g_unk00961a88 != -1) {
        o->context_animation = g_unk00961a88;
        o->velocity.y = o->p54->game_character->jump_speed;
        o->context_timer = 0.0f;
        f32 dur =
            AnimDuration(o->character_id, o->context_animation, 0.0f, 0.0f, 0);
        o->context_duration = dur;
        if (dur <= 0.0f)
          o->context_duration = 1.0f;
        ResetAnimPacket((ANIMPACKET_s *)&o->anim_time, -1);
        PlayJumpSfx(o, 0);
      } else {
        FUN_005cf760(o, 0, -1);
        o->flags1310 |= 0x8000;
      }
    } else if (!o->tightrope->active) {
      TightRope_Release(o);
      FUN_005cf760(o, 0, -1);
      o->flags1310 |= 0x1000000;
    } else {
      if (g_unk00961a7c != -1 && o->context_animation == g_unk00961a7c) {
        f32 *pl = AnimPlaying((ANIMPACKET_s *)&o->anim_time,
                              o->context_animation, 1, 0);
        if (pl) {
          f32 frame = AnimListFrame(o->p50, o->context_animation, 0);
          GAMEPAD_s *pad = o->p112c;
          if (frame >= 1.0f && *pl >= frame &&
              *(f32 *)((char *)pad + 0x28) > 0.0f &&
              NuFabs(PushingTowardsAngle(GamePad_InputAngle(o, o->p112c),
                                         o->tightrope->angle)) >
                  NuCosApprox((i32)(g_unk00966a80 << 16) / 360)) {
            FUN_0064aed0(o, 0);
          } else {
            f32 t = o->context_timer - FRAMETIME;
            o->context_timer = t;
            if (t <= 0.0f)
              o->context_animation = g_unk00961a80;
          }
        }
      } else if (FUN_0064aed0(o, 0) == 0 &&
                 (g_unk00961a7c == -1 ||
                  o->context_animation != g_unk00961a7c) &&
                 o->external_force.y >= 0.5f) {
        o->flags1310 |= 0x1000000;
        GameCam_Blend(0, 0.5f, 0.0f, 1);
        TightRope_Release(o);
        FUN_005cf760(o, 0, -1);
        f32 y =
            (o->f988 < 0.5f) ? o->tightrope->position.y : o->tightrope->end.y;
        FUN_005cf890(
            o, (y + (f64)0.2f) - (o->bottom1524 * o->scale + o->position.y), 0);
      }
      if (o->tightrope)
        o->f988 =
            NuVecXZDist(&o->collision_position, &o->tightrope->position, 0);
    }
  }
  u8 al = (u8)o->character_context;
  if (al != 0xff && ((i8)al == g_unk009604f0 || (i8)al == g_unk009604f4))
    o->flags130c |= 0x1000000;
}

i32 qrand(void);
i32 FUN_0064bfd0(GameObject_s *o) {
  nuvec_s a;
  if ((o->p54->game_character->flags13c & 0x80000) == 0 &&
      (*(u8 *)((char *)o->context_object + 0x5e) & 4) == 0) {
    a = o->upper_position;
  } else {
    a = o->lower_position;
  }
  TIGHTROPE *rope = o->tightrope;
  o->target_velocity.x = (o->launch_origin.x - a.x) * 6.0;
  o->target_velocity.y = (o->launch_origin.y - a.y) * 6.0;
  o->target_velocity.z = (o->launch_origin.z - a.z) * 6.0;
  u16 ang = rope->angle + 0x4000;
  f32 t = o->f988 / rope->length;
  if (t > 1.0f)
    t = 1.0f;
  t = NuFabs(t - 0.5);
  f32 &d = t;
  o->target_velocity.x +=
      NuSinApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
  o->target_velocity.y -= (f64)qrand() * 1.5259021893143654e-05 * 0.5;
  o->target_velocity.z +=
      NuCosApprox(ang) * (((f64)qrand() * 1.5259021893143654e-05 - 0.5) * 0.5);
  o->target_velocity.y -=
      (f32)((f32)((f32)((f32)(0.5 - d) * 2.0f) * (f64)0.1f) *
            (f32)o->tightrope->users);
  if ((g_unk00961a88 != -1 && o->context_animation == g_unk00961a88) ||
      (g_unk009618d0 != -1 && o->context_animation == g_unk009618d0)) {
    return 0;
  }
  return 1;
}

void Unk_0064c1f0(void) {}
