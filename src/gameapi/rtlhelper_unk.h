// gameapi: the editor's object interfaces for real-time lights and fogs (RTTI
// .?AVRTLHelper@@, vtable 0x8680cc, and .?AVFogHelper@@, vtable 0x86814c).
// Both work on the light sets RTLHelper owns, one per LED file.

#pragma once

#include "edtools/edclass_unk.h"
#include <string.h>

struct RTL_SET;

struct RTLHelper : EdClassInterface { // size 0x8c
  RTLHelper();
  virtual ~RTLHelper() {}
  virtual void ClearScene();
  virtual i32 GetObjectCount();
  virtual void *GetNextObject(void *current);
  virtual void *CreateObject(void *data, i32 index, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void v15();
  virtual void ClearLevel(i32 level);
  virtual void Unk58(i32 a, i32 b);
  virtual void GeneratePoints(i32 a, i32 b);
  virtual void v24();
  virtual void v25();

  char *Get(i32 i);
  void Free(i32 i);
  RTL_SET *GetIndexedSet(u32 index);

  i32 unk_08;         // 0x08
  char *tables[0x20]; // 0x0c
};

struct FogHelper : EdClassInterface { // size 0x8
  FogHelper();
  virtual ~FogHelper() {}
  virtual void ClearScene();
  virtual i32 GetObjectCount();
  virtual void *GetNextObject(void *current);
  virtual void *CreateObject(void *data, i32 index, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void ClearLevel(i32 level);
};

extern RTLHelper theRTLHelper;
extern FogHelper theFogHelper;
