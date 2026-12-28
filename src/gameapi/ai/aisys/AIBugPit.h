// gameapi/ai/aisys/AIBugPit.h: grids used by the "bug pit" AI (strings
// "BugPitSplatterGrid" / "BugPitDensityGrid" at 0x006be180). The two grid
// classes are byte-identical except for cell size (48 vs 32); almost
// certainly one template instantiated twice, written out as two classes
// until the harness can address instantiations.

#pragma once

#include "../../gameapi_types.h"

struct __declspec(align(16)) AIVec {
  float x;
  float y;
  float z;
  float w;

  AIVec();
  AIVec(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

// GLOBAL: LEGOBATMAN 0x00ad4388
extern ChainOwnerB *g_memPool;

struct AIBugPitCell48 {
  unsigned char pad[48];
};

struct AIBugPitCell32 {
  unsigned char pad[0x10];
  int cur;
  int next;
  unsigned char pad2[0x20 - 0x18];
};

struct AIBugPitGridBase {
  float originX;
  float originY;
  float originZ;
  float pad_c;
  float cellSize;
  float invCellSize;
  int cellCount;
  int width;
  int height;

  void CellOf(int index, int *ix, int *iz);
};

struct AIBugPitGrid48 : AIBugPitGridBase {
  AIBugPitCell48 *cells;
  unsigned char clamp;

  void WorldToCell(const AIVec *pos, int *ix, int *iz);
  int IndexOf(int ix, int iz);
  AIVec CellCenter(int ix, int iz);
  AIVec CellCenterOf(const AIBugPitCell48 *cell);
};

struct AIBugPitGrid32 : AIBugPitGridBase {
  AIBugPitCell32 *cells;
  unsigned char clamp;

  void WorldToCell(const AIVec *pos, int *ix, int *iz);
  int IndexOf(int ix, int iz);
  AIVec CellCenter(int ix, int iz);
  AIVec CellCenterOf(const AIBugPitCell32 *cell);
  void AdvanceCells();
};

// Owned buffer: pointer, byte size, owned flag. Two identical copies exist.
struct AIBugPitBufferA {
  void *data;
  int size;
  unsigned char owned;
  AIBugPitBufferA();
  ~AIBugPitBufferA();
  // Written as a function: written out, the store order is lost.
  void *Allocate(int bytes) {
    data = g_memPool->Alloc(
        bytes, 1, (int)SOURCE_DIR "\\gameapi\\ai\\aisys\\AIBugPit.h", 0x23);
    size = bytes;
    return data;
  }
  void Release();
};

// The Init bases give the constructors their unwind frame.
struct BugPitGrid48Init : AIBugPitGrid48 {
  BugPitGrid48Init(float cell, char clampFlag) {
    cellSize = cell;
    float inv;
    if (cell != 0.0f) {
      inv = 1.0f / cell;
    } else {
      inv = 0.0f;
    }
    invCellSize = inv;
    clamp = clampFlag;
  }
};

struct BugPitGrid48Full : BugPitGrid48Init {
  AIBugPitBufferA buf;
  BugPitGrid48Full(float cell, const AIVec *a, const AIVec *b, char clampFlag);
  ~BugPitGrid48Full();
  unsigned char pad38[0x50 - 0x38];
  static void *operator new(unsigned int size);
  static void operator delete(void *p);
};

struct BugPitGrid32Init : AIBugPitGrid32 {
  BugPitGrid32Init(float cell, char clampFlag) {
    cellSize = cell;
    float inv;
    if (cell != 0.0f) {
      inv = 1.0f / cell;
    } else {
      inv = 0.0f;
    }
    invCellSize = inv;
    clamp = clampFlag;
  }
};

struct BugPitGrid32Full : BugPitGrid32Init {
  AIBugPitBufferA buf;
  BugPitGrid32Full(float cell, const AIVec *a, const AIVec *b, char clampFlag);
  ~BugPitGrid32Full();
  unsigned char pad38[0x50 - 0x38];
  static void *operator new(unsigned int size);
  static void operator delete(void *p);
};

struct AIBugPitBufferB {
  void *data;
  int size;
  unsigned char owned;
  void Free();
  void Release();
};

// Objects holding such a buffer at +0x2c. Two identical copies exist.
struct AIBugPitOwnerA {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};

struct AIBugPitOwnerB {
  unsigned char pad[0x2c];
  void *data;
  int size;
  unsigned char owned;
  void Release();
};
