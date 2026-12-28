// gameapi/unk_00638f70.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gamecamera_unk.h"
#include "timer_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x00638f70
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);

struct CHARPLATFORM_s {
  nuhspecial_s special; // 0x00
  i16 object_id;        // 0x0c
  i16 platform_id;      // 0x0e
  GameObject_s *object; // 0x10
};

struct CHARPLATFORMSYS_s {
  nugscn_s *scene; // 0x00
  i32 platform_count;
  CHARPLATFORM_s platforms[1];
};

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 CharIDFromName(char *name);
void NuFParDestroy(NUFPAR *parser);

// from saga legoapi/characters/core/charplatforms.cpp
// FUNCTION: LEGOBATMAN 0x00638f90
void CharPlatforms_Configure(WORLDINFO_s *world, char *config) {
  world->char_platform_sys = NULL;
  if (world->scn140 == NULL)
    return;

  NUFPAR *parser = NuFParCreateMem("CharPlatforms", config, 0xffff);
  if (parser == NULL)
    return;

  world->buf104.addr = (world->buf104.addr + 3) & ~3;
  CHARPLATFORMSYS_s *system = (CHARPLATFORMSYS_s *)world->buf104.void_ptr;
  world->char_platform_sys = system;
  system->scene = world->scn140;
  world->char_platform_sys->platform_count = 0;

  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) == 0)
      break;
    if (NuStrICmp(parser->word_buf, "char_platform") != 0 ||
        NuFParGetWord(parser) == 0)
      continue;

    system = world->char_platform_sys;
    CHARPLATFORM_s *platform = &system->platforms[system->platform_count];
    platform->object_id = CharIDFromName(parser->word_buf);
    if (platform->object_id == -1 || NuFParGetWord(parser) == 0)
      continue;
    if (NuSpecialFind(world->scn140, &platform->special, parser->word_buf, 1) ==
        0)
      continue;

    platform->platform_id = -1;
    platform->object = NULL;
    world->char_platform_sys->platform_count++;
  }

  NuFParDestroy(parser);
  if (world->char_platform_sys->platform_count > 0) {
    world->buf104.addr = (world->buf104.addr + sizeof(CHARPLATFORMSYS_s) +
                          (world->char_platform_sys->platform_count - 1) *
                              sizeof(CHARPLATFORM_s) +
                          3) &
                         ~3;
  } else {
    world->char_platform_sys = NULL;
  }
}

struct CharPlatformEntry {
  u8 pad00[2];
  i16 plat_id;
  GameObject_s *object;
  u8 pad08[0x0c];
};

struct CharPlatformSys {
  u8 pad00[4];
  i32 count;
  u8 pad08[0x0c];
  CharPlatformEntry entries[1];
};

struct Unk639100Obj {
  char pad0[0x1fc];
  u32 flags;
  char pad200[0x15bc - 0x200];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};
struct Unk639100Entry {
  char pad0[0xc];
  i16 id;
  i16 plat;
  GameObject_s *object;
};
struct Unk639100Sys {
  char pad0[4];
  i32 count;
  Unk639100Entry entries[1];
};
extern i32 HIGHGAMEOBJECT;
extern "C" i32 FindPlatInst(i32 instance);
extern i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" void NuSpecialSetVisibility(void *special_ptr, i32 visible);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);

// FUNCTION: LEGOBATMAN 0x00639100
void FUN_00639100(Unk639100Sys *sys) {
  if (sys != 0) {
    Unk639100Obj *o = (Unk639100Obj *)Obj;
    for (i32 i = 0; i < HIGHGAMEOBJECT; i++, o++) {
      if ((o->flags & 1) != 0) {
        o->plat = -1;
      }
    }
    i32 i = 0;
    if (i < sys->count) {
      Unk639100Entry *e = sys->entries;
      do {
        NuSpecialSetVisibility(e, 0);
        e->plat = (i16)FindPlatInst(NuSpecialGetInstanceix((nuhspecial_s *)e));
        e->object = 0;
        if (e->plat != -1) {
          GameObject_s *g = FindGameObject(e->id, 0, 0, 0, 1);
          if (g != 0) {
            *(i16 *)((char *)g + 0x15bc) = e->plat;
            e->object = g;
          }
        }
        i++;
        e++;
      } while (i < sys->count);
    }
  }
}

struct Unk6391b0Obj {
  char pad0[0x50];
  char *p50;
  char *p54;
  char pad58[0xb8 - 0x58];
  f32 mtx[16];
  char padf8[0x1fc - 0xf8];
  u32 flags;
  char pad200[0x257 - 0x200];
  char b257;
  char pad258[0x1310 - 0x258];
  u32 f1310;
  char pad1314[0x15bc - 0x1314];
  i16 plat;
  char pad15be[0x1648 - 0x15be];
};

extern numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
extern void NuSpecialUpdate(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x006391b0
void FUN_006391b0(Unk639100Sys *sys) {
  if (sys == 0) {
    return;
  }
  for (i32 i = 0; i < sys->count; i++) {
    Unk639100Entry *e = &sys->entries[i];
    if (e->id == -1) {
      continue;
    }
    i32 vis = 0;
    Unk6391b0Obj *o = (Unk6391b0Obj *)Obj;
    for (i32 j = 0; j < HIGHGAMEOBJECT; j++, o++) {
      if ((o->flags & 1) && (o->flags & 0x1000) && o->b257 == 0 &&
          o->plat == e->plat) {
        numtx_s *m = NuSpecialGetDrawMtx((nuhspecial_s *)e);
        if (m != 0) {
          f32 *src;
          if ((o->f1310 & 0x20) &&
              *(char *)(*(char **)(o->p54 + 0x24) + 0x222) != -1 &&
              *(i32 *)(o->p50 +
                       *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 4 +
                       0x14) != 0) {
            src = (f32 *)((char *)o + 0xb98 +
                          *(char *)(*(char **)(o->p54 + 0x24) + 0x222) * 64);
          } else {
            src = o->mtx;
          }
          *m = *(numtx_s *)src;
          f32 t = GameTimer.time_elapsed + GameTimer.time_elapsed;
          if (t < 1.0f) {
            m->m31 = m->m31 - (1.0f - t);
          }
          NuSpecialUpdate((nuhspecial_s *)e);
        }
        vis = 1;
        break;
      }
    }
    NuSpecialSetVisibility(e, vis);
  }
}

// FUNCTION: LEGOBATMAN 0x006392e0
GameObject_s *CharPlatform_FindObjFromPlatID(CharPlatformSys *sys,
                                             i32 plat_id) {
  if (sys == 0) {
    return 0;
  }
  for (i32 i = 0; i < sys->count; i++) {
    if (sys->entries[i].object != 0 && sys->entries[i].plat_id == plat_id) {
      return sys->entries[i].object;
    }
  }
  return 0;
}
