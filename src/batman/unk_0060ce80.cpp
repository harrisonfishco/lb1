// batman/unk_0060ce80.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../gameapi/gameobject_unk.h"
#include "../gameapi/menuinfo_unk.h"
#include "../gameapi/menuview_unk.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "worldinfo_unk.h"
#include <string.h>

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern GameObject_s *Player[8];
extern i32 PauseMenus_Align;
extern f32 PauseMenus_X;
extern i32 dme_align;
extern i32 MenuA;

void _DrawMenuEntryEx(struct menu_s *, char *, u8);

__declspec(noinline) void GameDrawMenuEntry(struct menu_s *menu_, char *text) {
  MENU_s *menu = (MENU_s *)menu_;
  if (Paused != 0) {
    dme_align = PauseMenus_Align;
    menu->draw_x = PauseMenus_X;
  }
  _DrawMenuEntryEx((menu_s *)menu, text, (u8)MenuA);
}

extern i32 g_unk0099e384;
extern GAMEMENU_s GameMenu[10];
struct MENUFNINFO;
extern MENUFNINFO MenuInfo[0x64];

i32 GetMenuID() {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    NuSinApprox(0);
  }
  i16 menu = GameMenu[g_unk0099e384].menu;
  if (menu == -1) {
    return -1;
  }
  return MenuInfo[menu].id;
}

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

extern i16 HubFreePlayModel[2];
extern u8 MissionPacket[];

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

void MakeMenuPacket() {
  i32 i = 0;
  do {
    GameObject_s *p = (GameObject_s *)Player[i];
    if (p != NULL) {
      HubFreePlayModel[i] = p->character_id;
      MissionPacket[i] = (p->flags1fc >> 7) & 1;
    } else {
      HubFreePlayModel[i] = 0xffff;
      MissionPacket[i] = 0;
    }
    MissionPacket[i + 2] = 0;
    i++;
  } while (i < 2);
}

void Unk_0060d010(...) {}

void Unk_0060d020(void) {}

static f32 NuSinApprox(i32 angle);
