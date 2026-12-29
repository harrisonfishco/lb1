// VirtualStackAllocator: a stack in reserved address space.

#include "../nu3d/nu3d_types.h"
#include "../nu3d/shader_alloc_unk.h"
#include "common.h"

// FUNCTION: LEGOBATMAN 0x006d7400
VirtualStackAllocator::VirtualStackAllocator() {
  owns_memory = 0;
  cursor = 0;
  end = 0;
  base = 0;
}

// FUNCTION: LEGOBATMAN 0x006d7410
VirtualStackAllocator::VirtualStackAllocator(i32 size) {
  owns_memory = 0;
  base = cursor = (u8 *)new char[size];
  end = cursor + size;
}

// FUNCTION: LEGOBATMAN 0x006d7440
VirtualStackAllocator::~VirtualStackAllocator() {
  if (owns_memory && base)
    delete base;
}

// FUNCTION: LEGOBATMAN 0x006dc120
void VirtualStackAllocator::TakeFrom(VirtualStackAllocator &parent, u32 size) {
  int align = (i32)size < 0x10 ? size : 0x10;
  int start = ((int)parent.cursor + align - 1) & ~(align - 1);
  parent.cursor = (u8 *)(start + size);
  setExternalMemoryPool((void *)start, size);
}

// FUNCTION: LEGOBATMAN 0x006dc180
VirtualStackAllocator::VirtualStackAllocator(void *start, i32 length) {
  owns_memory = 0;
  setExternalMemoryPool(start, length);
}

// FUNCTION: LEGOBATMAN 0x006dc1a0
VirtualStackAllocator::VirtualStackAllocator(VirtualStackAllocator &parent,
                                             i32 size) {
  owns_memory = 0;
  cursor = 0;
  end = 0;
  base = 0;
  TakeFrom(parent, size);
}

// FUNCTION: LEGOBATMAN 0x006d7460
void VirtualStackAllocator::setExternalMemoryPool(void *pool,
                                                  unsigned long size) {
  if (owns_memory && base)
    delete base;
  cursor = (u8 *)pool;
  base = (u8 *)pool;
  owns_memory = 0;
  end = (u8 *)pool + size;
}
