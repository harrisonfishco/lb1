// gameapi/parts_unk.c: a part of gameapi/debrisall_unk.c; file name unproven.

#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>

#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/nuvec4.h"
#include "../nu2api/numusic/numusic_types.h"
#include "edpart_unk.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numusic/debris_types.h"
#include "edtools/edpp_unk.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h

void DebrisSetRoomID(i32, struct nugscn_s *);

extern struct nugscn_s *EdppPageScenes[8];

void DebrisSetFacing(i32, u8, i16, i16);

void DebrisReflectionOrientation(i32, i16, i16, f32, f32);

void DebrisSetTrigger(i32, i32, i32, f32);

void DebrisStartOffsetEx(struct debris_key_s *, f32);

void DebrisEmitterOrientation(i32, i16, i16, i16);

void DebrisOrientation(i32, i16, i16);

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include <string.h>

typedef struct DdMaterial {
  char pad0[0x74];
  i16 texture_id;
} DdMaterial;
typedef struct PC_EDGRACLUMP PC_EDGRACLUMP;
typedef struct PC_EDGRAINDIVIDUAL PC_EDGRAINDIVIDUAL;

// GLOBAL: LEGOBATMAN 0x0095df44
f32 debris_render_scale = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095df48
extern i32 *g_unk0095df48 = g_unk00a28cf8;
// GLOBAL: LEGOBATMAN 0x0095df50
i32 g_unk0095df50 = 100;
// GLOBAL: LEGOBATMAN 0x0095df54
i32 edgra_last_clump_in_buffer = -1;
// GLOBAL: LEGOBATMAN 0x0095df58
f32 edgra_global_fadein = 15.0f;
// GLOBAL: LEGOBATMAN 0x0095df5c
f32 edgra_global_fadeout = 25.0f;
// GLOBAL: LEGOBATMAN 0x0095df60
i32 edgra_clumpthin = 1;
// GLOBAL: LEGOBATMAN 0x0095df64
i32 edgra_elementthin = 1;
// GLOBAL: LEGOBATMAN 0x0095e060
i32 g_unk0095e060 = 1;
// GLOBAL: LEGOBATMAN 0x009e9540
void *edgra_page_terrain[8] = {0};
// GLOBAL: LEGOBATMAN 0x009eaef8
EDPP_PARTICLE edpp_ptls[512] = {0};
// GLOBAL: LEGOBATMAN 0x009f7aa0
EDANIM_PARAM AnimParams[64] = {0};

NUSOUNDINFO *g_soundInfo = 0;
// GLOBAL: LEGOBATMAN 0x00a0f880
__declspec(align(16)) NUMTX xzfacingmtx;
// GLOBAL: LEGOBATMAN 0x00a28a90
void *edgra_page_scene[8] = {0};
// GLOBAL: LEGOBATMAN 0x00a28ccc
i32 debris_rt = 0;
// GLOBAL: LEGOBATMAN 0x00a28cd0
i32 debris_render_group = 0;
// GLOBAL: LEGOBATMAN 0x00a28cd4
i32 forced_debris_thinning = 0;
// GLOBAL: LEGOBATMAN 0x00a28cd8
i32 debris_sort_this_stack = 0;
// GLOBAL: LEGOBATMAN 0x00a28cdc
i32 debris_update_this_stack = 0;
// GLOBAL: LEGOBATMAN 0x00a28ce0
i32 g_renderingDebris = 0;
// GLOBAL: LEGOBATMAN 0x00a28ce8
i32 DebrisGlassInitialized = 0;
// GLOBAL: LEGOBATMAN 0x00a28cec
i32 edanim_params_used = 0;
// GLOBAL: LEGOBATMAN 0x00a28cf0
i32 edanim_emitrotz = 0;
// GLOBAL: LEGOBATMAN 0x00a28cf4
i32 edanim_emitroty = 0;
// GLOBAL: LEGOBATMAN 0x00a28cfc
i32 edbits_editmode = 0;
// GLOBAL: LEGOBATMAN 0x00a28d00
void *unk_00a28d00 = 0;
// GLOBAL: LEGOBATMAN 0x00a28d04
struct nugscn_s *edbits_things_scene = 0;
// GLOBAL: LEGOBATMAN 0x00a28d08
void *unk_00a28d08 = 0;
// GLOBAL: LEGOBATMAN 0x00a28d0c
i32 edbits_anim_page = 0;
// GLOBAL: LEGOBATMAN 0x00a28d10
i32 EdppTypesError = 0;
// GLOBAL: LEGOBATMAN 0x00a28d18
char edbits_level_filename[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a28e18
char edbits_general_save_directory[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a28f18
char edbits_general_save_name[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a29018
char edbits_general_save_extension[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a29118
char edbits_level_save_directory[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a29218
char edbits_level_save_name[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a29318
char edbits_level_save_extension[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a29418
char edbits_datapath[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a2951c
i32 EdgraMaxClumps = 0;
// GLOBAL: LEGOBATMAN 0x00a29520
i32 EdgraMaxIndividualClumps = 0;
// GLOBAL: LEGOBATMAN 0x00a29524
i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP = 0;
// GLOBAL: LEGOBATMAN 0x00a29528
PC_EDGRACLUMP *GrassClumps = 0;
// GLOBAL: LEGOBATMAN 0x00a2952c
PC_EDGRAINDIVIDUAL *IndGrassClumps = 0;
// GLOBAL: LEGOBATMAN 0x00a29530
i32 *IndGrassClumpsUsed = 0;
// GLOBAL: LEGOBATMAN 0x00a29534
i32 edgra_ind_clumps_used = 0;
// GLOBAL: LEGOBATMAN 0x00a29538
i32 edgra_units_used = 0;
// GLOBAL: LEGOBATMAN 0x00a2953c
i32 edgra_clumps_used = 0;
// GLOBAL: LEGOBATMAN 0x00a29540
void *edgra_mtxbuffer = 0;
// GLOBAL: LEGOBATMAN 0x00a29544
void *edgra_vecbuffer = 0;
// GLOBAL: LEGOBATMAN 0x00a29548
void *edgra_free_vecbuffer = 0;
// GLOBAL: LEGOBATMAN 0x00a2954c
i32 EdppUseMemcard = 0;
// GLOBAL: LEGOBATMAN 0x00a29550
i32 g_unk00a29550 = 0;
// GLOBAL: LEGOBATMAN 0x00a29554
i32 edpp_num_orphans = 0;
// GLOBAL: LEGOBATMAN 0x00a29558
i32 edpp_types_used = 0;
// GLOBAL: LEGOBATMAN 0x00a2955c
i32 g_unk00a2955c = 0;
// GLOBAL: LEGOBATMAN 0x00a29560
i32 g_unk00a29560 = 0;
// GLOBAL: LEGOBATMAN 0x00a29564
i32 g_unk00a29564 = 0;
// GLOBAL: LEGOBATMAN 0x00a2957c
struct nuvec_s g_listenerLoopPosition = {0};
// GLOBAL: LEGOBATMAN 0x00a29588
i32 g_unk00a29588 = 0;
// GLOBAL: LEGOBATMAN 0x00a2958c
i32 g_unk00a2958c = 0;

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057dd20
void AddRotatedDebrisEffect(i32 *handle, i32 effect, f32 x, f32 y, f32 z,
                            i16 rotation_x, i16 rotation_y) {
  AddDebrisEffect(handle, effect, x, y, z);
  DebrisEmitterOrientation(*handle, rotation_x, rotation_y, 0);
}

typedef struct Unk57faSlot {
  i32 id;
  char pad4[0x2d0 - 4];
  i8 owner;
  char pad2d1[3];
} Unk57faSlot;

typedef struct DebrisKeyView {
  char pad0[0x186];
  u16 previous_particle_count;
  char pad188[6];
  u16 particle_count;
  char pad190[0x1c8 - 0x190];
  struct DebrisKeyView *previous;
} DebrisKeyView;
void DebReAlloc2(struct debris_key_s *key);

typedef struct DsKey {
  char pad0[0x40];
  NUMTX effect_orientation;
  char pad80[0x100 - 0x80];
  void *chunks[32];
  char pad180[2];
  u16 effect_index;
  char pad184[4];
  i16 chunk_count;
  char pad18a[6];
  NUVEC position;
  char pad19c[0x300 - 0x19c];
  f32 dirty;
  char pad304[0x330 - 0x304];
} DsKey;
typedef struct DsCtl {
  void *chunk;
  char pad4[0xc];
  struct DsCtl *next;
} DsCtl;
typedef struct DsEff {
  char pad0[0x2f1];
  u8 group;
  char pad2f2[0x3d0 - 0x2f2];
  i16 keys[8];
} DsEff;
typedef struct DsChunk {
  void *chunk;
  char pad4[4];
  void *key;
  NUMTX effect_orientation;
  char pad4c[0x64 - 0x4c];
} DsChunk;
typedef struct debris_chunk_control_s debris_chunk_control_s;
typedef struct debris_render_chunk_s debris_render_chunk_s;
extern struct debris_render_chunk_s *ParticleChunkToRender;
void DebReAlloc(struct debris_key_s *key, i32 particle_count);
void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);
void NuVecMtxTransform(NUVEC *out, NUVEC *v, NUMTX *m);

// from saga-pc gameapi/gameliball.cpp DebrisPopulateInstance
// FUNCTION: LEGOBATMAN 0x0057dd70
void FUN_0057dd70(i32 handle, f32 duration) {
  DEBRISKEY *key;
  DEBRIS_INFO *effect;
  f32 end_time;
  f32 emission_time;
  f32 thin;
  f32 interval;
  f32 time;
  i32 count;
  if (duration < 0.0f || handle == -1)
    return;
  key = (DEBRISKEY *)((DsKey *)debkeydata) + handle;
  effect = ((DEBRIS_INFO **)(DsEff **)debtab)[key->effect_index];
  if (effect->frequency == 0.0)
    return;
  if (duration == 0.0f)
    duration = effect->particle_lifetime;

  if (effect->time_group == 4) {
    end_time = panelglobaltime + g_debrisSetterF32;
    emission_time = panelglobaltime - duration;
  } else {
    end_time = globaltime + g_debrisSetterF32;
    emission_time = globaltime - duration;
  }
  // Set only when chunks are (re)allocated, yet read below either way.

  if (key->previous_allocated_chunk_count == 0) {
    f32 frequency;
    f32 least;
    thin = forced_debris_thinning != 0
               ? debris_thinning_level
               : NuFmin(effect->thinning, debris_thinning_level);
    frequency = (f32)effect->frequency;
    least = 4.0f;
    if (NuFdiv(frequency, thin) < least)
      thin = NuFmax(1.0f, NuFdiv(frequency, least));
    DebReAlloc((struct debris_key_s *)key,
               (i32)NuFdiv((f32)effect->max_particles, thin));
  }
  key->finite = 1;
  if (key->allocated_chunk_count <= 0)
    return;
  interval = 1.0f / ((f32)effect->frequency / thin);
  key->emission_epoch = emission_time;
  time = emission_time + interval;
  count = 0;
  while (time < end_time && ++count < 1000) {
    DEBRISPARTICLE *particle = key->generator(key, effect, time);
    if (effect->process_spheres != 0 && particle != 0)
      DebrisProcessSpheres(particle, time, effect, key, 0);
    time = key->emission_epoch + interval;
  }
}

// FUNCTION: LEGOBATMAN 0x0057dfd0
void DebrisShift(NUMTX *transform) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    DsKey *key = &((DsKey *)debkeydata)[i];
    i32 slot;
    i32 found;
    i32 group;
    if (key->effect_index == 0) {
      continue;
    }
    found = 0;
    for (slot = 0; slot < 8; ++slot) {
      if (i == ((DsEff **)debtab)[(i16)key->effect_index]->keys[slot]) {
        found = 1;
        break;
      }
    }
    group = ((DsEff **)debtab)[(i16)key->effect_index]->group == 4;
    if (found) {
      if (key->chunk_count != 0) {
        i32 chunk;
        for (chunk = 0; chunk < key->chunk_count; ++chunk) {
          DsCtl *control;
          for (control = ((DsCtl **)debris_chunk_control_stack)[group];
               control != NULL; control = control->next) {
            if (control->chunk == key->chunks[chunk]) {
              DsCtl **pp = &((DsCtl **)debris_chunk_control_stack)[group];
              while (*pp != NULL) {
                if (*pp == control) {
                  *pp = control->next;
                  break;
                }
                pp = &(*pp)->next;
              }
              control->next = NULL;
              ((DsCtl **)freechunkcontrols)[--freechunkcontrolsptr] = control;
              break;
            }
          }
        }
        key->chunk_count = 0;
      }
      DebReAlloc((struct debris_key_s *)&((DsKey *)debkeydata)[i], 0);
    } else {
      NuMtxMulR(&((DsKey *)debkeydata)[i].effect_orientation, transform,
                &((DsKey *)debkeydata)[i].effect_orientation);
      NuVecMtxTransform(&((DsKey *)debkeydata)[i].position,
                        &((DsKey *)debkeydata)[i].position, transform);
      ((DsKey *)debkeydata)[i].dirty = 0.0f;
    }
  }
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (((DsChunk *)ParticleChunkToRender)[i].chunk != NULL &&
        ((DsChunk *)ParticleChunkToRender)[i].key == NULL) {
      NuMtxMulR(&((DsChunk *)ParticleChunkToRender)[i].effect_orientation,
                transform,
                &((DsChunk *)ParticleChunkToRender)[i].effect_orientation);
      NuVecMtxTransform(
          (NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c),
          (NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c),
          transform);
    }
  }
}

typedef struct DebEffectView {
  char pad0[0x2f2];
  u8 collision_flags;
} DebEffectView;
typedef struct DebKeyView2 {
  char pad0[0x182];
  i16 effect_index;
  u8 finite;
  char pad185[0x1c8 - 0x185];
  struct DebKeyView2 *previous;
  char pad1cc[0x32a - 0x1cc];
  i16 allocation_index;
} DebKeyView2;

typedef struct PtEff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x3e0 - 0x44];
  i32 sound_data[12];
} PtEff;
typedef struct nuvec_s nuvec_s;

void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

typedef struct DdChunk {    // size 0x64
  void *particle_chunk;     // 0x00
  struct DdEffect *effect;  // 0x04
  DEBRISKEY *key;           // 0x08
  NUMTX effect_orientation; // 0x0c
  NUVEC position;           // 0x4c
  char pad58[0x5c - 0x58];
  struct DdChunk *next; // 0x5c
  char pad60[4];
} DdChunk;
typedef struct DdEffect {
  char name[16];
  u8 unused10;
  i8 unused11;
  u8 cutscene_only; // 0x12
  char pad13[0x2c - 0x13];
  u8 generator_type; // 0x2c
  char pad2d;
  i8 particle_type; // 0x2e
  char pad2f[0x38 - 0x2f];
  f32 clip_extent; // 0x38
  f32 sound_range; // 0x3c
  f32 pad40;
  f32 camera_cutoff_radius; // 0x44
  char pad48[0x140 - 0x48];
  f32 particle_parameter_a; // 0x140
  f32 particle_parameter_b; // 0x144
  char pad148[0x2a8 - 0x148];
  void *native_data;    // 0x2a8
  f32 last_render_time; // 0x2ac
  char pad2b0[0x2f3 - 0x2b0];
  u8 use_explicit_clip_box; // 0x2f3
  char pad2f4[0x2f8 - 0x2f4];
  NUVEC particle_box; // 0x2f8
  char pad304[0x3d0 - 0x304];
  i16 particle_keys[8]; // 0x3d0
  char pad3e0[0x412 - 0x3e0];
  u8 camera_facing; // 0x412
} DdEffect;

void DebrisDrawCalculateClipBoxes(struct debris_info_s *,
                                  struct debris_key_s *);
i32 NuPortalClipTest(struct nugscn_s *, NUVEC *, f32, i16);
i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);
void NuMtxTranslate(NUMTX *matrix, NUVEC *translation);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
NUMTX *NuCameraGetMtx(void);
void Unk_SetGlobal_006ee540(i32 value);
void NuMtxPreScaleX(NUMTX *matrix, f32 scale_x);
void FUN_006fb1e0(void *, void *, DdMaterial *, f32, NUMTX *, i32, f32, f32,
                  f32, f32);
void NuRndrSetDebBox(NUVEC *);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);

// FUNCTION: LEGOBATMAN 0x0057e1d0
void DebrisDraw(i32 unused, i32 pass) {
  NUVEC minimum;
  NUVEC maximum;
  DdChunk *chunk;
  NUMTX matrix;
  NUVEC position;
  i32 visible;
  // Not steering: the Mac build (GCC) also stores and reloads `pass` here.
  volatile i32 saved_pass = pass;
  i32 drawn = 0;
  if (debris_suspended != 0) {
    return;
  }
  if (pass == 4) {
    pass = saved_pass;
  }
  ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(0, 12, "deb");
  DebMat[7]->texture_id = debris_rt;
  chunk = ((DdChunk **)ParticleChunkRenderStack)[pass];
  while (chunk != NULL) {
    if (chunk->particle_chunk != NULL) {
      DdEffect *effect;
      DEBRISKEY *key;
      f32 render_time;
      effect = chunk->effect;
      key = chunk->key;
      if (DebrisCutSceneMode != 0 && effect->cutscene_only != 0) {
        chunk = chunk->next;
        continue;
      }
      if (DebrisSuspendDrawObjectSwitch != -1 && key != NULL &&
          key->trigger_second == DebrisSuspendDrawObjectSwitch) {
        chunk = chunk->next;
        continue;
      }
      if (effect->native_data == NULL) {
        if (freeDmaDebType == EDPP_MAX_DMADEBTYPES) {
          DebrisFreeOldestDmaDebTypeTable();
        }
        FUN_006eea60((DEBRIS_INFO *)effect);
      }
      if (effect->native_data != NULL) {
        visible = 1;
        if (key != NULL) {
          i32 assigned = 0;
          i32 i;
          for (i = 0; i < 8; ++i) {
            if (effect->particle_keys[i] != -1 &&
                &debkeydata[effect->particle_keys[i]] == key) {
              assigned = 1;
              break;
            }
          }
          if (!assigned && effect->sound_range > 0.0f &&
              effect->use_explicit_clip_box == 0 &&
              key->cutoff_distance > effect->sound_range) {
            visible = 0;
          }
          if (key->draw_enabled == 0) {
            visible = 0;
          }
          if (pass != 4 && visible && effect->generator_type == 0 &&
              effect->use_explicit_clip_box == 0 && !assigned) {
            if (key->clip_radius == 0.0f || *g_unk0095df48 != 0) {
              DebrisDrawCalculateClipBoxes((struct debris_info_s *)effect, key);
            }
            if (edbits_editmode == 0 && key->gscene != NULL &&
                key->portal_room != -1) {
              if (NuPortalClipTest(key->gscene, &key->position,
                                   key->clip_radius, key->portal_room) == 0) {
                visible = 0;
              }
            }
            minimum = key->clip_min;
            maximum = key->clip_max;
            if (NuCameraClipTestExtents(&minimum, &maximum, &key->clip_matrix,
                                        0.0f, 0) == 0) {
              visible = 0;
            }
          }
          if (visible) {
            NuMtxCopyInline((f32 *)&matrix, (f32 *)&key->effect_orientation);
            position.x = key->position.x;
            position.y = key->position.y;
            position.z = key->position.z;
          }
        } else {
          f32 distance =
              !g_cameraEmitterPos
                  ? 0.0f
                  : NuVecDist(&chunk->position, g_cameraEmitterPos, NULL);
          if (effect->sound_range > 0.0f &&
              effect->use_explicit_clip_box == 0 &&
              distance > effect->sound_range) {
            visible = 0;
          }
          if (visible) {
            matrix = chunk->effect_orientation;
            position.x = chunk->position.x;
            position.y = chunk->position.y;
            position.z = chunk->position.z;
          }
        }
        if (visible) {
          drawn = 1;
          NuMtxTranslate(&matrix, &position);
          if (pass == 4) {
            NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
            render_time = debris_render_panel_time;
            effect->last_render_time = panelglobaltime;
          } else {
            render_time = debris_render_global_time;
            effect->last_render_time = globaltime;
          }
          if (key != NULL && key->custom_facing != 0) {
            Unk_SetGlobal_006ee540((i32)&key->particle_orientation);
          } else if (effect->camera_facing != 0) {
            Unk_SetGlobal_006ee540((i32)&xzfacingmtx);
          } else {
            Unk_SetGlobal_006ee540((i32)NULL);
          }
          NuMtxPreScaleX(&matrix, debris_render_scale);
          if (effect->particle_type == 7) {
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         DebMat[chunk->effect->particle_type], render_time,
                         &matrix, 4, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          } else if (effect->use_explicit_clip_box != 0) {
            NuRndrSetDebBox(&effect->particle_box);
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         DebMat[chunk->effect->particle_type], render_time,
                         &matrix, 6, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          } else {
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         DebMat[chunk->effect->particle_type], render_time,
                         &matrix, 0, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          }
        }
      }
    }
    chunk = chunk->next;
  }
  if (drawn != 0) {
    g_renderingDebris = g_renderingDebris == 0;
  }
  NuTimeBarSlotEnd(0, 12);
}

// from saga gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057e6a0
void DebrisProcessTriggers(void) {
  i32 last_switch_change;
  PtEff *effect;
  DEBRISKEY *next;
  f32 shift;
  f32 range;
  f32 volume;
  DEBRISKEY *key;
  i32 i;
  i32 switch_changes[32][2];
  last_switch_change = -1;
  for (key = (DEBRISKEY *)debris_keystack; key != NULL; key = next) {
    next = key->previous;
    effect = ((PtEff **)(DebEffectView **)debtab)[key->effect_index];
    switch (key->trigger_first) {
    case 1:
      if (key->finite == 2) {
        continue;
      }
      if (key->trigger_second != -1) {
        switch (((u8 *)g_credits_flags)[key->trigger_second]) {
        case 0:
          key->finite = 0;
          break;
        case 1:
          key->finite = 1;
          break;
        case 2:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 3;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 3:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 4:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        }
      }
      if (key->finite != 2) {
        continue;
      }
      DebrisStartOffsetEx(key, 0.0f);
      key->emission_disabled = 0;
      shift = key->emission_time - globaltime;
      key->emission_time -= shift;
      key->emission_end_time -= shift;
      key->emission_epoch = globaltime;
      if (key->process_collision_sound == 0) {
        continue;
      }
      volume = 0.0f;
      key->cutoff_distance =
          g_cameraEmitterPos
              ? NuVecDist(&key->position, g_cameraEmitterPos, NULL)
              : 0.0f;
      range = effect->sound_range_override == 0.0f
                  ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                 : effect->sound_range)
                  : effect->sound_range_override;
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e) {
            SetSfxBitOnByIndex(effect->sound_data[i * 3]);
          }
        }
        volume = (range - key->cutoff_distance) / range;
      }
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e &&
              effect->sound_data[i * 3 + 1] == 1) {
            PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                          1.0f);
          }
        }
      }
      break;
    }
  }
  for (i = 0; i <= last_switch_change; ++i) {
    ((u8 *)g_credits_flags)[switch_changes[i][0]] = (u8)switch_changes[i][1];
  }
}

// FUNCTION: LEGOBATMAN 0x0057e920
void DebrisProcessAllocation(void) {
  DebrisKeyView *key = (DebrisKeyView *)debris_keystack;
  while (key != 0) {
    DebrisKeyView *next = key->previous;
    if (key->particle_count != key->previous_particle_count) {
      DebReAlloc2((struct debris_key_s *)key);
    }
    key = next;
  }
}

// from saga-pc gameapi/gameliball.cpp DebrisProcessGeneration
// FUNCTION: LEGOBATMAN 0x0057e960
void FUN_0057e960(void) {
  DEBRISKEY *next;
  DEBRIS_INFO *effect;
  f32 now;
  f32 sound_range;
  f32 volume;
  f32 emission_interval;
  f32 emission_time;
  f32 pause;
  f32 thin;
  i32 transitions;
  DEBRISPARTICLE *particle;
  DEBRISKEY *key;
  i32 i;
  i32 emission;
  for (key = (DEBRISKEY *)debris_keystack; key != NULL; key = next) {
    f32 distance;
    emission_interval = 0.0f;
    pause = 0.0f;
    volume = 1.0f;
    emission = 0;
    next = key->previous;
    effect = ((DEBRIS_INFO **)(DebEffectView **)debtab)[key->effect_index];
    if (effect->time_group == 4) {
      now = panelglobaltime;
    } else {
      now = globaltime;
    }
    if (effect->status == 0) {
      key->finite = 0;
    }
    if (effect->status == 2) {
      key->finite = 1;
    }
    if (key->status == 0) {
      key->finite = 0;
    }
    if (key->status == 2) {
      key->finite = 1;
    }
    if (key->emission_disabled != 0) {
      continue;
    }

    if (g_cameraEmitterPos == NULL) {
      distance = 0.0f;
    } else {
      distance = NuVecDist(&key->position, g_cameraEmitterPos, NULL);
    }
    key->cutoff_distance = distance;
    if (key->finite != 0) {
      if (distance < effect->cut_on ||
          (effect->clip_extent > 0.0f && effect->clip_extent < distance)) {
        if (effect->use_explicit_clip_box == 0 && effect->time_group != 4) {
          key->finite = 0;
        }
      }
      if (debris_render_group != 0 && key->render_group != 0 &&
          key->render_group != debris_render_group) {
        key->finite = 0;
      }
      if ((debris_detail_level & (i8)key->orientation_flags) == 0) {
        key->finite = 0;
      }
    }
    sound_range = effect->sound_range_override == 0.0f
                      ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                     : effect->sound_range)
                      : effect->sound_range_override;
    if (sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        i32 sfx = effect->sound_data[i * 3];
        if (sfx != -1 && sfx != 0x270e) {
          {
            // The inlined form of 0x00558580 (see the stand-in above).
            if (sfx >= 0 && (char *)g_soundInfo != NULL) {
              i32 sfx_id =
                  (i32)(*(u32 *)((char *)g_soundInfo + sfx * 0x40 + 4) << 17) >>
                  17;
              if ((u32)sfx_id <= 0x63f) {
                i32 word = sfx_id / 16;
                if (word < 100) {
                  SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
                }
              }
            }
          }
        }
      }
      volume = (sound_range - key->cutoff_distance) / sound_range;
    }
    if (key->process_collision_sound != 0 && key->finite != 0 &&
        sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        if (effect->sound_data[i * 3] != -1 &&
            effect->sound_data[i * 3] != 0x270e &&
            effect->sound_data[i * 3 + 1] == 4) {
          PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                        1.0f);
        }
      }
    }
    if (forced_debris_thinning != 0) {
      thin = debris_thinning_level;
    } else {
      thin = NuFmin(effect->thinning, debris_thinning_level);
    }
    {
      if (NuFdiv((f32)effect->frequency, thin) < 4.0f) {
        thin = NuFmax(1.0f, NuFdiv((f32)effect->frequency, 4.0f));
      }
    }
    if (key->finite != 0 && key->previous_allocated_chunk_count == 0) {
      DebReAlloc((struct debris_key_s *)key,
                 (i32)NuFdiv((f32)effect->max_particles, thin));
    }
    key->emission_position.x =
        key->emitter_momentum.x * (now - key->last_update_time);
    key->emission_position.y =
        key->emitter_momentum.y * (now - key->last_update_time);
    key->emission_position.z =
        key->emitter_momentum.z * (now - key->last_update_time);
    if (effect->frequency > 0.0) {
      emission_interval = NuFdiv(1.0f, NuFdiv((f32)effect->frequency, thin));
    }
    emission_time = emission_interval + key->emission_epoch;
    while (emission_time < now + g_debrisSetterF32 && ++emission < 100) {
      transitions = 0;
      while (emission_time >= key->emission_end_time &&
             key->emission_time <= emission_time && ++transitions < 100) {
        pause = 0.0f;
        if (key->emission_time >= key->emission_end_time) {
          key->emission_end_time = effect->emission_period +
                                   key->emission_time +
                                   NuRandFloatSeeded((u32 *)&debrisseed) *
                                       effect->emission_period_random;
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 1) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        } else {
          key->previous_emission_time = key->emission_time;
          pause =
              effect->emission_pause + NuRandFloatSeeded((u32 *)&debrisseed) *
                                           effect->emission_pause_random;
          key->emission_time = pause + key->emission_end_time;
          if (key->finite == 2) {
            key->finite = 0;
          }
          if (key->finite_count > 0) {
            if (--key->finite_count == 0) {
              i32 handle = key->allocation_index;
              DebFree(&handle);
              key->process_collision_sound = 0;
              emission_time = emission_time + 99999.0;
            }
          }
          if (key->finite_count < 0 && ++key->finite_count == 0) {
            key->status = 0;
            key->finite = 0;
          }
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 2) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        }
      }
      if (pause > 0.0f) {
        emission_time = key->emission_time - emission_interval;
      } else if (key->allocated_chunk_count > 0 && key->finite != 0) {
        particle = (DEBRISPARTICLE *)key->generator(key, effect, emission_time);
        if (effect->process_spheres != 0 && emission == 1 && particle != NULL) {
          DebrisProcessSpheres(particle, emission_time, effect, key, 0);
        }
        if (key->process_collision_sound != 0 &&
            key->cutoff_distance < sound_range) {
          for (i = 0; i < 4; ++i) {
            if (effect->sound_data[i * 3] != -1 &&
                effect->sound_data[i * 3] != 0x270e &&
                effect->sound_data[i * 3 + 1] == 3) {
              PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                            1.0f);
            }
          }
        }
      }
      key->emission_epoch = emission_time;
      emission_time += emission_interval;
    }
    if (key->finite == 0) {
      if (key->status != 0 && key->trigger_second == -1 &&
          key->cutoff_distance >= effect->cut_on &&
          (effect->clip_extent == 0.0f ||
           key->cutoff_distance <= effect->clip_extent) &&
          (debris_render_group == 0 || key->render_group == 0 ||
           key->render_group == debris_render_group) &&
          (debris_detail_level & (i8)key->orientation_flags) != 0) {
        key->finite = 1;
      }
      if (key->finite == 0 && key->previous_allocated_chunk_count != 0) {
        DebReAlloc((struct debris_key_s *)key, 0);
      }
    }
  }
}

void RemoveDebrisEffectFromStack(struct debris_key_s *key);
i32 DebrisSingleCollisionCheckScaleYFlag(i32 key_index,
                                         struct nuvec_s *position, f32 radius,
                                         f32 scale, u8 flag);
i32 DebrisSingleTorusCollisionCheckScaleYFlag(i32 key_index,
                                              struct nuvec_s *position,
                                              f32 radius, f32 scale, u8 flag);

// FUNCTION: LEGOBATMAN 0x0057f230
i32 DebrisPreCheckCollisions(void *position, f32 radius) {
  DebKeyView2 *key = (DebKeyView2 *)debris_keystack;
  numspherecolldata = 0;
  numtoruscolldata = 0;
  while (key != NULL) {
    i32 effect_index = key->effect_index;
    i32 key_index = key->allocation_index;
    DebKeyView2 *previous = key->previous;
    if (((DebEffectView **)debtab)[effect_index] == NULL) {
      DebFreeInstantly(&key_index);
      key->allocation_index = -1;
    }
    if (key->finite != 0) {
      if (DebrisSingleCollisionCheckScaleYFlag(
              key_index, (struct nuvec_s *)position, radius, 1.0f, 3) != 0) {
        spherecolldata[numspherecolldata].key_index = key_index;
        spherecolldata[numspherecolldata++].flags =
            ((DebEffectView **)debtab)[effect_index]->collision_flags;
      }
      if (DebrisSingleTorusCollisionCheckScaleYFlag(
              key_index, (struct nuvec_s *)position, radius, 1.0f, 3) != 0) {
        toruscolldata[numtoruscolldata].key_index = key_index;
        toruscolldata[numtoruscolldata++].flags =
            ((DebEffectView **)debtab)[effect_index]->collision_flags;
      }
    }
    key = previous;
  }
  return numspherecolldata + numtoruscolldata;
}

int NuTexUnk006e6220(int a, int b);
int NuTexUnk006e6230(int a);
void NuTexUnk006e6240(int a);
i32 FUN_00713aa0(i32 a, i32 b, i32 c);
void Unk_0067dca0(int a);
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0057f370
void FUN_0057f370(i32 flicker) {
  if (DebrisGlassInitialized != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(debris_rt, 0));
    g_unk0095da8c = h;
    // Both arms are the same call: only a branch here keeps the argument pops
    // above apart from this call's.
    if (flicker != 0) {
      FUN_00713aa0(1, 2, 1);
    } else {
      FUN_00713aa0(1, 2, 1);
    }
    if (freedebchkptrg > 0) {
      DebrisDraw(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

// FUNCTION: LEGOBATMAN 0x0057f3e0
void FUN_0057f3e0(void) {
  if (DebrisGlassInitialized != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(debris_rt, 0));
    g_unk0095da8c = h;
    FUN_00713aa0(1, 2, 1);
    if (freedebchkptrg > 0) {
      DebrisDraw(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}
typedef struct PortalRefOut PortalRefOut;
typedef struct RiaScene RiaScene;
typedef struct LpPlatform {
  char pad0[0x40];
  void *scene_object; // 0x40
  char pad44[6];
  i16 instance_index; // 0x4a
  char pad4c[8];
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  char pad68[4];
} LpPlatform;
typedef struct LpTerrain {
  char pad0[0x68];
  LpPlatform *platforms; // 0x68
  char pad6c[0xa48c - 0x6c];
  i32 max_platforms; // 0xa48c
} LpTerrain;
// GLOBAL: LEGOBATMAN 0x009f78f4

#define CurrentTerrain_x ((LpTerrain *)CurTerr)
i32 NuSpecialGetInstanceix(nuhspecial_s *special);
i32 NuGScnFindSpecialByName(char *name, struct nugscn_s *scene);

extern void *edanim_page_terrain[8];
extern void EdFileReadNuVec(NUVEC *out);
extern void EdFileSetMedia(i32 media);
extern i32 EdFileOpen(char *filepath, i32 mode);
extern void EdFileSetReadWrongEndianess(i32 value);
extern i32 EdFileClose(void);

static i32 EdAnimFindFreePage(void) {
  i32 i;
  for (i = 0; i < 8; ++i) {
    if (!edanim_page_used[i]) {
      return i;
    }
  }
  return -1;
}

static __inline i32 LpFindPlat(i32 instance) {
  i32 i;
  i32 found;
  if (instance == -1) {
    return -1;
  }
  found = -1;
  for (i = 0; i < CurrentTerrain_x->max_platforms; i++) {
    LpPlatform *platform = &CurrentTerrain_x->platforms[i];
    if (platform->scene_object != NULL &&
        platform->instance_index == instance) {
      found = i;
      break;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x0057f450
i32 edanimLoadPage(char *path, struct nugscn_s *scene, void *terrain) {
  i32 page;
  i32 version;
  i32 count;
  i32 slot;
  i32 index;
  i32 item;
  i32 extra;
  i32 interval;
  i32 instance;
  f32 impulse;
  f32 spring;
  f32 damping;
  char name[20];
  char discarded_name[16];
  NUVEC discarded_position;
  nuhspecial_s special;
  if (scene == NULL) {
    return -1;
  }
  page = EdAnimFindFreePage();
  if (page != -1) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0)) {
      EdFileSetReadWrongEndianess(1);
      version = EdFileReadInt();
      if (version > 6) {
        EdFileSetReadWrongEndianess(0);
        EdFileClose();
        return -1;
      }
      count = EdFileReadInt();
      if (count + edanim_params_used > 64) {
        count = 64 - edanim_params_used;
      }
      slot = 0;
      for (index = 0; index < count; ++index) {
        while (AnimParams[slot].instance_id != -1 && slot < 64) {
          ++slot;
        }
        if (slot >= 64) {
          continue;
        }
        EdFileRead(name, 20);
        AnimParams[slot].instance_id = NuGScnFindSpecialByName(name, scene);
        AnimParams[slot].effect_count = EdFileReadInt();
        if (version >= 2) {
          AnimParams[slot].sound_count = EdFileReadInt();
        } else {
          AnimParams[slot].sound_count = 0;
        }
        AnimParams[slot].control_mode = EdFileReadInt();
        AnimParams[slot].control_switch = EdFileReadInt();
        AnimParams[slot].control_distance = EdFileReadFloat();
        AnimParams[slot].switch_delay = EdFileReadFloat();
        extra = 0;
        if (AnimParams[slot].effect_count > 8) {
          extra = 8 - AnimParams[slot].effect_count;
          AnimParams[slot].effect_count = 8;
        }
        for (item = 0; item < AnimParams[slot].effect_count; ++item) {
          EdFileRead(AnimParams[slot].effect_names[item], 16);
          AnimParams[slot].effect_ids[item] = -1;
          if (version < 5) {
            interval = EdFileReadInt();
            if (interval > 0) {
              AnimParams[slot].effect_intervals[item] = interval * 60;
            } else if (interval < 0) {
              AnimParams[slot].effect_intervals[item] = -60 / interval;
            } else {
              AnimParams[slot].effect_intervals[item] = 0;
            }
          } else {
            AnimParams[slot].effect_intervals[item] =
                version == 5 ? (i32)EdFileReadFloat() : EdFileReadInt();
          }
          AnimParams[slot].effect_flags[item] = EdFileReadInt();
          EdFileReadNuVec((NUVEC *)AnimParams[slot].effect_positions[item]);
          if (version >= 3) {
            AnimParams[slot].effect_angles[item] = EdFileReadShort();
            AnimParams[slot].effect_angle_ranges[item] = EdFileReadShort();
          } else {
            AnimParams[slot].effect_angles[item] = 0;
            AnimParams[slot].effect_angle_ranges[item] = 0;
          }
        }
        for (item = 0; item < extra; ++item) {
          EdFileRead(discarded_name, 16);
          EdFileReadInt();
          EdFileReadInt();
          EdFileReadNuVec(&discarded_position);
          if (version >= 3) {
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        AnimParams[slot].previous_time = 0.99f;
        if (version >= 2) {
          extra = 0;
          if (AnimParams[slot].sound_count > 8) {
            extra = 8 - AnimParams[slot].sound_count;
            AnimParams[slot].sound_count = 8;
          }
          for (item = 0; item < AnimParams[slot].sound_count; ++item) {
            EdFileRead(AnimParams[slot].sound_names[item], 16);
            AnimParams[slot].sound_ids[item] = -1;
            AnimParams[slot].sound_flags[item] = EdFileReadInt();
            AnimParams[slot].sound_values[item] = EdFileReadFloat();
            EdFileReadNuVec(&AnimParams[slot].sound_positions[item]);
          }
          for (item = 0; item < extra; ++item) {
            EdFileRead(discarded_name, 16);
            EdFileReadInt();
            EdFileReadFloat();
            EdFileReadNuVec(&discarded_position);
          }
        }
        NuGScnGetSpecial(&special, (struct nugscn_s *)scene,
                         AnimParams[slot].instance_id);
        instance = NuSpecialGetInstanceix(&special);
        AnimParams[slot].platform_id = LpFindPlat(instance);
        if (version >= 4) {
          AnimParams[slot].bounce_impulse = EdFileReadFloat();
          AnimParams[slot].bounce_spring = EdFileReadFloat();
          AnimParams[slot].bounce_damping = EdFileReadFloat();
        } else {
          AnimParams[slot].bounce_impulse = 0;
          AnimParams[slot].bounce_spring = 0;
          AnimParams[slot].bounce_damping = 0;
        }
        if (AnimParams[slot].platform_id != -1) {
          item = AnimParams[slot].platform_id;
          impulse = AnimParams[slot].bounce_impulse;
          spring = AnimParams[slot].bounce_spring;
          damping = AnimParams[slot].bounce_damping;
          if (item >= 0 && item < CurrentTerrain_x->max_platforms) {
            if (CurrentTerrain_x->platforms[item].bounce_impulse == 0.0f) {
              CurrentTerrain_x->platforms[item].bounce_offset = 0.0f;
              CurrentTerrain_x->platforms[item].bounce_velocity = 0.0f;
            }
            CurrentTerrain_x->platforms[item].bounce_impulse = impulse;
            CurrentTerrain_x->platforms[item].bounce_spring = spring;
            CurrentTerrain_x->platforms[item].bounce_damping = damping;
          }
        }
        AnimParams[slot].page = (i8)page;
        ++edanim_params_used;
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      edanim_page_used[page] = 1;
      g_unk009f78a0[page] = (i32)terrain;
      ((RiaScene **)edanim_page_scene)[page] = (RiaScene *)scene;
      edbits_anim_page = page;
      edanim_next_param = count;
      edanim_particle_mode = 0;
      edanim_nearest = -1;
      edanim_nearest_param_id = -1;
      return page;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0057fa30
i32 FUN_0057fa30(char *path, struct nugscn_s *scene) {
  return edanimLoadPage(path, scene, (void *)-1);
}

// FUNCTION: LEGOBATMAN 0x0057fa50
void FUN_0057fa50(i32 page) {
  i32 count;
  i32 i;
  if (edanim_page_on[page] != 0) {
    edanim_page_on[page] = 0;
  }
  count = edanim_params_used;
  for (i = 0; i < 64; i++) {
    if (((Unk57faSlot *)AnimParams)[i].owner == page) {
      ((Unk57faSlot *)AnimParams)[i].id = -1;
      count--;
    }
  }
  edanim_params_used = count;
  edanim_page_used[page] = 0;
  g_unk009f78a0[page] = -1;
  ((i32 *)edanim_page_scene)[page] = 0;
}

typedef struct PortalRefOut PortalRefOut;
typedef struct RiaScene RiaScene;
void NuGScnGetSpecial(nuhspecial_s *out_, struct nugscn_s *scene_, i32 idx);

// Flags and lap time of nuinstanim_s, read as one dword here.
typedef struct EdAnimInstView {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u32 flags; // 0x50
} EdAnimInstView;

struct nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
struct numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
extern void NuMtxInvRSS(struct numtx_s *inverse, struct numtx_s *matrix);
void NuMtxMul(struct numtx_s *m, struct numtx_s *m0, struct numtx_s *m1);
void NuMtxRotateZ(struct numtx_s *m, i32 a);
void NuMtxRotateY(struct numtx_s *m, i32 a);

static f32 EdAnimFabs(f32 value) {
  f32 result;
  *(u32 *)&result = *(u32 *)&value & 0x7fffffff;
  return result;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057fac0
void edanimUpdateObjects(f32 elapsed) {
  EdAnimInstView *animation;
  nuhspecial_s special;
  i32 index;
  i32 particle_index;
  i32 sound_index;
  i32 play;

  for (index = 0; index < 64; ++index) {
    if (AnimParams[index].instance_id == -1 ||
        edanim_page_on[AnimParams[index].page] == 0) {
      continue;
    }
    animation = NULL;
    if (((RiaScene **)edanim_page_scene)[AnimParams[index].page] != NULL) {
      NuGScnGetSpecial(
          &special,
          ((struct nugscn_s **)edanim_page_scene)[AnimParams[index].page],
          AnimParams[index].instance_id);
      animation = (EdAnimInstView *)NuSpecialGetInstAnim(&special);
      NuSpecialGetInstanceix(&special);
    }
    if (animation != NULL) {
      switch (AnimParams[index].control_mode) {
      case 1:
        animation->flags &= ~1;
        if (AnimParams[index].control_switch != -1 &&
            ((u8 *)g_credits_flags)[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 2:
        animation->flags &= ~8;
        if (AnimParams[index].control_switch != -1 &&
            ((u8 *)g_credits_flags)[AnimParams[index].control_switch] != 0 &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 3:
        animation->flags |= 8;
        if (AnimParams[index].control_switch != -1 &&
            ((u8 *)g_credits_flags)[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 4:
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        } else {
          animation->flags &= ~1;
        }
        break;
      case 5:
        animation->flags &= ~8;
        if (edanimPlayerAnimDistance(index) <
                AnimParams[index].control_distance &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 6:
        animation->flags |= 8;
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        }
        break;
      case 10:
        animation->ltime = 1.0f;
        animation->flags &= ~1;
        break;
      case 11:
        animation->flags |= 1;
        break;
      case 12:
        animation->flags |= 9;
        break;
      }
      if (index == edanim_nearest_param_id &&
          (edanim_particle_mode != 0 || edanim_sound_mode != 0)) {
        animation->ltime = 1.0f;
      }
    }
    if (NuSpecialGetVisibilityFn(&special) != 0) {
      for (particle_index = 0; particle_index < AnimParams[index].effect_count;
           ++particle_index) {
        if (AnimParams[index].effect_ids[particle_index] != -1 &&
            ((DebEffectView **)
                 debtab)[AnimParams[index].effect_ids[particle_index]] !=
                NULL) {
          if (AnimParams[index].effect_flags[particle_index] == 0 ||
              (animation != NULL && (animation->flags & 1) != 0)) {
            NUMTX matrix;
            NUVEC position;
            NUMTX orientation;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            position =
                *(NUVEC *)AnimParams[index].effect_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
            orientation = numtx_identity;
            NuMtxRotateZ(&orientation,
                         AnimParams[index].effect_angles[particle_index]);
            NuMtxRotateY(&orientation,
                         AnimParams[index].effect_angle_ranges[particle_index]);
            NuMtxMul(&matrix, &orientation, &matrix);
            AddVariableShotDebrisEffectTimed3(
                AnimParams[index].effect_ids[particle_index], &position,
                &APIObjectZeroMomentumPC,
                AnimParams[index].effect_intervals[particle_index], elapsed,
                &matrix, &numtx_identity);
          }
        } else if (AnimParams[index].effect_names[particle_index][0] != 0) {
          i8 page = g_unk009f78a0[AnimParams[index].page];
          AnimParams[index].effect_ids[particle_index] =
              LookupDebrisEffectPageIgnore(
                  AnimParams[index].effect_names[particle_index], page, 0);
          if (AnimParams[index].effect_ids[particle_index] == -1) {
            edanimParticleDestroy(index, particle_index);
            --particle_index;
          }
        }
      }
      for (sound_index = 0; sound_index < AnimParams[index].sound_count;
           ++sound_index) {
        if (AnimParams[index].sound_ids[sound_index] != -1) {
          play = -1;
          if (AnimParams[index].sound_flags[sound_index] == 1) {
            if ((i32)(g_unk00a29588 + elapsed) /
                    (i32)AnimParams[index].sound_values[sound_index] >
                g_unk00a29588 /
                    (i32)AnimParams[index].sound_values[sound_index]) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          } else if (animation != NULL) {
            if (animation->ltime >=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] >
                    AnimParams[index].previous_time) {
              play = AnimParams[index].sound_ids[sound_index];
            }
            if ((animation->flags & 0x10) != 0 &&
                animation->ltime <=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] <
                    EdAnimFabs(AnimParams[index].previous_time)) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          }
          if (play != -1) {
            NUMTX matrix;
            NUVEC position;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            // Uses the completed particle-loop index.
            position = AnimParams[index].sound_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
          }
        } else if (AnimParams[index].sound_names[sound_index][0] != 0) {
          AnimParams[index].sound_ids[sound_index] = -1;
          edanimSoundDestroy(index, sound_index);
          --sound_index;
        }
      }
    }
    if (animation != NULL) {
      if ((animation->flags & 0x10) != 0) {
        AnimParams[index].previous_time = -animation->ltime;
      } else {
        AnimParams[index].previous_time = animation->ltime;
      }
    }
  }
  g_unk00a29588 += (i32)elapsed;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580130
i32 edanimParamCreate(i32 instance_id) {
  i32 start;
  i32 index;
  i32 found;
  nuhspecial_s special;
  if (edanim_params_used == 64) {
    return -1;
  }
  start = edanim_next_param;
  found = 1;
  while (AnimParams[edanim_next_param].instance_id != -1) {
    edanim_next_param++;
    if (edanim_next_param > 64) {
      edanim_next_param = 0;
    }
    if (edanim_next_param == start) {
      found = 0;
      break;
    }
  }
  if (found != 0) {
    AnimParams[edanim_next_param].instance_id = instance_id;
    AnimParams[edanim_next_param].effect_count = 0;
    NuGScnGetSpecial(&special, (struct nugscn_s *)unk_00a28d00, instance_id);
    AnimParams[edanim_next_param].platform_id =
        FindPlatInst(NuSpecialGetInstanceix(&special));
    AnimParams[edanim_next_param].bounce_impulse = 0.0f;
    AnimParams[edanim_next_param].bounce_spring = 0.0f;
    AnimParams[edanim_next_param].bounce_damping = 0.0f;
    if (AnimParams[edanim_next_param].platform_id != -1) {
      PlatInstBounce(AnimParams[edanim_next_param].platform_id,
                     AnimParams[edanim_next_param].bounce_impulse,
                     AnimParams[edanim_next_param].bounce_spring,
                     AnimParams[edanim_next_param].bounce_damping);
    }
    AnimParams[edanim_next_param].page = (i8)edbits_anim_page;
    edanim_page_used[edbits_anim_page] = 1;
    edanim_page_on[edbits_anim_page] = 1;
    if (!((RiaScene **)edanim_page_scene)[edbits_anim_page]) {
      ((RiaScene **)edanim_page_scene)[edbits_anim_page] =
          (RiaScene *)unk_00a28d00;
    }
    index = edanim_next_param++;
    ++edanim_params_used;
    return index;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580290
void edanimSoundCreate(NUVEC *position) {
  i32 index = AnimParams[edanim_nearest_param_id].sound_count;
  if (index != 8 && edanim_sound_type != -1) {
    edanimSoundPlace(index, position);
    AnimParams[edanim_nearest_param_id].sound_ids[index] = edanim_sound_type;
    AnimParams[edanim_nearest_param_id].sound_flags[index] = 1;
    strcpy(AnimParams[edanim_nearest_param_id].sound_names[index], NULL);
    AnimParams[edanim_nearest_param_id].sound_values[index] = 50.0f;
    ++AnimParams[edanim_nearest_param_id].sound_count;
  }
}

void edgraStartPage(i8 page);

void NuFadeObjInit(void);

void NuWindInit(void);

typedef struct EdgraClumpView { // size 0x50
  i32 special_index;            // 0x00
  i32 element_count;            // 0x04
  NUVEC position;               // 0x08
  f32 size;                     // 0x14
  f32 wind;                     // 0x18
  i32 flags;                    // 0x1c
  f32 bend_height;              // 0x20
  u8 page;                      // 0x24
  u8 area_shape;                // 0x25
  u8 distribution;              // 0x26
  u8 kind;                      // 0x27
  i32 seed;                     // 0x28
  f32 min_model_size;           // 0x2c
  f32 max_model_size;           // 0x30
  i16 rotation_z;               // 0x34
  i16 rotation_y;               // 0x36
  f32 near_distance;            // 0x38
  f32 far_distance;             // 0x3c
  i16 individual_index;         // 0x40
  u8 follow_terrain;            // 0x42
  u8 follow_slope;              // 0x43
  f32 terrain_offset;           // 0x44
  void *matrices;               // 0x48
  NUVEC *vector_buffer;         // 0x4c
} EdgraClumpView;
typedef struct EdgraIndividualView { // size 0x20
  NUVEC position;                    // 0x00
  f32 scale;                         // 0x0c
  i16 rotation_z;                    // 0x10
  i16 rotation_y;                    // 0x12
  u8 unknown_14[0xc];                // 0x14
} EdgraIndividualView;

typedef struct FadeSource FadeSource;
typedef struct FadeMtx FadeMtx;
typedef struct FadeGrpFull FadeGrpFull;
typedef struct NuWSrc NuWSrc;
typedef struct NuWMtx NuWMtx;
typedef struct NuWNewGrp NuWNewGrp;
FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source, struct numtx_s *matrices,
                                i16 count, f32 near_distance, f32 far_distance,
                                i32 flags);
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance);
void edgraCalculatePage(i8 page, i32 arg);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580330
void edgraStartPage(i8 page) {
  i32 i;
  void *saved_terrain;
  nuhspecial_s special;
  if (!edgra_page_used[page] || !edgra_page_scene[page] ||
      edgra_page_on[page]) {
    return;
  }
  saved_terrain = (*(void **)&CurTerr);
  (*(void **)&CurTerr) = edgra_page_terrain[page];
  if (!edgra_page_calculate_done[page]) {
    if (edgra_page_vectors_valid[page] == 0) {
      edgraCalculatePage(page, 1);
      edgra_page_vectors_valid[page] = 1;
    } else {
      edgraCalculatePage(page, 0);
    }
    edgra_page_calculate_done[page] = 1;
  }
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (((EdgraClumpView *)GrassClumps)[i].element_count &&
        ((EdgraClumpView *)GrassClumps)[i].page == (u8)page) {
      i32 count = ((EdgraClumpView *)GrassClumps)[i].element_count;
      if (edgra_units_used + count > 0x3000) {
        count = 0x3000 - edgra_units_used;
      }
      if (count > 0) {
        special.scene = (struct nugscn_s *)edgra_page_scene[page];
        if (special.scene->display_list == NULL) {
          special.special =
              &special.scene
                   ->specials[((EdgraClumpView *)GrassClumps)[i].special_index];
          special.display_special = NULL;
        } else {
          special.special = NULL;
          special.display_special =
              &special.scene->display_list
                   ->specials[((EdgraClumpView *)GrassClumps)[i].special_index];
        }
        if (((EdgraClumpView *)GrassClumps)[i].kind == 2 ||
            ((EdgraClumpView *)GrassClumps)[i].kind == 3) {
          NuFadeObjCreateMtx(
              (FadeSource *)&special,
              (struct numtx_s *)((FadeMtx *)((EdgraClumpView *)GrassClumps)[i]
                                     .matrices),
              (i16)count, ((EdgraClumpView *)GrassClumps)[i].near_distance,
              ((EdgraClumpView *)GrassClumps)[i].far_distance,
              ((EdgraClumpView *)GrassClumps)[i].flags);
        } else {
          NuWindCreateMtx((NuWSrc *)&special,
                          (NuWMtx *)((EdgraClumpView *)GrassClumps)[i].matrices,
                          (i16)count, ((EdgraClumpView *)GrassClumps)[i].wind,
                          ((EdgraClumpView *)GrassClumps)[i].bend_height,
                          ((EdgraClumpView *)GrassClumps)[i].flags,
                          ((EdgraClumpView *)GrassClumps)[i].near_distance,
                          ((EdgraClumpView *)GrassClumps)[i].far_distance);
        }
        edgra_units_used += count;
      }
    }
  }
  edgra_page_on[page] = 1;
  (*(void **)&CurTerr) = saved_terrain;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580520
void edgraStopPage(i8 page) {
  i32 i;
  if (edgra_page_on[page]) {
    edgra_page_on[page] = 0;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (i = 0; i < 8; ++i) {
      if (edgra_page_on[i]) {
        edgra_page_on[i] = 0;
        edgraStartPage((i8)i);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00580580
void edgraClearPage(i8 page) {
  i32 i;
  edgraStopPage(page);
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (((EdgraClumpView *)GrassClumps)[i].element_count &&
        ((EdgraClumpView *)GrassClumps)[i].page == (u8)page) {
      if (((EdgraClumpView *)GrassClumps)[i].kind == 3) {
        IndGrassClumpsUsed[((EdgraClumpView *)GrassClumps)[i]
                               .individual_index] = 0;
        --edgra_ind_clumps_used;
      }
      ((EdgraClumpView *)GrassClumps)[i].element_count = 0;
      --edgra_clumps_used;
    }
  }
  edgra_page_used[page] = 0;
  edgra_page_scene[page] = NULL;
  ((void **)edgra_page_matrix_stack)[page] = NULL;
  edgra_page_vectors_valid[page] = 0;
  edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580620
void edgraInitAllClumps(void) {
  i32 page;
  edgra_units_used = 0;
  NuWindInit();
  NuFadeObjInit();
  for (page = 0; page < 8; ++page) {
    edgra_page_on[page] = 0;
  }
  for (page = 0; page < 8; ++page) {
    if (edgra_page_used[page]) {
      edgra_page_calculate_done[page] = 0;
      edgra_page_vectors_valid[page] = 0;
      edgraStartPage((i8)page);
    }
  }
}

static __inline EdgraIndividualView *GetIndGrassClumpInline(i32 clump,
                                                            i32 element) {
  return &((EdgraIndividualView *)
               IndGrassClumps)[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                               element];
}

static __inline i32 EdVersionOk(i32 version) {
  if (version > 9) {
    return 0;
  }
  if (version < 1) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00580690
i32 edgraLoadPage(char *path, struct nugscn_s *scene, void *terrain,
                  VARIPTR *buffer, void **unused) {
  i32 page;
  i32 version;
  i32 clump_count;
  i32 matrix_count;
  i32 slot;
  i32 file_index;
  u32 matrix_base;
  u32 vector_cursor;
  page = -1;
  for (slot = 0; slot < 8; ++slot) {
    if (edgra_page_used[slot] == 0) {
      page = slot;
      break;
    }
  }
  if (page == -1) {
    return -1;
  }
  matrix_base = edbits_editmode == 1 && edgra_mtxbuffer != NULL
                    ? (u32)edgra_mtxbuffer
                    : buffer->addr;
  matrix_base = (matrix_base + 15) & ~15u;
  ((void **)edgra_page_matrix_stack)[page] = (void *)matrix_base;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (EdVersionOk(version)) {
      if (version >= 9) {
        edgra_global_fadein = EdFileReadFloat();
        edgra_global_fadeout = EdFileReadFloat();
      } else {
        edgra_global_fadein = 15.0f;
        edgra_global_fadeout = 25.0f;
      }
      clump_count = EdFileReadInt();
      if (clump_count + edgra_clumps_used > EdgraMaxClumps) {
        clump_count = EdgraMaxClumps - edgra_clumps_used;
      }
      matrix_count = version >= 8 ? EdFileReadInt() : 0x3000;
      vector_cursor = edbits_editmode == 1 && edgra_vecbuffer != NULL
                          ? (u32)edgra_vecbuffer
                          : matrix_base + matrix_count * 64;
      slot = 0;
      for (file_index = 0; file_index < clump_count; ++file_index) {
        EdgraClumpView *clump;
        char name[20];
        i32 skipped_individuals;
        i32 individual;
        i32 element;
        while (((EdgraClumpView *)GrassClumps)[slot].element_count != 0 &&
               slot < EdgraMaxClumps) {
          ++slot;
        }
        clump = &((EdgraClumpView *)GrassClumps)[slot];
        EdFileRead(name, sizeof(name));
        clump->special_index = edbitsFindSpecialByName(name, scene);
        clump->element_count = EdFileReadInt();
        clump->position.x = EdFileReadFloat();
        clump->position.y = EdFileReadFloat();
        clump->position.z = EdFileReadFloat();
        clump->size = EdFileReadFloat();
        clump->wind = EdFileReadFloat();
        if (version >= 2) {
          clump->flags = EdFileReadInt();
        } else {
          clump->flags = 1;
        }
        if (version >= 3) {
          clump->bend_height = EdFileReadFloat();
        } else {
          clump->bend_height = 1.0f;
        }
        clump->page = (u8)page;
        if (version >= 5) {
          clump->area_shape = (u8)EdFileReadChar();
          clump->distribution = (u8)EdFileReadChar();
        } else {
          clump->area_shape = 1;
          clump->distribution = 1;
        }
        if (version >= 6) {
          clump->kind = (u8)EdFileReadChar();
        } else {
          clump->kind = 1;
        }
        if (version >= 4) {
          clump->seed = EdFileReadInt();
          clump->min_model_size = EdFileReadFloat();
          clump->max_model_size = EdFileReadFloat();
        } else {
          clump->seed = 0;
          clump->min_model_size = 0.2f;
          clump->max_model_size = 1.7625f;
        }
        if (version >= 5) {
          clump->rotation_z = EdFileReadShort();
          clump->rotation_y = EdFileReadShort();
        } else {
          clump->rotation_z = 0;
          clump->rotation_y = 0;
        }
        if (version >= 6) {
          clump->near_distance = EdFileReadFloat();
          clump->far_distance = EdFileReadFloat();
        } else {
          clump->near_distance = 15.0f;
          clump->far_distance = 25.0f;
        }
        if (version >= 7) {
          clump->follow_terrain = (u8)EdFileReadChar();
          clump->follow_slope = (u8)EdFileReadChar();
          clump->terrain_offset = EdFileReadFloat();
        } else if (clump->kind == 1) {
          clump->follow_terrain = 0;
          clump->terrain_offset = 0.0f;
          clump->follow_slope = 0;
          clump->far_distance = clump->near_distance = 20.0f;
        } else if (clump->kind == 2) {
          clump->follow_terrain = 1;
          clump->follow_slope = 1;
          clump->terrain_offset = 0.05f;
        } else if (clump->kind == 3) {
          clump->follow_terrain = 0;
          clump->follow_slope = 0;
          clump->terrain_offset = 0.0f;
        }
        if (version >= 6 && clump->kind == 3) {
          individual = 0;
          skipped_individuals = 0;
          if (edgra_ind_clumps_used == EdgraMaxIndividualClumps) {
            skipped_individuals = clump->element_count;
            clump->element_count = 0;
          } else {
            while (IndGrassClumpsUsed[individual] != 0) {
              ++individual;
            }
            clump->individual_index = (i16)individual;
            IndGrassClumpsUsed[individual] = 1;
            if (clump->element_count > EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP) {
              skipped_individuals =
                  clump->element_count - EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
              clump->element_count = EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
            }
          }
          for (element = 0; element < clump->element_count; ++element) {
            GetIndGrassClumpInline(individual, element)->position.x =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.y =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.z =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->scale =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->rotation_z =
                EdFileReadShort();
            GetIndGrassClumpInline(individual, element)->rotation_y =
                EdFileReadShort();
          }
          for (element = 0; element < skipped_individuals; ++element) {
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        clump->vector_buffer = (NUVEC *)vector_cursor;
        if (version >= 8) {
          edgra_page_vectors_valid[page] = 1;
          for (element = 0; element < clump->element_count; ++element) {
            clump->vector_buffer[element].x = EdFileReadFloat();
            clump->vector_buffer[element].y = EdFileReadFloat();
            clump->vector_buffer[element].z = EdFileReadFloat();
          }
        } else {
          edgra_page_vectors_valid[page] = 0;
        }
        if (clump->element_count < 4) {
          clump->element_count = 4;
        }
        if (clump->special_index == -1) {
          clump->element_count = 0;
        }
        if (file_index % edgra_clumpthin != 0 && edbits_editmode == 0) {
          clump->element_count = 0;
        } else if (edgra_elementthin != 1 && edbits_editmode == 0) {
          clump->element_count =
              (edgra_elementthin - 1 + clump->element_count) /
              edgra_elementthin;
        }
        if (clump->element_count > 0) {
          ++edgra_clumps_used;
          vector_cursor += clump->element_count * sizeof(NUVEC);
          edgra_last_clump_in_buffer = slot;
          edgra_free_vecbuffer = (void *)vector_cursor;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      {
        void *saved_terrain = (*(void **)&CurTerr);
        if (edgra_page_vectors_valid[page]) {
          (*(void **)&CurTerr) = terrain;
          edgraCalculatePage(page, 0);
          (*(void **)&CurTerr) = saved_terrain;
        }
      }
      if (edbits_editmode != 1 || edgra_vecbuffer == NULL) {
        buffer->addr = vector_cursor;
      }
      return page;
    }
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    return -1;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580ce0
static void UpdateTotalPtls(DEBRIS_INFO *effect) {
  f32 active = 0.0f;
  f32 elapsed = 0.0f;
  f32 ratio;
  i32 i;
  while (elapsed < effect->particle_lifetime) {
    f64 emission =
        (f64)effect->emission_period_random + effect->emission_period;
    f32 remaining = effect->particle_lifetime - elapsed;
    if (remaining < emission) {
      active += remaining;
      elapsed += remaining;
    } else {
      active += emission;
      elapsed += emission;
    }
    remaining = effect->particle_lifetime - elapsed;
    if (remaining < effect->emission_pause) {
      elapsed += remaining;
    } else {
      elapsed += effect->emission_pause;
    }
  }
  ratio = active / elapsed;
  effect->max_particles =
      (i16)(i32)(effect->frequency * ratio * effect->particle_lifetime);
  if (effect->max_particles < 1) {
    effect->max_particles = 1;
  }
  effect->max_particles =
      (i16)(effect->max_particles * (i16)(effect->trail_count + 1));
  for (i = 0; i < 512; ++i) {
    i32 id = edpp_ptls[i].instance_id;
    if (id != -1 && id != 99999) {
      if (((DEBRIS_INFO **)(DebEffectView **)
               debtab)[debkeydata[id].effect_index] == effect) {
        DebReAlloc((struct debris_key_s *)((DsKey *)&debkeydata[id]),
                   effect->max_particles);
      }
    }
  }
}

extern u16 EdFileReadUnsignedShort(void);

// FUNCTION: LEGOBATMAN 0x00580e30
i32 edppLoadPage(char *path, i8 flag, struct nugscn_s *scene) {
  i32 page;
  i32 n;
  i32 version;
  i32 requested;
  i32 skipped = 0;
  i8 original_flag = flag;
  i32 type_index;
  DEBRIS_INFO discarded;
  i32 page_index = -1;
  if (flag == 6) {
    flag = 1;
  } else if (flag == 0) {
    page_index = 0;
  } else if (flag == 5) {
    page_index = 1;
  }
  if (page_index == -1) {
    for (page = 2; page < 8; ++page) {
      if (edpp_page_used[page] == 0) {
        page_index = page;
        break;
      }
    }
    if (page_index == -1) {
      return -1;
    }
  }
  if (EdppUseMemcard) {
    EdFileSetMedia(2);
  } else {
    EdFileSetMedia(1);
  }
  if (EdFileOpen(path, 0) == 0) {
    return -1;
  }
  type_index = 1;
  EdFileSetReadWrongEndianess(1);
  version = EdFileReadInt();
  switch (version < 5) {
  case 0:
    if (version <= 42) {
      edpp_page_used[page_index] = 1;
      EdppPageScenes[page_index] = scene;

      requested = EdFileReadInt();
      if (requested + edpp_types_used > debinf_count) {
        skipped = requested + edpp_types_used - debinf_count;
        requested = debinf_count - edpp_types_used;
        EdppTypesError = 300;
      }
      for (n = 0; n < requested; n++) {
        while (((DEBRIS_INFO **)(DebEffectView **)debtab)[type_index] != NULL) {
          type_index++;
        }
        FileLoadSingleEffectType(&effecttypes[type_index], version, flag);
        effecttypes[type_index].page = (u8)page_index;
        effecttypes[type_index].native_data = NULL;
        effecttypes[type_index].last_render_time = 0.0f;
        ((DEBRIS_INFO **)(DebEffectView **)debtab)[type_index] =
            &effecttypes[type_index];
        UpdateTotalPtls(((DEBRIS_INFO **)(DebEffectView **)debtab)[type_index]);
        edpp_types_used++;
      }
      for (n = 0; n < skipped; ++n) {
        FileLoadSingleEffectType(&discarded, version, flag);
      }

      if (original_flag == 1 || original_flag == 2) {
        i32 index;
        i32 instances = EdFileReadInt();
        if (instances + g_unk00a29550 > 512) {
          instances = 512 - g_unk00a29550;
        }
        edpp_num_orphans = 0;
        index = 0;
        for (n = 0; n < instances; ++n) {
          while (edpp_ptls[index].instance_id != -1) {
            ++index;
          }
          edpp_ptls[index].page = (i8)page_index;
          edpp_ptls[index].position.x = EdFileReadFloat();
          edpp_ptls[index].position.y = EdFileReadFloat();
          edpp_ptls[index].position.z = EdFileReadFloat();
          if (version < 7) {
            edpp_ptls[index].rotation_z = 0;
            edpp_ptls[index].rotation_y = 0;
            edpp_ptls[index].emitter_rotation_z = (i16)EdFileReadInt();
            edpp_ptls[index].emitter_rotation_y = (i16)EdFileReadInt();
          } else {
            edpp_ptls[index].rotation_z = EdFileReadShort();
            edpp_ptls[index].rotation_y = EdFileReadShort();
            edpp_ptls[index].emitter_rotation_z = EdFileReadShort();
            edpp_ptls[index].emitter_rotation_y = EdFileReadShort();
          }
          if (version >= 22) {
            edpp_ptls[index].emitter_rotation_x = EdFileReadShort();
          } else {
            edpp_ptls[index].emitter_rotation_x = 0;
          }
          if (version >= 34) {
            edpp_ptls[index].start_offset = EdFileReadFloat();
          } else if (version >= 8) {
            edpp_ptls[index].start_offset = (f32)(EdFileReadInt() / 60.0);
          } else {
            edpp_ptls[index].start_offset = 0.0f;
          }
          EdFileRead(edpp_ptls[index].name, 16);
          edpp_ptls[index].instance_id = 99999;
          edpp_ptls[index].effect_index = LookupDebrisEffectPageOnly(
              edpp_ptls[index].name, (char)page_index);
          if (edpp_ptls[index].effect_index == -1) {
            ++edpp_num_orphans;
          }
          if (version >= 9) {
            edpp_ptls[index].switch_type = EdFileReadInt();
            edpp_ptls[index].switch_id = EdFileReadInt();
            edpp_ptls[index].switch_variable = EdFileReadFloat();
          } else {
            edpp_ptls[index].switch_type = 0;
            edpp_ptls[index].switch_id = -1;
            edpp_ptls[index].switch_variable = 0.0f;
          }
          if (version >= 12) {
            edpp_ptls[index].reflection_rotation_z = EdFileReadShort();
            edpp_ptls[index].reflection_rotation_y = EdFileReadShort();
            edpp_ptls[index].reflection_offset = EdFileReadFloat();
          } else {
            edpp_ptls[index].reflection_rotation_z = 0;
            edpp_ptls[index].reflection_rotation_y = 0;
            edpp_ptls[index].reflection_offset = 0.0f;
          }
          if (version >= 13) {
            edpp_ptls[index].reflection_bounce = EdFileReadFloat();
          } else {
            edpp_ptls[index].reflection_bounce = 0.9f;
          }
          if (version >= 15) {
            edpp_ptls[index].render_group = EdFileReadShort();
          } else {
            edpp_ptls[index].render_group = 0;
          }
          if (version >= 27) {
            edpp_ptls[index].render_priority = EdFileReadUnsignedShort();
            edpp_ptls[index].dynamic_priority = EdFileReadChar();
          } else {
            edpp_ptls[index].render_priority = 20000;
            if (edpp_ptls[index].effect_index != -1) {
              u8 particle_type = ((DEBRIS_INFO **)(DebEffectView **)
                                      debtab)[edpp_ptls[index].effect_index]
                                     ->particle_type;
              if (particle_type == 2) {
                edpp_ptls[index].render_priority = 40000;
              } else if (particle_type == 3) {
                edpp_ptls[index].render_priority = 30000;
              } else if (particle_type == 0) {
                edpp_ptls[index].render_priority = 20000;
              } else if (particle_type == 7) {
                edpp_ptls[index].render_priority = 10000;
              }
            }
            edpp_ptls[index].dynamic_priority = 0;
          }
          if (version >= 36) {
            edpp_ptls[index].detail_levels = EdFileReadChar();
          } else {
            edpp_ptls[index].detail_levels = 7;
          }
          if (version >= 38) {
            edpp_ptls[index].facing_mode = EdFileReadChar();
            edpp_ptls[index].facing_rotation_x = EdFileReadShort();
            edpp_ptls[index].facing_rotation_y = EdFileReadShort();
          } else {
            edpp_ptls[index].facing_mode = 0;
            edpp_ptls[index].facing_rotation_x = 0;
            edpp_ptls[index].facing_rotation_y = 0;
          }
          ++g_unk00a29550;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      return page_index;
    }
  }
  EdFileSetReadWrongEndianess(0);
  EdFileClose();
  return -1;
}

typedef struct DebKeyView {
  char pad0[0x2d0];
  i32 switch_type;
  i32 switch_id;
  f32 switch_variable;
  i16 refl_z;
  i16 refl_y;
  f32 refl_offset;
  f32 refl_bounce;
  char pad2e8[0x330 - 0x2e8];
} DebKeyView;
// FUNCTION: LEGOBATMAN 0x005813b0
void FUN_005813b0(void) {
  i32 i;
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id == -1) {
      continue;
    }
    edpp_ptls[i].instance_id = -1;
    edpp_ptls[i].effect_index =
        LookupDebrisEffectPageIgnore(edpp_ptls[i].name, 0, 0);
    AddDebrisEffect(&edpp_ptls[i].instance_id, edpp_ptls[i].effect_index,
                    edpp_ptls[i].position.x, edpp_ptls[i].position.y,
                    edpp_ptls[i].position.z);
    if (edpp_ptls[i].instance_id != -1) {
      debkeydata[edpp_ptls[i].instance_id].runtime_created = 0;
      DebrisOrientation(edpp_ptls[i].instance_id, edpp_ptls[i].rotation_z,
                        edpp_ptls[i].rotation_y);
      DebrisEmitterOrientation(
          edpp_ptls[i].instance_id, edpp_ptls[i].emitter_rotation_z,
          edpp_ptls[i].emitter_rotation_y, edpp_ptls[i].emitter_rotation_x);
      DebrisStartOffsetEx(&debkeydata[edpp_ptls[i].instance_id],
                          edpp_ptls[i].start_offset);
      {
        i32 id = edpp_ptls[i].instance_id;
        i32 type = edpp_ptls[i].switch_type;
        i32 switch_id_ = edpp_ptls[i].switch_id;
        f32 variable = edpp_ptls[i].switch_variable;
        if (id != -1) {
          ((DebKeyView *)debkeydata)[id].switch_type = type;
          ((DebKeyView *)debkeydata)[id].switch_id = switch_id_;
          ((DebKeyView *)debkeydata)[id].switch_variable = variable;
        }
      }
      {
        i32 id = edpp_ptls[i].instance_id;
        i16 z = edpp_ptls[i].reflection_rotation_z;
        i16 y = edpp_ptls[i].reflection_rotation_y;
        f32 offset = edpp_ptls[i].reflection_offset;
        f32 bounce = edpp_ptls[i].reflection_bounce;
        if (id != -1) {
          ((DebKeyView *)debkeydata)[id].refl_z = z;
          ((DebKeyView *)debkeydata)[id].refl_y = y;
          ((DebKeyView *)debkeydata)[id].refl_offset = offset;
          ((DebKeyView *)debkeydata)[id].refl_bounce = bounce;
        }
      }
      DebrisSetFacing(edpp_ptls[i].instance_id, edpp_ptls[i].facing_mode,
                      edpp_ptls[i].facing_rotation_x,
                      edpp_ptls[i].facing_rotation_y);
      if (edpp_ptls[i].instance_id != -1) {
        debkeydata[edpp_ptls[i].instance_id].render_group =
            edpp_ptls[i].render_group;
      }
      DebrisSetRoomID(edpp_ptls[i].instance_id,
                      EdppPageScenes[edpp_ptls[i].page]);
    } else {
      edpp_ptls[i].instance_id = 99999;
    }
    g_unk00a0fa1c[edpp_ptls[i].page] = 1;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581590
void edppStartSingleEffect(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    return;
  }
  AddDebrisEffect(&edpp_ptls[index].instance_id, edpp_ptls[index].effect_index,
                  edpp_ptls[index].position.x, edpp_ptls[index].position.y,
                  edpp_ptls[index].position.z);
  if (edpp_ptls[index].instance_id == -1) {
    return;
  }
  debkeydata[edpp_ptls[index].instance_id].runtime_created = 0;
  DebrisOrientation(edpp_ptls[index].instance_id, edpp_ptls[index].rotation_z,
                    edpp_ptls[index].rotation_y);
  DebrisEmitterOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].emitter_rotation_z,
      edpp_ptls[index].emitter_rotation_y, edpp_ptls[index].emitter_rotation_x);
  DebrisStartOffsetEx(&debkeydata[edpp_ptls[index].instance_id],
                      edpp_ptls[index].start_offset);
  DebrisSetTrigger(edpp_ptls[index].instance_id, edpp_ptls[index].switch_type,
                   edpp_ptls[index].switch_id,
                   edpp_ptls[index].switch_variable);
  DebrisReflectionOrientation(
      edpp_ptls[index].instance_id, edpp_ptls[index].reflection_rotation_z,
      edpp_ptls[index].reflection_rotation_y,
      edpp_ptls[index].reflection_offset, edpp_ptls[index].reflection_bounce);
  DebrisSetFacing(edpp_ptls[index].instance_id, edpp_ptls[index].facing_mode,
                  edpp_ptls[index].facing_rotation_x,
                  edpp_ptls[index].facing_rotation_y);
  if (edpp_ptls[index].instance_id != -1) {
    debkeydata[edpp_ptls[index].instance_id].render_group =
        edpp_ptls[index].render_group;
  }
  DebrisSetRoomID(edpp_ptls[index].instance_id,
                  EdppPageScenes[edpp_ptls[index].page]);
  debkeydata[edpp_ptls[index].instance_id].orientation_flags =
      (u8)edpp_ptls[index].detail_levels;
}

#define EDPP_SHELVED 99999

void DebFreeInstantly(i32 *);

void DebFree(i32 *);

typedef struct Unk581730Eff {
  char pad0[0x34];
  f32 f34;
  f32 f38;
} Unk581730Eff;

// FUNCTION: LEGOBATMAN 0x00581730
void FUN_00581730(i32 count) {
  i32 first;
  i32 end;
  i32 i;
  if (count < 1) {
    first = 0;
    end = 0x200;
  } else {
    first = g_unk00a29564;
    end = g_unk00a29564 + count;
    if (end >= 0x200) {
      end = 0x200;
      g_unk00a29564 = 0;
    } else {
      g_unk00a29564 = end;
    }
  }
  for (i = first; i < end; i++) {
    if (edpp_ptls[i].instance_id != -1 &&
        g_unk00a0fa1c[edpp_ptls[i].page] != 0 &&
        edpp_ptls[i].effect_index != -1 &&
        ((i32 *)(DebEffectView **)debtab)[edpp_ptls[i].effect_index] != 0) {
      Unk581730Eff *e = 0;
      f32 dist = 0.0f;
      i32 start;
      i32 stop;
      if (g_unk009e8954[edpp_ptls[i].page] != 0) {
        dist = g_cameraEmitterPos != 0
                   ? NuVecDist(&edpp_ptls[i].position, g_cameraEmitterPos, 0)
                   : 0.0f;
        e = ((Unk581730Eff **)(DebEffectView **)
                 debtab)[edpp_ptls[i].effect_index];
      }
      start = 0;
      stop = 0;
      if (edpp_ptls[i].instance_id == 99999) {
        start = 1;
        if (g_unk009e8954[edpp_ptls[i].page] != 0 &&
            (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
          start = 0;
        }
      } else if (g_unk009e8954[edpp_ptls[i].page] != 0 &&
                 (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
        stop = 1;
      }
      if (start) {
        edpp_ptls[i].instance_id = -1;
        edppStartSingleEffect(i);
        if (edpp_ptls[i].instance_id == -1) {
          edpp_ptls[i].instance_id = 99999;
        }
      } else if (stop) {
        DebFree(&edpp_ptls[i].instance_id);
        edpp_ptls[i].instance_id = 99999;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005818d0
void FUN_005818d0(i32 page) {
  i32 i;
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].page == (i8)page) {
      edpp_ptls[i].effect_index =
          LookupDebrisEffectPageIgnore(edpp_ptls[i].name, page, 0);
    }
  }
  g_unk00a0fa1c[(i8)page] = 1;
  FUN_00581730(-1);
}

// GLOBAL: LEGOBATMAN 0x009e8954
extern i32 g_unk009e8954[];

// FUNCTION: LEGOBATMAN 0x00581930
void Unk_00581930(i32 page) {
  g_unk009e8954[(i8)page] = 1;
  g_unk009e89a8 = 1;
  FUN_005818d0(page);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581960
void edppPtlShelve(i32 index) {
  if (edpp_ptls[index].instance_id != -1 &&
      edpp_ptls[index].instance_id != EDPP_SHELVED) {
    DebFreeInstantly(&edpp_ptls[index].instance_id);
    edpp_ptls[index].instance_id = EDPP_SHELVED;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005819a0
void edppPtlDestroy(i32 index) {
  if (edpp_ptls[index].instance_id != -1) {
    if (edpp_ptls[index].instance_id != EDPP_SHELVED) {
      DebFreeInstantly(&edpp_ptls[index].instance_id);
    }
    --g_unk00a29550;
    edpp_ptls[index].instance_id = -1;
  }
}
void DebFreeOrphansInstantly(struct debris_info_s *effect);

typedef struct Unk5819e0Eff {
  char pad0[0x11];
  i8 page;
} Unk5819e0Eff;

// FUNCTION: LEGOBATMAN 0x005819e0
void edppStopPage(i8 page) {
  i32 i;
  i32 e;
  g_unk00a0fa1c[page] = 0;
  g_unk009e8954[page] = 0;
  g_unk009e89a8 = 0;
  for (i = 0; i < 8; i++) {
    if (g_unk009e8954[i] != 0) {
      g_unk009e89a8 = 1;
      break;
    }
  }
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].instance_id != -1 && edpp_ptls[i].instance_id != 99999) {
      if (edpp_ptls[i].page == page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        edpp_ptls[i].instance_id = 99999;
      } else if (edpp_ptls[i].effect_index > 0 &&
                 ((Unk5819e0Eff **)(DebEffectView **)
                      debtab)[edpp_ptls[i].effect_index] != 0 &&
                 ((Unk5819e0Eff **)(DebEffectView **)
                      debtab)[edpp_ptls[i].effect_index]
                         ->page == page) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
        g_unk00a29550--;
        edpp_ptls[i].instance_id = -1;
      }
    }
  }
  for (e = 1; e < debinf_count; e++) {
    if (((Unk5819e0Eff **)(DebEffectView **)debtab)[e] != 0 &&
        ((Unk5819e0Eff **)(DebEffectView **)debtab)[e]->page == page) {
      i32 k;
      for (k = 0; k < maxdebkeys; k++) {
        if (debkeydata[k].effect_index == e) {
          i32 key = k;
          DebFreeInstantly(&key);
        }
      }
      DebFreeOrphansInstantly(
          (struct debris_info_s *)((DebEffectView **)debtab)[e]);
    }
  }
}

__declspec(dllimport) void __stdcall Sleep(unsigned long ms);

typedef struct PageFreeLock {
  char pad0[0x13];
  char disabled;
  char pad14[0x428 - 0x14];
} PageFreeLock;
typedef struct PageFreeEff {
  char pad0[0x11];
  i8 page;
  char pad12[0x2a8 - 0x12];
  i32 slot;
} PageFreeEff;
typedef struct PageFreeKey {
  char pad0[0x182];
  i16 effect_index;
  char pad184[0x330 - 0x184];
} PageFreeKey;

// FUNCTION: LEGOBATMAN 0x00581b20
void edppClearPage(i8 page) {
  i32 i;
  i32 k;
  i32 key;
  g_unk00a0fa1c[page] = 0;
  edpp_page_used[page] = 0;
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].page == page && edpp_ptls[i].instance_id != -1) {
      if (edpp_ptls[i].instance_id != 99999) {
        DebFreeInstantly(&edpp_ptls[i].instance_id);
      }
      g_unk00a29550--;
      edpp_ptls[i].instance_id = -1;
    }
  }
  for (i = 1; i < debinf_count; i++) {
    if (((PageFreeEff **)debtab)[i] != 0 &&
        ((PageFreeEff **)debtab)[i]->page == page) {
      if (effecttypes[i].disabled != 0) {
        do {
          Sleep(1);
        } while (effecttypes[i].disabled != 0);
      }
      effecttypes[i].disabled = 1;
      for (k = 0; k < maxdebkeys; k++) {
        if (((PageFreeKey *)debkeydata)[k].effect_index == i) {
          key = k;
          DebFreeInstantly(&key);
        }
      }
      DebFreeOrphansInstantly(
          (struct debris_info_s *)((PageFreeEff **)debtab)[i]);
      if (((PageFreeEff **)debtab)[i]->slot != 0) {
        freeDmaDebType--;
        ((i32 *)DmaDebTypes)[freeDmaDebType] =
            ((PageFreeEff **)debtab)[i]->slot;
        ((PageFreeEff **)debtab)[i]->slot = 0;
      }
      ((PageFreeEff **)debtab)[i] = 0;
      edpp_types_used--;
      effecttypes[i].disabled = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00581ca0
void FUN_00581ca0(i32 a) {
  i32 page;
  i32 i;
  if (edpp_ptls[g_unk009eae90].effect_index == a) {
    g_unk009eae90 = -1;
  }
  DebFreeOrphansInstantly(
      (struct debris_info_s *)((DebEffectView **)debtab)[a]);
  page =
      LookupDebrisEffectPageIgnore((char *)((DebEffectView **)debtab)[a], 1, a);
  for (i = 0; i < 512; i++) {
    if (edpp_ptls[i].effect_index == a) {
      if (page == -1) {
        if (edpp_ptls[i].instance_id != page) {
          if (edpp_ptls[i].instance_id != EDPP_SHELVED) {
            DebFreeInstantly(&edpp_ptls[i].instance_id);
          }
          g_unk00a29550--;
          edpp_ptls[i].instance_id = -1;
        }
      } else {
        i32 id = edpp_ptls[i].instance_id;
        if (id != -1 && id != EDPP_SHELVED) {
          debkeydata[id].effect_index = (i16)page;
        }
        edpp_ptls[i].effect_index = page;
      }
    }
  }
  for (i = 0; i < maxdebkeys; i++) {
    if (debkeydata[i].effect_index == a) {
      if (page == -1) {
        i32 k = i;
        DebFreeInstantly(&k);
      } else {
        debkeydata[i].effect_index = (i16)page;
      }
    }
  }
  ((DebEffectView **)debtab)[a] = 0;
  edpp_types_used--;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581dd0
void *terraininit(i32 level_num, void *buffer, void *buffer_end, i32 options,
                  char *path, void *scene, i32 group) {
  return TerrainInitEx(level_num, buffer, buffer_end, options, path, scene,
                       group, 0x1000, 0xc00, 0x100);
}

extern void NewTerrainScaleYMask(NUVEC *, NUVEC *, u8 *, i32, f32, f32, f32,
                                 i32, i32, i32);

// FUNCTION: LEGOBATMAN 0x00581e10
void TerrainPlatformOldUpdate(void) {
  i32 i;
  i32 j;
  if (CurTerr == NULL) {
    return;
  }
  curPickInst = 0;
  for (i = 0; i < CurTerr->removed_platform_count; ++i) {
    DeletePlatinst(CurTerr->removed_platforms[i]);
  }
  CurTerr->removed_platform_count = 0;
  curSphereter = 0;
  for (j = 0; j < CurTerr->max_platforms; ++j) {
    if (CurTerr->platforms[j].scene_object != NULL) {
      CurTerr->platforms[j].previous_matrix =
          *CurTerr->platforms[j].scene_object;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00581ec0
i32 PlatformChecks(i32 count, NUVEC *movement) {
  NUVEC4 points[2];
  f32 dist;
  f32 dist2;
  u8 flags[2];
  TerrainQuery_s *old_query;
  TerrainQuery_s *query;
  i16 *output;
  i16 *input;
  f32 tolerance;
  TERRAIN_GROUP *group;
  i32 platform_index;
  f32 platform_z;
  i32 clear;
  f64 height;
  if (TerI->scan_list == NULL || *(i16 *)TerI->scan_list == 0 ||
      CurTrackInfo == NULL || CurTrackInfo->platform_contact_state == 0 ||
      TerConTol == 0.0f) {
    return count;
  }
  old_query = TerI;
  query = (TerrainQuery_s *)NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI = query;
  output = (i16 *)query->scan_list_storage;
  input = (i16 *)old_query->scan_list;
  while (*input > 0) {
    i32 remaining = output[0] = input[0];
    output[1] = input[1];
    output += 2;
    input += 2;
    for (; remaining > 0; --remaining) {
      *output++ = *input++;
      *output++ = *input++;
    }
  }
  output[0] = 0;
  output[1] = 0;
  TerI->collision_radius = old_query->collision_radius;
  TerI->object_scale = old_query->object_scale;
  TerI->inverse_object_scale_sq = old_query->inverse_object_scale_sq;
  TerI->inverse_collision_radius = old_query->inverse_collision_radius;
  TerI->separation_epsilon = old_query->separation_epsilon;
  TerI->inverse_object_scale = old_query->inverse_object_scale;
  TerI->compare_epsilon = old_query->compare_epsilon;
  TerI->collision_radius_sq = old_query->collision_radius_sq;
  TerI->object_scale_sq = old_query->object_scale_sq;
  TerI->platform_position = old_query->position;
  if (CurTrackInfo != NULL && (CurTrackInfo->flags & 1)) {
    if (CurTerr->platforms[CurTrackInfo->platform_index].rotating) {
      NuMtxInvRSS(
          &tertempmat,
          &CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix);
      tertempvec4.x =
          old_query->position.x -
          CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix.m30;
      tertempvec4.y =
          (old_query->position.y - TerI->collision_radius) *
              TerI->object_scale -
          CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix.m31;
      tertempvec4.z =
          old_query->position.z -
          CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix.m32;
      tertempvec4.w = 1.0f;
      NuVec4MtxTransformVU0(&tertempvec4, &tertempvec4, &tertempmat);
      NuVec4MtxTransformVU0(
          &tertempvec4, &tertempvec4,
          CurTerr->platforms[CurTrackInfo->platform_index].scene_object);
      TerI->platform_position.x = tertempvec4.x;
      height = tertempvec4.y * TerI->inverse_object_scale;
      TerI->platform_position.y = height + TerI->collision_radius;
      TerI->platform_position.z = tertempvec4.z;
    } else {
      TerI->platform_position.x +=
          CurTerr->platforms[CurTrackInfo->platform_index].scene_object->m30 -
          CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix.m30;
      TerI->platform_position.y +=
          (CurTerr->platforms[CurTrackInfo->platform_index].scene_object->m31 -
           CurTerr->platforms[CurTrackInfo->platform_index]
               .previous_matrix.m31) *
          old_query->inverse_object_scale;
      TerI->platform_position.z +=
          CurTerr->platforms[CurTrackInfo->platform_index].scene_object->m32 -
          CurTerr->platforms[CurTrackInfo->platform_index].previous_matrix.m32;
    }
  }
  TerI->position = TerI->platform_normal = TerI->platform_position;
  TerI->movement.x = 0.0f;
  TerI->movement.z = 0.0f;
  tolerance = TerConTol;
  TerI->position.y += tolerance;
  TerI->movement.y = tolerance * -2.0;
  DerotateMovementVector();
  dist = TerI->separation_epsilon;
  TerI->separation_epsilon = 0.0f;
  HitTerrain();
  StorePlatImpact();
  TerI->separation_epsilon = dist;
  TerrainImpactNorm();
  TerrainImpactPlatform(flags);
  if (TerI->hit_type != 0) {
    ShadNorm = TerI->impact_normal;
  }
  TerI->platform_position.y = TerI->position.y - TerI->collision_radius;
  TerI = old_query;
  if (query->hit_type == 0) {
    NuScratchRelease();
    return count;
  }
  if (DebrisFabs(query->platform_normal.y - query->platform_position.y -
                 TerI->collision_radius) > TerConTol * 0.5) {
    NuScratchRelease();
    return count;
  }
  if (query->movement_normal.y < 0.707f) {
    NuScratchRelease();
    return count;
  }
  group = &CurTerr->groups[query->terrain_group_index];
  platform_index = group->scene_index;
  if (movement->y > TerConTol * 0.5 &&
      movement->y >
          TerConTol * 0.5 +
              CurTerr->platforms[platform_index].scene_object->m31 -
              CurTerr->platforms[platform_index].previous_matrix.m31) {
    NuScratchRelease();
    return count;
  }
  if (query->movement_normal.y >= 0.707f && query->terrain_group_index >= 0 &&
      group->chunk_type == 1) {
    CurTerr->platforms[group->scene_index].hit = 1;
  }
  TerI->platform_position.x = query->platform_position.x;
  if (CurTerr->platforms[CurTrackInfo->platform_index].rotating) {
    TerI->platform_position.y =
        TerI->collision_radius + query->platform_position.y;
  } else {
    TerI->platform_position.y =
        TerI->collision_radius + query->platform_position.y + (f64)0.0025f;
  }
  platform_z = query->platform_position.z;
  TerI->platform_position.z = platform_z;
  points[0].x = TerI->platform_position.x - TerI->position.x;
  points[0].y = TerI->platform_position.y - TerI->position.y;
  points[0].z = platform_z - TerI->position.z;
  points[0].w = NuFsqrt(points[0].x * points[0].x + points[0].y * points[0].y +
                        points[0].z * points[0].z);
  points[0].x = NuFdiv(points[0].x, points[0].w);
  points[0].y = NuFdiv(points[0].y, points[0].w);
  points[0].z = NuFdiv(points[0].z, points[0].w);
  points[1].x = TerI->position.x;
  points[1].y = TerI->position.y;
  points[1].z = TerI->position.z;
  clear = TerrainPlatformMoveCheck(
      &TerI->platform_position, &TerI->platform_normal, platform_index, 1, 0);
  if (TerI->hit_type != 0 && TerI->terrain_group_index >= 0) {
    TERRAIN_GROUP *hit_group = &CurTerr->groups[TerI->terrain_group_index];
    if (hit_group->chunk_type == 1) {
      CurTrackInfo->platform_index = hit_group->scene_index;
    }
    if (TerI->platform_normal.y * points[0].y +
            TerI->platform_normal.x * points[0].x +
            TerI->platform_normal.z * points[0].z <
        -(f64)0.7f) {
      clear = 1;
    }
  }
  --count;
  if (clear == 0 && count > 0) {
    dist = (TerI->position.x - points[1].x) * points[0].x +
           (TerI->position.y - points[1].y) * points[0].y +
           (TerI->position.z - points[1].z) * points[0].z;
    if (dist < points[0].w &&
        FullDeflectTest(&TerI->platform_normal, (NUVEC *)&points[0],
                        &TerI->platform_position)) {
      dist2 = points[0].x * TerI->platform_position.x +
              points[0].y * TerI->platform_position.y +
              points[0].z * TerI->platform_position.z;
      if (dist2 > 0.0f) {
        dist2 = (points[0].w - dist) / dist2;
        if (dist2 < (f64)0.8f) {
          TerI->platform_position.x =
              TerI->platform_position.x * dist2 + TerI->position.x;
          TerI->platform_position.y =
              TerI->platform_position.y * dist2 + TerI->position.y;
          TerI->platform_position.z =
              TerI->platform_position.z * dist2 + TerI->position.z;
        }
      }
    }
  } else if (clear != 0) {
    TerrPoly = query->surface;
    TerI->position = TerI->platform_position;
    if (movement->y < 0.0f) {
      FullDeflect(&ShadNorm, &TerI->movement, &TerI->movement);
      FullDeflect(&ShadNorm, movement, movement);
    } else {
      TerI->movement.y *= (f64)0.75f;
    }
    TerI->hit_flags[1] = 1;
    PlatformConnect((char *)old_query->hit_flags, &old_query->movement,
                    movement,
                    CurTerr->groups[query->terrain_group_index].scene_index);
  }
  NuScratchRelease();
  TerI = old_query;
  return count;
}

// name is a pairing hint (saga-pc-guess): verify
// FUNCTION: LEGOBATMAN 0x005826a0
i32 AddMSituExtraTerrRot(i32 source_index, NUMTX *matrix, NUMTX *previous,
                         i32 rotating, TERRSET *source) {
  TERRSET *terrain;
  TERRAIN_GROUP *group;
  i32 index;
  i32 i;

  if (source == NULL) {
    return -1;
  }
  if (CurTerr == NULL) {
    CurTerr = source;
    for (i = 0; i < CurTerr->removed_platform_count; ++i) {
      DeletePlatinst(CurTerr->removed_platforms[i]);
    }
    CurTerr->removed_platform_count = 0;
    curSphereter = 0;
  }
  terrain = CurTerr;
  if (terrain->group_index_count >= terrain->max_group_indices) {
    return -1;
  }
  if (terrain->group_count >= terrain->max_groups) {
    return -1;
  }
  if (matrix == NULL) {
    return -1;
  }
  if (previous == NULL && rotating) {
    return -1;
  }
  if (source->removed_platform_count >= 32) {
    return -1;
  }
  if (source_index >= source->group_count) {
    return -1;
  }
  index = -1;
  for (i = 0; i < terrain->max_platforms; ++i) {
    if (terrain->platforms[i].scene_object == NULL) {
      index = i;
      break;
    }
  }
  if (index == -1) {
    return -1;
  }

  group = &terrain->groups[terrain->group_count];
  *group = source->groups[source_index];
  group->scene_index = index;
  group->chunk_type = 1;
  CurTerr->platforms[index].scene_object = matrix;
  if (rotating) {
    CurTerr->platforms[index].previous_matrix = *previous;
    CurTerr->platforms[index].rotating = 1;
  } else {
    if (previous != NULL) {
      CurTerr->platforms[index].previous_matrix.m30 = previous->m30;
      CurTerr->platforms[index].previous_matrix.m31 = previous->m31;
      CurTerr->platforms[index].previous_matrix.m32 = previous->m32;
    } else {
      CurTerr->platforms[index].previous_matrix.m30 = matrix->m30;
      CurTerr->platforms[index].previous_matrix.m31 = matrix->m31;
      CurTerr->platforms[index].previous_matrix.m32 = matrix->m32;
    }
    CurTerr->platforms[index].rotating = 0;
  }
  group->origin.x = matrix->m30;
  group->origin.y = matrix->m31;
  group->origin.z = matrix->m32;
  CurTerr->platforms[index].terrain_group_index = CurTerr->group_count;
  CurTerr->platforms[index].scene_object_index = 0;
  CurTerr->platforms[index].instance_flags = NULL;
  CurTerr->group_indices[CurTerr->group_index_count] = CurTerr->group_count;
  CurTerr->group_index_count++;
  CurTerr->platforms[index].bounce_impulse = 0.0f;
  CurTerr->platforms[index].bounce_offset = 0.0f;
  CurTerr->platforms[index].bounce_velocity = 0.0f;
  CurTerr->platforms[index].bounce_damping = 0.0f;
  CurTerr->platforms[index].bounce_spring = 0.0f;
  CurTerr->platforms[index].hit = 0;
  if (CurTerr->active_platform_count < 96) {
    CurTerr->active_platform_groups[CurTerr->active_platform_count] =
        CurTerr->group_count;
    CurTerr->active_platform_count++;
  }
  CurTerr->group_count++;
  CurTerr->cells[256].group_count++;
  CurTerr->removed_platforms[CurTerr->removed_platform_count] = index;
  CurTerr->removed_platform_count++;
  return index;
}

// FUNCTION: LEGOBATMAN 0x005829c0
void NewTerrainScaleYMask(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                          i32 object_index, f32 radius, f32 collision_radius,
                          f32 object_scale, i32 embedded_retry, i32 scan_flags,
                          i32 terrain_mask) {
  u8 *info = TerrPolyInfo.material;
  f32 inverse;
  i32 resolved;
  i32 scan_count;
  TERRAIN_SHAPE *surface;
  f32 wall_limit;
  NUVEC before;
  i32 embedded;
  info[0] = 0;
  info[1] = 0;
  info[2] = 0;
  info[3] = 0;
  TerrImpact = 0;
  plathitid = -1;
  TerrPolyObj = -1;
  TerrPoly = 0;
  TerrWallInfo = 0;
  PlatCrush = 0;
  terrhitflags = 0;
  castnum = -1;

  if (CurTerr == NULL) {
    TerImpactData = 0;
    return;
  }

  TerrLastImpact.hit_type = 0.0f;
  CurTrackInfo = ScanTerrId(hit_flags);
  TerrOverRideScan = 0;

  TerI = (TerrainQuery_s *)NuScratchAlloc32(sizeof(TerrainQuery_s));
  TerI->object_scale = object_scale;
  TerI->object_scale_sq = object_scale * object_scale;
  inverse = NuFdiv(1.0f, object_scale);
  TerI->inverse_object_scale = inverse;
  TerI->inverse_object_scale_sq = inverse * inverse;
  TerI->collision_radius = collision_radius;
  inverse = NuFdiv(1.0f, collision_radius);
  TerI->inverse_collision_radius = inverse;
  TerI->collision_radius_sq = collision_radius * collision_radius;

  TerI->start_position.x = TerI->position.x = position->x;
  TerI->start_position.y = TerI->position.y =
      collision_radius * object_scale + position->y;
  TerI->start_position.z = TerI->position.z = position->z;
  TerI->start_movement.x = TerI->movement.x = movement->x;
  TerI->start_movement.y = TerI->movement.y = movement->y;
  TerI->start_movement.z = TerI->movement.z = movement->z;
  TerI->flags &= ~1u;
  TerI->radius = radius;
  TerI->separation_epsilon = 0.005f;
  TerI->object_index = (i16)object_index;
  TerI->hit_flags = hit_flags;
  TerI->compare_epsilon = 0.000005f;
  TerI->scan_result = 0;
  castnum = -1;
  if (scan_flags != 0) {
    scan_flags = 0x40;
  } else {
    scan_flags = 0;
  }
  ScanTerrain(1, terrain_mask, scan_flags);

  if (hit_flags[1] != 0) {
    f32 absolute_x;
    FABS_STORE(absolute_x, movement->x);
    if (absolute_x < radius) {
      f32 absolute_y;
      FABS_STORE(absolute_y, movement->y);
      if (absolute_y < radius) {
        f32 absolute_z;
        FABS_STORE(absolute_z, movement->z);
        if (absolute_z < radius && platinrange == 0) {
          NuScratchRelease();
          terrhitflags |= 2;
          ShadNorm.x = 0.0f;
          ShadNorm.y = 1.0f;
          ShadNorm.z = 0.0f;
          TerrShapeAdjCnt = 0;
          TerImpactData = 0;
          return;
        }
      }
    }
  }

  TerI->position.y = TerI->inverse_object_scale * TerI->position.y;
  TerI->movement.y = TerI->inverse_object_scale * TerI->movement.y;
  hit_flags[0] = 0;
  hit_flags[1] = 0;

  scan_count = PlatformChecks(6, movement);
  do {
    DerotateMovementVector();
    HitTerrain();
    TerrainImpactNorm();
    StorePlatImpact();

    resolved = 0;
    if (TerI->hit_type > 16 && TerI->terrain_group_index != -1 &&
        CurTerr->groups[TerI->terrain_group_index].chunk_type == 1) {
      --scan_count;
      NewTerrStoreAnyInfo();
      before = TerI->position;
      embedded = TerrainPlatformEmbedded(movement);
      if (embedded == 0 &&
          (before.x != TerI->position.x || before.y != TerI->position.y ||
           before.z != TerI->position.z)) {
        resolved = 1;
      }
    }

    if (resolved == 0) {
      --scan_count;
      if (TerI->hit_type != 0 && TerI->terrain_group_index >= 0) {
        ShadNorm = TerI->impact_normal;

        surface = TerI->surface;
        if (surface != NULL) {
          wall_limit = surface->normals[0].y * TerI->movement_normal.y +
                       surface->normals[0].x * TerI->movement_normal.x +
                       surface->normals[0].z * TerI->movement_normal.z;
        } else {
          wall_limit = 0.707f;
        }

        // resolved is 0 here; adding it gives the original's base and index
        if (CurTerr->groups[resolved + TerI->terrain_group_index].chunk_type ==
            1) {
          wall_limit = (TerI->hit_type & 15) > 1 && (f64)0.95f > wall_limit
                           ? 0.98f
                           : 0.707f;
        } else {
          wall_limit = TerI->shape_adjusted != 0 ? 1.1f : -1.1f;
        }

        if (wallover != 0.0f) {
          wall_limit = wallover;
        }
        if ((TerI->hit_type & 15) != 1) {
          wall_limit = 0.707f;
        }
        if (surface != NULL && TerI->terrain_group_index >= 0 &&
            (surface->normal_flags & 0x7c) == 4) {
          TerI->position.x += TerI->movement_normal.x * (f64)0.001f;
          TerI->position.z += TerI->movement_normal.z * (f64)0.001f;
          wall_limit = 1.1f;
        }

        if (TerI->impact_normal.y >= wall_limit &&
            CurTerr->groups[TerI->terrain_group_index].chunk_type == 1) {
          CurTerr
              ->platforms[CurTerr->groups[TerI->terrain_group_index]
                              .scene_index]
              .hit = 1;
        }
      }

      if (TerrShapeAdjCnt != 0) {
        if (TerrShapeSideStep(position, movement, hit_flags) != 0) {
          TerrainImpact(position, movement, hit_flags);
        }
      } else {
        TerrainImpact(position, movement, hit_flags);
      }

      TerrLastImpact.position.x =
          TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
      TerrLastImpact.position.y =
          (TerI->position.y -
           TerI->movement_normal.y * TerI->collision_radius) *
          TerI->object_scale;
      TerrLastImpact.position.z =
          TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
      TerrLastImpact.hit_type = (f32)(i32)TerI->hit_type;
    }

    if (TerI->hit_type != 0) {
      TerrImpact = TerI->surface == NULL ? 2 : 1;
      TerrImpactPos.x =
          TerI->position.x - TerI->movement_normal.x * TerI->collision_radius;
      TerrImpactPos.y = (TerI->position.y -
                         TerI->movement_normal.y * TerI->collision_radius) *
                        TerI->object_scale;
      TerrImpactPos.z =
          TerI->position.z - TerI->movement_normal.z * TerI->collision_radius;
      TerrImpactNormal = TerI->impact_normal;
    }
  } while (TerI->hit_type != 0 && scan_count > 0 &&
           TerI->movement_normal.y * TerI->movement_normal.y +
                   TerI->movement_normal.x * TerI->movement_normal.x +
                   TerI->movement_normal.z * TerI->movement_normal.z <=
               1.5);

  if (TerI->hit_type != 0) {
    position->x = TerI->position.x;
    position->y = TerI->position.y * TerI->object_scale -
                  TerI->collision_radius * TerI->object_scale;
    position->z = TerI->position.z;
  } else if (scan_count > 3 && hit_flags[0] == 0 && hit_flags[1] == 0 &&
             embedded_retry != 0) {
    TerI->position.x = position->x;
    TerI->position.y = TerI->inverse_object_scale * position->y +
                       TerI->collision_radius + (f64)0.003f;
    TerI->position.z = position->z;
    TerI->movement.x = 0.0f;
    TerI->movement.y = -0.007f;
    TerI->movement.z = 0.0f;
    DerotateMovementVector();
    HitTerrain();
    if (TerI->hit_type != 0 && (TerI->terrain_group_index < 0 ||
                                (TerI->surface->normal_flags & 0x7c) != 4)) {
      TerrainImpactNorm();
      ShadNorm = TerI->impact_normal;
      TerI->start_movement.x = movement->x;
      TerI->start_movement.y = movement->y;
      TerI->start_movement.z = movement->z;
      TerrainImpact(position, movement, hit_flags);
      position->x = TerI->position.x;
      position->y = TerI->position.y * TerI->object_scale -
                    TerI->collision_radius * TerI->object_scale;
      position->z = TerI->position.z;
      movement->x = TerI->start_movement.x;
      movement->y = TerI->start_movement.y;
      movement->z = TerI->start_movement.z;
    }
  }

  NuScratchRelease();
  TerrShapeAdjCnt = 0;
  TerImpactData = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583180
void NewTerrainScaleY(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                      i32 object_index, f32 radius, f32 collision_radius,
                      f32 object_scale, i32 embedded_retry, i32 scan_flags) {
  NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                       collision_radius, object_scale, embedded_retry,
                       scan_flags, 0);
}

extern i32 NewRayCastScaleYMask(NUVEC *, NUVEC *, f32, f32, i32, u32);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005831d0
i32 NewRayCastScaleY(NUVEC *position, NUVEC *movement, f32 radius, f32 scale_y,
                     i32 scan_flags) {
  return NewRayCastScaleYMask(position, movement, radius, scale_y, scan_flags,
                              0);
}

typedef struct Fse2Eff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x2f1 - 0x44];
  u8 time_group;
  char pad2f2[0x3e0 - 0x2f2];
  i32 sound_data[12];
} Fse2Eff;
typedef struct Fse2Key {
  char pad0[0x184];
  u8 finite;
  char pad185[0x1d4 - 0x185];
  i32 finite_count;
  u16 emission_disabled;
  char pad1da[0x1e0 - 0x1da];
  f32 emission_time;
  f32 emission_end_time;
  char pad1e8[0x2f5 - 0x1e8];
  u8 process_collision_sound;
  char pad2f6[0x31c - 0x2f6];
  f32 cutoff_distance;
  f32 pad320;
  f32 emission_epoch;
  char pad328[0x330 - 0x328];
} Fse2Key;
extern char *g_unk_00a28cc0;

#define KEY(h) (((Fse2Key *)debkeydata)[h])
#define EFF(e) (((Fse2Eff **)(DebEffectView **)debtab)[e])

// FUNCTION: LEGOBATMAN 0x00583200
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count) {
  i32 sound;
  f32 now;
  f32 offset;
  f32 range;
  f32 volume;
  if (0) {
    // Its address keeps the stand-in on the original's stack convention.
    void *unused = (void *)SetSfxBitOnByIndex;
  }

  if (!debris_suspended && update_debris_enabled) {
    f32 y;
    f32 emission_time;
    y = position->y;
    AddDebrisEffect(handle, effect, position->x, y, position->z);
    if (*handle == -1) {
      return;
    }
    KEY(*handle).finite_count = count;
    now = EFF(effect)->time_group == 4 ? panelglobaltime : globaltime;
    KEY(*handle).emission_disabled = 0;
    emission_time = KEY(*handle).emission_time;
    offset = emission_time - now;
    KEY(*handle).emission_time -= offset;
    KEY(*handle).emission_end_time -= offset;
    KEY(*handle).emission_epoch = KEY(*handle).pad320;
    KEY(*handle).finite = 1;
    KEY(*handle).cutoff_distance =
        g_cameraEmitterPos == 0
            ? 0.0f
            : NuVecDist(position, (NUVEC *)g_cameraEmitterPos, NULL);
    if (KEY(*handle).process_collision_sound != 0) {
      volume = 0.0f;
      if (EFF(effect)->sound_range_override == 0.0f) {
        if (EFF(effect)->sound_range == 0.0f) {
          range = EFF(effect)->clip_extent;
        } else {
          range = EFF(effect)->sound_range;
        }
      } else {
        range = EFF(effect)->sound_range_override;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e) {
            SetSfxBitOnByIndex(EFF(effect)->sound_data[sound * 3]);
          }
        }
        volume = (range - KEY(*handle).cutoff_distance) / range;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e &&
              EFF(effect)->sound_data[sound * 3 + 1] == 1) {
            PlaySfxByIdEx(EFF(effect)->sound_data[sound * 3], position, volume,
                          1.0f);
          }
        }
      }
    }
    if (emitter_momentum != NULL) {
      DebrisEmitterMomentum(*handle, emitter_momentum->x, emitter_momentum->y,
                            emitter_momentum->z);
    }
    if (particle_momentum != NULL) {
      DebrisParticleMomentum(*handle, particle_momentum->x,
                             particle_momentum->y, particle_momentum->z);
    }
  }
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x005834f0
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, NUVEC *position,
                               i32 count) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00583520
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddFiniteShotDebrisEffect2(key, scaled, position, orientation, momentum,
                               count);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583560
void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position,
                                       i32 count, void *user_data) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
  if (*handle != -1) {
    debkeydata[*handle].user_data = user_data;
  }
}

void DebrisProcessControlChunks(i32 a);
void DebrisProcessTriggers(void);
void FUN_0057e960(void);
void FUN_005835b0(void);

typedef struct Unk5835b0Eff {
  char pad0[0x2a8];
  i32 slot;
  f32 age;
  char pad2b0[0x2f1 - 0x2b0];
  u8 kind;
  char pad2f2[0x424 - 0x2f2];
  i32 f424;
} Unk5835b0Eff;
#define DT ((Unk5835b0Eff **)(DebEffectView **)debtab)

void FUN_00581ca0(i32 a);

// FUNCTION: LEGOBATMAN 0x005835b0
void FUN_005835b0(void) {
  g_unk00a2958c++;
  if (g_unk00a2958c > 5) {
    i32 i = g_unk0095e060;
    if ((DT[i] != 0 ? (g_unk00a2958c = 0, 1) : (g_unk00a2958c = 0, 0)) &&
        DT[i]->slot != 0) {
      f32 lim = DT[i]->kind == 4 ? panelglobaltime : globaltime;
      if (lim > DT[i]->age + 5.0) {
        freeDmaDebType--;
        ((i32 *)DmaDebTypes)[freeDmaDebType] = DT[i]->slot;
        DT[i]->slot = 0;
        if (DT[i]->f424 != 0) {
          FUN_00581ca0(i);
          i = g_unk0095e060;
        }
      }
    }
    i++;
    g_unk0095e060 = i;
    if (i >= debinf_count) {
      g_unk0095e060 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005836a0
void FUN_005836a0(i32 a) {
  if (update_debris_enabled && g_unk0095debc && !debris_suspended) {
    panelglobaltime += g_debrisSetterF32;
    debris_render_panel_time += g_debrisSetterF32;
    DebrisProcessControlChunks(1);
    if (!a) {
      if (g_unk009e89a8) {
        FUN_00581730(0x10);
      }
      globaltime += g_debrisSetterF32;
      globalframes++;
      debris_render_global_time += g_debrisSetterF32;
      FUN_005835b0();
      DebrisProcessTriggers();
      DebrisProcessAllocation();
      FUN_0057e960();
      a = 0;
      DebrisProcessControlChunks(a);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583760
void NewTerrain(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                i32 object_index, f32 radius, f32 collision_radius,
                i32 scan_flags) {
  if (CurTerr != NULL) {
    NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                         collision_radius, 1.0f, 0, scan_flags, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005837b0
void Unk_005837b0(void) {}
