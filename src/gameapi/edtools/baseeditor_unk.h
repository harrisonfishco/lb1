// gameapi/edtools: BaseEditor (saga editor/edlevelall.h), vtable 0x90aca8.

#pragma once

#include "../../nu2api/nucore/common.h"

class BaseEditor {
public:
  BaseEditor() throw();
  virtual ~BaseEditor() {}
  virtual void Initialise(void *begin, void *finish, i32 value);
  virtual const char *GetName();
  virtual i32 ReadBlock(i32);
  virtual void V4(i32);
  virtual void V5(i32);
  virtual void V6(i32 scene);
  virtual void ClearLevel(i32 level);
  virtual void Flush();
  virtual void Enter();
  virtual void Exit();
  virtual void V11(i32);
  virtual void V12();

  static void WriteMetaData(i32 file, i32 type, i32 version, i32 count);
  static void WriteBeginBlock(i32 file, i32 type);
  static void WriteEndBlock(i32 file);
  void ReadBuffer(void **destination, void *source, i32 size);

  BaseEditor *next;     // 0x04
  BaseEditor *previous; // 0x08
  i32 id;               // 0x0c
};
