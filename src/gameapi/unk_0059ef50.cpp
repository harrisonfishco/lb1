// gameapi/unk_0059ef50.cpp: cut out of gameapi/gamepads_unk.cpp.

#include "../batman/leveldata_unk.h"
#include "../nu2api/gamelib/socksys_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nurand.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_unk.h"
#include "../nu2api/numusic/sfx_id.h"
#include "../nu2api/nusound/nusound_api.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gamepads_unk.h"
#include "streamstate_unk.h"
#include "timer_unk.h"
#include <string.h>

extern VARIPTR superbuffer_end;

extern VARIPTR permbuffer_end;

extern VARIPTR permbuffer_base;

extern VARIPTR permbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern VARIPTR characterbuffer_base;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;
extern i32 CHARACTERBUFFERSIZE;

extern VARIPTR permbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a95898
extern i32 permbuffer_size;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;

extern VARIPTR superbuffer_ptr;
extern VARIPTR superbuffer_base;
struct LEVELSFXENTRY_s {
  nuvec_s position; // 0x00
  i16 id;           // 0x0c
  u8 references;    // 0x0e
  u8 pad0f;
};

typedef struct WORLDINFO_s {
  u8 pad0[0x100];
  variptr_u buffer_start; // 0x100
  variptr_u buffer_ptr;   // 0x104
  variptr_u buffer_end;   // 0x108
  u8 pad10c[0x12c - 0x10c];
  LEVELDATA_s *current_level; // 0x12c
  u8 pad130[0x29cc - 0x130];
  struct SOCKSYS_s *sock_sys; // 0x29cc
  u8 pad29d0[0x4824 - 0x29d0];
  LEVELSFXENTRY_s level_sfx[64]; // 0x4824
  i32 level_sfx_count;           // 0x4c24
  u8 pad4c28[0x51ec - 0x4c28];
  struct TECHNO_s *technos; // 0x51ec
  i32 ntechnos;             // 0x51f0
  u8 pad51f4[0x53c8 - 0x51f4];
} WORLDINFO;
// GLOBAL: LEGOBATMAN 0x00ab39e8
extern WORLDINFO_s WorldInfo[2];
extern VARIPTR editbuffer_end;
extern i32 EDITBUFFERENDSIZE;

struct UnkCharSysView {
  char pad0[0xc];
  i32 f0c;
  i32 f10;
  char pad14[0x14];
  i32 f28;
  i32 f2c;
  i32 f30;
};
extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;

struct APICHARSYS_s;
// GLOBAL: LEGOBATMAN 0x00a94740
extern APICHARSYS_s *apicharsys;

struct GruntCharacterData_s;

typedef struct GameObject_s {
  unsigned char pad0[0x54];
  GruntCharacterData_s *character; // 0x54
  unsigned char pad58[0x80 - 0x58];
  nuvec_s pos80; // 0x80
  unsigned char pad8c[0x19c - 0x8c];
  nuvec_s lower_position; // 0x19c
  unsigned char pad1a8[0x1fc - 0x1a8];
  u8 flags_low; // 0x1fc
  unsigned char pad1fd[0x252 - 0x1fd];
  u8 is_underwater;    // 0x252
  u8 intersects_water; // 0x253
  u8 b254;             // 0x254
  unsigned char pad255[0x257 - 0x255];
  u8 b257; // 0x257
  unsigned char pad258[0x871 - 0x258];
  char sock_id; // 0x871
  unsigned char pad872[0x896 - 0x872];
  u16 yrot; // 0x896
  unsigned char pad898[0x9db - 0x898];
  char b9db; // 0x9db
  unsigned char pad9dc[0x112c - 0x9dc];
  GAMEPAD_s *pad_gamepad; // 0x112c
  unsigned char pad1130[0x140c - 0x1130];
  u32 flags140c; // 0x140c
  unsigned char pad1410[0x1414 - 0x1410];
  u32 flags1414; // 0x1414
} GameObject_s;

struct GruntGameCharacter_s {
  u8 pad0[0x13c];
  u32 flags13c; // 0x13c
  u8 pad140[0x14c - 0x140];
  u32 flags14c; // 0x14c
  u8 pad150[0x1a0 - 0x150];
  i16 sfx_die;    // 0x1a0
  i16 sfx_hurt;   // 0x1a2
  i16 sfx_doomed; // 0x1a4
  i16 sfx_grunt;  // 0x1a6
  u8 pad1a8[0x1ba - 0x1a8];
  i16 s1ba; // 0x1ba, PlayLandSfx: per-character land sfx ids (-1 = none)
  i16 s1bc; // 0x1bc
  i16 s1be; // 0x1be
  i16 s1c0; // 0x1c0
};

struct GruntCharacterData_s {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  GruntGameCharacter_s *game_character; // 0x24
};

typedef struct TECHNO_s {
  u8 pad0[0x83];
  u8 target_mode; // 0x83
  u8 pad84[0xb8 - 0x84];
  GameObject_s *controlled_object; // 0xb8
  u8 padbc[0xcc - 0xbc];
} TECHNO;
// GLOBAL: LEGOBATMAN 0x00a958a4
extern variptr_u permbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958a8
extern variptr_u permbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958b8
extern VARIPTR characterbuffer_base;
// GLOBAL: LEGOBATMAN 0x00a958bc
extern variptr_u characterbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958c0
extern variptr_u characterbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958d0
extern VARIPTR superbuffer_base;
// GLOBAL: LEGOBATMAN 0x00a958d4
extern VARIPTR superbuffer_ptr;
// GLOBAL: LEGOBATMAN 0x00a958d8
extern VARIPTR superbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958dc
extern VARIPTR editbuffer_end;
// GLOBAL: LEGOBATMAN 0x00a958e0
extern i32 EDITBUFFERENDSIZE;
// GLOBAL: LEGOBATMAN 0x00a958a4
variptr_u permbuffer_ptr = {0};
// GLOBAL: LEGOBATMAN 0x00a958a8
variptr_u permbuffer_end = {0};
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958ac
nugscn_s *things_scene = 0;
struct nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a958b4
nugscn_s *g_unk00a958b4 = 0;
// GLOBAL: LEGOBATMAN 0x00a958b8
VARIPTR characterbuffer_base = {0};
// GLOBAL: LEGOBATMAN 0x00a958bc
variptr_u characterbuffer_ptr = {0};
// GLOBAL: LEGOBATMAN 0x00a958c0
variptr_u characterbuffer_end = {0};
// GLOBAL: LEGOBATMAN 0x00a958d0
VARIPTR superbuffer_base = {0};
// GLOBAL: LEGOBATMAN 0x00a958d4
VARIPTR superbuffer_ptr = {0};
// GLOBAL: LEGOBATMAN 0x00a958d8
VARIPTR superbuffer_end = {0};
// GLOBAL: LEGOBATMAN 0x00a958dc
VARIPTR editbuffer_end = {0};
// GLOBAL: LEGOBATMAN 0x00a958e0
i32 EDITBUFFERENDSIZE = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0059ef50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x0059ef70
u32 FUN_0059ef70(void) {
  return (*(u32 *)&characterbuffer_end) - (*(u32 *)&characterbuffer_base);
}

// FUNCTION: LEGOBATMAN 0x0059ef80
i32 FUN_0059ef80(void) { return CHARACTERBUFFERSIZE; }

// from saga-pc legoapi/buffers.cpp
// FUNCTION: LEGOBATMAN 0x0059ef90
void StartPerm(void) {
  permbuffer_ptr.addr = permbuffer_base.addr;
  permbuffer_end.addr = superbuffer_end.addr;
}

// FUNCTION: LEGOBATMAN 0x0059efb0
void EndPerm(void) {
  u32 aligned = (permbuffer_ptr.addr + 3U) & ~3U;
  u32 world_start;
  u32 world_mid;

  permbuffer_end.addr = aligned;
  permbuffer_size = (i32)(aligned - permbuffer_base.addr);

  characterbuffer_ptr.addr = aligned;
  characterbuffer_base.addr = aligned;
  world_start = aligned + (u32)CHARACTERBUFFERSIZE;
  characterbuffer_end.addr = world_start;
  superbuffer_ptr.addr = world_start;
  superbuffer_base.addr = world_start;

  world_mid = world_start + ((superbuffer_end.addr - world_start) >> 1);
  WorldInfo[0].buffer_ptr.addr = world_start;
  WorldInfo[0].buffer_start.addr = world_start;
  WorldInfo[0].buffer_end.addr = world_mid;
  WorldInfo[1].buffer_ptr.addr = world_mid;
  WorldInfo[1].buffer_start.addr = world_mid;
  WorldInfo[1].buffer_end.addr = superbuffer_end.addr;
  editbuffer_end.addr = superbuffer_end.addr - (u32)EDITBUFFERENDSIZE;
}

// FUNCTION: LEGOBATMAN 0x0059f030
void SetupWorldBuffers(i32 size, i32 mode) {
  if (size <= 0x100000) {
    size = 0x100000;
  }
  u32 end = size + (*(u32 *)&characterbuffer_base);
  (*(u32 *)&characterbuffer_end) = end;
  WorldInfo[0].buffer_start.addr = end;
  WorldInfo[0].buffer_ptr.addr = end;
  if (mode == 1) {
    WorldInfo[1].buffer_ptr.addr = WorldInfo[1].buffer_start.addr =
        WorldInfo[0].buffer_end.addr = WorldInfo[1].buffer_end.addr;
  } else {
    WorldInfo[1].buffer_ptr.addr = WorldInfo[1].buffer_start.addr =
        WorldInfo[0].buffer_end.addr =
            ((WorldInfo[1].buffer_end.addr - end) >> 1) + end;
  }
}

// FUNCTION: LEGOBATMAN 0x0059f0a0
i32 FUN_0059f0a0(i32 force) {
  if (force == 0 && g_unk009629c4 != -1 && g_unk009629c4 == g_unk00aca34c) {
    return 0;
  }
  i32 size = CHARACTERBUFFERSIZE;
  u32 base = (*(u32 *)&characterbuffer_base);
  (*(u32 *)&characterbuffer_ptr) = base;
  if (size <= 0x100000) {
    size = 0x100000;
  }
  u32 end = size + base;
  u32 mid = ((WorldInfo[1].buffer_end.addr - end) >> 1) + end;
  (*(u32 *)&characterbuffer_end) = end;
  WorldInfo[0].buffer_start.addr = end;
  WorldInfo[0].buffer_ptr.addr = end;
  WorldInfo[0].buffer_end.addr = mid;
  WorldInfo[1].buffer_start.addr = mid;
  WorldInfo[1].buffer_ptr.addr = mid;
  memset((void *)base, 0, end - base);
  ((UnkCharSysView *)apicharsys)->f10 = ((UnkCharSysView *)apicharsys)->f0c;
  ((UnkCharSysView *)apicharsys)->f30 = ((UnkCharSysView *)apicharsys)->f28;
  ((UnkCharSysView *)apicharsys)->f2c = ((UnkCharSysView *)apicharsys)->f30;
  return 1;
}
