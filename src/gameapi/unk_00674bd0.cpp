// gameapi/unk_00674bd0.cpp: cut out of gameapi/sfx_unk.cpp.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/debris_types.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "anim_unk.h"
#include "basething_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

class SfxThingManager : public ThingManager {
public:
  SfxThingManager();
  virtual ~SfxThingManager();
};

// GLOBAL: LEGOBATMAN 0x00ad2a50
extern SfxThingManager *g_sfxThingManager;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00674bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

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
