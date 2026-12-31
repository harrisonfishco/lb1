// gameapi/edtools: the editor object-class interface (saga EdClassInterface),
// vtable 0x868044. The empty defaults are in unk_0058b6b0.cpp.

#pragma once

#include "../../nu2api/nucore/common.h"
#include <stddef.h>

struct EdClass;
struct EdRef;
class EdStream;
struct VuVec;

struct EdClassInterface {
  EdClassInterface() : object_class(NULL) {}
  virtual ~EdClassInterface() {}
  virtual void ClearScene() = 0;
  virtual i32 GetObjectCount() = 0;
  // MSVC lays overloads out in reverse: the filtered one takes the first slot.
  virtual void *GetNextObject(void *current) = 0;
  virtual void *GetNextObject(void *current, i32 (*filter)(void *));
  virtual void *CreateObject(void *data, i32 index, i32 flags) = 0;
  virtual void DestroyObject(void *object, i32 flags) = 0;
  virtual void DefunctObject(void *object);
  virtual void ReviveObject(void *object);
  virtual void SetObjectGuid(void *object, i32 guid);
  virtual i32 v10(i32 a);
  virtual i32 v11(i32 a, i32 b, i32 c);
  virtual void v12(i32 a, i32 b);
  virtual void v13(i32 a, i32 b);
  virtual void v14(i32 a, i32 b);
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void LoadLevel(u32 slot);
  virtual void ClearLevel(i32 level);
  virtual void Unk54(i32 a, i32 b);
  virtual void Unk58(i32 a, i32 b);
  virtual void GeneratePoints(i32 a, i32 b);
  virtual void v24();
  virtual void v25();
  virtual void SerialiseObject(EdStream &stream, void *object);

  virtual f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object,
                               EdRef **reference);
  virtual f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);
  virtual i32 v29(i32 a);
  virtual void v30();

  EdClass *object_class; // 0x04
};
