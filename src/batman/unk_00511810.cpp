// batman/unk_00511810.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include <stddef.h>

#include "../gameapi/gameobject_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"

struct AIPATH_s;

// FUNCTION: LEGOBATMAN 0x00511810
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// AI locator: only the fields used here.
struct Unk00511870Locator {
  u8 pad0[0x10];
  nuvec_s position; // 0x10
  u8 pad1c[0x20 - 0x1c];
  u8 path_info[1]; // 0x20
};

extern GameObject_s *Player[8];
extern GameObject_s *player;
// GLOBAL: LEGOBATMAN 0x009cf568
static Unk00511870Locator *g_unk009cf568;

struct AILOCATOR_s *AIPathFindLocator(AISYS_s *sys, char *name);

// FUNCTION: LEGOBATMAN 0x00511840
void fairgroundBad_a_Init(WORLDINFO_s *world) {
  g_unk009cf568 =
      (Unk00511870Locator *)AIPathFindLocator(world->aisys, "Split_Party");
}

f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
// Called here with a sixth argument the definition does not take.
void AISysGetPathPos2(AISYS_s *system, nuvec_s *position,
                      struct AIPATHINFO_s *info, nuvec_s *path_position,
                      AIPATH_s *path, i32 a);

// FUNCTION: LEGOBATMAN 0x00511870
void FUN_00511870(WORLDINFO_s *world) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuFabs(0);
  }
  i32 count = 0;
  GameObject_s *found = NULL;
  nuvec_s *position = NULL;
  if (g_unk009cf568 == NULL) {
    return;
  }
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *object = Player[i];
    if (object != NULL && (object->flags1fc & 0x1000) != 0 &&
        object->b257 == 0 && (object->flags1fc & 0x80) != 0) {
      position = &object->collision_position;
      if (!(position->x < -57.0 || position->x > -47.0f ||
            position->z < -5.2f || position->z > -4.22f)) {
        if (++count >= 2) {
          return;
        }
        found = object;
      }
    }
  }
  if (found == NULL) {
    return;
  }
  g_unk009cf568->position = *position;
  if (player->collision_position.y < 1.1f) {
    g_unk009cf568->position.y = 1.5f;
  } else {
    g_unk009cf568->position.y = 0.0f;
  }
  g_unk009cf568->position.y =
      GameShadow(NULL, &g_unk009cf568->position, 0.2f, -1);
  AISysGetPathPos2((AISYS_s *)world->aisys, &g_unk009cf568->position,
                   (struct AIPATHINFO_s *)g_unk009cf568->path_info,
                   &g_unk009cf568->position, NULL, 0xff);
}

// FUNCTION: LEGOBATMAN 0x00511a10
void Unk_00511a10(void) {}

// FUNCTION: LEGOBATMAN 0x00511a20
static f32 NuFabs(f32 f);
