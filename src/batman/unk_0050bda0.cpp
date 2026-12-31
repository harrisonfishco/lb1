// batman/unk_0050bda0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/ai/aisys_unk.h"
#include "../gameapi/apichar_unk.h"
#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameanim_unk.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/gizmo_unk.h"
#include "../gameapi/gizturret_unk.h"
#include "../nu2api/nu3d/nudynamiclight_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "levels_types_unk.h"
#include "levels_unk.h"
#include "worldinfo_type_unk.h"
#include <string.h>

struct AISYS_s;
struct GameObject_s;
Unk50c100Sp g_9cedbc = {0};
Unk50c100Sp g_9cedc8 = {0};
static AILOCATOR_s *g_unk009cedd4 = 0;
static AILOCATOR_s *g_unk009cedd8 = 0;
static AILOCATOR_s *g_unk009ceddc = 0;
static GIZAIMESSAGE_s *g_unk009cede0 = 0;
Unk50c100Sp g_9cee10 = {0};
Unk50c100Sp g_9cee1c = {0};
FLIGHTDATA FlightData = {0};
Unk50c100Sp g_9ceefc = {0};
Unk50c100Sp g_9cef08 = {0};
Unk50c100Sp g_9cef1c[3] = {0};
Unk50c100Sp g_9cef40 = {0};
const char *g_unk009cef4c = 0;
nuvec_s *g_unk009cef50 = 0;
f32 g_unk009cef54 = 0.0f;
struct View_00510220;
View_00510220 *g_unk009cef58 = 0;
GIZAIMESSAGE_s *g_unk009cef5c = 0;
Unk50c100Sp g_9cef60 = {0};
Unk50c100Sp g_9cef6c = {0};
nugscn_s *g_unk009cef78 = 0;
extern DiscoFloor g_disco;
extern Unk50c100Sp g_9cf3e0;

static f32 NuFabs(f32 f);
static f32 NuFsign(f32 f);
static i16 NuASin(f32 sin);
static i16 NuACos(f32 cos);
static f32 NuSinApprox(i32 angle);
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct AILOCATOR_s;
static AILOCATOR_s *g_unk009ced78 = 0;
static AILOCATOR_s *g_unk009ced7c = 0;
static AILOCATOR_s *g_unk009ced80 = 0;
static GIZAIMESSAGE_s *g_unk009ced84 = 0;
static AILOCATOR_s *g_unk009cef7c = 0;
static AILOCATOR_s *g_unk009cef80 = 0;
static AILOCATOR_s *g_unk009cef84 = 0;
static GIZAIMESSAGE_s *g_unk009cef88 = 0;
static AILOCATOR_s *g_unk009cef90 = 0;
static AILOCATOR_s *g_unk009cef94 = 0;
static AILOCATOR_s *g_unk009cef98 = 0;
static GIZAIMESSAGE_s *g_unk009cef9c = 0;
static AILOCATOR_s *g_unk009cefa4 = 0;
static AILOCATOR_s *g_unk009cefa8 = 0;
static AILOCATOR_s *g_unk009cefac = 0;
static GIZAIMESSAGE_s *g_unk009cefb0 = 0;
extern DiscoFloor g_disco;
extern Unk50c100Sp g_9cf3e0;
static i32 g_unk009cf408 = 0;
static f32 g_unk009cf564 = 0.0f;

extern char g_unk009cf404;
i32 FUN_0050c0f0() { return g_unk009cf404 != 0; }

i32 NuRand(struct NURAND *rand);

struct WORLDINFO_s;
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void *memset(void *dst, int c, unsigned int n);
struct nugscn_s;
struct nuhspecial_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *out, char *name, i32 flags);
struct nuhspecial_s;
i32 NuSpecialExistsFn(nuhspecial_s *sp);
AIAREA_s *AISysFindArea(AISYS_s *sys, char *name);
char *FUN_005cab70(WORLDINFO_s *obj, const char *name);
struct GIZMO_s;
struct GIZMOSYS_s;
GIZMO_s *GizmoFindByName(GIZMOSYS_s *sys, i32 type, char *name);
struct GIZAIMESSAGE_s;
struct GIZAIMESSAGESYS_s;
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *msg);
struct GIZAIMESSAGE_s;
extern GIZAIMESSAGE_s *g_unk009ca264[8];
struct GIZAIMESSAGESYS_s;
extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern void *g_9cf3ec[3];
struct HubSpecialView;
extern HubSpecialView *g_unk009c9fc0[12];
struct Unk504850Giz;
struct Unk504850Giz;
extern i32 netclient;
extern i32 force_gizmotype_id;
extern i32 g_9cedb8;

void SlumsB_Init(WORLDINFO_s *world_) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVec4Copy(0, 0);
    NuACos(0);
  }
  WORLDINFO_s *world = world_;
  char buf[32];
  if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) == 0) {
    (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) = CheckGizAIMessage(
        (GIZAIMESSAGESYS_s *)gizaimessagesys, "DiscoComplete", 0);
  }
  if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) != 0 &&
      (*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value != 1.0f) {
    memset(&g_disco, 0, sizeof(g_disco));
  }
  g_disco.count = 0;
  do {
    if (g_disco.count < 9)
      sprintf(buf, "dot_off_0%d", g_disco.count + 1);
    else
      sprintf(buf, "dot_off_%d", g_disco.count + 1);
    NuSpecialFind(world->current_gscn,
                  (nuhspecial_s *)g_disco.dot_off[g_disco.count].d, buf, 1);
    if (g_disco.count < 9)
      sprintf(buf, "dot_flash_0%d", g_disco.count + 1);
    else
      sprintf(buf, "dot_flash_%d", g_disco.count + 1);
    NuSpecialFind(world->current_gscn,
                  (nuhspecial_s *)g_disco.dot_flash[g_disco.count].d, buf, 1);
    if (g_disco.count < 9)
      sprintf(buf, "dot_select_0%d", g_disco.count + 1);
    else
      sprintf(buf, "dot_select_%d", g_disco.count + 1);
    NuSpecialFind(world->current_gscn,
                  (nuhspecial_s *)g_disco.dot_select[g_disco.count].d, buf, 1);
    if (g_disco.count < 9)
      sprintf(buf, "dot_finish_0%d", g_disco.count + 1);
    else
      sprintf(buf, "dot_finish_%d", g_disco.count + 1);
    NuSpecialFind(world->current_gscn,
                  (nuhspecial_s *)g_disco.dot_finish[g_disco.count].d, buf, 1);
    if (g_disco.count < 9)
      sprintf(buf, "dot_on_0%d", g_disco.count + 1);
    else
      sprintf(buf, "dot_on_%d", g_disco.count + 1);
    NuSpecialFind(world->current_gscn,
                  (nuhspecial_s *)g_disco.dot_on[g_disco.count].d, buf, 1);
    if (!NuSpecialExistsFn((nuhspecial_s *)g_disco.dot_off[g_disco.count].d) ||
        !NuSpecialExistsFn(
            (nuhspecial_s *)g_disco.dot_flash[g_disco.count].d) ||
        !NuSpecialExistsFn(
            (nuhspecial_s *)g_disco.dot_select[g_disco.count].d) ||
        !NuSpecialExistsFn(
            (nuhspecial_s *)g_disco.dot_finish[g_disco.count].d)) {
      break;
    }
    g_disco.count++;
  } while (g_disco.count < 16);
  g_disco.area = (void *)AISysFindArea(world->aisys, "DISCO");
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cee10, "walllights1",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cee1c, "walllights2",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9ceefc,
                "walllights1_disco", 1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cef08,
                "walllights2_disco", 1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cef60, "striplights1",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cef6c, "striplights1b",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cedbc, "discolight1",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cedc8, "discolight2",
                1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cf3e0,
                "discorm_wall_on", 1);
  NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cef40,
                "discorm_wall_off", 1);
  (*(void **)&g_unk009c9fc0[0]) =
      (void *)FUN_005cab70(world, "build_discoball");
  (*(void **)&g_unk009c9fc0[1]) = (void *)FUN_005cab70(world, "build_column1");
  (*(void **)&g_unk009c9fc0[2]) = (void *)FUN_005cab70(world, "build_column2");
  i32 i;
  for (i = 0; i < 3; i++) {
    sprintf(buf, "disco_on_spin%d", i + 3);
    NuSpecialFind(world->current_gscn, (nuhspecial_s *)&g_9cef1c[i], buf, 1);
    if (netclient == 0) {
      sprintf(buf, "disco_off%d", i + 1);
      g_9cf3ec[i] = GizmoFindByName(world->gizmo_sys, force_gizmotype_id, buf);
    }
  }
  g_9cedb8 = 0;
}

extern i16 g_unk009cf3f8;
extern i16 g_unk009cf3fa;
extern i16 g_unk009cf3fc;
extern i16 g_unk009cf3fe;
extern i16 g_unk009cf400;

struct Unk0050c6d0AnimSet {
  char pad0[0x18];
  i32 state; // 0x18
};
struct Unk0050c6d0Force {
  char pad0[0x28];
  Unk0050c6d0AnimSet *anim_set; // 0x28
};
struct Unk0050c6d0Gizmo {
  Unk0050c6d0Force *force;
};
struct GIZMOSYS_s;
struct GIZMO_s;
struct GIZAIMESSAGESYS_s;
struct GIZAIMESSAGE_s;
void SetGizAIMessageValue(GIZAIMESSAGESYS_s *sys, char const *name, f32 value,
                          GIZAIMESSAGE_s *out);
// The setter leaves the message it found in eax.
typedef void *(*Unk00663810Fn)(GIZAIMESSAGESYS_s *, char const *, f32,
                               GIZAIMESSAGE_s *);
void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 b);

void SlumsB_Reset(WORLDINFO_s *world_) {
  WORLDINFO_s *world = world_;
  i32 i;
  if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) == 0) {
    (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) = CheckGizAIMessage(
        (GIZAIMESSAGESYS_s *)gizaimessagesys, "DiscoComplete", 0);
  }
  if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) != 0 &&
      (*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value == 1.0f) {
    return;
  }
  memset(g_disco.tile, 0, 16);
  g_disco.state = 0;
  g_disco.select[0] = -1;
  g_disco.select[1] = -1;
  g_disco.timer = 0.0f;
  g_disco.lit = 0;
  g_unk009cf3fa = 0;
  g_unk009cf3fe = 0;
  g_unk009cf3fc = 0;
  g_unk009cf400 = 0;
  g_unk009cf3f8 = -1;
  g_unk009cf404 = 0;
  for (i = 0; i < g_disco.count; i++) {
    NuSpecialSetVisibility(&g_disco.dot_off[i], 1);
    NuSpecialSetVisibility(&g_disco.dot_flash[i], 0);
    NuSpecialSetVisibility(&g_disco.dot_finish[i], 0);
  }
  g_disco.message_3e0 = ((Unk00663810Fn)SetGizAIMessageValue)(
      (GIZAIMESSAGESYS_s *)(void *)gizaimessagesys, "NextDiscoTile", 0.0f, 0);
  g_disco.message_3e4 = ((Unk00663810Fn)SetGizAIMessageValue)(
      (GIZAIMESSAGESYS_s *)(void *)gizaimessagesys, "DiscoComplete", 0.0f, 0);
  for (i = 0; i < 3; i++) {
    NuSpecialSetVisibility(&g_9cef1c[i], 0);
    if (netclient == 0) {
      GizmoSetVisibility(world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i], 1, 0);
      if (g_9cf3ec[i] != 0 &&
          ((Unk0050c6d0Gizmo *)g_9cf3ec[i])->force->anim_set->state == 0) {
        GizmoActivate(world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i], 1, 0);
      }
    }
  }
}

// Exclude index arrives in edx, the wanted value in edi.
static i32 PickNextDiscoTile(i32 value, i32 exclude) {
  i32 list[16];
  i32 count = 0;
  i32 i;
  for (i = 0; i < g_disco.count; i++) {
    if (i != exclude && g_disco.tile[i] == value) {
      list[count++] = i;
    }
  }
  if (count != 0) {
    return list[NuRand(0) % count];
  }
  return -1;
}

struct Unk0050d330Sp {
  char pad[0xc];
};
struct Unk0050d330Mtx {
  f32 m[16];
};
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
struct nuhspecial_s;
struct GIZMOSYS_s;
struct GIZMO_s;
nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
void PlaySfx(char *name, struct nuvec_s *position);
void GizmoSetVisibility(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 visible,
                        i32 b);
extern i16 g_unk009cf402;

// compare saga-pc legogame/episodeII.cpp KaminoDiscoUpdateVisuals
static void SlumsB_Update(WORLDINFO_s *world_) {
  WORLDINFO_s *world = world_;
  i32 i;
  for (i = 0; i < g_disco.count; i++) {
    i32 bit = 1 << i;
    NuSpecialSetVisibility(&g_disco.dot_off[i], 0);
    NuSpecialSetVisibility(&g_disco.dot_flash[i], 0);
    NuSpecialSetVisibility(&g_disco.dot_select[i], 0);
    NuSpecialSetVisibility(&g_disco.dot_on[i], 0);
    NuSpecialSetVisibility(&g_disco.dot_finish[i], 0);
    if (bit & g_unk009cf402) {
      PlaySfx("Puzzle_Simon_Light",
              (nuvec_s *)&((Unk0050d330Mtx * (*)(Unk0050d330Sp *))
                               NuSpecialGetDrawMtx)(
                  (Unk0050d330Sp *)g_disco.dot_finish[i].d)
                  ->m[12]);
    }
  }
  if (g_unk009cf404 != 0) {
    for (i = 0; i < 3; i++) {
      NuSpecialSetVisibility(&g_9cef1c[i], 1);
      GizmoSetVisibility(world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i], 0, 0);
    }
    NuSpecialSetVisibility(&g_9ceefc, 1);
    NuSpecialSetVisibility(&g_9cef08, 1);
    NuSpecialSetVisibility(&g_9cee10, 0);
    NuSpecialSetVisibility(&g_9cee1c, 0);
    NuSpecialSetVisibility(&g_9cef60, 0);
    NuSpecialSetVisibility(&g_9cef6c, 1);
    NuSpecialSetVisibility(&g_9cedbc, 1);
    NuSpecialSetVisibility(&g_9cedc8, 1);
    NuSpecialSetVisibility(&g_9cef40, 0);
    NuSpecialSetVisibility(&g_9cf3e0, 1);
    if (g_disco.lit == 0) {
      PlaySfx("Kam_DiscoFloorPanelDone",
              NuSpecialGetDrawPos((nuhspecial_s *)g_disco.dot_off[i].d));
      g_disco.lit = 1;
    }
  } else {
    for (i = 0; i < 3; i++) {
      NuSpecialSetVisibility(&g_9cef1c[i], 0);
      GizmoSetVisibility(world->gizmo_sys, (GIZMO_s *)g_9cf3ec[i], 1, 0);
    }
    NuSpecialSetVisibility(&g_9ceefc, 0);
    NuSpecialSetVisibility(&g_9cef08, 0);
    NuSpecialSetVisibility(&g_9cee10, 1);
    NuSpecialSetVisibility(&g_9cee1c, 1);
    NuSpecialSetVisibility(&g_9cef60, 1);
    NuSpecialSetVisibility(&g_9cef6c, 0);
    NuSpecialSetVisibility(&g_9cedbc, 0);
    NuSpecialSetVisibility(&g_9cedc8, 0);
    NuSpecialSetVisibility(&g_9cf3e0, 0);
    NuSpecialSetVisibility(&g_9cef40, 1);
  }
}

extern f32 g_unk0094582c;
extern f32 g_unk00945830;
extern f32 FRAMETIME;
extern GameObject_s *Player[8];
extern GameObject_s *player;
extern GameObject_s *player2;
struct Byte71View;
int IsByte71Two(Byte71View *p);
nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);
struct Unk0050cc30Area {
  char pad[0x40];
};

void FUN_0050cc30(WORLDINFO_s *world_) {
  i32 i;
  nuvec_s *pos = 0;
  i32 tile;
  i32 on[2];
  g_unk009cf402 = 0;
  SetGizAIMessageValue((GIZAIMESSAGESYS_s *)(void *)gizaimessagesys,
                       "NextDiscoTile", 0.0f,
                       (GIZAIMESSAGE_s *)g_disco.message_3e0);
  SetGizAIMessageValue((GIZAIMESSAGESYS_s *)(void *)gizaimessagesys,
                       "DiscoComplete", 0.0f,
                       (GIZAIMESSAGE_s *)g_disco.message_3e4);
  switch (g_disco.state) {
  case 2:
    SetGizAIMessageValue((GIZAIMESSAGESYS_s *)(void *)gizaimessagesys,
                         "DiscoComplete", 1.0f,
                         (GIZAIMESSAGE_s *)g_disco.message_3e4);
    g_unk009cf404 = 1;
    for (i = 0; i < g_disco.count; i++) {
      g_disco.tile[i] = 4;
    }
    g_disco.timer = g_disco.timer + FRAMETIME;
    break;
  case 1:
    tile = -1;
    for (i = 0; i < 2; i++) {
      i32 old = g_disco.tile[g_disco.select[i]];
      g_disco.tile[g_disco.select[i]] = 1;
      on[i] = 0;
      if ((u8)g_disco.select[0] != 0xff && (u8)g_disco.select[1] != 0xff) {
        pos = NuSpecialGetPos(
            (nuhspecial_s *)g_disco.dot_flash[g_disco.select[i]].d);
      }
      for (i32 j = 0; j < 8; j++) {
        GameObject_s *obj = Player[j];
        if (pos != 0 && obj != 0 && (obj->flags1fc & 1) != 0 &&
            (obj->flags1fc & 0x1000) != 0 && obj->ground_flags != 0) {
          f32 dx = pos->x - obj->position.x;
          f32 dy = pos->y - obj->position.y;
          f32 dz = pos->z - obj->position.z;
          f32 dist = dx * dx + dy * dy + dz * dz;
          if (dist < g_unk00945830 * g_unk00945830) {
            on[i] = 1;
            g_disco.tile[g_disco.select[i]] = 2;
            if (obj == player) {
              tile = g_disco.select[i];
            }
            break;
          }
        }
      }
      if (old != g_disco.tile[g_disco.select[i]] &&
          g_disco.tile[g_disco.select[i]] == 2) {
        g_unk009cf402 |= 1 << g_disco.select[i];
      }
    }
    if (on[0] != 0 && on[1] != 0) {
      g_disco.timer = 0.0f;
      g_disco.tile[g_disco.select[0]] = 3;
      g_disco.tile[g_disco.select[1]] = 3;
      g_disco.select[0] = PickNextDiscoTile(0, -1);
      g_disco.select[1] = PickNextDiscoTile(0, g_disco.select[0]);
      if (g_disco.select[0] != -1 && g_disco.select[1] != -1) {
        g_disco.tile[g_disco.select[0]] = 1;
        g_disco.tile[g_disco.select[1]] = 1;
      } else {
        g_disco.state = 2;
        for (i = 0; i < g_disco.count; i++) {
          g_disco.tile[i] = 0;
        }
      }
      break;
    }
    g_disco.timer = g_disco.timer + FRAMETIME;
    if (g_disco.timer > g_unk0094582c) {
      g_disco.timer = 0.0f;
      for (i = 0; i < 2; i++) {
        i32 r = PickNextDiscoTile(3, -1);
        if (r != -1) {
          g_disco.tile[r] = 0;
        }
      }
    }
    if (player2 == 0) {
      GameObject_s *other = Player[0];
      if (player == other) {
        other = Player[1];
      }
      if (other != 0) {
        if (tile == g_disco.select[0]) {
          SetGizAIMessageValue((GIZAIMESSAGESYS_s *)(void *)gizaimessagesys,
                               "NextDiscoTile", (f32)(g_disco.select[1] + 1),
                               (GIZAIMESSAGE_s *)g_disco.message_3e0);
        } else if (tile == g_disco.select[1]) {
          SetGizAIMessageValue((GIZAIMESSAGESYS_s *)(void *)gizaimessagesys,
                               "NextDiscoTile", (f32)(g_disco.select[0] + 1),
                               (GIZAIMESSAGE_s *)g_disco.message_3e0);
        }
      }
    }
    break;
  case 0:
    if (IsByte71Two((Byte71View *)(*(void **)&g_unk009c9fc0[0])) &&
        IsByte71Two((Byte71View *)(*(void **)&g_unk009c9fc0[1])) &&
        IsByte71Two((Byte71View *)(*(void **)&g_unk009c9fc0[2]))) {
      if ((world_->aisys->player_1 != 0 &&
           (g_disco.area != 0 &&
            ((1i64 << ((Unk0050cc30Area *)g_disco.area -
                       (Unk0050cc30Area *)world_->aisys->areas)) &
             *(unsigned long long *)((char *)world_->aisys->player_1 +
                                     0x278)) != 0)) ||
          (world_->aisys->player_2 != 0 &&
           (g_disco.area != 0 &&
            ((1i64 << ((Unk0050cc30Area *)g_disco.area -
                       (Unk0050cc30Area *)world_->aisys->areas)) &
             *(unsigned long long *)((char *)world_->aisys->player_1 +
                                     0x278)) != 0))) {
        g_disco.timer = 0.0f;
        g_unk009cf404 = 0;
        g_disco.state = 1;
        g_disco.select[0] = PickNextDiscoTile(0, -1);
        g_disco.select[1] = PickNextDiscoTile(0, g_disco.select[0]);
        if (g_disco.select[0] != -1 && g_disco.select[1] != -1) {
          g_disco.tile[g_disco.select[0]] = 1;
          g_disco.tile[g_disco.select[1]] = 1;
        }
      }
    }
    break;
  }
  g_unk009cf400 = 0;
  g_unk009cf3f8 = 0;
  g_unk009cf3fa = 0;
  g_unk009cf3fc = 0;
  g_unk009cf3fe = 0;
  for (i = 0; i < g_disco.count; i++) {
    switch (g_disco.tile[i]) {
    case 0:
      g_unk009cf3f8 |= 1 << i;
      break;
    case 1:
      g_unk009cf3fa |= 1 << i;
      break;
    case 2:
      g_unk009cf3fc |= 1 << i;
      break;
    case 3:
      g_unk009cf400 |= 1 << i;
      break;
    case 4:
      g_unk009cf3fe |= 1 << i;
      break;
    }
  }
  SlumsB_Update(world_);
}
extern i16 g_unk009cf3f8;
extern i16 g_unk009cf3fa;
extern i16 g_unk009cf3fc;
extern i16 g_unk009cf3fe;
extern i16 g_unk009cf400;

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);

void FUN_0050d330(void) {
  // The five 16-entry special tables are contiguous from dot_off.
  Unk0050d330Sp(*sp)[16] = (Unk0050d330Sp(*)[16])g_disco.dot_off[0].d;
  for (i32 i = 0; i < g_disco.count; i++) {
    Unk0050d330Mtx m = *((Unk0050d330Mtx * (*)(Unk0050d330Sp *))
                             NuSpecialGetDrawMtx)(&sp[3][i]);
    i32 bit = 1 << i;
    if (bit & g_unk009cf3fe) {
      if (i != 5 && i != 6 && i != 9 && i != 10)
        NuSpecialDrawAt((nuhspecial_s *)&sp[3][i], (numtx_s *)&m);
    } else if (bit & g_unk009cf400) {
      NuSpecialDrawAt((nuhspecial_s *)&sp[4][i], (numtx_s *)&m);
    } else if (bit & g_unk009cf3fc) {
      NuSpecialDrawAt((nuhspecial_s *)&sp[2][i], (numtx_s *)&m);
    } else if (bit & g_unk009cf3fa) {
      NuSpecialDrawAt((nuhspecial_s *)&sp[1][i], (numtx_s *)&m);
    } else if (bit & g_unk009cf3f8) {
      NuSpecialDrawAt((nuhspecial_s *)&sp[0][i], (numtx_s *)&m);
    }
  }
}

struct WORLDINFO_s;
extern GameObject_s *g_unk009c9fd0[];

// The three hover-hack areas, 0x9ca160..0x9ca168.
extern AIAREA_s *g_unk009ca160[3];

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, const char *name,
                                  GIZAIMESSAGE_s *msg);
struct AIAREA_s *AISysFindArea(struct AISYS_s *sys, char *name);

void SlumsD_Update(WORLDINFO_s *world_) {
  // By reference: the original never reuses the parameter's stack slot.
  WORLDINFO_s *&world = world_;
  if ((*(GameObject_s **)g_unk009c9fd0) == 0) {
    (*(GameObject_s **)g_unk009c9fd0) =
        GetNamedGameObject(world->aisys, "killermoth_BOSS");
  }
  if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) == 0) {
    (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) =
        CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, "BossPhase", 0);
  }
  if (g_unk009ca160[0] == 0) {
    g_unk009ca160[0] = AISysFindArea(world->aisys, "AREA_HOVERHACK");
  }
  if (g_unk009ca160[1] == 0) {
    g_unk009ca160[1] = AISysFindArea(world->aisys, "AREA_HOVERHACKR");
  }
  if (g_unk009ca160[2] == 0) {
    g_unk009ca160[2] = AISysFindArea(world->aisys, "AREA_HOVERHACKL");
  }
  GIZAIMESSAGE_s *msg = (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]);
  if (msg != 0 && msg->value == 2.0f) {
    GameObject_s *boss = (*(GameObject_s **)g_unk009c9fd0);
    if (boss != 0 && g_unk009ca160[0] != 0 && g_unk009ca160[0]->system != 0 &&
        g_unk009ca160[1] != 0 && g_unk009ca160[1]->system != 0 &&
        g_unk009ca160[2] != 0 && g_unk009ca160[2]->system != 0) {
      __int64 mask = (long long)boss->area_mask;
      g_unk009cf408 = 0;
      if (mask &
          (1 << (i32)(g_unk009ca160[0] - g_unk009ca160[0]->system->areas))) {
        g_unk009cf408 = 1;
      }
      if (mask &
          (1 << (i32)(g_unk009ca160[1] - g_unk009ca160[1]->system->areas))) {
        g_unk009cf408 = 1;
      }
      if (mask &
          (1 << (i32)(g_unk009ca160[2] - g_unk009ca160[2]->system->areas))) {
        g_unk009cf408 = 1;
      }
    }
  }
}

i32 GetUnk009cf408(void) { return g_unk009cf408; }

extern u16 id_HOVERGUNKER;
f32 g_unk00945724 = 2.0f;
static f32 g_unk00945728 = 3.5f, g_unk0094572c = 7.0f, g_unk00945730 = 0.98f;
extern i32 pickup_gizmotype_id;
extern i32 minicut_gizmotype_id;
struct CHARACTERMODEL_s;
f32 AnimEndFrame(CHARACTERMODEL_s *model, i32 animation);
typedef struct GIZOBSTACLESYS_s GIZOBSTACLESYS;
typedef struct GIZOBSTACLE_s GIZOBSTACLE;
GIZOBSTACLE *GizObstacle_FindByName(GIZOBSTACLESYS *sys, char *name);
struct GIZOBSTACLE_s;
extern GIZOBSTACLE_s *g_fa0[8];
extern GIZMO_s *g_unk009ca180[12];
struct AISYS_s;
AILOCATOR_s *AIPathFindLocator(AISYS_s *aisys, char *name);
extern AILOCATOR_s *g_unk009ca2dc[];

void ChemicalWorks_A_Reset(WORLDINFO_s *world_) {
  (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) =
      CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, "GoopCount", 0);
  i32 idx = apicharsys->playermodelids[(i16)id_HOVERGUNKER];
  if (idx != -1) {
    CHARACTERMODEL_s *model = &apicharsys->models[idx];
    if (model->animations[3] != 0) {
      g_unk00945724 = AnimEndFrame(model, 3);
    }
  }
  WORLDINFO_s *world = world_;
  g_unk009ca180[0] =
      GizmoFindByName(world->gizmo_sys, pickup_gizmotype_id, "m_pup1");
  (*(void **)&(*(struct VehiclePadObstacle **)&g_unk009ca180[1])) =
      GizmoFindByName(world->gizmo_sys, minicut_gizmotype_id,
                      "Mini_StationOpe");
  g_fa0[0] = (GIZOBSTACLE_s *)GizObstacle_FindByName(world->giz_obstacle_sys,
                                                     "obst_GoopStatio");
  (*(GameObject_s **)g_unk009c9fd0) =
      GetNamedGameObject(world->aisys, "Char_Hove");
  g_unk009ca160[0] = AISysFindArea(world->aisys, "Goop_Right");
  g_unk009ca160[1] = AISysFindArea(world->aisys, "Goop_Left");
  g_unk009ca2dc[0] = AIPathFindLocator(world->aisys, "Gunker_snap");
}

struct Unk0050d800PathPos {
  i32 v[7];
};
struct Unk0050d800Locator {
  char name[0x10];
  nuvec_s position; // 0x10
  u16 angle;        // 0x1c
  u8 pad1e[2];
  Unk0050d800PathPos path_pos; // 0x20
};
void InitSurfaceInfo(GameObject_s *game_object);
i32 SetObjOnSurface(GameObject_s *o, i32 mode);
extern nuvec_s v000;

void ChemicalWorks_A_Update(WORLDINFO_s *world_) {
  WORLDINFO_s *world = world_;
  GameObject_s *&hover = *(GameObject_s **)(GameObject_s **)g_unk009c9fd0;
  Unk0050d800Locator *&snap = *(Unk0050d800Locator **)&g_unk009ca2dc[0];
  if (hover == 0) {
    hover = GetNamedGameObject(world->aisys, "char_hove");
  }
  if (hover != 0 && g_unk009ca160[0] != 0 && g_unk009ca160[1] != 0 &&
      snap != 0 &&
      (hover->area_mask &
       (1 << (i32)(g_unk009ca160[0] - g_unk009ca160[0]->system->areas)))) {
    if ((Player[0] != 0 &&
         (Player[0]->area_mask &
          (1 << (i32)(g_unk009ca160[1] - g_unk009ca160[1]->system->areas)))) ||
        (Player[1] != 0 &&
         (Player[1]->area_mask &
          (1 << (i32)(g_unk009ca160[1] - g_unk009ca160[1]->system->areas))))) {
      hover->position = snap->position;
      hover->v3dc = hover->position;
      hover->movement_angle = snap->angle;
      hover->facing_angle = snap->angle;
      hover->movement_facing_angle = snap->angle;
      (*(Unk0050d800PathPos *)&hover->path_info.path) = snap->path_pos;
      hover->start_position = hover->collision_position = hover->v98 =
          hover->position;
      hover->saved_position = hover->last_safe_position =
          hover->respawn_position = hover->position;
      hover->velocity = v000;
      InitSurfaceInfo(hover);
      SetObjOnSurface(hover, 0);
    }
  }
}

struct Unk0050db90Inner {
  char pad0[0xc];
  char *p0c;
};
struct Unk0050db90Mid {
  char pad0[8];
  Unk0050db90Inner *p08;
  Unk0050db90Inner *p0c;
};
struct Unk0050db90Out {
  char pad0[0x10];
  f32 f10;
  f32 f14;
  char pad18[0x22];
  i16 s3a;
  char pad3c[6];
  i16 s42;
  f32 f44;
};
extern f32 FRAMETIME;

void FUN_0050db90(GameObject_s *obj, Unk0050db90Out *out) {
  f32 t = 0.0f;
  if ((*(GameObject_s **)g_unk009c9fd0) == 0 ||
      obj == (*(GameObject_s **)g_unk009c9fd0)) {
    f32 x = FRAMETIME * 30.0;
    Unk0050db90Mid *p = (Unk0050db90Mid *)obj->p50;
    if (p->p0c->p0c != 0) {
      x *= (f32) * (char *)(p->p08->p0c + 0xe) / 30.0;
    }
    g_unk009cf564 += x;
    if (g_unk009cf564 >= g_unk00945724) {
      g_unk009cf564 = g_unk009cf564 - (g_unk00945724 - 1.0);
    }
    if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) != 0) {
      t = (*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value / 47.0;
    }
    out->f14 = out->f10 = g_unk009cf564;
    out->s42 = 6;
    out->s3a = 3;
    out->f44 = t;
  }
}

struct nuvec_s;
struct GameObject_s;
struct Unk0050dcd0Obj {
  char pad0[0x30];
  f32 x30;
  f32 y34;
  char pad38[0x48];
  char vel80[0x28];
  f32 fa8;
  char pada8[0x148 - 0xac];
  u32 flags148;
  char pad14c[0x22c - 0x14c];
  f32 f22c;
};
extern nuvec_s g_unk009c59e4;
extern f32 brickimpactwait;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 flags);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);

extern u32 g_unk009623b4;
extern u32 g_unk00aca1f4;
void SurfaceMaskOn(u32 *surface_mask);
void FUN_005f8b20(int *p);

void FUN_0050dca0(i32 unused) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
}

void Unk_0050dcc0(void) {}

void FUN_0050dcd0(Unk0050dcd0Obj *obj) {
  f32 grav = NuVecMagSqr(&g_unk009c59e4);
  f32 t = obj->f22c + 1.0;
  obj->f22c = t;
  if (t > 3.0f) {
    obj->flags148 |= 2;
    f32 h = GameShadow(0, (nuvec_s *)&obj->x30, 2.0f, 0);
    obj->y34 = h;
    obj->fa8 = h;
  }
  nuvec_s *vel = (nuvec_s *)obj->vel80;
  if (NuVecMagSqr(vel) < grav) {
    NuVecAdd(vel, &g_unk009c59e4, vel);
  }
  if (brickimpactwait <= 0.0f) {
    f32 mag = NuVecMag(vel);
    if (mag > 0.0f) {
      if (mag > 1.0f) {
        mag = 1.0f;
      }
      GameAudio_PlaySfxAndSetVolume(
          0x50, (nuvec_s *)&obj->x30,
          NuCosApprox(-(i32)((1.0f - mag) * -16384.0)));
    }
  }
}

#include "../nu2api/nu3d/nuhspecial.h"
#include "worldinfo_unk.h"

struct numtx_s;
struct PART_s;

struct Unk50de30Part {
  numtx_s *matrix;
  void *obj;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  f32 f20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54[(0x9c - 0x54) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8[(0xd8 - 0xb8) / 4];
};

struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern nuhspecial_s LevHSpecial[88];
extern f32 FRAMETIME;
void FUN_0050dcd0(Unk0050dcd0Obj *obj);
void PartKill_ThermalDetonator(PART_s *obj_, i32 arg);
void PartCollide_3D(PART_s *part);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);
struct AddPartParams;
PART_s *AddPart(AddPartParams *part);

static void FUN_0050de30(void *obj) {
  if (obj != 0 && WORLD->lev_objs[211].active != 0) {
    nuvec_s vel = v000;
    nuvec_s centre;
    Unk50de30Part part = (*(Unk50de30Part *)&Default_ADDPART);
    part.obj = obj;
    part.velocity = &vel;
    NuSpecialGetRadius(&LevHSpecial[2], &centre, &part.start_radius);
    part.special = &LevHSpecial[2];
    part.end_radius = part.start_radius;
    part.start_radius = (f64)part.start_radius * 0.5;
    part.pad50 = 0;
    part.kill_fn = ((void (*)(PART_s *))PartKill_ThermalDetonator);
    part.flags = 0x8800212;
    part.impact_fn = ((void (*)(PART_s *))FUN_0050dcd0);
    part.collide = PartCollide_3D;
    part.time_step = FRAMETIME;
    part.fade_time = 6.0f;
    part.f20 = 0.25f;
    AddPart((AddPartParams *)&part);
  }
}

struct Unk0050df70Obstacle {
  u8 pad0[0x34];
  struct Unk0050df70Flags {
    u8 pad0[0xa];
    u16 flags; // 0x0a
  } *p34;
};
struct nuinstanim_s;
nuinstanim_s *NuSpecialGetInstAnim(nuhspecial_s *sp);
extern i32 obstacle_gizmotype_id;
extern f32 LevTime[16];
extern u32 g_unk009ca1b0[2];
extern nuinstanim_s *g_unk009c9ff0[4];
extern f32 g_unk009ceff0;
extern nuvec_s g_unk009cefe4;
extern const nuvec_s g_unk0085eb1c = {0.0f, -0.45f};

void ChemicalWorks_C_Reset(WORLDINFO_s *world) {
  (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) =
      CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys, "BossPhase", 0);
  GIZMO_s *gizmo =
      GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, "Obst_Sliders");
  if (gizmo != 0) {
    Unk0050df70Obstacle *obstacle = (Unk0050df70Obstacle *)gizmo->object;
    g_fa0[0] = (GIZOBSTACLE_s *)obstacle;
    if (obstacle->p34->flags & 1) {
      obstacle->p34->flags &= ~1;
    }
  }
  LevTime[0] = 0.0f;
  NuSpecialFind(world->current_gscn, LevHSpecial, "sliders1", 0);
  NuSpecialFind(world->current_gscn, &LevHSpecial[1], "PaintPipe1", 0);
  NuSpecialFind(WORLD->current_gscn, &LevHSpecial[2], "Bomb", 0);
  if (g_unk009ca1b0[0] & 1) {
    g_unk009c9ff0[0] = NuSpecialGetInstAnim(&LevHSpecial[0]);
  }
  if (g_unk009ca1b0[0] & 2) {
    g_unk009c9ff0[1] = NuSpecialGetInstAnim(&LevHSpecial[1]);
  }
  g_unk009ceff0 = 0.0f;
  g_unk009cefe4 = g_unk0085eb1c;
}

struct Unk0050e0d0Obstacle {
  u8 pad0[0x34];
  GAMEANIMSET_s *set; // 0x34
  u8 pad38[0x60 - 0x38];
  f32 f60; // 0x60
  f32 f64; // 0x64
};
typedef struct GAMEANIMSET_s GAMEANIMSET;
void GetUnk4b5ed0Pos(GameObject_s *obj, nuvec_s *out);
void FUN_004b5f50(WORLDINFO_s *world, struct Zap4e0Obj *obj_, nuvec_s *a,
                  nuvec_s *b, f32 prob);
f32 SeekLinearF(f32 current, f32 target, f32 step);
f32 SeekValF(f32 current, f32 target, f32 rate);
void EvalAnim(nuhspecial_s *special, f32 frame, numtx_s *matrix,
              i32 include_instance_translation);
struct GAMEMESSAGE_s *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                                     nuvec_s *target_position, f32 target_scale,
                                     unsigned char red, unsigned char green,
                                     unsigned char blue, u32 flags,
                                     f32 duration);
struct GAMEANIMSET_s;
i32 GameAnimSet_PlayToFrame(GAMEANIMSET_s *set, f32 target, f32 a, f32 b);
struct GAMEANIMSET_s;
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
void NuSpecialSetDrawPos(nuhspecial_s *special_, nuvec_s *position_);
i32 qrand(void);
extern i32 MiniCutCam;
extern char g_unk009ceff5;

static __forceinline f32 Unk0050e0d0Ratio(const f32 &p, f32 a, f32 b,
                                          i32 strict) {
  if (b < a) {
    if (strict ? p < b : p <= b) {
      return 1.0f;
    }
    if (strict ? p > a : p >= a) {
      return 0.0f;
    }
    return (p - a) / (b - a);
  }
  if (p < a) {
    return 0.0f;
  }
  if (p > b) {
    return 1.0f;
  }
  return (p - b) / (a - b);
}

static __forceinline f32 Unk0050e0d0Rand(f32 hi, f32 lo) {
  return qrand() * ((hi - lo) / 65535.0) + lo;
}

void ChemicalWorks_C_Update(WORLDINFO_s *world) {
  nuvec_s draw;
  nuvec_s diff;
  GameObject_s *&hatter = *(GameObject_s **)(GameObject_s **)g_unk009c9fd0;
  if (hatter == 0) {
    hatter = GetNamedGameObject(world->aisys, "madhatter_1");
  }
  if (hatter != 0 && (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) != 0) {
    if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value == 3.0f) {
      hatter->communicate_blend =
          SeekLinearF(hatter->communicate_blend, 1.0f, FRAMETIME * 5.0);
      i32 found = -1;
      for (i32 i = 0; found == -1; i++) {
        if (i >= 8) {
          break;
        }
        if (Player[i] != 0 && Player[i]->character_context == 0x1c) {
          found = i;
        }
      }
      if (found != -1) {
        hatter->s1644 += FRAMETIME * 196608.0;
        f32 dist = NuVecDist(&hatter->collision_position,
                             &Player[found]->collision_position, 0);
        nuvec_s pos;
        char joint = hatter->p54->game_character->weapon_shoot_locator[0];
        if (joint != -1) {
          pos = *(nuvec_s *)&hatter->locator_matrices[joint].m30;
        } else {
          pos = hatter->upper_position;
        }
        nuvec_s target;
        GetUnk4b5ed0Pos(Player[found], &target);
        FUN_004b5f50(world, (struct Zap4e0Obj *)hatter, &pos, &target, dist);
      } else {
        hatter->s1644 += FRAMETIME * 65536.0;
      }
    } else {
      hatter->communicate_blend =
          SeekLinearF(hatter->communicate_blend, 0.0f, FRAMETIME * 5.0);
    }
  }
  if (g_fa0[0] != 0 && (*(GIZAIMESSAGE_s **)&g_unk009ca264[0]) != 0 &&
      MiniCutCam == 0) {
    char near_player = 0;
    if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value != 2.0f) {
      if ((*(GIZAIMESSAGE_s **)&g_unk009ca264[0])->value != 4.0f) {
        goto sliders_done;
      }
      if (Player[0] != 0 || Player[1] != 0) {
        near_player = 1;
      }
    }
    {
      GAMEANIMSET_s *&set = ((Unk0050e0d0Obstacle *)g_fa0[0])->set;
      if (((Unk0050e0d0Obstacle *)g_fa0[0])->set->playing &&
          GameAnimSet_GetCurrentFrame(((Unk0050e0d0Obstacle *)g_fa0[0])->set) !=
              ((Unk0050e0d0Obstacle *)g_fa0[0])->set->fc) {
        goto sliders_done;
      }
      if (NuFabs(g_unk009cefe4.x - g_unk009ceff0) > 0.0005f) {
        g_unk009cefe4.x = SeekValF(g_unk009cefe4.x, g_unk009ceff0, 3.0f);
      } else if (g_unk009ceff5 != 0 && LevTime[0] < 0.75f) {
        nuvec_s *draw_pos = NuSpecialGetDrawPos(&LevHSpecial[0]);
        NuVecAdd(&draw, draw_pos, &g_unk009cefe4);
        FUN_0050de30(&draw);
        AddGameMessage("X", &draw, 1.0f, &draw, 1.0f, 0xff, 0, 0, 7, 1.0f);
        g_unk009ceff5 = 0;
        LevTime[0] -= FRAMETIME;
      } else if (LevTime[0] < 0.0f) {
        f32 lo = ((Unk0050e0d0Obstacle *)g_fa0[0])->set->max_frame;
        f32 hi = ((Unk0050e0d0Obstacle *)g_fa0[0])->set->min_frame;
        f32 frame;
        if (near_player) {
          numtx_s mtx;
          nuvec_s end;
          nuvec_s start;
          EvalAnim(&LevHSpecial[0], hi, &mtx, 1);
          NuMtxGetTranslation(&mtx, &start);
          EvalAnim(&LevHSpecial[0], lo, &mtx, 1);
          NuMtxGetTranslation(&mtx, &end);
          f32 ratio;
          if (Player[0] != 0) {
            ratio = Unk0050e0d0Ratio(Player[0]->collision_position.z, start.z,
                                     end.z, 0);
            nuvec_s *draw_pos = NuSpecialGetDrawPos(&LevHSpecial[0]);
            NuVecSub(&diff, &Player[0]->collision_position, draw_pos);
            g_unk009ceff0 =
                diff.x < (-0.0f) ? (-0.0f) : (diff.x > 5.0f ? 5.0f : diff.x);
          } else if (Player[1] != 0) {
            ratio = Unk0050e0d0Ratio(Player[1]->collision_position.z, start.z,
                                     end.z, 1);
            nuvec_s *draw_pos = NuSpecialGetDrawPos(&LevHSpecial[0]);
            NuVecSub(&diff, &Player[1]->collision_position, draw_pos);
            g_unk009ceff0 =
                diff.x < (-0.0f) ? (-0.0f) : (diff.x > 5.0f ? 5.0f : diff.x);
          }
          frame = hi + (lo - hi) * ratio;
        } else {
          frame = Unk0050e0d0Rand(lo, hi);
          g_unk009ceff0 = Unk0050e0d0Rand(5.0f, -0.0f);
        }
        Unk0050e0d0Obstacle *obstacle = (Unk0050e0d0Obstacle *)g_fa0[0];
        GameAnimSet_PlayToFrame(obstacle->set, frame, obstacle->f60,
                                obstacle->f64);
        g_unk009ceff5 = 1;
        LevTime[0] = 1.0f;
      } else {
        LevTime[0] -= FRAMETIME;
      }
    }
  }
sliders_done:
  if (NuSpecialExistsFn(&LevHSpecial[0]) != 0 &&
      NuSpecialExistsFn(&LevHSpecial[1]) != 0) {
    nuvec_s *draw_pos = NuSpecialGetDrawPos(&LevHSpecial[0]);
    NuVecAdd(&draw, draw_pos, &g_unk009cefe4);
    NuSpecialSetDrawPos(&LevHSpecial[1], &draw);
  }
}

void Unk_0050e990(void) {}

void RooftopFlight_A_Reset(WORLDINFO_s *world_) {
  WORLDINFO_s *world = world_;
  (*(GameObject_s **)g_unk009c9fd0) =
      GetNamedGameObject(world->aisys, "JokerCopter");
  g_unk009ced78 = AIPathFindLocator(world->aisys, "JokerBombSet1_1");
  g_unk009ced7c = AIPathFindLocator(world->aisys, "JokerBombSet1_2");
  g_unk009ced80 = AIPathFindLocator(world->aisys, "JokerBombSet1_3");
  g_unk009cedd4 = AIPathFindLocator(world->aisys, "JokerBombSet2_1");
  g_unk009cedd8 = AIPathFindLocator(world->aisys, "JokerBombSet2_2");
  g_unk009ceddc = AIPathFindLocator(world->aisys, "JokerBombSet2_3");
  g_unk009cefa4 = AIPathFindLocator(world->aisys, "JokerBombSet3_1");
  g_unk009cefa8 = AIPathFindLocator(world->aisys, "JokerBombSet3_2");
  g_unk009cefac = AIPathFindLocator(world->aisys, "JokerBombSet3_3");
  g_unk009cef7c = AIPathFindLocator(world->aisys, "JokerBombSet4_1");
  g_unk009cef80 = AIPathFindLocator(world->aisys, "JokerBombSet4_2");
  g_unk009cef84 = AIPathFindLocator(world->aisys, "JokerBombSet4_3");
  g_unk009cef90 = AIPathFindLocator(world->aisys, "JokerBombSet5_1");
  g_unk009cef94 = AIPathFindLocator(world->aisys, "JokerBombSet5_2");
  g_unk009cef98 = AIPathFindLocator(world->aisys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase1_1", 0);
  g_unk009cede0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase1_2", 0);
  g_unk009cefb0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase1_3", 0);
  g_unk009cef88 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase1_4", 0);
  g_unk009cef9c = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase1_5", 0);
}

void RooftopFlight_A_Update(WORLDINFO_s *world) {
  if ((*(GameObject_s **)g_unk009c9fd0) != 0) {
    do {
      if ((g_unk009ced84) != 0 && g_unk009ced84->value == 1.0f) {
        g_unk009ced78->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009ced78->position.y -= 0.3f;
        g_unk009ced78->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced7c->position = g_unk009ced78->position;
        g_unk009ced7c->position.y -= 3.0f;
        g_unk009ced7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced80->position = g_unk009ced7c->position;
        g_unk009ced80->position.y -= 3.0f;
        g_unk009ced80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced84->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cede0) != 0 && g_unk009cede0->value == 1.0f) {
        g_unk009cedd4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cedd4->position.y -= 0.3f;
        g_unk009cedd4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cedd8->position = g_unk009cedd4->position;
        g_unk009cedd8->position.y -= 3.0f;
        g_unk009cedd8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ceddc->position = g_unk009cedd8->position;
        g_unk009ceddc->position.y -= 3.0f;
        g_unk009ceddc->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cede0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cefb0) != 0 && g_unk009cefb0->value == 1.0f) {
        g_unk009cefa4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cefa4->position.y -= 0.3f;
        g_unk009cefa4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefa8->position = g_unk009cefa4->position;
        g_unk009cefa8->position.y -= 3.0f;
        g_unk009cefa8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefac->position = g_unk009cefa8->position;
        g_unk009cefac->position.y -= 3.0f;
        g_unk009cefac->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefb0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef88) != 0 && g_unk009cef88->value == 1.0f) {
        g_unk009cef7c->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef7c->position.y -= 0.3f;
        g_unk009cef7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef80->position = g_unk009cef7c->position;
        g_unk009cef80->position.y -= 3.0f;
        g_unk009cef80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef84->position = g_unk009cef80->position;
        g_unk009cef84->position.y -= 3.0f;
        g_unk009cef84->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef88->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef9c) != 0 && g_unk009cef9c->value == 1.0f) {
        g_unk009cef90->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef90->position.y -= 0.3f;
        g_unk009cef90->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef94->position = g_unk009cef90->position;
        g_unk009cef94->position.y -= 3.0f;
        g_unk009cef94->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef98->position = g_unk009cef94->position;
        g_unk009cef98->position.y -= 3.0f;
        g_unk009cef98->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef9c->value = 0.0f;
      }
    } while (0);
  }
}

void Unk_0050f170(void) {}

void RooftopFlight_B_Reset(WORLDINFO_s *world_) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  WORLDINFO_s *world = world_;
  (*(GameObject_s **)g_unk009c9fd0) =
      GetNamedGameObject(world->aisys, "JokerCopter");
  g_unk009ced78 = AIPathFindLocator(world->aisys, "JokerBombSet1_1");
  g_unk009ced7c = AIPathFindLocator(world->aisys, "JokerBombSet1_2");
  g_unk009ced80 = AIPathFindLocator(world->aisys, "JokerBombSet1_3");
  g_unk009cedd4 = AIPathFindLocator(world->aisys, "JokerBombSet2_1");
  g_unk009cedd8 = AIPathFindLocator(world->aisys, "JokerBombSet2_2");
  g_unk009ceddc = AIPathFindLocator(world->aisys, "JokerBombSet2_3");
  g_unk009cefa4 = AIPathFindLocator(world->aisys, "JokerBombSet3_1");
  g_unk009cefa8 = AIPathFindLocator(world->aisys, "JokerBombSet3_2");
  g_unk009cefac = AIPathFindLocator(world->aisys, "JokerBombSet3_3");
  g_unk009cef7c = AIPathFindLocator(world->aisys, "JokerBombSet4_1");
  g_unk009cef80 = AIPathFindLocator(world->aisys, "JokerBombSet4_2");
  g_unk009cef84 = AIPathFindLocator(world->aisys, "JokerBombSet4_3");
  g_unk009cef90 = AIPathFindLocator(world->aisys, "JokerBombSet5_1");
  g_unk009cef94 = AIPathFindLocator(world->aisys, "JokerBombSet5_2");
  g_unk009cef98 = AIPathFindLocator(world->aisys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase2_1", 0);
  g_unk009cede0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase2_2", 0);
  g_unk009cefb0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase2_3", 0);
  g_unk009cef88 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase2_4", 0);
  g_unk009cef9c = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase2_5", 0);
}

void RooftopFlight_B_Update(WORLDINFO_s *world) {
  if ((*(GameObject_s **)g_unk009c9fd0) != 0) {
    do {
      if ((g_unk009ced84) != 0 && g_unk009ced84->value == 1.0f) {
        g_unk009ced78->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009ced78->position.y -= 0.3f;
        g_unk009ced78->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced7c->position = g_unk009ced78->position;
        g_unk009ced7c->position.y -= 3.0f;
        g_unk009ced7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced80->position = g_unk009ced7c->position;
        g_unk009ced80->position.y -= 3.0f;
        g_unk009ced80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced84->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cede0) != 0 && g_unk009cede0->value == 1.0f) {
        g_unk009cedd4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cedd4->position.y -= 0.3f;
        g_unk009cedd4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cedd8->position = g_unk009cedd4->position;
        g_unk009cedd8->position.y -= 3.0f;
        g_unk009cedd8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ceddc->position = g_unk009cedd8->position;
        g_unk009ceddc->position.y -= 3.0f;
        g_unk009ceddc->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cede0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cefb0) != 0 && g_unk009cefb0->value == 1.0f) {
        g_unk009cefa4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cefa4->position.y -= 0.3f;
        g_unk009cefa4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefa8->position = g_unk009cefa4->position;
        g_unk009cefa8->position.y -= 3.0f;
        g_unk009cefa8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefac->position = g_unk009cefa8->position;
        g_unk009cefac->position.y -= 3.0f;
        g_unk009cefac->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefb0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef88) != 0 && g_unk009cef88->value == 1.0f) {
        g_unk009cef7c->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef7c->position.y -= 0.3f;
        g_unk009cef7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef80->position = g_unk009cef7c->position;
        g_unk009cef80->position.y -= 3.0f;
        g_unk009cef80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef84->position = g_unk009cef80->position;
        g_unk009cef84->position.y -= 3.0f;
        g_unk009cef84->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef88->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef9c) != 0 && g_unk009cef9c->value == 1.0f) {
        g_unk009cef90->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef90->position.y -= 0.3f;
        g_unk009cef90->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef94->position = g_unk009cef90->position;
        g_unk009cef94->position.y -= 3.0f;
        g_unk009cef94->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef98->position = g_unk009cef94->position;
        g_unk009cef98->position.y -= 3.0f;
        g_unk009cef98->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef9c->value = 0.0f;
      }
    } while (0);
  }
}

void Unk_0050f970(void) {}

void RooftopFlight_C_Reset(WORLDINFO_s *world_) {
  FUN_005f8b20((int *)&g_unk009623b4);
  SurfaceMaskOn(&g_unk00aca1f4);
  WORLDINFO_s *world = world_;
  (*(GameObject_s **)g_unk009c9fd0) =
      GetNamedGameObject(world->aisys, "JokerCopter");
  (*(GameObject_s **)&g_unk009c9fd0[1]) =
      GetNamedGameObject(world->aisys, "Scareoplane");
  g_unk009ced78 = AIPathFindLocator(world->aisys, "JokerBombSet1_1");
  g_unk009ced7c = AIPathFindLocator(world->aisys, "JokerBombSet1_2");
  g_unk009ced80 = AIPathFindLocator(world->aisys, "JokerBombSet1_3");
  g_unk009cedd4 = AIPathFindLocator(world->aisys, "JokerBombSet2_1");
  g_unk009cedd8 = AIPathFindLocator(world->aisys, "JokerBombSet2_2");
  g_unk009ceddc = AIPathFindLocator(world->aisys, "JokerBombSet2_3");
  g_unk009cefa4 = AIPathFindLocator(world->aisys, "JokerBombSet3_1");
  g_unk009cefa8 = AIPathFindLocator(world->aisys, "JokerBombSet3_2");
  g_unk009cefac = AIPathFindLocator(world->aisys, "JokerBombSet3_3");
  g_unk009cef7c = AIPathFindLocator(world->aisys, "JokerBombSet4_1");
  g_unk009cef80 = AIPathFindLocator(world->aisys, "JokerBombSet4_2");
  g_unk009cef84 = AIPathFindLocator(world->aisys, "JokerBombSet4_3");
  g_unk009cef90 = AIPathFindLocator(world->aisys, "JokerBombSet5_1");
  g_unk009cef94 = AIPathFindLocator(world->aisys, "JokerBombSet5_2");
  g_unk009cef98 = AIPathFindLocator(world->aisys, "JokerBombSet5_3");
  g_unk009ced84 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase3_1", 0);
  g_unk009cede0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase3_2", 0);
  g_unk009cefb0 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase3_3", 0);
  g_unk009cef88 = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase3_4", 0);
  g_unk009cef9c = CheckGizAIMessage((GIZAIMESSAGESYS_s *)gizaimessagesys,
                                    "BombPhase3_5", 0);
}

void RooftopFlight_C_Update(WORLDINFO_s *world) {
  if ((*(GameObject_s **)g_unk009c9fd0) != 0) {
    do {
      if ((g_unk009ced84) != 0 && g_unk009ced84->value == 1.0f) {
        g_unk009ced78->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009ced78->position.y -= 0.3f;
        g_unk009ced78->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced7c->position = g_unk009ced78->position;
        g_unk009ced7c->position.y -= 3.0f;
        g_unk009ced7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced80->position = g_unk009ced7c->position;
        g_unk009ced80->position.y -= 3.0f;
        g_unk009ced80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ced84->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cede0) != 0 && g_unk009cede0->value == 1.0f) {
        g_unk009cedd4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cedd4->position.y -= 0.3f;
        g_unk009cedd4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cedd8->position = g_unk009cedd4->position;
        g_unk009cedd8->position.y -= 3.0f;
        g_unk009cedd8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009ceddc->position = g_unk009cedd8->position;
        g_unk009ceddc->position.y -= 3.0f;
        g_unk009ceddc->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cede0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cefb0) != 0 && g_unk009cefb0->value == 1.0f) {
        g_unk009cefa4->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cefa4->position.y -= 0.3f;
        g_unk009cefa4->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefa8->position = g_unk009cefa4->position;
        g_unk009cefa8->position.y -= 3.0f;
        g_unk009cefa8->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefac->position = g_unk009cefa8->position;
        g_unk009cefac->position.y -= 3.0f;
        g_unk009cefac->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cefb0->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef88) != 0 && g_unk009cef88->value == 1.0f) {
        g_unk009cef7c->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef7c->position.y -= 0.3f;
        g_unk009cef7c->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef80->position = g_unk009cef7c->position;
        g_unk009cef80->position.y -= 3.0f;
        g_unk009cef80->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef84->position = g_unk009cef80->position;
        g_unk009cef84->position.y -= 3.0f;
        g_unk009cef84->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef88->value = 0.0f;
      }
    } while (0);
    do {
      if ((g_unk009cef9c) != 0 && g_unk009cef9c->value == 1.0f) {
        g_unk009cef90->position = *(nuvec_s *)&(*(GameObject_s **)g_unk009c9fd0)
                                       ->locator_matrices[0]
                                       .m30;
        g_unk009cef90->position.y -= 0.3f;
        g_unk009cef90->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef94->position = g_unk009cef90->position;
        g_unk009cef94->position.y -= 3.0f;
        g_unk009cef94->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef98->position = g_unk009cef94->position;
        g_unk009cef98->position.y -= 3.0f;
        g_unk009cef98->path_info = (*(GameObject_s **)g_unk009c9fd0)->path_info;
        g_unk009cef9c->value = 0.0f;
      }
    } while (0);
    GameObject_s *plane = g_unk009c9fd0[1];
    if (plane->flags1414 & 0x1000) {
      plane->flags1310 |= 0x20000000;
    } else {
      plane->flags1310 &= ~0x20000000;
    }
  }
}

extern f32 g_unk0094582c;
extern f32 g_unk00945830;

extern GIZAIMESSAGE_s *g_unk009ca264[8];
void FUN_004e07b0(i16 *ids, nuvec_s *flags_, f32 *alphas, i32 count,
                  void *normal, void *special);

extern GIZAIMESSAGESYS_s *gizaimessagesys;
extern GIZAIMESSAGE_s *g_unk009ca264[8];
extern GIZAIMESSAGESYS_s *gizaimessagesys;

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
struct Unk00503f10View;
struct Unk5103a0Obj;
struct Cam00705500 *NuDynamicLightAlloc(void);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
extern nuvec_s v000;

GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);
GIZMOBLOWUP_s *GizmoBlowUp_FindByName(WORLDINFO_s *world, char *name);
extern nuvec_s v000;

// The original subtracts in 16 bits: its NuASin returns a u16 angle.
static __forceinline i16 Unk0050b6a0Angle(f32 sine) {
  i16 a = 0x4000;
  a -= (u16)NuASin(sine);
  return a;
}
extern Unk5103a0Obj *g_unk009cefb8;
extern f32 g_unk00945734;
extern f32 g_unk00945738;
extern f32 g_unk0094573c;
extern NUVEC g_unk0094574c;

extern "C" void Text3D(char *text, f32 x, f32 y, f32 z, f32 x_scale,
                       f32 y_scale, f32 z_scale, u32 alignment, u8 red,
                       u8 green, u8 blue);
Cam00705500 *NuDynamicLightAlloc(void);

Unk510a90S g_unk009ced8c = {0};
i32 g_unk009cedb4 = 0;
i32 g_9cedb8 = 0;
extern Unk510a90S g_unk009cefbc;
Unk510a90S g_unk009cede8 = {0};
extern i16 id_POLICETRUCK;

extern GIZAIMESSAGE_s *g_unk009ca264[8];
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);
struct nugscn_s *IconScene_FindById(i32 id);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
void GizmoBlowupUpdateMatrix(GIZMOBLOWUP_s *blowup);

void Hint_SetComplete(i32 id);

extern u16 id_CLOWNWALKER;
extern nuvec_s v000;
GameObject_s *GetNamedGameObject(AISYS_s *sys, char *name);

extern i32 g_unk009608a0;
extern i32 FreePlay;
extern LEVELDATA_s *g_unk009ca84c;
GIZMO_s *GizmoFindByData(GIZMOSYS_s *gizmo_sys, i32 type_id, void *data);

void Fairground_C_Reset(WORLDINFO_s *wi) {
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "BossFightPhase", 0);
}

void Fairground_C_AlwaysUpdate(WORLDINFO_s *world) {
  if (FreePlay == 0 && g_unk009ca84c != NULL && g_unk009ca264[0] != NULL &&
      g_unk009ca264[0]->value > 0.0f) {
    g_unk009608a0 = *(i16 *)((u8 *)g_unk009ca84c + 0x62);
  }
}

void FUN_00510220() {
  View_00510220 *p = g_unk009cef58;
  if (p != NULL) {
    if (p->f28 == 1.0f) {
      g_unk009cef4c = "1/3";
    }
    if (p->f28 == 2.0f) {
      g_unk009cef4c = "2/3";
    }
    if (p->f28 == 3.0f) {
      g_unk009cef4c = "3/3";
    }
  }
}

void EvilSlums_A_Reset(WORLDINFO_s *) {
  g_unk009cef58 =
      (View_00510220 *)CheckGizAIMessage(gizaimessagesys, "LapCounter", 0);
  g_unk009cef5c = CheckGizAIMessage(gizaimessagesys, "RaceComplete", 0);
  g_unk009cef54 = 0.15f;
  g_unk009cef4c = "0/3";
  g_unk009cef50 = &v000;
}

void Unk_00510300(void) {}

void FUN_00510310(void) {
  if (g_unk009cef58 != NULL && g_unk009cef58->f28 > 0.0f &&
      g_unk009cef5c != NULL && g_unk009cef5c->value == 0.0f) {
    Text3D((char *)g_unk009cef4c, 0.0f, 0.65f, 0.0f, 0.5f, 0.5f, 0.5f, 0, 255,
           255, 255);
  }
}

void FUN_005103a0(void) {
  g_unk009cefb8 = 0;
  g_unk009cefb8 = (Unk5103a0Obj *)NuDynamicLightAlloc();
  g_unk009cefb8->b5 = 1;
  g_unk009cefb8->b6 = 0;
  g_unk009cefb8->i0 = 2;
  __declspec(align(16)) f32 t[3];
  t[1] = g_unk00945738;
  t[2] = g_unk0094573c;
  f32 *v = g_unk009cefb8->v10;
  v[0] = g_unk00945734;
  v[1] = t[1];
  v[2] = t[2];
  v[3] = 1.0f;
  Unk0050b6a0Obj **light = (Unk0050b6a0Obj **)&g_unk009cefb8;
  (*light)->c48 = *(Unk0050b6a0V3 *)&g_unk0094574c.x;
  Unk0050b6a0Obj *o = *light;
  o->f38 = (f32)Unk0050b6a0Angle(g_unk00945730) * 0.0054931640625;
  o->f40 = 1.0f;
  g_unk009cefb8->f30 = g_unk00945728;
  g_unk009cefb8->f34 = g_unk0094572c;
}

void Unk_005104d0(void) {}

void Unk_005104e0(void) { g_unk009cefb8->pad4 = 1; }

void Unk_005104f0(void) {}

void Unk_00510500(void) {
  if (g_unk009cefb8 != 0) {
    NuDynamicLight::destroy((NuDynamicLight *)g_unk009cefb8);
  }
  g_unk009cefb8 = 0;
}

void Unk_00510530(void) {}

void EvilSlums_D_Reset(WORLDINFO_s *world) {
  g_unk009ced8c.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH3");
  g_unk009cefbc.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH2");
  g_unk009cede8.pad4 =
      (u32)GizObstacle_FindByName(world->giz_obstacle_sys, "HATCH1");
  g_unk009ced8c.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up3");
  g_unk009cefbc.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up2");
  g_unk009cede8.p8 =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "Truck_blow_up1");
  g_unk009ced8c.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus1");
  g_unk009cefbc.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus2");
  g_unk009cede8.pc =
      (Unk510a90Blow *)GizmoBlowUp_FindByName(world, "truck_carcus3");
  g_unk009ced8c.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aisys, "CopCab_1");
  g_unk009cefbc.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aisys, "CopCab_2");
  g_unk009cede8.p1c =
      (Unk510a90Src *)GetNamedGameObject(world->aisys, "CopCab_3");
  g_unk009ced8c.p20 = GetNamedGameObject(world->aisys, "CopTrailer_1");
  g_unk009cefbc.p20 = GetNamedGameObject(world->aisys, "CopTrailer_2");
  g_unk009cede8.p20 = GetNamedGameObject(world->aisys, "CopTrailer_3");
  g_unk009ced8c.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer1", 0);
  g_unk009cefbc.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer2", 0);
  g_unk009cede8.p10 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "SwapTrailer3", 0);
  g_unk009ced8c.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch3Invul", 0);
  g_unk009cefbc.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch2Invul", 0);
  g_unk009cede8.p14 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "Hatch1Invul", 0);
  g_unk009ced8c.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp1", 0);
  g_unk009cefbc.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp2", 0);
  g_unk009cede8.p18 =
      (Unk510a90State *)CheckGizAIMessage(gizaimessagesys, "CabBlownUp3", 0);
  g_unk009ced8c.p0 = (Unk510a90Cam *)AIPathFindLocator(world->aisys, "CabLoc1");
  g_unk009cefbc.p0 = (Unk510a90Cam *)AIPathFindLocator(world->aisys, "CabLoc2");
  g_unk009cede8.p0 = (Unk510a90Cam *)AIPathFindLocator(world->aisys, "CabLoc3");
  g_unk009ced8c.p24 = GizmoFindByData(world->gizmo_sys, obstacle_gizmotype_id,
                                      (void *)g_unk009ced8c.pad4);
  g_unk009cefbc.p24 = GizmoFindByData(world->gizmo_sys, obstacle_gizmotype_id,
                                      (void *)g_unk009cefbc.pad4);
  g_unk009cede8.p24 = GizmoFindByData(world->gizmo_sys, obstacle_gizmotype_id,
                                      (void *)g_unk009cede8.pad4);
  g_unk009ca264[0] = CheckGizAIMessage(gizaimessagesys, "Visible", 0);
  (*(Unk00503f10View **)&g_unk009ca264[1]) =
      (Unk00503f10View *)CheckGizAIMessage(gizaimessagesys, "BeginConvoy", 0);
  g_unk009ca264[2] = CheckGizAIMessage(gizaimessagesys, "StopPlayingHint", 0);
  g_unk009cedb4 = id_POLICETRUCK;
  g_unk009cef78 = IconScene_FindById(g_unk009cedb4);
  NuSpecialFind(g_unk009cef78, LevHSpecial, "ICON_POLICETRUCK", 0);
}

void FUN_00510930(void) {
  u8 flags[3];
  i16 vols[3];
  vols[0] = -1;
  vols[1] = -1;
  vols[2] = -1;
  flags[0] = 0;
  flags[1] = 0;
  flags[2] = 0;
  if ((*(Unk00503f10View **)&g_unk009ca264[1]) != NULL &&
      (*(Unk00503f10View **)&g_unk009ca264[1])->value > 0.0f) {
    if (((Unk510930Obj *)g_unk009ced8c.p8) != NULL &&
        ((Unk510930Obj *)g_unk009ced8c.p8)->flags) {
      flags[0] = ((Unk510930Obj *)g_unk009ced8c.p8)->flags;
    }
    if (((Unk510930Obj *)g_unk009cefbc.p8) != NULL &&
        ((Unk510930Obj *)g_unk009cefbc.p8)->flags) {
      flags[1] = ((Unk510930Obj *)g_unk009cefbc.p8)->flags;
    }
    if (((Unk510930Obj *)g_unk009cede8.p8) != NULL &&
        ((Unk510930Obj *)g_unk009cede8.p8)->flags) {
      flags[2] = ((Unk510930Obj *)g_unk009cede8.p8)->flags;
    }
    ((void (*)(u16 *, NUVEC *, f32 *, i32, i32, i32))FUN_004e07b0)(
        (u16 *)vols, (NUVEC *)flags, NULL, 3, (i32)((char *)LevHSpecial), 0);
  }
}

i32 FUN_00510a30(Unk00510a30Obj *p) {
  if (p != NULL && p->i08 != 0 && p->i10 != 0 && p->i14 != 0 && p->i24 != 0 &&
      p->i20 != 0 && p->i1c != 0 && p->i00 != 0 && p->i18 != 0 && p->i0c != 0) {
    return 1;
  }
  return 0;
}

void FUN_00510a90(Unk510a90S *s, WORLDINFO_s *wi) {
  nuvec_s *v30;
  if (s == 0)
    return;
  if (s->p8 == 0)
    return;
  if (s->p10 == 0)
    return;
  if (s->p14 == 0)
    return;
  if (s->p24 == 0)
    return;
  if (s->p20 == 0)
    return;
  if (s->p1c == 0)
    return;
  if (s->p0 == 0)
    return;
  if (s->p18 == 0)
    return;
  if (s->pc == 0)
    return;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 1.0f)
    s->p8->flags &= 0xff7fffff;
  if (s->p10->f28 == 2.0f && s->p14->f28 == 0.0f)
    s->p8->flags |= 0x800000;
  if (s->p10->f28 == 3.0f)
    GizmoSetVisibility(wi->gizmo_sys, s->p24, 0, 1);
  if (s->p10->f28 == 1.0f && (s->p8->flags & 1) == 0) {
    s->p8->flags |= 0x10000;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->p8, 1);
    GizmoSetVisibility(wi->gizmo_sys, s->p24, 1, 1);
    s->p10->f28 = 2.0f;
  }
  if (s->p1c->b257 != 0)
    s->p18->f28 = 1.0f;
  if (s->p18->f28 == 0.0f) {
    s->p0->v10 = s->p1c->vbc8;
    s->p0->v10.y = s->p0->v10.y + (f64)0.3f;
    s->p0->w20 = s->p1c->w3e8;
  }
  if (gizaimessagesys != 0 && s->p18->f28 == 1.0f) {
    v30 = &s->pc->v30;
    *v30 = s->p1c->vc08;
    s->pc->angle = s->p1c->angle + 0x8000;
    GizmoBlowupUpdateMatrix((GIZMOBLOWUP_s *)s->pc);
    s->p0->v10 = *v30;
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 1);
    s->p18->f28 = 2.0f;
  }
  if ((s->pc->flags & 1) != 0)
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)s->pc, 0);
}

void FUN_00510d90(WORLDINFO_s *wi) {
  if (g_unk009ca264[0] != NULL && g_unk009ca264[0]->value == 0.0f) {
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.p8, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009ced8c.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cefbc.pc, 0);
    GizmoBlowup_SetVisibility((GIZMOBLOWUP_s *)g_unk009cede8.pc, 0);
    GizmoSetVisibility(wi->gizmo_sys, g_unk009ced8c.p24, 0, 1);
    GizmoSetVisibility(wi->gizmo_sys, g_unk009cefbc.p24, 0, 1);
    GizmoSetVisibility(wi->gizmo_sys, g_unk009cede8.p24, 0, 1);
    if (g_unk009cede8.p1c != NULL)
      ((GameObject_s *)g_unk009cede8.p1c)->respawnable = 0;
    if (g_unk009cefbc.p1c != NULL)
      ((GameObject_s *)g_unk009cefbc.p1c)->respawnable = 0;
    if (g_unk009ced8c.p1c != NULL)
      ((GameObject_s *)g_unk009ced8c.p1c)->respawnable = 0;
    g_unk009ca264[0]->value = 1.0f;
  }
  if (g_unk009ca264[2] != NULL && g_unk009ca264[2]->value == 1.0f) {
    Hint_SetComplete(0x1e7);
    g_unk009ca264[2]->value = 2.0f;
  }
  FUN_00510a90(&g_unk009ced8c, wi);
  FUN_00510a90(&g_unk009cefbc, wi);
  FUN_00510a90(&g_unk009cede8, wi);
}

void Unk_00510f40(void) {}

i32 FUN_00510f50(void) {
  WORLDINFO_s *wi = WorldInfo_CurrentlyActive();
  for (i32 i = 0; i < 8; i++) {
    GameObject_s *obj = ((GameObject_s **)Player)[i];
    if (obj != NULL && (obj->b1fc & 0x80) &&
        (u16)obj->character_id == id_CLOWNWALKER) {
      GIZMOBLOWUP_s *blowup = GizmoBlowUp_FindByName(wi, "Truck_blow_up3");
      if (blowup != NULL &&
          NuVecDistSqr((nuvec_s *)((u8 *)blowup + 0x58),
                       &((GameObject_s **)Player)[i]->collision_position,
                       NULL) < 60.0) {
        return 1;
      }
    }
  }
  return 0;
}

// The Flight level scripts (Mac: Flight_Init, Flight_Reset, Flight_Update,
// Flight_A/B/C_*), 0x510ff0..0x5117d0.

#include "../gameapi/gizaimessage_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include <stddef.h>

typedef struct WORLDINFO_s WORLDINFO;

typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;

typedef struct GIZAIMESSAGESYS_s GIZAIMESSAGESYS;

typedef struct FLIGHTEFFECTS_s {
  u8 pad0[0xa78];
  i32 smoke; // 0xa78
  u8 pada7c[0xa8c - 0xa7c];
  i32 fire; // 0xa8c
} FLIGHTEFFECTS;

typedef struct FLIGHTP138_s {
  u8 pad0[8];
  FLIGHTEFFECTS *effects; // 0x08
} FLIGHTP138;

#include "../nu2api/numath/nuvec.h"
struct FLIGHTTURRET {
  u8 pad0[0xe4];
  nuvec_s *pe4; // 0xe4
  u8 pade8[0xf8 - 0xe8];
  f32 ff8; // 0xf8
  u8 padfc[0x12c - 0xfc];
  u8 b12c; // 0x12c
  u8 b12d; // 0x12d
  u8 pad12e[0x13a - 0x12e];
  u16 flags; // 0x13a
};
struct FLIGHTBLOWUP {
  u8 pad0[0xa0];
  u32 flags; // 0xa0
};

extern FLIGHTDATA FlightData;

void Flight_Reset(WORLDINFO *world);
void Flight_Update(WORLDINFO *world);

void Flight_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}
extern i32 g_unk009ca8b8;
extern i32 g_unk00961c48;
int NuSpecialExistsFn(nuhspecial_s *sp);
struct nuvec_s *NuSpecialGetPos(struct nuhspecial_s *sp);
struct GIZTURRET_s *GizTurret_FindByName(struct GIZTURRETSYS_s *system,
                                         char *name);
struct GIZMOBLOWUP_s;

void Flight_Reset(WORLDINFO *world) {
  char name[20];
  nuhspecial_s sp;
  if (world == 0 || *(i32 *)((char *)world + 0x2b0c) == 0)
    return;
  memset(&FlightData, 0, sizeof(FlightData));
  if (*(i32 *)((char *)world + 0x12c) == g_unk009ca8b8) {
    nuvec_s *v = FlightData.vecs;
    i32 i = 0;
    i32 n = 10;
    do {
      i++;
      NuSPrintf(name, "MAD_turret%02d", i);
      NuSpecialFind((nugscn_s *)(*(void **)((char *)world + 0x140)), &sp, name,
                    0);
      if (NuSpecialExistsFn(&sp)) {
        *v = *(nuvec_s *)NuSpecialGetPos(&sp);
        FlightData.vcount++;
      }
      v++;
    } while (--n);
  }
  i32 i = 1;
  FLIGHTTURRETENT *e = FlightData.ent;
  for (i32 n = 0; n < 3; n++, i++, e++) {
    NuSPrintf(name, "turret%d", i);
    void *sys = *(void **)((char *)world + 0x47cc);
    if (sys != 0) {
      e->turret = (FLIGHTTURRET *)GizTurret_FindByName(
          (struct GIZTURRETSYS_s *)sys, name);
      if (e->turret != 0) {
        NuSPrintf(name, "scare_bup%d", i);
        e->blowup =
            (FLIGHTBLOWUP *)GizmoBlowUp_FindByName((WORLDINFO_s *)world, name);
        if (e->blowup != 0) {
          e->count = (u16)FlightData.vcount;
          e->vecs = FlightData.vecs;
          e->state = 0;
          FlightData.count++;
          e->turret->b12d = *(u8 *)&g_unk00961c48;
        }
      }
    }
  }
}

extern u32 g_unk009ca8c0;
extern i32 g_unk00961c4c;
extern i16 g_unk00961c54;
extern i16 g_unk00961c58;

void Flight_Update(WORLDINFO *world) {
  static const f32 wait = 0.3f;
  FLIGHTTURRETENT *e = FlightData.ent;
  for (u32 i = 0; i < FlightData.count; i++, e++) {
    if (e->turret == NULL)
      break;
    if (e->state == 0) {
      if (e->blowup != NULL && (e->blowup->flags & 1) &&
          (e->turret->flags & 2)) {
        e->state = 1;
        e->timer = 0.0f;
        e->turret->flags |= 4;
        e->turret->flags &= ~0x20;
        e->turret->flags &= ~8;
        e->turret->flags |= 0x1000;
        e->turret->flags |= 0x2000;
        e->turret->b12d = g_unk00961c4c;
        e->index = 0;
        if (world->current_level == (void *)g_unk009ca8b8) {
          e->turret->flags |= 1;
        } else if (world->current_level == (void *)g_unk009ca8c0 &&
                   !MiniCutCam && i < 2 && FlightData.mad_turret[i] != NULL) {
          FlightData.mad_turret[i]->value = 1.0f;
          if (FlightData.ent[i ^ 1].blowup != NULL) {
            FlightData.ent[i ^ 1].blowup->flags &= ~0x800000;
            if (FlightData.ent[i ^ 1].turret != NULL)
              FlightData.ent[i ^ 1].turret->flags &= ~2;
          }
        }
      }
    } else if (e->state == 1) {
      if (e->blowup != NULL) {
        if (world->current_level == (void *)g_unk009ca8c0) {
          if (!(e->turret->flags & 0x20)) {
            if (i < 2 && FlightData.mad_turret[i] != NULL &&
                FlightData.mad_turret[i]->value == 2.0f) {
              FlightData.mad_turret[i]->value = 3.0f;
              e->turret->flags &= ~0x1000;
              if (FlightData.boss_chopper != NULL)
                FlightData.boss_chopper->bolt_type = g_unk00961c58;
            }
          } else {
            e->state = 2;
            if (FlightData.boss_chopper != NULL)
              FlightData.boss_chopper->bolt_type = g_unk00961c54;
            if (FlightData.ent[i ^ 1].blowup != NULL) {
              FlightData.ent[i ^ 1].blowup->flags |= 0x800000;
              if (FlightData.ent[i ^ 1].turret != NULL)
                FlightData.ent[i ^ 1].turret->flags |= 2;
            }
          }
        } else if (!(e->blowup->flags & 1)) {
          e->state = 0;
          e->turret->flags &= ~1;
          e->turret->flags &= ~0x2000;
          FlightData.ent[i].turret->b12d = *(u8 *)&g_unk00961c48;
        } else if (world->current_level == (void *)g_unk009ca8b8) {
          e->timer -= FRAMETIME;
          if (e->timer <= 0.0f) {
            e->timer = wait;
            e->turret->pe4 = &e->vecs[e->index];
            e->turret->b12c = 2;
            e->turret->flags |= 0x40;
            e->turret->ff8 = 0.0f;
            e->index++;
            if (e->index >= e->count)
              e->index = 0;
          }
        }
      }
    }
  }
}

void Flight_A_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

void Flight_A_Reset(WORLDINFO *world) { Flight_Reset(world); }

void Flight_A_Update(WORLDINFO *world) { Flight_Update(world); }

void Flight_B_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

void Flight_B_Reset(WORLDINFO *world) { Flight_Reset(world); }

void Flight_B_Update(WORLDINFO *world) { Flight_Update(world); }

void Flight_C_Init(WORLDINFO *world) {
  memset(&FlightData, 0, sizeof(FlightData));
}

extern GIZAIMESSAGESYS *gizaimessagesys;
GIZAIMESSAGE_s *CheckGizAIMessage(GIZAIMESSAGESYS_s *sys, char const *name,
                                  GIZAIMESSAGE_s *message);
GameObject_s *GetNamedGameObject(AISYS_s *ai_sys, char *name);

void Flight_C_Reset(WORLDINFO *world) {
  Flight_Reset(world);
  FlightData.mad_turret[0] =
      CheckGizAIMessage(gizaimessagesys, "MadTurret1", 0);
  FlightData.mad_turret[1] =
      CheckGizAIMessage(gizaimessagesys, "MadTurret2", 0);
  FlightData.boss_chopper =
      GetNamedGameObject(world->aisys, "policeBossChopper");
  if (FlightData.boss_chopper != NULL)
    FlightData.boss_chopper->bolt_type = g_unk00961c54;
}
extern WORLDINFO_s *WORLD;
void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);

void Flight_C_Update(WORLDINFO *world) {
  Flight_Update(world);
  if (FlightData.boss_chopper != NULL &&
      (FlightData.boss_chopper->flags1fc & 0x1000) &&
      FlightData.boss_chopper->current_hp <= 4) {
    AddVariableShotDebrisEffectTimed1(
        *(i32 *)((char *)WORLD->debris_sys->entries + 0xa78),
        &FlightData.boss_chopper->collision_position, 0x1e, FRAMETIME, 0, 0, 0);
    if (FlightData.boss_chopper->current_hp <= 2)
      AddVariableShotDebrisEffectTimed1(
          *(i32 *)((char *)WORLD->debris_sys->entries + 0xa8c),
          &FlightData.boss_chopper->collision_position, 0x1e, FRAMETIME, 0, 0,
          0);
  }
}

extern i32 g_unk009ca8a8; // the crane level's area

i32 TurnOnCraneDirtyHack() {
  return (void *)WORLD->current_level == (void *)g_unk009ca8a8;
}

extern i16 id_FAIRCRANE;

i32 CraneDirtyHackCheck(GameObject_s *obj, GameObject_s *other) {
  if (obj != NULL && other != NULL && other->character_id == id_FAIRCRANE)
    return 1;
  return obj->ground_flags;
}
