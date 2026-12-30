// gameapi/unk_0059ef50.cpp: cut out of gameapi/gamepads_unk.cpp.

#include "../batman/leveldata_unk.h"
#include "../batman/worldinfo_type_unk.h"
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
#include "apichar_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamecamera_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gruntsfx_unk.h"
#include "streamstate_unk.h"
#include "techno_unk.h"
#include "timer_unk.h"
#include <string.h>

extern VARIPTR superbuffer_end;

extern VARIPTR permbuffer_end;

extern VARIPTR permbuffer_base;

extern VARIPTR permbuffer_ptr;
extern VARIPTR characterbuffer_base;
extern variptr_u characterbuffer_end;
extern i32 CHARACTERBUFFERSIZE;

extern VARIPTR permbuffer_ptr;
extern i32 permbuffer_size;
extern variptr_u characterbuffer_ptr;

extern VARIPTR superbuffer_ptr;
extern VARIPTR superbuffer_base;

typedef struct WORLDINFO_s WORLDINFO;
extern WORLDINFO_s WorldInfo[2];
extern VARIPTR editbuffer_end;
extern i32 EDITBUFFERENDSIZE;

extern i32 g_unk009629c4;
extern i32 g_unk00aca34c;

extern variptr_u permbuffer_ptr;
extern variptr_u permbuffer_end;
extern VARIPTR characterbuffer_base;
extern variptr_u characterbuffer_ptr;
extern variptr_u characterbuffer_end;
extern VARIPTR superbuffer_base;
extern VARIPTR superbuffer_ptr;
extern VARIPTR superbuffer_end;
extern VARIPTR editbuffer_end;
extern i32 EDITBUFFERENDSIZE;
variptr_u permbuffer_ptr = {0};
variptr_u permbuffer_end = {0};
struct nugscn_s;
nugscn_s *things_scene = 0;
struct nugscn_s;
nugscn_s *g_unk00a958b4 = 0;
VARIPTR characterbuffer_base = {0};
variptr_u characterbuffer_ptr = {0};
variptr_u characterbuffer_end = {0};
VARIPTR superbuffer_base = {0};
VARIPTR superbuffer_ptr = {0};
VARIPTR superbuffer_end = {0};
VARIPTR editbuffer_end = {0};
i32 EDITBUFFERENDSIZE = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

u32 FUN_0059ef70(void) {
  return (*(u32 *)&characterbuffer_end) - (*(u32 *)&characterbuffer_base);
}

i32 FUN_0059ef80(void) { return CHARACTERBUFFERSIZE; }

// from saga-pc legoapi/buffers.cpp
void StartPerm(void) {
  permbuffer_ptr.addr = permbuffer_base.addr;
  permbuffer_end.addr = superbuffer_end.addr;
}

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
  apicharsys->loaded_model_count = apicharsys->permanent_model_count;
  apicharsys->i30 = apicharsys->i28;
  apicharsys->i2c = apicharsys->i30;
  return 1;
}
