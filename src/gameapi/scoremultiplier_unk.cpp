// gameapi/scoremultiplier_unk.cpp: ScoreMultiplier_* (Mac); file name
// unproven.

#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuvec_api.h"
#include "gamemsg_unk.h"

struct SCOREMULTIPLIER_s {
  u8 pad00[0xa];
  u8 level; // 0x0a
  u8 pad0b;
  f32 timer; // 0x0c
};

// FUNCTION: LEGOBATMAN 0x00635b10
void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time) {
  if (object != 0 && object->score_multiplier != 0) {
    if (object->score_multiplier->level <= max) {
      if (object->score_multiplier->level + amount < max) {
        object->score_multiplier->level += amount;
      } else {
        object->score_multiplier->level = max;
      }
    }
    object->score_multiplier->timer = time;
  }
}

extern const f32 g_unk00851af4;
extern const f32 g_unk0086e040;

extern ADDGAMEMSG AddGameMsg_Default;
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG *message);

// FUNCTION: LEGOBATMAN 0x00635b70
void ScoreMultiplier_DrawGameMessage(GameObject_s *object,
                                     GameObject_s *other) {
  char text[8];
  nuvec_s dir;
  ADDGAMEMSG msg;

  if (object != 0 && object->score_multiplier != 0 &&
      object->score_multiplier->level > 1) {
    NuSPrintf(text, "x%i", object->score_multiplier->level);
    msg = AddGameMsg_Default;
    msg.scale = g_unk008510f4;
    msg.position = &other->v80;
    msg.text = text;
    NuVecSub(&dir, &other->v80, &object->v80);
    NuVecNorm(&dir, &dir);
    NuVecScale(&dir, &dir, g_unk00851af4);
    NuVecAdd(&dir, &dir, msg.position);
    msg.target_position = &dir;
    msg.flags = 0x8017;
    msg.duration = g_unk0086e040;
    AddGameMsg(&msg);
  }
}
