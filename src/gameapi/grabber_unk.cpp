// gameapi/grabber_unk.cpp: Grabber_* (saga gizmos_grabber.cpp); file name
// unproven.

#include "../batman/leveldata_unk.h"
#include "../batman/nufpjmp_unk.h"
#include "../batman/worldinfo_unk.h"
#include "../nu2api/nu3d/nuhgobj_unk.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/sfx_id.h"
#include "addpart_unk.h"
#include "ai/aisys_unk.h"
#include "anim_unk.h"
#include "characterdata_unk.h"
#include "charactermodel_unk.h"
#include "climb_unk.h"
#include "explosion_unk.h"
#include "gameanim_unk.h"
#include "gameapi_types.h"
#include "gamecharacterdata_unk.h"
#include "gameobject_unk.h"
#include "gamepads_unk.h"
#include "gizmo_unk.h"
#include "gizmoblowup_unk.h"
#include "gizmoblowuptype_unk.h"
#include "gizmopickup_unk.h"
#include "gizobstacle_unk.h"
#include "grabbersys_unk.h"
#include "levelprogress_unk.h"
#include "plug_unk.h"
#include "rtl_unk.h"
#include "techno_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);

struct CHARACTERMODEL_s;
void Grab_radius(NUFPAR *parser);
void Grab_speed(NUFPAR *parser);
void Grab_rotate(NUFPAR *parser);
void Grab_scale(NUFPAR *parser);
void Grab_move_zy(NUFPAR *parser);
void Grab_move_x(NUFPAR *parser);
void Grab_character(NUFPAR *parser);
void Grab_invert_x(NUFPAR *parser);
void Grab_shadow(NUFPAR *parser);
void Grab_minrot(NUFPAR *parser);
void Grab_maxrot(NUFPAR *parser);
void Grab_start_ang(NUFPAR *parser);
void Grab_not_active(NUFPAR *parser);
void Grab_hide_grabber(NUFPAR *parser);
void Grab_can_bounce(NUFPAR *parser);
void Grab_can_bounce_heavy(NUFPAR *parser);
void Grab_seek_to_plug(NUFPAR *parser);
void Grab_magnet(NUFPAR *parser);
void Grab_crane(NUFPAR *parser);
void Grab_grabeffect(NUFPAR *parser);
void Grab_grabsoundeffect(NUFPAR *parser);
void Grab_swapblowup(NUFPAR *parser);
void Grab_sfx(NUFPAR *parser);
void Grab_drop_when_disabled(NUFPAR *parser);

f32 g_unk00962c44 = 1.0f;
nufpcomjmp_s g_unk00962c48[25] = {
    {"radius", (void (*)(NUFPAR *))Grab_radius},
    {"speed", (void (*)(NUFPAR *))Grab_speed},
    {"rotate", (void (*)(NUFPAR *))Grab_rotate},
    {"scale", (void (*)(NUFPAR *))Grab_scale},
    {"move_zy", (void (*)(NUFPAR *))Grab_move_zy},
    {"move_x", (void (*)(NUFPAR *))Grab_move_x},
    {"character", (void (*)(NUFPAR *))Grab_character},
    {"invert_x", (void (*)(NUFPAR *))Grab_invert_x},
    {"shadow", (void (*)(NUFPAR *))Grab_shadow},
    {"min_rot", (void (*)(NUFPAR *))Grab_minrot},
    {"max_rot", (void (*)(NUFPAR *))Grab_maxrot},
    {"start_ang", (void (*)(NUFPAR *))Grab_start_ang},
    {"not_active", (void (*)(NUFPAR *))Grab_not_active},
    {"hide_grabber", (void (*)(NUFPAR *))Grab_hide_grabber},
    {"can_drop", (void (*)(NUFPAR *))Grab_can_bounce},
    {"can_bounce_heavy", (void (*)(NUFPAR *))Grab_can_bounce_heavy},
    {"seek_to_plug", (void (*)(NUFPAR *))Grab_seek_to_plug},
    {"magnet", (void (*)(NUFPAR *))Grab_magnet},
    {"crane", (void (*)(NUFPAR *))Grab_crane},
    {"grab_effect", (void (*)(NUFPAR *))Grab_grabeffect},
    {"grab_sound_effect", (void (*)(NUFPAR *))Grab_grabsoundeffect},
    {"swap_blowup", (void (*)(NUFPAR *))Grab_swapblowup},
    {"sfx", (void (*)(NUFPAR *))Grab_sfx},
    {"drop_when_disabled", (void (*)(NUFPAR *))Grab_drop_when_disabled},
    {0, 0},
};
static f32 g_unk00962db0 = 0.5f;
i32 g_unk00962db4 = 200;
i32 g_unk00962db8 = 200;
GRABBERSYS_s *Grab_grabber = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuCosApprox(i32 angle);
static void NuVec4Copy(f32 *dst, f32 *src);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
extern "C" struct numtx_s vumtx_identity;

static void NuMtxSetRotationZInline(f32 *m, i32 a) {
  f32 cosz = NuCosApprox(a);
  f32 sinz = NuSinApprox(a);
  m[0] = cosz;
  m[1] = sinz;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = -sinz;
  m[5] = cosz;
  m[6] = 0.0f;
  m[7] = 0.0f;
  // the lower rows of the second identity
  extern struct numtx_s vumtx_identity;
  m[8] = vumtx_identity.m20;
  m[9] = vumtx_identity.m21;
  m[10] = vumtx_identity.m22;
  m[11] = vumtx_identity.m23;
  m[12] = vumtx_identity.m30;
  m[13] = vumtx_identity.m31;
  m[14] = vumtx_identity.m32;
  m[15] = vumtx_identity.m33;
}

static void NuMtxRotateXInline(f32 *m, i32 a);

i32 NuFParGetWord(NUFPAR *parser);
i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

void Grab_radius(NUFPAR *parser) {
  Grab_grabber->radius = NuFParGetFloat(parser);
}

void Grab_speed(NUFPAR *parser) {
  Grab_grabber->speed = NuFParGetFloat(parser);
}

void Grab_rotate(NUFPAR *parser) {
  Grab_grabber->bits.rotate = NuFParGetInt(parser);
}

void Grab_scale(NUFPAR *parser) {
  Grab_grabber->scale = NuFParGetFloat(parser);
}

void Grab_move_zy(NUFPAR *parser) { Grab_grabber->move = 1; }

void Grab_move_x(NUFPAR *parser) { Grab_grabber->move = 2; }

void Grab_invert_x(NUFPAR *parser) { Grab_grabber->invert_x = 1; }

extern i32 (*g_unk00ad6900)(char *name);

WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
struct APIDEBRISSYS_s;
i32 FindGameDebris(APIDEBRISSYS_s *debris_sys, char *name);
int NuAToI(const char *s);

void Grab_character(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->character = g_unk00ad6900(parser->word_buf);
}

void Grab_shadow(NUFPAR *parser) {
  Grab_grabber->flags |= 0x20;
  if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
    Grab_grabber->flags &= ~0x20;
}

void Grab_minrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->min_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_min_cur = Grab_grabber->min_rot;
  }
}

void Grab_maxrot(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    Grab_grabber->max_rot = (NuAToI(parser->word_buf) << 16) / 360;
    Grab_grabber->rot_max_cur = Grab_grabber->max_rot;
  }
}

void Grab_start_ang(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->start_ang = (NuAToI(parser->word_buf) << 16) / 360;
}

void Grab_hide_grabber(NUFPAR *parser) { Grab_grabber->show_grabber = 0; }

void Grab_can_bounce(NUFPAR *parser) { Grab_grabber->flags |= 0x40; }

void Grab_can_bounce_heavy(NUFPAR *parser) { Grab_grabber->flags |= 0x100; }

void Grab_seek_to_plug(NUFPAR *parser) { Grab_grabber->flags |= 0x80; }

void Grab_magnet(NUFPAR *parser) { Grab_grabber->flags |= 0x800; }

void Grab_crane(NUFPAR *parser) { Grab_grabber->flags |= 0x200; }

void Grab_not_active(NUFPAR *parser) { Grab_grabber->active = 0; }

void Grab_swapblowup(NUFPAR *parser) { Grab_grabber->flags |= 0x400; }

void Grab_grabeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    Grab_grabber->grab_effect = FindGameDebris(
        WorldInfo_CurrentlyLoading()->debris_sys, parser->word_buf);
}

void Grab_grabsoundeffect(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0)
    NuStrCpy(Grab_grabber->grab_sound_effect, parser->word_buf);
}

void Grab_sfx(NUFPAR *parser) {
  i16 *sfx = 0;
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "idle") == 0)
      sfx = &Grab_grabber->sfx[0];
    else if (NuStrICmp(parser->word_buf, "move") == 0)
      sfx = &Grab_grabber->sfx[1];
    else if (NuStrICmp(parser->word_buf, "down") == 0)
      sfx = &Grab_grabber->sfx[2];
    else if (NuStrICmp(parser->word_buf, "grab") == 0)
      sfx = &Grab_grabber->sfx[3];
    else if (NuStrICmp(parser->word_buf, "drop") == 0)
      sfx = &Grab_grabber->sfx[4];
    else if (NuStrICmp(parser->word_buf, "up") == 0)
      sfx = &Grab_grabber->sfx[5];
    else if (NuStrICmp(parser->word_buf, "magnetattach") == 0)
      sfx = &Grab_grabber->sfx[6];
    if (sfx != 0 && NuFParGetWord(parser) != 0)
      *sfx = GetSfxId(parser->word_buf);
  }
}

void Grab_drop_when_disabled(NUFPAR *parser) { Grab_grabber->flags |= 0x1000; }
extern i32 VehicleArea;

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
int NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
CHARACTERMODEL_s *APICharacterLoaded(i32 character_id);
extern "C" void NuSpecialSetVisibility(void *special_ptr, int visible);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
i32 GameAudio_GetSfxId(i32 sfx);

void Grabber_Configure(WORLDINFO_s *world, char *config) {
  nuhspecial_s special;
  NUFPAR *parser;
  u8 active;
  if (VehicleArea != 0 || (world->current_level->flags & 0xe0) != 0 ||
      world->grabber_sys != 0)
    return;
  if (NuSpecialFind(world->current_gscn, &special, "grabber", 1) == 0)
    return;
  world->grabber_sys = (GRABBERSYS_s *)((world->buffer_ptr.addr + 15) & ~15u);
  world->buffer_ptr.void_ptr = world->grabber_sys + 1;
  Grab_grabber = world->grabber_sys;
  Grab_grabber->special = special;
  parser = NuFParCreateMem("grabbers", config, 0xffff);
  if (parser == 0)
    return;
  NuFParPushCom(parser, g_unk00962c48);
  active = 0;
  while (NuFParGetLine(parser) != 0) {
    if (NuFParGetWord(parser) != 0) {
      if (NuStrICmp(parser->word_buf, "grabber_start") == 0) {
        Grab_grabber->move = 0;
        Grab_grabber->radius = 0.5f;
        Grab_grabber->speed = 1.0f;
        Grab_grabber->flags &= ~0x10;
        Grab_grabber->scale = 1.0f;
        Grab_grabber->invert_x = 0;
        Grab_grabber->flags |= 0x20;
        active = 1;
        Grab_grabber->character = g_unk00ad6900("grabbercontrol");
        Grab_grabber->min_rot = 0;
        Grab_grabber->max_rot = 0;
        Grab_grabber->rot_min_cur = 0;
        Grab_grabber->rot_max_cur = 0;
        Grab_grabber->start_ang = 0;
        Grab_grabber->show_grabber = 1;
        Grab_grabber->active = 1;
        Grab_grabber->grab_effect = -1;
        Grab_grabber->flags &= ~0x800;
        Grab_grabber->flags &= ~0x200;
        Grab_grabber->sfx[0] = GameAudio_GetSfxId(0x89);
        Grab_grabber->sfx[1] = GameAudio_GetSfxId(0x8a);
        Grab_grabber->sfx[2] = GameAudio_GetSfxId(0x8b);
        Grab_grabber->sfx[3] = GameAudio_GetSfxId(0x8c);
        Grab_grabber->sfx[4] = GameAudio_GetSfxId(0x8d);
        Grab_grabber->sfx[5] = GameAudio_GetSfxId(0x8e);
        Grab_grabber->sfx[6] = GameAudio_GetSfxId(0x8f);
      } else if (NuStrICmp(parser->word_buf, "grabber_end") == 0) {
        break;
      } else if (active != 0) {
        NuFParInterpretWord(parser);
      }
    }
  }
  NuFParDestroy(parser);
  if (Grab_grabber->character != -1)
    Grab_grabber->model = APICharacterLoaded(Grab_grabber->character);
  else
    Grab_grabber->model = 0;
  if (Grab_grabber->model != 0) {
    NuSpecialSetVisibility(&Grab_grabber->special, 0);
  } else {
    NuSpecialSetVisibility(&Grab_grabber->special, 1);
    Grab_grabber->character = -1;
  }
  Grab_grabber->matrix = *NuSpecialGetDrawMtx(&Grab_grabber->special);
  NuMemCpy(&Grab_grabber->initial_position, &Grab_grabber->matrix.m30,
           sizeof(NUVEC));
  NuSpecialFind(world->current_gscn, &Grab_grabber->shadow_special,
                "grabber_shadow", 1);
  (world->grabber_sys)->platform_id = -1;
}

i32 Grabber_IsActiveGrabber(GameObject_s *object) {
  GRABBERSYS_s *sys = WorldInfo_CurrentlyActive()->grabber_sys;
  if (sys == 0)
    return -1;
  if ((object->p54->game_character->flags148 & 0x8000000) == 0)
    return -1;
  return sys->active != 0;
}

struct GameObject_s;
void Player_ClearContext(GameObject_s *object, i32 mode);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
void Hint_SetComplete(i32 id);
extern i16 g_unk009618d0;
extern i32 g_unk0096054c;
extern i16 g_unk00961a4c;
extern i32 g_unk00960dd8;
struct ClimbType_s;
extern struct TERRSURFACE_s SurfaceTypes[32];
extern f32 g_unk009ca98c;
extern "C" nuvec_s ShadNorm;
f32 GameShadow(GameObject_s *object, nuvec_s *position, f32 probe_height,
               i32 terrain_mask);
extern "C" i32 ShadowInfo(void);
extern "C" void NewTerrPlatformsOff(void);
void FindAnglesZX(nuvec_s *normal, u16 *x_rotation, u16 *z_rotation);

static i32 Grabber_Terrain(GRABBERSYS_s *g, nuvec_s *pos, i32 off) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuVec4Copy(0, 0);
  }
  f32 p[3];
  p[0] = pos->x;
  p[1] = pos->y + 0.25;
  p[2] = pos->z;
  if (off != 0)
    NewTerrPlatformsOff();
  f32 h = GameShadow(0, (nuvec_s *)p, g_unk009ca98c, -1);
  if (h != 2000000.0) {
    u32 idx = ShadowInfo();
    if (idx <= 0x1f) {
      ClimbType_s *c = &ClimbTypes[idx];
      if ((c->flags & 0x200) || (g->flags & 0x200)) {
        g->floor_h = h;
        FindAnglesZX((nuvec_s *)((f32 *)&ShadNorm), &g->shadow_z_angle,
                     &g->shadow_x_angle);
        if (c->flags & 2) {
          g->shadow_h = h;
        } else {
          g->shadow_h = 2000000.0f;
        }
        return 1;
      }
    }
  }
  return 0;
}

static void Grabber_GrabVictim(GameObject_s *victim) {
  Player_ClearContext((GameObject_s *)victim, 0);
  victim->character_context = g_unk0096054c;
  victim->context_animation = g_unk00961a4c;
  if (victim->p50->animations[victim->context_animation] == 0)
    victim->context_animation = g_unk009618d0;
  NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
  victim->context_timer = 0.0f;
  victim->context_duration = 0.75f;
  victim->external_force = victim->start_position;
  victim->context_phase = 0;
  Hint_SetComplete(g_unk00960dd8);
}

nuvec_s *FUN_00601460(struct GRABBERSYS_s *p, struct numtx_s *out) {
  if (p->model != 0 && (p->flags & 1) && p->model->points_of_interest[0] != 0) {
    if (out != 0) {
      *out = p->grab_matrix;
    }
    return (nuvec_s *)&p->grab_matrix.m30;
  }
  if (out != 0) {
    *out = numtx_identity;
  }
  return &p->position;
}
extern struct GameObject_s *g_unk009ca220;
extern GameObject_s *Obj;
extern i32 HIGHGAMEOBJECT;

void GizmoActivate(GIZMOSYS_s *gizmo_sys, GIZMO_s *gizmo, i32 active, i32 b);
i32 GizmoBlowupBlowup(GIZMOBLOWUP_s *blowup, i32 effects, i32 hit_type, i32 a,
                      GameObject_s *b, i32 c);
void GizmoBlowup_SetVisibility(GIZMOBLOWUP_s *blowup, i32 visible);
extern i32 blowup_gizmotype_id;
extern const char g_unk0086b268[];

void PartStop_Grabber(PART_s *part) {
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  GIZMOBLOWUP_s *blowup = part->carried_blowup;
  if (blowup != 0) {
    u32 f = part->b21a & 1;
    numtx_s mtx = part->transform;
    if (f) {
      char name[32] = {0};
      NuStrCpy(name, blowup->type->name);
      NuStrCat(name, "_swap1");
      GIZMO_s *gizmo =
          GizmoFindByName(world->gizmo_sys, blowup_gizmotype_id, name);
      if (gizmo != 0) {
        GIZMOBLOWUP_s *nb = (GIZMOBLOWUP_s *)gizmo->object;
        GizmoActivate(world->gizmo_sys, gizmo, 1, 0);
        GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
        GizmoBlowup_SetVisibility(blowup, 0);
        mtx.m30 = part->impact_position.x;
        mtx.m31 = part->impact_position.y;
        mtx.m32 = part->impact_position.z;
        blowup = nb;
      }
    }
    blowup->matrix = mtx;
    blowup->flags |= 0x10000;
    u32 g = world->grabber_sys->flags;
    if (!(g & 0x40) && !(g & 0x100)) {
      blowup->flags |= 0x800000;
    }
    GizmoBlowup_SetVisibility(blowup, 1);
  }
}

struct APIDEBRISSYS_s;
struct GameObject_s;
void PlaySfx(char *name, nuvec_s *pos);
extern GAMECAMERA_s *GameCam;
void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
i32 AddGameDebris(APIDEBRISSYS_s *system, i32 type, nuvec_s *position);
i32 AddFiniteShotPART(i32 effect, nuvec_s *position, i32 count);
EXPLOSION *AddExplosion(nuvec_s *position, float radius, float strength,
                        GameObject_s *object, i32 effect, i32 flags, i32 b);
void GameCam_NewShake(GAMECAMERA_s *camera, float amount, float duration,
                      float speed);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32 a);
extern WORLDINFO_s *WORLD;

void PartKill_Grabber(PART_s *part, i32 unused) {
  GIZMOBLOWUP_s *blowup = part->carried_blowup;
  nuvec_s *position = &part->position;
  i32 i;
  PlaySfx("Explode2", position);
  GameCam_Judder(GameCam, 0.5f, 0, position);
  for (i = 4; i < 7; ++i) {
    if (blowup->type->particle_types[i] != -1) {
      AddGameDebris(WORLD->debris_sys, blowup->type->particle_types[i],
                    position);
    }
  }
  for (i = 0; i < 2; ++i) {
    if (blowup->type->particle_types[i] != -1) {
      AddFiniteShotPART(blowup->type->particle_types[i], position, 1);
    }
  }
  AddExplosion(position, 0.6f, 0.3f, 0, -1, 0x27, -1);
  GameCam_NewShake(GameCam, 0.5f, 0.5f, 1.0f);
  NewRumbleAllPlayers(0.7f, 0.0f, 0, 0);
}

void PushAway(nuvec_s *pos, f32 a, i32 b, i32 c, i32 d, i32 e, i32 f, f32 g,
              i32 h);
PLUG_s *Plug_FindNearest(PLUGSYS_s *list, nuvec_s *pos, f32 *out_dist,
                         i32 filter, u32 mask, PLUG_s *only);
extern "C++" void NuVecAdd(nuvec_s *out, nuvec_s *a, nuvec_s *b);

void PartMove_Grabber(PART_s *obj, f32 dt) {
  GIZMOBLOWUP_s *info = obj->carried_blowup;
  nuvec_s *pos = &obj->position;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuvec_s probe = *pos;
  f32 dist;
  nuvec_s tmp;
  double temp;
  f32 temp3;
  temp3 = probe.y;
  temp = temp3 - (f64)0.4f;
  probe.y = temp;
  PushAway(&probe, 0.4f, 0, 0, 0, 0, 0, 5.5f, 1);
  f32 ground = GameShadow(0, pos, 1.0f, 0);
  nuvec_s probe2 = *pos;
  probe2.y = ground;
  PLUG_s *hit =
      Plug_FindNearest(world->plug_sys, &probe2, &dist, 1, info->saa, 0);
  if (hit != 0) {
    if (dist < hit->radius * hit->radius * g_unk00962c44) {
      obj->velocity.x += (hit->position.x - pos->x) * g_unk00962db0 * dt;
      obj->velocity.z += dt * ((hit->position.z - pos->z) * g_unk00962db0);
      NuVecAdd(&tmp, &obj->velocity, pos);
    }
  }
  pos->x += obj->velocity.x * dt;
  obj->position.y += dt * obj->velocity.y;
  obj->velocity.y += obj->gravity * dt;
  obj->position.z += obj->velocity.z * dt;
}

struct PART_s;
struct GameObject_s;
struct GIZMOBLOWUP_s;
i32 Plug_Plug(PLUG_s *p, i32 a, i32 b);
void KillPart(PART_s *part, i32 reason);
void GizmoBlowupAddDefaultExplosionDebris(nuvec_s *position);
void GizmoBlowUp_AddEffects(nuvec_s *position, GIZMOBLOWUP_s *blowup, i32 count,
                            i32 flags, GameObject_s *object);

void PartImpact_Grabber(PART_s *part) {
  GIZMOBLOWUP_s *blowup = part->carried_blowup;
  WORLDINFO_s *world = WorldInfo_CurrentlyActive();
  nuvec_s *position = &part->position;
  f32 dist;
  PLUG_s *hit =
      Plug_FindNearest(world->plug_sys, position, &dist, 1, blowup->saa, 0);
  if (hit != 0 && dist < hit->radius * hit->radius * g_unk00962c44) {
    Plug_Plug(hit, 0, blowup->saa);
    hit->blowup_index = blowup - world->gizmo_blowups;
    blowup->flags |= 0x10000000;
    if (blowup->flags & 0x800000)
      GizmoBlowup_SetVisibility(blowup, 1);
    GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
    blowup->b122 &= ~0x20;
    KillPart(part, 0);
  }
  NewTerrPlatformsOff();
  if (GameShadow(0, &part->impact_position, g_unk009ca98c, -1) != 2000000.0) {
    i32 surface = ShadowInfo();
    if (surface == 0xe || surface == 1) {
      if (blowup->flags & 0x800000)
        GizmoBlowup_SetVisibility(blowup, 1);
      GizmoBlowupBlowup(blowup, 0, -1, -1, 0, 1);
      blowup->b122 |= 0x20;
      GizmoBlowupAddDefaultExplosionDebris(position);
      GizmoBlowUp_AddEffects(position, blowup, 1, 3, 0);
    }
  }
}

struct GameObject_s *Grabber_FindControllerObj(void) {
  GameObject_s *o;
  i32 i;
  if (g_unk009ca220 != 0) {
    if ((g_unk009ca220->flags1fc & 1) && (g_unk009ca220->flags1fc & 0x1000)) {
      return g_unk009ca220;
    }
    g_unk009ca220 = 0;
  }
  o = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; i++, o++) {
    if ((o->flags1fc & 1) && (o->flags1fc & 0x1000) &&
        (o->p54->game_character->flags148 & 0x8000000)) {
      g_unk009ca220 = o;
      return o;
    }
  }
  return 0;
}

i32 IsGrabbable(GameObject_s *object) {
  return (object->p54->game_character->flags13c & 0x8000) == 0;
}

#ifndef NULL
#define NULL 0
#endif
extern i32 obstacle_gizmotype_id;
struct WORLDINFO_s;
extern WORLDINFO_s *WORLD;
extern struct LEVELPROGRESS_s *LevelProgressData;
struct ANIMPACKET_s;
void ResetAnimPacket(ANIMPACKET_s *packet, i32 animation);
i32 NuSpecialGetInstanceix(nuhspecial_s *handle);
extern "C" i32 FindPlatInst(i32 instance);

void PlaySfxById(i32 sfx_id, nuvec_s *position);

#define GRABBERGRABPOS005FE000(g)                                              \
  ((g)->model != NULL && ((g)->flags & 1) != 0 &&                              \
           (g)->model->points_of_interest[0] != NULL                           \
       ? (nuvec_s *)&(g)->grab_matrix.m30                                      \
       : &(g)->position)

void rtlResetEx(RTL_DATA *o, i32 flag);
void FUN_0058c440(RTL_DATA *obj);
void rtlApplySetScale(void *a, struct RTL_DATA *p, void *c, i32 d, void *e,
                      f32 f, i32 g);
void EnableShadowMapRendering(i32 enable);
void ResetShadowMapRendering(void);
i32 FUN_0059b990(CHARACTERMODEL_s *model, void *character_data,
                 ANIMPACKET_s *animation, void *matrix, void *secondary,
                 void *reflection, void *unused, void *auxiliary,
                 GameObject_s *object, u32 flags,
                 NUHGOBJ_JOINT_OVERRIDE *joints, i32 joint_count, i32 paused,
                 f32 frametime, void *output, void *callback, void *debris);
i32 MatrixReflectionVU0_AXISY(numtx_s *matrix, f32 plane, f32 override_plane,
                              numtx_s *result);
i32 MatrixReflection(numtx_s *matrix, i32 axis, f32 plane, f32 override_plane,
                     numtx_s *result);
int NuSpecialGetVisibilityFn(nuhspecial_s *sp);
int NuSpecialExistsFn(nuhspecial_s *sp);
numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
void NuMtxTranslate(numtx_s *m, nuvec_s *v);
void FUN_007328a0(nuvec_s *p, f32 r, i32 a, u16 b, u16 c, u16 d);
extern WORLDINFO_s *WORLD;
extern i32 MakeLayerList;
struct CHARACTERDATA;
extern CHARACTERDATA *CDataList;
struct GAMECHARACTERDATA_s;
extern GAMECHARACTERDATA_s *GCDataList;
extern i32 Paused;
extern f32 FRAMETIME;

// from saga-pc legogame/grabber.cpp
void Grabber_Draw(WORLDINFO_s *world) {
  GRABBERSYS_s *g = world->grabber_sys;
  nuvec_s *grab_position = 0;
  numtx_s matrix;
  numtx_s reflection;
  nuvec_s position;
  RTL_DATA lights;
  numtx_s joints[64];

  if (g == 0 || g->show_grabber == 0) {
    return;
  }
  if (g->model != 0) {
    grab_position = GRABBERGRABPOS005FE000(g);
    rtlResetEx(&lights, 1);
    rtlApplySetScale(WORLD->rtl_set, &lights, grab_position, 0, (void *)-1,
                     1.0f, 0);
    FUN_0058c440(&lights);
  } else if (!NuSpecialGetVisibilityFn(&g->special)) {
    return;
  }
  matrix = *NuSpecialGetDrawMtx(&g->special);
  if (g->floor_h != 2000000.0f) {
    if ((g->flags & 0x20) &&
        (g->model == 0 ||
         ((NUHGOBJ_EVAL *)g->model->hierarchy)->shadow_groups == 0)) {
      GameObject_s *grabbed;
      if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
        position.x = grabbed->locator_matrices[1].m30;
        position.y = g->floor_h + 0.005f;
        position.z = grabbed->locator_matrices[1].m32;
      } else {
        position.x = g->position.x;
        position.y = g->floor_h + 0.005f;
        position.z = g->position.z;
      }
      if (NuSpecialExistsFn(&g->shadow_special)) {
        NuMtxSetRotationZInline(&reflection.m00, g->shadow_x_angle);
        NuMtxRotateXInline(&reflection.m00, g->shadow_z_angle);
        NuMtxTranslate(&reflection, &position);
        NuSpecialDrawAt(&g->shadow_special, &reflection);
      } else {
        FUN_007328a0((nuvec_s *)&position.x, g->radius, 0x80, g->shadow_z_angle,
                     0, g->shadow_x_angle);
      }
    }
    if (g->shadow_h != 2000000.0f) {
      MatrixReflectionVU0_AXISY(&matrix, g->shadow_h,
                                WORLD->current_level->reflect_y, &reflection);
    }
  }
  if (g->model != 0) {
    g->flags &= ~1;
    MakeLayerList = (i32)GCDataList[g->model->model_id].make_layer_list;
    if (g->flags & 0x20) {
      ((NUHGOBJ_EVAL *)g->model->hierarchy)->suppress_shadow_points = 0;
      EnableShadowMapRendering(0);
    } else {
      ((NUHGOBJ_EVAL *)g->model->hierarchy)->suppress_shadow_points = 1;
      ResetShadowMapRendering();
    }
    GameObject_s *grabbed;
    if ((g->flags & 0x200) && (grabbed = Grabber_FindControllerObj()) != 0) {
      matrix.m30 = grabbed->locator_matrices[1].m30;
      matrix.m31 = grabbed->locator_matrices[1].m31;
      matrix.m32 = grabbed->locator_matrices[1].m32;
    }
    if (FUN_0059b990((CHARACTERMODEL_s *)g->model,
                     &CDataList[g->model->model_id], &g->anim, &matrix, 0,
                     g->shadow_h != 2000000.0f ? &reflection : 0, 0,
                     &g->grab_matrix, 0, 0xffff, 0, 0, Paused, FRAMETIME,
                     joints, 0, WORLD->debris_sys)) {
      g->flags |= 1;
    }
    if (g->flags & 0x20) {
      ResetShadowMapRendering();
    }
    ((NUHGOBJ_EVAL *)g->model->hierarchy)->suppress_shadow_points = 0;
  } else if (g->shadow_h != 2000000.0f) {
    NuSpecialDrawAt(&g->special, &reflection);
  }
  if (g->blowup != 0 && grab_position != 0) {
    matrix = g->carried_matrix;
    *(nuvec_s *)&matrix.m30 = *grab_position;
    matrix.m31 += g->carried_height_offset;
    NuSpecialDrawAt(&g->blowup->type->animated_special, &matrix);
    if (g->shadow_h != 2000000.0f &&
        MatrixReflection(&matrix, 2, g->shadow_h,
                         WORLD->current_level->reflect_y, &reflection)) {
      NuSpecialDrawAt(&g->blowup->type->animated_special, &reflection);
    }
  }
}

void Unk00601f70(WORLDINFO_s *world, LEVELPROGRESS_s *progress) {
  if (world && progress) {
    GRABBERSYS_s *grabber = world->grabber_sys;
    if (grabber) {
      progress->grabber_position.x = grabber->position.x;
      progress->grabber_position.y = grabber->initial_position.y;
      progress->grabber_position.z = grabber->position.z;
      progress->grabber_active = grabber->active;
      progress->grabber_visible = grabber->show_grabber;
    } else {
      progress->grabber_position.y = 2000000.0f;
    }
  }
}

static void Grabber_SetVictimPos(GRABBERSYS_s *g) {
  GameObject_s *victim;
  nuvec_s position;
  nuvec_s start;
  f32 fraction;

  victim = g->victim;
  if (victim == NULL) {
    return;
  }
  position = *GRABBERGRABPOS005FE000(g);
  if ((g->flags & 0x800) != 0) {
    fraction = victim->context_timer / victim->context_duration;
    start = victim->external_force;
    if (fraction > 1.0f) {
      fraction = 1.0f;
    }
    g->victim->position.x = start.x + (position.x - start.x) * fraction;
    g->victim->position.y = start.y + (position.y - start.y) * fraction;
    g->victim->position.z = start.z + (position.z - start.z) * fraction;
    g->victim->position.x -=
        NuSinApprox(g->victim->movement_angle) * g->victim->height * fraction;
    g->victim->position.z -=
        NuCosApprox(g->victim->movement_angle) * g->victim->height * fraction;
    if (g->victim->context_phase == 0 && fraction == 1.0f) {
      PlaySfxById(g->sfx[6], (nuvec_s *)&position);
      g->victim->context_phase = 1;
    }
  } else if (victim->context_animation == g_unk009618d0) {
    g->victim->position.x =
        position.x - NuSinApprox(victim->movement_angle) * g->victim->height;
    g->victim->position.y = position.y;
    victim = g->victim;
    g->victim->position.z =
        position.z - NuCosApprox(victim->movement_angle) * g->victim->height;
  } else {
    *(nuvec_s *)&victim->position.x = position;
  }
  g->victim->flags1410 &= ~0x20000000;
  g->victim->saved_position = *(nuvec_s *)&g->victim->position.x;
}

#define GRV_PAD(slot, name)                                                    \
  gizmo = GizmoFindByName(world->gizmo_sys, obstacle_gizmotype_id, name);      \
  if (gizmo != NULL) {                                                         \
    grabber->slot = (GIZOBSTACLE_s *)gizmo->object;                            \
    if (grabber->slot != NULL && grabber->slot->parts == NULL) {               \
      grabber->slot = NULL;                                                    \
    }                                                                          \
  } else {                                                                     \
    grabber->slot = NULL;                                                      \
  }

void Grabber_Reset(struct WORLDINFO_s *world) {
  GRABBERSYS_s *grabber;
  GIZMO_s *gizmo;

  grabber = world->grabber_sys;
  if (grabber == NULL) {
    return;
  }
  GRV_PAD(act, "pad_drop")
  GRV_PAD(dir[0], "pad_n")
  GRV_PAD(dir[1], "pad_s")
  GRV_PAD(dir[2], "pad_e")
  GRV_PAD(dir[3], "pad_w")
  grabber->position.y = grabber->initial_position.y;
  if (world->level_progress != NULL &&
      world->level_progress->grabber_position.y != 2000000.0f) {
    grabber->position.x = world->level_progress->grabber_position.x;
    grabber->position.z = world->level_progress->grabber_position.z;
  } else {
    grabber->position.x = grabber->initial_position.x;
    grabber->position.z = grabber->initial_position.z;
  }
  grabber->shadow_h = grabber->floor_h = 2000000.0f;
  ResetAnimPacket(&grabber->anim, -1);
  grabber->state = 0;
  if (grabber->victim != NULL) {
    Grabber_SetVictimPos(grabber);
    grabber->victim->character_context = 0xff;
  }
  grabber->victim = NULL;
  grabber->blowup = NULL;
  Grabber_Terrain(grabber, &grabber->position, 1);
  grabber->flags &= 0xfffffffa;
  grabber->timer = grabber->target_velocity.x = grabber->target_velocity.y =
      grabber->target_velocity.z = 0.0f;
  grabber->target_yaw = 0;
  grabber->yaw = 0;

  grabber->velocity = grabber->target_velocity;
  if (LevelProgressData[WORLD->current_level->area_level_index].flags & 2) {
    grabber->active = LevelProgressData[WORLD->current_level->area_level_index]
                          .grabber_active;
    grabber->show_grabber =
        LevelProgressData[WORLD->current_level->area_level_index]
            .grabber_visible;
  }
  if (world->terrain != NULL) {
    grabber->platform_id =
        (i16)FindPlatInst(NuSpecialGetInstanceix(&grabber->special));
  }
}

void PlaySfx(char *name, nuvec_s *pos);
struct AddPartParams;
extern AddPartParams Default_ADDPART;
extern f32 FRAMETIME;
void PartStop_Grabber(PART_s *part);
void PartKill_Grabber(PART_s *part_in, i32 unused);
void PartImpact_Grabber(PART_s *part);
struct AddPartParams;
PART_s *AddPart(AddPartParams *params);
void NuSpecialGetRadius(nuhspecial_s *sp, nuvec_s *center, f32 *radius);

void Grabber_Drop(GRABBERSYS_s *grabber, nuvec_s *previous) {
  nuvec_s centre;
  AddPartParams params;
  numtx_s matrix;
  nuvec_s velocity;
  PART_s *part;
  nuvec_s *pos;

  grabber->flags |= 2;
  if (grabber->victim != NULL) {
    if ((grabber->flags & 0x800) && grabber->victim->context_phase != 0) {
      PlaySfx("imp_C3PO_magnet_drop",
              (grabber->model != NULL && (grabber->flags & 1) &&
               grabber->model->points_of_interest[0] != 0)
                  ? (nuvec_s *)&grabber->grab_matrix.m30
                  : &grabber->position);
    }
    Grabber_SetVictimPos(grabber);
    grabber->victim->velocity.x =
        (grabber->position.x - previous->x) / FRAMETIME * 0.5;
    if (grabber->flags & 0x800) {
      grabber->victim->velocity.y = -1.0f;
    }
    grabber->victim->velocity.z =
        (grabber->position.z - previous->z) / FRAMETIME * 0.5;
    grabber->victim->character_context = 0xff;
    grabber->victim = NULL;
  } else if (grabber->blowup != NULL) {
    params = Default_ADDPART;
    matrix = grabber->carried_matrix;
    pos = (grabber->model != NULL && (grabber->flags & 1) &&
           grabber->model->points_of_interest[0] != 0)
              ? (nuvec_s *)&grabber->grab_matrix.m30
              : &grabber->position;
    *(nuvec_s *)&matrix.m30 = *pos;
    matrix.m31 += grabber->carried_height_offset;
    params.matrix = &matrix;
    velocity.x = (grabber->position.x - previous->x) / FRAMETIME * 0.5;
    velocity.y = -0.1f;
    velocity.z = (grabber->position.z - previous->z) / FRAMETIME * 0.5;
    params.velocity = &velocity;
    NuSpecialGetRadius(&grabber->blowup->type->animated_special, &centre,
                       &params.start_radius);
    params.end_radius = params.start_radius;
    params.gravity = -6.0f;
    params.special = &grabber->blowup->type->animated_special;
    if (grabber->flags & 0x400) {
      params.flicker_flags |= 1;
    }
    if (grabber->flags & 0x40) {
      params.flags = 0x291;
      params.fade_time = 10.0f;
      params.stop_fn = (PART_ACTION)PartStop_Grabber;
    } else {
      params.flags = 0x311;
      if (grabber->flags & 0x100) {
        params.fade_time = 10.0f;
        params.stop_fn = (PART_ACTION)PartStop_Grabber;
      } else {
        params.fade_time = 3.0f;
        params.kill_fn = (PART_KILL)PartKill_Grabber;
      }
    }
    if ((grabber->flags & 0x80)) {
      params.move_fn = (PART_MOVE)PartMove_Grabber;
      params.impact_fn = (PART_ACTION)PartImpact_Grabber;
    }
    params.time_step = FRAMETIME;
    part = AddPart(&params);
    if (part != NULL) {
      part->carried_blowup = grabber->blowup;
      if (grabber->flags & 0x40) {
        part->bounce = 0.35f;
      }
    }
    grabber->blowup = NULL;
  }
}

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
u16 SeekRot(u16 current, u16 target, f32 rate);
f32 SeekValF(f32 current, f32 target, f32 rate);
u16 GamePad_InputAngle(GameObject_s *object, struct GAMEPAD_s *pad);
i32 Techno_FindOperator(void *target, struct GAMEPAD_s **pad_,
                        GameObject_s **operator_object);
i32 Cheat_PowerUpActive(i32 index);
int qrand(void);
void ConstantRumble(GameObject_s *object, float strength, float phase);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxPreRotateY(numtx_s *m, i32 a);
void NuSpecialSetDrawMtx(nuhspecial_s *special_, numtx_s *mtx);
void NuSpecialUpdate(nuhspecial_s *special);
f32 *AnimPlaying(ANIMPACKET_s *packet, i32 animation, i32 target, i32 source);
f32 AnimListFrame(CHARACTERMODEL_s *model, i32 animation, i32 frame);
f32 AnimDuration(i32 character_id, i32 animation, f32 start_frame,
                 f32 end_frame, i32 subtract_blend_out);
void UpdateAnimPacket(struct CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                      f32 frame_step, f32 movement_speed, f32 blend_step,
                      f32 backwards_multiplier);
struct GIZMOPICKUPSYS_s *GetGizmoPickupSys(void);
struct GIZMOPICKUP_s *GizmoPickup_InBox(WORLDINFO_s *area, i32 player,
                                        f32 *centre, f32 *half);
i32 IsGrabbable(GameObject_s *object);
GameObject_s *FindNearestGameObject(nuvec_s *position, GameObject_s *exclude,
                                    u32 required_flags, f32 radius,
                                    f32 extra_radius, i32 animation,
                                    i32 character_id, i32 player_index,
                                    f32 *distance_squared, i32 horizontal_only,
                                    i32 (*filter)(GameObject_s *));
char *FUN_005de890(WORLDINFO_s *world, nuvec_s *position, f32 range,
                   i32 require);
struct GAMEANIMSET_s;
i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);
void AddVariableShotDebrisEffectTimed1(i32 effect, nuvec_s *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       numtx_s *particle_orientation);
struct AIANTINODE;
struct nuvec_s;
AIANTINODE *AIAntinodeCreateSingleFrame(nuvec_s *position, f32 radius);
extern i32 LEGOCONTEXT_TECHNO;
extern i16 g_unk00961a50; // the drop animation
extern i16 g_unk00961a54; // the idle animation
extern i16 g_unk00961a58; // the carrying idle animation
extern i16 g_unk00961a5c; // the pickup animation
extern u32 g_unk0095f72c;
extern u32 g_unk0095f730;
extern nuvec_s v000;

#define GRABBERSWITCHON00602830(obstacle)                                      \
  ((obstacle) != NULL ? (obstacle)->visible && (obstacle)->parts->state == 2   \
                      : 0)

// from saga-pc legogame/grabber.cpp Grabber_Update
void Grabber_Update(struct WORLDINFO_s *world) {
  GRABBERSYS_s *grabber;
  GameObject_s *control;
  GameObject_s *object;
  GAMEPAD_s *pad;
  GIZMOPICKUP_s *pickup;
  AIANTINODE *node;
  nuvec_s *position;
  nuvec_s next;
  nuvec_s scale;
  nuvec_s previous;
  nuvec_s high;
  nuvec_s low;
  numtx_s matrix;
  f32 *frame;
  f32 value;
  i32 moved;
  i32 minus;
  i32 plus;
  i32 found;
  i32 release;
  i32 activate;
  i32 held;
  i32 mask;
  i32 type;
  i32 i;
  u16 angle;

  pad = NULL;
  control = NULL;
  grabber = world->grabber_sys;
  if (grabber == NULL) {
    return;
  }
  if (grabber->victim != NULL && ((grabber->victim->flags1fc & 1) == 0 ||
                                  (grabber->victim->flags1fc & 0x1000) == 0 ||
                                  grabber->victim->b257 != 0)) {
    grabber->victim = NULL;
  }
  if (grabber->timer > 0.0f) {
    grabber->timer -= FRAMETIME;
  }
  next = grabber->position;
  grabber->target_velocity.x = grabber->target_velocity.y =
      grabber->target_velocity.z = 0.0f;
  previous = grabber->position;
  moved = 0;
  control = Grabber_FindControllerObj();
  if (control != NULL) {
    pad = control->p112c;
    if (grabber->bits.crane && grabber->active == 0) {
      control->facing_angle =
          SeekRot(control->facing_angle, grabber->start_ang, 1.0f);
    }
  } else {
    Techno_FindOperator(&grabber->special, &pad, &control);
    if (pad == NULL) {
      grabber->bits.held = 0;
    }
  }
  if (control != NULL &&
      (control->p1158 != NULL ||
       (LEGOCONTEXT_TECHNO != -1 &&
        control->character_context == LEGOCONTEXT_TECHNO)) &&
      (control->flags1fc & 0x80) != 0) {
    if (pad->input_magnitude > 0.0f) {
      if (grabber->move == 1) {
        grabber->target_velocity.x = 0.0f;
        grabber->target_velocity.y = pad->input_direction_x * grabber->speed;
        if (grabber->invert_x != 0) {
          grabber->target_velocity.z =
              pad->input_direction_z * grabber->speed * -1.0f;
        } else {
          grabber->target_velocity.z = pad->input_direction_z * grabber->speed;
        }
      } else if (grabber->move == 2) {
        if (grabber->invert_x != 0) {
          grabber->target_velocity.x =
              -1.0f * (grabber->speed * pad->input_direction_z);
        } else {
          grabber->target_velocity.x = grabber->speed * pad->input_direction_z;
        }
        grabber->target_velocity.z = grabber->target_velocity.y = 0.0f;
      } else {
        angle = GamePad_InputAngle(control, pad);
        if (grabber->invert_x != 0) {
          grabber->target_velocity.x =
              NuSinApprox(angle) * grabber->speed * -1.0f;
        } else {
          grabber->target_velocity.x = NuSinApprox(angle) * grabber->speed;
        }
        grabber->target_velocity.z =
            NuSinApprox(angle + 0x4000) * grabber->speed;
      }
    }
  } else {
    minus = GRABBERSWITCHON00602830(grabber->dir[0]);
    plus = GRABBERSWITCHON00602830(grabber->dir[1]);
    if (minus != 0) {
      if (plus == 0) {
        grabber->target_velocity.x = -grabber->speed;
      }
    } else if (plus != 0) {
      grabber->target_velocity.x = grabber->speed;
    }
    plus = GRABBERSWITCHON00602830(grabber->dir[2]);
    minus = GRABBERSWITCHON00602830(grabber->dir[3]);
    if (plus != 0) {
      if (minus == 0) {
        grabber->target_velocity.z = grabber->speed;
      }
    } else if (minus != 0) {
      grabber->target_velocity.z = -grabber->speed;
    }
    if (NuSpecialGetVisibilityFn(&grabber->special) == 0) {
      grabber->target_velocity.x = grabber->target_velocity.z = 0.0f;
    }
  }
  grabber->velocity.x =
      SeekValF(grabber->velocity.x, grabber->target_velocity.x, 5.0f);
  grabber->velocity.y =
      SeekValF(grabber->velocity.y, grabber->target_velocity.y, 5.0f);
  grabber->velocity.z =
      SeekValF(grabber->velocity.z, grabber->target_velocity.z, 5.0f);
  if (grabber->bits.rotate && (grabber->target_velocity.x != 0.0f ||
                               grabber->target_velocity.z != 0.0f)) {
    grabber->target_yaw =
        NuAtan2D(grabber->target_velocity.x, grabber->target_velocity.z);
  }
  next.x += grabber->velocity.x * FRAMETIME;
  next.y += grabber->velocity.y * FRAMETIME;
  next.z += FRAMETIME * grabber->velocity.z;
  if (next.x != grabber->position.x || next.y != grabber->position.y ||
      next.z != grabber->position.z) {
    if (grabber->sfx[1] != -1 && (grabber->target_velocity.x != 0.0f ||
                                  grabber->target_velocity.y != 0.0f ||
                                  grabber->target_velocity.z != 0.0f)) {
      PlaySfxById(grabber->sfx[1], &grabber->position);
    } else if (grabber->sfx[0] != -1) {
      PlaySfxById(grabber->sfx[0], &grabber->position);
    }
    if (Grabber_Terrain(grabber, &next, 1) != 0) {
      moved = 1;
      grabber->position.x = next.x;
      grabber->position.y = next.y;
      grabber->position.z = next.z;
      if ((grabber->target_velocity.x != 0.0f ||
           grabber->target_velocity.y != 0.0f ||
           grabber->target_velocity.z != 0.0f) &&
          Cheat_PowerUpActive(-1) == 0) {
        value = (f32)qrand() * (1.0f / 65535.0f) * 0.3f *
                (NuVecMag(&grabber->velocity) / grabber->speed);
        if (value > 1.0f) {
          value = 1.0f;
        }
        ConstantRumble(NULL, value, 0.15f);
      }
    } else {
      grabber->target_velocity = v000;
      grabber->velocity = grabber->target_velocity;
    }
  }
  if (grabber->bits.crane) {
    GameObject_s *grabbed = Grabber_FindControllerObj();
    if (grabbed != NULL) {
      Grabber_Terrain(grabber, (nuvec_s *)&grabbed->locator_matrices[1].m30, 1);
    }
  }
  if (grabber->bits.rotate) {
    grabber->yaw = SeekRot(grabber->yaw, grabber->target_yaw, 3.0f);
  }
  matrix = grabber->matrix;
  if (grabber->bits.rotate) {
    NuMtxPreRotateY(&matrix, grabber->yaw);
  }
  if (grabber->bits.crane && control != NULL) {
    grabber->yaw = control->movement_angle;
    NuMtxPreRotateY(&matrix, grabber->yaw);
  }
  if (grabber->scale != 1.0f) {
    scale.x = scale.y = scale.z = grabber->scale;
    NuMtxPreScale(&matrix, &scale);
  }
  *(nuvec_s *)&matrix.m30 = grabber->position;
  NuSpecialSetDrawMtx(&grabber->special, &matrix);
  NuSpecialUpdate(&grabber->special);
  switch (grabber->state) {
  case 1:
    frame = AnimPlaying(&grabber->anim, g_unk00961a5c, 1, 0);
    if (frame == NULL) {
      break;
    }
    value = grabber->animation_timer - FRAMETIME;
    grabber->animation_timer = value;
    if (value <= 0.0f) {
      if (grabber->victim != NULL || grabber->blowup != NULL) {
        grabber->stuck_timer = 0.0f;
        grabber->state = 2;
      } else {
        grabber->state = 0;
      }
      break;
    }
    if (grabber->bits.lifted) {
      break;
    }
    value = AnimListFrame(grabber->model, g_unk00961a5c, 0);
    if (!(value > 0.0f) || !(*frame >= value)) {
      break;
    }
    grabber->bits.lifted = 1;
    position = GRABBERGRABPOS005FE000(grabber);
    low.x = position->x - 0.5f;
    high.x = position->x + 0.5f;
    low.y = position->y - 0.5f;
    high.y = position->y + 0.5f;
    low.z = position->z - 0.5f;
    high.z = position->z + 0.5f;
    pickup =
        GizmoPickup_InBox(world, GetGizmoPickupSys()->type_b, &low.x, &high.x);
    if (pickup != NULL) {
      pickup->state = (pickup->state & 0xfff9) | 8;
      if ((pickup->state & 0x40) != 0) {
        type = GetGizmoPickupSys()->type_c;
      } else {
        type = GetGizmoPickupSys()->type_b;
      }
      if (type != -1) {
        GetGizmoPickupSys()->types[type].collect(world, pickup, -1, control, 1);
      }
      NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
      Hint_SetComplete(g_unk00960dd8);
    } else {
      grabber->victim = FindNearestGameObject(position, NULL, 0, 0.5f, 0.0f, -1,
                                              -1, -1, NULL, 0, IsGrabbable);
      if (grabber->victim != NULL) {
        Grabber_GrabVictim(grabber->victim);
      } else {
        grabber->blowup =
            (GIZMOBLOWUP_s *)FUN_005de890(world, position, 0.25f, 0);
        if (grabber->blowup != NULL) {
          grabber->carried_matrix = grabber->blowup->matrix;
          if (!grabber->bits.can_bounce && !grabber->bits.can_bounce_heavy) {
            GizmoBlowupBlowup(grabber->blowup, 0, -1, -1, NULL, 1);
          } else {
            GizmoBlowup_SetVisibility(grabber->blowup, 0);
          }
          grabber->carried_height_offset =
              grabber->blowup->matrix.m31 - grabber->blowup->mid_position.y;
          NewRumbleAllPlayers(0.0f, 0.1f, 0, 0);
          Hint_SetComplete(g_unk00960dd8);
        } else if (moved == 0) {
          goto lifted;
        }
      }
    }
    PlaySfxById(grabber->sfx[3], position);
  lifted:
    PlaySfxById(grabber->sfx[5], position);
    break;
  case 3:
    frame = AnimPlaying(&grabber->anim, g_unk00961a50, 1, 0);
    if (frame == NULL) {
      break;
    }
    value = grabber->animation_timer - FRAMETIME;
    grabber->animation_timer = value;
    if (value <= 0.0f) {
      grabber->state = 0;
      if (grabber->bits.lifted) {
        break;
      }
    } else {
      if (grabber->bits.lifted) {
        break;
      }
      value = AnimListFrame(grabber->model, g_unk00961a50, 0);
      if (!(value > 0.0f) || !(*frame >= value)) {
        break;
      }
    }
    Grabber_Drop(grabber, &previous);
    break;
  case 2:
    release = 0;
    if (grabber->active == 0 && grabber->bits.drop_when_disabled) {
      release = 1;
    }
    if (moved == 0 && grabber->victim != NULL &&
        (grabber->victim->flags1fc & 0x80) != 0) {
      grabber->stuck_timer += FRAMETIME;
      if (grabber->stuck_timer >= 3.0f) {
        release = 1;
      }
    } else {
      grabber->stuck_timer = 0.0f;
    }
    if (release == 0) {
      if (control != NULL) {
        if (grabber->victim == NULL && grabber->blowup == NULL) {
          grabber->state = 0;
          break;
        }
        if ((pad->buttons_pressed & (g_unk0095f72c | g_unk0095f730)) == 0) {
          break;
        }
      } else {
        if (grabber->bits.latched && grabber->act != NULL &&
            grabber->act->visible &&
            GameAnimSet_IsAnimationReset(grabber->act->parts) != 0) {
          grabber->bits.latched = 0;
        }
        if (grabber->victim == NULL && grabber->blowup == NULL) {
          grabber->state = 0;
          break;
        }
        if (grabber->bits.latched || grabber->act == NULL ||
            !grabber->act->visible || grabber->act->parts->playing) {
          break;
        }
      }
    }
    if (grabber->model != NULL &&
        grabber->model->animations[g_unk00961a50] != NULL) {
      grabber->state = 3;
      grabber->animation_timer =
          AnimDuration(grabber->model->model_id, g_unk00961a50, 0.0f, 0.0f, 1);
      grabber->bits.lifted = 0;
      if (control == NULL) {
        grabber->bits.latched = 1;
      }
      NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
    } else {
      Grabber_Drop(grabber, &previous);
      if (control == NULL) {
        grabber->bits.latched = 1;
      }
    }
    PlaySfxById(grabber->sfx[4], GRABBERGRABPOS005FE000(grabber));
    break;
  case 0:
    activate = 0;
    held = 0;
    if (pad != NULL) {
      if ((pad->buttons_pressed & (g_unk0095f72c | g_unk0095f730)) != 0) {
        grabber->bits.held = 1;
        activate = 1;
      }
      if ((pad->buttons_held & (g_unk0095f72c | g_unk0095f730)) != 0) {
        held = 1;
      }
    } else {
      if (grabber->bits.latched && grabber->act != NULL &&
          grabber->act->visible &&
          GameAnimSet_IsAnimationReset(grabber->act->parts) != 0) {
        grabber->bits.latched = 0;
      }
      if (!grabber->bits.latched && grabber->act != NULL &&
          grabber->act->visible && !grabber->act->parts->playing) {
        activate = 1;
      }
    }
    if (activate != 0) {
      if (grabber->model != NULL &&
          grabber->model->animations[g_unk00961a5c] != NULL) {
        grabber->state = 1;
        grabber->animation_timer = AnimDuration(grabber->model->model_id,
                                                g_unk00961a5c, 0.0f, 0.0f, 1);
        grabber->bits.lifted = 0;
        if (control == NULL) {
          grabber->bits.latched = 1;
        }
        NewRumbleAllPlayers(0.0f, 0.0f, 2, 0);
      } else if (grabber->bits.magnet) {
        grabber->victim =
            FindNearestGameObject(GRABBERGRABPOS005FE000(grabber), NULL, 0x10,
                                  0.5f, 0.0f, -1, -1, -1, NULL, 1, IsGrabbable);
        if (grabber->victim != NULL) {
          Grabber_GrabVictim(grabber->victim);
          grabber->stuck_timer = 0.0f;
          grabber->state = 2;
          if (control == NULL) {
            grabber->bits.latched = 1;
          }
        }
      }
      PlaySfxById(grabber->sfx[2], GRABBERGRABPOS005FE000(grabber));
      if (grabber->grab_effect != -1) {
        AddVariableShotDebrisEffectTimed1(
            world->debris_sys->entries[grabber->grab_effect].effect,
            GRABBERGRABPOS005FE000(grabber), g_unk00962db4, FRAMETIME, 0, 0,
            NULL);
      }
    } else if (grabber->bits.held && held != 0 && grabber->grab_effect != -1 &&
               (grabber->model == NULL ||
                grabber->model->animations[g_unk00961a5c] == NULL)) {
      AddVariableShotDebrisEffectTimed1(
          world->debris_sys->entries[grabber->grab_effect].effect,
          GRABBERGRABPOS005FE000(grabber), g_unk00962db8, FRAMETIME, 0, 0,
          NULL);
      if (grabber->grab_sound_effect != NULL) {
        PlaySfx(grabber->grab_sound_effect, &grabber->position);
      }
    }
    break;
  }
  if (grabber->model != NULL) {
    grabber->anim.previous_animation = grabber->anim.animation_index;
    switch (grabber->state) {
    case 1:
      grabber->anim.requested_animation = g_unk00961a5c;
      break;
    case 2:
      grabber->anim.requested_animation = g_unk00961a58;
      break;
    case 3:
      grabber->anim.requested_animation = g_unk00961a50;
      break;
    default:
      grabber->anim.requested_animation = g_unk00961a54;
      break;
    }
    UpdateAnimPacket(grabber->model, &grabber->anim, FRAMETIME * 30.0f,
                     grabber->speed, FRAMETIME, 0.0f);
  }
  if (grabber->victim != NULL) {
    grabber->victim->context_timer += FRAMETIME;
    Grabber_SetVictimPos(grabber);
    grabber->victim->velocity.z = 0.0f;
    grabber->victim->velocity.x = 0.0f;
    grabber->victim->velocity.y = -0.1f;
    grabber->victim->ground_flags = 0;
  }
  mask = 0;
  found = 0;
  object = Obj;
  for (i = 0; i < HIGHGAMEOBJECT; ++i, ++object) {
    if ((object->flags1fc & 1) == 0 || (object->flags1fc & 0x1000) == 0) {
      continue;
    }
    if ((object->p54->game_character->flags13c & 0x8000) == 0) {
      mask |= (i32)((i64)1 << object->object_id);
    } else {
      found = 1;
    }
  }
  if (found != 0) {
    node = AIAntinodeCreateSingleFrame(&grabber->position, 0.25f);
    if (node != NULL) {
      node->min_y = node->position.y - 4.0f;
      node->object_mask = mask;
    }
  }
}

void Unk_00603a10(void) {}

void Unk_00603a20(char *unused) {}
