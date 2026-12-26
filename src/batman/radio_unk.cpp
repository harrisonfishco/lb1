// batman/radio_unk.cpp: placed by tools/new.py; file name unproven.

#include "../gameapi/gizmo_unk.h"
#include "../gameapi/sfx_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include <stddef.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x004e3390
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x004e3450
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_radio_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/numtx.h"
typedef struct GIZMOSYS_s GIZMOSYS;
typedef struct nugscn_s NUGSCN;

typedef struct RADIOBLOWUP_s {
  numtx_s transform; // 0x00
  u8 pad40[0xa0 - 0x40];
  u32 flags; // 0xa0
  u8 pada4[0xfe - 0xa4];
  char name[1]; // 0xfe
} RADIOBLOWUP;

typedef struct RADIO_s {
  RADIOBLOWUP *blowup; // 0x00
  NUHSPECIAL special;  // 0x04
  f32 time;            // 0x10
} RADIO;

typedef struct RADIOWORLD_s {
  u8 pad0[0x140];
  NUGSCN *current_gscn; // 0x140
  u8 pad144[0x2b0c - 0x144];
  GIZMOSYS *gizmo_sys; // 0x2b0c
} RADIOWORLD;

// GLOBAL: LEGOBATMAN 0x009ccb08
extern RADIO radios[8];
// GLOBAL: LEGOBATMAN 0x009ccb00
extern i32 radios_playing;
// GLOBAL: LEGOBATMAN 0x00960894
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
// GLOBAL: LEGOBATMAN 0x00961104
extern i32 blowup_gizmotype_id;
// GLOBAL: LEGOBATMAN 0x00943b04
f32 g_unk00943b04 = 20.0f; // radio play time

GIZMO *GizmoFindByName(GIZMOSYS *gizmo_sys, i32 type_id, char *name);
i32 NuSpecialFind(NUGSCN *scene, NUHSPECIAL *out, char *name, i32 flags);
char *NuSpecialGetName(NUHSPECIAL *sp);
numtx_s *NuSpecialGetMtx(NUHSPECIAL *sp);
numtx_s *NuSpecialGetInstanceMtx(NUHSPECIAL *sp);
void NuSpecialUpdate(NUHSPECIAL *sp);
struct GIZMOBLOWUP_s;
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

// GLOBAL: LEGOBATMAN 0x00a95fe0
extern f32 FRAMETIME;
// GLOBAL: LEGOBATMAN 0x00943b08
f32 g_unk00943b08 = 0.5f; // radio pulse period
// GLOBAL: LEGOBATMAN 0x00943b0c
f32 g_unk00943b0c = 0.1f; // radio pulse scale

numtx_s *NuSpecialGetDrawMtx(NUHSPECIAL *sp);
i32 NuSpecialExistsFn(NUHSPECIAL *sp);

// TCS layout, from saga-pc legoapi/audio/radio.h
typedef struct RADIO_ENTRY {  // size 0x14
  struct GIZMOBLOWUP *blowup; // 0x00
  nuhspecial_s special;       // 0x04
  f32 time;                   // 0x10
} RADIO_ENTRY;

extern RADIO_ENTRY RadioEntries[8];

// from saga-pc legogame/radio.cpp
// FUNCTION: LEGOBATMAN 0x004e3480
void ResetRadios(void) {
  memset(RadioEntries, 0, sizeof(RadioEntries));
  radios_playing = 0;
}

// Batman's form of saga legoapi/audio/radio.cpp (NuSinApprox for the pulse)
// FUNCTION: LEGOBATMAN 0x004e34b0
void UpdateRadios() {
  if (radios_playing == 0) {
    return;
  }
  radios_playing = 0;
  RADIO *pool = radios;
  RADIO *radio;
  i32 index;
  nuvec_s scale;
  for (index = 0, radio = pool; index < 8; ++index, ++radio) {
    if (!(radio->time > 0.0f)) {
      continue;
    }
    f32 remaining = radio->time - FRAMETIME;
    radio->time = remaining;
    if (remaining < 0.0f) {
      radio->time = 0.0f;
    } else {
      radios_playing = 1;
    }
    f32 phase = NuFmod(radio->time, g_unk00943b08);
    i32 angle = (i32)((f64)phase * 65536.0);
    if (radio->blowup != NULL) {
      GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)radio->blowup);
      scale.x = NuSinApprox(angle) * g_unk00943b0c + 1.0;
      scale.y = scale.z = scale.x;
      NuMtxPreScale(&radio->blowup->transform, &scale);
      radio->blowup->flags |= 0x10000;
      PlaySfx("swdisco", (nuvec_s *)&radio->blowup->transform.m30);
    } else {
      if (NuSpecialExistsFn(&radio->special) == 0) {
        continue;
      }
      numtx_s *source = NuSpecialGetMtx(&radio->special);
      numtx_s *matrix = NuSpecialGetDrawMtx(&radio->special);
      *matrix = *source;
      if (angle != 0) {
        scale.x = (f32)((f64)NuSinApprox(angle) * (f64)g_unk00943b0c + 1.0);
        scale.y = scale.z = scale.x;
        NuMtxPreScale(matrix, &scale);
        NuSpecialUpdate(&radio->special);
      }
      PlaySfx("swdisco", (nuvec_s *)&matrix->m30);
    }
  }
}

// Batman's form of saga legoapi/audio/radio.cpp (one search loop for stop)
// FUNCTION: LEGOBATMAN 0x004e36b0
void PlayRadio(char *special_name, char *blowup_name, i32 play) {
  RADIO *radio;
  i32 i;

  if (special_name == NULL && blowup_name == NULL)
    return;
  if (play != 0) {
    for (i = 0, radio = radios; i < 8; i++, radio++) {
      if (radio->time <= 0.0f)
        goto found;
    }
    return;
  found:
    if (blowup_name != NULL) {
      GIZMO *gizmo = GizmoFindByName(((RADIOWORLD *)WORLD)->gizmo_sys,
                                     blowup_gizmotype_id, blowup_name);
      if (gizmo == NULL)
        return;
      radio->blowup = (RADIOBLOWUP *)gizmo->object;
    } else if (special_name == NULL ||
               NuSpecialFind(((RADIOWORLD *)WORLD)->current_gscn,
                             &radio->special, special_name, 1) == 0) {
      return;
    }
    radio->time = g_unk00943b04;
    radios_playing = 1;
    return;
  }

  for (i = 0, radio = radios; i < 8; i++, radio++) {
    if (blowup_name != NULL) {
      if (radio->blowup != NULL &&
          NuStrICmp(radio->blowup->name, blowup_name) == 0) {
        GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)radio->blowup);
        radio->blowup->flags |= 0x10000;
        memset(radio, 0, sizeof(*radio));
        return;
      }
      if (special_name != NULL) {
        char *name = NuSpecialGetName(&radio->special);
        if (name != NULL && NuStrICmp(name, special_name) == 0) {
          numtx_s *source = NuSpecialGetMtx(&radio->special);
          numtx_s *instance = NuSpecialGetInstanceMtx(&radio->special);
          *instance = *source;
          NuSpecialUpdate(&radio->special);
          memset(radio, 0, sizeof(*radio));
          return;
        }
      }
    }
  }
}
