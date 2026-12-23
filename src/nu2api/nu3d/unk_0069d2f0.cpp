// nu2api/nu3d/unk_0069d2f0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include <new>
#include <stddef.h>
#include <string.h>
#include <string>

// TCS layout, from saga-pc gamelib/util/CRC16.h
struct ShaderCompilerBufferAllocator { // size 0x10
  char *data;                          // 0x0
  i32 length;                          // 0x4
  i32 capacity;                        // 0x8
  u8 owns_memory;                      // 0xc
  ShaderCompilerBufferAllocator(i32, bool);
  ShaderCompilerBufferAllocator(VirtualStackAllocator &, i32);
  ~ShaderCompilerBufferAllocator();
  char *CopyText();
  void Resize(i32);
  void AppendBytes(const char *, i32);
  i32 Find(const char *text, i32 start);
  bool MatchesAt(i32 start, const char *text);
  void OverwriteText(i32 start, const char *text);
  void WriteBytes(i32 offset, const void *source, i32 count);
  void AppendText(const char *);
  ShaderCompilerBufferAllocator &operator<<(const char *);
  ShaderCompilerBufferAllocator &operator<<(i32);
  void AppendInt(i32);
  void AppendSlice(const ShaderLexicalSlice &slice);
  ShaderCompilerBufferAllocator &operator<<(const ShaderLexicalSlice &slice);
  void AppendChar(char value);
  char *TerminatedText();

  i32 GetLength() { return length; }

  char *GetData() { return data; }

  void Clear() { length = 0; }

  void SetLength(i32 new_length) {
    if (capacity < new_length) {
      Resize(new_length);
    }
    length = new_length;
  }
};

// FUNCTION: LEGOBATMAN 0x0069d2f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0069d2f0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x0069d310
void Unk_0069d310(char *dst, const char *src) { *dst = *src; }

// FUNCTION: LEGOBATMAN 0x0069d320
i32 Unk_0069d320(const char *text) { return (i32)strlen(text); }

// Header inlines (<string>); their out-of-line copies are kept alive by
// Unk_CharTraitsUser_unk_0069d2f0 below.
// FUNCTION: LEGOBATMAN 0x0069d340
#if 0
char *std::char_traits<char>::_Copy_s(char *, size_t, const char *, size_t);
#endif

// FUNCTION: LEGOBATMAN 0x0069d370
#if 0
char *std::char_traits<char>::_Move_s(char *, size_t, const char *, size_t);
#endif

#pragma inline_depth(0)
void Unk_CharTraitsUser_unk_0069d2f0(char *dst, size_t size, const char *src,
                                     size_t count) {
  std::char_traits<char>::_Copy_s(dst, size, src, count);
  std::char_traits<char>::_Move_s(dst, size, src, count);
}
#pragma inline_depth()

// Constructor of an unidentified class: clears its only dword.
struct Unk0069d3a0 {
  u32 unknown_00;
  Unk0069d3a0();
};

// FUNCTION: LEGOBATMAN 0x0069d3a0
Unk0069d3a0::Unk0069d3a0() : unknown_00(0) {}

// Header inline (<new>); its out-of-line copy is kept alive by
// Unk_BadAllocUser_unk_0069d2f0 below.
// FUNCTION: LEGOBATMAN 0x0069d3b0
#if 0
std::bad_alloc::bad_alloc(const char *message);
#endif

// SYNTHETIC: LEGOBATMAN 0x0069d3d0 std::bad_alloc::~bad_alloc

// SYNTHETIC: LEGOBATMAN 0x0069d3e0 std::bad_alloc::`scalar deleting destructor'

#pragma inline_depth(0)
void Unk_BadAllocUser_unk_0069d2f0(const char *message) {
  std::bad_alloc *p = new std::bad_alloc(message);
  delete p;
}
#pragma inline_depth()

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d410
void ShaderCompilerBufferAllocator::AppendSlice(
    const ShaderLexicalSlice &slice) {
  AppendBytes(slice.begin, slice.length);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d430
ShaderCompilerBufferAllocator &
ShaderCompilerBufferAllocator::operator<<(const ShaderLexicalSlice &slice) {
  AppendBytes(slice.begin, slice.length);
  return *this;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d450
extern "C" u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
  return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) |
         (pixel ? 0x1000u : 0u) | 0x20u;
}

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

// TCS layout, from saga-pc nu2api/shader_lexical.cpp
struct ShaderLexicalTokenPredicate {
  i32 IsSpecialToken(const char *);
};

static u8 ShaderLexicalClasses[256] = {0};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d490
i32 ShaderLexicalTokenPredicate::IsSpecialToken(const char *token) {
  return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 ||
         strcmp(token, "defined") == 0;
}

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct VirtualStackAllocator { // size 0x10
  u8 owns_memory;              // 0x0
  u8 *cursor;                  // 0x4
  u8 *end;                     // 0x8
  u8 *base;                    // 0xc
  VirtualStackAllocator();
  VirtualStackAllocator(i32);
  VirtualStackAllocator(void *, u32);
  VirtualStackAllocator(VirtualStackAllocator &, u32);
  ~VirtualStackAllocator();
  void setExternalMemoryPool(void *, u32);
  void TakeFrom(VirtualStackAllocator &parent, u32 size);
  i32 GetUsed2() const;
};

// TCS layout, from saga-pc gamelib/util/CRC16.h

bool Equals(const char *text);

// Header inline (nu3d_types.h); its out-of-line copy is kept alive by
// Unk_SliceUser_0069d4d0 below.
// FUNCTION: LEGOBATMAN 0x0069d4d0
#if 0
ShaderLexicalSlice::ShaderLexicalSlice(const char *text, i32 size);
#endif

#pragma inline_depth(0)
void Unk_SliceUser_0069d4d0(void *memory, const char *text, i32 size) {
  new (memory) ShaderLexicalSlice(text, size);
}
#pragma inline_depth()

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d4f0
bool ShaderLexicalSlice::NotEquals(const char *text) { return !Equals(text); }

// name is a pairing hint (saga-pc-guess): verify
struct ShaderConditionNode {
  ShaderConditionNode *left;  // 0x0
  ShaderConditionNode *right; // 0x4
  const char *token;          // 0x8

  ShaderConditionNode(const char *token, ShaderConditionNode *left,
                      ShaderConditionNode *right);
  ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d510
ShaderConditionNode::ShaderConditionNode(const char *token,
                                         ShaderConditionNode *left,
                                         ShaderConditionNode *right)
    : left(left), right(right), token(token) {}

// TCS layout, from saga-pc nu2api/shader_parser.cpp
struct ShaderParserNode { // size 0x8
  i32 kind;               // 0x0
  ShaderParserNode *next; // 0x4

  ShaderParserNode(i32 node_kind);
};

struct ShaderParserBranchNode : ShaderParserNode { // size 0x14
  ShaderParserNode *if_true;                       // 0x8
  ShaderParserNode *if_false;                      // 0xc
  ShaderConditionNode *condition;                  // 0x10
  ShaderParserBranchNode(ShaderConditionNode *condition);
};

struct ShaderParserMacroNode : ShaderParserNode { // size 0x10
  char *name;                                     // 0x8
  char *value;                                    // 0xc
  ShaderParserMacroNode(char *name, char *value);
};

struct ShaderParserReference : ShaderParserNode { // size 0x14
  u32 flags;                                      // 0x8
  i32 alias_depth;                                // 0xc
  char *name;                                     // 0x10
  ShaderParserReference(u32 flags, i32 alias_depth, char *name);
};

struct ShaderParserTextNode : ShaderParserNode { // size 0x10
  char *bytes;                                   // 0x8
  i32 count;                                     // 0xc
  ShaderParserTextNode(char *bytes, i32 count);
};

struct ShaderParserInclude {            // size 0x14
  const char *name;                     // 0x0
  ShaderCompilerBufferAllocator buffer; // 0x4
  ShaderParserInclude(const char *name, i32 size);
};

struct ShaderParserUndefNode : ShaderParserNode { // size 0xc
  char *name;                                     // 0x8
  ShaderParserUndefNode(char *name);
};

struct ShaderParserEmit : ShaderParserNode { // size 0xc
  u32 flags;                                 // 0x8
  ShaderParserEmit(u32 flags);
};

struct ShaderParserToggle : ShaderParserNode { // size 0xc
  u8 enabled;                                  // 0x8
  ShaderParserToggle(u8 enabled);
};

struct ShaderParserDeclaration : ShaderParserNode { // size 0x28
  u32 flags;                                        // 0x8
  i32 type;                                         // 0xc
  i32 array_count;                                  // 0x10
  char *name;                                       // 0x14
  i32 semantic;                                     // 0x18
  char *custom_semantic;                            // 0x1c
  i32 vertex_register;                              // 0x20
  i32 pixel_register;                               // 0x24
  ShaderParserDeclaration(u32 flags, i32 type, i32 array_count, char *name,
                          i32 semantic, char *custom_semantic,
                          i32 vertex_register, i32 pixel_register);
};

struct ShaderCompilerParser {
  char dirs[0x114];
  ShaderParserNode *head;  // 0x114
  ShaderParserNode **tail; // 0x118
  char pad_11c[0x124 - 0x11c];
  ShaderCompilerBufferAllocator text; // 0x124

  void SetIncludeDirectories(const char *src);
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
  bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position,
                ShaderCompilerBufferAllocator *line);
  void AppendNodeHook(ShaderParserNode *node);
  void AppendTextLine(const ShaderCompilerBufferAllocator &line);
};

// FUNCTION: LEGOBATMAN 0x0069d6e0
void ShaderCompilerParser::SetIncludeDirectories(const char *src) {
  char *dst = dirs;
  const char *s = src;
  char c;
  do {
    c = *s;
    dst[s - src] = c;
    s++;
  } while (c != 0);
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d700
bool ShaderCompilerParser::ReadLine(const ShaderCompilerBufferAllocator *text,
                                    i32 *position,
                                    ShaderCompilerBufferAllocator *line) {
  if (*position >= text->length) {
    return false;
  }
  const char *c = text->data + *position;
  const char *end = text->data + text->length;
  i32 count = 0;
  while (c < end) {
    ++count;
    if (*c == '\n') {
      break;
    }
    ++c;
  }
  line->AppendBytes(text->data + *position, count);
  *position += count;
  return true;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d760
extern "C" bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line,
                                      i32 *position) {
  for (i32 i = 0; i < line->length; ++i) {
    u8 c = line->data[i];
    if (c != ' ' && c != '\t') {
      if (c == '#') {
        *position = i;
        return true;
      }
      break;
    }
  }
  return false;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d7a0
void ShaderCompilerParser::AppendTextLine(
    const ShaderCompilerBufferAllocator &line) {
  text.AppendBytes(line.data, line.length);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/shader_lexical.cpp
// FUNCTION: LEGOBATMAN 0x0069d7c0
i32 ShaderConditionPrecedence(const char *token) {
  if (strcmp(token, "&&") == 0) {
    return 1;
  }
  if (strcmp(token, "||") == 0) {
    return 1;
  }
  if (strcmp(token, "==") == 0) {
    return 2;
  }
  if (strcmp(token, "<=") == 0) {
    return 2;
  }
  if (strcmp(token, ">=") == 0) {
    return 2;
  }
  if (strcmp(token, "<") == 0) {
    return 2;
  }
  if (strcmp(token, ">") == 0) {
    return 2;
  }
  if (strcmp(token, "!=") == 0) {
    return 2;
  }
  if (strcmp(token, "!") == 0) {
    return 3;
  }
  if (strcmp(token, "defined") == 0) {
    return 4;
  }
  if (strcmp(token, "\x80") == 0) {
    return 10;
  }
  return 1000;
}

// FUNCTION: LEGOBATMAN 0x0069d530
ShaderConditionNode *
ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
  if (left != NULL) {
    if (right != NULL) {
      return NULL;
    }
    right = operand;
  } else {
    left = operand;
  }
  return operand;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d560
ShaderParserNode::ShaderParserNode(i32 node_kind)
    : kind(node_kind), next(NULL) {}

// FUNCTION: LEGOBATMAN 0x0069d580
ShaderParserBranchNode::ShaderParserBranchNode(ShaderConditionNode *condition)
    : ShaderParserNode(0), if_true(NULL), if_false(NULL), condition(condition) {
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d5a0
ShaderParserMacroNode::ShaderParserMacroNode(char *name, char *value)
    : ShaderParserNode(1), name(name), value(value) {}

// FUNCTION: LEGOBATMAN 0x0069d5c0
ShaderParserUndefNode::ShaderParserUndefNode(char *name)
    : ShaderParserNode(2), name(name) {}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d5e0
ShaderParserDeclaration::ShaderParserDeclaration(
    u32 flags, i32 type, i32 array_count, char *name, i32 semantic,
    char *custom_semantic, i32 vertex_register, i32 pixel_register)
    : ShaderParserNode(3), flags(flags), type(type), array_count(array_count),
      name(name), semantic(semantic), custom_semantic(custom_semantic),
      vertex_register(vertex_register), pixel_register(pixel_register) {}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d630
ShaderParserReference::ShaderParserReference(u32 flags, i32 alias_depth,
                                             char *name)
    : ShaderParserNode(4), flags(flags), alias_depth(alias_depth), name(name) {}

// FUNCTION: LEGOBATMAN 0x0069d660
ShaderParserEmit::ShaderParserEmit(u32 flags)
    : ShaderParserNode(6), flags(flags) {}

// FUNCTION: LEGOBATMAN 0x0069d680
ShaderParserToggle::ShaderParserToggle(u8 enabled)
    : ShaderParserNode(5), enabled(enabled) {}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d6a0
ShaderParserTextNode::ShaderParserTextNode(char *bytes, i32 count)
    : ShaderParserNode(7), bytes(bytes), count(count) {}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069d6c0
ShaderParserInclude::ShaderParserInclude(const char *name, i32 size)
    : name(name), buffer(size, true) {}

// TCS layout: Tokenizer::Token is the lexical slice.
struct Tokenizer {
  typedef ShaderLexicalSlice Token;
};

struct GraphBuilder {
  static i32 convertToSemantic(Tokenizer::Token const &token);
};

// name from the Mac build
// FUNCTION: LEGOBATMAN 0x0069d8c0
i32 GraphBuilder::convertToSemantic(Tokenizer::Token const &token) {
  ShaderLexicalSlice &slice = const_cast<ShaderLexicalSlice &>(token);
  if (slice.Equals("default"))
    return 1;
  if (slice.Equals("strict"))
    return 0xd;
  if (slice.Equals("semantic_default"))
    return 1;
  if (slice.Equals("semantic_position"))
    return 2;
  if (slice.Equals("semantic_position1"))
    return 3;
  if (slice.Equals("semantic_vpos"))
    return 4;
  if (slice.Equals("semantic_normal"))
    return 5;
  if (slice.Equals("semantic_tangent"))
    return 6;
  if (slice.Equals("semantic_binormal"))
    return 7;
  if (slice.Equals("semantic_bitangent"))
    return 7;
  if (slice.Equals("semantic_tangent1"))
    return 8;
  if (slice.Equals("semantic_colorx"))
    return 9;
  if (slice.Equals("semantic_color0"))
    return 0xa;
  if (slice.Equals("semantic_color1"))
    return 0xb;
  if (slice.Equals("semantic_fog"))
    return 0xc;
  if (slice.Equals("semantic_texcoordx"))
    return 0xd;
  if (slice.Equals("semantic_texcoord0"))
    return 0xe;
  if (slice.Equals("semantic_texcoord1"))
    return 0xf;
  if (slice.Equals("semantic_texcoord2"))
    return 0x10;
  if (slice.Equals("semantic_texcoord3"))
    return 0x11;
  if (slice.Equals("semantic_texcoord4"))
    return 0x12;
  if (slice.Equals("semantic_texcoord5"))
    return 0x13;
  if (slice.Equals("semantic_texcoord6"))
    return 0x14;
  if (slice.Equals("semantic_texcoord7"))
    return 0x15;
  if (slice.Equals("semantic_blendIndices0"))
    return 0x16;
  if (slice.Equals("semantic_blendWeight0"))
    return 0x17;
  return slice.Equals("semantic_index") ? 0x18 : 0;
}

// from saga-pc nu2api/shader_parser.cpp
// FUNCTION: LEGOBATMAN 0x0069db20
void ShaderCompilerParser::AppendNodeHook(ShaderParserNode *node) {
  if (tail == NULL) {
    head = node;
    tail = &node->next;
  } else {
    *tail = node;
    tail = &node->next;
  }
}

// FUNCTION: LEGOBATMAN 0x0069db60
bool ShaderCompilerParser::NextIncludeDirectory(const char *paths, i32 *cursor,
                                                char *directory) {
  if (*cursor >= (i32)strlen(paths)) {
    return false;
  }
  paths += *cursor;
  while (*paths != 0 && *paths != ';') {
    *directory++ = *paths++;
    ++*cursor;
  }
  *directory = 0;
  if (*paths == ';') {
    ++*cursor;
  }
  return true;
}
