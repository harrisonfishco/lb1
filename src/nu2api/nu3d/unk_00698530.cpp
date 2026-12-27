// nu2api/nu3d/unk_00698530.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include "nu3d_types.h"

// FUNCTION: LEGOBATMAN 0x00698530
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00698530(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

#include "shader_builder_unk.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct ShaderConditionNode {
  ShaderConditionNode *left;
  ShaderConditionNode *right;
  const char *token;
};

struct ShaderMacroDefinition {
  char *name;
  const char *value;
  u8 constant;
};

int NuAToI(const char *s);

extern "C" void ShaderLexicalClassesInit(void) throw(...);
extern const char g_str0086fb90[];
extern const char g_str0086fb08[10] = "_centroid";
extern const char g_str0086fb88[6] = ": c%d";

// FUNCTION: LEGOBATMAN 0x00698550
PreInterpretor::PreInterpretor(VirtualStackAllocator &alloc, i32 lang)
    : pool_a(alloc, 0x4000), pool_b(alloc, 0x4800), marker(alloc, 0x100) {
  active_output = 0;
  ShaderLexicalClassesInit();
  language = lang;
  macro_count = 0;
  count = 0;
  entry_count = 0;
  fa54 = 1;
  output_suppressed = 0;
  fa56 = 0;
  profile = 4;
  texcoord_count = 8;
  color_count = 2;
  force_mode = 0;
  switch (lang) {
  default:
    emit_semantics = 1;
    emit_registers = 1;
    emit_centroid = 1;
    register_format = g_str0086fb90;
    profile_name = g_str0086fb08;
    break;
  case 1:
    emit_semantics = 0;
    emit_registers = 0;
    emit_centroid = 0;
    register_format = g_str0086fb88;
    profile_name = g_str00851479;
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x00698700
bool ShaderCompilerDictionary::EvaluateCondition(ShaderConditionNode *node,
                                                 i32 *result) {
  for (;;) {
    if (strcmp(node->token, "defined") == 0) {
      *result = FindDefinition(node->left->left->token) != NULL;
      return true;
    }
    if (strcmp(node->token, "\x80") != 0) {
      break;
    }
    node = node->left;
  }
  const char *token = node->token;
  if (strcmp(token, "!") == 0) {
    if (!EvaluateCondition(node->left, result)) {
      return false;
    }
    *result = *result == 0;
    return true;
  }
  i32 left;
  i32 right;
  if (strcmp(token, "&&") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != 0 && right != 0;
    return true;
  }
  if (strcmp(token, "||") == 0) {
    if (EvaluateCondition(node->left, &left) && left != 0) {
      *result = left;
      return true;
    }
    if (!EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = right;
    return true;
  }
  if (strcmp(token, "==") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left == right;
    return true;
  }
  if (strcmp(token, "<=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left <= right;
    return true;
  }
  if (strcmp(token, ">=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left >= right;
    return true;
  }
  if (strcmp(token, "<") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left < right;
    return true;
  }
  if (strcmp(token, ">") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left > right;
    return true;
  }
  if (strcmp(token, "!=") == 0) {
    if (!EvaluateCondition(node->left, &left) ||
        !EvaluateCondition(node->right, &right)) {
      return false;
    }
    *result = left != right;
    return true;
  }
  ShaderMacroDefinition *definition = FindDefinition(token);
  const char *value;
  if (definition != NULL) {
    ShaderMacroDefinition *next;
    do {
      next = FindDefinition(definition->value);
      if (next != NULL) {
        definition = next;
      }
    } while (next != NULL);
    value = definition->value;
  } else {
    // This input is reloaded after the definition lookup.
    value = reinterpret_cast<const volatile ShaderConditionNode *>(node)->token;
  }
  if (value == NULL || !IsNumericToken(value)) {
    return false;
  }
  *result = NuAToI(const_cast<char *>(value));
  return true;
}

const char *ShaderRegisterComponents(i32 first, i32 count);
extern i32 g_unk0086f9d0[];
struct Unk699740Uniform {
  char pad0[0x14];
  i32 register_index; // 0x14
};
struct ShaderUniformRecord;
struct shader_uniform_record_s;
shader_uniform_record_s *NuShaderUniformGetByString(const char *name);
char *ShaderCloneArenaString(const char *source, VirtualStackAllocator *arena);
struct ShaderSourceNode { // size 0x24
  char pad0[0x24];
  ShaderSourceNode(u32, i32, i32, const char *, i32, const char *, i32,
                   i32) throw();
};
struct Unk00698450Entry;
struct Unk00698450Table {
  Unk00698450Entry *Find(const char *name, i32 key);
  Unk00698450Entry *FindFlagged(const char *name);
  void InsertSorted(Unk00698450Entry *entry);
};

// Node of the parsed shader source; the union members depend on kind.
struct ShaderParserNode {
  i32 kind;               // 0x0
  ShaderParserNode *next; // 0x4
  union {
    struct {
      ShaderParserNode *if_true;      // 0x8
      ShaderParserNode *if_false;     // 0xc
      ShaderConditionNode *condition; // 0x10
    } branch;
    struct {
      const char *name;  // 0x8
      const char *value; // 0xc
    } definition;
    struct {
      u32 flags;                   // 0x8
      i32 type;                    // 0xc
      i32 array_count;             // 0x10
      const char *name;            // 0x14
      i32 semantic;                // 0x18
      const char *custom_semantic; // 0x1c
      i32 vertex_register;         // 0x20
      i32 pixel_register;          // 0x24
    } declaration;
    struct {
      u32 flags;        // 0x8
      i32 alias_depth;  // 0xc
      const char *name; // 0x10
    } reference;
    struct {
      u8 enabled; // 0x8
    } toggle;
    struct {
      u32 flags; // 0x8
    } emit;
    struct {
      const char *bytes; // 0x8
      i32 count;         // 0xc
    } text;
  };
};
extern const char g_str0086fbc8[];
extern const char *g_unk0099ac20[];
extern const char g_str0085cd2c[];

struct Table698350 {
  ShaderMacroDefinition *items[0x15e];
  i32 count;
  char pad57c[0xa38 - 0x57c];
  char *pool;
};

static __forceinline char *PoolCopy698b10(Table698350 *t, const char *s) {
  size_t n = strlen(s);
  char *p = t->pool;
  t->pool = p + n + 1;
  memcpy(p, s, n + 1);
  return p;
}

static __forceinline void AddSymbol698b10(Table698350 *t, const char *name,
                                          const char *value, bool constant) {
  ShaderMacroDefinition *e =
      ((ShaderCompilerDictionary *)t)->FindDefinition(name);
  if (e != NULL) {
    e->value = value != NULL ? PoolCopy698b10(t, value) : NULL;
    e->constant = constant;
    return;
  }
  char *nm = PoolCopy698b10(t, name);
  char *v = value != NULL ? PoolCopy698b10(t, value) : NULL;
  ShaderMacroDefinition *ne =
      (ShaderMacroDefinition *)(((u32)t->pool + 0xb) & 0xfffffff4);
  t->pool = (char *)ne + 0xc;
  ShaderMacroDefinition *slot;
  if (ne != NULL) {
    ne->name = nm;
    ne->value = v;
    ne->constant = constant;
    slot = ne;
  } else {
    slot = NULL;
  }
  t->items[t->count] = slot;
  t->count++;
}

// FUNCTION: LEGOBATMAN 0x00698b10
void PreInterpretor::addSymbol(const char *name, const char *value,
                               bool constant) {
  AddSymbol698b10((Table698350 *)this, name, value, constant);
}

#include <stdio.h>

// FUNCTION: LEGOBATMAN 0x00698c30
void PreInterpretor::printUniforms(ShaderCompilerBufferAllocator *out) {
  for (i32 i = 0; i < count; i++) {
    PreInterpretor::Variable *v = vars[i];
    u32 flags;
    if (!(emit_centroid && ((flags = v->type) & 0x4020) == 0x4020)) {
      flags = v->type;
      bool uniform = (flags >> 5) & 1;
      if (!uniform || v->flag <= 0 ||
          ((ShaderCompilerDictionary *)this)->FindDefinition(v->name) != NULL) {
        continue;
      }
    }
    bool unavailable =
        output_stage == 0 ? (flags & 0x2000) == 0 : (flags & 0x1000) == 0;
    const char *marker = getDefineMarker(*v);
    out->Append(g_str0086fb18);
    out->Append(marker);
    out->Append(g_str0086fb14);
    AddSymbol698b10((Table698350 *)this, marker, 0, false);
    if (v->index == 0x15) {
      continue;
    }
    const char *shared =
        !unavailable && emit_semantics && (v->type & 0x4020) == 0x4020
            ? "shared "
            : "";
    char array_suffix[0x40];
    if (v->id >= 0) {
      sprintf(array_suffix, "[%d] ", v->id);
    } else if (v->id == -2) {
      sprintf(array_suffix, "[%d] ", FUN_00697f40(v->name));
    } else {
      array_suffix[0] = 0;
    }
    const char *separator;
    const char *semantic;
    if (emit_registers) {
      separator = ": ";
      semantic = v->getSemanticString();
    } else {
      separator = "";
      semantic = "";
    }
    char register_suffix[0x40];
    bool uniform = ((u32)v->type >> 5) & 1;
    if (!unavailable && uniform) {
      i32 index = output_stage == 0 ? v->vertex_register : v->pixel_register;
      Unk699740Uniform *record =
          (Unk699740Uniform *)NuShaderUniformGetByString(v->name);
      if (record != NULL) {
        index = record->register_index;
      }
      if (index >= 0 && (profile == 4 || profile == 5)) {
        sprintf(register_suffix, register_format, index);
      } else {
        register_suffix[0] = 0;
      }
    } else {
      register_suffix[0] = 0;
    }
    const char *type_name = g_unk0099ac20[v->index];
    out->Append(shared);
    out->Append("uniform ");
    out->Append(type_name);
    out->Append(g_str00859b14);
    out->Append(v->name);
    out->Append(array_suffix);
    out->Append(separator);
    out->Append(semantic);
    out->Append(register_suffix);
    out->Append(g_str0086fbc8);
  }
}

// FUNCTION: LEGOBATMAN 0x00698f50
void PreInterpretor::printAttributes(ShaderCompilerBufferAllocator *out) {
  out->Append("struct VertexInput { \r\n");
  for (i32 i = 0; i < count; i++) {
    PreInterpretor::Variable *v = vars[i];
    if (v->type == 0x2010 && v->flag > 0) {
      char array_suffix[0x40];
      if (v->id >= 0) {
        sprintf(array_suffix, "[%d] ", v->id);
      } else {
        array_suffix[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->Append("\t#define ");
      out->Append(marker);
      out->Append(g_str0086fb14);
      addSymbol(marker, 0, false);
      const char *type_name = g_unk0099ac20[v->index];
      out->Append("\t");
      out->Append(type_name);
      out->Append(g_str00859b14);
      out->Append(v->name);
      out->Append(array_suffix);
      out->Append(": ");
      out->Append(v->getSemanticString());
      out->Append(g_str0086fbc8);
    }
  }
  out->Append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x006990b0
void PreInterpretor::printVaryings(ShaderCompilerBufferAllocator *out) {
  i32 i;
  i32 colors;
  i32 allocated;
  allocated = colors = 0;
  bool overflow = false;
  i32 used[16] = {0};
  const char *names[16] = {
      "texcoord0",  "texcoord1",  "texcoord2",  "texcoord3",
      "texcoord4",  "texcoord5",  "texcoord6",  "texcoord7",
      "texcoord8",  "texcoord9",  "texcoord10", "texcoord11",
      "texcoord12", "texcoord13", "texcoord14", "texcoord15"};
  out->Append("struct VertexOutput { \r\n");
  for (i = 0; i < count; ++i) {
    PreInterpretor::Variable *v = vars[i];
    if (v->type != 0x3008 || v->flag <= 0) {
      continue;
    }
    const char *marker = getDefineMarker(*v);
    out->Append("\t#define ");
    out->Append(marker);
    out->Append(g_str0086fb14);
    addSymbol(marker, 0, false);
    switch (v->semantic) {
    case 12:
      out->Append("\t#define ");
      out->Append(v->name);
      out->Append(" vout._");
      out->Append(v->name);
      out->Append(g_str0086fb14);
      out->Append("\tfloat _");
      out->Append(v->name);
      out->Append(": FOG;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 9:
      if (colors < color_count) {
        out->Append("\t#define ");
        out->Append(v->name);
        out->Append(" vout._");
        out->Append(v->name);
        out->Append(g_str0086fb14);
        const char *type_name = g_unk0099ac20[v->index];
        out->Append("\t");
        out->Append(type_name);
        out->Append(" _");
        out->Append(v->name);
        out->Append(": COLOR");
        out->AppendInt(colors++);
        out->Append(g_str0086fbc8);
        addSymbol(v->name, v->name, false);
        ++allocated;
        break;
      }
    case 13: {
      i32 slot = -1;
      for (i32 j = 0; j < texcoord_count; ++j) {
        if (used[j] == 0) {
          used[j] += g_unk0086f9d0[v->index];
          ++allocated;
          slot = j;
          break;
        }
      }
      i32 size = g_unk0086f9d0[v->index];
      out->Append("\t#define ");
      out->Append(v->name);
      out->Append(" vout.");
      out->Append(names[slot]);
      out->Append(ShaderRegisterComponents(used[slot] - size, size));
      out->Append(g_str0086fb14);
      addSymbol(v->name, v->name, false);
      break;
    }
    case 2:
      out->Append("\t#define ");
      out->Append(v->name);
      out->Append(" vout._");
      out->Append(v->name);
      out->Append(g_str0086fb14);
      out->Append("\tfloat4 _");
      out->Append(v->name);
      out->Append(": POSITION;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 3:
      out->Append("\t#define ");
      out->Append(v->name);
      out->Append(" vout._");
      out->Append(v->name);
      out->Append(g_str0086fb14);
      out->Append("\tfloat4 _");
      out->Append(v->name);
      out->Append(": POSITION1;\r\n");
      addSymbol(v->name, v->name, false);
      ++allocated;
      break;
    case 4:
      out->Append("\t#define ");
      out->Append(v->name);
      out->Append(" vout._");
      out->Append(v->name);
      out->Append(g_str0086fb14);
      out->Append("\tfloat4 _");
      out->Append(v->name);
      out->Append(": VPOS;\r\n");
      addSymbol(v->name, v->name, false);
      break;
    }
  }
  for (i = 0; i < count; ++i) {
    PreInterpretor::Variable *v = vars[i];
    if (v->type != 0x3008 || v->flag <= 0 || v->semantic != 1) {
      continue;
    }
    i32 slot = -1;
    if (!overflow) {
      for (i32 j = 0; j < texcoord_count; ++j) {
        if (used[j] == 0) {
          used[j] += g_unk0086f9d0[v->index];
          ++allocated;
          slot = j;
          break;
        }
      }
      overflow = slot == -1 || allocated >= 11;
    }
    if (slot == -1) {
      for (i32 j = 0; j < 16; ++j) {
        if (4 - used[j] >= g_unk0086f9d0[v->index]) {
          used[j] += g_unk0086f9d0[v->index];
          slot = j;
          break;
        }
      }
    }
    i32 size = g_unk0086f9d0[v->index];
    out->Append("\t#define ");
    out->Append(v->name);
    out->Append(" vout.");
    const char *alias = names[slot];
    out->Append(alias);
    out->Append(ShaderRegisterComponents(used[slot] - size, size));
    out->Append(g_str0086fb14);
    addSymbol(v->name, alias, false);
  }
  const char *type_names[4] = {"float1", "float2", "float3", "float4"};
  for (i = 0; i < 16; ++i) {
    i32 size = used[i];
    if (size > 0) {
      out->Append("\t");
      out->Append(type_names[size - 1]);
      out->Append(" texcoord");
      out->AppendInt(i);
      out->Append(": TEXCOORD");
      out->AppendInt(i);
      out->Append(profile_name);
      out->Append(g_str0086fbc8);
    }
  }
  out->Append("};\r\n");
}

// FUNCTION: LEGOBATMAN 0x00699740
void PreInterpretor::Emit(ShaderCompilerBufferAllocator *out) {
  for (i32 i = 0; i < count; i++) {
    PreInterpretor::Variable *v = vars[i];
    if (v->type == 0x2002 && v->flag > 0) {
      const char *marker = getDefineMarker(*v);
      out->Append(g_str0086fb18);
      out->Append(marker);
      out->Append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->Append(g_unk0099ac20[v->index]);
      out->Append(g_str00859b14);
      out->Append(v->name);
      out->Append(g_str0086fbc8);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00699820
void PreInterpretor::EmitDefines(ShaderCompilerBufferAllocator *out) {
  char buf[0x40];
  for (i32 i = 0; i < count; i++) {
    PreInterpretor::Variable *v = vars[i];
    if (v->type == 0x1004 && v->flag > 0) {
      if (v->id >= 0) {
        sprintf(buf, "[%d] ", v->id);
      } else if (v->id == -2) {
        sprintf(buf, "[%d] ", FUN_00697f40(v->name));
      } else {
        buf[0] = 0;
      }
      const char *marker = getDefineMarker(*v);
      out->Append(g_str0086fb18);
      out->Append(marker);
      out->Append(g_str0086fb14);
      addSymbol(marker, 0, false);
      out->Append(g_unk0099ac20[v->index]);
      out->Append(g_str00859b14);
      out->Append(v->name);
      out->Append(buf);
      if (v->semantic != 1) {
        out->Append(g_str0085cd2c);
        out->Append(v->getSemanticString());
      }
      out->Append(g_str0086fbc8);
    }
  }
}

// EvaluateValue is not declared in ShaderCompilerDictionary (nu3d_types.h).
struct ShaderCompilerDictionaryValue : ShaderCompilerDictionary {
  i32 EvaluateValue(ShaderConditionNode *node);
};

// FUNCTION: LEGOBATMAN 0x00699990
i32 ShaderCompilerDictionaryValue::EvaluateValue(ShaderConditionNode *node) {
  i32 value;
  return EvaluateCondition(node, &value) ? value : 0;
}

#include <new>

// FUNCTION: LEGOBATMAN 0x006999b0
void PreInterpretor::Expand(ShaderParserNode *node,
                            ShaderCompilerBufferAllocator *out) {
  ShaderCompilerBufferAllocator *saved_output = active_output;
  active_output = out;
  while (node != NULL) {
    switch (node->kind) {
    case 0: {
      i32 value;
      ShaderConditionNode *condition = node->branch.condition;
      if (((ShaderCompilerDictionary *)this)
              ->EvaluateCondition(condition, &value) &&
          value != 0) {
        Expand(node->branch.if_true, out);
      } else if (node->branch.if_false != NULL) {
        Expand(node->branch.if_false, out);
      }
      break;
    }
    case 1:
      addSymbol(node->definition.name, node->definition.value, 0);
      if (output_suppressed == 0 && out != NULL) {
        const char *value =
            node->definition.value != NULL ? node->definition.value : "";
        out->Append("#define ");
        out->Append(node->definition.name);
        out->Append(" ");
        out->Append(value);
        out->Append("\r\n");
      }
      break;
    case 2:
      if (out != NULL) {
        out->Append("#undef ");
        out->Append(node->definition.name);
        out->Append("\r\n");
      }
      break;
    case 3: {
      const char *name = node->declaration.name;
      if (((Unk00698450Table *)this)->Find(name, node->declaration.flags) ==
          NULL) {
        VirtualStackAllocator *arena =
            (VirtualStackAllocator *)((char *)this + 0xa44);
        name = node->declaration.name;
        name = ShaderCloneArenaString(name, arena);
        const char *custom = node->declaration.custom_semantic != NULL
                                 ? ShaderCloneArenaString(
                                       node->declaration.custom_semantic, arena)
                                 : NULL;
        void *storage = (void *)(((u32)arena->cursor + 0xf) & ~0xf);
        arena->cursor = (u8 *)storage + sizeof(ShaderSourceNode);
        ((Unk00698450Table *)this)
            ->InsertSorted((Unk00698450Entry *)new (storage) ShaderSourceNode(
                node->declaration.flags, node->declaration.type,
                node->declaration.array_count, name, node->declaration.semantic,
                custom, node->declaration.vertex_register,
                node->declaration.pixel_register));
      }
      break;
    }
    case 4: {
      const char *name = node->reference.name;
      i32 depth = node->reference.alias_depth;
      for (i32 i = 0; i < depth; ++i) {
        name = ((ShaderCompilerDictionary *)this)->FindDefinition(name)->value;
      }
      u32 flags = node->reference.flags;
      PreInterpretor::Variable *definition =
          (PreInterpretor::Variable *)((Unk00698450Table *)this)
              ->Find(name, flags);
      bool uniform = (node->reference.flags >> 5) & 1;
      if (definition == NULL && uniform) {
        definition = (PreInterpretor::Variable *)((Unk00698450Table *)this)
                         ->FindFlagged(name);
      }
      if (definition != NULL) {
        ++definition->flag;
        const char *rendered = getDefineMarker(*definition);
        addSymbol(rendered, NULL, 0);
      }
      break;
    }
    case 5:
      output_suppressed = node->toggle.enabled == 0;
      break;
    case 6:
      if (out != NULL) {
        u32 flags = node->emit.flags;
        bool program = (flags >> 5) & 1;
        if (program) {
          printUniforms(out);
        } else if (flags == 0x2010) {
          printAttributes(out);
        } else if (flags == 0x3008) {
          printVaryings(out);
        } else if (flags == 0x2002) {
          Emit(out);
        } else if (flags == 0x1004) {
          EmitDefines(out);
        }
      }
      break;
    case 7:
      if (out != NULL) {
        out->AppendBytes(node->text.bytes, node->text.count);
      }
      break;
    }
    node = node->next;
  }
  active_output = saved_output;
}

extern const char g_str0086fb14[3] = "\r\n";
