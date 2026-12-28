// gameapi/edtools: the editor's object interface for spline knots (RTTI
// .?AVKnotHelper@@, vtable 0x90ad9c). The members are in edtoolsall_unk.cpp.

#pragma once

#include "edclass_unk.h"

struct KnotHelper : public EdClassInterface { // size 0x14
  virtual void ClearScene() {}
  virtual i32 GetObjectCount();
  virtual void *GetNextObject(void *current);
  virtual void *CreateObject(void *, i32, i32) { return 0; }
  virtual void DestroyObject(void *object, i32 flags);
  EdRef *position_member;    // 0x08
  EdRef *in_tangent_member;  // 0x0c
  EdRef *out_tangent_member; // 0x10
};
