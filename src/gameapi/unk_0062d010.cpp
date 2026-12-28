// gameapi/unk_0062d010.cpp: TU of unknown name, found by its header-static
// copies.

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "timer_unk.h"

struct SHADOWMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 1;
  u32 attrib20 : 3;
  u32 attrib23 : 9;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
  u16 w76; // 0x76
  u8 pad78[0x270 - 0x78];
  u32 flags270; // 0x270
};

numtl_s *NuMtlCreate3D(i32 count);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
void NuMtlUpdate(numtl_s *mtl);
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00964e54
i32 g_unk00964e54 = 1;
// GLOBAL: LEGOBATMAN 0x00acd7f4
SHADOWMTL_s *CharShadowMtl = 0;

// FUNCTION: LEGOBATMAN 0x0062d010
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x0062d030
void CharShadows_InitMaterial(variptr_u *buffer, variptr_u buffer_end) {
  buffer->addr = (buffer->addr + 3) & ~3;
  CharShadowMtl = (SHADOWMTL_s *)NuMtlCreate3D(1);
  CharShadowMtl->f54 = 1.0f;
  CharShadowMtl->f58 = 1.0f;
  CharShadowMtl->f5c = 1.0f;
  CharShadowMtl->attrib12 = 2;
  CharShadowMtl->z_mode = 1;
  CharShadowMtl->f70 = 0.999f;
  CharShadowMtl->filter_mode = 1;
  CharShadowMtl->attrib20 = 1;
  CharShadowMtl->w76 = 0xff;
  CharShadowMtl->attrib16 = 2;
  CharShadowMtl->tid = ((u16 (*)(char *, variptr_u *, variptr_u))NuTexRead)(
      "stuff\\gradient", buffer, buffer_end);
  CharShadowMtl->flags270 |= 0x100000;
  CharShadowMtl->flags270 |= 0x4000;
  NuMtlUpdate((numtl_s *)CharShadowMtl);
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct CHARACTER_SHADOW_RESET_SLOT { // size 0x14
  NUVEC position;                            // 0x00
  u16 x_rotation;                            // 0x0c
  u16 z_rotation;                            // 0x0e
  f32 opacity;                               // 0x10
} CHARACTER_SHADOW_RESET_SLOT;

// TCS layout, from saga-pc legoapi/characters/motion/charshadows.h
typedef struct CHARACTER_SHADOW_PACKET {  // size 0x64
  CHARACTER_SHADOW_RESET_SLOT shadows[5]; // 0x00
} CHARACTER_SHADOW_PACKET;

// from saga-pc legoapi/charshadows.cpp
// FUNCTION: LEGOBATMAN 0x0062d140
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
  packet->shadows[0].position.y = 2000000.0f;
  packet->shadows[1].position.y = 2000000.0f;
  packet->shadows[2].position.y = 2000000.0f;
  packet->shadows[3].position.y = 2000000.0f;
  packet->shadows[4].position.y = 2000000.0f;
}

struct Unk0062d160Data {
  u8 pad0[0x120];
  f32 shadow_radius; // 0x120
  u8 pad124[0x13c - 0x124];
  u32 flags; // 0x13c
  u8 pad140[0x174 - 0x140];
  i32 shadow_locators; // 0x174
  u8 pad178[0x1da - 0x178];
  u8 blob_shadow_alpha; // 0x1da
};
struct Unk0062d160Char {
  u8 pad0[4];
  u32 model_flags; // 0x04
  u8 pad8[0x24 - 8];
  Unk0062d160Data *game_character; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 collision_radius; // 0x30
};
struct Unk0062d160Model {
  u8 pad0[0x14];
  void *points_of_interest[20]; // 0x14
};
struct Unk0062d160Matrix {
  u8 pad0[0x30];
  nuvec_s translation; // 0x30
  u8 pad3c[4];
};
// view of GameObject_s (0x1648 bytes)
struct Unk0062d160Obj {
  u8 pad0[0x50];
  Unk0062d160Model *character_model; // 0x50
  Unk0062d160Char *character_data;   // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s position; // 0x80
  u8 pad8c[0xa8 - 0x8c];
  f32 origin_scale; // 0xa8
  u8 padac[0x1e0 - 0xac];
  f32 height; // 0x1e0
  u8 pad1e4[0x1fc - 0x1e4];
  u32 flags; // 0x1fc
  u8 pad200[0x21c - 0x200];
  f32 floor_height; // 0x21c
  u8 pad220[0x254 - 0x220];
  u8 use_model_origin; // 0x254
  u8 pad255[2];
  u8 dead; // 0x257
  u8 pad258[0x8c8 - 0x258];
  CHARACTER_SHADOW_PACKET shadows; // 0x8c8
  u8 pad92c[0x9db - 0x92c];
  i8 context; // 0x9db
  u8 pad9dc[0xb98 - 0x9dc];
  Unk0062d160Matrix locator_matrices[20]; // 0xb98
  u8 pad1098[0x130c - 0x1098];
  u8 flags_130c; // 0x130c
  u8 pad130d[0x1410 - 0x130d];
  u32 flags_1410; // 0x1410
  u8 pad1414[0x1450 - 0x1414];
  f32 floor_shadow_opacity; // 0x1450
  u8 pad1454[0x1554 - 0x1454];
  f32 shadow_opacity; // 0x1554
  f32 shadow_radius;  // 0x1558
  u8 pad155c[0x1594 - 0x155c];
  i32 shadow_joint_mask; // 0x1594
  u8 pad1598[0x15a2 - 0x1598];
  u16 floor_x_rotation; // 0x15a2
  u16 floor_z_rotation; // 0x15a4
  u8 pad15a6[0x15c1 - 0x15a6];
  u8 model_draw_result; // 0x15c1
  u8 pad15c2[0x1648 - 0x15c2];
};

// GLOBAL: LEGOBATMAN 0x00ab3648
extern i32 HIGHGAMEOBJECT;
// GLOBAL: LEGOBATMAN 0x00ab364c
extern struct GameObject_s *Obj;
// GLOBAL: LEGOBATMAN 0x0094176c
extern CHARCONTEXTINFO_s *CInfo;
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;
// GLOBAL: LEGOBATMAN 0x009e81c4
extern "C" f32 EShadY;
// GLOBAL: LEGOBATMAN 0x009f7a44
extern "C" nuvec_s ShadNorm;
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s LayerTypes[17];

struct GameObject_s;
extern "C" i32 EShadowInfo(void);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

// FUNCTION: LEGOBATMAN 0x0062d160
void FUN_0062d160(void) {
  Unk0062d160Obj *object = (Unk0062d160Obj *)Obj;
  nuvec_s position;
  for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    if ((object->flags & 1) == 0 || (object->flags & 0x1000) == 0 ||
        object->dead != 0 ||
        (object->character_data->model_flags & 0x10000) != 0 ||
        object->model_draw_result == 0 ||
        object->character_data->game_character->shadow_locators == 0 ||
        object->use_model_origin == 0 ||
        (CInfo[object->context].flags & 0x20000) != 0 ||
        object->shadow_opacity <= 0.0f)
      continue;
    object->shadow_joint_mask =
        object->character_data->game_character->shadow_locators;
    if (object->character_data->game_character->shadow_radius < 99.0f)
      object->shadow_radius =
          object->character_data->game_character->shadow_radius;
    else
      object->shadow_radius = object->character_data->collision_radius;
    CHARACTER_SHADOW_PACKET *packet = &object->shadows;
    i32 count = 0;
    for (i32 locator = 0; locator < 20; locator++) {
      if (count >= 5)
        break;
      if ((object->shadow_joint_mask & (1 << locator)) == 0 ||
          object->character_model->points_of_interest[locator] == 0)
        continue;
      CHARACTER_SHADOW_RESET_SLOT *slot = &object->shadows.shadows[count];
      nuvec_s *locator_position =
          &object->locator_matrices[locator].translation;
      slot->position.x = locator_position->x;
      slot->position.z = locator_position->z;
      if ((object->flags & 0x10) != 0) {
        slot->position.y = object->floor_height;
        slot->x_rotation = 0;
        slot->z_rotation = 0;
        slot->opacity = 1.0f;
      } else {
        position = *locator_position;
        f32 height =
            GameShadow((GameObject_s *)object, &position, g_unk009ca98c, -1);
        slot->position.y = height;
        if (height != 2000000.0) {
          i32 layer = EShadowInfo();
          f32 extended_height = EShadY;
          if (extended_height != 2000000.0 && (u32)layer <= 16 &&
              (LayerTypes[layer].flags & 1) != 0) {
            if (height < extended_height ||
                locator_position->y + (f64)0.075f < height) {
              slot->position.y = 2000000.0f;
              height = 2000000.0f;
            }
          }
          if (height != 2000000.0) {
            slot->opacity = ShadNorm.y;
            FindAnglesZX(&ShadNorm, &slot->x_rotation, &slot->z_rotation);
          }
        }
      }
      count++;
    }
    for (; count < 5; count++)
      packet->shadows[count].position.y = 2000000.0f;
  }
}
extern i32 g_unk009604ec, g_unk009604f0, g_unk009604f4;

struct Unk42e480;
f32 FUN_0042e480(Unk42e480 *o);
void FUN_007328a0(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);

// FUNCTION: LEGOBATMAN 0x0062d440
void FUN_0062d440(void) {
  if (g_unk00964e54 == 0 || g_PCSettings.f45c == 2)
    return;
  Unk0062d160Obj *object = (Unk0062d160Obj *)Obj;
  nuvec_s position;
  for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    if ((object->flags & 1) == 0 || (object->flags & 0x1000) == 0 ||
        object->dead != 0)
      continue;
    if ((object->flags_130c & 0x20) != 0 &&
        (CInfo[object->context].flags & 0x40000) == 0)
      continue;
    if ((object->character_data->model_flags & 0x10000) != 0 ||
        !(object->shadow_opacity > 0.0f) || object->use_model_origin == 0 ||
        object->shadow_joint_mask == 0 ||
        (object->flags_1410 & 0x40000000) != 0 ||
        (CInfo[object->context].flags & 0x20000) != 0)
      continue;
    i32 level_alpha;
    if (object->character_data->game_character->blob_shadow_alpha < 255)
      level_alpha = object->character_data->game_character->blob_shadow_alpha;
    else
      level_alpha = *(u8 *)(*(char **)((char *)WORLD + 0x12c) + 0xa9);
    if (level_alpha <= 0)
      continue;
    f32 radius = object->shadow_radius;
    if (!(radius > 0.0f))
      continue;
    f32 alpha = (f32)level_alpha * object->shadow_opacity;
    radius *= object->origin_scale;
    radius *= FUN_0042e480((Unk42e480 *)object);
    if (object->context != -1 &&
        (object->context == g_unk009604ec || object->context == g_unk009604f0 ||
         object->context == g_unk009604f4) &&
        (object->character_data->game_character->flags & 0x80000) == 0 &&
        object->floor_height != 2000000.0 &&
        object->floor_shadow_opacity > 0.0f) {
      position.x = object->position.x;
      position.y = object->floor_height + 0.005f;
      position.z = object->position.z;
      FUN_007328a0((nuvec_s *)&position.x, radius * 1.5,
                   (i32)(object->floor_shadow_opacity * alpha),
                   object->floor_x_rotation, 0, object->floor_z_rotation);
    } else {
      CHARACTER_SHADOW_RESET_SLOT *slot = object->shadows.shadows;
      i32 count = 0;
      for (i32 locator = 0; locator < 20; locator++) {
        if (count >= 5)
          break;
        if ((object->shadow_joint_mask & (1 << locator)) == 0 ||
            object->character_model->points_of_interest[locator] == 0)
          continue;
        if (slot->position.y != 2000000.0 && slot->opacity > 0.0f) {
          f32 margin = object->height / (f64)0.21f * (f64)0.025f;
          if (slot->position.y <=
              margin + object->locator_matrices[locator].translation.y) {
            position.x = slot->position.x;
            position.y = slot->position.y + 0.005f;
            position.z = slot->position.z;
            FUN_007328a0((nuvec_s *)&position.x, radius,
                         (i32)(slot->opacity * alpha), slot->x_rotation, 0,
                         slot->z_rotation);
          }
        }
        count++;
        slot++;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0062d7b0
void Unk_0062d7b0(char *unused) {}
