// nu2api/nu3d/unk_0069e0e0.cpp: the shader source parser, exe code
// 0x0069d2e0-0x006a100f. Callers stand before the helpers they use.

#include "../../gameapi/emptystring_unk.h"
#include "../nucore/nustub.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"
#include "shader_alloc_unk.h"
#include "shader_parser_unk.h"
#include <string.h>
#include <vector>

extern i64 NuFileOpenSize(i32 id);
int NuFileOpen(char *path, int mode);
int NuFileRead(int file, void *buf, int size);
void NuFileClose(int file);
extern "C" void ShaderLexicalClassesInit(void);
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);

template <class T> inline void SafeDeleteArray(T *&p) {
  if (p != 0) {
    delete[] p;
    p = 0;
  }
}

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void ShaderCompilerBufferAllocator::AppendSlice(
    const ShaderLexicalSlice &slice) {
  AppendBytes(slice.begin, slice.length);
}

ShaderCompilerBufferAllocator &
ShaderCompilerBufferAllocator::operator<<(const ShaderLexicalSlice &slice) {
  AppendBytes(slice.begin, slice.length);
  return *this;
}

u32 ShaderDeclarationFlags(u8 shared, u8 vertex, u8 pixel) {
  return (shared ? 0x4000u : 0u) | (vertex ? 0x2000u : 0u) |
         (pixel ? 0x1000u : 0u) | 0x20u;
}

#define SHADER_CHAR_OPERATOR 0x4 /* | & ( > < = ! - + and 0x80 */

i32 ShaderLexicalReader::IsSpecialToken(const char *token) {
  return (ShaderLexicalClasses[(u8)token[0]] & SHADER_CHAR_OPERATOR) != 0 ||
         strcmp(token, "defined") == 0;
}

ShaderLexicalSlice::ShaderLexicalSlice(const char *text, i32 size)
    : begin(text), length(size) {}

bool ShaderLexicalSlice::NotEquals(const char *text) { return !Equals(text); }

i32 ShaderConditionPrecedence(const char *token);
bool ShaderConditionHigherPrecedence(const char *left, const char *right);
bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line, i32 *position);

// from saga-pc nu2api/shader_parser.h
struct ShaderConditionNode {  // size 0xc
  ShaderConditionNode *left;  // 0x0
  ShaderConditionNode *right; // 0x4
  char *token;                // 0x8

  ShaderConditionNode(char *token, ShaderConditionNode *left,
                      ShaderConditionNode *right);
  ShaderConditionNode *AppendOperand(ShaderConditionNode *operand);
};

ShaderConditionNode::ShaderConditionNode(char *token, ShaderConditionNode *left,
                                         ShaderConditionNode *right)
    : left(left), right(right), token(token) {}

ShaderConditionNode *
ShaderConditionNode::AppendOperand(ShaderConditionNode *operand) {
  if (left != NULL) {
    if (right != NULL) {
      return NULL;
    }
    right = operand;
    return operand;
  }
  left = operand;
  return operand;
}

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
  ~ShaderParserInclude() { SafeDeleteArray(name); }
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

ShaderParserNode::ShaderParserNode(i32 node_kind)
    : kind(node_kind), next(NULL) {}

ShaderParserBranchNode::ShaderParserBranchNode(ShaderConditionNode *condition)
    : ShaderParserNode(0), if_true(NULL), if_false(NULL), condition(condition) {
}

ShaderParserMacroNode::ShaderParserMacroNode(char *name, char *value)
    : ShaderParserNode(1), name(name), value(value) {}

ShaderParserUndefNode::ShaderParserUndefNode(char *name)
    : ShaderParserNode(2), name(name) {}

ShaderParserDeclaration::ShaderParserDeclaration(
    u32 flags, i32 type, i32 array_count, char *name, i32 semantic,
    char *custom_semantic, i32 vertex_register, i32 pixel_register)
    : ShaderParserNode(3), flags(flags), type(type), array_count(array_count),
      name(name), semantic(semantic), custom_semantic(custom_semantic),
      vertex_register(vertex_register), pixel_register(pixel_register) {}

ShaderParserReference::ShaderParserReference(u32 flags, i32 alias_depth,
                                             char *name)
    : ShaderParserNode(4), flags(flags), alias_depth(alias_depth), name(name) {}

ShaderParserEmit::ShaderParserEmit(u32 flags)
    : ShaderParserNode(6), flags(flags) {}

ShaderParserToggle::ShaderParserToggle(u8 enabled)
    : ShaderParserNode(5), enabled(enabled) {}

ShaderParserTextNode::ShaderParserTextNode(char *bytes, i32 count)
    : ShaderParserNode(7), bytes(bytes), count(count) {}

ShaderParserInclude::ShaderParserInclude(const char *name, i32 size)
    : name(name), buffer(size, true) {}

// TCS layout, from saga-pc nu2api/shader_parser.h
class ShaderCompilerParser { // size 0x45c
public:
  char include_directories[0x100];             // 0x000
  std::vector<ShaderParserInclude *> includes; // 0x100
  ShaderLexicalReader lexer;                   // 0x110
  ShaderParserNode *head;                      // 0x114
  ShaderParserNode **tail;                     // 0x118
  VirtualStackAllocator *arena;                // 0x11c
  u8 emit_text;                                // 0x120
  u8 pad121[3];
  ShaderCompilerBufferAllocator text;    // 0x124
  ShaderParserBranchNode *branches[100]; // 0x134
  i32 branch_count;                      // 0x2c4
  ShaderParserBranchNode *scopes[100];   // 0x2c8
  i32 scope_count;                       // 0x458

  ShaderCompilerParser();
  ~ShaderCompilerParser();
  void ClearIncludes();
  void FlushText();
  void DefineMacro(const char *name, const char *value);
  void UndefineMacro(const char *name);
  void BeginIf(ShaderConditionNode *condition);
  void BeginElse();
  void BeginElseIf(ShaderConditionNode *condition);
  void EndIf();
  void SetShowDefinitions(u8 enabled);
  void UseDeclaration(u32 flags, i32 depth, const char *name);
  void AddDeclaration(u32 flags, i32 type, i32 count, const char *name,
                      i32 semantic, const char *custom_semantic, i32 vertex,
                      i32 pixel);
  void EmitDeclarations(u32 flags);
  void SetIncludeDirectories(const char *src);
  void AppendNode(ShaderParserNode *node);
  bool NextIncludeDirectory(const char *paths, i32 *cursor, char *directory);
  ShaderCompilerBufferAllocator *LoadInclude(const char *name);
  void ProcessDirective(ShaderCompilerBufferAllocator *input, i32 *cursor);
  void ParseDeclaration(ShaderCompilerBufferAllocator *input, i32 *cursor);
  ShaderConditionNode *ParseExpression(ShaderCompilerBufferAllocator *input,
                                       i32 *cursor);
  bool ReadLine(const ShaderCompilerBufferAllocator *text, i32 *position,
                ShaderCompilerBufferAllocator *line);
  void AppendTextLine(const ShaderCompilerBufferAllocator &line);
  void LoadSourceLines(ShaderCompilerBufferAllocator *input, i32 offset);
  ShaderParserNode *Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                          u8 emit, VirtualStackAllocator *memory);
};

// TCS layout: Tokenizer::Token is the lexical slice.
struct Tokenizer {
  typedef ShaderLexicalSlice Token;
};

struct GraphBuilder {
  static i32 convertToSemantic(Tokenizer::Token const &token);
};

ShaderParserNode *
ShaderCompilerParser::Parse(ShaderCompilerBufferAllocator *input, i32 offset,
                            u8 emit, VirtualStackAllocator *memory) {
  arena = memory;
  emit_text = emit;
  head = NULL;
  tail = NULL;
  branch_count = 0;
  scope_count = 0;
  LoadSourceLines(input, offset);
  FlushText();
  ShaderParserNode *result = head;
  arena = NULL;
  emit_text = 0;
  return result;
}

void ShaderCompilerParser::LoadSourceLines(ShaderCompilerBufferAllocator *input,
                                           i32 offset) {
  char line_memory[0x220];
  VirtualStackAllocator memory(line_memory, sizeof(line_memory));
  ShaderCompilerBufferAllocator line(memory, 0x200);
  while (ReadLine(input, &offset, &line)) {
    i32 cursor = 0;
    if (ShaderLineIsDirective(&line, &cursor)) {
      ++cursor;
      ProcessDirective(&line, &cursor);
    } else if (emit_text != 0) {
      AppendTextLine(line);
    }
    line.length = 0;
  }
}

void ShaderCompilerParser::ProcessDirective(
    ShaderCompilerBufferAllocator *input, i32 *cursor) {
  __declspec(align(8)) char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  char *name = NULL;
  ShaderLexicalSlice token(NULL, 0);
  i32 state = 0;
  while (state != 5 && lexer.Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("define")) {
        state = 1;
      } else if (token.Equals("ifdef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("ifndef")) {
        // Not handled; the following tokens are still scanned.
      } else if (token.Equals("undef")) {
        state = 3;
      } else if (token.Equals("include")) {
        state = 4;
      } else if (token.Equals("pragma")) {
        ParseDeclaration(input, cursor);
        state = 5;
      } else if (token.Equals("if")) {
        BeginIf(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("else")) {
        BeginElse();
        state = 5;
      } else if (token.Equals("elif")) {
        BeginElseIf(ParseExpression(input, cursor));
        state = 5;
      } else if (token.Equals("endif")) {
        EndIf();
        state = 5;
      } else {
        state = 5;
      }
      break;
    case 1:
      name = token.ArenaCopy(&memory);
      state = 2;
      break;
    case 2:
      DefineMacro(name, token.ArenaCopy(&memory));
      state = 5;
      break;
    case 3:
      UndefineMacro(token.ArenaCopy(&memory));
      state = 5;
      break;
    case 4: {
      char *path = token.HeapCopy();
      ShaderCompilerBufferAllocator *included = LoadInclude(path + 1);
      if (included != NULL) {
        LoadSourceLines(included, 0);
      }
      delete path;
      state = 5;
      break;
    }
    }
  }
  if (state == 2) {
    DefineMacro(name, NULL);
  }
}

ShaderCompilerBufferAllocator *
ShaderCompilerParser::LoadInclude(const char *name) {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); i++) {
    ShaderParserInclude *include = *i;
    if (strcmp(include->name, name) == 0) {
      return &include->buffer;
    }
  }
  char directory[256];
  char path[256];
  int file = 0;
  i32 cursor = 0;
  while (NextIncludeDirectory(include_directories, &cursor, directory) &&
         file == 0) {
    sprintf(path, "%s\\%s", directory, name);
    file = NuFileOpen(path, 0);
  }
  i32 size = (i32)NuFileOpenSize(file);
  if (size <= 0) {
    return NULL;
  }
  ShaderParserInclude *include = new ShaderParserInclude(_strdup(name), size);
  ShaderCompilerBufferAllocator *buffer = &include->buffer;
  if (buffer->capacity < size) {
    buffer->Resize(size);
  }
  buffer->length = size;
  includes.push_back(include);
  NuFileRead(file, buffer->data, include->buffer.length);
  NuFileClose(file);
  return buffer;
}

void ShaderCompilerParser::ParseDeclaration(
    ShaderCompilerBufferAllocator *input, i32 *cursor) {
  char temporary[200];
  VirtualStackAllocator memory(temporary, sizeof(temporary));
  i32 count = -1;
  i32 vertex = -1;
  i32 depth = 0;
  char *name = NULL;
  char *custom = NULL;
  i32 pixel = -1;
  i32 semantic = 1;
  u32 flags = 1;
  i32 state = 0;
  i32 type = 0;
  u8 shared = 0;
  ShaderLexicalSlice token(NULL, 0);
  while (state != 26 && lexer.Next(input, cursor, &token)) {
    switch (state) {
    case 0:
      if (token.Equals("nu2_use")) {
        state = 2;
      } else if (token.Equals("nu2_declare")) {
        state = 7;
      } else if (token.Equals("nu2_anchorPoint")) {
        state = 22;
      } else if (token.Equals("nu2_showDefine")) {
        state = 1;
      } else {
        token.Equals("nu2_debug");
        state = 26;
      }
      break;
    case 1: {
      u8 show;
      if (token.Equals("true")) {
        show = 1;
      } else if (token.Equals("false")) {
        show = 0;
      }
      SetShowDefinitions(show);
      state = 26;
      break;
    }
    case 2:
      if (token.Equals("(")) {
        state = 3;
      } else {
        state = 26;
      }
      break;
    case 3:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
      } else {
        state = 26;
        break;
      }
      state = 4;
      break;
    case 4:
      token.Equals(",");
      state = 5;
      break;
    case 5:
      if (token.Equals("*")) {
        ++depth;
      } else {
        name = token.ArenaCopy(&memory);
        state = 6;
      }
      break;
    case 6:
      if (token.Equals(")")) {
        UseDeclaration(flags, depth, name);
      }
      state = 26;
      break;
    case 7:
      token.Equals("(");
      state = 8;
      break;
    case 8:
      if (token.Equals("vs_local")) {
        flags = 0x2002;
        state = 12;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
        state = 12;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
        state = 12;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
        state = 12;
      } else if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else if (token.Equals("shared")) {
        state = 9;
        shared = 1;
      } else {
        state = 26;
      }
      break;
    case 9:
      if (token.Equals("uniform")) {
        flags = 0x3020;
        state = 10;
      } else {
        state = 26;
      }
      break;
    case 10:
      if (token.Equals(",")) {
        flags = 0x3020 | (shared ? 0x4000 : 0);
        state = 13;
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 11;
      }
      break;
    case 11:
      if (token.Equals(",")) {
        state = 13;
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      } else {
        if (token.StartsWith("vreg")) {
          vertex = token.AsInteger(4);
        } else if (token.StartsWith("freg")) {
          pixel = token.AsInteger(4);
        }
        state = 12;
      }
      break;
    case 12: {
      token.Equals(",");
      if ((flags & 0x20) ? true : false) {
        flags = ShaderDeclarationFlags(shared, vertex >= 0, pixel >= 0);
      }
      state = 13;
      break;
    }
    case 13:
      if (token.Equals("1")) {
        type = 1;
      } else if (token.Equals("2")) {
        type = 3;
      } else if (token.Equals("3")) {
        type = 4;
      } else if (token.Equals("4")) {
        type = 5;
      } else if (token.Equals("float")) {
        type = 1;
      } else if (token.Equals("float1")) {
        type = 2;
      } else if (token.Equals("float2")) {
        type = 3;
      } else if (token.Equals("float3")) {
        type = 4;
      } else if (token.Equals("float4")) {
        type = 5;
      } else if (token.Equals("float3x3")) {
        type = 6;
      } else if (token.Equals("float4x4")) {
        type = 7;
      } else if (token.Equals("half")) {
        type = 8;
      } else if (token.Equals("half1")) {
        type = 9;
      } else if (token.Equals("half2")) {
        type = 10;
      } else if (token.Equals("half3")) {
        type = 11;
      } else if (token.Equals("half4")) {
        type = 12;
      } else if (token.Equals("half3x3")) {
        type = 13;
      } else if (token.Equals("half4x4")) {
        type = 14;
      } else if (token.Equals("bool")) {
        type = 15;
      } else if (token.Equals("hook")) {
        type = 21;
      } else if (token.Equals("int")) {
        type = 16;
      } else if (token.Equals("sampler")) {
        type = 18;
      } else if (token.Equals("sampler1D")) {
        type = 17;
      } else if (token.Equals("sampler2D")) {
        type = 18;
      } else if (token.Equals("sampler3D")) {
        type = 19;
      } else if (token.Equals("samplerCUBE")) {
        type = 20;
      }
      state = type != 0 ? 14 : 26;
      break;
    case 14:
      if (token.Equals("[")) {
        state = 15;
      } else if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 15:
      if (token.Equals("]")) {
        count = -2;
        state = 17;
      } else {
        count = token.AsInteger(0);
        state = 16;
      }
      break;
    case 16:
      if (token.Equals("]")) {
        state = 17;
      } else {
        state = 26;
      }
      break;
    case 17:
      if (token.Equals(",")) {
        state = 18;
      } else {
        state = 26;
      }
      break;
    case 18:
      name = token.ArenaCopy(&memory);
      state = 19;
      break;
    case 19:
      token.Equals(",");
      state = 20;
      break;
    case 20:
      semantic = GraphBuilder::convertToSemantic(token);
      if (semantic == 0) {
        custom = token.ArenaCopy(&memory);
      }
      state = 21;
      break;
    case 21:
      if (token.Equals(")")) {
        AddDeclaration(flags, type, count, name, semantic, custom, vertex,
                       pixel);
      }
      state = 26;
      break;
    case 22:
      token.Equals("(");
      state = 23;
      break;
    case 23:
      if (token.Equals("uniform")) {
        flags = 0x3020;
      } else if (token.Equals("attribute")) {
        flags = 0x2010;
      } else if (token.Equals("varying")) {
        flags = 0x3008;
      } else if (token.Equals("vs_local")) {
        flags = 0x2002;
      } else if (token.Equals("fs_local")) {
        flags = 0x1004;
      } else {
        state = 26;
        break;
      }
      state = 24;
      break;
    case 24:
      if (token.Equals(")")) {
        EmitDeclarations(flags);
      }
      state = 26;
      break;
    default:
      break;
    }
  }
}

void ShaderCompilerParser::DefineMacro(const char *name, const char *value) {
  FlushText();
  char *name_copy = ShaderCloneArenaString(name, arena);
  char *value_copy;
  if (value != NULL) {
    value_copy = ShaderCloneArenaString(value, arena);
  } else {
    value_copy = NULL;
  }
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserMacroNode);
  ShaderParserMacroNode *node =
      new (memory) ShaderParserMacroNode(name_copy, value_copy);
  AppendNode(node);
}

void ShaderCompilerParser::UndefineMacro(const char *name) {
  FlushText();
  char *copy = ShaderCloneArenaString(name, arena);
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserUndefNode);
  ShaderParserUndefNode *node = new (memory) ShaderParserUndefNode(copy);
  AppendNode(node);
}

void ShaderCompilerParser::BeginIf(ShaderConditionNode *condition) {
  FlushText();
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserBranchNode);
  ShaderParserBranchNode *node = new (memory) ShaderParserBranchNode(condition);
  AppendNode(node);
  branches[branch_count++] = node;
  scopes[scope_count++] = node;
  tail = &node->if_true;
}

void ShaderCompilerParser::BeginElse() {
  FlushText();
  tail = &branches[branch_count - 1]->if_false;
}

void ShaderCompilerParser::BeginElseIf(ShaderConditionNode *condition) {
  FlushText();
  tail = &branches[branch_count - 1]->if_false;
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserBranchNode);
  ShaderParserBranchNode *node = new (memory) ShaderParserBranchNode(condition);
  AppendNode(node);
  branches[branch_count++] = node;
  tail = &node->if_true;
}

void ShaderCompilerParser::EndIf() {
  FlushText();
  while (branches[branch_count - 1] != scopes[scope_count - 1]) {
    --branch_count;
  }
  --branch_count;
  tail = &branches[branch_count]->next;
  --scope_count;
}

void ShaderCompilerParser::SetShowDefinitions(u8 enabled) {
  FlushText();
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserToggle);
  ShaderParserToggle *node = new (memory) ShaderParserToggle(enabled);
  AppendNode(node);
}

void ShaderCompilerParser::UseDeclaration(u32 flags, i32 depth,
                                          const char *name) {
  FlushText();
  char *copy = ShaderCloneArenaString(name, arena);
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserReference);
  ShaderParserReference *node =
      new (memory) ShaderParserReference(flags, depth, copy);
  AppendNode(node);
}

void ShaderCompilerParser::AddDeclaration(u32 flags, i32 type, i32 count,
                                          const char *name, i32 semantic,
                                          const char *custom_semantic,
                                          i32 vertex, i32 pixel) {
  FlushText();
  char *name_copy = ShaderCloneArenaString(name, arena);
  char *custom_copy;
  if (custom_semantic != NULL) {
    custom_copy = ShaderCloneArenaString(custom_semantic, arena);
  } else {
    custom_copy = NULL;
  }
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserDeclaration);
  ShaderParserDeclaration *node = new (memory) ShaderParserDeclaration(
      flags, type, count, name_copy, semantic, custom_copy, vertex, pixel);
  AppendNode(node);
}

void ShaderCompilerParser::EmitDeclarations(u32 flags) {
  FlushText();
  void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
  arena->cursor = (u8 *)memory + sizeof(ShaderParserEmit);
  ShaderParserEmit *node = new (memory) ShaderParserEmit(flags);
  AppendNode(node);
}

ShaderConditionNode *
ShaderCompilerParser::ParseExpression(ShaderCompilerBufferAllocator *input,
                                      i32 *cursor) {
  ShaderConditionNode *stack[100];
  i32 count = 0;
  ShaderConditionNode *current = NULL;
  ShaderLexicalSlice slice(NULL, 0);
  while (lexer.Next(input, cursor, &slice)) {
    char *token = slice.ArenaCopy(arena);
    void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
    arena->cursor = (u8 *)memory + sizeof(ShaderConditionNode);
    ShaderConditionNode *node =
        new (memory) ShaderConditionNode(token, NULL, NULL);
    if (current == NULL) {
      current = node;
    } else if (strcmp(token, "(") == 0) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    } else if (strcmp(token, ")") == 0) {
      do {
        if (strcmp(current->token, "(") == 0) {
          break;
        }
        if (count == 0) {
          current = NULL;
          break;
        }
        current = stack[--count];
      } while (current != NULL);
      current->token[0] = '\x80';
    } else if (lexer.IsSpecialToken(token)) {
      if (strcmp(current->token, "(") == 0) {
        stack[count++] = current;
      } else if (lexer.IsSpecialToken(current->token) &&
                 ShaderConditionHigherPrecedence(token, current->token)) {
        stack[count++] = current;
        current = current->AppendOperand(node);
      } else {
        bool attached = false;
        while (count != 0) {
          ShaderConditionNode *parent = stack[count - 1];
          if (strcmp(parent->token, "(") == 0) {
            node->left = current;
            parent->left = node;
            current = node;
            attached = true;
            break;
          }
          if (ShaderConditionHigherPrecedence(token, parent->token)) {
            node->left = current;
            parent->right = node;
            current = node;
            attached = true;
            break;
          }
          current = stack[--count];
        }
        if (!attached) {
          node->left = current;
          current = node;
        }
      }
    } else if (strcmp(current->token, "(") == 0 ||
               lexer.IsSpecialToken(current->token)) {
      stack[count++] = current;
      current = current->AppendOperand(node);
    }
  }
  return stack[0];
}

void ShaderCompilerParser::FlushText() {
  i32 count = text.length;
  if (count > 0) {
    char *bytes = (char *)arena->cursor;
    arena->cursor += count;
    memcpy(bytes, text.data, count);
    void *memory = (void *)(((u32)arena->cursor + 3) & ~3);
    arena->cursor = (u8 *)memory + sizeof(ShaderParserTextNode);
    AppendNode(new (memory) ShaderParserTextNode(bytes, count));
    text.length = 0;
  }
}

bool ShaderConditionHigherPrecedence(const char *left, const char *right) {
  return ShaderConditionPrecedence(left) > ShaderConditionPrecedence(right);
}

ShaderCompilerParser::ShaderCompilerParser()
    : text((ShaderLexicalClassesInit(), 0x1000), true) {
  include_directories[0] = 0;
  head = 0;
  tail = 0;
  emit_text = 0;
  arena = 0;
  memset(branches, 0, 0x190);
  branch_count = 0;
  memset(scopes, 0, 0x190);
  scope_count = 0;
}

ShaderCompilerParser::~ShaderCompilerParser() { ClearIncludes(); }

void ShaderCompilerParser::ClearIncludes() {
  for (std::vector<ShaderParserInclude *>::iterator i = includes.begin();
       i < includes.end(); i++) {
    delete *i;
  }
  includes.clear();
}

void ShaderCompilerParser::SetIncludeDirectories(const char *src) {
  char *dst = include_directories;
  const char *s = src;
  char c;
  do {
    c = *s;
    dst[s - src] = c;
    s++;
  } while (c != 0);
}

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
  const char *source = text->data;
  line->AppendBytes(source + *position, count);
  *position += count;
  return true;
}

bool ShaderLineIsDirective(ShaderCompilerBufferAllocator *line, i32 *position) {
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

void ShaderCompilerParser::AppendTextLine(
    const ShaderCompilerBufferAllocator &line) {
  text.AppendBytes(line.data, line.length);
}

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

void ShaderCompilerParser::AppendNode(ShaderParserNode *node) {
  if (tail == NULL) {
    head = node;
    tail = &node->next;
  } else {
    *tail = node;
    tail = &node->next;
  }
}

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
