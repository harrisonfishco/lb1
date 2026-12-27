#pragma once
// The shader builder and its preprocessor, shared by the nu3d shader builder
// translation units.

#include "shader_alloc_unk.h"

class ShaderMtlDescFilter;
struct nushadermtldesc_s;
struct ShaderParserNode;

struct PreInterpretorEntry { // size 0x14
  u8 flag;
  char pad1[0xf];
  i32 value;
  PreInterpretorEntry() : flag(0), value(0) {}
};

class PreInterpretor { // size 0xa94
public:
  struct Variable { // size 0x24
    i32 type;
    i32 index;
    i32 id;
    const char *name;
    i32 semantic;                // 0x10
    const char *custom_semantic; // 0x14
    i32 vertex_register;         // 0x18
    i32 pixel_register;          // 0x1c
    i32 flag;                    // 0x20
    const char *getSemanticString() const;
  };

  PreInterpretor(VirtualStackAllocator &alloc, i32 lang);
  ~PreInterpretor();
  const char *getDefineMarker(const Variable &v);
  void addSymbol(const char *name, const char *value, bool constant);
  void SetTypeArgs(i32 new_profile, i32 major, i32 minor);
  void FUN_00697f00(const char *name, i32 value);
  i32 FUN_00697f40(const char *name);
  void FUN_00697fb0(ShaderCompilerBufferAllocator *out);
  void Emit(ShaderCompilerBufferAllocator *out);
  void EmitDefines(ShaderCompilerBufferAllocator *out);
  void printUniforms(ShaderCompilerBufferAllocator *out);
  void printAttributes(ShaderCompilerBufferAllocator *out);
  void printVaryings(ShaderCompilerBufferAllocator *out);
  void Expand(ShaderParserNode *node, ShaderCompilerBufferAllocator *out);

  char pad0[0x578];
  i32 macro_count;                // 0x578
  Variable *vars[0x104];          // 0x57c
  i32 count;                      // 0x98c
  PreInterpretorEntry entries[8]; // 0x990
  i32 entry_count;                // 0xa30
  VirtualStackAllocator pool_a;   // 0xa34
  VirtualStackAllocator pool_b;   // 0xa44
  u8 fa54;
  u8 output_suppressed; // 0xa55
  u8 fa56;
  u8 emit_semantics;                            // 0xa57
  u8 emit_registers;                            // 0xa58
  u8 emit_centroid;                             // 0xa59
  const char *register_format;                  // 0xa5c
  u8 force_mode;                                // 0xa60
  i32 profile;                                  // 0xa64, shader model
  i32 language;                                 // 0xa68
  i32 output_stage;                             // 0xa6c
  i32 texcoord_count;                           // 0xa70
  i32 color_count;                              // 0xa74
  const char *profile_name;                     // 0xa78
  ShaderCompilerBufferAllocator marker;         // 0xa7c
  ShaderCompilerBufferAllocator *active_output; // 0xa8c
  i32 unk_a90;
};

// RTTI vtable 0x86f83c.
class ShaderBuilderGen { // size 0xcc0
public:
  ShaderBuilderGen(VirtualStackAllocator &alloc, i32 lang);
  virtual ~ShaderBuilderGen();
  virtual void SetIncludeDirectories(const char *dirs);
  virtual void SetSaveDirectory(const char *dir);
  virtual void SetProfile(i32 profile, i32 major, i32 minor);
  virtual void SetForceMode(char force);
  // MSVC lays overloaded virtuals out in reverse: desc is slot 5, filter 6.
  virtual void buildHeader(const ShaderMtlDescFilter *filter,
                           PreInterpretor &interp);
  virtual void buildHeader(const nushadermtldesc_s *desc,
                           PreInterpretor &interp);

  ShaderBuilderGen *ScalarDelete(u32 flags);
  ShaderParserNode *
  loadShaderGraphFromString(const char *src, i32 len,
                            ShaderCompilerBufferAllocator *buf, i32 off,
                            VirtualStackAllocator *memory);
  void buildShaderCode(const ShaderMtlDescFilter *filter,
                       ShaderCompilerBufferAllocator *vertex,
                       ShaderCompilerBufferAllocator *pixel);
  void printFile(char *suffix, const char *name, const char *data, i32 size);
  bool compileInto(const char *src, i32 len);
  ShaderParserNode *ParseFile(const char *filename,
                              ShaderCompilerBufferAllocator *input, i32 offset,
                              VirtualStackAllocator *memory);
  bool LoadFile(const char *name);
  void FUN_006949c0(const char *name, i32 value);

  char save_dir[0x100];                        // 0x4
  char include_directories[0x100];             // 0x104
  i32 f204;                                    // 0x204
  ShaderParserNode *parsed_source;             // 0x208
  PreInterpretor interp;                       // 0x20c
  ShaderCompilerBufferAllocator source_buffer; // 0xca0
  VirtualStackAllocator parser_memory;         // 0xcb0
};
