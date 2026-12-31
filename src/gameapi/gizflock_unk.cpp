// gameapi/gizflock_unk.cpp: flock_extras config parser, between rtleditor.cpp
// and listman_gen.cpp; Mac puts it in the GizFlock file. File name unproven.

#include "gizflock_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nurand.h"
#include "anim_unk.h"
#include "emptystring_unk.h"
#include "gameobject_unk.h"
#include "gizmo_unk.h"
#include "sfx_unk.h"
#include <math.h>
// The gizmo callbacks (Mac GizFlock_*), named by their RegisterGizmo
// 0x66c150 slot.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nuvec.h"
#include "apichar_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

typedef struct nufpar_s NUFPAR;
typedef struct GIZFLOCKEXTRA_s {
  u32 pad0;
  f32 anim_speed; // 0x04
} GIZFLOCKEXTRA;
struct Boid0066b400 {
  u16 kind;
  u16 pad2;
  f32 pos[3];
  f32 scale;
  f32 w;
};
void GizFlock_Config_anim_speed(NUFPAR *parser);

i32 flock_gizmotype_id = -1;
void *g_unk00967db8[4] = {"anim_speed", (void *)GizFlock_Config_anim_speed, 0,
                          0};
Boid0066b400 g_unk00ad2288[32] = {0};
static i32 g_unk00ad2588 = 0;
GIZFLOCKEXTRA *g_unk00ad258c = 0;
u8 g_unk00ad2590 = 0;
u8 g_unk00ad2591 = 0;
u16 g_unk00ad2594 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuFabs(f32 f);

f32 FUN_006657a0(f32 x, f32 a, f32 b) {
  if (x > 0.0f)
    x = a;
  else
    x = b;
  return x;
}

f32 NuSinApproxRad_006657d0(f32 angle) {
  f32 t;
  f64 x2;
  f64 x3;
  f64 x5;
  f64 x7;
  f64 x9;

  t = (f32)(angle + 1.5707963705062866);
  angle = NuFabs(t);
  t = (f32)(angle - 3.1415927410125732);
  if (t > 0.0f) {
    angle = (f32)(6.2831854820251465 - angle);
  }
  t = -angle;
  if (t > 0.0f) {
    angle = t;
  }
  angle = (f32)(angle - 1.5707963705062866);
  x2 = angle * angle;
  x3 = angle * x2;
  x5 = x3 * x2;
  x7 = x5 * x2;
  x9 = x7 * x2;
  return angle + (x3 * -0.16666657f) + (x5 * 0.0083330255f) +
         (x7 * -0.00019807414f) + (x9 * 2.601887e-06f);
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))
extern f32 NuFmin(f32 a, f32 b);
extern f32 NuFmax(f32 a, f32 b);

f32 NuASinRad_006658a0(f32 sin) {
  f32 abs;
  union {
    f32 value;
    u32 bits;
  } magnitude;
  magnitude.value = sin;
  magnitude.bits &= 0x7fffffff;
  abs = magnitude.value;
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = NuFmin(sqrt, abs);
  f32 b = NuFmax((((abs - 0.70710677f) * 3.40282e+38f) < 1.0f
                      ? ((abs - 0.70710677f) * 3.40282e+38f)
                      : 1.0f),
                 -1.0f);
  f32 c = NuFmin(sin * 3.40282e+38f, 1.0f);
  c = NuFmax(c, -1.0f);
  f32 d = b * c + c;
  return (d * 0.785398f + (-1.0f * (b * c * a)) +
          (-0.166667f * (b * c * a) * POW2(b * c * a)) +
          (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
          (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
          (-0.0303819f * POW4(b * c * a) * POW5(b * c * a)));
}

f32 FUN_006659f0(f32 angle) {
  angle = (f32)(angle + 1.5707963705062866);
  return NuSinApproxRad_006657d0(angle);
}

f32 FUN_00665a10(f32 sin) {
  f32 r = (f32)(1.5707963705062866 - NuASinRad_006658a0(sin));
  return r;
}
static void NuVecZeroInline(f32 *v);

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static __forceinline f32 FUN_00665a60(f32 x) { return x * x; }
static __inline f32 FUN_00665a70(void) {
  f32 r = (f32)(NuRandFloat() * 2.0f - 1.0);
  return r;
}

static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
static f32 NuVecDotInline(f32 *a, f32 *b);

f32 NuSqrtSafe(f32 x) {
  if (x <= 0.000001f) {
    return 0.0f;
  }
  return (f32)sqrt(x);
}

static f32 NuVecMagSqrInline(f32 *v);

static f32 NuVecDistSqrUnk(f32 *v0, f32 *v1, f32 *d) {
  f32 dist[3];
  if (d != 0) {
    NuVecSubInline(d, v0, v1);
    return NuVecMagSqrInline(d);
  } else {
    NuVecSubInline(dist, v0, v1);
    return NuVecMagSqrInline(dist);
  }
}

f32 NuFParGetFloat(NUFPAR *parser);

extern "C" f64 FUN_00742510(f64 x);

static f32 NuVec3NormaliseUnk(f32 *dst, const f32 *src) {
  f32 len2 = src[0] * src[0] + src[1] * src[1] + src[2] * src[2];
  f32 len = NuSqrtSafe(len2);
  f32 scale;
  if (len > 0.000001f) {
    scale = 1.0f / len;
  } else {
    scale = 0.0f;
  }
  dst[0] = src[0] * scale;
  dst[1] = src[1] * scale;
  dst[2] = src[2] * scale;
  return len;
}

static void FUN_00665c90(f32 *out, f32 *in, f32 angle) {
  f32 c = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
  f32 s = NuSinApproxRad_006657d0(angle);
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
  out[1] = in[1];
}

static __declspec(noinline) void FUN_00665d00(f32 *out, f32 *in, f32 s, f32 c) {
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
  out[1] = in[1];
}

static void FUN_00665d40(f32 *out, f32 *in) {
  out[0] = -in[2];
  out[1] = 0.0f;
  out[2] = in[0];
}

static void FUN_00665d60(f32 *out, f32 *in) {
  out[0] = in[2];
  out[1] = 0.0f;
  out[2] = -in[0];
}

static void FUN_00665d80(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] + b[0];
  out[2] = a[2] + b[2];
}

static void FUN_00665da0(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[2] = a[2] - b[2];
}

static void FUN_00665dc0(f32 *out, f32 *in) {
  out[0] = -in[0];
  out[2] = -in[2];
}

static void FUN_00665dd0(f32 *out, f32 *in, f32 s) {
  out[0] = in[0] * s;
  out[2] = in[2] * s;
}

static __declspec(noinline) f32 FUN_00665df0(f32 *a, f32 *b) {
  f32 r = a[0] * b[0] + a[2] * b[2];
  return r;
}

static f32 FUN_00665e10(f32 *v) {
  f32 r = v[0] * v[0] + v[2] * v[2];
  return r;
}

static f32 FUN_00665e30(f32 *in, f32 *out) {
  f32 len2 = in[0] * in[0] + in[2] * in[2];
  f32 len = NuSqrtSafe(len2);
  f32 scale;
  if (len > 0.000001f) {
    scale = 1.0f / len;
  } else {
    scale = 0.0f;
  }
  out[0] = in[0] * scale;
  out[2] = in[2] * scale;
  return len;
}

static void FUN_00665eb0(f32 *out, f32 *in, f32 s, f32 c) {
  f32 x = in[0] * c + in[2] * s;
  out[2] = in[2] * c - in[0] * s;
  out[0] = x;
}

void SetUnk00ad2590(u8 v) { g_unk00ad2590 = v; }

void SetUnk00ad2594(u16 v) { g_unk00ad2594 = v; }

void FUN_00665f00(u8 v) { g_unk00ad2591 = v; }

struct nugscn_s;
extern void NuGScnRemove(nugscn_s *p);

void FUN_00665f10(WORLDINFO_s *o) {
  if (o != 0) {
    sGizFlockSys *in = o->gizflock_sys;
    if (in != 0) {
      for (i32 i = 0; i < in->extra_count; i++) {
        if (in->extras[i].scene != 0) {
          NuGScnRemove(in->extras[i].scene);
          in->extras[i].scene = 0;
        }
      }
    }
  }
}

// keyword "anim_speed" in table 0x00967db8
void GizFlock_Config_anim_speed(NUFPAR *parser) {
  g_unk00ad258c->anim_speed = NuFParGetFloat(parser);
}

typedef struct GIZFLOCKPROGRESS_s {
  u32 a0[1]; // 0x00
  u32 a4[1]; // 0x04
  u32 a8[1]; // 0x08
  u32 ac[1]; // 0x0c
} GIZFLOCKPROGRESS;

GIZMO *AddGizmo(GIZMOSYS_s *gizmo_sys, i32 type_id, char *name, void *object);
void *GizmoBufferAlloc(VARIPTR *buf, VARIPTR *buf_end, i32 size);

i32 NuSpecialExistsFn(nuhspecial_s *special);

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);

void GizFlock_ConfigureExtras(WORLDINFO_s *world, const char *config,
                              u32 load_swarm) {
  sGizFlockSys *sys;
  NUFPAR *parser;
  i32 inside;
  char path[0x40];

  if (world == 0)
    return;
  sys = world->gizflock_sys;
  if (sys == 0 || config == 0)
    return;
  parser = NuFParCreateMem("flock_extras", (char *)config, 0xffff);
  if (parser == 0)
    return;
  inside = 0;
  NuFParPushCom(parser, g_unk00967db8);
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser) == 0)
      continue;
    g_unk00ad258c = (GIZFLOCKEXTRA *)&sys->extras[sys->extra_count].scene;
    if (inside) {
      if (NuStrICmp(parser->word_buf, "flock_extra_end") == 0) {

        inside = 0;
        ++sys->extra_count;
        if (sys->extra_count >= 5)
          break;
      } else if (NuStrICmp(parser->word_buf, "name") == 0) {
        if (NuFParGetWord(parser) != 0) {
          NuStrCpy(path, "stuff\\extra\\");
          NuStrCat(path, parser->word_buf);
          NuStrCat(path, ".gsc");
          if (NuStrICmp(parser->word_buf, "BatSwarm") == 0)
            load_swarm = 0;
          world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
          *(nugscn_s **)g_unk00ad258c =
              NuGScnRead(&world->buffer_ptr, world->buffer_end, path);
        }
      } else {
        NuFParInterpretWord(parser);
      }
    } else if (NuStrICmp(parser->word_buf, "flock_extra_start") == 0) {
      inside = 1;
      GIZFLOCKEXTRA *e = g_unk00ad258c;
      e->anim_speed = 0.0f;
      e->pad0 = 0;
    }
  }
  NuFParDestroy(parser);
  if (load_swarm != 0 && sys->extra_count < 5) {
    world->buffer_ptr.addr = (world->buffer_ptr.addr + 3) & ~3;
    sys->extras[sys->extra_count].scene = NuGScnRead(
        &world->buffer_ptr, world->buffer_end, "stuff\\extra\\BatSwarm.gsc");
    sys->extras[sys->extra_count].anim_speed = 24.0f;
    sys->extra_count++;
  }
}

i32 Unk006661b0(WORLDINFO_s *world, nuhspecial_s *special, char *name) {
  sGizFlockSys *sys;
  i32 i;
  if (world == NULL || (sys = world->gizflock_sys) == NULL) {
    return 0;
  }
  for (i = 0; i < (i32)sys->extra_count; i++) {
    NuSpecialFind(sys->extras[i].scene, special, name, 1);
    if (NuSpecialExistsFn(special)) {
      return 1;
    }
  }
  return 0;
}

WORLDINFO_s *WorldInfo_CurrentlyActive(void);

GIZFLOCK *GizFlock_FindByName(const char *name) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  sGizFlockSys *sys;
  if (wi == NULL || (sys = wi->gizflock_sys) == NULL) {
    return NULL;
  }
  i32 i;
  for (i = 0; i < sys->count; i++) {
    if (NuStrCmp(sys->flocks[i].name, name) == 0) {
      return &sys->flocks[i];
    }
  }
  for (i = 0; i < sys->dyn_count; i++) {
    if (NuStrCmp(sys->dyn_flocks[i].name, name) == 0) {
      return &sys->dyn_flocks[i];
    }
  }
  return NULL;
}

GIZFLOCKANTINODE *GizFlock_FindAntinodeByName(char *name) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  sGizFlockSys *l;
  i32 i;
  if (wi != 0) {
    l = wi->gizflock_sys;
    if (l != 0) {
      for (i = 0; i < l->point_count; i++) {
        if (NuStrCmp((char *)l->points[i].name, name) == 0) {
          return &l->points[i];
        }
      }
      for (i = 0; i < l->dyn_antinode_count; i++) {
        if (NuStrCmp((char *)l->dyn_antinodes[i].name, name) == 0) {
          return &l->dyn_antinodes[i];
        }
      }
      return 0;
    }
  }
  return 0;
}

void GizFlock_ActivateAntinode(GIZFLOCKANTINODE *antinode, int on) {
  GIZFLOCKANTINODE *p = antinode;
  if (p) {
    if (on)
      p->flags |= 4;
    else
      p->flags &= ~4;
  }
}

GIZFLOCKANTINODE *GizFlock_AddDynamicAntinodeSphere(WORLDINFO_s *world,
                                                    nuvec_s *position,
                                                    f32 radius) {
  sGizFlockSys *p;
  if (world && (p = world->gizflock_sys) && p->count &&
      p->dyn_antinode_count < p->dyn_antinode_cap) {
    GIZFLOCKANTINODE *e = &p->dyn_antinodes[p->dyn_antinode_count++];
    e->flags = 0xc;
    e->type = 0;
    e->pos = *position;
    e->radius = radius;
    return e;
  }
  return 0;
}

i32 GizFlock_GetMaxGizmos(void *world_ptr) {
  return ((WORLDINFO_s *)world_ptr)->current_level->max_flocks;
}

void GizFlock_AddGizmos(GIZMOSYS_s *gizmo_sys, i32 type_id, void *world_ptr,
                        void *unused) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  if (world == NULL)
    return;
  for (i32 i = 0; i < world->gizflock_sys->count; i++) {
    if (NuStrLen(world->gizflock_sys->flocks[i].name) != 0)
      AddGizmo(gizmo_sys, type_id, NULL, &world->gizflock_sys->flocks[i]);
  }
}

i32 Unk_00666490(i32 a) { return a; }

GIZFLOCK *GizFlock_FindByName(const char *name, WORLDINFO_s *world) {
  i32 i;
  for (i = 0; i < world->gizflock_sys->count; i++) {
    if (NuStrICmp(world->gizflock_sys->flocks[i].name, name) == 0)
      return &world->gizflock_sys->flocks[i];
  }
  for (i = 0; i < world->gizflock_sys->dyn_count; i++) {
    if (NuStrICmp(world->gizflock_sys->dyn_flocks[i].name, name) == 0)
      return &world->gizflock_sys->dyn_flocks[i];
  }
  return NULL;
}

char *GizFlock_GetGizmoName(GIZMO *gizmo) {
  return gizmo != NULL ? ((GIZFLOCK *)gizmo->object)->name : NULL;
}

i32 GizFlock_GetOutput(GIZMO *gizmo, i32 output, i32 b) {
  if (gizmo != NULL && gizmo->object != NULL) {
    GIZFLOCK *flock = (GIZFLOCK *)gizmo->object;
    if (flock->active || b != 0) {
      switch (output) {
      case 0:
        if (flock->triggered)
          return 1;
        break;
      case 1:
        if (flock->finished)
          return 1;
        break;
      }
    }
  }
  return 0;
}

char *GizFlock_GetOutputName(GIZMO *gizmo, i32 output) {
  switch (output) {
  case 0:
    return "Triggered";
  case 1:
    return "Finished";
  }
  return NULL;
}

i32 GizFlock_GetNumOutputs(GIZMO *gizmo) { return 2; }

nuvec_s *GizFlock_GetPos(GIZMO *gizmo) {
  if (gizmo != NULL && gizmo->object != NULL)
    return &((GIZFLOCK *)gizmo->object)->position;
  return NULL;
}

i32 edSpline_GetNumSplines(WORLDINFO_s *p_);
i32 edSpline_GetSplineType(WORLDINFO_s *p_, i32 i);
i32 edSpline_GetSplinePtr(WORLDINFO_s *p_, i32 i);
extern i32 dat_00ad1fd0;

void GizFlock_CalcSplineLengths(WORLDINFO_s *p_) {
  WORLDINFO_s *p = p_;
  if (p != 0) {
    sGizFlockSys *s = p->gizflock_sys;
    if (s != 0) {
      u32 n = edSpline_GetNumSplines(p);
      f32 *acc = (f32 *)s->p30;
      for (u32 i = 0; i < n; i++) {
        if (edSpline_GetSplineType(p, i) == dat_00ad1fd0) {
          i16 *e = (i16 *)edSpline_GetSplinePtr(p, i);
          *acc++ = 0.0f;
          if (e[0] > 1) {
            for (u32 j = 0; j < (u32)(e[0] - 1);) {
              i32 st = e[1];
              char *base = *(char **)(e + 4);
              f32 *a = (f32 *)(base + st * j);
              j++;
              f32 *b = (f32 *)(base + st * j);
              f32 d[3];
              d[0] = b[0] - a[0];
              d[1] = b[1] - a[1];
              d[2] = b[2] - a[2];
              f64 dx = d[0];
              *acc++ = NuSqrtSafe(dx * dx + d[1] * d[1] + d[2] * d[2]);
            }
          }
        }
      }
    }
  }
}

void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q) {
  WORLDINFO_s *p = p_;
  if (p != 0) {
    sGizFlockSys *s = p->gizflock_sys;
    if (s != 0) {
      u32 n = edSpline_GetNumSplines(p);
      i32 acc = *(i32 *)&s->p30;
      for (u32 i = 0; i < n; i++) {
        if (edSpline_GetSplineType(p, i) == dat_00ad1fd0) {
          i16 *e = (i16 *)edSpline_GetSplinePtr(p, i);
          if ((i16 *)q[0] == e) {
            q[1] = acc;
            return;
          }
          acc += *e * 4;
        }
      }
    }
  }
}

i32 FUN_006667c0(i16 **p) { return **p; }

char *FUN_006667d0(GIZFLOCKSPLINE *s, i32 i) {
  nugspline_s *h = s->spline;
  return (char *)h->pts + h->pt_size * i;
}

// The caller passes a fourth argument that is never read.
void FUN_006667f0(GIZFLOCKSPLINE *s, f32 *out, i32 i, i32 unused) {
  f32 zero = 0.0f;
  i32 n = i + 1;
  nugspline_s *h = s->spline;
  if (n == h->length)
    n = 0;
  f32 *len = &s->lengths[n];
  if (*len > zero) {
    f32 *p0 = (f32 *)((char *)h->pts + h->pt_size * i);
    f32 *p1 = (f32 *)((char *)h->pts + h->pt_size * n);
    out[0] = p1[0] - p0[0];
    out[1] = p1[1] - p0[1];
    out[2] = p1[2] - p0[2];
    f32 inv = 1.0f / *len;
    out[0] *= inv;
    out[1] *= inv;
    out[2] *= inv;
  } else {
    out[2] = zero;
    out[1] = zero;
    out[0] = zero;
  }
}

struct FlockRawVec3 {
  u32 x, y, z;
};

// Advance along the spline from segment *seg / fraction *frac by dist; writes
// the position to pos. Returns 1 when the end is reached without wrapping.
i32 FUN_00666890(GIZFLOCKSPLINE *s, f32 *pos, i32 *seg, f32 *frac, f32 dist,
                 i32 wrap) {

  i32 n = 1 + *seg;
  i32 count = s->spline->length;

  f32 *temp15;
  if (n == count)
    n = 0;
  f32 zero = 0.0f;
  f32 *len;
  f32 d = *frac * s->lengths[n];
  dist = d + dist;
  while (dist > s->lengths[n]) {
    dist = dist - s->lengths[n];
    n++;
    if (n == count) {
      if (wrap == 0) {
        *frac = 1.0f;
        *(FlockRawVec3 *)pos =
            *(FlockRawVec3 *)((char *)s->spline->pts +
                              s->spline->pt_size * (*seg + 1));
        return 1;
      }
      n = 0;
    }
    (*seg)++;
    if (*seg == count)
      *seg = 0;
  }
  len = &s->lengths[n];
  if (*len > 0.0f) {
    *frac = dist / *len;
    *(FlockRawVec3 *)pos =
        *(FlockRawVec3 *)((char *)s->spline->pts + s->spline->pt_size * *seg);
    f32 *p1 = (f32 *)((char *)s->spline->pts + s->spline->pt_size * n);
    f32 df[3];
    df[0] = p1[0] - pos[0];
    df[1] = p1[1] - pos[1];
    df[2] = p1[2] - pos[2];
    dist = *frac;
    df[0] *= dist;
    df[1] *= dist;
    df[2] *= dist;
    pos[0] += df[0];
    pos[1] = pos[1] + df[1];
    pos[2] += df[2];
    return 0;
  }
  *frac = zero;
  *(FlockRawVec3 *)pos =
      *(FlockRawVec3 *)((char *)s->spline->pts + s->spline->pt_size * *seg);
  return 0;
}

struct GameObject_s;
struct MINIANIMPACKET_s;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);

extern nuvec_s v001;
extern i16 g_unk00961a54;

#define FLOCK_MAX(a, b) ((a) > (b) ? (a) : (b))

// Resets a flock: places the creatures (on the spline, at the centre or at
// random), relaxes overlaps, drops them onto the floor and clears state.
void FUN_00666a30(GIZFLOCK *f) {
  f32 rx, ry, rz;
  nuvec_s v;
  nuvec_s sum;
  i32 i, j;
  i32 pass;

  if (f->flags & 4) {
    rx = ry = rz = f->area_radius;
  } else if (f->flags & 8) {
    rx = f->area_size.x;
    ry = f->area_size.y;
    rz = f->area_size.z;
  }
  f->spawn_timer = 0.0f;
  f->center = f->position;
  f->spawned_count = 0;
  f->finished_count = 0;
  for (i = 0; i < f->creature_count; i++) {
    f->creatures[i].speed = f->max_speed;
    f->creatures[i].dir = v001;
    f->creatures[i].angle = 0.0f;
    f->creatures[i].turn = 0.0f;
    f->creatures[i].climb = 0.0f;
    f->creatures[i].rest_timer = 0.0f;
    f->creatures[i].flags = 0;
    f->creatures[i].segment = 0;
    f->creatures[i].frac = 0.0f;
    f->creatures[i].flags = 0;
  }
  if (f->spline.spline != NULL && (f->flags & 0x200000)) {
    for (i = 0; i < f->creature_count; i++) {
      if (!(f->flags & 0x100000)) {
        if ((u16)f->spline.spline->length > 1) {
          u32 points = f->spline.spline->length;
          f->creatures[i].segment = rand() % (points - 1);
        }
      }
      f->creatures[i].pos =
          *(nuvec_s *)((char *)f->spline.spline->pts +
                       f->spline.spline->pt_size * f->creatures[i].segment);
      FUN_006667f0(&f->spline, &f->creatures[i].dir.x, f->creatures[i].segment,
                   0);
      v.x = f->spline_radius * FUN_00665a70() * 0.5;
      v.y = f->spline_radius * FUN_00665a70() * 0.5;
      v.z = f->spline_radius * FUN_00665a70() * 0.5;
      if (!(f->flags & 2)) {
        v.y = 0.0f;
      }
      NuVecAddInline(&f->creatures[i].pos.x, &f->creatures[i].pos.x, &v.x);
      if (f->turn_rate > 0.0f) {
        f->creatures[i].turn = f->turn_max * FUN_00665a70();
      }
      if (!(f->flags & 2) && f->climb_rate > 0.0f) {
        f->creatures[i].climb = f->climb_max * FUN_00665a70();
      }
    }
  } else if (f->flags & 0x100000) {
    for (i = 0; i < f->creature_count; i++) {
      f->creatures[i].pos = f->center;
    }
  } else {
    for (i = 0; i < f->creature_count; i++) {
      v.x = FUN_00665a70() * rx;
      v.y = FUN_00665a70() * ry;
      v.z = FUN_00665a70() * rz;
      if (!(f->flags & 2) || (f->flags & 0x40000)) {
        v.y = 0.0f;
      }
      f->creatures[i].pos = v;
      v.x = FUN_00665a70();
      v.y = NuRandFloat() - 0.5;
      v.z = FUN_00665a70();
      if (!(f->flags & 2)) {
        v.y = 0.0f;
      } else if (f->flags & 0x40000) {
        if (v.y < 0.0f) {
          v.y = -v.y;
        }
        if (v.y < 0.3f) {
          v.y = 0.3f;
        }
      }
      f->creatures[i].dir = v;
    }
    f32 limit = FUN_00665a60(f->radius);
    pass = 8;
    while (pass != 0) {
      pass--;
      for (i = 0; i < f->creature_count; i++) {
        NuVecZeroInline(&sum.x);
        for (j = 0; j < f->creature_count; j++) {
          NuVecSubInline(&v.x, &f->creatures[i].pos.x, &f->creatures[j].pos.x);
          if (NuVecMagSqrInline(&v.x) < limit) {
            NuVecAddInline(&sum.x, &sum.x, &v.x);
          }
        }
        NuVecAddInline(&f->creatures[i].pos.x, &f->creatures[i].pos.x, &sum.x);
      }
    }
    for (i = 0; i < f->creature_count; i++) {
      NuVecAddInline(&f->creatures[i].pos.x, &f->center.x,
                     &f->creatures[i].pos.x);
    }
  }
  if (f->flags & 0x80000) {
    for (i = 0; i < f->creature_count; i++) {
      f->creatures[i].pos.y = GameShadow(0, &f->creatures[i].pos, 1.0f, -1);
    }
  }
  f->finished = 0;
  f->triggered = (f->trigger_type == 0);
  f->visible = !((f->flags >> 15) & 1);
  f->active = 1;
  f->has_trigger = (f->trigger_type == 2 || f->trigger_type == 3 ||
                    f->trigger_type == 4 || f->trigger_type == 5);
  NuVecAddInline(&f->trigger_position.x, &f->position.x, &f->trigger_offset.x);
  if (f->trigger_type == 4 || f->trigger_type == 5)
    f->trigger_radius = FLOCK_MAX(
        f->trigger_size_x, FLOCK_MAX(f->trigger_size_y, f->trigger_size_z));
  f->anim_time = 0.0f;
  if (f->flags & 0x20000) {
    for (i = 0; i < 5; i++)
      ResetMiniAnimPacket(&f->packets[i], g_unk00961a54);
  }
  f->hit_count = 0;
}

void GizFlock_Reset(void *world, void *data, void *progress_ptr) {
  if (world == NULL)
    return;
  sGizFlockSys *sys = (sGizFlockSys *)data;
  if (sys == NULL)
    return;
  GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
  i32 i;
  if (sys->count != 0) {
    GIZFLOCK *f = sys->flocks;
    for (i = 0; i < sys->count; i++, f++) {
      if (progress != NULL && i < 16) {
        f->visible = (progress->a0[i / 32] & (1 << (i & 31))) != 0;
        f->active = (progress->a4[i / 32] & (1 << (i & 31))) != 0;
        f->triggered = (progress->a8[i / 32] & (1 << (i & 31))) != 0;
        f->finished = (progress->ac[i / 32] & (1 << (i & 31))) != 0;
      }
    }
  }
  for (i = 0; i < sys->count; i++) {
    FUN_00666a30(&sys->flocks[i]);
  }
  sys->dyn_count = 0;
  for (i = 0; i < sys->point_count; i++) {
    sys->points[i].flags &= ~4;
    if (sys->points[i].flags & 2)
      sys->points[i].flags |= 4;
  }
}

void GizFlock_Activate(GIZMO *gizmo, i32 active) {
  if (gizmo && gizmo->object) {
    GIZFLOCK *f = (GIZFLOCK *)gizmo->object;
    if (active) {
      if (!f->active) {
        FUN_00666a30(f);
      }
    } else {
      f->active = 0;
    }
  }
}

void *GizFlock_AllocateProgressData(VARIPTR *buf, VARIPTR *buf_end) {
  return GizmoBufferAlloc(buf, buf_end, sizeof(GIZFLOCKPROGRESS));
}

void GizFlock_ClearProgress(void *world, void *progress_ptr) {
  GIZFLOCKPROGRESS *progress = (GIZFLOCKPROGRESS *)progress_ptr;
  if (progress != NULL) {
    progress->a0[0] = 0xffffffff;
    progress->a4[0] = 0xffffffff;
    progress->a8[0] = 0;
    progress->ac[0] = 0;
  }
}

extern "C" i32 EdFileReadInt(void);
extern "C" u32 EdFileReadUnsignedInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
extern "C" u8 EdFileReadUnsignedChar(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileReadNuVec(nuvec_s *out);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void *edSpline_SplineFind(WORLDINFO_s *world, char *name);
void GizFlock_CalcSplineLengths(WORLDINFO_s *world);
void GizFlockSpline_SetLengthPtr(WORLDINFO_s *p_, i32 *q);
extern i32 (*g_unk00ad68fc)(i32 id);
extern char *(*g_unk00ad6904)(i32 id);

void GizFlock_StoreProgress(i32 enable, sGizFlockSys *set, u32 *bits) {
  GIZFLOCK *rec;
  i32 i;
  if (bits == NULL) {
    return;
  }
  if (set == NULL) {
    return;
  }
  bits[0] = 0xffffffffu;
  bits[1] = 0xffffffffu;
  bits[2] = 0;
  bits[3] = 0;
  if (enable == 0 || set->count == 0) {
    return;
  }
  rec = set->flocks;
  for (i = 0; i < set->count; ++i, ++rec) {
    i32 word;
    u32 mask;
    word = i / 32;
    mask = 1u << (i & 31);
    if (!(rec->visible)) {
      bits[word] &= ~mask;
    }
    if (!(rec->active)) {
      bits[word + 1] &= ~mask;
    }
    if (rec->triggered) {
      bits[word + 2] |= mask;
    }
    if (rec->finished) {
      bits[word + 3] |= mask;
    }
  }
}

// Distance along dir d from o to the entry of a sphere at c (radius t, margin
// x); 1e9f when the ray points away or misses. original takes d/o in
// eax/ecx.
static f32 FlockRaySphere_006673f0(f32 *c, f32 *o, f32 *d, f32 a, f32 x,
                                   f32 y) {
  f32 v[3];
  f32 b, len2, t, u, disc;
  v[0] = o[0] - c[0];
  v[1] = o[1] - c[1];
  v[2] = o[2] - c[2];
  b = d[1] * v[1] + d[0] * v[0] + d[2] * v[2];
  if (b < 0.0f) {
    t = a + y;
    f32 vx = v[0];
    len2 = vx * vx + v[1] * v[1] + v[2] * v[2];
    u = t + x;
    if (len2 < FUN_00665a60(u)) {
      disc = len2 - FUN_00665a60(t);
      disc = FUN_00665a60(b) - disc;
      if (disc > 0.0f) {
        return -b - NuSqrtSafe(disc);
      }
    }
  }
  return 1e9f;
}
static f32 FlockRayHit(f32 *q, f32 *p, f32 *d, f32 a, f32 x, f32 y) {
  f32 v[3];
  f32 t, w, len2, b, disc;
  t = a + y;
  if (x > t)
    return 0.1f;
  NuVecSubInline(v, p, q);
  len2 = NuVecMagSqrInline(v);
  w = t - x;
  if (len2 > FUN_00665a60(w)) {
    b = NuVecDotInline(v, d);
    disc = len2 - FUN_00665a60(t);
    disc = FUN_00665a60(b) - disc;
    return NuSqrtSafe(disc) - b;
  }
  return 1e9f;
}

// Pushes pos back onto the sphere of radius a + b around center when it left
// it (rescales the offset), and damps vel[1] when the push is mostly vertical.
// original takes pos/center in esi/edi.
static void FlockClampSphere_00667680(f32 *center, f32 *pos, f32 a, f32 *vel,
                                      f32 b) {
  f32 d[3];
  f32 scale = b;
  a = a + scale;
  d[0] = pos[0] - center[0];
  d[1] = pos[1] - center[1];
  d[2] = pos[2] - center[2];
  f32 dx = d[0];
  f32 len2 = dx * dx + d[1] * d[1] + d[2] * d[2];
  if (len2 > FUN_00665a60(a)) {
    scale = a / NuSqrtSafe(len2);
    d[0] = d[0] * scale;
    d[1] = d[1] * scale;
    d[2] = d[2] * scale;
    if (NuFabs(d[1]) > a * (f64)0.9f) {
      vel[1] = -vel[1] * (f64)0.5f;
    }
    pos[0] = center[0] + d[0];
    pos[1] = center[1] + d[1];
    pos[2] = center[2] + d[2];
  }
}

// Put p on the line along u at the given x or z.
#define FLOCK_SET_X(p, value, u)                                               \
  do {                                                                         \
    f64 x_ = (value);                                                          \
    (p).x = x_;                                                                \
    (p).z = x_ * (u)[2] / (u)[0];                                              \
  } while (0)
#define FLOCK_SET_Z(p, value, u)                                               \
  do {                                                                         \
    f64 z_ = (value);                                                          \
    (p).x = (u)[0] * z_ / (u)[2];                                              \
    (p).z = z_;                                                                \
  } while (0)

// 3D form of FlockRayBox_00669280 (y is carried, never clipped).
// original takes u/a/b in ecx/eax/esi.
static f32 FlockRayBox3_006677c0(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len,
                                 f32 margin) {
  nuvec_s p;
  nuvec_s h = *(nuvec_s *)ext;
  h.x += margin;
  h.z += margin;
  nuvec_s d;
  d.x = a[0] - b[0];
  d.y = a[1] - b[1];
  d.z = a[2] - b[2];
  f32 d2 = d.x * d.x + d.y * d.y + d.z * d.z;
  f32 m = h.x > h.z ? h.x : h.z;
  f32 s = m * (f64)1.4142135f + len;
  if (d2 < FUN_00665a60(s)) {
    p.x = u[0] * len;
    p.y = u[1] * len;
    p.z = u[2] * len;
    p.x += d.x;
    p.y += d.y;
    p.z += d.z;
    if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) ||
        (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
      return 1e9f;
    }
    if (u[0] > 0.0f) {
      if (d.x < 0.0f) {
        FLOCK_SET_X(p, -h.x - d.x, u);
      }
    } else if (d.x > 0.0f) {
      FLOCK_SET_X(p, h.x - d.x, u);
    }
    f32 d_a = p.x * p.x + p.y * p.y + p.z * p.z;
    if (u[2] > 0.0f) {
      if (d.z < 0.0f) {
        FLOCK_SET_Z(p, -h.z - d.z, u);
      }
    } else if (d.z > 0.0f) {
      FLOCK_SET_Z(p, h.z - d.z, u);
    }
    f32 d_b = p.x * p.x + p.y * p.y + p.z * p.z;
    return d_a < d_b ? d_a : d_b;
  }
  return 1e9f;
}

// 669500 without the near-parallel early out. Original takes u/a/b in
// ecx/edx/esi.
static f32 FlockRayBox2_00667aa0(f32 *ext, f32 *b, f32 *a, f32 *u, f32 margin) {
  nuvec_s p;
  nuvec_s h = *(nuvec_s *)ext;
  h.x += margin;
  h.z += margin;
  nuvec_s d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  if (u[0] < 0.0f) {
    p.y = 0.0f;
    FLOCK_SET_X(p, -h.x - d.x, u);
  } else {
    p.y = 0.0f;
    FLOCK_SET_X(p, h.x - d.x, u);
  }
  f32 d_a = NuVecMagSqrInline(&p.x);
  if (u[2] < 0.0f) {
    FLOCK_SET_Z(p, -h.z - d.z, u);
  } else {
    FLOCK_SET_Z(p, h.z - d.z, u);
  }
  f32 d_b = NuVecMagSqrInline(&p.x);
  return d_a < d_b ? d_a : d_b;
}

static void FlockBounce_00667ba0(f32 *s, f32 *vec, f32 *vel, f32 *pos, f32 f) {
  nuvec_s b = *(nuvec_s *)vec;
  b.x += f;
  b.z += f;
  if (vel[0] < 0.0f) {
    if (pos[0] < s[0] - b.x) {
      pos[0] = s[0] - b.x;
      vel[0] = -vel[0];
    }
  } else {
    if (pos[0] > s[0] + b.x) {
      pos[0] = s[0] + b.x;
      vel[0] = -vel[0];
    }
  }
  if (vel[2] < 0.0f) {
    if (pos[2] < s[2] - b.z) {
      pos[2] = s[2] - b.z;
      vel[2] = -vel[2];
    }
  } else {
    if (pos[2] > s[2] + b.z) {
      pos[2] = s[2] + b.z;
      vel[2] = -vel[2];
    }
  }
}
extern f32 FRAMETIME;

// Moves the creatures of a flying flock: steers each one away from flock
// points, scared-of objects and the area border, along the spline or at random
// with the flock (cohesion and alignment), then turns and moves it.
void FUN_00667c60(void *world, GIZFLOCK *f) {
  GIZFLOCK *flock = f;
  sGizFlockSys *sys = (sGizFlockSys *)world;
  f32 max_speed = flock->max_speed;
  f32 slow_speed = flock->slow_factor * flock->max_speed;
  f32 scared_speed = flock->scared_factor * flock->max_speed;
  f32 look_time = flock->look_time;
  f32 spline_speed = flock->spline_speed * max_speed;
  f32 rest_from = flock->rest_max + 5.0;
  f32 rest_to = flock->rest_max + 8.0;
  i32 segment = 0;
  i32 spawn = 0;
  GIZFLOCKCREATURE *creature;
  u32 i;
  flock->spawn_timer -= FRAMETIME;
  if (flock->spawn_timer < 0.0f) {
    spawn = 1;
  }
  flock->min_dist = 1000000000.0f;
  flock->hit_count = 0;
  creature = flock->creatures;
  for (i = 0; i < flock->creature_count; i++, creature++) {
    u8 flags = creature->flags;
    if (flags & 2) {
      continue;
    }
    if (flags & 1) {
      nuvec_s pos;
      nuvec_s dir;
      nuvec_s step;
      nuvec_s delta;
      nuvec_s hit;
      nuvec_s side;
      nuvec_s target;
      f32 speed;
      f32 target_speed;
      f32 look;
      f32 nearest;
      f32 nearest2;
      f32 sign;
      f32 angle;
      f32 dist;
      f32 dot;
      i32 hit_type; // kind of the nearest hit, then the number of close
                    // creatures
      i32 avoiding;
      i32 scared;
      u32 j;
      f32 fc, fs;
      // Exact, but this spelling is a guess: these two and `delta.y` below give
      // the locals the symbol numbers that sort the float sums and products.
      (void)fs;
      (void)step.z;
      pos = creature->pos;
      speed = creature->speed;
      dir = creature->dir;
      NuVecScaleInline(&step.x, &dir.x, speed);
      target_speed = max_speed;
      // Exact, but a guess: the parentheses add one expression entry, which
      // sorts later operands.
      look = (speed * look_time);
      if (look < flock->radius) {
        look = flock->radius;
      }
      nearest = look;
      nearest2 = nearest * nearest;
      hit_type = 0;
      avoiding = 0;
      (void)delta.y;
      scared = 0;
      GIZFLOCKANTINODE *point = flock->points;
      for (j = 0; j < (u32)(flock->point_count + sys->moved_count +
                            sys->dyn_antinode_count);
           j++, point++) {
        if (j == flock->point_count) {
          point = sys->points_end;
        }
        if (point->flags & 4) {
          if (point->type == 0) {
            dist = FlockRaySphere_006673f0(&point->pos.x, &pos.x, &dir.x,
                                           point->radius, look, flock->radius);
            if (dist < nearest) {
              nearest = dist;
              nearest2 = nearest * nearest;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 1;
            }
          } else {
            dist = FlockRayBox3_006677c0(&point->pos.x, &point->v0c.x, &dir.x,
                                         &pos.x, look, flock->radius);
            if (dist < nearest2) {
              nearest = NuSqrtSafe(dist);
              nearest2 = dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 2;
            }
          }
        }
      }
      for (j = 0; j < (u32)g_unk00ad2588; j++) {
        Boid0066b400 *boid = &g_unk00ad2288[j];
        NuVecSubInline(&delta.x, &pos.x, boid->pos);
        if (NuVecMagSqrInline(&delta.x) < FUN_00665a60(look + boid->scale)) {
          target_speed = scared_speed;
          creature->rest_timer = 0.0f;
          if (speed < slow_speed) {
            speed = slow_speed;
          }
          scared = 1;
          dist = FlockRaySphere_006673f0(boid->pos, &pos.x, &dir.x, boid->scale,
                                         0.0f, 0.0f);
          if (dist < nearest) {
            nearest = dist;
            nearest2 = nearest * nearest;
            hit = *(nuvec_s *)boid->pos;
            sign = 1.0f;
            hit_type = 3;
          }
        }
      }
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          dist = FlockRayBox2_00667aa0(&flock->area_size.x, &flock->center.x,
                                       &pos.x, &dir.x, -flock->radius);
          if (dist < nearest2) {
            nearest = NuSqrtSafe(dist);
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        } else {
          dist = FlockRayHit(&flock->center.x, &pos.x, &dir.x,
                             flock->area_radius, look, -flock->radius);
          if (dist < nearest) {
            nearest = dist;
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        }
      }
      if (hit_type != 0) {
        avoiding = 1;
      }
      switch (hit_type) {
      default:
        FUN_00665d40(&side.x, &dir.x);
        NuVecSubInline(&delta.x, &pos.x, &hit.x);
        dist = NuVecMagSqrInline(&delta.x);
        delta.x += side.x;
        delta.y += side.y;
        delta.z += side.z;
        if (dist > NuVecMagSqrInline(&delta.x)) {
          FUN_00665dc0(&side.x, &side.x);
        }
        creature->flags = flags & 0xf3;
        FUN_00665dd0(&side.x, &side.x, sign);
        if (nearest > 0.0f) {
          f32 k;
          FUN_00665dd0(&side.x, &side.x, speed * 0.03f);
          if (scared) {
            target_speed = max_speed;
          } else {
            k = (target_speed - slow_speed) * (nearest / look);
            target_speed = slow_speed + k;
          }
        } else {
          FUN_00665dd0(&side.x, &side.x, 0.03f);
          target_speed = slow_speed;
        }
        FUN_00665d80(&step.x, &step.x, &side.x);
        break;
      case 0:
        creature->flags = flags & 0xf3;
        break;
      }
      if (flock->spline.spline != NULL) {
        segment = creature->segment;
        if (creature->rest_timer <= flock->rest_max) {
          i32 at_end;
          f32 radius2;
          at_end =
              FUN_00666890(&flock->spline, &target.x, &segment, &creature->frac,
                           FRAMETIME * spline_speed, (flock->flags >> 7) & 1);
          NuVecSubInline(&delta.x, &target.x, &pos.x);
          dist = NuVecMagSqrInline(&delta.x);
          radius2 = FUN_00665a60(flock->spline_radius);
          if (at_end) {
            if (dist > radius2) {
              step.x = delta.x * 0.01f;
              step.y = delta.y * 0.01f;
              step.z = delta.z * 0.01f;
              goto pull;
            }
            if (flock->flags & 0x40) {
              pos = *(nuvec_s *)flock->spline.spline->pts;
              creature->frac = 0.0f;
              segment = 0;
            } else {
              flock->finished_count++;
              creature->flags |= 2;
              if (flock->finished_count == flock->creature_count) {
                flock->visible = 0;
                flock->active = 1;
                flock->triggered = 1;
                flock->finished = 1;
              }
            }
          } else if (radius2 > 0.0f) {
            NuVecScaleInline(&delta.x, &delta.x,
                             dist > radius2 ? dist / radius2 * 0.005f
                                            : dist / radius2 * 0.002f);
            NuVecAddInline(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (!avoiding && !scared) {
        if (flock->rest_max > 0.0f) {
          if (creature->rest_timer <= flock->rest_max) {
            creature->rest_timer += FRAMETIME;
            if (creature->rest_timer > flock->rest_max) {
              creature->rest_timer =
                  NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
              target_speed = 0.01f;
            }
          } else {
            creature->rest_timer += FRAMETIME;
            target_speed = 0.01f;
            if (creature->rest_timer > rest_to) {
              creature->rest_timer =
                  NuRandFloat() * (flock->rest_max - flock->rest_min);
              speed = slow_speed;
            }
          }
        }
        if (creature->rest_timer <= flock->rest_max) {
          if (flock->turn_rate > 0.0f) {
            creature->turn += FRAMETIME * (flock->turn_rate * FUN_00665a70());
            if (creature->turn < -flock->turn_max) {
              creature->turn = -flock->turn_max;
            } else if (creature->turn > flock->turn_max) {
              creature->turn = flock->turn_max;
            }
            FUN_00665c90(&delta.x, &v001.x, creature->turn * 0.2f);
            NuVecAddInline(&delta.x, &delta.x, &v001.x);
            NuVecScaleInline(&delta.x, &delta.x, 0.5f);
            dot = NuVecDotInline(&delta.x, &v001.x);
            angle = FUN_00665a10(dot);
            if (delta.x < 0.0f) {
              angle = 6.2831854820251465 - angle;
            }
            fc = NuSinApproxRad_006657d0((f32)(angle + (f64)1.5707964f));
            fs = NuSinApproxRad_006657d0(angle);
            {
              f32 x = step.x * fc + step.z * fs;
              step.z = step.z * fc - step.x * fs;
              step.x = x;
            }
          }
          if (flock->climb_rate > 0.0f) {
            creature->climb += FRAMETIME * (FUN_00665a70() * flock->climb_rate);
            if (creature->climb < -flock->climb_max) {
              creature->climb = -flock->climb_max;
            } else if (creature->climb > flock->climb_max) {
              creature->climb = flock->climb_max;
            }
            step.y += creature->climb * 0.5f;
          }
          if (flock->flags & 1) {
            u32 n;
            for (j = 0; j < flock->creature_count; j++) {
              GIZFLOCKCREATURE *other = &flock->creatures[j];
              NuVecSubInline(&delta.x, &other->pos.x, &pos.x);
              other->dist2 = NuVecMagSqrInline(&delta.x);
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist = FUN_00665a60(flock->cohesion_radius);
            for (j = 0; j < flock->creature_count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist) {
                n++;
                NuVecAddInline(&delta.x, &delta.x, &flock->creatures[j].pos.x);
              }
            }
            if (n != 0) {
              NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
              NuVecSubInline(&delta.x, &delta.x, &pos.x);
              if (n > flock->crowd_count) {
                NuVecScaleInline(&delta.x, &delta.x, flock->cohesion * -0.01f);
              } else {
                NuVecScaleInline(&delta.x, &delta.x, flock->cohesion * 0.01f);
              }
              NuVecAddInline(&step.x, &step.x, &delta.x);
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist = FUN_00665a60(flock->alignment_radius);
            for (j = 0; j < flock->creature_count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist) {
                n++;
                NuVecAddInline(&delta.x, &delta.x, &flock->creatures[j].dir.x);
              }
            }
            if (n != 0) {
              NuVecScaleInline(&delta.x, &delta.x, 1.0f / n);
              NuVecSubInline(&delta.x, &delta.x, &step.x);
              NuVecScaleInline(&delta.x, &delta.x,
                               n > flock->crowd_count
                                   ? flock->alignment * -4.0f
                                   : flock->alignment * 4.0f);
              NuVecAddInline(&step.x, &step.x, &delta.x);
            }
          }
        }
      }
    pull:
      if (flock->center_pull > 0.0f) {
        NuVecSubInline(&delta.x, &flock->center.x, &pos.x);
        NuVecScaleInline(&delta.x, &delta.x, flock->center_pull);
        NuVecAddInline(&step.x, &step.x, &delta.x);
      }
      if (speed > target_speed) {
        speed *= 1.0f - FRAMETIME * 2.0f;
        if (speed < target_speed) {
          speed = target_speed;
        }
      } else if (speed < target_speed) {
        speed *= 1.0f + FRAMETIME * 2.0f;
        if (speed > target_speed) {
          speed = target_speed;
        }
      }
      NuVec3NormaliseUnk(&step.x, &step.x);
      dir = step;
      NuVecScaleInline(&step.x, &step.x, speed);
      dot = NuVecDotInline(&dir.x, &v001.x);
      angle = FUN_00665a10(dot);
      if (dir.x < 0.0f) {
        angle = 6.2831854820251465 - angle;
      }
      NuVecScaleInline(&step.x, &step.x, FRAMETIME);
      NuVecAddInline(&pos.x, &pos.x, &step.x);
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          FlockBounce_00667ba0(&flock->center.x, &flock->area_size.x, &dir.x,
                               &pos.x, -flock->radius);
          if (dir.y < 0.0f) {
            if (pos.y < flock->center.y - flock->area_size.y - flock->radius) {
              pos.y = flock->center.y - flock->area_size.y - flock->radius;
              dir.y = dir.y * -0.25f;
              creature->climb = 0.0f;
            }
          } else {
            if (pos.y > flock->area_size.y + flock->center.y - flock->radius) {
              pos.y = flock->area_size.y + flock->center.y - flock->radius;
              dir.y = dir.y * -0.25f;
              creature->climb = 0.0f;
            }
          }
        } else {
          FlockClampSphere_00667680(&flock->center.x, &pos.x,
                                    flock->area_radius, &dir.x, -flock->radius);
        }
      }
      creature->pos = pos;
      creature->angle = angle;
      creature->speed = speed;
      creature->dir = dir;
      creature->segment = (u8)segment;
    } else if (spawn) {
      creature->flags = flags | 1;
      flock->spawn_timer += flock->spawn_interval;
      flock->spawned_count++;
      if (flock->spawn_timer > 0.0f) {
        spawn = 0;
      }
    }
  }
}
// xz form of FlockRaySphere_006673f0 (circle); a negative result becomes
// 0.0001. original takes d/o in eax/ecx.
static f32 FlockRayCircle_00668f60(f32 *c, f32 *o, f32 *d, f32 a, f32 x,
                                   f32 y) {
  f32 v[3];
  f32 b, len2, t, u, disc, r;
  v[0] = o[0] - c[0];
  v[2] = o[2] - c[2];
  b = d[2] * v[2] + d[0] * v[0];
  if (b < 0.0f) {
    t = a + y;
    f32 vx = v[0];
    len2 = vx * vx + v[2] * v[2];
    u = t + x;
    if (len2 < FUN_00665a60(u)) {
      disc = len2 - FUN_00665a60(t);
      disc = FUN_00665a60(b) - disc;
      if (disc > 0.0f) {
        r = -b - NuSqrtSafe(disc);
        if (r < 0.0f) {
          return 0.0001f;
        }
        return r;
      }
    }
  }
  return 1e9f;
}

// Far (exit) hit of a ray from o along d with the xz circle at c, for a point
// o that lies inside radius t - x: 1e9f otherwise. original takes
// o/d in eax/edx.
static f32 FlockRayCircleExit_006690a0(f32 *c, f32 *o, f32 *d, f32 a, f32 x,
                                       f32 y) {
  f32 v[3];
  f32 t, w, len2, b, disc;
  t = a + y;
  v[0] = o[0] - c[0];
  v[2] = o[2] - c[2];
  y = v[2];
  len2 = y * y + v[0] * v[0];
  w = t - x;
  if (len2 > FUN_00665a60(w)) {
    b = v[2] * d[2] + v[0] * d[0];
    disc = len2 - FUN_00665a60(t);
    disc = FUN_00665a60(b) - disc;
    return NuSqrtSafe(disc) - b;
  }
  return 1e9f;
}

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count,
                                 sGizFlockSys *sys);

static void FUN_006691c0(f32 *q, f32 *p, f32 a, f32 b) {
  f32 d[3];
  a = a + b;
  d[0] = p[0] - q[0];
  d[2] = p[2] - q[2];
  f64 x = d[0];
  f32 len2 = x * x + d[2] * d[2];
  if (len2 > FUN_00665a60(a)) {
    a = a / NuSqrtSafe(len2);
    d[0] = d[0] * a;
    d[2] = d[2] * a;
    p[0] = q[0] + d[0];
    p[2] = q[2] + d[2];
  }
}

// Squared distance along (u * len) from point a-b to the entry face of an
// xz box of half extents ext[0..1] + margin; 1e9f on a miss.
// original takes u/a/b in ecx/edx/esi.
static f32 FlockRayBox_00669280(f32 *b, f32 *ext, f32 *u, f32 *a, f32 len,
                                f32 margin) {
  nuvec_s p;
  nuvec_s h = *(nuvec_s *)ext;
  h.x += margin;
  h.z += margin;
  nuvec_s d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  f32 d2 = d.x * d.x + d.z * d.z;
  f32 m = h.x > h.z ? h.x : h.z;
  f32 s = m * (f64)1.4142135f + len;
  if (d2 < FUN_00665a60(s)) {
    FUN_00665dd0(&p.x, u, len);
    p.x += d.x;
    p.z += d.z;
    if ((-h.x > d.x && p.x < -h.x) || (d.x > h.x && p.x > h.x) ||
        (-h.z > d.z && p.z < -h.z) || (d.z > h.z && p.z > h.z)) {
      return 1e9f;
    }
    if (u[0] > 0.0f) {
      if (d.x < 0.0f) {
        FLOCK_SET_X(p, -h.x - d.x, u);
      }
    } else if (d.x > 0.0f) {
      FLOCK_SET_X(p, h.x - d.x, u);
    }
    f32 d_a = p.x * p.x + p.z * p.z;
    if (u[2] > 0.0f) {
      if (d.z < 0.0f) {
        FLOCK_SET_Z(p, -h.z - d.z, u);
      }
    } else if (d.z > 0.0f) {
      FLOCK_SET_Z(p, h.z - d.z, u);
    }
    f32 d_b = p.x * p.x + p.z * p.z;
    return d_a < d_b ? d_a : d_b;
  }
  return 1e9f;
}

// Like FlockRayBox_00669280 but with a single entry face pick per axis, and a
// near-parallel early out. Original takes u/a/b in ecx/edx/esi.
static f32 FlockRayBox2_00669500(f32 *ext, f32 *b, f32 *a, f32 *u, f32 margin) {
  nuvec_s p;
  nuvec_s h = *(nuvec_s *)ext;
  h.x += margin;
  h.z += margin;
  nuvec_s d;
  d.x = a[0] - b[0];
  d.z = a[2] - b[2];
  if (NuFabs(u[2] + u[0]) < (f64)0.0001f) {
    return 1e9f;
  }
  if (u[0] < 0.0f) {
    FLOCK_SET_X(p, -h.x - d.x, u);
  } else {
    FLOCK_SET_X(p, h.x - d.x, u);
  }
  f32 d_a = p.x * p.x + p.z * p.z;
  if (u[2] < 0.0f) {
    FLOCK_SET_Z(p, -h.z - d.z, u);
  } else {
    FLOCK_SET_Z(p, h.z - d.z, u);
  }
  f32 d_b = p.x * p.x + p.z * p.z;
  return d_a < d_b ? d_a : d_b;
}

// Same body as FlockBounce_00667ba0, a second copy.
// original takes vel/pos/s in ecx/edx/esi.
static void FlockBounce_00669620(f32 *vec, f32 *pos, f32 *vel, f32 *s, f32 f) {
  nuvec_s b = *(nuvec_s *)vec;
  b.x += f;
  b.z += f;
  if (vel[0] < 0.0f) {
    if (pos[0] < s[0] - b.x) {
      pos[0] = s[0] - b.x;
      vel[0] = -vel[0];
    }
  } else {
    if (pos[0] > s[0] + b.x) {
      pos[0] = s[0] + b.x;
      vel[0] = -vel[0];
    }
  }
  if (vel[2] < 0.0f) {
    if (pos[2] < s[2] - b.z) {
      pos[2] = s[2] - b.z;
      vel[2] = -vel[2];
    }
  } else {
    if (pos[2] > s[2] + b.z) {
      pos[2] = s[2] + b.z;
      vel[2] = -vel[2];
    }
  }
}
extern i32 HIGHGAMEOBJECT;
extern GameObject_s *Obj;
void FUN_006696e0(void *world, GIZFLOCK *f);
void FUN_00667c60(void *world, GIZFLOCK *f);

struct CHARACTERMODEL_s;
struct Blk8 {
  f32 weight; // 0x00
  i32 f1;
  i32 idx;  // 0x08
  i32 next; // 0x0c
  i32 a;    // 0x10
  i32 b;    // 0x14
  i32 c;    // 0x18
  i32 d;    // 0x1c
};

extern i16 g_unk00961adc;
extern i16 g_unk00961a54;
extern "C" f32 NuAnimEndFrame(void *animation_data);
void ResetMiniAnimPacket(MINIANIMPACKET_s *packet, i32 animation);
void UpdateMiniAnimPacket(CHARACTERMODEL_s *model_,
                          MINIANIMPACKET_s *mini_packet, f32 frame_step,
                          f32 movement_speed, f32 blend_step);
void AnimPacket_MiniToFull(MINIANIMPACKET_s *mini_packet, ANIMPACKET_s *packet);
i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
i32 SetRndrBlock(Blk8 *src, i32 value);
i32 GameDrawCharacterModel(char *model, void *animation, numtx_s *matrix,
                           numtx_s *secondary, numtx_s *reflection,
                           numtx_s *auxiliary, char *object, u32 flags,
                           void *character_data);

extern GameObject_s *Player[8];
struct GameObject_s;

static __inline f32 FlockAngle_00667c60(f32 *dir) {
  f32 angle = FUN_00665a10(NuVecDotInline(dir, &v001.x));
  if (dir[0] < 0.0f) {
    angle = 6.2831854820251465 - angle;
  }
  return angle;
}

// Moves the creatures of a walking flock: the flat (xz) form of FUN_00667c60.
// A creature that is about to hit something also looks 20 degrees to both
// sides and turns to the free one.
void FUN_006696e0(void *world, GIZFLOCK *f) {
  GIZFLOCK *flock = f;
  sGizFlockSys *sys = (sGizFlockSys *)world;
  f32 max_speed = flock->max_speed;
  i32 segment;
  // Exact, but this spelling is a guess: the two equal arms are joined and
  // leave one more use of `sys` and of the 0.
  if (sys->dyn_antinode_count) {
    segment = 0;
  } else {
    segment = 0;
  }
  f32 slow_speed = flock->slow_factor * flock->max_speed;
  f32 scared_speed = flock->scared_factor * flock->max_speed;
  f32 look_time = flock->look_time;
  f32 spline_speed = flock->spline_speed * max_speed;
  f32 side_sin = NuSinApproxRad_006657d0(0.34906587f);
  f32 side_cos = NuSinApproxRad_006657d0(1.9198623f);
  nuvec_s rays[2]; // the view direction turned to each side
  rays->y = 0.0f;
  rays[1].y = 0.0f;
  f32 rest_from = flock->rest_max + 5.0;
  f32 rest_to = flock->rest_max + 8.0;
  i32 spawn = 0;
  GIZFLOCKCREATURE *creature;
  u32 i;
  flock->spawn_timer -= FRAMETIME;
  if (flock->spawn_timer < 0.0f) {
    spawn = 1;
  }
  creature = flock->creatures;
  for (i = 0; i < flock->creature_count; i++, creature++) {
    u8 flags = creature->flags;
    if (flags & 1) {
      nuvec_s pos;
      nuvec_s dir;
      nuvec_s step;
      nuvec_s delta;
      nuvec_s hit;
      nuvec_s side;
      nuvec_s target;
      nuvec_s away;
      f32 dists[2];
      f32 hits[2]; // kind of each side's nearest hit
      f32 speed;
      f32 target_speed;
      f32 look;
      f32 nearest;
      f32 nearest2;
      f32 sign;
      f32 angle;
      f32 dist;
      f32 dot;
      i32 hit_type; // kind of the nearest hit
      i32 avoiding;
      i32 scared;
      i32 spread;
      i32 both_clear; // nothing ahead on either side
      u32 j;
      pos = creature->pos;
      dir = creature->dir;
      speed = creature->speed;
      FUN_00665dd0(&step.x, &dir.x, speed);
      target_speed = max_speed;
      look = speed * look_time;
      nearest = look;
      nearest2 = look * look;
      // Exact, but this spelling is a guess: the two unused y give delta.y the
      // symbol number that sorts the products of `dot`.
      nuvec_s unused;
      (void)unused.y;
      (void)delta.y;
      NuVecZeroInline(&side.x);
      hit_type = 0;
      avoiding = 0;
      scared = 0;
      spread = 0;
      // Exact, but this spelling is a guess: always true, it adds expression
      // entries that sort the index of the creature loops below.
      __assume(spawn % 7 != 9);
      GIZFLOCKANTINODE *point = flock->points;
      for (j = 0; j < (u32)(flock->point_count + sys->moved_count +
                            sys->dyn_antinode_count);
           j++, point++) {
        if (j == flock->point_count) {
          point = sys->points_end;
        }
        if (point->flags & 4) {
          if (point->type == 0) {
            dist = FlockRayCircle_00668f60(&point->pos.x, &pos.x, &dir.x,
                                           point->radius, look, flock->radius);
            if (dist < nearest) {
              nearest = dist;
              nearest2 = dist * dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 1;
            }
          } else {
            dist = FlockRayBox_00669280(&point->pos.x, &point->v0c.x, &dir.x,
                                        &pos.x, look, flock->radius);
            if (dist < nearest2) {
              nearest = NuSqrtSafe(dist);
              nearest2 = dist;
              hit = point->pos;
              sign = 1.0f;
              hit_type = 2;
            }
          }
        }
      }
      for (j = 0; j < (u32)g_unk00ad2588; j++) {
        Boid0066b400 *boid = &g_unk00ad2288[j];
        FUN_00665da0(&delta.x, &pos.x, boid->pos);
        if (FUN_00665e10(&delta.x) < FUN_00665a60(boid->scale + look)) {
          target_speed = scared_speed;
          scared = 1;
          if (speed < max_speed) {
            speed = max_speed;
          }
          dist = FlockRayCircle_00668f60(boid->pos, &pos.x, &dir.x, boid->scale,
                                         look, 0.0f);
          if (dist < nearest) {
            nearest = dist;
            nearest2 = dist * dist;
            hit = *(nuvec_s *)boid->pos;
            sign = 1.0f;
            hit_type = 3;
          }
        }
      }
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          dist = FlockRayBox2_00669500(&flock->area_size.x, &flock->center.x,
                                       &pos.x, &dir.x, -flock->radius);
          if (dist < nearest2) {
            nearest = NuSqrtSafe(dist);
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        } else {
          dist = FlockRayCircleExit_006690a0(&flock->center.x, &pos.x, &dir.x,
                                             flock->area_radius, look,
                                             -flock->radius);
          if (dist < nearest) {
            nearest = dist;
            hit = flock->center;
            sign = -1.0f;
            hit_type = 4;
          }
        }
      }
      if (hit_type != 0) {
        u32 k;
        both_clear = 0;
        avoiding = 1;
        FUN_00665eb0(&rays->x, &dir.x, -side_sin, side_cos);
        FUN_00665eb0(&rays[1].x, &dir.x, side_sin, side_cos);
        for (k = 0; k < 2; k++) {
          dists[k] = look;
          point = flock->points;
          for (j = 0; j < (u32)(flock->point_count + sys->moved_count +
                                sys->dyn_antinode_count);
               j++, point++) {
            if (j == flock->point_count) {
              point = sys->points_end;
            }
            if (point->flags & 4) {
              if (point->type == 0) {
                dist =
                    FlockRayCircle_00668f60(&point->pos.x, &pos.x, &rays[k].x,
                                            point->radius, look, flock->radius);
                if (dist < dists[k]) {
                  dists[k] = dist;
                  hits[k] = 1.0f;
                }
              } else {
                dist = FlockRayBox_00669280(&point->pos.x, &point->v0c.x,
                                            &rays[k].x, &pos.x, look,
                                            flock->radius);
                if (dist < FUN_00665a60(dists[k])) {
                  dist = NuSqrtSafe(dist);
                  dists[k] = dist;
                  hits[k] = 2.0f;
                }
              }
            }
          }
          for (j = 0; j < (u32)g_unk00ad2588; j++) {
            Boid0066b400 *boid = &g_unk00ad2288[j];
            dist = FlockRayCircle_00668f60(boid->pos, &pos.x, &rays[k].x,
                                           boid->scale, look, 0.0f);
            if (dist < dists[k]) {
              dists[k] = dist;
              hits[k] = 3.0f;
            }
          }
          if (!(flock->flags & 0x4000)) {
            if (flock->flags & 8) {
              dist =
                  FlockRayBox2_00669500(&flock->area_size.x, &flock->center.x,
                                        &pos.x, &rays[k].x, -flock->radius);
              if (dist < FUN_00665a60(dists[k])) {
                dist = NuSqrtSafe(dist);
                dists[k] = dist;
                hits[k] = 4.0f;
              }
            } else {
              dist = FlockRayCircleExit_006690a0(&flock->center.x, &pos.x,
                                                 &rays[k].x, flock->area_radius,
                                                 look, -flock->radius);
              if (dist < dists[k]) {
                dists[k] = dist;
                hits[k] = 4.0f;
              }
            }
          }
        }
        if (dists[0] == look && dists[1] == look) {
          both_clear = 1;
        } else {
          if (flags & 4) {
            FUN_00665d40(&side.x, &dir.x);
          } else if (flags & 8) {
            FUN_00665d60(&side.x, &dir.x);
          } else if (dists[1] < dists[0]) {
            FUN_00665d40(&side.x, &dir.x);
            flags = (flags & ~8) | 4;
            creature->flags = flags;
          } else {
            FUN_00665d60(&side.x, &dir.x);
            flags = (flags & ~4) | 8;
            creature->flags = flags;
          }
          flags = creature->flags;
          if (flags & 4) {
            if (nearest > dists[1]) {
              nearest = dists[1];
            }
          } else {
            if (nearest > dists[0]) {
              nearest = dists[0];
            }
          }
        }
      }
      if (hit_type != 0) {
        if (both_clear) {
          FUN_00665d40(&side.x, &dir.x);
          FUN_00665da0(&delta.x, &pos.x, &hit.x);
          dist = FUN_00665e10(&delta.x);
          FUN_00665d80(&delta.x, &delta.x, &side.x);
          if (dist > FUN_00665e10(&delta.x)) {
            FUN_00665dc0(&side.x, &side.x);
          }
          creature->flags = flags & 0xf3;
          FUN_00665dd0(&side.x, &side.x, sign);
        }
        if (nearest != 0.0f) {
          f32 k;
          FUN_00665dd0(&side.x, &side.x, speed * 0.03f);
          k = (target_speed - slow_speed) * (nearest / look);
          target_speed = slow_speed + k;
        } else {
          FUN_00665dd0(&side.x, &side.x, 0.03f);
          target_speed = slow_speed;
        }
        FUN_00665d80(&step.x, &step.x, &side.x);
      } else {
        flags &= 0xf3;
        creature->flags = flags;
      }
      if (flock->spline.spline != NULL) {
        segment = creature->segment;
        if (!FUN_00666890(&flock->spline, &target.x, &segment, &creature->frac,
                          FRAMETIME * spline_speed, 0)) {
          f32 radius2;
          NuVecSubInline(&delta.x, &pos.x, &target.x);
          radius2 = FUN_00665a60(flock->spline_radius);
          if (radius2 > 0.0f) {
            f32 off2 = NuVecMagSqrInline(&delta.x);
            NuVecScaleInline(&delta.x, &delta.x, off2 / radius2 * -0.002f);
            NuVecAddInline(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (!avoiding && !scared) {
        if (flock->rest_max > 0.0f) {
          if (creature->rest_timer <= flock->rest_max) {
            creature->rest_timer += FRAMETIME;
            if (creature->rest_timer > flock->rest_max) {
              creature->rest_timer =
                  NuRandFloat() * (rest_to - rest_from) + flock->rest_max;
              target_speed = 0.01f;
            }
          } else {
            creature->rest_timer += FRAMETIME;
            target_speed = 0.01f;
            if (creature->rest_timer > rest_to) {
              creature->rest_timer =
                  NuRandFloat() * (flock->rest_max - flock->rest_min);
              speed = slow_speed;
            }
          }
        }
        if (creature->rest_timer <= flock->rest_max) {
          if (flock->turn_rate > 0.0f) {
            creature->turn += FRAMETIME * (flock->turn_rate * FUN_00665a70());
            if (creature->turn < -flock->turn_max) {
              creature->turn = -flock->turn_max;
            } else if (creature->turn > flock->turn_max) {
              creature->turn = flock->turn_max;
            }
            FUN_00665c90(&delta.x, &v001.x, creature->turn * 0.2f);
            NuVecAddInline(&delta.x, &delta.x, &v001.x);
            NuVecScaleInline(&delta.x, &delta.x, 0.5f);
            dot = NuVecDotInline(&delta.x, &v001.x);
            angle = FUN_00665a10(dot);
            if (delta.x < 0.0f) {
              angle = 6.2831854820251465 - angle;
            }
            FUN_00665c90(&step.x, &step.x, angle);
            FUN_00665c90(&dir.x, &dir.x, angle);
          }
          if (flock->flags & 1) {
            u32 n;
            for (j = 0; j < flock->creature_count; j++) {
              GIZFLOCKCREATURE *other = &flock->creatures[j];
              FUN_00665da0(&delta.x, &other->pos.x, &pos.x);
              other->dist2 = FUN_00665e10(&delta.x);
            }
            NuVecZeroInline(&away.x);
            spread = 1;
            dist = FUN_00665a60(flock->away_radius);
            for (j = 0; j < flock->creature_count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist) {
                FUN_00665da0(&delta.x, &flock->creatures[j].pos.x, &pos.x);
                FUN_00665da0(&away.x, &away.x, &delta.x);
              }
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist = FUN_00665a60(flock->cohesion_radius);
            for (j = 0; j < flock->creature_count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist) {
                n++;
                FUN_00665d80(&delta.x, &delta.x, &flock->creatures[j].pos.x);
              }
            }
            if (n != 0) {
              FUN_00665dd0(&delta.x, &delta.x, 1.0f / n);
              FUN_00665da0(&delta.x, &delta.x, &pos.x);
              if (n > flock->crowd_count) {
                FUN_00665dd0(&delta.x, &delta.x, flock->cohesion * -0.01f);
              } else {
                FUN_00665dd0(&delta.x, &delta.x, flock->cohesion * 0.01f);
              }
              FUN_00665d80(&step.x, &step.x, &delta.x);
            }
            NuVecZeroInline(&delta.x);
            n = 0;
            dist = FUN_00665a60(flock->alignment_radius);
            for (j = 0; j < flock->creature_count; j++) {
              if (j != i && flock->creatures[j].dist2 < dist) {
                n++;
                FUN_00665d80(&delta.x, &delta.x, &flock->creatures[j].dir.x);
              }
            }
            if (n != 0) {
              FUN_00665dd0(&delta.x, &delta.x, 1.0f / n);
              FUN_00665da0(&delta.x, &delta.x, &step.x);
              if (n > flock->crowd_count) {
                FUN_00665dd0(&delta.x, &delta.x, flock->alignment * -4.0f);
              } else {
                FUN_00665dd0(&delta.x, &delta.x, flock->alignment * 4.0f);
              }
              FUN_00665d80(&step.x, &step.x, &delta.x);
            }
          }
          if (flock->center_pull > 0.0f) {
            FUN_00665da0(&delta.x, &flock->center.x, &pos.x);
            FUN_00665dd0(&delta.x, &delta.x, flock->center_pull);
            FUN_00665d80(&step.x, &step.x, &delta.x);
          }
        }
      }
      if (speed > target_speed) {
        speed *= 1.0f - FRAMETIME * 2.0f;
        if (speed < target_speed) {
          speed = target_speed;
        }
      } else if (speed < target_speed) {
        speed *= 1.0f + FRAMETIME * 2.0f;
        if (speed > target_speed) {
          speed = target_speed;
        }
      }
      FUN_00665e30(&step.x, &step.x);
      dir = step;
      FUN_00665dd0(&step.x, &step.x, speed);
      dot = dir.x * v001.x + dir.z * v001.z;
      angle = FUN_00665a10(dot);
      if (dir.x < 0.0f) {
        angle = 6.2831854820251465 - angle;
      }
      if (spread) {
        FUN_00665d80(&step.x, &step.x, &away.x);
      }
      FUN_00665dd0(&step.x, &step.x, FRAMETIME);
      FUN_00665d80(&pos.x, &pos.x, &step.x);
      if (!(flock->flags & 0x4000)) {
        if (flock->flags & 8) {
          FlockBounce_00669620(&flock->area_size.x, &pos.x, &dir.x,
                               &flock->center.x, -flock->radius);
        } else {
          FUN_006691c0(&flock->center.x, &pos.x, flock->area_radius,
                       -flock->radius);
        }
      }
      creature->pos = pos;
      creature->angle = angle;
      creature->speed = speed;
      creature->dir = dir;
      creature->segment = (u8)segment;
    } else if (spawn) {
      creature->flags = flags | 1;
      flock->spawn_timer += flock->spawn_interval;
      flock->spawned_count++;
      if (flock->spawn_timer > 0.0f) {
        spawn = 0;
      }
    }
  }
}
static __declspec(noinline) void FUN_0066acd0(void *world, GIZFLOCK *f) {
  if (f->hit_count != 0) {
    GameAudio_PlaySfxById(GetSfxId("Bat_Swarm"), &f->min_pos, 0, 0);
  }
  if (f->flags_lo & 2) {
    FUN_00667c60(world, f);
  } else {
    FUN_006696e0(world, f);
  }
}

static __declspec(noinline) void FUN_0066ad20(numtx_s *m, nuvec_s *pos,
                                              f32 angle) {
  NuMtxSetRotationY(m, 0x8000 - (i32)(angle * (f64)-10430.378f));
  m->m30 = pos->x;
  m->m31 = pos->y;
  m->m32 = pos->z;
}

// Animates one flock's creature models (char special) or draws its creature
// specials (extra special); the flock arrives in esi.
static void FUN_0066ad60(GIZFLOCK *f) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVecDistSqrUnk(0, 0, 0);
    FUN_00665d00(0, 0, 0, 0);
    FUN_00665df0(0, 0);
    FUN_0066acd0(0, 0);
    FUN_0066ad20(0, 0, 0);
  }
  Blk8 blks[5];
  ANIMPACKET_s full;
  numtx_s mtx;
  nuvec_s d;
  GameObject_s *p1;
  GameObject_s *p2;
  MINIANIMPACKET_s *pk;
  GIZFLOCKCREATURE *c;
  CHARACTERMODEL_s *model;
  f32 t;
  f32 dist;
  f32 step;
  f32 acc;
  i32 i;
  i32 b;
  i32 per;
  i32 idx;
  i32 nxt;

  if (f->flags & 0x10000) {
    t = f->anim_time;
    memset(blks, 0, sizeof(blks));
    for (i = 0; i < 5; i++) {
      idx = (i32)t;
      blks[i].idx = idx;
      nxt = idx + 1;
      blks[i].weight = 1.0f - (t - idx);
      if (nxt >= 8)
        nxt = 0;
      t = (f32)(t + 1.3333333730697632);
      blks[i].next = nxt;
      blks[i].d = 0x20;
      blks[i].c = 0x80;
      blks[i].b = 0x80;
      blks[i].a = 0x80;
      if (t >= 8.0f)
        t = (f32)(t - 8.0);
    }
    f->anim_time = f->anim_speed * FRAMETIME + f->anim_time;
    if (f->anim_time >= 8.0f)
      f->anim_time = 0.0f;
  } else if (f->flags & 0x20000) {
    if ((i16)f->char_id >= 0) {
      if (f->state_flags & 4) {
        if (f->packets[0].requested_animation_id != g_unk00961adc) {
          step = NuAnimEndFrame(
                     apicharsys
                         ->models[apicharsys->playermodelids[(i16)f->char_id]]
                         .animations[g_unk00961adc]) /
                 6.0;
          acc = 0.0f;
          for (i = 0; i < 5; i++) {
            f->packets[i].requested_animation_id = g_unk00961adc;
            ResetMiniAnimPacket(&f->packets[i], g_unk00961adc);
            f->packets[i].previous_time = acc;
            f->packets[i].current_time = acc;
            acc = acc + step;
          }
        }
      } else if (f->packets[0].requested_animation_id != g_unk00961a54) {
        step =
            NuAnimEndFrame(
                apicharsys->models[apicharsys->playermodelids[(i16)f->char_id]]
                    .animations[g_unk00961a54]) /
            6.0;
        acc = 0.0f;
        for (i = 0; i < 5; i++) {
          f->packets[i].requested_animation_id = g_unk00961a54;
          ResetMiniAnimPacket(&f->packets[i], g_unk00961a54);
          f->packets[i].previous_time = acc;
          f->packets[i].current_time = acc;
          acc = acc + step;
        }
      }
    }
  }
  if ((f->flags & 0x20000) && (i16)f->char_id >= 0) {
    per = (i32)f->creature_count / 5;
    pk = &f->packets[0];
    b = 0;
    UpdateMiniAnimPacket(
        &apicharsys->models[apicharsys->playermodelids[(i16)f->char_id]], pk,
        FRAMETIME * 30.0, 1.0f, FRAMETIME);
    AnimPacket_MiniToFull(pk, &full);
    for (i = 0; i < f->creature_count; i++) {
      if ((f->creatures[i].flags & 1) && !(f->creatures[i].flags & 2)) {
        c = &f->creatures[i];
        NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
        mtx.m30 = c->pos.x;
        mtx.m31 = c->pos.y;
        mtx.m32 = c->pos.z;
        GameDrawCharacterModel(
            (char *)&apicharsys
                ->models[apicharsys->playermodelids[(i16)f->char_id]]
                .model_id,
            &full, &mtx, 0, 0, 0, 0,
            apicharsys->char_data[(i16)f->char_id]
                .game_character->layer_mask_low,
            0);
        if (--per == 0) {
          per = (i32)f->creature_count / 5;
          b++;
          if (b < 5) {
            UpdateMiniAnimPacket(
                &apicharsys
                     ->models[apicharsys->playermodelids[(i16)f->char_id]],
                &f->packets[b], FRAMETIME * 30.0, 1.0f, FRAMETIME);
            AnimPacket_MiniToFull(&f->packets[b], &full);
          }
        }
      }
    }
  } else {
    c = f->creatures;
    p1 = 0;
    p2 = 0;
    if (Player[0] != 0 && (Player[0]->flags1fc & 1) &&
        (Player[0]->flags1fc & 0x1000) && (Player[0]->flags1fc & 0x80))
      p1 = Player[0];
    if (Player[1] != 0 && (Player[1]->flags1fc & 1) &&
        (Player[1]->flags1fc & 0x1000) && (Player[1]->flags1fc & 0x80))
      p2 = Player[1];
    per = (i32)f->creature_count / 5;
    b = 0;
    SetRndrBlock(&blks[0], 1);
    for (i = 0; i < f->creature_count; i++) {
      if ((c->flags & 1) && !(c->flags & 2)) {
        NuMtxSetRotationY(&mtx, 0x8000 - (i32)(c->angle * -10430.3779296875));
        mtx.m30 = c->pos.x;
        mtx.m31 = c->pos.y;
        mtx.m32 = c->pos.z;
        if (NuSpecialDrawAt(&f->special, &mtx)) {
          f->hit_count++;
          if (p1 != 0) {
            d.x = p1->position.x - c->pos.x;
            d.y = p1->position.y - c->pos.y;
            d.z = p1->position.z - c->pos.z;
            dist = d.x * d.x + d.y * d.y + d.z * d.z;
            if (dist < f->min_dist) {
              f->min_dist = dist;
              f->min_pos = c->pos;
            }
            if (p2 != 0) {
              d.x = p2->position.x - c->pos.x;
              d.y = p2->position.y - c->pos.y;
              d.z = p2->position.z - c->pos.z;
              dist = d.x * d.x + d.y * d.y + d.z * d.z;
              if (dist < f->min_dist) {
                f->min_dist = dist;
                f->min_pos = c->pos;
              }
            }
          }
        }
        if (--per == 0) {
          per = (i32)f->creature_count / 5;
          b++;
          if (b < 5)
            SetRndrBlock(&blks[b], 1);
        }
      }
      c++;
    }
  }
}

static void GizFlock_UpdateBoids(GIZFLOCK *flocks, u16 count,
                                 sGizFlockSys *sys) {
  if (flocks == NULL)
    return;
  GIZFLOCK *flock = flocks;
  for (i32 n = 0; n < count; n++, flock++) {
    u16 *fl = &flock->state_flags;
    if ((*fl & 2) == 0)
      continue;
    if ((*fl & 0xc) == 0) {
      if ((*fl & 0x10) != 0) {
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
          GameObject_s *obj = &Obj[i];
          if ((obj->flags1fc & 0x1000) == 0 || obj->b257 != 0)
            continue;
          u8 mask = flock->trigger_mask;
          if ((mask & 1) != 0 && obj->b24c == -1)
            continue;
          if ((mask & 2) != 0 && (obj->flags1f8 & 1) == 0)
            continue;
          if ((mask & 4) != 0 && (obj->p54->model_flags & 0x2000) == 0)
            continue;
          nuvec_s d;
          nuvec_s *center = &flock->trigger_position;
          NuVecSubInline(&d.x, &obj->collision_position.x, &center->x);
          if (NuVecMagSqrInline(&d.x) <
                  flock->trigger_radius * flock->trigger_radius &&
              (flock->trigger_type != 4 && flock->trigger_type != 5 ||
               !(obj->collision_position.x <
                     flock->trigger_position.x - flock->trigger_size.x ||
                 obj->collision_position.x >
                     flock->trigger_size.x + center->x ||
                 obj->collision_position.z <
                     flock->trigger_position.z - flock->trigger_size.z ||
                 obj->collision_position.z >
                     flock->trigger_size.z + center->z ||
                 obj->collision_position.y <
                     flock->trigger_position.y - flock->trigger_size.y ||
                 obj->collision_position.y >
                     flock->trigger_size.y + center->y))) {
            *fl |= 5;
            break;
          }
        }
      }
    } else {
      g_unk00ad2588 = 0;
      if ((flock->flags_lo & 0x200) != 0) {
        Boid0066b400 *b = g_unk00ad2288;
        for (i32 i = 0; i < HIGHGAMEOBJECT; i++) {
          GameObject_s *obj = &Obj[i];
          if ((obj->flags1fc & 1) != 0 && (obj->flags1fc & 0x1000) != 0 &&
              obj->b257 == 0) {
            b->kind = 0;
            *(nuvec_s *)b->pos = obj->collision_position;
            if ((flock->flags_lo & 2) == 0)
              b->pos[1] = flock->center.y;
            b->kind = 0;
            b->scale = obj->collision_radius * 3.0;
            b->w = 1.0f;
            if ((obj->flags1f8 & 1) != 0) {
              if ((flock->flags_lo & 0x800) != 0) {
                b->kind = 1;
                b->scale = flock->f188 * b->scale;
                b->w = 1.0f;
              } else if ((flock->flags_lo & 0x2000) != 0) {
                b->kind = 2;
                b->scale = flock->f18c * b->scale;
                b->w = -1.0f;
              }
            } else {
              if ((flock->flags_lo & 0x400) != 0) {
                b->kind = 1;
                b->scale = flock->f188 * b->scale;
                b->w = 1.0f;
              } else if ((flock->flags_lo & 0x1000) != 0) {
                b->kind = 2;
                b->scale = flock->f18c * b->scale;
                b->w = -1.0f;
              }
            }
            g_unk00ad2588++;
            b++;
          }
        }
      }
      if (flock->hit_count != 0)
        GameAudio_PlaySfxById(GetSfxId("Bat_Swarm"), &flock->min_pos, 0, 0);
      if (flock->flags_lo & 2)
        FUN_00667c60(sys, flock);
      else
        FUN_006696e0(sys, flock);
    }
  }
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys) {
  sGizFlockSys *p = sys;
  if (p->count != 0) {
    GizFlock_UpdateBoids(p->flocks, p->count, sys);
  }
  if (p->dyn_count != 0) {
    GizFlock_UpdateBoids(p->dyn_flocks, p->dyn_count, sys);
  }
  p->dyn_antinode_count = 0;
}

void GizFlock_Draw(void *unused, u8 *sys) {
  i32 i, j;
  for (i = 0; i < ((sGizFlockSys *)sys)->count; i++) {
    if (((sGizFlockSys *)sys)->flocks[i].visible)
      FUN_0066ad60(&((sGizFlockSys *)sys)->flocks[i]);
  }
  for (j = 0; j < ((sGizFlockSys *)sys)->dyn_count; j++) {
    if (((sGizFlockSys *)sys)->dyn_flocks[j].visible)
      FUN_0066ad60(&((sGizFlockSys *)sys)->dyn_flocks[j]);
  }
}

static i32 GizFlock_AssignCreatures(WORLDINFO_s *world) {
  sGizFlockSys *sys;
  GIZFLOCKCREATURE *creature;
  i16 remaining;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL)
    return 0;
  remaining = world->current_level->max_flock_creatures;
  creature = sys->creatures;
  for (i = 0; i < sys->count; i++) {
    if (remaining <= 0) {
      sys->flocks[i].creatures = NULL;
      sys->flocks[i].creature_count = 0;
    } else {
      GIZFLOCK *flocks = sys->flocks;

      flocks[i].creatures = creature;
      if (sys->flocks[i].creature_count > remaining)
        sys->flocks[i].creature_count = remaining;
      creature += sys->flocks[i].creature_count;
      remaining -= sys->flocks[i].creature_count;
    }
  }
  return 1;
}

static GIZFLOCKCREATURE *FUN_0066b8b0(WORLDINFO_s *owner, u16 *out) {
  sGizFlockSys *a;
  GIZFLOCKCREATURE *creature;
  i16 remaining;
  i32 i;

  if (owner == NULL || (a = owner->gizflock_sys) == NULL)
    return NULL;
  creature = a->dyn_creatures;
  if (creature == NULL)
    return NULL;
  remaining = a->dyn_creature_cap;
  i = a->dyn_count;
  if (i > 0) {
    u16 *count = &a->dyn_flocks->creature_count;
    do {
      remaining -= *count;
      creature += *count;
      count += sizeof(GIZFLOCK) / sizeof(*count);
    } while (--i != 0);
  }
  if (remaining <= 0)
    goto none;
  if (remaining < *out)
    *out = remaining;
  return creature;
none:
  return NULL;
}

GIZFLOCK *FUN_0066b920(WORLDINFO_s *owner, u16 value) {
  sGizFlockSys *a = owner->gizflock_sys;
  GIZFLOCK *item = NULL;
  u16 idx = a->dyn_count;
  if (idx < a->dyn_flock_cap) {
    item = &a->dyn_flocks[idx];
    GIZFLOCKCREATURE *r = FUN_0066b8b0(owner, &value);
    item->creatures = r;
    if (r == 0) {
      return NULL;
    }
    item->creature_count = value;
    a->dyn_count += 1;
  }
  return item;
}

sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world) {
  sGizFlockSys *sys;
  sys = (sGizFlockSys *)GameBufferAlloc(&world->buffer_ptr, &world->buffer_end,
                                        0x64);
  if (world->current_level->max_flocks > 0) {
    sys->flocks =
        (GIZFLOCK *)GameBufferAlloc(&world->buffer_ptr, &world->buffer_end,
                                    world->current_level->max_flocks * 0x1d4);
  }
  if ((u16)world->current_level->max_flock_creatures > 0) {
    sys->creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(
        &world->buffer_ptr, &world->buffer_end,
        (u16)world->current_level->max_flock_creatures * 0x38);
  }
  i32 points = world->current_level->max_dynamic_flock_antinodes +
               world->current_level->max_flock_antinodes + g_unk00ad2591;
  if (points != 0) {
    sys->points = (GIZFLOCKANTINODE *)GameBufferAlloc(
        &world->buffer_ptr, &world->buffer_end, points * 0x60);
    sys->dyn_antinodes =
        &sys->points[world->current_level->max_flock_antinodes];
  }
  sys->dyn_antinode_cap =
      world->current_level->max_dynamic_flock_antinodes + g_unk00ad2591;
  sys->dyn_flock_cap = world->current_level->max_dynamic_flocks + g_unk00ad2590;
  if (sys->dyn_flock_cap != 0) {
    sys->dyn_flocks = (GIZFLOCK *)GameBufferAlloc(
        &world->buffer_ptr, &world->buffer_end, sys->dyn_flock_cap * 0x1d4);
  }
  sys->dyn_creature_cap =
      world->current_level->max_dynamic_flock_creatures + g_unk00ad2594;
  if (sys->dyn_creature_cap != 0) {
    sys->dyn_creatures = (GIZFLOCKCREATURE *)GameBufferAlloc(
        &world->buffer_ptr, &world->buffer_end, sys->dyn_creature_cap * 0x38);
  }
  sys->count = 0;
  sys->dyn_count = 0;
  sys->point_count = 0;
  sys->dyn_antinode_count = 0;
  world->gizflock_sys = sys;
  return sys;
}

static void GizFlock_SortPoints(sGizFlockSys *sys) {
  GIZFLOCKANTINODE tmp;
  GIZFLOCKANTINODE *last;
  i32 i;
  i32 j;
  i32 k;

  sys->points_end = sys->dyn_antinodes = &sys->points[sys->point_count];
  last = sys->points_end - 1;
  sys->moved_count = 0;
  for (i = 0; i < sys->point_count; i++) {
    if (sys->points[i].flags & 1) {
      tmp = sys->points[i];
      sys->point_count--;
      for (j = i; j < sys->point_count + sys->moved_count; j++)
        sys->points[j] = sys->points[j + 1];
      *last = tmp;
      sys->points_end--;
      sys->moved_count++;
      for (k = 0; k < sys->count; k++) {
        if (sys->flocks[k].points > &sys->points[i])
          sys->flocks[k].points--;
      }
      i--;
    }
  }
}

static i32 GizFlock_FindExtraSpecial(WORLDINFO_s *world, nuhspecial_s *special,
                                     char *name, f32 *anim_speed) {
  sGizFlockSys *sys;
  i32 i;

  if (world == NULL || (sys = world->gizflock_sys) == NULL || special == NULL)
    return 0;
  for (i = 0; i < sys->extra_count; i++) {
    nugscn_s *scene = sys->extras[i].scene;
    if (NuSpecialFind(scene, special, name, 1)) {
      *anim_speed = sys->extras[i].anim_speed;
      return 1;
    }
  }
  return 0;
}

i32 GizFlock_Load(void *world_ptr, void *sys_ptr) {
  WORLDINFO_s *world = (WORLDINFO_s *)world_ptr;
  sGizFlockSys *sys = (sGizFlockSys *)sys_ptr;
  char name[0x100];
  GIZFLOCK *flock;
  i32 version;
  u32 count;
  u32 total;
  u32 i;
  i32 j;
  i32 n;
  GIZFLOCKANTINODE *point;

  if (sys->count == 0) {
    count = edSpline_GetNumSplines(world);
    total = 0;
    for (i = 0; i < count; i++) {
      if (edSpline_GetSplineType(world, i) == dat_00ad1fd0)
        total += *(i16 *)edSpline_GetSplinePtr(world, i);
    }
    if (total > 0) {
      sys->p30 =
          GameBufferAlloc(&world->buffer_ptr, &world->buffer_end, total * 4);
      GizFlock_CalcSplineLengths(world);
    }
    version = EdFileReadInt();
    sys->count = EdFileReadShort();
    point = sys->points;
    flock = sys->flocks;
    for (i = 0; i < sys->count; i++, flock++) {
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(flock->name, n);
        flock->name[n] = 0;
      }
      n = EdFileReadChar();
      memset(&flock->special, 0, sizeof(flock->special));
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
      } else {
        NuStrCpy(name, "Bat_Special");
      }
      if (GizFlock_FindExtraSpecial(world, &flock->special, name,
                                    &flock->anim_speed)) {
        flock->char_special = 0;
        flock->extra_special = 1;
      } else if (g_unk00ad68fc != NULL && g_unk00ad6904 != NULL) {
        i32 id;
        for (j = 0; (id = g_unk00ad68fc(j)) != -1; j++) {
          if (NuStrCmp(name, g_unk00ad6904(id)) == 0) {
            flock->char_id = id;
            flock->extra_special = 0;
            flock->char_special = 1;
            break;
          }
        }
      }
      flock->creature_count = EdFileReadShort();
      *(u32 *)((u8 *)flock + 0x18) = EdFileReadUnsignedInt();
      EdFileReadNuVec(&flock->position);
      flock->turn_rate = EdFileReadFloat();
      flock->turn_max = EdFileReadFloat();
      flock->climb_rate = EdFileReadFloat();
      flock->climb_max = EdFileReadFloat();
      if (version > 1) {
        flock->rest_min = EdFileReadFloat();
        flock->rest_max = EdFileReadFloat();
        flock->f4c = EdFileReadFloat();
        flock->f50 = EdFileReadFloat();
      }
      flock->crowd_count = EdFileReadShort();
      flock->cohesion = EdFileReadFloat();
      flock->cohesion_radius = EdFileReadFloat();
      flock->away_radius = EdFileReadFloat();
      flock->alignment = EdFileReadFloat();
      flock->alignment_radius = EdFileReadFloat();
      if (version > 1)
        flock->spawn_interval = EdFileReadFloat();
      flock->max_speed = EdFileReadFloat();
      flock->slow_factor = EdFileReadFloat();
      flock->scared_factor = EdFileReadFloat();
      flock->look_time = EdFileReadFloat();
      flock->radius = EdFileReadFloat();
      flock->area_radius = EdFileReadFloat();
      EdFileReadNuVec(&flock->area_size);
      flock->center_pull = EdFileReadFloat();
      n = EdFileReadChar();
      if (n != 0) {
        EdFileRead(name, n);
        name[n] = 0;
        flock->spline.spline = (nugspline_s *)edSpline_SplineFind(world, name);
        if (flock->spline.spline != NULL)
          GizFlockSpline_SetLengthPtr(world, (i32 *)&flock->spline.spline);
      }
      flock->spline_speed = EdFileReadFloat();
      flock->spline_radius = EdFileReadFloat();
      flock->f188 = EdFileReadFloat();
      flock->f18c = EdFileReadFloat();
      flock->point_count = EdFileReadShort();
      if (flock->point_count != 0) {
        flock->points = point;
        for (j = 0; j < flock->point_count; point++, j++) {
          flock->points[j].type = EdFileReadUnsignedChar();
          flock->points[j].flags = EdFileReadUnsignedChar();
          n = EdFileReadChar();
          if (n != 0) {
            EdFileRead(flock->points[j].name, n);
            flock->points[j].name[n] = 0;
          }
          EdFileReadNuVec(&flock->points[j].pos);
          if (flock->points[j].type == 0)
            flock->points[j].radius = EdFileReadFloat();
          else if (flock->points[j].type == 1)
            EdFileReadNuVec(&flock->points[j].v0c);
          sys->point_count++;
        }
      }
      flock->trigger_type = EdFileReadUnsignedChar();
      flock->trigger_mask = EdFileReadUnsignedChar();
      EdFileReadNuVec(&flock->trigger_offset);
      if (flock->trigger_type == 2 || flock->trigger_type == 3)
        flock->trigger_radius = EdFileReadFloat();
      else if (flock->trigger_type == 4 || flock->trigger_type == 5)
        EdFileReadNuVec(&flock->trigger_size);
    }
    GizFlock_AssignCreatures(world);
    GizFlock_SortPoints(sys);
    return 1;
  }
  return 0;
}

void GizFlock_UpdateAllBoids(void *unused, sGizFlockSys *sys);
void GizFlock_Draw(void *unused, u8 *sys);
void GizFlock_Activate(GIZMO *gizmo, i32 active);
void GizFlock_StoreProgress(i32 enable, sGizFlockSys *set, u32 *bits);
void GizFlock_Reset(void *world, void *unused, void *progress);
sGizFlockSys *GizFlock_ReserveBufferSpace(WORLDINFO_s *world);

ADDGIZMOTYPE *GizFlock_RegisterGizmo(i32 type_id) {
  static ADDGIZMOTYPE addtype;

  addtype = Default_ADDGIZMOTYPE;
  addtype.progress_size = 0;
  addtype.fns.late_update_fn = NULL;
  addtype.fns.panel_draw_fn = NULL;
  addtype.fns.activate_rev_fn = NULL;
  addtype.fns.set_visibility_fn = NULL;
  addtype.fns.get_visibility_fn = NULL;
  addtype.fns.using_special_fn = NULL;
  addtype.fns.bolt_hit_plat_fn = NULL;
  addtype.fns.get_best_bolt_target_fn = NULL;
  addtype.fns.bolt_hit_fn = NULL;
  addtype.fns.pre_load_fn = NULL;
  addtype.fns.post_load_fn = NULL;
  addtype.fns.add_level_sfx_fn = NULL;
  flock_gizmotype_id = type_id;
  addtype.name = "GizFlock";
  addtype.prefix = "";
  addtype.fns.get_max_gizmos_fn = GizFlock_GetMaxGizmos;
  addtype.fns.add_gizmos_fn = GizFlock_AddGizmos;
  addtype.fns.early_update_fn =
      ((void (*)(void *, void *, f32))GizFlock_UpdateAllBoids);
  addtype.fns.draw_fn = ((void (*)(void *, void *, f32))GizFlock_Draw);
  addtype.fns.get_gizmo_name_fn = GizFlock_GetGizmoName;
  addtype.fns.get_output_fn = GizFlock_GetOutput;
  addtype.fns.get_output_name_fn = GizFlock_GetOutputName;
  addtype.fns.get_num_outputs_fn = GizFlock_GetNumOutputs;
  addtype.fns.activate_fn = GizFlock_Activate;
  addtype.fns.get_pos_fn = GizFlock_GetPos;
  addtype.fns.allocate_progress_data_fn = GizFlock_AllocateProgressData;
  addtype.fns.clear_progress_fn = GizFlock_ClearProgress;
  addtype.fns.store_progress_fn =
      ((void (*)(void *, void *, void *))GizFlock_StoreProgress);
  addtype.fns.reset_fn = GizFlock_Reset;
  addtype.fns.reserve_buffer_space_fn =
      ((void *(*)(void *))GizFlock_ReserveBufferSpace);
  addtype.fns.load_fn = GizFlock_Load;
  return &addtype;
}

void Unk_0066c270(void) {}
