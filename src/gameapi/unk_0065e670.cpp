// gameapi/unk_0065e670.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nu3d/nugscn_unk.h"
#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "emptystring_unk.h"

struct IndexEntryView {
  char *name;
  i32 *idx;
};

char *g_unk00967964 = "EDSPLINE v. ";
i32 g_unk00967968 = -2;
i32 g_unk0096796c = -1;
static IndexEntryView *g_unk00ad1fc8 = 0;
i32 g_unk00ad1fcc = 0;
i32 dat_00ad1fd0 = g_unk0096796c;
i32 g_unk00ad1fd4 = g_unk0096796c;
// Spline type ids, unset until edSpline_RegisterSplineTypes runs.
i32 g_unk00ad1fd8 = g_unk0096796c;
i32 g_unk00ad1fdc = g_unk0096796c;
i32 g_unk00ad1fe0 = g_unk0096796c;
i32 g_unk00ad1fe4 = 0;
i32 g_unk00ad1fe8 = 0;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;
i32 edSpline_GetNumSplines(WORLDINFO_s *p_) {
  WORLDINFO_s *p = p_;
  return p->spline_count;
}

i32 edSpline_GetSplineType(WORLDINFO_s *p_, i32 i) {
  char *p = (char *)p_;
  return *(i16 *)(*(char **)(p + 0x481c) + i * 24 + 0x14);
}

struct WORLDINFO_s;
i32 edSpline_GetSplinePtr(WORLDINFO_s *p_, i32 i) {
  char *p = (char *)p_;
  return *(i32 *)(*(char **)(p + 0x481c) + i * 24);
}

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

struct SpecialObj0065e720 {
  nugspline_s *src;
  nugspline_s *dst;
  char special[12];
  i16 index;
  i16 pad16;
};

int NuSpecialExistsFn(struct nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(struct nuhspecial_s *sp);

static void edSpline_UpdateFromOffset(SpecialObj0065e720 *o) {
  if (o) {
    if (NuSpecialExistsFn((struct nuhspecial_s *)o->special)) {
      numtx_s *m = NuSpecialGetDrawMtx((struct nuhspecial_s *)o->special);
      for (int i = 0; i < o->src->length; i++) {
        NuVecMtxTransform(&o->src->pts[i], &o->dst->pts[i], m);
      }
    }
  }
}

union variptr_u;
struct nugscn_s;
struct nuhspecial_s;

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
extern "C" void *memset(void *dst, int c, unsigned int n);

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

      world->splines[i].src =
          (nugspline_s *)GameBufferAlloc(buf, buf_end, sizeof(nugspline_s));
      world->splines[i].src->name =
          (char *)GameBufferAlloc(buf, buf_end, name_length);
      world->splines[i].src->length = points;
      world->splines[i].src->pts =
          (nuvec_s *)GameBufferAlloc(buf, buf_end, points * 12);
      world->splines[i].src->pt_size = 12;

      for (i32 j = 0; j < name_length; j++) {
        world->splines[i].src->name[j] = EdFileReadChar();
      }

      if (version >= 2) {
        char special_name[256] = {0};
        i32 n = EdFileReadShort();
        for (i32 k = 0; k < n; k++) {
          special_name[k] = EdFileReadChar();
        }

        i32 has_offset;
        if (n != 0 && NuSpecialFind(world->current_gscn,
                                    (nuhspecial_s *)world->splines[i].special,
                                    special_name, 0)) {
          has_offset = 1;
          world->splines[i].dst =
              (nugspline_s *)GameBufferAlloc(buf, buf_end, sizeof(nugspline_s));
          world->splines[i].dst->name = (char *)GameBufferAlloc(
              buf, buf_end, NuStrLen("_offset") + name_length);
          NuSPrintf(world->splines[i].dst->name, "%s_offset",
                    world->splines[i].src->name);
          world->splines[i].dst->length = points;
          world->splines[i].dst->pts =
              (nuvec_s *)GameBufferAlloc(buf, buf_end, points * 12);
          world->splines[i].dst->pt_size = 12;
        } else {
          has_offset = 0;
        }

        NuSpecialGetDrawMtx((nuhspecial_s *)world->splines[i].special);
        for (i32 p = 0; p < world->splines[i].src->length; p++) {
          nuvec_s *v = has_offset ? &world->splines[i].dst->pts[p]
                                  : &world->splines[i].src->pts[p];
          v->x = EdFileReadFloat();
          v->y = EdFileReadFloat();
          v->z = EdFileReadFloat();
        }
        if (has_offset) {
          edSpline_UpdateFromOffset(&world->splines[i]);
        }
      } else {
        for (i32 p = 0; p < world->splines[i].src->length; p++) {
          world->splines[i].src->pts[p].x = EdFileReadFloat();
          world->splines[i].src->pts[p].y = EdFileReadFloat();
          world->splines[i].src->pts[p].z = EdFileReadFloat();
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

i32 edSpline_SplineFindType(WORLDINFO_s *world, i32 type, nugspline_s **out,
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

struct nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);

struct nugspline_s *NuSplineFind(nugscn_s *scene, char *name);

struct Unk0065ecb0Item {
  char pad0[4];
  char *name;
};

void *edSpline_SplineFind(WORLDINFO_s *owner_, char *name) {
  WORLDINFO_s *owner = owner_;
  nugscn_s *scene = owner->current_gscn;
  i32 i;
  if (owner->splines != 0) {
    for (i = 0; i < owner->spline_count; i++) {
      if (NuStrICmp(owner->splines[i].src->name, name) == 0) {
        return (Unk0065ecb0Item *)owner->splines[i].src;
      }
    }
  }
  if (scene != 0) {
    return (void *)NuSplineFind(scene, name);
  }
  return 0;
}

void FUN_0065ed40(WORLDINFO_s *obj) {
  char *e = (char *)obj->splines;
  if (e != 0) {
    for (int i = 0; i < obj->spline_count; i++) {
      if (NuSpecialExistsFn((nuhspecial_s *)(e + 8))) {
        nuinstanim_s *anim = NuSpecialGetInstAnim((nuhspecial_s *)(e + 8));
        if ((*(u8 *)(e + 0x16) & 1) || (anim != 0 && (anim->flags50 & 1))) {
          edSpline_UpdateFromOffset((SpecialObj0065e720 *)e);
        }
      }
      e += 0x18;
    }
  }
}

// Stand-in for 0x0065e660 (lives in unk_0065d8a0.cpp): an empty callee that
// gives FUN_0065edb0 its register use.
static void Unk_0065e660(...) {}

void FUN_0065edb0(WORLDINFO_s *world) {
  nugscn_s *scene = world->current_gscn;
  if (world->splines != 0) {
    for (i32 i = 0; i < world->spline_count; i++) {
      Unk_0065e660(i, world->splines[i].src->name);
    }
  }
  if (scene != 0) {
    nugspline_s *spline = scene->splines;
    for (i32 i = 0; i < scene->spline_count; i++, spline++) {
      Unk_0065e660(i, spline->name);
    }
  }
}

int NuStrNICmp(const char *a, const char *b, int n);

i32 FUN_0065ee20(WORLDINFO_s *world, char *prefix, nugspline_s **out, i32 max) {
  nugscn_s *scene = world->current_gscn;
  i32 count = 0;
  i32 i;
  nugspline_s *spline;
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

i32 FUN_0065ef00(WORLDINFO_s *world, char *substring, nugspline_s **out,
                 i32 max) {
  nugscn_s *scene = world->current_gscn;
  i32 count = 0;
  i32 i;
  nugspline_s *spline;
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
i32 NuRndrLine3d(struct RndrVtx3d_s *vertices, void *material, void *matrix);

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
        v->x = ((u32 *)p)[0];
        v->y = ((u32 *)p)[1];
        v->z = ((u32 *)p)[2];
        v->color = 0xffff0000;
        for (i32 i = 1; i < e->count; i++) {
          p += e->off;
          v[1].x = ((u32 *)p)[0];
          v[1].y = ((u32 *)p)[1];
          v[1].z = ((u32 *)p)[2];
          v[1].color = 0xffffffff;
          NuRndrLine3d((struct RndrVtx3d_s *)v, 0, 0);
          v[0] = v[1];
        }
      } while (n != 0);
    }
  }
}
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

void FUN_0065f0d0(char *obj) {
  Unk65efe0Vtx v[2];
  g_unk00ad1fe8--;
  char *base = *(char **)(obj + 0x140);
  if (*(char **)(obj + 0x481c) != 0) {
    for (i32 j = 0; j < *(i32 *)(obj + 0x4820); j++) {
      Unk65f0d0Hdr *h = (*(Unk65f0d0Elem **)(obj + 0x481c))[j].hdr;
      char *p = h->data;
      v->x = ((u32 *)p)[0];
      v->y = ((u32 *)p)[1];
      v->z = ((u32 *)p)[2];
      v->color = 0xffff0000;
      for (i32 i = 1; i < h->count; i++) {
        p += h->off;
        v[1].x = ((u32 *)p)[0];
        v[1].y = ((u32 *)p)[1];
        v[1].z = ((u32 *)p)[2];
        v[1].color = 0xffffffff;
        NuRndrLine3d((struct RndrVtx3d_s *)v, 0, 0);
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

// Nearest point on a polyline path: returns the squared distance, writes the
// closest point, the two bracketing node indices and the path fractions.
__forceinline f32 FUN_0065f200(nugspline_s *surf, nuvec_s *pos, nuvec_s *out,
                               i32 *outA, i32 *outB, f32 *frac, f32 *frac2,
                               f32 *total) {
  nugspline_s *path = surf;
  if (path == 0)
    return 1000000000.0f;
  nuvec_s closest;
  nuvec_s prev, cur, c;
  nuvec_s segA0, segA1;
  f32 bestSeg;
  f32 bestAcc;
  i32 index = -1;
  closest.z = closest.y = closest.x = 1000000000.0f;
  char *data = (char *)path->pts;
  prev = *(nuvec_s *)data;
  f32 seg = 0.0f;
  f32 acc = 0.0f;
  f32 best = 1000000000.0f;
  i32 i = 1;
  if (1 < path->length) {
    do {
      data += path->pt_size;
      cur = *(nuvec_s *)data;
      f32 d = NuLineSegToPointDistSqrEx(&prev, &cur, pos, &c);
      if (frac2 != 0 || frac != 0 || total != 0) {
        seg = NuVecDist(&prev, &cur, 0);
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
    } while (i < path->length);
  }
  if (out != 0) {
    (*out) = closest;
  }
  if (total != 0) {
    *total = acc;
  }
  if (index != -1) {
    if (NuVecDistSqr(&closest, &segA0, 0) < NuVecDistSqr(&closest, &segA1, 0)) {
      if (outA != 0) {
        *outA = index;
      }
      if (outB != 0) {
        *outB = index + 1;
      }
      if (frac2 != 0 || frac != 0) {
        f32 d = NuVecDist(&segA0, &closest, 0);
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
        f32 d = bestSeg - NuVecDist(&segA1, &closest, 0);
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

// Nearest point over every path of an object: the object's own table
// (ctx+0x481c, 0x18-byte entries, id at +0x14) and the extra 12-byte path
// list at pos-object+0x34. Returns the winning path, writes distance, point
// and the table entry (NULL for the extra list).
void *FUN_0065f4b0(WORLDINFO_s *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry) {
  nugscn_s *obj = ctx->current_gscn;
  nugspline_s *winner = 0;
  SpecialObj0065e720 *winnerEntry = 0;
  nuvec_s winnerPt;
  nuvec_s pt;
  f32 d;
  if (obj == 0 || pos == 0 || mode == g_unk0096796c) {
    return 0;
  }
  f32 bestDist = 1000000000.0f;
  i32 n = obj->spline_count;
  if (ctx->splines != 0) {
    for (i32 k = 0; k < ctx->spline_count; k++) {
      if (mode == g_unk00967968 || mode == ctx->splines[k].index) {
        nugspline_s *path = ctx->splines[k].src;
        d = FUN_0065f200(path, pos, &pt, 0, 0, 0, 0, 0);
        if (d < bestDist) {
          bestDist = d;
          winnerPt = pt;
          winner = path;
          winnerEntry = &ctx->splines[k];
        }
      }
    }
  }
  if (mode == g_unk00967968 || mode == g_unk00ad1fcc) {
    while (n != 0) {
      n--;
      nugspline_s *path = &obj->splines[n];
      d = FUN_0065f200(path, pos, &pt, 0, 0, 0, 0, 0);
      if (d < bestDist) {
        bestDist = d;
        winnerPt = pt;
        winner = path;
        winnerEntry = 0;
      }
    }
  }
  if (outEntry != 0) {
    *(void **)outEntry = (char *)winnerEntry;
  }
  if (winner != 0) {
    if (outDist != 0) {
      *outDist = bestDist;
    }
    if (outPt != 0) {
      (*outPt) = winnerPt;
    }
    return (void *)winner;
  }
  return 0;
}

void Unk_0065f9c0(void) {}
