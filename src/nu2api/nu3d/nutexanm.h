// nu2api/nu3d/nutexanm.h: texture animations and the environments that run
// their programs. Layouts follow ref/saga-pc nu2api/nu3d/nutexanm.h.

#pragma once

#include "../nu2api_types.h"

struct numtl_s;

typedef struct PC_TEXTURE_ANIM_ENV { // size 0xec
  void *program;                     // 0x00
  i32 instruction_index;             // 0x04
  i32 loop_counts[16];               // 0x08
  i32 loop_starts[16];               // 0x48
  i32 loop_depth;                    // 0x88
  i32 return_stack[16];              // 0x8c
  i32 call_depth;                    // 0xcc
  i32 wait_base;                     // 0xd0
  i32 wait_random;                   // 0xd4
  i32 wait_remaining;                // 0xd8
  struct numtl_s *material;          // 0xdc
  u16 *texture_ids;                  // 0xe0
  i32 texture_index;                 // 0xe4
  u32 flags;                         // 0xe8
} PC_TEXTURE_ANIM_ENV;

struct TEXTURE_ANIMATION {          // size 0x20
  TEXTURE_ANIMATION *next;          // 0x00
  TEXTURE_ANIMATION *previous;      // 0x04
  u16 *texture_ids;                 // 0x08
  i16 texture_count;                // 0x0c
  u8 flags;                         // 0x0e
  u8 reserved_0f;                   // 0x0f
  struct numtl_s *material;         // 0x10
  PC_TEXTURE_ANIM_ENV *environment; // 0x14
  char *name;                       // 0x18
  char *program_name;               // 0x1c
};

void _NuTexAnimEnvDestroy(PC_TEXTURE_ANIM_ENV *environment);
void NuTexAnimEnvProc(PC_TEXTURE_ANIM_ENV *environment);
