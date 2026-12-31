#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct AIAREA_s;
struct KNOWNJOYPADMAPPINGS;

struct AIAreaOwner_s {
  u8 pad0[0x244];
  AIAREA_s *areas; // 0x244
};

class InputRemapClass {
public:
  u8 pad_0x0[0x1];
  void FUN_00522cc0();
  i32 FUN_00523bf0(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2,
                   u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
  void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
};

struct MoveUnk4cc9f0Obj {
  void Update();
};

typedef struct STATUSCOLLECT_s {
  u16 completion_points; // 0x00
  u8 gold_bricks;        // 0x02
  u8 flags;              // 0x03, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

struct Unk00ac9d34 {
  u8 pad0[0x84];
  i16 id_weirdo1; // 0x84
  i16 id_weirdo2; // 0x86
};

typedef float f32;

extern CHEAT_s g_unk00935f10[71];
extern const char g_unk00851578[];
extern char g_unk009c9bdc[];
extern char g_unk009d0340[];
extern const f32 g_unk00851120;
extern f32 g_unk00a95078;
extern i32 Text_Language;
extern char *g_unk0094c3a4;
extern char *g_unk0094c3a8;
extern char *g_unk0094c3ac;
extern i32 g_unk0095f578;
extern i32 g_unk009c4a04;
extern i32 g_unk009c9868;
extern i32 saveload_autosave;
extern int g_unk009d4900;
extern void *g_unk009d48fc;
