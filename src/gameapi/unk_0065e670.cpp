// gameapi/unk_0065e670.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

// FUNCTION: LEGOBATMAN 0x0065e670
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065e670(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x0065e690
i32 edSpline_GetNumSplines(char *p) { return *(i32 *)(p + 0x4820); }

// FUNCTION: LEGOBATMAN 0x0065e6a0
i32 edSpline_GetSplineType(char *p, i32 i) {
  return *(i16 *)(*(char **)(p + 0x481c) + i * 24 + 0x14);
}

// FUNCTION: LEGOBATMAN 0x0065e6c0
i32 edSpline_GetSplinePtr(char *p, i32 i) {
  return *(i32 *)(*(char **)(p + 0x481c) + i * 24);
}

struct IndexEntryView {
  char *name;
  i32 *idx;
};
extern i32 g_unk00967968;
extern i32 g_unk0096796c;
static IndexEntryView *g_unk00ad1fc8;
extern i32 g_unk00ad1fcc;

// FUNCTION: LEGOBATMAN 0x0065e6e0
void edSpline_RegisterSplineTypes(IndexEntryView *entries) {
  i32 n = 0;
  g_unk00967968 = -2;
  g_unk0096796c = -1;
  g_unk00ad1fcc = 0;
  g_unk00ad1fc8 = entries;
  while (entries[n].idx != 0) {
    i32 *p = entries[n].idx;
    *p = ++n;
  }
}

struct VtxSet0065e720 {
  i16 count;
  i16 stride;
  char *name;
  char *verts;
};

struct SpecialObj0065e720 {
  VtxSet0065e720 *src;
  VtxSet0065e720 *dst;
  char special[12];
  i16 index;
  i16 pad16;
};

extern "C" int NuSpecialExistsFn(void *sp);
extern "C" void *NuSpecialGetDrawMtx(void *sp);
extern "C" void NuVecMtxTransform(void *out, void *v, void *m);

// FUNCTION: LEGOBATMAN 0x0065e720
static void edSpline_UpdateFromOffset(SpecialObj0065e720 *o) {
  if (o) {
    if (NuSpecialExistsFn(o->special)) {
      void *m = NuSpecialGetDrawMtx(o->special);
      for (int i = 0; i < o->src->count; i++) {
        NuVecMtxTransform(o->src->verts + i * 12, o->dst->verts + i * 12, m);
      }
    }
  }
}

union variptr_u;
struct nugscn_s;
struct nuhspecial_s;

struct WORLDINFO_s {
  char pad0[0x140];
  nugscn_s *scene;
  char pad144[0x481c - 0x144];
  SpecialObj0065e720 *splines;
  i32 spline_count;
};

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" i32 EdFileClose(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" f32 EdFileReadFloat(void);
extern "C" i32 EdFileReadInt(void);
extern "C" i16 EdFileReadShort(void);
extern "C" char EdFileReadChar(void);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);
int NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
extern "C" int NuSPrintf(char *buf, char *fmt, ...);
extern "C" void *memset(void *dst, int c, unsigned int n);

// GLOBAL: LEGOBATMAN 0x00967964
extern char *g_unk00967964;

// FUNCTION: LEGOBATMAN 0x0065e780
i32 LoadEditorSplines(WORLDINFO_s *world, char *path, variptr_u *buf,
                      variptr_u *buf_end) {
  world->splines = 0;
  world->spline_count = 0;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0)) {
    i32 len = NuStrLen(g_unk00967964);
    for (i32 c = 0; c < len; c++) {
      if (g_unk00967964[c] != EdFileReadChar()) {
        EdFileClose();
        return 0;
      }
    }

    i32 version = EdFileReadInt();
    i32 count = EdFileReadInt();
    EdFileReadInt();
    EdFileReadInt();
    world->splines = (SpecialObj0065e720 *)GameBufferAlloc(
        buf, buf_end, count * sizeof(SpecialObj0065e720));

    for (i32 i = 0; i < count; i++) {
      EdFileReadChar();
      i32 name_length = EdFileReadInt();
      i32 points = EdFileReadInt();

      world->splines[i].src = (VtxSet0065e720 *)GameBufferAlloc(
          buf, buf_end, sizeof(VtxSet0065e720));
      world->splines[i].src->name =
          (char *)GameBufferAlloc(buf, buf_end, name_length);
      world->splines[i].src->count = points;
      world->splines[i].src->verts =
          (char *)GameBufferAlloc(buf, buf_end, points * 12);
      world->splines[i].src->stride = 12;

      for (i32 j = 0; j < name_length; j++) {
        world->splines[i].src->name[j] = EdFileReadChar();
      }

      if (version >= 2) {
        char special_name[256] = "";
        i32 n = EdFileReadShort();
        for (i32 k = 0; k < n; k++) {
          special_name[k] = EdFileReadChar();
        }

        i32 has_offset;
        if (n != 0 && NuSpecialFind(world->scene,
                                    (nuhspecial_s *)world->splines[i].special,
                                    special_name, 0)) {
          has_offset = 1;
          world->splines[i].dst = (VtxSet0065e720 *)GameBufferAlloc(
              buf, buf_end, sizeof(VtxSet0065e720));
          world->splines[i].dst->name = (char *)GameBufferAlloc(
              buf, buf_end, NuStrLen("_offset") + name_length);
          NuSPrintf(world->splines[i].dst->name, "%s_offset",
                    world->splines[i].src->name);
          world->splines[i].dst->count = points;
          world->splines[i].dst->verts =
              (char *)GameBufferAlloc(buf, buf_end, points * 12);
          world->splines[i].dst->stride = 12;
        } else {
          has_offset = 0;
        }

        NuSpecialGetDrawMtx(world->splines[i].special);
        for (i32 p = 0; p < world->splines[i].src->count; p++) {
          nuvec_s *v = has_offset
                           ? &((nuvec_s *)world->splines[i].dst->verts)[p]
                           : &((nuvec_s *)world->splines[i].src->verts)[p];
          v->x = EdFileReadFloat();
          v->y = EdFileReadFloat();
          v->z = EdFileReadFloat();
        }
        if (has_offset) {
          edSpline_UpdateFromOffset(&world->splines[i]);
        }
      } else {
        for (i32 p = 0; p < world->splines[i].src->count; p++) {
          ((nuvec_s *)world->splines[i].src->verts)[p].x = EdFileReadFloat();
          ((nuvec_s *)world->splines[i].src->verts)[p].y = EdFileReadFloat();
          ((nuvec_s *)world->splines[i].src->verts)[p].z = EdFileReadFloat();
        }
      }

      if (version >= 3) {
        char type_length = EdFileReadChar();
        char type_name[128];
        memset(type_name, 0, sizeof(type_name));
        world->splines[i].index = 0;
        if (type_length > 0) {
          EdFileRead(type_name, type_length);
          for (i32 t = 0; g_unk00ad1fc8[t].name; t++) {
            if (NuStrICmp(g_unk00ad1fc8[t].name, type_name) == 0) {
              world->splines[i].index = *(i16 *)g_unk00ad1fc8[t].idx;
              break;
            }
          }
        }
      } else {
        world->splines[i].index = 0;
      }

      world->spline_count++;
    }

    EdFileClose();
    return count;
  }
  world->splines = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065ec50
i32 edSpline_SplineFindType(WORLDINFO_s *world, i32 type, VtxSet0065e720 **out,
                            i32 max) {
  i32 count = 0;
  if (world->splines != 0) {
    for (i32 i = 0; i < world->spline_count; i++) {
      if (world->splines[i].index == type) {
        out[count++] = world->splines[i].src;
        if (max == count) {
          break;
        }
      }
    }
  }
  return count;
}

extern "C" void *NuSpecialGetInstAnim(void *sp);

extern "C" void *NuSplineFind(void *scene, char *name);

struct Unk0065ecb0Item {
  char pad0[4];
  char *name;
};

struct Unk0065ecb0Slot {
  Unk0065ecb0Item *item;
  char pad4[0x14];
};

struct Unk0065ecb0Owner {
  char pad0[0x140];
  void *scene;
  char pad144[0x4818 - 0x144 + 4];
  Unk0065ecb0Slot *slots;
  i32 slot_count;
};

// FUNCTION: LEGOBATMAN 0x0065ecb0
void *edSpline_SplineFind(Unk0065ecb0Owner *owner, char *name) {
  void *scene = owner->scene;
  i32 i;
  if (owner->slots != 0) {
    for (i = 0; i < owner->slot_count; i++) {
      if (NuStrICmp(owner->slots[i].item->name, name) == 0) {
        return owner->slots[i].item;
      }
    }
  }
  if (scene != 0) {
    return NuSplineFind(scene, name);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065ed40
void FUN_0065ed40(char *obj) {
  char *e = *(char **)(obj + 0x481c);
  if (e != 0) {
    for (int i = 0; i < *(int *)(obj + 0x4820); i++) {
      if (NuSpecialExistsFn(e + 8)) {
        char *anim = (char *)NuSpecialGetInstAnim(e + 8);
        if ((*(u8 *)(e + 0x16) & 1) ||
            (anim != 0 && (*(u8 *)(anim + 0x50) & 1))) {
          edSpline_UpdateFromOffset((SpecialObj0065e720 *)e);
        }
      }
      e += 0x18;
    }
  }
}

struct nugscn_s {
  char pad0[0x30];
  i32 spline_count;
  VtxSet0065e720 *splines;
};

// Stand-in for 0x0065e660 (lives in unk_0065d8a0.cpp): an empty callee that
// gives FUN_0065edb0 its register use.
static void Unk_0065e660(...) {}

// FUNCTION: LEGOBATMAN 0x0065edb0
void FUN_0065edb0(WORLDINFO_s *world) {
  nugscn_s *scene = world->scene;
  if (world->splines != 0) {
    for (i32 i = 0; i < world->spline_count; i++) {
      Unk_0065e660(i, world->splines[i].src->name);
    }
  }
  if (scene != 0) {
    VtxSet0065e720 *spline = scene->splines;
    for (i32 i = 0; i < scene->spline_count; i++, spline++) {
      Unk_0065e660(i, spline->name);
    }
  }
}

int NuStrNICmp(const char *a, const char *b, int n);

// FUNCTION: LEGOBATMAN 0x0065ee20
i32 FUN_0065ee20(WORLDINFO_s *world, char *prefix, VtxSet0065e720 **out,
                 i32 max) {
  nugscn_s *scene = world->scene;
  i32 count = 0;
  i32 i;
  VtxSet0065e720 *spline;
  if (max <= 0) {
    return 0;
  }
  if (world->splines != 0) {
    for (i = 0; i < world->spline_count; i++) {
      spline = world->splines[i].src;
      if (NuStrNICmp(prefix, spline->name, -1) == 0) {
        out[count++] = spline;
        if (count >= max) {
          return count;
        }
      }
    }
  }
  if (scene != 0) {
    spline = scene->splines;
    for (i = 0; i < scene->spline_count; i++, spline++) {
      if (NuStrNICmp(prefix, spline->name, -1) == 0) {
        out[count++] = spline;
        if (count >= max) {
          return count;
        }
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x0065ef00
i32 FUN_0065ef00(WORLDINFO_s *world, char *substring, VtxSet0065e720 **out,
                 i32 max) {
  nugscn_s *scene = world->scene;
  i32 count = 0;
  i32 i;
  VtxSet0065e720 *spline;
  if (max <= 0) {
    return 0;
  }
  if (world->splines != 0) {
    for (i = 0; i < world->spline_count; i++) {
      spline = world->splines[i].src;
      if (NuStrIStr(spline->name, substring) != 0) {
        out[count++] = spline;
        if (count >= max) {
          return count;
        }
      }
    }
  }
  if (scene != 0) {
    spline = scene->splines;
    for (i = 0; i < scene->spline_count; i++, spline++) {
      if (NuStrIStr(spline->name, substring) != 0) {
        out[count++] = spline;
        if (count >= max) {
          return count;
        }
      }
    }
  }
  return count;
}

struct Unk65efe0Vtx {
  u32 x, y, z;
  u32 pad0c[3];
  u32 color;
  u32 pad1c[2];
};
struct Unk65efe0Entry {
  short count;
  short off;
  i32 pad4;
  char *data;
};
struct Unk65efe0Obj {
  char pad0[0x30];
  i32 count;
  Unk65efe0Entry *entries;
};
extern i32 g_unk00ad1fe4;
extern "C" i32 NuRndrLine3d(Unk65efe0Vtx *vertices, void *material,
                            void *matrix);

// FUNCTION: LEGOBATMAN 0x0065efe0
void FUN_0065efe0(Unk65efe0Obj *obj) {
  Unk65efe0Vtx v[2];
  if (obj != 0) {
    i32 n = obj->count;
    g_unk00ad1fe4--;
    if (n != 0) {
      do {
        n--;
        Unk65efe0Entry *e = &obj->entries[n];
        char *p = e->data;
        v[0].x = ((u32 *)p)[0];
        v[0].y = ((u32 *)p)[1];
        v[0].z = ((u32 *)p)[2];
        v[0].color = 0xffff0000;
        for (i32 i = 1; i < e->count; i++) {
          p += e->off;
          v[1].x = ((u32 *)p)[0];
          v[1].y = ((u32 *)p)[1];
          v[1].z = ((u32 *)p)[2];
          v[1].color = 0xffffffff;
          NuRndrLine3d(v, 0, 0);
          v[0] = v[1];
        }
      } while (n != 0);
    }
  }
}

extern i32 g_unk00ad1fe8;
extern i32 g_unk009cac60;

struct Unk65f0d0Hdr {
  short count;
  short off;
  i32 pad4;
  char *data;
};

struct Unk65f0d0Elem {
  Unk65f0d0Hdr *hdr;
  u8 pad4[0x14];
};

// FUNCTION: LEGOBATMAN 0x0065f0d0
void FUN_0065f0d0(char *obj) {
  Unk65efe0Vtx v[2];
  g_unk00ad1fe8--;
  char *base = *(char **)(obj + 0x140);
  if (*(char **)(obj + 0x481c) != 0) {
    for (i32 j = 0; j < *(i32 *)(obj + 0x4820); j++) {
      Unk65f0d0Hdr *h = (*(Unk65f0d0Elem **)(obj + 0x481c))[j].hdr;
      char *p = h->data;
      v[0].x = ((u32 *)p)[0];
      v[0].y = ((u32 *)p)[1];
      v[0].z = ((u32 *)p)[2];
      v[0].color = 0xffff0000;
      for (i32 i = 1; i < h->count; i++) {
        p += h->off;
        v[1].x = ((u32 *)p)[0];
        v[1].y = ((u32 *)p)[1];
        v[1].z = ((u32 *)p)[2];
        v[1].color = 0xffffffff;
        NuRndrLine3d(v, 0, 0);
        v[0] = v[1];
      }
    }
  }
  if (g_unk009cac60 != 0) {
    FUN_0065efe0((Unk65efe0Obj *)base);
    Unk65efe0Obj *o = *(Unk65efe0Obj **)(obj + 0x144);
    if (o != 0)
      FUN_0065efe0(o);
  }
}

struct nuvec_s;
extern "C++" f32 NuVecDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C++" f32 NuVecDistSqr(nuvec_s *a, nuvec_s *b, nuvec_s *d);
f32 NuLineSegToPointDistSqrEx(nuvec_s *start, nuvec_s *end, nuvec_s *point,
                              nuvec_s *closest);

struct Unk65f200V {
  f32 x, y, z;
};

// FUNCTION: LEGOBATMAN 0x0065f200
// Nearest point on a polyline path: returns the squared distance, writes the
// closest point, the two bracketing node indices and the path fractions.
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB,
                 f32 *frac, f32 *frac2, f32 *total) {
  short *path = (short *)surf;
  if (path == 0)
    return 1000000000.0f;
  Unk65f200V closest;
  Unk65f200V prev, cur, c;
  Unk65f200V segA0, segA1;
  f32 bestSeg;
  f32 bestAcc;
  i32 index = -1;
  closest.z = closest.y = closest.x = 1000000000.0f;
  char *data = *(char **)(path + 4);
  prev = *(Unk65f200V *)data;
  f32 seg = 0.0f;
  f32 acc = 0.0f;
  f32 best = 1000000000.0f;
  i32 i = 1;
  if (1 < *path) {
    do {
      data += path[1];
      cur = *(Unk65f200V *)data;
      f32 d = NuLineSegToPointDistSqrEx((nuvec_s *)&prev, (nuvec_s *)&cur, pos,
                                        (nuvec_s *)&c);
      if (frac2 != 0 || frac != 0 || total != 0) {
        seg = NuVecDist((nuvec_s *)&prev, (nuvec_s *)&cur, 0);
      }
      if (d < best) {
        best = d;
        closest = c;
        bestSeg = seg;
        bestAcc = acc;
        index = i - 1;
        segA0 = prev;
        segA1 = cur;
      }
      acc += seg;
      prev = cur;
      i++;
    } while (i < *path);
  }
  if (out != 0) {
    *(Unk65f200V *)out = closest;
  }
  if (total != 0) {
    *total = acc;
  }
  if (index != -1) {
    if (NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA0, 0) <
        NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA1, 0)) {
      if (outA != 0) {
        *outA = index;
      }
      if (outB != 0) {
        *outB = index + 1;
      }
      if (frac2 != 0 || frac != 0) {
        f32 d = NuVecDist((nuvec_s *)&segA0, (nuvec_s *)&closest, 0);
        if (frac != 0) {
          *frac = d / bestSeg;
        }
        if (frac2 != 0) {
          *frac2 = (d + bestAcc) / acc;
        }
      }
    } else {
      if (outA != 0) {
        *outA = index + 1;
      }
      if (outB != 0) {
        *outB = index;
      }
      if (frac2 != 0 || frac != 0) {
        f32 d = bestSeg - NuVecDist((nuvec_s *)&segA1, (nuvec_s *)&closest, 0);
        if (frac != 0) {
          *frac = d / bestSeg;
        }
        if (frac2 != 0) {
          *frac2 = (d + bestAcc) / acc;
        }
      }
    }
  }
  return best;
}

struct Unk65f4b0Path {
  i16 count;
  i16 stride;
  i32 pad4;
  char *data;
};

// Nearest point of one polyline to pos; returns the squared distance.
static __forceinline f32 Unk65f4b0_ScanPath(Unk65f4b0Path *path, nuvec_s *pos,
                                            Unk65f200V *bestPt) {
  f32 best = 1000000000.0f;
  Unk65f200V prev, cur, c, a, b;
  i32 index = -1;
  i32 i = 1;
  char *data = path->data;
  bestPt->x = bestPt->y = bestPt->z = 1000000000.0f;
  prev = *(Unk65f200V *)data;
  if (1 < path->count) {
    do {
      data += path->stride;
      cur = *(Unk65f200V *)data;
      f32 d = NuLineSegToPointDistSqrEx((nuvec_s *)&prev, (nuvec_s *)&cur, pos,
                                        (nuvec_s *)&c);
      if (best > d) {
        best = d;
        *bestPt = c;
        index = i - 1;
        a = prev;
        b = cur;
      }
      prev = cur;
      i++;
    } while (i < path->count);
  }
  if (index != -1) {
    NuVecDistSqr((nuvec_s *)bestPt, (nuvec_s *)&a, 0);
    NuVecDistSqr((nuvec_s *)bestPt, (nuvec_s *)&b, 0);
  }
  return best;
}

// GLOBAL: LEGOBATMAN 0x00967968
// GLOBAL: LEGOBATMAN 0x0096796c
// GLOBAL: LEGOBATMAN 0x00ad1fcc
// STUB: LEGOBATMAN 0x0065f4b0
// Nearest point over every path of an object: the object's own table
// (ctx+0x481c, 0x18-byte entries, id at +0x14) and the extra 12-byte path
// list at pos-object+0x34. Returns the winning path, writes distance, point
// and the table entry (NULL for the extra list).
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, f32 *outPt, i32 mode,
                   void **outEntry) {
  char *obj = *(char **)(ctx + 0x140);
  Unk65f4b0Path *winner = 0;
  char *winnerEntry = 0;
  Unk65f200V winnerPt;
  f32 bestDist;
  if (obj == 0 || pos == 0 || mode == g_unk0096796c) {
    return 0;
  }
  bestDist = 1000000000.0f;
  i32 n = *(i32 *)(obj + 0x30);
  if (*(char **)(ctx + 0x481c) != 0 && *(i32 *)(ctx + 0x4820) > 0) {
    i32 k;
    char *entry = 0;
    for (k = 0; k < *(i32 *)(ctx + 0x4820); k++) {
      if (mode == g_unk00967968 ||
          mode == *(i16 *)(*(char **)(ctx + 0x481c) + (i32)entry + 0x14)) {
        Unk65f4b0Path *path =
            *(Unk65f4b0Path **)(*(char **)(ctx + 0x481c) + (i32)entry);
        f32 d = 1000000000.0f;
        Unk65f200V pt;
        if (path != 0) {
          d = Unk65f4b0_ScanPath(path, pos, &pt);
        }
        if (bestDist > d) {
          bestDist = d;
          winnerEntry = *(char **)(ctx + 0x481c) + (i32)entry;
          winner = path;
          winnerPt = pt;
        }
      }
      entry += 0x18;
    }
  }
  if ((mode == g_unk00967968 || mode == g_unk00ad1fcc) && n != 0) {
    do {
      Unk65f4b0Path *path =
          (Unk65f4b0Path *)(*(char **)(obj + 0x34) + (n - 1) * 12);
      Unk65f200V pt;
      f32 d = Unk65f4b0_ScanPath(path, pos, &pt);
      n--;
      if (bestDist > d) {
        bestDist = d;
        winnerEntry = 0;
        winner = path;
        winnerPt = pt;
      }
    } while (n != 0);
  }
  if (outEntry != 0) {
    *(void **)outEntry = winnerEntry;
  }
  if (winner != 0) {
    if (outDist != 0) {
      *outDist = bestDist;
    }
    if (outPt != 0) {
      *(Unk65f200V *)outPt = winnerPt;
    }
    return winner;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0065f9c0
void Unk_0065f9c0(void) {}
