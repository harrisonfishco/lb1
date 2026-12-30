// VirtualStackAllocator: a stack in reserved address space.

#include "../nu3d/nu3d_types.h"
#include "../nu3d/shader_alloc_unk.h"
#include "common.h"

VirtualStackAllocator::VirtualStackAllocator() {
  owns_memory = 0;
  cursor = 0;
  end = 0;
  base = 0;
}

VirtualStackAllocator::VirtualStackAllocator(i32 size) {
  owns_memory = 0;
  base = cursor = (u8 *)new char[size];
  end = cursor + size;
}

VirtualStackAllocator::~VirtualStackAllocator() {
  if (owns_memory && base)
    delete base;
}

void VirtualStackAllocator::TakeFrom(VirtualStackAllocator &parent, u32 size) {
  int align = (i32)size < 0x10 ? size : 0x10;
  int start = ((int)parent.cursor + align - 1) & ~(align - 1);
  parent.cursor = (u8 *)(start + size);
  setExternalMemoryPool((void *)start, size);
}

VirtualStackAllocator::VirtualStackAllocator(void *start, i32 length) {
  owns_memory = 0;
  setExternalMemoryPool(start, length);
}

VirtualStackAllocator::VirtualStackAllocator(VirtualStackAllocator &parent,
                                             i32 size) {
  owns_memory = 0;
  cursor = 0;
  end = 0;
  base = 0;
  TakeFrom(parent, size);
}

void VirtualStackAllocator::setExternalMemoryPool(void *pool,
                                                  unsigned long size) {
  if (owns_memory && base)
    delete base;
  cursor = (u8 *)pool;
  base = (u8 *)pool;
  owns_memory = 0;
  end = (u8 *)pool + size;
}
