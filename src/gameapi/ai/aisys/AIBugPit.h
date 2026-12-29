// gameapi/ai/aisys/AIBugPit.h: the splines of the AI code and the grid
// templates of the bug pit. Type and function names are the Mac's, but for
// AIVec (VuVec there); which of them the original header held is not known.

#pragma once

#include "../../cslist_unk.h"
#include "../../gameapi_types.h"
#include "../../memorymanager_unk.h"
#include <string.h>

struct __declspec(align(16)) AIVec {
  float x;
  float y;
  float z;
  float w;

  AIVec() {}
  AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
  void Set(f32 ix, f32 iy, f32 iz) {
    x = ix;
    y = iy;
    z = iz;
    w = 1.0f;
  }
  AIVec &operator=(const AIVec &o) {
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
    return *this;
  }
};

// VuMtx in the Mac build.
struct AIMtx {
  AIVec x;
  AIVec y;
  AIVec z;
  AIVec pos;
};

// GLOBAL: LEGOBATMAN 0x00ad4388
extern MemoryManager *bugMemoryManager;

// Runtime form of a spline: bounds, centre, then the point, segment, normal and
// length arrays that follow it in the same block.
struct biospline_s { // size 0xa0
  AIVec min;         // 0x00
  AIVec max;         // 0x10
  AIVec centre;      // 0x20
  i32 size;          // 0x30
  i32 count;         // 0x34
  u32 loop : 1;      // 0x38
  u32 unknown_38_1 : 15;
  u32 unknown_38_16 : 16;
  char *source_name; // 0x3c
  char name[0x40];   // 0x40
  AIVec *points;     // 0x80
  AIVec *dirs;       // 0x84
  AIVec *normals;    // 0x88
  f32 *length;       // 0x8c
  f32 *length_sq;    // 0x90
  i32 flags;         // 0x94

  biospline_s &operator=(const biospline_s &o);
};

// w is copied from an unset temporary.
static inline AIVec operator*(const AIVec &a, f32 s) {
  AIVec r;
  r.x = a.x * s;
  r.y = a.y * s;
  r.z = a.z * s;
  return r;
}

// View frustum: five planes, then the near and far corner points.
struct cClipPlaneInfo {
  AIVec planes[5];
  AIVec near_pts[4];
  AIVec far_pts[4];

  cClipPlaneInfo();
  i32 ClipLine(AIVec *point, AIVec *dir, f32 *tmin, f32 *tmax);
};

// An array from the bug pit's memory.
template <class T> struct BattleAllocObj {
  BattleAllocObj() : data(NULL), owned(true) {}
  void Set(T *memory, i32 count) {
    data = memory;
    size = count * sizeof(T);
  }
  void Free() {
    bugMemoryManager->FreePool(data, size, false);
    data = NULL;
  }
  void Alloc(T *&out, i32 count) {
    i32 bytes = count * sizeof(T);
    Set((T *)bugMemoryManager->_AllocPool(
            bytes, 1, SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.h", 0x23),
        count);
    out = data;
  }
  ~BattleAllocObj() {
    if (owned) {
      Free();
    }
  }

  T *data;
  i32 size;
  bool owned;
};

// Sets t's x and z to a's, scaled by s.
#define BUG_PIT_SCALE_XZ(t, a, s)                                              \
  {                                                                            \
    f32 s_ = (s);                                                              \
    (t).x = (a).x * s_;                                                        \
    (t).z = (a).z * s_;                                                        \
  }

f32 Unk_Floorf_006a1670(f32 value);

// A grid of square cells over the x and z of a box. Off the grid, a clamped one
// answers with the nearest cell; else there is one cell more for all of that.
template <class T> struct BattleGrid { // size 0x40
  BattleGrid(f32 cell, const AIVec &lo, const AIVec &hi, bool clamped)
      : cell_size(cell), inv_cell_size(NuFdiv(1.0f, cell)), clamp(clamped) {
    AIVec t;
    BUG_PIT_SCALE_XZ(t, lo, inv_cell_size);
    f32 x = Unk_Floorf_006a1670(t.x);
    f32 z = Unk_Floorf_006a1670(t.z);
    f32 s = cell_size;
    origin.x = s * x;
    origin.z = s * z;
    origin.y = 1.0f;
    BUG_PIT_SCALE_XZ(t, hi, inv_cell_size);
    width = (i32)(t.x + 1.0f - x);
    height = (i32)(t.z + 1.0f - z);
    cell_count = height * width + (clamp == 0);
    memory.Alloc(cells, cell_count);
    memset(cells, 0, cell_count * sizeof(T));
  }

  ~BattleGrid() {}

  i32 PosToIndex(const AIVec &pos) const {
    i32 ix;
    i32 iz;
    PosToCoords(pos, ix, iz);
    return CoordsToIndex(ix, iz);
  }
  i32 PosToIndex(f32 x, f32 z) const {
    i32 ix;
    i32 iz;
    PosToCoords(x, z, ix, iz);
    return CoordsToIndex(ix, iz);
  }
  AIVec CalcCentrePos(const T *cell) const {
    i32 index = cell - cells;
    if (index >= 0 && index < cell_count) {
      i32 ix;
      i32 iz;
      IndexToCoords(index, ix, iz);
      return CoordsToPos(ix, iz);
    }
    return AIVec(0.0f, 0.0f, 0.0f, 1.0f);
  }
  void PosToCoords(const AIVec &pos, i32 &ix, i32 &iz) const {
    AIVec d;
    d.x = pos.x - origin.x;
    d.z = pos.z - origin.z;
    f32 s = inv_cell_size;
    d.x *= s;
    d.z *= s;
    ix = (i32)d.x;
    iz = (i32)d.z;
  }
  T *At(i32 index) const {
    if (index >= 0 && index < cell_count) {
      return cells + index;
    }
    return NULL;
  }
  i32 CoordsToIndex(i32 ix, i32 iz) const {
    if (clamp) {
      i32 cx;
      i32 cz;
      if (ix < 0)
        cx = 0;
      else if (ix > width - 1)
        cx = width - 1;
      else
        cx = ix;
      if (iz < 0)
        cz = 0;
      else if (iz > height - 1)
        cz = height - 1;
      else
        cz = iz;
      return width * cz + cx;
    }
    if (ix >= 0 && ix < width && iz >= 0 && iz < height)
      return width * iz + ix;
    return cell_count - 1;
  }
  void PosToCoords(f32 x, f32 z, i32 &ix, i32 &iz) const {
    ix = (i32)((x - origin.x) * inv_cell_size);
    iz = (i32)((z - origin.z) * inv_cell_size);
  }
  void IndexToCoords(i32 index, i32 &ix, i32 &iz) const {
    i32 row = index / width;
    iz = row;
    ix = index - row * width;
  }
  AIVec CoordsToPos(i32 ix, i32 iz) const {
    AIVec v;
    v.x = (f32)((ix + 0.5) * cell_size + origin.x);
    v.y = 1.0f;
    v.z = (f32)((iz + 0.5) * cell_size + origin.z);
    return v;
  }

  AIVec origin;             // 0x00
  f32 cell_size;            // 0x10
  f32 inv_cell_size;        // 0x14
  i32 cell_count;           // 0x18
  i32 width;                // 0x1c
  i32 height;               // 0x20
  T *cells;                 // 0x24
  bool clamp;               // 0x28
  BattleAllocObj<T> memory; // 0x2c
};
