// gameapi/unk_006419b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../batman/worldinfo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include "unk_006410f0.h"
#include <string.h>
// GLOBAL: LEGOBATMAN 0x00966524
extern f32 g_unk00966524;
// GLOBAL: LEGOBATMAN 0x00966528
extern f32 g_unk00966528;
// GLOBAL: LEGOBATMAN 0x0096652c
extern f32 g_unk0096652c;
// GLOBAL: LEGOBATMAN 0x00966530
extern f32 g_unk00966530;
// GLOBAL: LEGOBATMAN 0x00966534
extern f32 g_unk00966534;

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
extern f32 FRAMETIME;
f32 SeekValF(f32 current, f32 target, f32 rate);
// GLOBAL: LEGOBATMAN 0x00966538
static f32 SnakeBodyDefaultScale = 1.0f;

// FUNCTION: LEGOBATMAN 0x00641800
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00641820
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00641850
static i16 NuASin(f32 sin);

extern nuhspecial_s snake_hspecials[3];

struct SnakeObject_s {
  u8 pad0[0x19c];
  NUVEC lower_position; // 0x19c
  u8 pad1a8[0x246 - 0x1a8];
  u16 movement_angle; // 0x246
  u8 pad248[0x530 - 0x248];
  u8 lighting_packet[0x152c - 0x530]; // 0x530
  f32 collision_scale;                // 0x152c
  u8 pad1530[0x15f0 - 0x1530];
  SnakeBody_s *snake_body; // 0x15f0
};

extern SnakeBody_s snakebodies[4];

void FUN_006921e0(NUMTX *m, i32 *a);

// FUNCTION: LEGOBATMAN 0x00641990
static void Unk_00641990(NUMTX *m, i32 x, i32 y) {
  i32 angles[3];
  angles[0] = x;
  angles[1] = y;
  FUN_006921e0(m, angles);
}

// FUNCTION: LEGOBATMAN 0x006419b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x006419d0
void InitSnakes(WORLDINFO_s *world) {
  memset(snakebodies, 0, sizeof(snakebodies));
  NuSpecialFind(world->current_gscn, &snake_hspecials[0], "Snake_bit_1", 1);
  NuSpecialFind(world->current_gscn, &snake_hspecials[1], "Snake_bit_2", 1);
  NuSpecialFind(world->current_gscn, &snake_hspecials[2], "Snake_bit_3", 1);
}

// from saga-pc legoapi/snake.cpp CreateSnakeBody
// FUNCTION: LEGOBATMAN 0x00641a40
SnakeBody_s *FUN_00641a40(SnakeObject_s *object, i32 segment_count) {
  for (i32 slot = 0; slot < 4; slot++) {
    SnakeBody_s *body = &snakebodies[slot];
    if ((body->flags & 1) == 0) {
      object->snake_body = body;
      body->scale = SnakeBodyDefaultScale;
      body->flags |= 1;
      body->segment_count = (u16)segment_count;
      for (i32 index = 0; index < body->segment_count; index++) {
        body->segments[index].yaw = object->movement_angle;
        body->segments[index].pitch = 0;
        body->segments[index].ground_height = 1000000000.0f;
      }
      return body;
    }
  }
  return NULL;
}

struct nugscn_s;
i32 edppLoadPage(char *path, i8 a, nugscn_s *scene);
APIDEBRISSYS_s *InitGameDebris(variptr_u *cursor, variptr_u end, i32 count,
                               i32 flags, char **names, i32 page);

struct LightingWorld_s {
  char pad0[0x152c];
  f32 f152c;
  char pad1[0x15f0 - 0x1530];
  void *p15f0;
};

// FUNCTION: LEGOBATMAN 0x00641ad0
void DestroySnakeBody(GameObject_s *object) {
  LightingWorld_s *w = (LightingWorld_s *)object;
  if (w != 0 && w->p15f0 != 0) {
    memset(w->p15f0, 0, 0x110);
    w->p15f0 = 0;
  }
}
i32 NuAngAdd(i32 a, i32 b);
void FUN_006921e0(NUMTX *m, i32 *a);
i32 NuSpecialExistsFn(nuhspecial_s *sp);
i32 NuSpecialDrawAt(nuhspecial_s *sp, NUMTX *mtx);

struct GameObject_s;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
// GLOBAL: LEGOBATMAN 0x009ca98c
extern f32 g_unk009ca98c;

// from saga-pc legoapi/snake.cpp UpdateSnakeBody
// FUNCTION: LEGOBATMAN 0x00641b00
void UpdateSnakeBody(SnakeObject_s *object) {
  NUVEC position;
  NUVEC offset;
  i32 index;
  f32 ground;
  f32 shadow;
  f32 length;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  object->collision_scale = object->snake_body->scale;
  position = object->lower_position;
  position.y += object->snake_body->scale * g_unk00966528;
  for (index = 0; index < object->snake_body->segment_count; ++index) {
    object->snake_body->segments[index].position = position;
    object->snake_body->segments[index].yaw =
        SeekRot((u16)object->snake_body->segments[index].yaw,
                index != 0 ? object->snake_body->segments[index - 1].yaw
                           : object->movement_angle,
                g_unk0096652c);
    object->snake_body->segments[index].pitch = 0;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = -(object->snake_body->scale * g_unk00966524);
    NuVecRotateY(&offset, &offset, object->snake_body->segments[index].yaw);
    NuVecAdd(&position, &object->snake_body->segments[index].position, &offset);
    shadow = GameShadow(NULL, &position, g_unk009ca98c, 0x1f);
    ground = shadow == 2000000.0f
                 ? object->snake_body->segments[index].position.y
                 : shadow;
    if (object->snake_body->segments[index].ground_height == 1000000000.0f) {
      object->snake_body->segments[index].ground_height = ground;
    } else {
      object->snake_body->segments[index].ground_height = SeekValF(
          object->snake_body->segments[index].ground_height, ground, 10.0f);
    }
    if (object->snake_body->segments[index].ground_height != 2000000.0f) {
      position.y = object->snake_body->segments[index].ground_height;
      length = NuVecDist(
          &position, &object->snake_body->segments[index].position, &offset);
      NuVecScale(&offset, &offset,
                 object->snake_body->scale * g_unk00966524 / length);
      NuVecAdd(&position, &object->snake_body->segments[index].position,
               &offset);
      object->snake_body->segments[index].pitch =
          (i16)NuASin(-offset.y / (object->snake_body->scale * g_unk00966524));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00641da0
void FUN_00641da0(SnakeObject_s *object) {
  i32 segment_index;
  i32 special_index;
  NUVEC scale;
  NUMTX matrix;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  for (segment_index = 0; segment_index < object->snake_body->segment_count;
       ++segment_index) {
    object->collision_scale = object->snake_body->scale;
    Unk_00641990(
        &matrix, object->snake_body->segments[segment_index].pitch,
        NuAngAdd(object->snake_body->segments[segment_index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.z = object->snake_body->scale;
      scale.y = scale.z;
      scale.x = scale.y;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 =
        object->snake_body->segments[segment_index].position.x + matrix.m30;
    matrix.m31 = object->snake_body->scale * g_unk00966530 +
                 object->snake_body->segments[segment_index].position.y +
                 matrix.m31;
    matrix.m32 =
        object->snake_body->segments[segment_index].position.z + matrix.m32;
    special_index = segment_index == object->snake_body->segment_count - 1
                        ? 2
                        : segment_index % 2;
    if (NuSpecialExistsFn(&snake_hspecials[special_index])) {
      NuSpecialDrawAt(&snake_hspecials[special_index], &matrix);
    }
  }
}

struct PART_s;

struct SnakeAddPart_s {
  NUMTX *matrix; // 0x00
  i32 pad04;
  NUVEC *velocity; // 0x08
  i32 pad0c[2];
  f32 start_radius; // 0x14
  f32 end_radius;   // 0x18
  f32 gravity;      // 0x1c
  i32 pad20;
  nuhspecial_s *special; // 0x24
  i32 pad28;
  u32 flags; // 0x2c
  i32 pad30[3];
  void (*impact_fn)(PART_s *); // 0x3c
  i32 pad40[4];
  void (*stop_fn)(PART_s *); // 0x50
  i32 pad54;
  void (*draw_fn)(PART_s *); // 0x58
  i32 pad5c[16];
  f32 time_step; // 0x9c
  i32 padA0;
  void *lighting_data; // 0xa4
  i32 padA8[12];
};

void PartStop_Flickerer(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
void PartImpact_Brick(PART_s *part);
void SetKillPartMom(NUVEC *momentum);
struct AddPartParams;
PART_s *AddPart(AddPartParams *params);
// GLOBAL: LEGOBATMAN 0x0095e070
extern AddPartParams Default_ADDPART;

// from saga-pc legoapi/snake.cpp BlowUpSnakeBody
// FUNCTION: LEGOBATMAN 0x00641f00
void BlowUpSnakeBody(SnakeObject_s *object) {
  i32 index;
  NUMTX matrix;
  NUVEC scale;
  NUVEC momentum;
  SnakeAddPart_s params;
  if (object == NULL || object->snake_body == NULL) {
    return;
  }
  for (index = 0; index < object->snake_body->segment_count; ++index) {
    Unk_00641990(&matrix, object->snake_body->segments[index].pitch,
                 NuAngAdd(object->snake_body->segments[index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.x = scale.y = scale.z = object->snake_body->scale;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 = matrix.m30 + object->snake_body->segments[index].position.x;
    matrix.m31 = (object->snake_body->scale * g_unk00966530) +
                 object->snake_body->segments[index].position.y + matrix.m31;
    matrix.m32 = object->snake_body->segments[index].position.z + matrix.m32;
    i32 special_index =
        index == object->snake_body->segment_count - 1 ? 2 : index % 2;
    nuhspecial_s *special = &snake_hspecials[special_index];
    if (NuSpecialExistsFn(special)) {
      SetKillPartMom(&momentum);
      momentum.y += g_unk00966534;
      params = (*(SnakeAddPart_s *)&Default_ADDPART);
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.start_radius = 0.1f;
      params.end_radius = 0.1f;
      params.gravity = -5.0f;
      params.special = special;
      params.time_step = FRAMETIME;
      params.lighting_data = &object->lighting_packet;
      params.flags = 0x90;
      params.stop_fn = PartStop_Flickerer;
      params.draw_fn = ((void (*)(PART_s *))PartDraw_Flickerer);
      params.impact_fn = PartImpact_Brick;
      AddPart((AddPartParams *)&params);
    }
  }
  if (object->snake_body != NULL) {
    memset(object->snake_body, 0, sizeof(*object->snake_body));
    object->snake_body = NULL;
  }
}

// from saga-pc legoapi/snake.cpp SnakeBeenHit
// FUNCTION: LEGOBATMAN 0x00642150
void SnakeBeenHit(SnakeObject_s *object) {
  i32 i;
  NUMTX matrix;
  NUVEC scale;
  NUVEC momentum;
  SnakeAddPart_s params;
  if (object == NULL || object->snake_body == NULL ||
      object->snake_body->segment_count <= 2) {
    return;
  }
  for (i = 0; i < 2; ++i) {
    i32 index = object->snake_body->segment_count - i - 1;
    Unk_00641990(&matrix, object->snake_body->segments[index].pitch,
                 NuAngAdd(object->snake_body->segments[index].yaw, 0x8000));
    if (object->snake_body->scale != 1.0f) {
      scale.x = scale.y = scale.z = object->snake_body->scale;
      NuMtxPreScale(&matrix, &scale);
    }
    matrix.m30 += object->snake_body->segments[index].position.x;
    matrix.m31 += object->snake_body->segments[index].position.y +
                  object->snake_body->scale * g_unk00966530;
    matrix.m32 += object->snake_body->segments[index].position.z;
    i32 special_index =
        index == object->snake_body->segment_count - 1 ? 2 : index % 2;
    nuhspecial_s *special = &snake_hspecials[special_index];
    if (NuSpecialExistsFn(special)) {
      SetKillPartMom(&momentum);
      momentum.y += g_unk00966534;
      params = (*(SnakeAddPart_s *)&Default_ADDPART);
      params.matrix = &matrix;
      params.velocity = &momentum;
      params.start_radius = 0.1f;
      params.end_radius = 0.1f;
      params.gravity = -5.0f;
      params.special = special;
      params.time_step = FRAMETIME;
      params.lighting_data = &object->lighting_packet;
      params.flags = 0x90;
      params.stop_fn = PartStop_Flickerer;
      params.draw_fn = ((void (*)(PART_s *))PartDraw_Flickerer);
      params.impact_fn = PartImpact_Brick;
      AddPart((AddPartParams *)&params);
    }
  }
  object->snake_body->segment_count -= 2;
}
