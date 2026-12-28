// batman/unk_0060ce80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/menuinfo_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

// FUNCTION: LEGOBATMAN 0x0060ce80
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_0060ce80(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
  v[0] = NuSinApprox(i);
}

struct PlayerView_0060cfb0;
extern GameObject_s *Player[8];

typedef struct MENU_s {
  u32 pad0[0x94 / 4];
  f32 draw_x; // 0x94
} MENU;
// GLOBAL: LEGOBATMAN 0x00aca81c
extern i32 PauseMenus_Align;
// GLOBAL: LEGOBATMAN 0x00aca820
extern f32 PauseMenus_X;
// GLOBAL: LEGOBATMAN 0x00ad735c
extern i32 dme_align;
// GLOBAL: LEGOBATMAN 0x00ad7304
extern i32 MenuA;

void _DrawMenuEntryEx(struct menu_s *, char *, u8);

// FUNCTION: LEGOBATMAN 0x0060cea0
__declspec(noinline) void GameDrawMenuEntry(struct menu_s *menu_, char *text) {
  MENU_s *menu = (MENU_s *)menu_;
  if (Paused != 0) {
    dme_align = PauseMenus_Align;
    menu->draw_x = PauseMenus_X;
  }
  _DrawMenuEntryEx((menu_s *)menu, text, (u8)MenuA);
}

// GLOBAL: LEGOBATMAN 0x0099e384
extern i32 g_unk0099e384;
// GLOBAL: LEGOBATMAN 0x00ad69d0
extern GAMEMENU_s GameMenu[10];
struct MENUFNINFO;
// GLOBAL: LEGOBATMAN 0x0099e4e0
extern MENUFNINFO MenuInfo[0x64];

// FUNCTION: LEGOBATMAN 0x0060cee0
i32 GetMenuID() {
  i16 menu = GameMenu[g_unk0099e384].menu;
  if (menu == -1) {
    return -1;
  }
  return MenuInfo[menu].id;
}

// FUNCTION: LEGOBATMAN 0x0060cf10
i32 GetParentMenuID() {
  i32 i = g_unk0099e384;
  if (i <= 1) {
    return -1;
  }
  i--;
  i16 menu = GameMenu[i].menu;
  if (menu == -1) {
    return -1;
  }
  return MenuInfo[GameMenu[i].menu].id;
}

struct PlayerView_0060cfb0 {
  char pad0[0x1fc];
  u32 flags;
  char pad1[0x15b0 - 0x200];
  u16 w;
};
// GLOBAL: LEGOBATMAN 0x00aca814
extern i16 HubFreePlayModel[2];
// GLOBAL: LEGOBATMAN 0x00aca818
extern u8 MissionPacket[];

// FUNCTION: LEGOBATMAN 0x0060cf50
i32 MenuHasParentWithId(i32 id) {
  i32 i = g_unk0099e384 - 1;
  if (i > 0) {
    do {
      i16 menu = GameMenu[i].menu;
      if (menu >= 0 && MenuInfo[menu].id == id) {
        return 1;
      }
      i--;
    } while (i > 0);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0060cfb0
void MakeMenuPacket() {
  i32 i = 0;
  do {
    PlayerView_0060cfb0 *p = (PlayerView_0060cfb0 *)Player[i];
    if (p != NULL) {
      HubFreePlayModel[i] = p->w;
      MissionPacket[i] = (p->flags >> 7) & 1;
    } else {
      HubFreePlayModel[i] = 0xffff;
      MissionPacket[i] = 0;
    }
    MissionPacket[i + 2] = 0;
    i++;
  } while (i < 2);
}

// FUNCTION: LEGOBATMAN 0x0060d010
void Unk_0060d010(...) {}

// FUNCTION: LEGOBATMAN 0x0060d020
void Unk_0060d020(void) {}

// FUNCTION: LEGOBATMAN 0x0060d030
static f32 NuSinApprox(i32 angle);
