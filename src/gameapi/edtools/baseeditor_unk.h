// gameapi/edtools: BaseEditor (saga editor/edlevelall.h), vtable 0x90aca8,
// its ClassEditor, vtable 0x90afcc, and EdSubSystem, vtable 0x90ae1c.

#pragma once

#include "../../nu2api/nucore/common.h"
#include <stddef.h>

union variptr_u;
typedef union variptr_u VARIPTR;
class EdStream;
struct MemoryBuffer;

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *next;
  T *previous;
};

// Instances are never heap-deleted.
class EdSubSystem : public CSListLink<EdSubSystem> {
public:
  EdSubSystem() throw() {}
  virtual ~EdSubSystem() {}
  virtual void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_end,
                             i32 from_front);
  virtual void SubReset();
  virtual void Unk0c(f32 value);
  virtual void Unk10(f32 value);
  virtual void SubRender();
  static void operator delete(void *) {}
};

class BaseEditor : public CSListLink<BaseEditor> {
public:
  BaseEditor() throw();
  virtual ~BaseEditor() {}
  virtual void Initialise(VARIPTR &begin, VARIPTR &finish, i32 value);
  virtual const char *GetName();
  virtual i32 ReadBlock(i32);
  virtual void V4(i32);
  virtual void Serialise(EdStream &stream);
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

  i32 id; // 0x0c
};

// Broadcasts to every registered class interface.
class ClassEditor : public BaseEditor {
public:
  ClassEditor() throw();
  virtual ~ClassEditor() {}
  virtual void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 value);
  virtual const char *GetName();
  virtual i32 ReadBlock(i32);
  virtual void V4(i32);
  virtual void Serialise(EdStream &stream);
  virtual void V6(i32 scene);
  virtual void ClearLevel(i32 level);
  virtual void Flush();
  virtual void Enter();
  virtual void Exit();

  void Unk7968c0(MemoryBuffer *a, MemoryBuffer *b);
  void Unk796910(MemoryBuffer *a, MemoryBuffer *b);
  void Unk796960(MemoryBuffer *a, MemoryBuffer *b);
  void Unk7969b0();
  void Unk7969f0();
};
