// The FMV stream base classes: NuFmvStreamPCBink (unk_005941c0.cpp) derives
// from NuFmvStream; NuFmvBuffer's and NuFmvStream's own members are in
// unk_00595150.cpp.
#pragma once

#include "../nucore/common.h"

struct numtl_s;
struct Unk595110Varip;

// Mac typeinfo: NuFmvStream (and NuFmvBuffer) have one public base at offset
// 4; NuFmvRefCountedObject is the only candidate. Non-polymorphic, so MSVC
// runs its constructor before the vfptr store.
struct NuFmvRefCountedObject {
  NuFmvRefCountedObject() { open = 0; }
  bool Acquire();
  u8 Get();
  u8 open; // 0x04
};

// vtable 0x8686c4
struct NuFmvBuffer : public NuFmvRefCountedObject {
  NuFmvBuffer();
  virtual bool Init(Unk595110Varip *buf, char *end, i32 unused);
  virtual void Unlock();
  virtual void *Alloc(i32 size, i32 align);
  virtual void Free(void *ptr);

  char *start; // 0x08
  u32 size;    // 0x0c
  void *heap;  // 0x10
  i32 count;   // 0x14
};

// vtable 0x8686d8
class NuFmvStream : public NuFmvRefCountedObject {
public:
  NuFmvStream();
  virtual bool Open(char const *name, i32 language, NuFmvBuffer *buffer,
                    numtl_s *mtl, u32 flags) = 0;
  virtual bool ReOpen(char const *name);
  virtual void Close() = 0;
  virtual void Start() = 0;
  virtual void Stop() = 0;
  virtual void SetVolume(f32 volume) = 0;
  virtual i32 GetNextFrame() = 0;
  virtual i32 DrawWipe(void *material, f32 x_scale, f32 y_scale, f32 alpha);
};
