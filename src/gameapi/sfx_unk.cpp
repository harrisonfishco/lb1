// gameapi/sfx_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "basething_unk.h"
#include "emptystring_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

typedef struct debris_info_s DEBRIS_INFO;

typedef struct WORLDINFO_s {
  unsigned char pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u buf104;       // 0x104
  variptr_u bufEnd108;    // 0x108
  unsigned char pad10c[0x140 - 0x10c];
  struct nugscn_s *scn140; // 0x140
  unsigned char pad144[0x2af4 - 0x144];
  void *rtl_set; // 0x2af4
  unsigned char pad2af8[0x52fc - 0x2af8];
  struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

i32 NuFileExists(char *name);
i32 SpecialSfxLoad(char *path, WORLDINFO_s *world_);

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

#include "../nu2api/numath/numtx.h"

void AddVariableShotDebrisEffectTimed5(i32, NUVEC *, NUVEC *, NUVEC *, i32, f32,
                                       NUMTX *, NUMTX *, u16, i8);

extern f32 g_debrisSetterF32;

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx_inline_unk.h"

struct SfxMtxEntry {
  char pad0[0x40];
  f32 mtx[16];
  char pad80[0xc0 - 0x80];
  f32 mtx2[16];
  char pad100[0x182 - 0x100];
  u16 f182;
  char pad184[0x2f9 - 0x184];
  u8 f2f9;
  char pad2fa[0x300 - 0x2fa];
  f32 f300;
  char pad304[0x330 - 0x304];
};
struct debris_key_s;
extern debris_key_s *debkeydata;
void DebFreeInstantly(i32 *handle);

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32,
                  i32);

struct SpVec3 {
  f32 x, y, z;
};
struct SpPart {
  SpVec3 position;
  f32 start;
  SpVec3 momentum;
  f32 inv;
};
struct SpChunk {
  char hdr[0x20];
  SpPart p[32];
};
struct SpKey;
struct SpEff;
struct SpKey {
  char pad0[0x80];
  NUMTX emitter;
  char padc0[0x100 - 0xc0];
  SpChunk *chunks[32];
  char pad180[6];
  i16 count;
  char pad188[2];
  i16 cursor;
  char pad18c[0x19c - 0x18c];
  SpVec3 epos;
  SpVec3 mom;
  char pad1b4[0x1c4 - 0x1b4];
  void (*adjuster)(SpKey *, SpEff *, SpPart *);
  char pad1c8[0x324 - 0x1c8];
  f32 epoch;
};
struct SpEff {
  char pad0[0x2e];
  u8 particle_type;
  char pad2f[0x48 - 0x2f];
  f32 mbase, mrx, rsx, rsy;
  f32 ex, ey, ez;
  char pad64[0xa4 - 0x64];
  f32 lifetime;
  char pada8[0x2a8 - 0xa8];
  i32 native_data;
  char pad2ac[0x410 - 0x2ac];
  i8 trail_count;
  char pad411[3];
  f32 trail_time;
};
float NuRandFloatSeeded(unsigned int *seed);
void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
void FUN_006eea60(DEBRIS_INFO *);
// GLOBAL: LEGOBATMAN 0x0095dedc
extern i32 debrisseed;

#include "../nu2api/numusic/debris_types.h"

void FUN_0055bb40();
// GLOBAL: LEGOBATMAN 0x00a28c74
static volatile i32 g_unk00a28c74 = 0;
// GLOBAL: LEGOBATMAN 0x00a0f7e0
extern i32 freechunkcontrolsptr;
// GLOBAL: LEGOBATMAN 0x009eae88
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOBATMAN 0x009f7890
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOBATMAN 0x0095dec4
extern i32 debrischunks;
// GLOBAL: LEGOBATMAN 0x0095dec8
extern i32 debrischunksglass;
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ba40
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
  f64 four_ac;
  f64 b_squared;
  f32 root;
  if (a == 0.0f) {
    if (b == 0.0f) {
      return 0;
    }
    *first = *second = -c / b;
    return 1;
  }
  four_ac = 4.0 * a * c;
  b_squared = (f64)b * b;
  if (four_ac > b_squared) {
    return 0;
  }
  if (four_ac == b_squared) {
    *first = *second = -b / (a * 2.0f);
    return 1;
  }
  root = NuFsqrt(b_squared - four_ac);
  *first = (-b - root) / (a * 2.0f);
  *second = (root - b) / (a * 2.0f);
  return 1;
}

#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Local view of the debris materials (NUMTL).
struct CopyMtl {
  u8 pad0[0x40];
  union {
    u32 attr;
    struct {
      u32 alpha_mode : 4;
      u32 filter_mode : 2;
      u32 attrib6 : 2;
      u32 u_address : 2;
      u32 v_address : 2;
      u32 cull_mode : 2;
      u32 z_mode : 2;
      u32 lighting : 2;
      u32 vertex_colour : 1;
      u32 attrib19 : 1;
      u32 alpha_test : 3;
      u32 attrib23 : 9;
    };
  };
  union {
    u32 flags;
    struct {
      u32 alpha_fail : 2;
      u32 flags2 : 30;
    };
  };
  u8 pad48[0x54 - 0x48];
  f32 dx, dy, dz;      // 0x54
  f32 transform_scale; // 0x60
  u8 pad64[0x70 - 0x64];
  f32 opacity; // 0x70
  i16 tex;     // 0x74
  u16 prio;    // 0x76
  u8 pad78[0x99 - 0x78];
  u8 material_kind; // 0x99
  u8 pad9a[0x1f0 - 0x9a];
  u32 vertex_format; // 0x1f0
};
numtl_s *NuMtlCreate3D(i32 count);
numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
void NuMtlUpdate(numtl_s *mtl);
CopyMtl *CreateCopyMat(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                       i32 depth_mode, i32 filter_mode);
int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

// The copy of CreateCopyMat (0x55cd50) that is inlined into DebrisSetup2.
static __forceinline CopyMtl *
CreateCopyMatInline(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                    i32 depth_mode, i32 filter_mode) {
  CopyMtl *material;
  CopyMtl *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = (CopyMtl *)NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->attr =
      (material->attr & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->flags |= 4;
  }
  material->attr = (material->attr & 0xfffff5ff) | 0x500;
  material->tex = original->tex;
  material->prio = original->prio;
  material->flags = (material->flags & 0xfffffffd) | 1;
  NuMtlUpdate((numtl_s *)material);
  return material;
}

static __forceinline CopyMtl *
CreateAlphaBlendTexture(variptr_u *buffer, variptr_u buffer_end, char *name,
                        i32 disable_depth_write, i32 alpha_mode,
                        i32 sort_priority, i32 depth_mode) {
  i32 texture_id = ((i32 (*)(char *, variptr_u *, variptr_u))NuTexRead)(
      name, buffer, buffer_end);
  buffer->addr = (buffer->addr + 15) & ~15;
  CopyMtl *material = (CopyMtl *)NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->cull_mode = 2;
  material->z_mode = depth_mode;
  material->lighting = 2;
  material->alpha_mode = alpha_mode;
  if (disable_depth_write != 0) {
    material->flags |= 4;
  }
  material->tex = (i16)texture_id;
  material->prio = (u16)sort_priority;
  NuMtlUpdate((numtl_s *)material);
  return material;
}

struct DebCollEntry {
  i32 key_index;
  i32 flags;
};

// GLOBAL: LEGOBATMAN 0x00a28c8c
extern u32 debris_trash_space;
// GLOBAL: LEGOBATMAN 0x00a28c94
extern i32 debris_setup_called;
// GLOBAL: LEGOBATMAN 0x00a28c98
extern i32 DebrisArenaInitialized;
// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 debinf_count;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
extern DEBRIS_CHUNK_CONTROL *debris_chunk_controls;
// GLOBAL: LEGOBATMAN 0x00a28ca0
extern i16 *freedebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRIS_INFO **debtab;
// GLOBAL: LEGOBATMAN 0x00a28cac
extern struct debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x009f7a50
extern DebCollEntry *spherecolldata;
// GLOBAL: LEGOBATMAN 0x00a28b10
extern DebCollEntry *toruscolldata;
struct DebScale;
// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x0095da90
extern DEBRIS_INFO DebrisNullEffect;
// GLOBAL: LEGOBATMAN 0x009f7980
extern i32 numspherecolldata;
// GLOBAL: LEGOBATMAN 0x009e818c
extern i32 numtoruscolldata;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
struct DdMaterial;
// GLOBAL: LEGOBATMAN 0x009f79c0
extern DdMaterial *DebMat[];
// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;
// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x00a0f880
extern NUMTX xzfacingmtx;
// GLOBAL: LEGOBATMAN 0x00a28b14
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
// GLOBAL: LEGOBATMAN 0x009e89b0
extern debris_particle_chunk_s **freedebchunksglass;
// GLOBAL: LEGOBATMAN 0x009e89b4
extern debris_particle_chunk_s **freedebchunks;

void NuRegisterEndFrameCallBackFn(void (*callback)(void));
void DebrisProcessTimeSlip(void);
extern u32 debris_trash_size;
extern i32 freedebchkptr;
extern i32 freedebchkptrg;
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
struct debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size);
struct debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory,
                                                          i32 *size);
struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);

// The trash space's overflow report, compiled out. The test in front of it is
// what tells DebrisSetup2's compile that the end is read.
static inline void DebrisTrashReport(u32 cursor, u32 end) {}

// FUNCTION: LEGOBATMAN 0x0055ce60
// from saga-pc gameapi/gameliball.cpp
void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
  u32 cursor;
  i32 i;
  i32 size;
  if (debris_setup_called == 0) {
    return;
  }
  cursor = debris_trash_space;
  if (cursor == 0) {
    if (buffer == NULL) {
      return;
    }
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    cursor = buffer->addr;
  }
  memset(debris_chunk_controls, 0,
         (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL));
  memset(freechunkcontrols, 0,
         (debrischunks + debrischunksglass) * 2 *
             sizeof(DEBRIS_CHUNK_CONTROL *));
  memset(freedebchunks, 0, debrischunks * sizeof(debris_particle_chunk_s *));
  memset(freedebchunksglass, 0,
         debrischunksglass * sizeof(debris_particle_chunk_s *));
  memset(ParticleChunkToRender, 0,
         (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK));
  for (i = 0; i < debrischunks; ++i) {
    freedebchunks[i] = (struct debris_particle_chunk_s *)CreateDmaParticleSet(
        (void *)cursor, &size);
    cursor += size;
  }
  for (i = 0; i < debrischunksglass; ++i) {
    freedebchunksglass[i] =
        (struct debris_particle_chunk_s *)CreateDmaParticleSetGlass(
            (void *)cursor, &size);
    cursor += size;
  }
  freedebchkptr = 0;
  freedebchkptrg = 0;
  for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
    DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
    cursor += size;
  }
  if (cursor > end->addr) {
    DebrisTrashReport(cursor, end->addr);
  }
  if (debris_trash_space == 0) {
    debris_trash_space = buffer->addr;
    debris_trash_size = cursor - buffer->addr;
    buffer->addr = cursor;
  }
  debris_chunk_control_stack[0] = NULL;
  debris_chunk_control_stack[1] = NULL;
  for (i = 0; i < (debrischunks + debrischunksglass) * 2; ++i) {
    freechunkcontrols[i] = &debris_chunk_controls[i];
  }
  freechunkcontrolsptr = 0;
  for (i = 0; i < (debrischunks + debrischunksglass); ++i) {
    ParticleChunkToRender[i].particle_chunk = NULL;
    ParticleChunkToRender[i].effect = NULL;
    ParticleChunkToRender[i].key = NULL;
    ParticleChunkToRender[i].previous = NULL;
    ParticleChunkToRender[i].next = NULL;
  }
  for (i = 0; i < 5; ++i) {
    ParticleChunkRenderStack[i] = NULL;
  }
}

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005797f0
void PlaySfxById(i32 sfx_id, nuvec_s *position) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
// FUNCTION: LEGOBATMAN 0x00579810
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
  PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
// FUNCTION: LEGOBATMAN 0x00579840
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

// FUNCTION: LEGOBATMAN 0x00579870
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume,
                                     f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005798a0
void PlaySfx(char *name, struct nuvec_s *position) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxById(sfx_id, position);
  }
}

// FUNCTION: LEGOBATMAN 0x005798d0
// from saga-pc gameapi/gameliball.cpp
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time) {
  i32 trail;
  SpPart *particle;
  NUVEC vector;
  i32 angle_y;
  f64 random;
  f32 sine;
  i32 angle_z;
  NUMTX scale;
  SpPart *trail_particle;
  if (key->cursor >= key->count) {
    key->cursor = 0;
  }
  if (effect->particle_type == 7) {
    particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
  } else {
    particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
  }
  ++key->cursor;
  particle->start = time;
  key->epoch = time;
  particle->inv = 64.0f / effect->lifetime;

  vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&debrisseed));
  vector.y = vector.z = 0.0f;
  angle_y = (i32)(NuRandFloatSeeded((unsigned int *)&debrisseed) * 65536.0f);
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  sine = random + random - 1.0f;
  angle_z = (i16)NuASin(sine);
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);

  NuMtxCopyInline((f32 *)&scale, (f32 *)&vumtx_identity);
  scale.m00 = effect->ex;
  scale.m11 = effect->ey;
  scale.m22 = effect->ez;
  FUN_006928c0(&vector, &vector, &scale);
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.x = (random + random) * effect->mrx - effect->mrx;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.z = (random + random) * effect->rsy - effect->rsy;
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->adjuster != 0) {
    key->adjuster(key, effect, particle);
  }
  particle->position.x = key->epos.x + particle->position.x;
  particle->position.y = key->epos.y + particle->position.y;
  particle->position.z = key->epos.z + particle->position.z;
  particle->momentum.x = key->mom.x + particle->momentum.x;
  particle->momentum.y = key->mom.y + particle->momentum.y;
  particle->momentum.z = key->mom.z + particle->momentum.z;

  for (trail = 0; trail < effect->trail_count; ++trail) {
    if (key->cursor >= key->count) {
      key->cursor = 0;
    }
    if (effect->particle_type == 7) {
      trail_particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
    } else {
      trail_particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
    }
    ++key->cursor;
    *trail_particle = *particle;
    trail_particle->start += (f32)(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == 0) {
    FUN_006eea60((DEBRIS_INFO *)effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x00579bf0
DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect,
                                   float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  f32 first;
  f32 second;
  if (SolveQuadratic(effect->gravity, particle->momentum.y,
                     particle->position.y - key->collision_plane, &first,
                     &second)) {
    if (MAX(first, second) > 0.0f &&
        MAX(first, second) < effect->particle_lifetime) {
      FUN_0055bb40();
      if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            MAX(first, second) + time;
        freechunkcontrols[freechunkcontrolsptr]->active = 5;
        freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
        freechunkcontrols[freechunkcontrolsptr]->effect_index =
            key->effect_index;
        freechunkcontrols[freechunkcontrolsptr]->rotation_y = 0;
        freechunkcontrols[freechunkcontrolsptr]->frame = 0;
        freechunkcontrols[freechunkcontrolsptr]->collision_plane =
            key->collision_plane;
        freechunkcontrols[freechunkcontrolsptr]->restitution =
            key->reflection_scale;
        freechunkcontrols[freechunkcontrolsptr]->particle_index =
            key->particle_cursor % 32;
        freechunkcontrols[freechunkcontrolsptr]->collision_time =
            MAX(first, second);
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[0]);
        ++freechunkcontrolsptr;
      }
      g_unk00a28c74 = 0;
    }
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((DEBRIS_INFO *)effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0057a000
DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect,
                                    float time) {
  NUVEC normal = {1.0f, 0.0f, 0.0f};
  DEBRIS_INFO *effect_local = effect;

  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect_local->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  NuVecRotateY(&normal, &normal, key->reflection_y);
  NUVEC plane_position;
  NuVecScale(&plane_position, &normal, key->collision_plane);
  NUVEC end_position;
  NUVEC *mom = &particle->momentum;
  NUVEC *pos = &particle->position;
  end_position.x = pos->x + mom->x * effect->particle_lifetime;
  end_position.y = 0.0f;
  end_position.z = pos->z + mom->z * effect->particle_lifetime;
  NUVEC start_delta;
  NUVEC end_delta;
  NuVecSub(&start_delta, &plane_position, &particle->position);
  NuVecSub(&end_delta, &plane_position, &end_position);
  f32 start_distance = start_delta.x * normal.x + start_delta.z * normal.z;
  f32 end_distance = normal.x * end_delta.x + normal.z * end_delta.z;
  if ((start_distance < 0.0f && end_distance > 0.0f) ||
      (start_distance > 0.0f && end_distance < 0.0f)) {
    f32 collision_time = (0.0f - start_distance) /
                         (end_distance - start_distance) *
                         effect->particle_lifetime;
    FUN_0055bb40();
    if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          collision_time + time;
      freechunkcontrols[freechunkcontrolsptr]->active = 6;
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
      freechunkcontrols[freechunkcontrolsptr]->rotation_y = key->reflection_y;
      freechunkcontrols[freechunkcontrolsptr]->frame = 0;
      freechunkcontrols[freechunkcontrolsptr]->collision_plane =
          key->collision_plane;
      freechunkcontrols[freechunkcontrolsptr]->restitution =
          key->reflection_scale;
      freechunkcontrols[freechunkcontrolsptr]->particle_index =
          key->particle_cursor % 32;
      freechunkcontrols[freechunkcontrolsptr]->collision_time = collision_time;
      AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                             &debris_chunk_control_stack[0]);
      ++freechunkcontrolsptr;
    }
    g_unk00a28c74 = 0;
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((DEBRIS_INFO *)effect);
  }
  return particle;
}

void NuMtxSetIdentity(NUMTX *m);
void NuMtxRotateX(NUMTX *m, i32 a);

// FUNCTION: LEGOBATMAN 0x0057a450
void DebrisSetup2(VARIPTR *buffer, VARIPTR buffer_end, VARIPTR *trash_buffer,
                  VARIPTR trash_end, char *texture_name, i32 chunk_count,
                  i32 glass_chunk_count, i32 key_count, i32 effect_count) {
  i32 i;
  i32 texture_id;
  if (debris_trash_space == 0) {
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
  }
  debris_setup_called = 1;
  maxdebkeys = key_count;
  debinf_count = effect_count;
  DebrisArenaInitialized = 1;
  NuRegisterEndFrameCallBackFn(DebrisProcessTimeSlip);
  buffer->addr = (buffer->addr + 15) & ~15;
  debris_chunk_controls = (DEBRIS_CHUNK_CONTROL *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL);
  freechunkcontrols = (DEBRIS_CHUNK_CONTROL **)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL *);
  freedebchunks = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunks * sizeof(debris_particle_chunk_s *);
  freedebchunksglass = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunksglass * sizeof(debris_particle_chunk_s *);
  ParticleChunkToRender = (DEBRIS_RENDER_CHUNK *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK);
  buffer->addr = (buffer->addr + 15) & ~15;
  debkeydata = (DEBRISKEY *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DEBRISKEY);
  freedebkeys = (i16 *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(i16);
  effecttypes = (DEBRIS_INFO *)buffer->addr;
  buffer->addr += debinf_count * sizeof(DEBRIS_INFO);
  debtab = (DEBRIS_INFO **)buffer->addr;
  buffer->addr += debinf_count * sizeof(DEBRIS_INFO *);
  DmaDebTypes = (struct debris_part_header_s **)buffer->addr;
  buffer->addr += EDPP_MAX_DMADEBTYPES * sizeof(void *);
  spherecolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  toruscolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  debscale = (DebScale *)buffer->addr;
  buffer->addr += EDPP_SCALE_TYPES * 12;
  memset(freedebkeys, 0, maxdebkeys * sizeof(i16));
  memset(debkeydata, 0, maxdebkeys * sizeof(DEBRISKEY));
  memset(effecttypes, 0, debinf_count * sizeof(DEBRIS_INFO));
  memset(debtab, 0, debinf_count * sizeof(DEBRIS_INFO *));
  memset(debscale, 0, EDPP_SCALE_TYPES * sizeof(u32));
  for (i = 0; i < maxdebkeys; ++i) {
    spherecolldata[i].key_index = i;
    spherecolldata[i].flags = 3;
    toruscolldata[i].key_index = i;
    toruscolldata[i].flags = 3;
  }
  effecttypes[0] = DebrisNullEffect;
  debtab[0] = effecttypes;
  numspherecolldata = maxdebkeys;
  numtoruscolldata = maxdebkeys;
  edpp_types_used = 1;
  ((CopyMtl **)DebMat)[0] =
      CreateAlphaBlendTexture(buffer, buffer_end, texture_name, 1, 2, 256, 0);
  texture_id = ((CopyMtl **)DebMat)[0]->tex;
  ((CopyMtl **)DebMat)[0]->z_mode = 1;
  ((CopyMtl **)DebMat)[0]->alpha_test = 1;
  NuMtlUpdate((numtl_s *)((CopyMtl **)DebMat)[0]);
  ((CopyMtl **)DebMat)[1] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 0, 3, 0);
  ((CopyMtl **)DebMat)[2] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 1, 1, 1);
  ((CopyMtl **)DebMat)[3] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 3, 1, 1);
  ((CopyMtl **)DebMat)[4] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[0], 0, 1, 1, 1);
  ((CopyMtl **)DebMat)[5] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[0], 0, 2, 1, 1);
  ((CopyMtl **)DebMat)[6] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[0], 0, 0, 0, 1);
  ((CopyMtl **)DebMat)[0]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[1]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[2]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[3]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[4]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[5]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[6]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[6]->tex = texture_id;
  ((CopyMtl **)DebMat)[5]->tex = texture_id;
  ((CopyMtl **)DebMat)[4]->tex = texture_id;
  ((CopyMtl **)DebMat)[3]->tex = texture_id;
  ((CopyMtl **)DebMat)[2]->tex = texture_id;
  ((CopyMtl **)DebMat)[1]->tex = texture_id;
  ((CopyMtl **)DebMat)[0]->tex = texture_id;
  ((CopyMtl **)DebMat)[7] = (CopyMtl *)NuMtlCreateEx3D(1, 2);
  ((CopyMtl **)DebMat)[7]->dx = 1.0f;
  ((CopyMtl **)DebMat)[7]->dy = 1.0f;
  ((CopyMtl **)DebMat)[7]->dz = 1.0f;
  ((CopyMtl **)DebMat)[7]->cull_mode = 2;
  ((CopyMtl **)DebMat)[7]->z_mode = 1;
  ((CopyMtl **)DebMat)[7]->filter_mode = 0;
  ((CopyMtl **)DebMat)[7]->lighting = 2;
  ((CopyMtl **)DebMat)[7]->vertex_colour = 1;
  ((CopyMtl **)DebMat)[7]->u_address = 1;
  ((CopyMtl **)DebMat)[7]->v_address = 1;
  ((CopyMtl **)DebMat)[7]->opacity = 0.999f;
  ((CopyMtl **)DebMat)[7]->alpha_mode = 1;
  ((CopyMtl **)DebMat)[7]->alpha_fail = 1;
  ((CopyMtl **)DebMat)[7]->tex = 1;
  ((CopyMtl **)DebMat)[7]->prio = 128;
  ((CopyMtl **)DebMat)[7]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[7]->transform_scale = 0.25f;
  ((CopyMtl **)DebMat)[7]->material_kind = 0x97;
  NuMtlUpdate((numtl_s *)((CopyMtl **)DebMat)[7]);
  ((CopyMtl **)DebMat)[8] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[0], 0, 6, 0, 1);
  ((CopyMtl **)DebMat)[10] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[2], 0, 1, 1, 1);
  ((CopyMtl **)DebMat)[11] =
      CreateCopyMatInline(((CopyMtl **)DebMat)[3], 0, 3, 1, 1);
  ((CopyMtl **)DebMat)[12] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 2, 1, 1);
  ((CopyMtl **)DebMat)[13] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 1, 1, 1);
  ((CopyMtl **)DebMat)[14] = CreateCopyMat(((CopyMtl **)DebMat)[0], 1, 3, 1, 1);
  ((CopyMtl **)DebMat)[12]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[13]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[14]->vertex_format |= 0x100000;
  ((CopyMtl **)DebMat)[14]->tex = texture_id;
  ((CopyMtl **)DebMat)[13]->tex = texture_id;
  ((CopyMtl **)DebMat)[12]->tex = texture_id;
  for (i = 0; debtab[i] != NULL; ++i) {
    if (debtab[i]->frame_divisor == 0) {
      debtab[i]->frame_divisor = 1;
    }
    debtab[i]->animation_rate.rate =
        (f32)(debtab[i]->texture_frames * 60.0 / debtab[i]->frame_divisor);
    debtab[i]->animation_rate.packed_rate =
        (debtab[i]->animation_rate.packed_rate & 0xfffff800) +
        (((u16)debtab[i]->texture_frames * (debtab[i]->texture_rows - 1)) &
         0x3ff);
    debtab[i]->alpha_keys[0].value /= debtab[i]->particle_lifetime;
    debtab[i]->texture_u0 += 524288.0;
    debtab[i]->texture_u1 += 524288.0;
    debtab[i]->texture_v0 += 524288.0;
    debtab[i]->texture_v1 += 524288.0;
  }
  for (i = 0; i < debinf_count; ++i) {
    effecttypes[i].native_data = NULL;
  }
  freeDmaDebType = 0;
  if (debris_suspended == 0) {
    if (trash_buffer != NULL) {
      DebrisTrashableSetup(trash_buffer, &trash_end);
    } else {
      DebrisTrashableSetup(buffer, &buffer_end);
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    freedebkeys[i] = (i16)i;
  }
  for (i = 0; i < maxdebkeys; ++i) {
    debkeydata[i].finite = 0;
    debkeydata[i].particle_cursor = 0;
    debkeydata[i].emitter_rotation_x = 0;
    debkeydata[i].emitter_rotation_y = 0;
    debkeydata[i].finite_count = 0;
    debkeydata[i].effect_index = 0;
    debkeydata[i].allocation_index = -1;
  }
  NuMtxSetIdentity(&xzfacingmtx);
  NuMtxRotateX(&xzfacingmtx, -0x4000);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057af30
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count) {
  DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name,
               chunk_count, 0x20, key_count, effect_count);
}

// GLOBAL: LEGOBATMAN 0x009f79a4
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
// GLOBAL: LEGOBATMAN 0x00a0f9c4
extern i32 freedebchkptrg;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
// GLOBAL: LEGOBATMAN 0x00a28c78
extern f32 globaltime;
// GLOBAL: LEGOBATMAN 0x00a28c7c
extern f32 panelglobaltime;
void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                           DEBRIS_RENDER_CHUNK **stack);
void LinkDmaParticalSets(struct debris_particle_chunk_s **chunks, i32 count);

// FUNCTION: LEGOBATMAN 0x0057af60
void DebReAlloc2(DEBRISKEY *key) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  i32 extra = key->previous_allocated_chunk_count - key->allocated_chunk_count;
  i32 i;
  i32 j;
  i32 panel_time;
  if (extra == 0) {
    return;
  }
  if (extra > 0) {
    if (effect->particle_type == 7) {
      if (freedebchkptrg + extra >= debrischunksglass) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunksglass[freedebchkptrg + i];
        for (j = 0; j < 12; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              AddChunkToRenderStack(
                  &ParticleChunkToRender[i],
                  &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 12;
      }
      freedebchkptrg += extra;
      LinkDmaParticalSets(
          (struct debris_particle_chunk_s **)key->particle_chunks,
          key->allocated_chunk_count);
    } else {
      if (freedebchkptr + extra >= debrischunks) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunks[freedebchkptr + i];
        for (j = 0; j < 32; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              AddChunkToRenderStack(
                  &ParticleChunkToRender[i],
                  &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 32;
      }
      freedebchkptr += extra;
      LinkDmaParticalSets(
          (struct debris_particle_chunk_s **)key->particle_chunks,
          key->allocated_chunk_count);
    }
    return;
  }
  if (freechunkcontrolsptr - extra > (debrischunks + debrischunksglass) * 2) {
    return;
  }
  FUN_0055bb40();
  for (i = extra; i < 0; ++i) {
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        key->particle_chunks[key->allocated_chunk_count + i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 7;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 0;
    }
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + globaltime);
      panel_time = 0;
    }
    AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                           &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  if (extra == -key->allocated_chunk_count) {
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == key->particle_chunks[0]) {
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        break;
      }
    }
  } else {
    LinkDmaParticalSets(
        (struct debris_particle_chunk_s **)&key
            ->particle_chunks[key->allocated_chunk_count + extra],
        -extra);
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == NULL) {
        ParticleChunkToRender[i].particle_chunk =
            key->particle_chunks[key->allocated_chunk_count + extra];
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        if (key->visible != 0) {
          AddChunkToRenderStack(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
        }
        break;
      }
    }
  }
  for (i = extra; i < 0; ++i) {
    key->particle_chunks[key->allocated_chunk_count + i] = NULL;
  }
  key->allocated_chunk_count = key->previous_allocated_chunk_count;
  key->particle_count = key->previous_particle_count;
  if (key->previous_particle_count != 0) {
    LinkDmaParticalSets((struct debris_particle_chunk_s **)key->particle_chunks,
                        key->previous_allocated_chunk_count);
  }
}

// FUNCTION: LEGOBATMAN 0x0057b880
void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  key->previous_particle_count = (i16)particle_count;
  if (effect->particle_type == 7) {
    key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
  } else {
    key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
  }
  if (key->previous_allocated_chunk_count > 32) {
    key->previous_allocated_chunk_count = 32;
    key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
  }
  if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
    key->particle_count = key->previous_particle_count;
  } else if (key->previous_allocated_chunk_count != 0 &&
             key->allocated_chunk_count == 0) {
    DebReAlloc2(key);
  }
}

void FUN_0055bb80(i32 index);
void DebFreeChunksInstantly(i32 *handle);
void RemoveDebrisEffectFromStack(DEBRISKEY *key);

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
void RemoveAnyChunkControls(debris_particle_chunk_s *chunk);
// GLOBAL: LEGOBATMAN 0x00a28cc4
extern DEBRISKEY *debris_keystack;

static __forceinline void DebGetLockInline() {
  while (g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}

static inline void DebReleaseLockInline() { g_unk00a28c74 = 0; }

// The bodies of AddChunkControlToStack and RemoveDebrisEffectFromStack as
// DebFree inlines them.
static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROL *control,
                                         DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

static inline void RemoveDebrisEffectInline(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

// FUNCTION: LEGOBATMAN 0x0057b940
void DebFree(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count != 0) {
    DebGetLockInline();
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
      RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          debkeydata[*handle].particle_chunks[i];
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 7;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 0;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             panelglobaltime);
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             globaltime);
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlInline(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
    }
    DebReleaseLockInline();
    for (i = 0; i < debrischunks + debrischunksglass; ++i) {
      if (ParticleChunkToRender[i].particle_chunk ==
          debkeydata[*handle].particle_chunks[0]) {
        ParticleChunkToRender[i].effect = effect;
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation =
            debkeydata[*handle].effect_orientation;
        ParticleChunkToRender[i].position.x = debkeydata[*handle].position.x;
        ParticleChunkToRender[i].position.y = debkeydata[*handle].position.y;
        ParticleChunkToRender[i].position.z = debkeydata[*handle].position.z;
        break;
      }
    }
  }
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectInline(&debkeydata[*handle]);
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057be20
void DebFreeInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  DebFreeChunksInstantly(handle);
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectFromStack(&debkeydata[*handle]);
  }
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057bf70
void DebrisKeyFree(DEBRISKEY *key) {
  i32 handle = key->allocation_index;
  DebFree(&handle);
}

// FUNCTION: LEGOBATMAN 0x0057bf90
void DebFreeAllCreatedEffects(void) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    SfxMtxEntry *key = &((SfxMtxEntry *)debkeydata)[i];
    if (key->f182 != 0 && key->f2f9 != 0) {
      i32 handle = i;
      DebFreeInstantly(&handle);
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057bff0
void DebFreeAllPanelEffects(void) {
  i32 j;
  for (j = 0; j < maxdebkeys; ++j) {
    if (debkeydata[j].effect_index != 0 &&
        debtab[debkeydata[j].effect_index]->time_group == 4) {
      i32 key = j;
      DebFreeInstantly(&key);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057c050
void DebrisOrientation(i32 index, i16 rot_z, i16 rot_y) {
  if (index != -1) {
    NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx,
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_z);
    NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_y);
    ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c0b0
void DebrisEmitterOrientation(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
  if (index != -1) {
    NuMtxCopyInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80),
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_z);
    NuMtxRotateYInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_y);
    NuMtxRotateXInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_x);
    ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c130
void DebrisSetFacing(i32 index, u8 val, i16 rot_x, i16 rot_y) {
  if (index != -1) {
    *((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x2fa) = val;
    NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx2,
                    (f32 *)&vumtx_identity);
    NuMtxRotateXInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_x);
    NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_y);
  }
}

typedef struct DebScale {
  i32 base_effect_index;   // 0x0
  i32 scaled_effect_index; // 0x4
  f32 scale;               // 0x8
} DebScale;

// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
extern "C" void Unk_00557d00(const char *fmt, ...);
void DebrisReScale(i32 effect_index, f32 scale);

// FUNCTION: LEGOBATMAN 0x0057c1a0
i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
  i32 i;
  i32 result;
  i32 closest_index;
  f32 ratio;
  f32 distance;
  f32 closest_distance;
  char shortened[16];
  i32 scans;
  result = 0;
  scans = 0;
  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->scale != 1.0f) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  if (requested_scale > (f64)0.9f && requested_scale < 1.1f) {
    result = effect_index;
  }
  if (requested_scale < 0.01f) {
    requested_scale = 0.01f;
  }
  if (result == 0) {
    for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
      if (debscale[i].base_effect_index == effect_index &&
          debscale[i].scale == requested_scale) {
        result = debscale[i].scaled_effect_index;
      }
      if (result != 0) {
        if (debtab[result] != NULL && debtab[result]->base_effect_index ==
                                          debscale[i].base_effect_index) {
          break;
        }
        debscale[i].scale = 0.0f;
        result = 0;
      }
      ++scans;
    }
    if (result == 0) {
      ratio = requested_scale / debtab[effect_index]->scale;
      if (ratio <= 1.0f) {
        ratio = 1.0f - ratio;
      } else {
        ratio = ratio - 1.0;
      }
      closest_index = effect_index;
      closest_distance = ratio;
      for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] != NULL && debtab[i]->base_effect_index == effect_index) {
          ratio = NuFdiv(requested_scale, debtab[i]->scale);
          distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
          if (distance < closest_distance) {
            closest_distance = distance;
            closest_index = i;
          }
        }
      }
      if (closest_index != 0 && closest_distance < (f64)0.1f) {
        result = closest_index;
      } else {
        for (i = 1; i < debinf_count; ++i) {
          if (debtab[i] == NULL) {
            result = i;
            debtab[result] = &effecttypes[result];
            *debtab[result] = *debtab[effect_index];
            debtab[result]->native_data = NULL;
            for (i = 0; i < 8; ++i) {
              debtab[result]->particle_keys[i] = -1;
            }
            DebrisReScale(result, requested_scale);
            if (debtab[result]->time_group == 4) {
              debtab[result]->last_render_time = panelglobaltime;
            } else {
              debtab[result]->last_render_time = globaltime;
            }
            debtab[result]->scale = requested_scale;
            debtab[result]->base_effect_index = effect_index;
            if (strlen(debtab[effect_index]->name) <= 12) {
              sprintf(debtab[result]->name, "%s%03d",
                      debtab[effect_index]->name, result);
            } else {
              sprintf(shortened, "%s", debtab[effect_index]->name);
              shortened[12] = 0;
              sprintf(debtab[result]->name, "%s%03d", shortened, result);
            }
            ++edpp_types_used;
            for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
              if (debscale[i].scale == 0.0f) {
                debscale[i].base_effect_index = effect_index;
                debscale[i].scale = requested_scale;
                debscale[i].scaled_effect_index = result;
                break;
              }
            }
            break;
          }
        }
        if (result == 0) {
          Unk_00557d00((const char *)debtab[effect_index], (f64)requested_scale,
                       scans);
          result = closest_index;
        }
      }
    }
  }
  return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

// FUNCTION: LEGOBATMAN 0x0057c640
i32 FUN_0057c640(i32 effect_index, i32 r, i32 g, i32 b) {
  i32 result;
  i32 i;
  char shortened[16];
  DEBRIS_INFO *copy;

  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->base_effect_index != 0) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  result = 0;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] == NULL) {
      result = i;
      debtab[i] = &effecttypes[i];
      *debtab[i] = *debtab[effect_index];
      debtab[i]->native_data = NULL;
      debtab[i]->particle_keys[0] = -1;
      debtab[i]->particle_keys[1] = -1;
      debtab[i]->particle_keys[2] = -1;
      debtab[i]->particle_keys[3] = -1;
      debtab[i]->particle_keys[4] = -1;
      debtab[i]->particle_keys[5] = -1;
      debtab[i]->particle_keys[6] = -1;
      debtab[i]->particle_keys[7] = -1;
      DebrisReColour(i, r, g, b);
      copy = debtab[i];
      if (copy->time_group == 4) {
        copy->last_render_time = panelglobaltime;
      } else {
        copy->last_render_time = globaltime;
      }
      debtab[i]->base_effect_index = effect_index;
      if (strlen(debtab[effect_index]->name) <= 12) {
        sprintf(debtab[i]->name, "%s%03d", debtab[effect_index]->name, i);
      } else {
        sprintf(shortened, "%s", debtab[effect_index]->name);
        shortened[12] = 0;
        sprintf(debtab[i]->name, "%s%03d", shortened, i);
      }
      ++edpp_types_used;
      break;
    }
  }
  if (result == 0) {
    Unk_00557d00(debtab[effect_index]->name);
    result = effect_index;
  }
  return result;
}

// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x0095deb8
extern i32 update_debris_enabled;
// GLOBAL: LEGOBATMAN 0x00a28cd4
extern i32 forced_debris_thinning;
// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x009e89a4
extern i32 freedebkeyptr;
// GLOBAL: LEGOBATMAN 0x009696f0
struct numtx_s;
extern numtx_s numtx_identity;
void DebrisInfoLock(i32 index);
f32 CameraEmitterDistance(NUVEC *position);
f32 NuFmin(f32 a, f32 b);
f32 NuFmax(f32 a, f32 b);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 flag);
void NuVecAddScale(NUVEC *out, NUVEC *a, NUVEC *b, f32 k);
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time);
DEBRISPARTICLE *FUN_0055cbf0(DEBRISKEY *key, DEBRIS_INFO *effect, f32 time);
DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                  float time);
DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect,
                                       float time);
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time);
DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect,
                                   float time);
DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect,
                                    float time);
DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                          float time);
DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect,
                                      float time);
// GLOBAL: LEGOBATMAN 0x0095deec
extern DEBRISGENERATOR g_gensorttab_95deec[13];
void FUN_0055cc10(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle);
void FUN_0055cc80(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void FUN_0055cca0(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect,
                                DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle);
extern DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[7];

#define DEB5_RETURN()                                                          \
  {                                                                            \
    effecttypes[effect_index].disabled = 0;                                    \
    return;                                                                    \
  }

// FUNCTION: LEGOBATMAN 0x0057c890
void AddVariableShotDebrisEffectTimed5(i32 effect_index, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 duration,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 render_priority, i8 timed_flags) {
  DEBRIS_INFO *effect;
  f32 distance = 1.0f;
  f32 thinning;
  f32 emission_interval;
  f32 rate;
  f32 now;
  f32 end_time;
  f32 emission_time;
  f64 first_emission_time;
  f32 emission_epoch;
  i32 panel_time;
  i32 emission_count;
  i32 i;
  i32 j;
  i32 particle;
  i32 particle_count;
  i32 particle_key_slot;
  DEBRISKEY *key;
  i32 required_chunks;
  i32 new_chunk_count;
  i32 new_key_index;
  DEBRISPARTICLE *generated;
  i32 chunk_index;
  DEBRIS_CHUNK_CONTROL *control;
  DEBRIS_CHUNK_CONTROL **stack;
  debris_particle_chunk_s *last_chunk;

  if (debris_suspended != 0 || update_debris_enabled == 0 ||
      effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
    return;
  }
  DebrisInfoLock(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    DEB5_RETURN();
  }
  if (count == -1) {
    count = effect->frequency;
  }
  if (count <= 0) {
    DEB5_RETURN();
  }
  if (effect->time_group != 4) {
    distance = CameraEmitterDistance(position);
    if (distance < effect->cut_on ||
        (effect->clip_extent > 0.0f && effect->clip_extent <= distance)) {
      DEB5_RETURN();
    }
  }
  thinning = forced_debris_thinning != 0
                 ? debris_thinning_level
                 : NuFmin(effect->thinning, debris_thinning_level);
  rate = NuFdiv((f32)count, thinning);
  if (rate < 4.0f) {
    thinning = NuFmax(1.0f, NuFdiv((f32)count, 4.0f));
  }
  rate = NuFdiv((f32)count, thinning);
  emission_interval = NuFdiv(1.0f, rate);
  if (emitter_orientation == NULL) {
    emitter_orientation = &numtx_identity;
  }
  if (particle_orientation == NULL) {
    particle_orientation = &numtx_identity;
  }
  if (effect->time_group == 4) {
    now = panelglobaltime;
    panel_time = 1;
  } else {
    now = globaltime;
    panel_time = 0;
  }
  end_time = now + duration;
  emission_epoch = (i32)NuFdiv(now, emission_interval) * emission_interval;
  first_emission_time = emission_epoch + emission_interval;
  emission_count = 0;
  emission_time = first_emission_time;
  i = 0;
  while (emission_time <= end_time && ++i < 100) {
    ++emission_count;
    emission_time += emission_interval;
  }
  if (emission_count == 0) {
    DEB5_RETURN();
  }
  particle_count = emission_count * (effect->trail_count + 1);
  key = NULL;
  particle_key_slot = -1;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] != -1) {
      key = &debkeydata[effect->particle_keys[i]];
      if (effect->particle_type == 7) {
        if (key->particle_count + particle_count <= 0x180) {
          particle_key_slot = i;
          break;
        }
      } else if (key->particle_count + particle_count <= 0x400) {
        particle_key_slot = i;
        break;
      }
    } else if (freedebkeyptr < maxdebkeys) {
      new_key_index = DebAlloc();
      effect->particle_keys[i] = (i16)new_key_index;
      key = &debkeydata[(i16)new_key_index];
      key->effect_index = (i16)effect_index;
      key->finite_count = 0;
      key->generator = g_gensorttab_95deec[effect->generator_type];
      key->momentum_adjuster =
          g_gencodetab_95df20[effect->momentum_adjustment_type];
      key->effect_orientation = *particle_orientation;
      key->effect_orientation.m30 = 0.0f;
      key->effect_orientation.m31 = 0.0f;
      key->effect_orientation.m32 = 0.0f;
      DebrisEmitterPos(effect->particle_keys[i], 0.0f, 0.0f, 0.0f);
      key->render_priority = render_priority;
      key->timed_flags = timed_flags;
      particle_key_slot = i;
      break;
    }
  }
  if (key == NULL) {
    DEB5_RETURN();
  }
  key->cutoff_distance = distance;
  if (effect->particle_type == 7) {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 12) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 11) / 12;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptrg + new_chunk_count >= debrischunksglass) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunksglass[freedebchkptrg];
        ++freedebchkptrg;
        for (particle = 0; particle < 12; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(
          (struct debris_particle_chunk_s **)key->particle_chunks,
          required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunks + debrischunksglass; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            AddChunkToRenderStack(
                &ParticleChunkToRender[j],
                &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  } else {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 32) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 31) / 32;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptr + new_chunk_count >= debrischunks) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunks[freedebchkptr];
        ++freedebchkptr;
        for (particle = 0; particle < 32; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(
          (struct debris_particle_chunk_s **)key->particle_chunks,
          required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunksglass + debrischunks; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            AddChunkToRenderStack(
                &ParticleChunkToRender[j],
                &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  }
  key->particle_count += (i16)particle_count;
  if (momentum != NULL) {
    key->momentum.x = momentum->x;
    key->momentum.y = momentum->y;
    key->momentum.z = momentum->z;
  } else {
    key->momentum.x = 0.0f;
    key->momentum.y = 0.0f;
    key->momentum.z = 0.0f;
  }
  DebrisEmitterOrientationMtx(effect->particle_keys[particle_key_slot],
                              emitter_orientation);
  key->emission_epoch = emission_epoch;
  i = 0;
  emission_time = first_emission_time;
  while (emission_time <= end_time && ++i < 100) {
    if (position_delta != NULL) {
      NuVecAddScale(&key->emission_position, position, position_delta,
                    emission_time - end_time);
    } else {
      key->emission_position.x = position->x;
      key->emission_position.y = position->y;
      key->emission_position.z = position->z;
    }
    key->emission_time = emission_time;
    generated = key->generator(key, effect, emission_time);
    if (effect->process_spheres != 0 && i == 1 && generated != NULL) {
      DebrisProcessSpheres(generated, emission_time, effect, key, 1);
    }
    emission_time = emission_interval + key->emission_epoch;
  }
  FUN_0055bb40();
  if (key->controlled_chunk_count < key->allocated_chunk_count) {
    for (chunk_index = key->controlled_chunk_count;
         chunk_index < key->allocated_chunk_count; ++chunk_index) {
      if (freechunkcontrolsptr < (debrischunks + debrischunksglass) * 2) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
            key->particle_chunks[chunk_index];
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            now + effect->particle_lifetime +
            (f32)effect->trail_count * effect->trail_time;
        freechunkcontrols[freechunkcontrolsptr]->active = 1;
        freechunkcontrols[freechunkcontrolsptr]->owner = key;
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[panel_time]);
        ++freechunkcontrolsptr;
        ++key->controlled_chunk_count;
      }
    }
  }
  if (key->controlled_chunk_count == key->allocated_chunk_count) {
    stack = &debris_chunk_control_stack[panel_time];
    control = *stack;
    if (control != NULL) {
      last_chunk = key->particle_chunks[key->allocated_chunk_count - 1];
      do {
        if (control->particle_chunk == last_chunk) {
          RemoveChunkControlFromStack(control, stack);
          control->expiry_time = now + effect->particle_lifetime +
                                 (f32)effect->trail_count * effect->trail_time;
          AddChunkControlToStack(control, stack);
          break;
        }
        control = control->next;
      } while (control != NULL);
    }
  }
  g_unk00a28c74 = 0;
  key->previous_particle_count = key->particle_count;
  key->previous_allocated_chunk_count = key->allocated_chunk_count;
  DEB5_RETURN();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d450
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority,
                                     i8 flags) {
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, g_debrisSetterF32,
      emitter_orientation, particle_orientation, priority, flags);
}

void AddVariableShotDebrisEffectTimed1(i32, NUVEC *, i32, f32, i16, i16,
                                       NUMTX *);

i32 CreateScaledEffect(i32, f32);

struct DebrisTabEntry {
  char pad0[0x2e];
  i8 particle_type;
};

// FUNCTION: LEGOBATMAN 0x0057d4a0
void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || debtab[effect] == NULL) {
    return;
  }
  switch (debtab[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count,
                                    time, emitter_orientation,
                                    particle_orientation, priority, 0);
}

// FUNCTION: LEGOBATMAN 0x0057d520
void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || debtab[effect] == NULL) {
    return;
  }
  switch (debtab[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, g_debrisSetterF32,
      emitter_orientation, particle_orientation, priority, 0);
}

struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x00ad3b60
extern nuvec_s APIObjectZeroMomentumPC;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d5a0
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectTimed3(effect, position,
                                    (NUVEC *)&APIObjectZeroMomentumPC, count,
                                    time, (NUMTX *)m, particle_orientation);
}

// FUNCTION: LEGOBATMAN 0x0057d600
void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count,
                                    i16 rot_z, i16 rot_y,
                                    NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, rot_z);
  NuMtxRotateYInline(m, rot_y);
  AddVariableShotDebrisEffectMtx3(effect, position,
                                  (NUVEC *)&APIObjectZeroMomentumPC, count,
                                  (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d660
void AddVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                 i16 z_rotation, i16 y_rotation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectMtx3(effect, position,
                                  (NUVEC *)&APIObjectZeroMomentumPC, count,
                                  (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d6b0
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                      f32 time, i16 z_rotation, i16 y_rotation,
                                      f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, NULL);
  }
  return scaled;
}

void AddVariableShotDebrisEffectTimed3(i32, NUVEC *, NUVEC *, i32, f32, NUMTX *,
                                       NUMTX *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d700
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, orientation);
  }
  return scaled;
}

// FUNCTION: LEGOBATMAN 0x0057d750
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position,
                                      &APIObjectZeroMomentumPC, count, time,
                                      emitter, particle);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d7a0
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time,
                                      emitter_orientation,
                                      particle_orientation);
  }
  return scaled;
}

// FUNCTION: LEGOBATMAN 0x0057d7f0
i32 AddScaledVariableShotDebrisEffect4(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(scaled, position, momentum, NULL, count,
                                      time, emitter_orientation,
                                      particle_orientation, priority, flags);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d850
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(
        scaled, position, momentum, position_delta, count, time,
        emitter_orientation, particle_orientation, priority, flags);
  }
  return scaled;
}

void FUN_0055bb80(i32 index);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisStartOffset(i32 handle, f32 offset);

static inline void DebrisReflectionOrientation(i32 handle, i16 x, i16 y,
                                               f32 plane, f32 scale) {
  if (handle != -1) {
    debkeydata[handle].reflection_x = x;
    debkeydata[handle].reflection_y = y;
    debkeydata[handle].collision_plane = plane;
    debkeydata[handle].reflection_scale = scale;
  }
}

static inline void DebrisSetTrigger(i32 handle, i32 first, i32 second,
                                    f32 third) {
  if (handle != -1) {
    debkeydata[handle].trigger_first = first;
    debkeydata[handle].trigger_second = second;
    debkeydata[handle].switch_variable = third;
  }
}

static inline void AddDebrisEffectToStack(DEBRISKEY *key) {
  if (debris_keystack != NULL) {
    debris_keystack->next = key;
  }
  key->previous = debris_keystack;
  debris_keystack = key;
}

// FUNCTION: LEGOBATMAN 0x0057d8b0
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
  i32 i;
  DEBRIS_INFO *effect;
  i32 newly_allocated;
  i32 key_index;
  f32 now;
  newly_allocated = 0;
  if (effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
    return;
  }
  DebrisInfoLock(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    effecttypes[effect_index].disabled = 0;
    return;
  }

  if (*handle == -1) {
    *handle = DebAlloc();
    newly_allocated = 1;
  }
  key_index = *handle;
  if (key_index == -1) {
    effecttypes[effect_index].disabled = 0;
    return;
  }

  now = effect->time_group == 4 ? panelglobaltime : globaltime;
  FUN_0055bb80(key_index);
  debkeydata[key_index].effect_index = (i16)(effect_index);
  debkeydata[key_index].finite = 0;
  DebrisStartOffset(key_index, effect->emission_start_offset);
  debkeydata[key_index].generator = g_gensorttab_95deec[effect->generator_type];
  debkeydata[key_index].momentum_adjuster =
      g_gencodetab_95df20[effect->momentum_adjustment_type];
  debkeydata[key_index].finite_count = 0;
  debkeydata[key_index].emitter_rotation_x = 0;
  debkeydata[key_index].emitter_rotation_y = 0;
  debkeydata[key_index].sphere_index = 0;
  debkeydata[key_index].sphere_next_time = 0.0f;
  for (i = 0; i < debtab[effect_index]->process_spheres; ++i) {
    debkeydata[key_index].process_spheres[i].time = -1.0f;
  }
  debkeydata[key_index].emission_position.x = 0.0f;
  debkeydata[key_index].emission_position.y = 0.0f;
  debkeydata[key_index].emission_position.z = 0.0f;
  debkeydata[key_index].momentum.x = 0.0f;
  debkeydata[key_index].momentum.y = 0.0f;
  debkeydata[key_index].momentum.z = 0.0f;
  debkeydata[key_index].emitter_momentum.x = 0.0f;
  debkeydata[key_index].emitter_momentum.y = 0.0f;
  debkeydata[key_index].emitter_momentum.z = 0.0f;
  debkeydata[key_index].portal_room = -1;
  debkeydata[key_index].orientation_flags = 7;
  debkeydata[key_index].gscene = NULL;
  debkeydata[key_index].orientation_dirty = 0.0f;
  debkeydata[key_index].cutoff_distance = 999999.0f;
  debkeydata[key_index].process_collision_sound = 0;
  debkeydata[key_index].last_update_time = now;
  debkeydata[key_index].runtime_created = 1;
  debkeydata[key_index].user_data = NULL;
  debkeydata[key_index].custom_facing = 0;
  if (debkeydata[key_index].emission_end_time < now) {
    debkeydata[key_index].emission_epoch =
        debkeydata[key_index].emission_end_time;
  } else {
    debkeydata[key_index].emission_epoch = now;
  }
  debkeydata[key_index].emission_disabled = 0;

  switch (effect->particle_type) {
  case 3:
    debkeydata[key_index].render_priority = 40000;
    break;
  case 7:
    debkeydata[key_index].render_priority = 20000;
    break;
  case 2:
    debkeydata[key_index].render_priority = 50000;
    break;
  default:
    debkeydata[key_index].render_priority = 30000;
    break;
  }
  for (i = 0; i < 4; ++i) {
    debkeydata[key_index].collision_timers[i] = 9999;
    if (effect->sound_data[i * 3] != -1 && effect->sound_data[i * 3] != 9998) {
      if (effect->sound_data[i * 3 + 1] == 4 ||
          effect->sound_data[i * 3 + 1] == 3) {
        debkeydata[key_index].collision_timers[i] = 1;
      }
      debkeydata[key_index].process_collision_sound = 1;
    }
  }
  DebrisEmitterPos(key_index, x, y, z);
  DebrisEmitterOrientation(key_index, 0, 0, 0);
  DebrisOrientation(key_index, 0, 0);
  DebrisReflectionOrientation(key_index, 0, 0, 0, 0.9f);
  DebrisSetTrigger(key_index, 0, -1, 0);
  if (newly_allocated) {
    AddDebrisEffectToStack(debkeydata + key_index);
  }
  debkeydata[key_index].allocation_locked = 0;
  effecttypes[effect_index].disabled = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00674bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

class SfxThingManager : public ThingManager {
public:
  SfxThingManager();
  virtual ~SfxThingManager();
};

// GLOBAL: LEGOBATMAN 0x00ad2a50
extern SfxThingManager *g_sfxThingManager;

// FUNCTION: LEGOBATMAN 0x00674bf0
SfxThingManager::SfxThingManager() { g_sfxThingManager = this; }

// FUNCTION: LEGOBATMAN 0x00674c10
SfxThingManager::~SfxThingManager() { g_sfxThingManager = 0; }

// FUNCTION: LEGOBATMAN 0x00674c30
void Unk_00674c30(void) {}

// FUNCTION: LEGOBATMAN 0x00674c40
void Unk_00674c40(void) {}

// FUNCTION: LEGOBATMAN 0x00674c50
void SfxThingManager_Create(void) { g_sfxThingManager = new SfxThingManager(); }

// SYNTHETIC: LEGOBATMAN 0x00674cd0 SfxThingManager::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00674d00
void Unk_00674d00(void) {}

// FUNCTION: LEGOBATMAN 0x00675430
void LoadSpecialSfxFile(WORLDINFO *world) {
  char path[256];
  sprintf(path, "%s.sfx", world->config_file);
  if (NuFileExists(path)) {
    SpecialSfxLoad(path, world);
  }
}

struct Unk675ab0B {
  char pad0[0x24];
  char *p24;
};
struct Unk675ab0Obj {
  char pad0[0x50];
  int *p50;
  Unk675ab0B *p54;
};

i32 RotDiff(u16 current, u16 target);
void NuVecSub(NUVEC *out, NUVEC *a, NUVEC *b);
void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);
extern "C" void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);
void NuVecScale(NUVEC *out, NUVEC *v, f32 s);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x006756d0
static void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  i32 d = RotDiff(*(u16 *)(obj + 0x15aa), *(u16 *)(obj + 0x246));
  a = *in;
  NuVecSub(&b, &a, (NUVEC *)(obj + 0x5c));
  NuVecRotateY(&c, &b, -d);
  NuVecAdd(&c, &c, (NUVEC *)(obj + 0x8c));
  NuVecSub(&b, &a, &c);
  NuVecScale(&b, &b, 1.0f / FRAMETIME);
  out->x -= b.x;
  out->z -= b.z;
}

// FUNCTION: LEGOBATMAN 0x00675ab0
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals,
                 int count) {
  int n = 0;
  int j = 0;
  int off = 0x38;
  do {
    if (n >= count)
      break;
    char *d = obj->p54->p24;
    int idx = d[j + 0x30];
    if (idx == -1)
      break;
    if (obj->p50[idx + 5] != 0) {
      out[n] = (char *)obj + idx * 64 + 0xbc8;
      if (flags)
        flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
      if (vals)
        vals[n] = *(f32 *)(obj->p54->p24 + off);
      n++;
    }
    j++;
    off += 4;
  } while (off < 0x48);
  return n;
}

struct Obj0065cc10;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 id_PENGUIN_UBOAT;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
extern "C" f32 NuVecNorm(NUVEC *out, NUVEC *v);
i32 ClimbType_Allowed(void *obj, u32 type);
f32 Obj_GetAnimSpeed(Obj0065cc10 *obj);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" i32 NewRayCastScaleYMask(NUVEC *position, NUVEC *movement,
                                    f32 radius, f32 scale_y, i32 scan_flags,
                                    u32 terrain_mask);
extern "C" void PlatOnOff(i32 index, i32 enabled);
void FUN_00643e20(char *obj, f32 *out, f32 *add);
void PushAway(NUVEC *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);

// Vehicle/beast/cannon contact pass: gathers up to 8 contact points (the held
// object, the grabbed item, the linked object's hit points) and pushes the
// object away from each one with a ray cast.
struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00675b60
void FUN_00675b60(GameObject_s *obj_, i32 a2, i32 a3, i32 a4) {
  char *obj = (char *)obj_;
  f32 vals[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *ptrs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 flags[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 kind[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *list2[3] = {obj, 0, 0};
  i32 count2 = 1;
  i32 n;
  NUVEC v, d, nrm, hit, out;
  NUVEC points[8];
  f32 t;

  if (*(u8 *)(obj + 0x258) == 0 || *(u8 *)(obj + 0x254) == 0)
    return;
  n = 0;
  signed char hold = *(signed char *)(obj + 0x9db);
  if (hold != -1 && (hold == g_unk009605a8 || hold == g_unk009605ac))
    return;
  if (a3 != 0) {
    if (!(*(u8 *)(obj + 0x1fc) & 0x80))
      return;
    if (g_unk00960574 == -1 || hold != g_unk00960574)
      return;
    signed char s =
        *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x214);
    if (s == -1 || (*(i32 **)(obj + 0x50))[s + 5] == 0)
      return;
    vals[0] = 0.075f;
    ptrs[0] = obj + s * 64 + 0xbc8;
    flags[0] = 1;
    n = 1;
  } else if (a2 != 0) {
    FUN_00643e20(obj, &out.x, &points[0].x);
    vals[0] = 0.1f;
    ptrs[0] = &points[0];
    flags[0] = 1;
    n = 1;
  } else {
    if (a4 != 0 ||
        ((*(u8 *)(obj + 0x1fc) & 0x80) && LEGOCONTEXT_SPECIALMOVE != -1 &&
         hold == LEGOCONTEXT_SPECIALMOVE && *(u8 *)(obj + 0x9d9) != -1)) {
      char *held = *(char **)(obj + 0x9a8);
      if (held != 0 && (*(u8 *)(held + 0x1310) & 0x20)) {
        i32 s = *(signed char *)(*(char **)(*(char **)(held + 0x54) + 0x24) +
                                 0x214);
        if (s != -1 && (*(i32 **)(held + 0x50))[s + 5] != 0) {
          vals[0] = 0.125f;
          ptrs[0] = held + s * 64 + 0xbc8;
          flags[0] = 3;
          n = 1;
        }
      }
      list2[1] = held;
      count2 = 2;
    }
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
      *(u16 *)(obj + 0x15b0) == id_PENGUIN_UBOAT && g_unk00aca588 != 0) {
    if (*(u8 **)(obj + 0x114c) != 0 && (*(u8 **)(obj + 0x114c))[0] != 0 &&
        *(f32 *)(*(u8 **)(obj + 0x114c) + 8) >= 0.4f) {
      for (i32 k = 0; k < (*(u8 **)(obj + 0x114c))[0]; k++) {
        if (n < 8) {
          ptrs[n] = *(u8 **)(obj + 0x114c) + (n * 3 + 15) * 4;
          vals[n] = 0.0f;
          flags[n] = 2;
          kind[n] = 1;
          n++;
        }
      }
    }
  }
  if (*(i32 *)(obj + 0x1164) != 0 && *(void **)(obj + 0x1160) != 0)
    list2[count2++] = *(void **)(obj + 0x1160);
  n += FUN_00675ab0((Unk675ab0Obj *)obj, ptrs + n, flags + n, vals + n, 8 - n);
  for (i32 i = 0; i < n; i++) {
    char *p = (char *)ptrs[i];
    if ((f32)kind[i] <= 0.0f)
      kind[i] = 3;
    if (p == 0)
      continue;
    i32 mode = 1;
    if (*(i16 *)(obj + 0x15bc) != -1) {
      signed char s =
          *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x222);
      if (s != -1 && (*(i32 **)(obj + 0x50))[s + 5] != 0)
        mode = 0x21;
    }
    PushAway((NUVEC *)p, vals[i], 0, 0, 0, (i32)list2, count2, 2.0f, mode);
    if (flags[i] == 0)
      continue;
    if (!(*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(obj + 0x1414) & 0x400) &&
        !(*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) &
          0x1000)) {
      if (*(i32 *)(obj + 0x1164) != 2 || *(i32 *)(obj + 0x1160) == 0)
        continue;
    }
    i32 flat;
    if (flags[i] == 1) {
      v = *(NUVEC *)(obj + 0x80);
      if (*(f32 *)(obj + 0x21c) != 2000000.0) {
        f32 half = vals[i] * 0.5;
        if (((NUVEC *)p)->y - half < *(f32 *)(obj + 0x21c))
          continue;
      }
      flat = 0;
    } else {
      v.x = *(f32 *)(obj + 0x80);
      v.y = flags[i] == 4 ? ((NUVEC *)p)->y : *(f32 *)(obj + 0x84);
      flat = 1;
      v.z = *(f32 *)(obj + 0x88);
    }
    NuVecSub(&d, (NUVEC *)p, &v);
    if (flat)
      d.y = 0.0f;
    NuVecNorm(&nrm, &d);
    NuVecScale(&nrm, &nrm, vals[i]);
    NuVecAdd(&d, &d, &nrm);
    u16 plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 0);
    if (NewRayCastScaleYMask(&v, &d, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f)) {
      NuVecAdd(&hit, &v, &d);
      t = (f32)kind[i];
      if (a3 != 0) {
        if (ClimbType_Allowed(obj, NewRayCastGetImpactTerrainType()) != 0)
          continue;
        t = Obj_GetAnimSpeed((Obj0065cc10 *)obj) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 1.25;
      }
      char *who = obj;
      if (*(i32 *)(obj + 0x1164) == 2 && *(char **)(obj + 0x1160) != 0)
        who = *(char **)(obj + 0x1160);
      PushAway(&hit, 10.0f, 0, 0, (i32)who, 0, 0, t, 0x41);
    }
    plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 1);
  }
}

NUFPAR *NuFParCreate(char *file);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
i32 CharIDFromName(char *name);
i32 ActionFromName(const char *name);

typedef struct CHARPIVOT_s {
  i16 action;       // 0x00
  i16 locator;      // 0x02
  f32 start_frame;  // 0x04
  f32 end_frame;    // 0x08
  i16 character_id; // 0x0c
  u16 pad;
} CHARPIVOT;

// GLOBAL: LEGOBATMAN 0x00ad2a54
static CHARPIVOT *CharPivot;

#include "anim_unk.h"

void Unk631040(struct Unk631040Obj *obj, f32 *m, nuvec_s *out);

struct Unk6757a0Ctx {
  char pad0[0xa8];
  f32 fa8;
  char padac[4];
  f32 fb0;
  char padb4[0x13c - 0xb4];
  u32 flags;
  char pad140[0x20c - 0x140];
  signed char loc0;
  signed char loc1;
  char pad20e[0x230 - 0x20e];
  u8 state;
};
struct Unk6757a0Data {
  char pad0[0x24];
  Unk6757a0Ctx *ctx;
};

// FUNCTION: LEGOBATMAN 0x006754c0
void CharPivot_Init(char *file, VARIPTR *buf) {
  i32 count = 0;
  CharPivot = 0;
  if (file == 0)
    return;
  NUFPAR *parser = NuFParCreate(file);
  if (parser == 0)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  CharPivot = (CHARPIVOT *)buf->addr;
  while (NuFParGetLine(parser)) {
    CharPivot[count].start_frame = 0.0f;
    CharPivot[count].end_frame = 0.0f;
    CharPivot[count].character_id = -1;
    CharPivot[count].action = -1;
    CharPivot[count].locator = -1;
    while (NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "character") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].character_id = CharIDFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "action") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].action = ActionFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
        i32 locator = NuFParGetInt(parser);
        if (locator >= 0 && locator < 20)
          CharPivot[count].locator = locator;
      } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
        CharPivot[count].start_frame = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
        CharPivot[count].end_frame = NuFParGetFloat(parser);
      }
    }
    if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1)
      count++;
  }
  NuFParDestroy(parser);
  if (count > 0) {
    CharPivot[count].character_id = -1;
    buf->addr += (count + 1) * sizeof(CHARPIVOT);
  } else {
    CharPivot = 0;
  }
}
// FUNCTION: LEGOBATMAN 0x006757a0
void FUN_006757a0(struct JObj *object, NUVEC *out) {
  char *obj = (char *)object;
  NUVEC a;
  NUVEC b;
  f32 bb[12];
  i32 s;
  f32 t;
  i32 k;
  if (*(u16 *)(obj + 0x246) == *(u16 *)(obj + 0x15aa)) {
    return;
  }
  s = 0;
  if (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state != 0 &&
      (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->flags & 0x200000) != 0) {
    Unk631040((struct Unk631040Obj *)obj, 0, (nuvec_s *)bb);
    b.x = (bb[0] + bb[3]) * 0.5;
    s = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state;
    b.z = (bb[2] + bb[5]) * 0.5;
    a.x = (bb[6] + bb[9]) * 0.5;
    a.z = (bb[8] + bb[11]) * 0.5;
  } else {
    k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc0;
    if (k != -1) {
      if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) == 0) {
        return;
      }
      if ((obj[0x1310] & 0x20) == 0) {
        return;
      }
      a.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
      s = 2;
      a.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      b = a;
      k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc1;
      if (k != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) != 0) {
        b.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
        s = 4;
        b.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      }
    }
  }
  if (s != 0) {
    if (s == 1) {
      t = 0.5f;
    } else if (s == 2) {
      t = 0.0f;
    } else if (s == 3) {
      t = 1.0f;
    } else {
      t = (NuFsqrt(*(f32 *)(obj + 0x68) * *(f32 *)(obj + 0x68) +
                   *(f32 *)(obj + 0x70) * *(f32 *)(obj + 0x70)) -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8) /
          (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fb0 -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8);
      t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
      if (s == 5) {
        t = 1.0f - t;
      }
    }
    a.x = t * (b.x - a.x) + a.x;
    a.z = a.z + (b.z - a.z) * t;
    Unk_006756d0(obj, &a, out);
  }
  if (s == 0) {
    if (CharPivot != 0) {
      CHARPIVOT *e = CharPivot;
      if (e->character_id != -1) {
        for (;;) {
          if (*(i16 *)(obj + 0x15b0) == e->character_id) {
            if (e->action == -1) {
              break;
            }
            f32 *f = AnimPlaying((ANIMPACKET_s *)(obj + 8), e->action, 1, 1);
            if (f != 0 && *f >= e->start_frame && *f <= e->end_frame) {
              break;
            }
          }
          e++;
          if (e->character_id == -1) {
            return;
          }
        }
        if (e->locator == -1) {
          u16 v = *(u16 *)(obj + 0x15aa);
          *(u16 *)(obj + 0x246) = v;
          *(u16 *)(obj + 0x5a) = v;
          *(u16 *)(obj + 0x58) = v;
          return;
        }
        if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + e->locator * 4) != 0 &&
            (obj[0x1310] & 0x20) != 0) {
          Unk_006756d0(obj, (NUVEC *)(obj + e->locator * 0x40 + 0xbc8), out);
        }
      }
    }
  }
}

#include "../nu2api/nu3d/nuhspecial.h"

extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path);
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);
int NuSpecialExistsFn(nuhspecial_s *sp);
extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, int index);

// Slot order from the PC vtable at 0x0085d75c (src/batman/worldmap_unk.cpp).
class InteractiveDisplay {
public:
  virtual void InitializePerm(char *name, variptr_u *buffer,
                              variptr_u *buffer_end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);   // 1
  virtual void ActivateLevel(WORLDINFO_s *world);     // 2
  virtual void DumpLevel(WORLDINFO_s *world);         // 3
  virtual i32 GetDoesLevelLoadRender() const;         // 4
  virtual const char *GetClassNameA() const;          // 5
  virtual i32 GetUsesStrobePattern() const;           // 6
  virtual i32 GetUsesWhiteNoise() const;              // 7
  virtual i32 GetUsesInterlacePattern() const;        // 8
  virtual i32 GetUsesOverlayTexture() const;          // 9
  virtual void Update(f32 dt);                        // 10
  virtual void Render();                              // 11
  virtual i32 ShouldUpdate() const;                   // 12
  virtual i32 IsVisible() const;                      // 13
  virtual i32 RenderWhenPaused() const;               // 14
  virtual i32 IsCameraTarget() const;                 // 15
  virtual i32 IsInteractiveMode() const;              // 16

  u8 pad4[0x10 - 4];
  char level_name[0x224 - 0x10]; // 0x10
  u8 pad224[0x340 - 0x224];
  i32 i340; // 0x340
  u8 pad344[4];
  i32 i348; // 0x348
  f32 f34c; // 0x34c
  f32 f350; // 0x350
  u8 pad354[0x8b0 - 0x354];
  i32 i8b0; // 0x8b0
  u8 pad8b4[0x8bc - 0x8b4];
  f32 f8bc; // 0x8bc
  f32 f8c0; // 0x8c0
  u8 pad8c4[0x8f4 - 0x8c4];
  f32 f8f4; // 0x8f4
  u8 pad8f8[0x930 - 0x8f8];
  f32 f930; // 0x930
  f32 f934; // 0x934
  f32 f938; // 0x938
  u8 pad93c[0x958 - 0x93c];
};

class WorldMapBase : public InteractiveDisplay {
public:
  virtual f32 Slot17();                     // 17
  virtual void InitializeItems(char *name); // 18
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  // 22: name of the i-th pointer special
  virtual char *GetPointerSpecialName(WORLDINFO_s *world, int pointer) const;
  void InitializeLevel(WORLDINFO_s *world);
  void InitializePerm(char *name, variptr_u *buffer, variptr_u *buffer_end);

  nugscn_s *pointer_scene; // 0x958
  void *pointer_mtls[3];   // 0x95c
  void *p968[3];           // 0x968
  void *material;          // 0x974
};

struct numtl_s;
class DynamicMaterialManager {
public:
  numtl_s *GetMaterial(char const *a, char const *b, int c);
  // GLOBAL: LEGOBATMAN 0x00ad2af8
  static DynamicMaterialManager m_oSingleton;
};

// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
extern f32 g_unk00968c74;

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    pointer_scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    pointer_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(pointer_scene, &special, GetPointerSpecialName(world, i),
                    0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00679ca0
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  f8c0 = 1.0f;
  f8bc = 1.0f;
  f8f4 = 2.0f;
  f934 = 0.5f;
  f930 = 0.5f;
  f938 = 0.0f;
  i348 = 0;
  i8b0 = 0;
  InitializeItems(name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  material = DynamicMaterialManager::m_oSingleton.GetMaterial(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  pointer_scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(p968));
  i340 = 1;
}

// GLOBAL: LEGOBATMAN 0x0095da90
extern DEBRIS_INFO DebrisNullEffect;
// GLOBAL: LEGOBATMAN 0x0095deb8
extern i32 update_debris_enabled;
// GLOBAL: LEGOBATMAN 0x0095debc
extern i32 g_unk0095debc;
// GLOBAL: LEGOBATMAN 0x0095dec0
extern f32 g_debrisSetterF32;
// GLOBAL: LEGOBATMAN 0x0095dec4
extern i32 debrischunks;
// GLOBAL: LEGOBATMAN 0x0095dec8
extern i32 debrischunksglass;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x0095dedc
extern i32 debrisseed;
// GLOBAL: LEGOBATMAN 0x0095dee0
extern i32 DebrisSuspendDrawObjectSwitch;
// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x0095dee8
extern i32 debris_detail_level;
// GLOBAL: LEGOBATMAN 0x0095deec
extern DEBRISGENERATOR g_gensorttab_95deec[13];
// GLOBAL: LEGOBATMAN 0x0095df20
extern DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[7];
// GLOBAL: LEGOBATMAN 0x0095df3c
extern i32 g_unk0095df3c;
// GLOBAL: LEGOBATMAN 0x0095df40
extern i32 debris_update_delay;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
extern DEBRIS_CHUNK_CONTROL *debris_chunk_controls;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x00a28c78
extern f32 globaltime;
// GLOBAL: LEGOBATMAN 0x00a28c7c
extern f32 panelglobaltime;
// GLOBAL: LEGOBATMAN 0x00a28c80
extern f32 debris_render_global_time;
// GLOBAL: LEGOBATMAN 0x00a28c84
extern f32 debris_render_panel_time;
// GLOBAL: LEGOBATMAN 0x00a28c88
extern i32 globalframes;
// GLOBAL: LEGOBATMAN 0x00a28c8c
extern u32 debris_trash_space;
// GLOBAL: LEGOBATMAN 0x00a28c90
extern u32 debris_trash_size;
// GLOBAL: LEGOBATMAN 0x00a28c94
extern i32 debris_setup_called;
// GLOBAL: LEGOBATMAN 0x00a28c98
extern i32 DebrisArenaInitialized;
// GLOBAL: LEGOBATMAN 0x00a28c9c
extern nuvec_s *g_cameraEmitterPos;
// GLOBAL: LEGOBATMAN 0x00a28ca0
extern i16 *freedebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cac
extern struct debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 debinf_count;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRIS_INFO **debtab;
// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;
// GLOBAL: LEGOBATMAN 0x00a28cc0
extern debris_key_s *debkeydata;
// GLOBAL: LEGOBATMAN 0x00a28cc4
extern DEBRISKEY *debris_keystack;
// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;

// GLOBAL: LEGOBATMAN 0x0095da90
DEBRIS_INFO DebrisNullEffect = {"null",
                                0,
                                0,
                                0,
                                0,
                                100,
                                60,
                                0.0f,
                                1.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                0,
                                0,
                                0,
                                0,
                                40000.0f,
                                0.0f,
                                25.0f,
                                0.0f,
                                0.0f,
                                0.5f,
                                1.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                {0.0f},
                                {0.0f},
                                {0.0f},
                                0.0f,
                                1.0f,
                                0,
                                0,
                                0,
                                {0.0f},
                                0.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                {{0.0f, 64, 64, 64}, {1.0f}},
                                {{0.0f, 64.0f}, {1.0f}},
                                0.125f,
                                0.125f,
                                0.0f,
                                500.0f,
                                {{0.0f, 500.0f}, {1.0f, 500.0f}},
                                {{0.0f, 500.0f}, {1.0f, 500.0f}},
                                -360.0f,
                                360.0f,
                                {{0.0f}, {1.0f}},
                                {{0.0f}, {1.0f}},
                                {{0.0f}, {1.0f}},
                                0.0f,
                                0.0f,
                                256.0f,
                                256.0f,
                                0,
                                0.0f,
                                {{0.0f}, {1.0f}},
                                0,
                                0,
                                3,
                                0,
                                4.0f,
                                {1.0f, 1.0f, 1.0f},
                                1.0f,
                                0.1f,
                                0.0f,
                                {{0.0f}, {1.0f, 1.0f}},
                                {{0.0f}, {1.0f, 1.0f}},
                                {{0.0f}, {1.0f, 1.0f}},
                                {-1, -1, -1, -1, -1, -1, -1, -1},
                                {-1, 0, 0, -1, 0, 0, -1, 0, 0, -1},
                                0,
                                0,
                                0,
                                0,
                                0.0f,
                                0.0f,
                                0.5f,
                                1.0f};
// GLOBAL: LEGOBATMAN 0x0095deb8
i32 update_debris_enabled = 1;
// GLOBAL: LEGOBATMAN 0x0095debc
i32 g_unk0095debc = 1;
// GLOBAL: LEGOBATMAN 0x0095dec0
f32 g_debrisSetterF32 = 0.016666668f;
// GLOBAL: LEGOBATMAN 0x0095dec4
i32 debrischunks = 256;
// GLOBAL: LEGOBATMAN 0x0095dec8
i32 debrischunksglass = 32;
// GLOBAL: LEGOBATMAN 0x0095ded4
i32 EDPP_SCALE_TYPES = 20;
// GLOBAL: LEGOBATMAN 0x0095ded8
i32 EDPP_MAX_DMADEBTYPES = 64;
// GLOBAL: LEGOBATMAN 0x0095dedc
i32 debrisseed = 6031769;
// GLOBAL: LEGOBATMAN 0x0095dee0
i32 DebrisSuspendDrawObjectSwitch = -1;
// GLOBAL: LEGOBATMAN 0x0095dee4
f32 debris_thinning_level = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095dee8
i32 debris_detail_level = 4;
// GLOBAL: LEGOBATMAN 0x0095deec
DEBRISGENERATOR g_gensorttab_95deec[13] = {
    (DEBRISGENERATOR)GenDebIndex,
    (DEBRISGENERATOR)FUN_0055cbf0,
    (DEBRISGENERATOR)FUN_0055cbf0,
    (DEBRISGENERATOR)FUN_0055cbf0,
    (DEBRISGENERATOR)FUN_0055cbf0,
    (DEBRISGENERATOR)FUN_0055cbf0,
    (DEBRISGENERATOR)GenDebIndexRadial,
    (DEBRISGENERATOR)GenDebIndexRadialRotor,
    (DEBRISGENERATOR)GenDebIndexSpheroid,
    (DEBRISGENERATOR)GenDebIndexBounceY,
    (DEBRISGENERATOR)GenDebIndexBounceXZ,
    (DEBRISGENERATOR)GenDebIndexImprovedRadial,
    (DEBRISGENERATOR)GenDebIndexRadialStar,
};
// GLOBAL: LEGOBATMAN 0x0095df20
DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[7] = {0,
                                                 FUN_0055cc10,
                                                 GenDebMomAdjFromPosRev,
                                                 FUN_0055cc80,
                                                 FUN_0055cca0,
                                                 GenDebMomAdjFromPosRevTree,
                                                 GenDebMomAdjFromPosAll};
// GLOBAL: LEGOBATMAN 0x0095df3c
i32 g_unk0095df3c = 6;
// GLOBAL: LEGOBATMAN 0x0095df40
i32 debris_update_delay = 3;
// GLOBAL: LEGOBATMAN 0x00968c74
f32 g_unk00968c74 = 4.0f;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
DEBRIS_CHUNK_CONTROL *debris_chunk_controls = 0;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
i32 freedebchkptr = 0;
// GLOBAL: LEGOBATMAN 0x00a28c6c
i32 debris_suspended = 0;
// GLOBAL: LEGOBATMAN 0x00a28c78
f32 globaltime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a28c7c
f32 panelglobaltime = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a28c80
f32 debris_render_global_time = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a28c84
f32 debris_render_panel_time = 0.0f;
// GLOBAL: LEGOBATMAN 0x00a28c88
i32 globalframes = 0;
// GLOBAL: LEGOBATMAN 0x00a28c8c
u32 debris_trash_space = 0;
// GLOBAL: LEGOBATMAN 0x00a28c90
u32 debris_trash_size = 0;
// GLOBAL: LEGOBATMAN 0x00a28c94
i32 debris_setup_called = 0;
// GLOBAL: LEGOBATMAN 0x00a28c98
i32 DebrisArenaInitialized = 0;
// GLOBAL: LEGOBATMAN 0x00a28c9c
nuvec_s *g_cameraEmitterPos = 0;
// GLOBAL: LEGOBATMAN 0x00a28ca0
i16 *freedebkeys = 0;
// GLOBAL: LEGOBATMAN 0x00a28cac
struct debris_part_header_s **DmaDebTypes = 0;
// GLOBAL: LEGOBATMAN 0x00a28cb0
i32 maxdebkeys = 0;
// GLOBAL: LEGOBATMAN 0x00a28cb4
i32 debinf_count = 0;
// GLOBAL: LEGOBATMAN 0x00a28cb8
DEBRIS_INFO **debtab = 0;
// GLOBAL: LEGOBATMAN 0x00a28cbc
DEBRIS_INFO *effecttypes = 0;
// GLOBAL: LEGOBATMAN 0x00a28cc0
debris_key_s *debkeydata = 0;
// GLOBAL: LEGOBATMAN 0x00a28cc4
DEBRISKEY *debris_keystack = 0;
// GLOBAL: LEGOBATMAN 0x00a28cc8
DebScale *debscale = 0;
