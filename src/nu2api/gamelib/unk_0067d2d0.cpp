// nu2api/gamelib/unk_0067d2d0.cpp: TU of unknown name, found by its
// header-static copies (the functions after them are not matched yet).

#include "../nu3d/nucamera.h"
#include "../numath/nuinline_unk.h"
#include "../numath/nutrig.h"
#include "../numath/nutrig_unk.h"
#include "../numusic/debris_types.h"

// GLOBAL: LEGOBATMAN 0x00969210
i32 NuRainKey = -1;
// GLOBAL: LEGOBATMAN 0x00969214
i32 testrain = 1;
// GLOBAL: LEGOBATMAN 0x00969218
NUMTX NuRainOldCameraMtx = {123456.0f, 123456.0f, 123456.0f, 123456.0f,
                            123456.0f, 123456.0f, 123456.0f, 123456.0f,
                            123456.0f, 123456.0f, 123456.0f, 123456.0f,
                            123456.0f, 123456.0f, 123456.0f, 123456.0f};
// GLOBAL: LEGOBATMAN 0x00969258
f32 NuRainUVs[8] = {0.7265625f, 0.171875f, 0.75f,      0.20703125f,
                    0.75f,      0.171875f, 0.7734375f, 0.0087890625f};
// GLOBAL: LEGOBATMAN 0x00ad3998
i32 NuRainTwist = 0;
// GLOBAL: LEGOBATMAN 0x00ad399c
i32 NuRainYaw = 0;
// GLOBAL: LEGOBATMAN 0x00ad39a0
i32 NuRainTilt = 0;
// GLOBAL: LEGOBATMAN 0x00ad39a4
i32 NuRainPitch = 0;
// GLOBAL: LEGOBATMAN 0x00ad39a8
i32 NuRainInactive = 0;
// GLOBAL: LEGOBATMAN 0x00ad39ac
i32 NuRainWob = 0;
// GLOBAL: LEGOBATMAN 0x00ad39b0
f32 NuRainFall = 0.0f;

// FUNCTION: LEGOBATMAN 0x0067d2d0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0067d2f0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067d390
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0067d3a0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0067d2d0(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

i32 DebAlloc(void);
i32 LookupDebrisEffectPage(char *name, i32 page);
void DebReAlloc(DEBRISKEY *key, i32 particle_count);
void DebReAlloc2(DEBRISKEY *key);
void FUN_006eea60(DEBRIS_INFO *effect);
extern "C" int qrand(void);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);

// GLOBAL: LEGOBATMAN 0x0095dec0
extern f32 g_debrisSetterF32;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRIS_INFO **debtab;
// GLOBAL: LEGOBATMAN 0x00a28cc0
extern DEBRISKEY *debkeydata;
// GLOBAL: LEGOBATMAN 0x029f3d20
extern "C" NUCAMERA global_camera;

// from saga-pc nu2api/nurain.c
// FUNCTION: LEGOBATMAN 0x0067d3c0
void NuRainProcess(i32 paused) {
  NuTimeBarSlotBegin(0, 3, (i32) "cre");
  if (NuRainOldCameraMtx.m00 == 123456.0) {
    NuRainOldCameraMtx = global_camera.mtx;
  }
  if (testrain != 0) {
    if (NuRainKey == -1) {
      if (NuRainFall == 0.0f) {
        goto done;
      }
      NuRainInactive = 0;
      NuRainKey = DebAlloc();
      if (NuRainKey == -1) {
        goto done;
      }
      debkeydata[NuRainKey].effect_index =
          (i16)LookupDebrisEffectPage("DAVE_RAIN", 0);
      debkeydata[NuRainKey].visible = 0;
      if (debkeydata[NuRainKey].effect_index != -1) {
        DebReAlloc(&debkeydata[NuRainKey], 0x280);
        debkeydata[NuRainKey].particle_cursor = 0;
        FUN_006eea60(debtab[debkeydata[NuRainKey].effect_index]);
      }
      if (NuRainKey == -1) {
        goto done;
      }
    }
    if (NuRainFall == 0.0f) {
      DebReAlloc(&debkeydata[NuRainKey], 0);
      if (debkeydata[NuRainKey].allocated_chunk_count == 0) {
        NuRainKey = -1;
        goto done;
      }
    }
    if (NuRainKey != -1 && NuRainFall != 0.0f) {
      i32 count;
      i32 i;
      if (debkeydata[NuRainKey].previous_allocated_chunk_count <
          debkeydata[NuRainKey].allocated_chunk_count) {
        DebReAlloc2(&debkeydata[NuRainKey]);
      }
      if (NuFabs(global_camera.mtx.m30 - NuRainOldCameraMtx.m30) > 1.0f ||
          NuFabs(global_camera.mtx.m31 - NuRainOldCameraMtx.m31) > 1.0f ||
          NuFabs(global_camera.mtx.m32 - NuRainOldCameraMtx.m32) > 1.0f) {
        NUVEC delta;
        delta.x = global_camera.mtx.m30 + global_camera.mtx.m20 * 3.5 -
                  NuRainOldCameraMtx.m30 - NuRainOldCameraMtx.m20 * 3.5;
        delta.y = global_camera.mtx.m31 + global_camera.mtx.m21 * 3.5 -
                  NuRainOldCameraMtx.m31 - NuRainOldCameraMtx.m21 * 3.5;
        delta.z = global_camera.mtx.m32 + global_camera.mtx.m22 * 3.5 -
                  NuRainOldCameraMtx.m32 - NuRainOldCameraMtx.m22 * 3.5;
        for (i = 0; i < debkeydata[NuRainKey].allocated_chunk_count * 32; i++) {
          DEBRISPARTICLE *particle =
              &debkeydata[NuRainKey].particle_chunks[i / 32]->particles[i % 32];
          particle->position.x += delta.x;
          particle->position.y += delta.y;
          particle->position.z += delta.z;
        }
        NuRainOldCameraMtx.m30 = global_camera.mtx.m30;
        NuRainOldCameraMtx.m31 = global_camera.mtx.m31;
        NuRainOldCameraMtx.m32 = global_camera.mtx.m32;
      }
      if (debkeydata[NuRainKey].allocated_chunk_count > 0 && paused == 0) {
        if (NuRainFall < 0.25f) {
          count = (i32)(NuRainFall * 64.0);
          if (count == 0) {
            count = 1;
          }
        } else {
          count = 16;
        }
        NuRainWob += 0x2db;
        NuRainTwist += 0x377;
        NuRainPitch =
            0x4000 - NuAtan2D(global_camera.mtx.m11, global_camera.mtx.m21);
        NuRainYaw =
            NuAtan2D(-global_camera.mtx.m20, -global_camera.mtx.m22) - 0x8000;
        NuRainTilt = NuRainPitch * 15 / 8;
        if (NuRainTilt > 0x4000) {
          NuRainTilt = 0x4000;
        } else if (NuRainTilt < -0x4000) {
          NuRainTilt = -0x4000;
        }
        for (i = 0; i < count; i++) {
          DEBRISPARTICLE *particle;
          f32 spread;
          f32 distance;
          f32 height;
          i32 angle;
          if (debkeydata[NuRainKey].particle_cursor >=
              debkeydata[NuRainKey].allocated_chunk_count * 32) {
            debkeydata[NuRainKey].particle_cursor = 0;
          }
          particle =
              &debkeydata[NuRainKey]
                   .particle_chunks[debkeydata[NuRainKey].particle_cursor / 32]
                   ->particles[debkeydata[NuRainKey].particle_cursor % 32];
          particle->start_time = globaltime + g_debrisSetterF32;
          particle->inverse_lifetime = 106.666664f;
          // The (f32) casts here and on distance change no code of their own;
          // they shift the x87 operand order of the momentum.x term below.
          spread = (f32)((1.0 - NuCosApprox(NuRainTilt)) * 3.0 + 1.0);
          angle = (i32)(qrand() * spread * 0.125 - spread * 4096.0);
          distance = (f32)(qrand() / spread * (1.0 / 32768.0));
          distance = (distance * 8.0 + distance * distance) *
                     (NuCosApprox(NuRainTilt) * 0.25 + 0.75);
          height = distance * 0.25 + 1.0 + NuSinApprox(NuRainTilt);
          particle->momentum.x =
              qrand() / 131070.0 + NuCosApprox(NuRainPitch) * 3.0 - 0.25;
          particle->momentum.y = -15.0f;
          particle->momentum.z =
              qrand() / 131070.0 + NuCosApprox(NuRainPitch) * 3.0 - 0.25;
          particle->position.x =
              global_camera.mtx.m30 +
              distance * NuSinApprox(NuRainYaw + angle) -
              NuSinApprox(NuRainYaw) * 2.0 *
                  (NuCosApprox(NuRainTilt) * 0.75 + 0.25) +
              height * particle->momentum.x / particle->momentum.y;
          particle->position.y = global_camera.mtx.m31 + height;
          particle->position.z =
              global_camera.mtx.m32 +
              distance * NuCosApprox(NuRainYaw + angle) -
              NuCosApprox(NuRainYaw) * 2.0 *
                  (NuCosApprox(NuRainTilt) * 0.75 + 0.25) +
              height * particle->momentum.z / particle->momentum.y;
          particle->momentum.x +=
              (global_camera.mtx.m30 - NuRainOldCameraMtx.m30) * 60.0;
          particle->momentum.y +=
              (global_camera.mtx.m31 - NuRainOldCameraMtx.m31) * 60.0;
          particle->momentum.z +=
              (global_camera.mtx.m32 - NuRainOldCameraMtx.m32) * 60.0;
          debkeydata[NuRainKey].particle_cursor++;
        }
      }
    }
  }
done:
  NuRainOldCameraMtx = global_camera.mtx;
  NuTimeBarSlotEnd(0, 3);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
// FUNCTION: LEGOBATMAN 0x0067dbf0
void NuRainSetTexture(f32 u0, f32 v0, f32 u1, f32 v1) {
  f32 left = u0 * 0.00390625;
  f32 right;
  f32 middle;
  NuRainUVs[0] = left;
  NuRainUVs[1] = v0 * 0.00390625;
  right = u1 * 0.00390625;
  NuRainUVs[2] = right;
  middle = (v0 + v1) * 0.001953125;
  NuRainUVs[3] = middle;
  NuRainUVs[5] = middle;
  NuRainUVs[4] = left;
  NuRainUVs[6] = right;
  NuRainUVs[7] = (v1 - v0) * 0.00048828125;
}

// FUNCTION: LEGOBATMAN 0x0067dc80
void Unk_0067dc80(void) {}

// FUNCTION: LEGOBATMAN 0x0067dc90
void Unk_0067dc90(void) {}

// FUNCTION: LEGOBATMAN 0x0067dca0
void Unk_0067dca0(i32 unused) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nurain.c
// FUNCTION: LEGOBATMAN 0x0067dcb0
void NuRainSetFall(f32 fall) {
  if (fall < 0.0f) {
    NuRainFall = 0.0f;
  } else if (fall > 1.0f) {
    NuRainFall = 1.0f;
  } else {
    NuRainFall = fall;
  }
}
