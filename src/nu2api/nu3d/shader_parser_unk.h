#pragma once
// The shader lexer (nushaderparser.cpp): declarations and the digit test that
// unk_00696150.cpp and unk_0069cab0.cpp share. ShaderLexicalSlice is still in
// nu3d_types.h: without its declarations there Unk_00494f30 (hub_unk.cpp),
// which never uses them, gets other registers.

#include "../nucore/common.h"
#include "nu3d_types.h"

struct ShaderCompilerBufferAllocator;

struct ShaderLexicalReader { // size 0x1
  bool Next(ShaderCompilerBufferAllocator *input, i32 *cursor,
            ShaderLexicalSlice *slice);
  i32 IsWordChar(u8 c);
  i32 IsTokenChar(u8 c);
  i32 IsSpecialToken(const char *token);
};

extern char ShaderLexicalClasses[256];

inline bool __stdcall Unk_IsClassDigit(char c) {
  return (ShaderLexicalClasses[(u8)c] & 2) != 0;
}
