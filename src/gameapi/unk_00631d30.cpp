// gameapi/unk_00631d30.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameobject_unk.h"

// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_object_s { // size 0x18
  nuhspecial_s *special;        // 0x00
  NUVEC position;               // 0x04
  f32 radius;                   // 0x10
  i16 platform_id;              // 0x14
  i16 padding;                  // 0x16
} SHOVE_OBJECT;
// TCS layout, from saga-pc legoapi/shovesys.cpp
typedef struct shove_system_s { // size 0x184
  SHOVE_OBJECT objects[16];     // 0x000
  i32 count;                    // 0x180
} SHOVE_SYSTEM;

// GLOBAL: LEGOBATMAN 0x00965124
f32 ShoveMaximumSpeed = 2.0f;
// GLOBAL: LEGOBATMAN 0x00965128
f32 ShoveMaximumPenetration = 0.1f;
// GLOBAL: LEGOBATMAN 0x0096512c
f32 ShoveCollisionExpansion = 0.1f;
// GLOBAL: LEGOBATMAN 0x00acd818
static SHOVE_SYSTEM ShoveSystem = {0};

// FUNCTION: LEGOBATMAN 0x00631d30
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00631d50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00631d30(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  NuVec4Set(v, a, a, a, a);
}

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, float *radius);

int NuSpecialExistsFn(nuhspecial_s *sp);

// FUNCTION: LEGOBATMAN 0x00631d70
void ResetShoveSystem(void) { ShoveSystem.count = 0; }

// from saga-pc legoapi/shovesys.cpp
// FUNCTION: LEGOBATMAN 0x00631d80
void AddShoveObject(nuhspecial_s *special, i16 platform_id) {
  NUMTX *matrix;
  if (NuSpecialExistsFn(special) && ShoveSystem.count < 16) {
    ShoveSystem.objects[ShoveSystem.count].special = special;
    ShoveSystem.objects[ShoveSystem.count].platform_id = platform_id;
    NuSpecialGetRadius(special,
                       &ShoveSystem.objects[ShoveSystem.count].position,
                       &ShoveSystem.objects[ShoveSystem.count].radius);
    matrix = NuSpecialGetDrawMtx(special);
    NuVecMtxTransform(&ShoveSystem.objects[ShoveSystem.count].position,
                      &ShoveSystem.objects[ShoveSystem.count].position, matrix);
    ++ShoveSystem.count;
  }
}

extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
i32 BoundingBoxToLine(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                      NUVEC *start, NUVEC *end, f32 expansion,
                      NUVEC *intersection);

// GameObject_s fields that gameobject_unk.h does not name yet.
struct ShoveGameObjectView {
  u8 pad0[0x80];
  nuvec_s collision_position; // 0x80
  u8 pad8c[0x178 - 0x8c];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad190[0x1dc - 0x190];
  f32 bounds_radius; // 0x1dc
  u8 pad1e0[0x200 - 0x1e0];
  f32 movement_direction_x; // 0x200
  u8 pad204[0x208 - 0x204];
  f32 movement_direction_z; // 0x208
  u8 pad20c[0x24a - 0x20c];
  i16 supporting_platform_id; // 0x24a
  u8 pad24c[0x8b8 - 0x24c];
  f32 contact_normal_y; // 0x8b8
  u8 pad8bc[0x1410 - 0x8bc];
  u32 flags1410; // 0x1410, 0x10 = ignores the shove system
  u8 pad1414[0x15ba - 0x1414];
  i16 excluded_platform_id; // 0x15ba
};

// from saga-pc legoapi/shovesys.cpp
// FUNCTION: LEGOBATMAN 0x00631e10
void ShoveSystemCheckGameObject(GameObject_s *game_object) {
  ShoveGameObjectView *object = (ShoveGameObjectView *)game_object;
  f32 best_penetration = 0.0f;
  SHOVE_OBJECT *shove;
  i32 i;
  if (object->flags1410 & 0x10) {
    return;
  }
  for (i = 0, shove = ShoveSystem.objects; i < ShoveSystem.count;
       ++i, ++shove) {
    f64 reach;
    f32 delta;
    f32 absolute_x;
    f32 absolute_z;
    f32 distance;
    f32 penetration;
    f32 speed;
    NUVEC offset;
    NUMTX *matrix;
    NUVEC minimum;
    NUVEC maximum;
    NUVEC point;
    if (shove->platform_id != -1 &&
        shove->platform_id == object->supporting_platform_id &&
        object->contact_normal_y > 0.707f) {
      continue;
    }
    delta = object->collision_position.x - shove->position.x;
    absolute_x = NuFabs(delta);
    reach =
        (f64)object->bounds_radius + shove->radius + ShoveCollisionExpansion;
    if (!(reach > absolute_x)) {
      continue;
    }
    delta = object->collision_position.z - shove->position.z;
    absolute_z = NuFabs(delta);
    if (!(reach > absolute_z)) {
      continue;
    }
    if (!(object->collision_min.y < shove->position.y + shove->radius)) {
      continue;
    }
    matrix = NuSpecialGetDrawMtx(shove->special);
    NuSpecialGetBounds(shove->special, &minimum, &maximum);
    if (!BoundingBoxToLine(&minimum, &maximum, matrix, &object->collision_min,
                           &object->collision_max,
                           object->bounds_radius + ShoveCollisionExpansion,
                           &point)) {
      continue;
    }
    if (point.x == 0.0f && point.y == 0.0f && point.z == 0.0f) {
      point = object->collision_position;
    } else {
      NuVecMtxTransform(&point, &point, matrix);
    }
    offset.x = point.x - shove->position.x;
    offset.z = point.z - shove->position.z;
    if (offset.x == 0.0f && offset.z == 0.0f) {
      object->movement_direction_x = ShoveMaximumSpeed;
      object->movement_direction_z = 0.0f;
      object->excluded_platform_id = shove->platform_id;
      return;
    }
    distance = NuFsqrt(offset.x * offset.x + offset.z * offset.z);
    penetration = shove->radius + ShoveCollisionExpansion - distance;
    if (!(penetration > best_penetration)) {
      continue;
    }
    best_penetration = penetration;
    if (penetration > ShoveMaximumPenetration) {
      penetration = ShoveMaximumPenetration;
    }
    speed = (penetration * ShoveMaximumSpeed) / ShoveMaximumPenetration;
    object->movement_direction_x = (offset.x * speed) / distance;
    object->movement_direction_z = (offset.z * speed) / distance;
    object->excluded_platform_id = shove->platform_id;
  }
}
