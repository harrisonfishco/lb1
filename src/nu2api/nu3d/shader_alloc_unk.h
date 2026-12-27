#pragma once
// The shader compiler's stack allocator and growable text buffer, shared by the
// nu3d shader builder translation units.

#include "../nucore/common.h"

struct ShaderLexicalSlice;

struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator();
  VirtualStackAllocator(i32);
  VirtualStackAllocator(void *, i32);
  VirtualStackAllocator(VirtualStackAllocator &, i32);
  ~VirtualStackAllocator();
  void setExternalMemoryPool(void *pool, unsigned long size);
  void TakeFrom(VirtualStackAllocator &parent, u32 size);
  i32 GetUsed2() const;

  void *Alloc(i32 size) {
    u8 *memory = (u8 *)((u32)(cursor + 0xf) & 0xfffffff0);
    cursor = memory + size;
    return memory;
  }
};

struct ShaderCompilerBufferAllocator { // size 0x10
  char *data;                          // 0x0
  i32 length;                          // 0x4
  i32 capacity;                        // 0x8
  u8 owns_memory;                      // 0xc
  ShaderCompilerBufferAllocator(i32 size, bool owns);
  ShaderCompilerBufferAllocator(VirtualStackAllocator &memory, i32 size);
  ~ShaderCompilerBufferAllocator();
  char *CopyTerminated();
  void Grow(i32 size); // Resize's body, which AppendBytes has inline
  void Resize(i32 size);
  void AppendBytes(const char *source, i32 count);
  i32 Find(const char *text, i32 start);
  bool MatchesAt(i32 start, const char *text);
  void OverwriteText(i32 start, const char *text);
  void WriteBytes(i32 offset, const void *source, i32 count);
  void AppendText(const char *);
  void Append(const char *str);
  ShaderCompilerBufferAllocator &AppendStr(const char *str);
  ShaderCompilerBufferAllocator &operator<<(const char *);
  ShaderCompilerBufferAllocator &operator<<(i32);
  void AppendInt(i32);
  void AppendSlice(const ShaderLexicalSlice &slice);
  ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSlice &slice);
  void AppendChar(char value);
  char *TerminatedText();
  void SetLength(i32 new_length);

  i32 GetLength() { return length; }

  char *GetData() { return data; }

  void Clear() { length = 0; }
};
