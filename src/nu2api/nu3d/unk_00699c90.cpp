// nu2api/nu3d/unk_00699c90.cpp: ShaderCompilerBufferAllocator, TU of unknown
// name. It is not part of unk_00698530.cpp's object: 0x00698550 keeps an EH
// state write around the constructor at 0x00699cc0, which the compiler drops
// when it sees the body.

#include "../nucore/numem.h"
#include "shader_alloc_unk.h"
#include <stddef.h>
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00699c90
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(i32 size,
                                                             bool owns) {
  data = (char *)::operator new(size);
  capacity = size;
  owns_memory = owns;
  length = 0;
}

// FUNCTION: LEGOBATMAN 0x00699cc0
__declspec(noinline)
ShaderCompilerBufferAllocator::ShaderCompilerBufferAllocator(
    VirtualStackAllocator &memory, i32 size) {
  i32 s = size;
  i32 align = (s < 0x10) ? s : 0x10;
  u32 p = ((u32)memory.cursor + align - 1) & ~(align - 1);
  memory.cursor = (u8 *)(p + s);
  data = (char *)p;
  capacity = s;
  length = 0;
  owns_memory = 0;
}

// FUNCTION: LEGOBATMAN 0x00699d00
ShaderCompilerBufferAllocator::~ShaderCompilerBufferAllocator() {
  if (data != NULL && owns_memory) {
    ::operator delete(data);
    data = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00699d20
char *ShaderCompilerBufferAllocator::CopyTerminated() {
  char *copy = (char *)::operator new(length + 1);
  memcpy(copy, data, length);
  copy[length] = 0;
  return copy;
}

// FUNCTION: LEGOBATMAN 0x00699d50
void ShaderCompilerBufferAllocator::Resize(i32 size) {
  char *memory = (char *)::operator new(size);
  i32 copied = length < size ? length : size;
  memcpy(memory, data, copied);
  ::operator delete(data);
  data = memory;
  capacity = size;
  if (length > size) {
    length = size;
  }
}

// FUNCTION: LEGOBATMAN 0x00699da0
__declspec(noinline) void
ShaderCompilerBufferAllocator::AppendBytes(const char *source, i32 count) {
  if (length + count > capacity) {
    Resize((3 * (length + count)) / 2);
  }
  strncpy(data + length, source, count);
  length += count;
}

// FUNCTION: LEGOBATMAN 0x00699e20
i32 ShaderCompilerBufferAllocator::Find(const char *text, i32 start) {
  const char *match = text;
  char *cursor = data + start;
  for (; start < length; ++start, ++cursor) {
    if (*match == 0) {
      return start - (match - text);
    }
    if (*cursor != *match) {
      if (match != text) {
        match = text;
      }
    } else {
      ++match;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00699e70
bool ShaderCompilerBufferAllocator::MatchesAt(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < length && *text != 0; ++start, ++cursor, ++text) {
    if (*cursor != *text) {
      return false;
    }
  }
  return true;
}

// FUNCTION: LEGOBATMAN 0x00699eb0
void ShaderCompilerBufferAllocator::OverwriteText(i32 start, const char *text) {
  char *cursor = data + start;
  for (; start < length && *text != 0; ++start, ++cursor, ++text) {
    *cursor = *text;
  }
}

// FUNCTION: LEGOBATMAN 0x00699ee0
void ShaderCompilerBufferAllocator::WriteBytes(i32 offset, const void *source,
                                               i32 count) {
  memcpy(data + offset, source, count);
}
