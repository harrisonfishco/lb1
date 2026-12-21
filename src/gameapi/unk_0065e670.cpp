// gameapi/unk_0065e670.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"

// FUNCTION: LEGOBATMAN 0x0065e670
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0065e670(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x0065e690
i32 FUN_0065e690(char *p) { return *(i32 *)(p + 0x4820); }

// FUNCTION: LEGOBATMAN 0x0065e6a0
i32 FUN_0065e6a0(char *p, i32 i) {
  return *(i16 *)(*(char **)(p + 0x481c) + i * 24 + 0x14);
}

// FUNCTION: LEGOBATMAN 0x0065e6c0
i32 FUN_0065e6c0(char *p, i32 i) {
  return *(i32 *)(*(char **)(p + 0x481c) + i * 24);
}

struct IndexEntryView {
  i32 pad0;
  i32 *idx;
};
extern i32 g_unk00967968;
extern i32 g_unk0096796c;
extern IndexEntryView *g_unk00ad1fc8;
extern i32 g_unk00ad1fcc;

// STUB: LEGOBATMAN 0x0065e6e0
void IndexEntriesInit(IndexEntryView *entries) {
  i32 n = 0;
  g_unk00967968 = -2;
  g_unk0096796c = -1;
  g_unk00ad1fcc = 0;
  i32 *p = entries[0].idx;
  g_unk00ad1fc8 = entries;
  if (p != 0) {
    do {
      n++;
      *p = n;
      p = entries[n].idx;
    } while (p != 0);
  }
}

struct VtxSet0065e720 {
  i16 count;
  char pad0[6];
  char *verts;
};

struct SpecialObj0065e720 {
  VtxSet0065e720 *src;
  VtxSet0065e720 *dst;
  char special[12];
};

extern "C" int NuSpecialExistsFn(void *sp);
extern "C" void *NuSpecialGetDrawMtx(void *sp);
extern "C" void NuVecMtxTransform(void *out, void *v, void *m);

// FUNCTION: LEGOBATMAN 0x0065e720
static void SpecialTransformVerts_0065e720(SpecialObj0065e720 *o) {
  if (o) {
    if (NuSpecialExistsFn(o->special)) {
      void *m = NuSpecialGetDrawMtx(o->special);
      for (int i = 0; i < o->src->count; i++) {
        NuVecMtxTransform(o->src->verts + i * 12, o->dst->verts + i * 12, m);
      }
    }
  }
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
void *FUN_0065ecb0(Unk0065ecb0Owner *owner, char *name) {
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
          SpecialTransformVerts_0065e720((SpecialObj0065e720 *)e);
        }
      }
      e += 0x18;
    }
  }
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

// STUB: LEGOBATMAN 0x0065efe0
void FUN_0065efe0(Unk65efe0Obj *obj) {
  Unk65efe0Vtx v[2];
  if (obj != 0) {
    i32 n = obj->count;
    g_unk00ad1fe4--;
    if (n != 0) {
      do {
        Unk65efe0Entry *e = &obj->entries[n - 1];
        char *p = e->data;
        v[0].x = ((u32 *)p)[0];
        v[0].y = ((u32 *)p)[1];
        v[0].z = ((u32 *)p)[2];
        n--;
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

// STUB: LEGOBATMAN 0x0065f0d0
void FUN_0065f0d0(char *obj) {
  Unk65efe0Vtx v[2];
  g_unk00ad1fe8--;
  char *base = *(char **)(obj + 0x140);
  if (*(char **)(obj + 0x481c) != 0) {
    for (i32 j = 0; j < *(i32 *)(obj + 0x4820); j++) {
      Unk65f0d0Hdr *h = *(Unk65f0d0Hdr **)(base + *(i32 *)(obj + 0x481c));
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
      base += 0x18;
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
// GLOBAL: LEGOBATMAN 0x00851344
extern const f32 g_unk00851344;

struct Unk65f200V {
  f32 x, y, z;
};

// STUB: LEGOBATMAN 0x0065f200
// Nearest point on a polyline path: returns the squared distance, writes the
// closest point, the two bracketing node indices and the path fractions.
f32 FUN_0065f200(void *surf, nuvec_s *pos, nuvec_s *out, i32 *outA, i32 *outB,
                 f32 *frac, f32 *frac2, f32 *total) {
  short *path = (short *)surf;
  f32 best = g_unk00851344;
  if (path != 0) {
    Unk65f200V closest;
    Unk65f200V prev, cur, c;
    Unk65f200V segA0, segA1, segB0, segB1;
    f32 seg = 0.0f;
    f32 bestSeg;
    f32 bestAcc;
    f32 acc = 0.0f;
    i32 i = 1;
    i32 index = -1;
    char *data = *(char **)(path + 4);
    closest.x = closest.y = closest.z = g_unk00851344;
    prev = *(Unk65f200V *)data;
    if (1 < *path) {
      do {
        data += path[1];
        cur = *(Unk65f200V *)data;
        f32 d = NuLineSegToPointDistSqrEx((nuvec_s *)&prev, (nuvec_s *)&cur,
                                          pos, (nuvec_s *)&c);
        if (frac2 != 0 || frac != 0 || total != 0) {
          seg = NuVecDist((nuvec_s *)&prev, (nuvec_s *)&cur, 0);
        }
        if (d < best) {
          closest = c;
          bestSeg = seg;
          bestAcc = acc;
          index = i - 1;
          segA0 = prev;
          segA1 = cur;
          best = d;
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
      f32 d;
      f32 d0 = NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA0, 0);
      f32 d1 = NuVecDistSqr((nuvec_s *)&closest, (nuvec_s *)&segA1, 0);
      if (d1 <= d0) {
        if (outA != 0) {
          *outA = index + 1;
        }
        if (outB != 0) {
          *outB = index;
        }
        if (frac2 == 0 && frac == 0) {
          return best;
        }
        d = bestSeg - NuVecDist((nuvec_s *)&segA1, (nuvec_s *)&closest, 0);
      } else {
        if (outA != 0) {
          *outA = index;
        }
        if (outB != 0) {
          *outB = index + 1;
        }
        if (frac2 == 0 && frac == 0) {
          return best;
        }
        d = NuVecDist((nuvec_s *)&segA0, (nuvec_s *)&closest, 0);
      }
      if (frac != 0) {
        *frac = d / bestSeg;
      }
      if (frac2 != 0) {
        *frac2 = (d + bestAcc) / acc;
        return best;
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
  f32 best = g_unk00851344;
  Unk65f200V prev, cur, c, a, b;
  i32 index = -1;
  i32 i = 1;
  char *data = path->data;
  bestPt->x = bestPt->y = bestPt->z = g_unk00851344;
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
  bestDist = g_unk00851344;
  i32 n = *(i32 *)(obj + 0x30);
  if (*(char **)(ctx + 0x481c) != 0 && *(i32 *)(ctx + 0x4820) > 0) {
    i32 k;
    char *entry = 0;
    for (k = 0; k < *(i32 *)(ctx + 0x4820); k++) {
      if (mode == g_unk00967968 ||
          mode == *(i16 *)(*(char **)(ctx + 0x481c) + (i32)entry + 0x14)) {
        Unk65f4b0Path *path =
            *(Unk65f4b0Path **)(*(char **)(ctx + 0x481c) + (i32)entry);
        f32 d = g_unk00851344;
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
