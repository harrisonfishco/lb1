// gameapi/unk_0062d010.cpp: TU of unknown name, found by its header-static
// copies.

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec_api.h"
#include "charshadows_unk.h"
#include "emptystring_unk.h"
#include "fadesys_unk.h"
#include "gameapi_types.h"
#include "gamemsg_unk.h"
#include "gameobject_unk.h"
#include "shadowmtl_unk.h"
#include "timer_unk.h"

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
// from saga-pc legoapi/charshadows.cpp
// FUNCTION: LEGOBATMAN 0x0062d140
void CharShadows_Reset(CHARACTER_SHADOW_PACKET *packet) {
  packet->shadows[0].position.y = 2000000.0f;
  packet->shadows[1].position.y = 2000000.0f;
  packet->shadows[2].position.y = 2000000.0f;
  packet->shadows[3].position.y = 2000000.0f;
  packet->shadows[4].position.y = 2000000.0f;
}

struct Unk0062d160Matrix {
  u8 pad0[0x30];
  nuvec_s translation; // 0x30
  u8 pad3c[4];
};
// view of GameObject_s (0x1648 bytes)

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
  GameObject_s *object = (GameObject_s *)Obj;
  nuvec_s position;
  for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->b257 != 0 || (object->p54->model_flags & 0x10000) != 0 ||
        object->b15c1 == 0 ||
        object->p54->game_character->shadow_locators == 0 ||
        object->b254 == 0 ||
        (CInfo[object->character_context].flags & 0x20000) != 0 ||
        object->shadow_opacity <= 0.0f)
      continue;
    object->shadow_joint_mask = object->p54->game_character->shadow_locators;
    if (object->p54->game_character->blobshadow_size < 99.0f)
      object->shadow_radius = object->p54->game_character->blobshadow_size;
    else
      object->shadow_radius = object->p54->collision_radius;
    CHARACTER_SHADOW_PACKET *packet = &object->shadows;
    i32 count = 0;
    for (i32 locator = 0; locator < 20; locator++) {
      if (count >= 5)
        break;
      if ((object->shadow_joint_mask & (1 << locator)) == 0 ||
          object->p50->points_of_interest[locator] == 0)
        continue;
      CHARACTER_SHADOW_RESET_SLOT *slot = &object->shadows.shadows[count];
      nuvec_s *locator_position =
          (nuvec_s *)&object->locator_matrices[locator].m30;
      slot->position.x = locator_position->x;
      slot->position.z = locator_position->z;
      if ((object->flags1fc & 0x10) != 0) {
        slot->position.y = object->f21c;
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
  GameObject_s *object = (GameObject_s *)Obj;
  nuvec_s position;
  for (i32 index = 0; index < HIGHGAMEOBJECT; index++, object++) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0 ||
        object->b257 != 0)
      continue;
    if ((object->b130c & 0x20) != 0 &&
        (CInfo[object->character_context].flags & 0x40000) == 0)
      continue;
    if ((object->p54->model_flags & 0x10000) != 0 ||
        !(object->shadow_opacity > 0.0f) || object->b254 == 0 ||
        object->shadow_joint_mask == 0 ||
        (object->flags1410 & 0x40000000) != 0 ||
        (CInfo[object->character_context].flags & 0x20000) != 0)
      continue;
    i32 level_alpha;
    if (object->p54->game_character->blobshadow_alpha < 255)
      level_alpha = object->p54->game_character->blobshadow_alpha;
    else
      level_alpha = *(u8 *)(*(char **)((char *)WORLD + 0x12c) + 0xa9);
    if (level_alpha <= 0)
      continue;
    f32 radius = object->shadow_radius;
    if (!(radius > 0.0f))
      continue;
    f32 alpha = (f32)level_alpha * object->shadow_opacity;
    radius *= object->scale;
    radius *= FUN_0042e480((Unk42e480 *)object);
    if (object->character_context != -1 &&
        (object->character_context == g_unk009604ec ||
         object->character_context == g_unk009604f0 ||
         object->character_context == g_unk009604f4) &&
        (object->p54->game_character->flags13c & 0x80000) == 0 &&
        object->f21c != 2000000.0 && object->surface_normal.y > 0.0f) {
      position.x = object->collision_position.x;
      position.y = object->f21c + 0.005f;
      position.z = object->collision_position.z;
      FUN_007328a0((nuvec_s *)&position.x, radius * 1.5,
                   (i32)(object->surface_normal.y * alpha),
                   object->surface_pitch, 0, object->surface_roll);
    } else {
      CHARACTER_SHADOW_RESET_SLOT *slot = object->shadows.shadows;
      i32 count = 0;
      for (i32 locator = 0; locator < 20; locator++) {
        if (count >= 5)
          break;
        if ((object->shadow_joint_mask & (1 << locator)) == 0 ||
            object->p50->points_of_interest[locator] == 0)
          continue;
        if (slot->position.y != 2000000.0 && slot->opacity > 0.0f) {
          f32 margin = object->height / (f64)0.21f * (f64)0.025f;
          if (slot->position.y <=
              margin + object->locator_matrices[locator].m31) {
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
