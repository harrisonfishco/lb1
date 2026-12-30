// gameapi/menu_unk.cpp: menu system setup (saga legoapi/menus/screens/
// gamemenuall.cpp); after AIBugPit.cpp, before apisave.c. File name unproven.

// Empty and never called, like the debug reports of AIBugPit.cpp.
void Unk_006bec10(void) {}

void Unk_006bec20(void) {}

#include "../batman/pcsettings_unk.h"
#include "../nu2api/nu3d/pc/pc_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nuapi_unk.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static f32 NuSinApprox(i32 angle);
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
static void NuPrim2DAddCLR(u32 c);
static void NuPrimPushCoordSystemInline(i32 cs);
static void NuPrimPopCoordSystemInline(void);

extern const char *g_pcStringTable[40];
extern i32 g_pcStringsInit;
void PCInitStrings(void);

static const char *Unk_006bed90(i32 id) {
  if (g_pcStringsInit == 0)
    PCInitStrings();
  return g_pcStringTable[id];
}

#include "../nu2api/nu3d/numtl.h"
#include "menu_unk.h"

void MenuEnterSave(MENU *menu);
void MenuDrawSave(MENU *menu);
void Unk_006c0660(MENU *menu);
void Unk_006c05c0(void);
void Unk_006c0640(void);
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu);
void Unk_006c03f0(void);
void Unk_006c73c0(void);
void MenuUpdateNotEnoughSpace(MENU *menu);
void Unk_006c0400(void);
void MenuDrawNoMemoryCard(MENU *menu);
void MenuUpdateNoMemoryCard(MENU *menu);
void MenuDrawNotEnoughSpace(MENU *menu);
void Unk_006c07f0(void);
void MenuDrawWarningCancel(MENU *menu);
void Unk_006c0800(MENU *menu);
void Unk_006c0650(void);
void Unk_006c0830(MENU *menu);
extern "C" void MenuDrawFormatting(MENU *menu);
void MenuUpdateFormatting(MENU *menu);
void MenuEnterSaveConfirm(MENU *menu);
void MenuDrawSaveConfirm(MENU *menu);
void MenuUpdateSaveConfirm(MENU *menu);
void MenuDrawSaving(MENU *menu);
void MenuUpdateSaving(MENU *menu);
void Unk_006c0440(void);
void MenuDrawWarningOk(MENU *menu);
void FUN_006c0b70(MENU *menu);
void MenuEnterAutoSaveCancel(MENU *menu);
void MenuDrawAutoSaveCancel(MENU *menu);
void FUN_006c0bc0(MENU *menu);
void FUN_006c0480(MENU *menu);
void MenuDrawLoad(MENU *menu);
void FUN_006c0c20(MENU *menu);
void Unk_006c05d0(void);
void MenuDrawLoadConfirm(MENU *menu);
void MenuUpdateLoadConfirm(MENU *menu);
void MenuDrawLoading(MENU *menu);
void MenuUpdateLoading(MENU *menu);
void MenuDrawDeleting(MENU *menu);
void MenuUpdateDeleting(MENU *menu);
void Unk_006c0550(void);
void MenuDrawSaveCancel(MENU *menu);
void Unk_006c0df0(MENU *menu);
void MenuDrawLoadCancel(MENU *menu);
void Unk_006c0e40(MENU *menu);
void MenuDrawFormatCancel(MENU *menu);
void FUN_006c0e90(MENU *menu);
void Unk_006c0560(void);
void Unk_006c80b0(void);
void FUN_006c0f40(MENU *menu);
void Unk_006c05e0(void);
void MenuDrawFileCorrupt(MENU *menu);
void FUN_006c0850(MENU *menu);
void Unk_006c0570(void);
void Unk_006c05a0(void);
void MenuDrawDeleteConfirm(MENU *menu);
void MenuUpdateDeleteConfirm(MENU *menu);
void Unk_006bf140(void);
extern "C" void MenuPCVideoSettingsDraw(MENU *menu);
void Unk_006c42c0(MENU *menu);
void Unk_006bf150(void);
void Unk_006bf1c0(void);
extern "C" void MenuPCEffectsSettingsDraw(MENU *menu);
void Unk_006c44b0(MENU *menu);
void Unk_006bf1d0(void);
void MenuEnterVideoConfirm(MENU *menu);
extern "C" void MenuPCConfirmSettingsDraw(MENU *menu);
void Unk_006c4710(MENU *menu);
void Unk_006bf210(void);
void Unk_006bf220(i16 *menu);
void FUN_006c8c60(MENU *menu);
void MenuUpdateHiresNotice(MENU *menu);
void Unk_006bf230(void);
void Unk_006bf240(i16 *menu);
void MenuDrawQuit(MENU *menu);
extern "C" void MenuUpdateQuit(MENU *menu);
void Unk_006bf250(void);
void Unk_006bf260(void);
void Unk_006bf270(void);
void Unk_006bf280(void);
void Unk_006bf290(void);

extern MENUFNINFO MenuInfo[0x64];

extern i32 MenusUsed;
extern i32 MenuLanguages;
// MENUHEADERR/G/B and header_r/g/b are also static in saveload_unk.cpp,
// probably one file in the original: MenuEnterSave needs them static.
static u8 MENUHEADERR = 0;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;
static i32 header_r = 0;
extern char MenuHeader[];
struct menu_s;
void APIMenuDrawMemCardSlots(struct menu_s *menu, f32 y);
extern void (*drawslotsfn)(struct menu_s *, f32);
extern f32 MenuTextScale;
static u8 MENUHEADERG = 0x7f;
static u8 MENUHEADERB = 0xff;
extern unsigned short *g_txt_GEN_SAVEGAME;
extern unsigned short *g_txt_GEN_NEWSAVE;
static i32 header_g = 0;
static i32 header_b = 0;
extern void (*drawslotinfofn)(f32, f32, i32, i32);
extern i32 MenuFadeEnabled;
extern i32 MenuDrawDropShadows;
extern NUMTL *MenuFadeMtl;

NUMTL *NuMtlCreate(i32 count);
void NuMtlUpdate(NUMTL *mtl);
void Unk_0051fd10(i32 unk);

struct MenuFlagsView {
  char pad0[0x471];
  char a;
  char b;
  int Check();
};

int MenuFlagsView::Check() { return b && a; }

struct MenuFlagsView2 {
  char pad0[0x477];
  char a;
  char b;
  int Check();
};

int MenuFlagsView2::Check() { return b && a; }

struct Unk6befa0 {
  i32 f0, f4, f8, fc, f10, f14, f18, f1c, f20, f24;
  void Fill();
  void Apply();
  bool Differs();
};

struct Unk_005329c0 {
  i32 FUN_005329c0();
};

struct Unk_006bedf0_s {
  u8 unk_00[0x47d];
  u8 value; // 0x47d
  u8 Get();
};

u8 Unk_006bedf0_s::Get() { return value; }

struct Unk_006bee00_s {
  u8 unk_00[0x478];
  u8 value; // 0x478
  void Set(u8 v);
};

void Unk_006bee00_s::Set(u8 v) { value = v; }

struct Unk_006bee10_s {
  u8 unk_00[0x480];
  i32 value; // 0x480
  void Set(i32 v);
};

void Unk_006bee10_s::Set(i32 v) { value = v; }

struct PC_DISPLAY_MODE {
  u8 unk_00[0x10];
};

// TCS layout; only the fields the functions below read are kept.
struct PC_DEVICE_BACKEND {
  u8 unk_00[0x61c];
  PC_DISPLAY_MODE *display_modes; // 0x61c
  u8 unk_620[0x1c];
  u8 multisample_enabled;     // 0x63c
  u8 pad63d[3];               // 0x63d
  i32 multisample_quality[5]; // 0x640
  bool SupportsMultisample(i32 type) {
    return multisample_enabled && multisample_quality[type] != -1;
  }
  PC_DISPLAY_MODE *GetDisplayMode(i32 index);
  u8 SupportsAnyMultisample();
};

// name is a pairing hint (saga-pc-guess): verify
PC_DISPLAY_MODE *PC_DEVICE_BACKEND::GetDisplayMode(i32 index) {
  return &display_modes[index];
}

struct Unk_006bee30_s {
  u8 unk_00[0x638];
  i32 value; // 0x638
  i32 Get();
};

i32 Unk_006bee30_s::Get() { return value; }

// name is a pairing hint (saga-pc-guess): verify
u8 PC_DEVICE_BACKEND::SupportsAnyMultisample() {
  for (i32 index = 0; index != 5; index++) {
    if (index != 0 && SupportsMultisample(index)) {
      return 1;
    }
  }
  return 0;
}

struct Unk_006bee70_s {
  u8 unk_00[0x668];
  i32 value; // 0x668
  i32 Get();
};

i32 Unk_006bee70_s::Get() { return value; }

struct Unk_006bee80_s {
  u8 unk_00[0x66c];
  u8 value; // 0x66c
  u8 Get();
};

u8 Unk_006bee80_s::Get() { return value; }

struct Unk_006bee90_s {
  u8 unk_00[0x670];
  i32 value; // 0x670
  i32 Get();
};

i32 Unk_006bee90_s::Get() { return value; }

bool Unk6befa0::Differs() {
  i32 both97;
  i32 both9a;
  if (f0 != g_PCSettings.widescreen)
    return true;
  if ((f4 == 1) != g_PCSettings.shadows_enabled)
    return true;
  if (f8 != g_PCSettings.f468)
    return true;
  if ((fc == 1) !=
      (u8)(both97 = g_PCSettings.bloom_enabled && g_PCSettings.f456))
    return true;
  if ((f10 == 1) !=
      (u8)(both9a = g_PCSettings.dof_enabled && g_PCSettings.f459))
    return true;
  if ((f14 == 1) != (u8)((MenuFlagsView *)((char *)&g_PCSettings))->Check())
    return true;
  if ((f18 == 1) != g_PCSettings.use_hires_pending)
    return true;
  if (f1c != g_PCSettings.texture_quality)
    return true;
  if ((f20 == 1) !=
      (u8)((Unk_005329c0 *)((char *)&g_PCSettings))->FUN_005329c0())
    return true;
  if ((f24 == 1) != (u8)((MenuFlagsView2 *)((char *)&g_PCSettings))->Check())
    return true;
  return false;
}

void Unk6befa0::Fill() {
  f0 = g_PCSettings.widescreen;
  f4 = g_PCSettings.shadows_enabled != 0;
  f8 = g_PCSettings.f468;
  i32 v = g_PCSettings.bloom_enabled && g_PCSettings.f456;
  fc = (u8)v != 0;
  v = g_PCSettings.dof_enabled && g_PCSettings.f459;
  f10 = (u8)v != 0;
  v = g_PCSettings.speed_blur_enabled && g_PCSettings.f471;
  f14 = (u8)v != 0;
  f18 = g_PCSettings.use_hires_pending != 0;
  f1c = g_PCSettings.texture_quality;
  v = g_PCSettings.edge_aaenabled && g_PCSettings.f475;
  f20 = (u8)v;
  v = g_PCSettings.ssaoenabled && g_PCSettings.f477;
  f24 = (u8)v;
}

void Unk6befa0::Apply() {
  Unk6befa0 *s = this;
  g_PCSettings.SetV(s->f0);
  g_PCSettings.FUN_00524330();
  i32 t = g_PCSettings.widescreen;
  if (t == 3)
    t = g_d3dCoreGrab.aspect_mode2;
  nuapi.video_aspect = t;
  g_PCSettings.shadows_enabled = s->f4 == 1;
  g_PCSettings.f468 = s->f8;
  g_PCSettings.bloom_enabled = s->fc == 1;
  g_PCSettings.dof_enabled = s->f10 == 1;
  g_PCSettings.speed_blur_enabled = s->f14 == 1;
  g_PCSettings.use_hires_pending = s->f18 == 1;
  g_PCSettings.texture_quality = s->f1c;
  g_PCSettings.edge_aaenabled = s->f20 == 1;
  g_PCSettings.ssaoenabled = s->f24 == 1;
  g_PCSettings.FUN_00524330();
}

extern Unk6befa0 g_unk00ad7294;

void Unk_006bf140(void) { g_unk00ad7294.Fill(); }

void Unk_006bf150(void) {}

i32 MenuCanChangeMultisample(void) {
  i32 i;
  for (i = 0; i != 5; i++) {
    if (i != 0 && g_d3dCoreGrab.multisample_tested != 0 &&
        g_d3dCoreGrab.quality[i] != -1) {
      if (g_d3dCoreGrab.multisample_index == 6) {
        break;
      }
      return 1;
    }
  }
  return 0;
}

i32 MenuCanChangeShadows(void) {
  return g_d3dCoreGrab.next_multisample == 0 || g_PCSettings.f45c == 1;
}

void Unk_006bf1c0(void) { g_unk00ad7294.Fill(); }

void Unk_006bf1d0(void) {}

extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;

// name is a pairing hint (saga-pc-guess): verify
void MenuEnterVideoConfirm(MENU *menu) {
  MenuVideoConfirmDuration = 15.0f;
  MenuVideoConfirmWait = 3;
  menu->selected_row = 1;
}

void Unk_006bf210(void) {}

void Unk_006bf220(i16 *menu) { menu[5] = 0; }

void Unk_006bf230(void) {}

void Unk_006bf240(i16 *menu) { menu[5] = 0; }

void Unk_006bf250(void) {}

void Unk_006bf260(void) {}

void Unk_006bf270(void) {}

void Unk_006bf280(void) {}

void Unk_006bf290(void) {}

void MenuInitialiseEx(MENUFNINFO *menu_info, i32 menu_id_count,
                      i32 language_count,
                      void (*draw_save_slots_info_fn)(f32, f32, i32, i32),
                      i32 is_fade_enabled, i32 is_shadow_enabled) {
  char menus_used_str[64];

  if (menu_id_count + 0x1f > 0x64)
    menu_id_count = 0x45;
  for (i32 i = 0; i < menu_id_count; i++)
    MenuInfo[0x1f + i] = menu_info[i];

  MenusUsed = menu_id_count + 0x1f;
  sprintf(menus_used_str, "Menus used: %d", MenusUsed);

  MenuLanguages = language_count;
  header_r = MENUHEADERR;
  MenuHeader[0] = '\0';
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;

  if (draw_save_slots_info_fn != 0)
    drawslotinfofn = draw_save_slots_info_fn;

  MenuFadeEnabled = is_fade_enabled;
  MenuDrawDropShadows = is_shadow_enabled;

  MenuFadeMtl = NuMtlCreate(1);
  MenuFadeMtl->attribs.z_mode = 3;
  MenuFadeMtl->attribs.filter_mode = 1;
  MenuFadeMtl->attribs.lighting = 2;
  MenuFadeMtl->attribs.u_address = 1;
  MenuFadeMtl->attribs.v_address = 1;
  MenuFadeMtl->attribs.vertex_colour = 1;
  MenuFadeMtl->attribs.alpha_mode = 1;
  NuMtlUpdate(MenuFadeMtl);
  Unk_0051fd10(-1);
}

extern GAMEMENU_s GameMenu[10];
extern i32 MenuSFX;
extern i32 g_unk0099e384;

// from saga-pc gameapi/gamemenuall.cpp
struct menu_s;

void MenuInitialise(MENUFNINFO *menu_info, i32 menu_id_count,
                    i32 language_count,
                    void (*draw_save_slots_fn)(struct menu_s *, f32),
                    i32 is_fade_enabled, i32 is_shadow_enabled) {
  MenuInitialiseEx(menu_info, menu_id_count, language_count, NULL,
                   is_fade_enabled, is_shadow_enabled);
  if (draw_save_slots_fn != NULL) {
    drawslotsfn = draw_save_slots_fn;
  }
}

extern u8 MENUNORMALR;

extern u8 MENUNORMALG;

extern u8 MENUNORMALB;

extern u8 MENUENTRYR;

extern u8 MENUENTRYG;

extern u8 MENUENTRYB;

extern u8 MENUWARNR;

extern u8 MENUWARNG;

extern u8 MENUWARNB;

extern u8 MENUFLASH0R;

extern u8 MENUFLASH0G;

extern u8 MENUFLASH0B;

extern u8 MENUFLASH1R;

extern u8 MENUFLASH1G;

extern u8 MENUFLASH1B;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuSetColours(u8 normal_r, u8 normal_g, u8 normal_b, u8 entry_r,
                    u8 entry_g, u8 entry_b, u8 header_r, u8 header_g,
                    u8 header_b, u8 warn_r, u8 warn_g, u8 warn_b, u8 flash0_r,
                    u8 flash0_g, u8 flash0_b, u8 flash1_r, u8 flash1_g,
                    u8 flash1_b) {
  MENUNORMALR = normal_r;
  MENUNORMALG = normal_g;
  MENUNORMALB = normal_b;
  MENUENTRYR = entry_r;
  MENUENTRYG = entry_g;
  MENUENTRYB = entry_b;
  MENUHEADERR = header_r;
  MENUHEADERG = header_g;
  MENUHEADERB = header_b;
  MENUWARNR = warn_r;
  MENUWARNG = warn_g;
  MENUWARNB = warn_b;
  MENUFLASH0R = flash0_r;
  MENUFLASH0G = flash0_g;
  MENUFLASH0B = flash0_b;
  MENUFLASH1R = flash1_r;
  MENUFLASH1G = flash1_g;
  MENUFLASH1B = flash1_b;
}

extern f32 menu_pulsate_speed;

void MenuSetPulsateSpeed(f32 speed) { menu_pulsate_speed = speed; }

extern f32 MenuTopY;
extern f32 MENUBOTY;

void _MenuSetTopBottom(f32 top, f32 bottom) {
  MenuTopY = top;
  MENUBOTY = bottom;
}

struct menu_s;

extern void (*predrawfn)(menu_s *menu);
extern void (*headerdrawfn)(void);

void MenuSetPreDrawFn(void (*fn)(menu_s *menu)) { predrawfn = fn; }

void MenuSetHeaderDrawFn(void (*fn)(void)) { headerdrawfn = fn; }

// from saga legoapi/menus/screens/gamemenuall.cpp
void MenuReset(void) {
  memset(GameMenu, 0, sizeof(GameMenu));
  GameMenu[0].menu = -1;
  MenuSFX = -1;
  g_unk0099e384 = 0;
  Unk_0051fd10(-1);
}

extern i32 saveload_slotused[6];

extern i32 memcard_slot;

extern i32 MENUSFX_MENUNOENTRY;

extern i32 SAVESLOTS;

extern i32 Menu_InHeaderSave;

extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk0099e394;
extern i32 MENUSFX_MENUBACK;

void MenuRegisterSoundFX(int a, int b, int c, int d) {
  if (0) {
    // Something in this object calls these and the call is optimised out: the
    // original has a copy of each. Which function it is isn't known.
    Unk_006bed90(0);
  }
  MENUSFX_MENUMOVE = a;
  g_unk0099e394 = b;
  MENUSFX_MENUBACK = c;
  MENUSFX_MENUNOENTRY = d;
}

// does not compile yet: C2039: 'memory_x' : is not a member of 'MENUFNINFO'

// from saga-pc gameapi/gamemenuall.cpp
void MenuRememberCursor(MENU *menu) {
  if (menu->menu == -1) {
    return;
  }
  if (MenuInfo[menu->menu].memory_x != -1) {
    MenuInfo[menu->menu].memory_x = menu->selected_column;
  }
  if (MenuInfo[menu->menu].memory_y != -1) {
    MenuInfo[menu->menu].memory_y = menu->selected_row;
  }
}

extern i32 MenuA;
extern i32 MenuValidated;
extern i32 MenuStopDraw;
extern f32 MenuAlpha;
extern i32 CurrentMenuId;

MENU *NewMenuBatte(i32 menu_id, i32 menu_y, i32 unused) {
  MENU *menu = 0;
  i32 index;
  i32 selected = -1;
  i32 previous_index;
  Unk_0051fd10(1);
  CurrentMenuId = menu_id;
  for (index = 0; index < MenusUsed; index++) {
    if (MenuInfo[index].id == menu_id) {
      selected = index;
      break;
    }
  }
  ((MENU *)&GameMenu[g_unk0099e384])->state_bc = 0;
  previous_index = ((MENU *)&GameMenu[g_unk0099e384])->menu;
  MenuRememberCursor((MENU *)&GameMenu[g_unk0099e384]);
  if (selected != -1) {
    g_unk0099e384++;
    if (g_unk0099e384 >= 10) {
      g_unk0099e384--;
    }
    menu = (MENU *)&GameMenu[g_unk0099e384];
    menu->menu_time = 0.0f;
    menu->time_04 = 0.0f;
    menu->first_column = 0;
    menu->first_row = 0;
    menu->last_column = 0;
    menu->last_row = 0;
    menu->state = 0;
    menu->draw_item = 0;
    menu->state_b8 = 1;
    menu->state_b4 = 1;
    menu->state_b0 = 0;
    menu->state_c0 = 0;
    menu->enter_state = 0;
    menu->previous_menu = (i8)previous_index;
    menu->menu = (i16)selected;
    MenuStopDraw = 1;
    if (MenuInfo[menu->menu].id != -1 && MenuInfo[menu->menu].draw_fn != 0) {
      MenuInfo[menu->menu].draw_fn(menu);
    }
    menu->last_row = (i16)((i16)menu->draw_item - 1);
    MenuStopDraw = 0;
    if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
      menu->selected_row = (i16)menu_y;
    } else {
      menu->selected_row = 0;
    }
    menu->selected_column = 0;
    if (MenuInfo[menu->menu].enter_fn != 0) {
      MenuInfo[menu->menu].enter_fn(menu);
    }
    if (MenuInfo[menu->menu].memory_x != -1) {
      menu->selected_column = MenuInfo[menu->menu].memory_x;
    }
    if (menu->selected_column < menu->first_column) {
      menu->selected_column = menu->first_column;
    } else if (menu->selected_column > menu->last_column) {
      menu->selected_column = menu->last_column;
    }
    if (menu_y >= menu->first_row && menu_y <= menu->last_row) {
      menu->selected_row = (i16)menu_y;
    } else {
      if (MenuInfo[menu->menu].memory_y != -1) {
        menu->selected_row = MenuInfo[menu->menu].memory_y;
      }
      if (menu->selected_row < menu->first_row) {
        menu->selected_row = menu->first_row;
      } else if (menu->selected_row > menu->last_row) {
        menu->selected_row = menu->last_row;
      }
    }
    menu->menu_time = 0.0f;
    menu->time_04 = 0.0f;
    menu->flags_17 = -1;
    menu->transition_duration = 0.0f;
    menu->transition_time = 0.0f;
  } else {
    ((MENU *)&GameMenu[g_unk0099e384])->menu = -1;
  }
  MenuAlpha = 0.0f;
  MenuA = 0;
  MenuValidated = 0;
  return menu;
}
void BackupMenu(void) {
  i32 level = g_unk0099e384;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (MenuInfo[menu->menu].exit_fn != NULL) {
      MenuInfo[menu->menu].exit_fn(menu);
      level = g_unk0099e384;
    }
    MenuRememberCursor(menu);
    view->menu = -1;
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    parent->state_b8 = 1;
    parent->menu_time = 0.0f;
    parent->state_b4 = 1;
    g_unk0099e384 = level;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (parent->menu != -1 && MenuInfo[parent->menu].enter_fn != NULL) {
      MenuInfo[parent->menu].enter_fn(parent);
      level = g_unk0099e384;
    }
    if (MenuSFX == -1) {
      MenuSFX = MENUSFX_MENUBACK;
    }
    MenuAlpha = 0.0f;
    MenuA = 0;
    MenuValidated = 0;
    if (level == 0) {
      Unk_0051fd10(-1);
    }
  }
}

void BackupMenuNoFn(void) {
  i32 level = g_unk0099e384;
  if (level != 0) {
    MENU *menu = (MENU *)&GameMenu[level];
    MENU *view = menu;
    MENU *parent;
    if (MenuInfo[menu->menu].exit_fn != NULL) {
      MenuInfo[menu->menu].exit_fn(menu);
      level = g_unk0099e384;
    }
    MenuRememberCursor(menu);
    view->state_b4 = 0;
    view->state_b8 = 1;
    view->state_bc = 0;
    --level;
    parent = (MENU *)&GameMenu[level];
    view->menu = -1;
    parent->menu_time = 0.0f;
    g_unk0099e384 = level;
    parent->state_b8 = 1;
    parent->state_b4 = 1;
    parent->state_b0 = 0;
    parent->state_c0 = 0;
    if (MenuSFX == -1) {
      MenuSFX = MENUSFX_MENUBACK;
    }
    if (level == 0) {
      Unk_0051fd10(-1);
    }
    MenuA = 0;
    MenuAlpha = 0.0f;
    MenuValidated = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
void MenuRepeat(i32 *held, i32 *repeat, f32 *repeat_time, u8 *repeat_count,
                f32 interval, f32 elapsed) {
  if (*held != 0) {
    if (*repeat_time > 0.0f) {
      *repeat_time -= elapsed;
      if (*repeat_time <= 0.0f) {
        *repeat = 1;
        *repeat_time = interval;
        ++*repeat_count;
      }
    }
  } else {
    *repeat_time = 0.5f;
    *repeat_count = 0;
  }
}

extern i32 MenuResult;
extern i32 menu_pulsate_angle;
extern f32 menu_pulsate;
extern f32 sfx_wait;
extern f32 g_menuPromptAlphaMin;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;

struct nuvec_s;
void PlaySfxById(i32 sfx_id, nuvec_s *position);

i32 FUN_006bfaf0(u32 primary_held, u32 primary_pressed, u32 alternate_held,
                 u32 alternate_pressed, f32 elapsed, u32 confirm_mask,
                 u32 cancel_mask, u32 start_mask, u32 select_mask) {
  i32 previous_item = 0;
  MENU *menu;
  u32 held;
  u32 pressed;
  i32 up_pressed;
  i32 down_pressed;
  i32 left_pressed;
  i32 right_pressed;
  i32 up_held;
  i32 down_held;
  i32 left_held;
  i32 right_held;
  i32 confirm_pressed;
  i32 cancel_pressed;
  u32 start_pressed;
  u32 select_pressed;
  u32 action_04_pressed;
  u32 action_08_pressed;
  i32 output_up_pressed;
  i32 output_down_pressed;
  i32 column_count;
  i32 row_count;
  i32 row_clamped;
  i16 first_column;
  i16 last_column;
  i16 first_row;
  i16 last_row;

  MenuResult = 0;
  if (MenuValidated == 0) {
    return 0;
  }

  menu = (MENU *)&GameMenu[g_unk0099e384];
  if (MenuFadeEnabled != 0) {
    if (MenuAlpha < 1.0f) {
      MenuAlpha += elapsed + elapsed;
      if (MenuAlpha > 1.0f) {
        MenuAlpha = 1.0f;
      }
    }
  } else {
    MenuAlpha = 1.0f;
  }

  MenuA = (i32)(NuSinApprox((i32)(MenuAlpha * 16384.0)) * 128.0);

  if (menu_pulsate_speed > 0.0f) {
    menu_pulsate_angle += (i32)(elapsed * 65536.0 * menu_pulsate_speed);
    menu_pulsate = (NuSinApprox(menu_pulsate_angle) + 1.0) * 0.5;
  } else {
    menu_pulsate = 0.0f;
  }
  MenuSFX = -1;
  if (sfx_wait > 0.0f) {
    sfx_wait -= elapsed;
  }
  if (menu->menu == -1) {
    return 0;
  }

  held = primary_held;
  pressed = primary_pressed;
  if ((held & 0xf000) == 0) {
    held |= alternate_held;
  }
  if ((pressed & 0xf000) == 0) {
    pressed |= alternate_pressed;
  }

  if (MenuAlpha < g_menuPromptAlphaMin) {
    held = 0;
    pressed = 0;
  }

  up_pressed = pressed & 0x1000;
  down_pressed = pressed & 0x4000;
  left_pressed = pressed & 0x8000;
  right_pressed = pressed & 0x2000;
  up_held = held & 0x1000;
  if (MenuSuppressUpHeld != 0) {
    if (up_held != 0) {
      up_held = 0;
    } else {
      MenuSuppressUpHeld = 0;
    }
  }
  down_held = held & 0x4000;
  if (MenuSuppressDownHeld != 0) {
    if (down_held != 0) {
      down_held = 0;
    } else {
      MenuSuppressDownHeld = 0;
    }
  }
  left_held = held & 0x8000;
  if (MenuSuppressLeftHeld != 0) {
    if (left_held != 0) {
      left_held = 0;
    } else {
      MenuSuppressLeftHeld = 0;
    }
  }
  right_held = held & 0x2000;
  if (MenuSuppressRightHeld != 0) {
    if (right_held != 0) {
      right_held = 0;
    } else {
      MenuSuppressRightHeld = 0;
    }
  }

  action_04_pressed = pressed & 4;
  action_08_pressed = pressed & 8;
  confirm_pressed = pressed & confirm_mask;
  cancel_pressed = pressed & cancel_mask;
  start_pressed = pressed & start_mask;
  select_pressed = pressed & select_mask;
  if (menu->time_04 == 0.0f) {
    confirm_pressed = cancel_pressed = 0;
  }

  if (up_pressed != 0 && down_pressed != 0) {
    up_pressed = down_pressed = 0;
  }
  if (left_pressed != 0 && right_pressed != 0) {
    left_pressed = right_pressed = 0;
  }
  if (up_held != 0 && down_held != 0) {
    up_held = down_held = 0;
  }
  if (left_held != 0 && right_held != 0) {
    left_held = right_held = 0;
  }
  if (action_04_pressed != 0 && action_08_pressed != 0) {
    action_04_pressed = action_08_pressed = 0;
  }

  output_up_pressed = up_pressed;
  output_down_pressed = down_pressed;
  if (menu->input_disabled != 0) {
    up_pressed = 0;
    down_pressed = 0;
    start_pressed = 0;
    confirm_pressed = 0;
    cancel_pressed = 0;
  }

  MenuRepeat(&up_held, &up_pressed, &menu->repeat_up_time,
             &menu->repeat_up_count, 0.1f, elapsed);
  MenuRepeat(&down_held, &down_pressed, &menu->repeat_down_time,
             &menu->repeat_down_count, 0.1f, elapsed);
  MenuRepeat(&left_held, &left_pressed, &menu->repeat_left_time,
             &menu->repeat_left_count, 0.1f, elapsed);
  MenuRepeat(&right_held, &right_pressed, &menu->repeat_right_time,
             &menu->repeat_right_count, 0.1f, elapsed);

  first_column = menu->first_column;
  last_column = menu->last_column;
  column_count = last_column - first_column + 1;
  first_row = menu->first_row;
  last_row = menu->last_row;
  row_count = last_row - first_row + 1;
  if (menu->transition_time < menu->transition_duration) {
    confirm_pressed = cancel_pressed = 0;
    menu->transition_time += elapsed;
    if (menu->transition_time >= menu->transition_duration) {
      menu->transition_time = menu->transition_duration;
      if (menu->flags_17 != -1) {
        NewMenuBatte(menu->flags_17, -1, -1);
      }
    }
  } else {
    row_clamped = 0;
    previous_item = menu->selected_row;
    if (menu->selected_row < first_row) {
      menu->selected_row = first_row;
      row_clamped = 1;
    } else if (menu->selected_row > last_row) {
      menu->selected_row = last_row;
      row_clamped = 1;
    } else if (MenuInfo[menu->menu].wrap_rows != 0) {
      if (down_pressed != 0) {
        if (++menu->selected_row > last_row) {
          menu->selected_row = first_row;
        }
      } else if (up_pressed != 0) {
        if (--menu->selected_row < first_row) {
          menu->selected_row = last_row;
        }
      }
    } else if (down_pressed != 0 && menu->selected_row < last_row) {
      ++menu->selected_row;
    } else if (up_pressed != 0 && menu->selected_row > first_row) {
      --menu->selected_row;
    }
    if (menu->selected_row != previous_item) {
      menu->time_04 = 0.0f;
      if (row_clamped == 0) {
        MenuSFX = MENUSFX_MENUMOVE;
      }
    }
    if (menu->state == 1 || (menu->state == 2 && menu->selected_row == 0) ||
        (menu->state == 3 && menu->selected_row != last_row)) {
      previous_item = menu->selected_column;
      if (menu->selected_column < menu->first_column) {
        menu->selected_column = menu->first_column;
      } else if (menu->selected_column > menu->last_column) {
        menu->selected_column = menu->last_column;
      }
      if (right_pressed != 0 && menu->selected_column < menu->last_column) {
        ++menu->selected_column;
      } else if (left_pressed != 0 &&
                 menu->selected_column > menu->first_column) {
        --menu->selected_column;
      }
      if (menu->selected_column != previous_item) {
        MenuSFX = MENUSFX_MENUMOVE;
        menu->time_04 = 0.0f;
      }
    }
  }
  menu->selected_item = menu->selected_row;
  menu->selected_item_column = menu->selected_column;
  menu->previous_item = previous_item;
  menu->buttons_held = held;
  menu->buttons_pressed = pressed;
  menu->column_count = column_count;
  menu->row_count = row_count;
  menu->up_pressed = output_up_pressed;
  menu->down_pressed = output_down_pressed;
  menu->left_pressed = left_pressed;
  menu->right_pressed = right_pressed;
  menu->confirm_pressed = confirm_pressed;
  menu->cancel_pressed = cancel_pressed;
  menu->up_held = up_held;
  menu->down_held = down_held;
  menu->left_held = left_held;
  menu->right_held = right_held;
  menu->start_pressed = start_pressed;
  menu->select_pressed = select_pressed;
  menu->action_04_pressed = action_04_pressed;
  menu->action_08_pressed = action_08_pressed;
  menu->menu_time += elapsed;
  menu->time_04 += elapsed;

  if (MenuInfo[menu->menu].update_fn != 0) {
    MenuInfo[menu->menu].update_fn(menu);
  }
  if (MenuSFX != -1 && menu->input_disabled == 0) {
    PlaySfxById(MenuSFX, 0);
    MenuSFX = -1;
  }
  return MenuResult;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" i32 GameMenuIsOpen(void) {
  return GameMenu[g_unk0099e384].menu != -1;
}

extern i32 memcard_loadcorrupt;

extern i32 memcard_loadfailed;

extern i32 memcard_loadstarted;

extern i32 memcard_loadneeded;

extern i32 MenuLoadStarted;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestLoad(void) {
  MenuLoadStarted = 1;
  memcard_loadneeded = 1;
  memcard_loadstarted = 0;
  memcard_loadfailed = 0;
  memcard_loadcorrupt = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuRequestSave(void) {
  memcard_saveneeded = 1;
  memcard_savestarted = 0;
  memcard_savefailed = 0;
}

extern i32 SAVESIZE;
extern i32 SAVESIZE_ADDITIONAL;
extern i32 saveload_freespace;
extern i32 saveload_cardtype;
extern i32 saveload_cardformatted;
extern i32 saveload_filecorrupt;
extern i32 saveload_savepresent;
extern i32 memcard_slotsused;
extern i32 MenuSaveOccurred;
extern i32 memcard_cardchanged;
extern i32 Menu_DisableCancel;
extern i32 Menu_InSaveFlow;
extern i32 Menu_LastFlow;
extern i32 lastslot;
extern i32 slideright;
extern i32 slideleft;

void MenuEnterSave(MENU *menu) {
  MenuSaveOccurred = 0;
  memcard_cardchanged = 0;
  Menu_DisableCancel = 0;
  Menu_InSaveFlow = 1;
  Menu_LastFlow = 2;
  lastslot = 0;
  if (SAVESLOTS <= 6) {
    menu->last_column = (i16)(SAVESLOTS - 1);
    for (i32 i = 0; i < SAVESLOTS; i++) {
      if (saveload_slotused[i] == 0) {
        menu->selected_column = (i16)i;
        lastslot = menu->selected_column;
        break;
      }
    }
  } else {
    menu->last_column = (i16)memcard_slotsused;
    if (memcard_slotsused == SAVESLOTS ||
        saveload_freespace < SAVESIZE_ADDITIONAL) {
      --menu->last_column;
    }
    menu->selected_column = menu->last_column;
    lastslot = menu->selected_column;
  }
  menu->state = 2;
  slideleft = slideright = 0;
  NuStrCpy(MenuHeader, (char *)g_txt_GEN_SAVEGAME);
  menu->last_row = 1;
  header_r = MENUHEADERR;
  header_g = MENUHEADERG;
  header_b = MENUHEADERB;
  if (saveload_cardtype != 2) {
    NewMenuBatte(0x3ea, -1, -1);
  } else if (saveload_filecorrupt != 0) {
    NewMenuBatte(0x3fc, -1, -1);
  } else if (saveload_cardformatted == 0) {
    NewMenuBatte(0x3ee, 1, -1);
  } else if (saveload_savepresent == 0 && saveload_freespace < SAVESIZE) {
    NewMenuBatte(0x3eb, -1, -1);
  } else if (Menu_InHeaderSave != 0) {
    memcard_slot = -1;
    NewMenuBatte(0x3f0, 1, -1);
  }
}

void Unk_006c03f0(void) {}

void Unk_006c0400(void) {}

extern i32 Menu_Overwriteflag;

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterSaveConfirm(MENU *menu) {
  i32 slot = Menu_InHeaderSave != 0 ? SAVESLOTS : memcard_slot;
  Menu_Overwriteflag = saveload_slotused[slot] != 0;
}

extern i32 memcard_autosavedisabled;

extern i32 memcard_autosaveenabled;

extern i32 MenuASCancelFinished;

void Unk_006c0440(void) {
  memcard_autosaveenabled = 1;
  memcard_autosavedisabled = 0;
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuEnterAutoSaveCancel(MENU *menu) {
  if (MenuASCancelFinished == 0) {
    memcard_autosaveenabled = 0;
    memcard_autosavedisabled = 0;
    menu->last_row = 0;
  }
}

extern i32 saveload_autosave;
extern i32 MenuLoadOccurred;
extern i32 g_unk00ad72f0;

// from saga-pc gameapi/gamemenuall.cpp
void FUN_006c0480(MENU *menu) {
  memcard_cardchanged = 0;
  memcard_autosaveenabled = 0;
  memcard_autosavedisabled = 0;
  saveload_autosave = -1;
  i32 last_column = SAVESLOTS <= 6 ? SAVESLOTS : memcard_slotsused;
  menu->last_column = (i16)(last_column - 1);
  menu->state = 2;
  menu->last_row = 1;
  slideleft = slideright = lastslot = 0;
  g_unk00ad72f0 = 1;
  Menu_LastFlow = 3;
  MenuLoadOccurred = 0;
  MenuLoadStarted = 0;
  if (saveload_filecorrupt != 0) {
    NewMenuBatte(0x3fc, -1, -1);
  } else if (saveload_cardtype != 2) {
    NewMenuBatte(0x3ec, -1, -1);
  } else if (saveload_savepresent == 0 || saveload_cardformatted == 0) {
    NewMenuBatte(0x3ed, -1, -1);
  }
}

void BackupMenu(void);

void Unk_006c0550(void) { memcard_cardchanged = 0; }

extern i32 g_unk00ad72e0;

void Unk_006c0560(void) {
  g_unk00ad72e0 = 0;
  memcard_cardchanged = 0;
}

void Unk_006c0570(void) {
  Menu_InHeaderSave = 1;
  BackupMenuNoFn();
  NewMenuBatte(0x3e8, -1, -1);
}

void Unk_006c05a0(void) {
  memcard_autosaveenabled = 0;
  memcard_autosavedisabled = 0;
  saveload_autosave = -1;
  BackupMenu();
}

void Unk_006c05c0(void) { Menu_InSaveFlow = 0; }

void Unk_006c05d0(void) { g_unk00ad72f0 = 0; }

extern i32 g_unk00ad72f4;

void Unk_006c05e0(void) { g_unk00ad72f4 = 0; }

void Unk_006c05f0(void) {}

void Unk_006c0600(void) {}

void Unk_006c0610(void) {}

void Unk_006c0620(void) {}

void Unk_006c0630(void) {}

void Unk_006c0640(void) {}

void Unk_006c0650(void) {}

void Unk_006c0660(MENU *menu) {
  if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
    MenuEnterSave(menu);
  }
  i32 slot = menu->selected_column - menu->first_column;
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 0) {
      if (saveload_slotused[slot] == 0 &&
          saveload_freespace < SAVESIZE_ADDITIONAL) {
        MenuSFX = MENUSFX_MENUNOENTRY;
        return;
      }
      memcard_slot = slot;
      NewMenuBatte(0x3f0, 1, -1);
    } else if (menu->selected_row == menu->last_row &&
               Menu_DisableCancel == 0) {
      NewMenuBatte(0x3f8, 1, -1);
    }
  }
}

// from saga-pc gameapi/gamemenuall.cpp
extern "C" void MenuUpdateDoNotRemoveCard(MENU *menu) {
  if (menu->menu_time > 2.0f && saveload_status == 1) {
    BackupMenu();
  }
}

extern f32 memcard_formatresult_delay;

void MenuUpdateNotEnoughSpace(MENU *menu) {
  if (menu->confirm_pressed != 0 && menu->selected_row == menu->last_row) {
    MenuSFX = g_unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3f8, 1, -1);
  }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateNoMemoryCard(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 0) {
      BackupMenu();
    } else {
      BackupMenuNoFn();
      NewMenuBatte(0x3f9, 1, -1);
    }
  }
  if (menu->cancel_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3f9, 1, -1);
  }
}

void Unk_006c07f0(void) {}

void Unk_006c0800(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenuNoFn();
    BackupMenu();
  }
}

void Unk_006c0830(MENU *menu) {
  if (menu->confirm_pressed != 0)
    MenuSFX = g_unk0099e394;
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_006c0850(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    i32 id = MenuInfo[GameMenu[g_unk0099e384 - 1].menu].id;
    if (id == 0x3e8) {
      BackupMenuNoFn();
      NewMenuBatte(0x3f8, 1, -1);
    } else if (id == 0x3fb) {
      g_unk00ad72e0 = 3;
      memcard_cardchanged = 0;
      BackupMenuNoFn();
    } else {
      BackupMenuNoFn();
      NewMenuBatte(0x3f9, 1, -1);
    }
  }
}

void MenuUpdateFormatting(MENU *menu) {
  if (memcard_formatme != 0) {
    memcard_formatmessage_delay = 1.5f;
  }
  if (memcard_formatme != 0 || memcard_formatting != 0 ||
      memcard_formatmessage_delay > 0.0f) {
    memcard_formatresult_delay = 1.5f;
    if (memcard_formatme != 0 && memcard_cardchanged != 0) {
      memcard_formatme = 0;
      memcard_formatfailed = 1;
    }
  }
  if (memcard_formatresult_delay <= 0.0f) {
    BackupMenu();
  }
}

extern i32 memcard_deletestarted;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateDeleteConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      memcard_slot = -1;
      memcard_deleteneeded = 1;
      memcard_deletestarted = 0;
      BackupMenuNoFn();
      BackupMenuNoFn();
      NewMenuBatte(0x3f7, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenu();
  }
}

extern f32 memcard_deleteresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateDeleting(MENU *menu) {
  if (memcard_deleteneeded != 0 || memcard_deletemessage_delay > 0.0f) {
    memcard_deleteresult_delay = 1.5f;
    if (memcard_deleteneeded != 0 && memcard_cardchanged != 0) {
      memcard_deleteneeded = 0;
      memcard_deletefailed = 1;
    }
  }
  if (memcard_deleteresult_delay <= 0.0f) {
    BackupMenu();
  }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateSaveConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      memcard_saveneeded = 1;
      memcard_savestarted = 0;
      memcard_savefailed = 0;
      BackupMenuNoFn();
      NewMenuBatte(0x3f1, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_unk0099e394;
  }
}

extern i32 memcard_savestarted;
extern f32 memcard_savemessage_delay;
extern f32 memcard_saveresult_delay;
extern i32 memcard_autosave;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateSaving(MENU *menu) {
  if (memcard_saveneeded != 0) {
    memcard_savemessage_delay = 1.5f;
  }
  if (memcard_saveneeded != 0 || memcard_savestarted != 0 ||
      memcard_savemessage_delay > 0.0f) {
    memcard_saveresult_delay = 1.5f;
    if (memcard_saveneeded != 0 &&
        (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
      memcard_saveneeded = 0;
      memcard_savefailed = 1;
    }
  }
  if (memcard_saveresult_delay <= 0.0f) {
    if (memcard_savefailed != 0) {
      BackupMenu();
    } else if (memcard_autosave != 0 && saveload_autosave != -1) {
      BackupMenuNoFn();
      BackupMenuNoFn();
      NewMenuBatte(0x3f2, 1, -1);
    } else {
      BackupMenuNoFn();
      BackupMenu();
    }
  }
}

void FUN_006c0b70(MENU *menu) {
  if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
    BackupMenuNoFn();
    NewMenuBatte(0x3f3, 0, -1);
  }
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenu();
  }
}

void FUN_006c0bc0(MENU *menu) {
  if (MenuASCancelFinished != 0) {
    MenuResult = 1;
    MenuASCancelFinished = 0;
    BackupMenu();
    return;
  }
  if (menu->confirm_pressed != 0) {
    if (memcard_savefailed != 0) {
      NewMenuBatte(0x3e8, -1, -1);
    }
    MenuSFX = g_unk0099e394;
    MenuASCancelFinished = 1;
  }
}

void FUN_006c0480(MENU *menu);
extern i32 saveload_slotused[6];

// from saga-pc gameapi/gamemenuall.cpp
void FUN_006c0c20(MENU *menu) {
  if (memcard_cardchanged != 0 || saveload_cardtype != 2) {
    FUN_006c0480(menu);
    return;
  }
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 0) {
      memcard_slot = menu->selected_column - menu->first_column;
      if (saveload_slotused[memcard_slot] != 0) {
        NewMenuBatte(0x3f5, 1, -1);
      } else {
        MenuSFX = MENUSFX_MENUNOENTRY;
      }
    } else if (menu->selected_row == menu->last_row) {
      NewMenuBatte(0x3f9, 1, -1);
    }
  }
}

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateLoadConfirm(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    MenuSFX = g_unk0099e394;
    if (menu->selected_row == 1) {
      BackupMenu();
    } else {
      MenuLoadStarted = 1;
      memcard_loadneeded = 1;
      memcard_loadstarted = 0;
      memcard_loadfailed = 0;
      memcard_loadcorrupt = 0;
      BackupMenuNoFn();
      NewMenuBatte(0x3f6, 0, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenu();
  }
}

extern f32 memcard_loadmessage_delay;
extern f32 memcard_loadresult_delay;

// from saga-pc gameapi/gamemenuall.cpp
void MenuUpdateLoading(MENU *menu) {
  if (memcard_loadneeded != 0) {
    memcard_loadmessage_delay = 1.5f;
  }
  if (memcard_loadneeded != 0 || memcard_loadstarted != 0 ||
      memcard_loadmessage_delay > 0.0f) {
    memcard_loadresult_delay = 1.5f;
    if (memcard_loadneeded != 0 &&
        (memcard_cardchanged != 0 || saveload_cardtype == -1)) {
      memcard_loadneeded = 0;
      memcard_loadfailed = 1;
    }
  }
  if (memcard_loadresult_delay <= 0.0f) {
    if (memcard_loadfailed == 0 && memcard_loadcorrupt == 0) {
      if (memcard_autosave != 0 && saveload_autosave != -1) {
        BackupMenuNoFn();
        BackupMenuNoFn();
        NewMenuBatte(0x3f2, 1, -1);
        return;
      }
      BackupMenuNoFn();
    }
    BackupMenu();
  }
}

void Unk_006c0df0(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      BackupMenuNoFn();
      BackupMenu();
      MenuSFX = g_unk0099e394;
    } else {
      BackupMenu();
      MenuSFX = g_unk0099e394;
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_unk0099e394;
  }
}

void Unk_006c0e40(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      BackupMenuNoFn();
      BackupMenu();
      MenuSFX = g_unk0099e394;
    } else {
      BackupMenu();
      MenuSFX = g_unk0099e394;
    }
  } else if (menu->cancel_pressed != 0) {
    BackupMenu();
    MenuSFX = g_unk0099e394;
  }
}

// from saga-pc gameapi/gamemenuall.cpp
void FUN_006c0e90(MENU *menu) {
  if (menu->confirm_pressed != 0) {
    if (menu->selected_row == 0) {
      MenuSFX = g_unk0099e394;
      if (MenuInfo[((MENU *)&GameMenu[g_unk0099e384 - 1])->menu].id == 0x3e8) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f8, 1, -1);
      } else if (MenuInfo[((MENU *)&GameMenu[g_unk0099e384 - 1])->menu].id ==
                 0x3f4) {
        BackupMenuNoFn();
        NewMenuBatte(0x3f9, 1, -1);
      } else {
        BackupMenu();
      }
    } else {
      MenuSFX = g_unk0099e394;
      BackupMenuNoFn();
      NewMenuBatte(0x3ee, 1, -1);
    }
  } else if (menu->cancel_pressed != 0) {
    MenuSFX = g_unk0099e394;
    BackupMenuNoFn();
    NewMenuBatte(0x3ee, 1, -1);
  }
}

extern i32 saveload_status;

void FUN_006c0f40(MENU *menu) {
  g_unk00ad72e0 = 3;
  menu->previous_item = g_unk00ad72e0;
  switch (g_unk00ad72e0) {
  case 7:
    if (menu->confirm_pressed != 0) {
      g_unk00ad72e0 = 3;
      MenuSFX = g_unk0099e394;
      BackupMenu();
      return;
    }
    break;
  case 0:
    if (saveload_status == 1) {
      g_unk00ad72f4 = 1;
      Menu_LastFlow = 1;
    }
    break;
  }
  if (g_unk00ad72e0 == 3) {
    BackupMenu();
    return;
  }
  if (g_unk00ad72e0 != menu->previous_item) {
    if (g_unk00ad72e0 != 0) {
      MenuAlpha = 0.0f;
      MenuA = 0;
    }
    menu->time_04 = 0.0f;
  }
}

extern i32 memcard_autosaveinprogress;
extern i32 memcard_autosaveneeded;
extern f32 memcard_autosavepostdelay;

i32 Unk_006c0fc0(void) { return memcard_slot; }

i32 MenuAutosaveBusyCheck(void) {
  i32 i = g_unk0099e384;
  if (i == -1)
    return 0;
  if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
    if (!(memcard_saveresult_delay > 0.0f) &&
        !(memcard_autosavepostdelay > 0.0f)) {
      if (MenuValidated == 0)
        return 0;
      i32 id = MenuInfo[GameMenu[i].menu].id;
      if (id < 1000)
        return 0;
      if (id >= 1031)
        return 0;
    }
  }
  return 1;
}

i32 FUN_006c1050(void) {
  if (memcard_autosaveinprogress == 0 && memcard_autosaveneeded == 0) {
    if (!(memcard_saveresult_delay > 0.0f) &&
        !(memcard_autosavepostdelay > 0.0f)) {
      if (MenuValidated == 0)
        return 0;
      switch (MenuInfo[GameMenu[g_unk0099e384].menu].id) {
      case 1001:
      case 1007:
      case 1009:
      case 1014:
      case 1015:
        return 1;
      default:
        return 0;
      }
    }
  }
  return 1;
}

extern void NuStringTableSetBank(unsigned int value);
extern void NuStringTableSetFormat(int value);
extern int NuStringTableLoadCSV(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                                char *label, char *language);
extern unsigned short *NuStringTableGetByName(char *name);
extern unsigned short *g_txt_GAMENAME;
extern unsigned short *g_txt_GAMETITLE;
extern unsigned short *g_txt_GAMESUBTITLE;
extern unsigned short *apitxt_YES;
extern unsigned short *apitxt_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *apitxt_RETRY;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
extern unsigned short *g_txt_GEN_CONTINUE;

extern unsigned short *apitxt_LOADGAME;
extern unsigned short *apitxt_DELETEGAME;
extern unsigned short *g_txt_GEN_GAMESAVED;
extern unsigned short *g_txt_GEN_GAMEOVERWRITTEN;
extern unsigned short *g_txt_GEN_GAMELOADED;
extern unsigned short *g_txt_GEN_DELETING;
extern unsigned short *g_txt_GEN_FORMATTING;
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
extern unsigned short *apitxt_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOSTART;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern unsigned short *g_txt_GEN_GAMEOVERWRITING;
extern unsigned short *g_txt_GEN_NEWSAVE;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern unsigned short *g_txt_GEN_COMPLETED;
extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern unsigned short *g_txt_GEN_VIBRATION;
extern unsigned short *apitxt_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_PROGRESS;
extern unsigned short *g_txt_GEN_TIMEPLAYED;
extern unsigned short *g_txt_GEN_PCPRESSSTART;
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP1;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP2;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMDISABLESAVE;
extern unsigned short *g_txt_PC_GAMESAVING;
extern unsigned short *g_txt_PC_GAMELOADING;
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
extern unsigned short *g_txt_PC_DELETECOMPLETE;
extern unsigned short *apitxt_NOTENOUGHSPACE;
extern unsigned short *g_txt_PC_CONTROLLERREMOVED;

struct PrimMtl;
void FUN_006f5b20(u32 primitive_type, u32 vertex_format, PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);
i32 Unk_006c10f0(void) { return MenuValidated != 0 ? g_unk00ad72f0 : 0; }

i32 Unk_006c1100(void) { return MenuValidated != 0 ? g_unk00ad72f4 : 0; }

// name is a pairing hint (saga-pc-guess): verify
i32 Menu_CurrentId(void) { return MenuInfo[GameMenu[g_unk0099e384].menu].id; }

extern i32 MenuMemCardFade;

// from saga-pc gameapi/gamemenuall.cpp
void MenuDrawMemCardFade(void) {
  if (FUN_006c1050()) {
    if (MenuMemCardFade < 0x80) {
      MenuMemCardFade += 8;
    }
  } else if (MenuMemCardFade > 0) {
    MenuMemCardFade -= 5;
  }
  if (MenuMemCardFade > 0) {
    NuPrimPushCoordSystemInline(2);
    FUN_006f5b20(0x10, 5, (PrimMtl *)MenuFadeMtl);
    NuPrim2DAddCLR(MenuMemCardFade << 24);
    NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
    NuPrim2DAddCLR(MenuMemCardFade << 24);
    NuPrim2DAddXYZ(1.0f, 1.0f, 0.0f);
    NuPrimFlushCount();
    NuPrimPopCoordSystemInline();
  }
}

void MenuLoadTechnicalStrings(char *filepath, char *language, VARIPTR *buffer,
                              VARIPTR buffer_end) {
  NuStringTableSetBank(2);
  NuStringTableSetFormat(0);
  NuStringTableLoadCSV(filepath, buffer, buffer_end, "LABEL", language);
  g_txt_GAMENAME = NuStringTableGetByName("GAMENAME");
  g_txt_GAMETITLE = NuStringTableGetByName("GAMETITLE");
  g_txt_GAMESUBTITLE = NuStringTableGetByName("GAMESUBTITLE");
  apitxt_YES = NuStringTableGetByName("GEN_YES");
  apitxt_NO = NuStringTableGetByName("GEN_NO");
  g_txt_GEN_OK = NuStringTableGetByName("GEN_OK");
  g_txt_GEN_CANCEL = NuStringTableGetByName("GEN_CANCEL");
  apitxt_RETRY = NuStringTableGetByName("GEN_RETRY");
  g_txt_GEN_SLOT = NuStringTableGetByName("GEN_SLOT");
  g_txt_GEN_PRESENT = NuStringTableGetByName("GEN_PRESENT");
  g_txt_GEN_EMPTY = NuStringTableGetByName("GEN_EMPTY");
  g_txt_GEN_NOSPACE = NuStringTableGetByName("GEN_NOSPACE");
  g_txt_GEN_CONTINUE = NuStringTableGetByName("GEN_CONTINUE");
  g_txt_GEN_SAVEGAME = NuStringTableGetByName("GEN_SAVEGAME");
  apitxt_LOADGAME = NuStringTableGetByName("GEN_LOADGAME");
  apitxt_DELETEGAME = NuStringTableGetByName("GEN_DELETEGAME");
  g_txt_GEN_GAMESAVED = NuStringTableGetByName("GEN_GAMESAVED");
  g_txt_GEN_GAMEOVERWRITTEN = NuStringTableGetByName("GEN_GAMEOVERWRITTEN");
  g_txt_GEN_GAMELOADED = NuStringTableGetByName("GEN_GAMELOADED");
  g_txt_GEN_DELETING = NuStringTableGetByName("GEN_DELETING");
  g_txt_GEN_FORMATTING = NuStringTableGetByName("GEN_FORMATTING");
  g_txt_GEN_CORRUPTLOAD = NuStringTableGetByName("GEN_CORRUPTLOAD");
  apitxt_CONFIRMLOAD = NuStringTableGetByName("GEN_CONFIRMLOAD");
  g_txt_GEN_CONFIRMSAVE = NuStringTableGetByName("GEN_CONFIRMSAVE");
  g_txt_GEN_CONFIRMOVERWRITE = NuStringTableGetByName("GEN_CONFIRMOVERWRITE");
  g_txt_GEN_DOYOUWANTTOSTART = NuStringTableGetByName("GEN_DOYOUWANTTOSTART");
  g_txt_GEN_DOYOUWANTTOABORT = NuStringTableGetByName("GEN_DOYOUWANTTOABORT");
  g_txt_GEN_DOYOUWANTTOABORTLOAD =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTLOAD");
  apitxt_DOYOUWANTTOABORTFORMAT =
      NuStringTableGetByName("GEN_DOYOUWANTTOABORTFORMAT");
  g_txt_GEN_CONTINUEWITHOUTSAVING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTSAVING");
  g_txt_GEN_GAMEOVERWRITING = NuStringTableGetByName("GEN_GAMEOVERWRITING");
  g_txt_GEN_NEWSAVE = NuStringTableGetByName("GEN_NEWSAVE");
  g_txt_GEN_CONTINUEWITHOUTLOADING =
      NuStringTableGetByName("GEN_CONTINUEWITHOUTLOADING");
  g_txt_GEN_COMPLETED = NuStringTableGetByName("GEN_COMPLETED");
  g_txt_GEN_SELECT = NuStringTableGetByName("GEN_SELECT");
  g_txt_GEN_BACK = NuStringTableGetByName("GEN_BACK");
  g_txt_GEN_VIBRATION = NuStringTableGetByName("GEN_VIBRATION");
  apitxt_CONFIRMDELETE = NuStringTableGetByName("GEN_CONFIRMDELETE");
  g_txt_GEN_PROGRESS = NuStringTableGetByName("GEN_PROGRESS");
  g_txt_GEN_TIMEPLAYED = NuStringTableGetByName("GEN_TIMEPLAYED");
  g_txt_GEN_PCPRESSSTART = NuStringTableGetByName("GEN_PCPRESSSTART");
  g_txt_GEN_PCPRESSSTARTFE = NuStringTableGetByName("GEN_PCPRESSSTARTFE");
  g_txt_GEN_PCPRESSSTARTP1 = NuStringTableGetByName("GEN_PCPRESSSTARTP1");
  g_txt_GEN_PCPRESSSTARTP2 = NuStringTableGetByName("GEN_PCPRESSSTARTP2");
  g_txt_GEN_OVERWRITEWARNING = NuStringTableGetByName("GEN_OVERWRITEWARNING");
  g_txt_GEN_CONFIRMDISABLESAVE =
      NuStringTableGetByName("GEN_CONFIRMDISABLESAVE");
  g_txt_PC_GAMESAVING = NuStringTableGetByName("PC_GAMESAVING");
  g_txt_PC_GAMELOADING = NuStringTableGetByName("PC_GAMELOADING");
  g_txt_PC_FAILEDTOLOAD = NuStringTableGetByName("PC_FAILEDTOLOAD");
  g_txt_PC_FAILEDTOSAVE = NuStringTableGetByName("PC_FAILEDTOSAVE");
  g_txt_PC_FAILEDTOOVERWRITE = NuStringTableGetByName("PC_FAILEDTOOVERWRITE");
  g_txt_PC_NODATAAVAILABLE = NuStringTableGetByName("PC_NODATAAVAILABLE");
  g_txt_PC_AUTOSAVE_ENABLED = NuStringTableGetByName("PC_AUTOSAVE_ENABLED");
  g_txt_PC_FORMATTINGCOMPLETE = NuStringTableGetByName("PC_FORMATTINGCOMPLETE");
  g_txt_PC_DELETECOMPLETE = NuStringTableGetByName("PC_DELETECOMPLETE");
  apitxt_NOTENOUGHSPACE = NuStringTableGetByName("PC_NOTENOUGHSPACE");
  g_txt_PC_CONTROLLERREMOVED = NuStringTableGetByName("PC_CONTROLLERREMOVED");
}

extern i32 MenuSFX;
extern i32 g_unk0099e384;
extern i32 MenuLanguages;
extern i32 MenusUsed;
extern i32 MENUSFX_MENUMOVE;
extern i32 g_unk0099e394;
extern i32 MENUSFX_MENUBACK;
extern i32 MENUSFX_MENUNOENTRY;
extern i32 g_enableButtonPrompts;
extern f32 g_menuPromptAlphaMin;
extern f32 MenuTopY;
extern f32 MENUBOTY;
extern f32 MENUDY;
extern u8 MENUNORMALR;
extern u8 MENUNORMALG;
extern u8 MENUENTRYG;
extern u8 MENUENTRYB;
extern u8 MENUWARNR;
extern u8 MENUFLASH0G;
extern u8 MENUFLASH0B;
extern u8 MENUFLASH1R;
extern u8 MENUFLASH1B;
extern f32 dme_sx;
extern f32 dme_sy;
extern f32 g_unk0099e3e4;
extern char *g_unk0099e3e8;
extern char *g_unk0099e3ec;
extern char *g_unk0099e3f0;
extern char *g_unk0099e3f4;
extern char *g_unk0099e3f8;
extern char *g_unk0099e3fc;
extern unsigned short *apitxt_YES;
extern unsigned short *apitxt_NO;
extern unsigned short *g_txt_GEN_OK;
extern unsigned short *g_txt_GEN_CANCEL;
extern unsigned short *apitxt_RETRY;
extern unsigned short *g_txt_GEN_SLOT;
extern unsigned short *g_txt_GEN_PRESENT;
extern unsigned short *g_txt_GEN_EMPTY;
extern unsigned short *g_txt_GEN_NOSPACE;
extern unsigned short *g_txt_GEN_CONTINUE;
extern unsigned short *apitxt_LOADGAME;
extern unsigned short *apitxt_DELETEGAME;
extern unsigned short *g_txt_GEN_GAMESAVED;
extern unsigned short *g_txt_GEN_GAMEOVERWRITTEN;
extern unsigned short *g_txt_GEN_GAMELOADED;
extern unsigned short *g_txt_GEN_DELETING;
extern unsigned short *g_txt_GEN_FORMATTING;
extern unsigned short *g_txt_GEN_GAMEOVERWRITING;
extern unsigned short *g_txt_GEN_CORRUPTLOAD;
extern unsigned short *apitxt_CONFIRMLOAD;
extern unsigned short *g_txt_GEN_CONFIRMSAVE;
extern unsigned short *g_txt_GEN_CONFIRMOVERWRITE;
extern unsigned short *g_txt_GEN_DOYOUWANTTOSTART;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORT;
extern unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD;
extern unsigned short *apitxt_DOYOUWANTTOABORTFORMAT;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING;
extern unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING;
extern unsigned short *g_txt_GEN_COMPLETED;
extern unsigned short *g_txt_GEN_SELECT;
extern unsigned short *g_txt_GEN_BACK;
extern unsigned short *g_txt_GEN_VIBRATION;
extern unsigned short *apitxt_CONFIRMDELETE;
extern unsigned short *g_txt_GEN_PROGRESS;
extern unsigned short *g_txt_GEN_TIMEPLAYED;
extern unsigned short *g_txt_PC_CONTROLLERREMOVED;
extern unsigned short *g_txt_GEN_PCPRESSSTART;
extern unsigned short *g_txt_GEN_OVERWRITEWARNING;
extern unsigned short *g_txt_GEN_CONFIRMDISABLESAVE;
extern unsigned short *g_txt_GEN_PCPRESSSTARTFE;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP1;
extern unsigned short *g_txt_GEN_PCPRESSSTARTP2;
extern unsigned short *g_txt_PC_GAMESAVING;
extern unsigned short *g_txt_PC_GAMELOADING;
extern unsigned short *g_txt_PC_FAILEDTOLOAD;
extern unsigned short *g_txt_PC_FAILEDTOSAVE;
extern unsigned short *g_txt_PC_FAILEDTOOVERWRITE;
extern unsigned short *g_txt_PC_NODATAAVAILABLE;
extern unsigned short *g_txt_PC_AUTOSAVE_ENABLED;
extern unsigned short *g_txt_PC_FORMATTINGCOMPLETE;
extern unsigned short *g_txt_PC_DELETECOMPLETE;
extern unsigned short *apitxt_NOTENOUGHSPACE;
extern f32 SmartTextLongestWidth;
extern f32 text3d_height;
extern GAMEMENU_s GameMenu[10];
extern f32 text3d_width;
extern Unk6befa0 g_unk00ad7294;
extern f32 MenuVideoConfirmDuration;
extern i32 MenuVideoConfirmWait;
extern i32 MenuDisableHeaders;
extern i32 MenuStopDraw;
extern i32 MenuLoadOccurred;
extern i32 MenuLoadStarted;
extern i32 MenuResult;
extern i32 Menu_Overwriteflag;
extern i32 g_unk00ad72e0;
extern i32 MenuASCancelFinished;
extern i32 MenuValidated;
extern i32 g_unk00ad72f0;
extern i32 g_unk00ad72f4;
extern f32 MenuAlpha;
extern i32 MenuA;
extern i32 MenuFadeEnabled;
extern i32 menu_pulsate_angle;
extern f32 menu_pulsate_speed;
extern f32 menu_pulsate;
extern void (*predrawfn)(menu_s *menu);
extern i32 MenuDrawDropShadows;
extern NUMTL *MenuFadeMtl;
extern i32 g_unk00ad7334;
extern i32 CurrentMenuId;
extern i32 MenuSuppressUpHeld;
extern i32 MenuSuppressDownHeld;
extern i32 MenuSuppressLeftHeld;
extern i32 MenuSuppressRightHeld;
extern f32 sfx_wait;
extern u8 MENUNORMALB;
extern u8 MENUENTRYR;
extern u8 MENUWARNG;
extern u8 MENUWARNB;
extern u8 MENUFLASH0R;
extern u8 MENUFLASH1G;

i32 MenuSFX = -1;
i32 g_unk0099e384 = -1;
i32 MenuLanguages = 1;
i32 MenusUsed = 31;
i32 MENUSFX_MENUMOVE = -1;
i32 g_unk0099e394 = -1;
i32 MENUSFX_MENUBACK = -1;
i32 MENUSFX_MENUNOENTRY = -1;
i32 g_enableButtonPrompts = 1;
f32 g_menuPromptAlphaMin = 0.3f;
void (*drawslotsfn)(struct menu_s *, f32) = APIMenuDrawMemCardSlots;
f32 MenuTopY = 0.8f;
f32 MENUBOTY = -0.75f;
f32 MenuTextScale = 0.5f;
f32 MENUDY = -0.10664f;
u8 MENUNORMALR = 255;
u8 MENUNORMALG = 127;
u8 MENUENTRYG = 127;
u8 MENUENTRYB = 255;
u8 MENUWARNR = 255;
u8 MENUFLASH0G = 255;
u8 MENUFLASH0B = 255;
u8 MENUFLASH1R = 127;
u8 MENUFLASH1B = 255;
f32 dme_sx = 1.0f;
f32 dme_sy = 1.0f;
f32 g_unk0099e3e4 = 1.25f;
char *g_unk0099e3e8 = "English";
char *g_unk0099e3ec = "Fran\303\247ais";
char *g_unk0099e3f0 = "Deutsch";
char *g_unk0099e3f4 = "Italiano";
char *g_unk0099e3f8 = "Espa\303\261ol";
char *g_unk0099e3fc = "Dansk";
unsigned short *apitxt_YES = (unsigned short *)"Yes";
unsigned short *apitxt_NO = (unsigned short *)"No";
unsigned short *g_txt_GEN_OK = (unsigned short *)"OK";
unsigned short *g_txt_GEN_CANCEL = (unsigned short *)"Cancel";
unsigned short *apitxt_RETRY = (unsigned short *)"Retry";
unsigned short *g_txt_GEN_SLOT = (unsigned short *)"Profile";
unsigned short *g_txt_GEN_PRESENT = (unsigned short *)"Present";
unsigned short *g_txt_GEN_EMPTY = (unsigned short *)"Empty";
unsigned short *g_txt_GEN_NOSPACE = (unsigned short *)"No Space";
unsigned short *g_txt_GEN_CONTINUE = (unsigned short *)"Continue";
unsigned short *g_txt_GEN_SAVEGAME = (unsigned short *)"Save Game";
unsigned short *apitxt_LOADGAME = (unsigned short *)"Load Game";
unsigned short *apitxt_DELETEGAME = (unsigned short *)"Delete Game";
unsigned short *g_txt_GEN_GAMESAVED = (unsigned short *)"Save Successful";
unsigned short *g_txt_GEN_GAMEOVERWRITTEN =
    (unsigned short *)"Overwrite Successful";
unsigned short *g_txt_GEN_GAMELOADED = (unsigned short *)"Game Loaded";
unsigned short *g_txt_GEN_DELETING = (unsigned short *)"Deleting data.";
unsigned short *g_txt_GEN_FORMATTING = (unsigned short *)"Formatting.";
unsigned short *g_txt_GEN_GAMEOVERWRITING =
    (unsigned short *)"Overwriting data.";
unsigned short *g_txt_GEN_CORRUPTLOAD = (unsigned short *)"Load Corrupted";
unsigned short *apitxt_CONFIRMLOAD = (unsigned short *)"Confirm Load?";
unsigned short *g_txt_GEN_CONFIRMSAVE = (unsigned short *)"Confirm Save?";
unsigned short *g_txt_GEN_CONFIRMOVERWRITE =
    (unsigned short *)"Are you sure you wish to overwrite this save file?";
unsigned short *g_txt_GEN_DOYOUWANTTOSTART =
    (unsigned short *)"Do you want to start the game?";
unsigned short *g_txt_GEN_DOYOUWANTTOABORT =
    (unsigned short *)"Do you want to cancel the Save?";
unsigned short *g_txt_GEN_DOYOUWANTTOABORTLOAD =
    (unsigned short *)"Do you want to cancel the Load?";
unsigned short *apitxt_DOYOUWANTTOABORTFORMAT =
    (unsigned short *)"Do you want to cancel the Format?";
unsigned short *g_txt_GEN_CONTINUEWITHOUTSAVING =
    (unsigned short *)"Continue without Saving";
unsigned short *g_txt_GEN_NEWSAVE = (unsigned short *)"New Save";
unsigned short *g_txt_GEN_CONTINUEWITHOUTLOADING =
    (unsigned short *)"Continue without loading";
unsigned short *g_txt_GEN_COMPLETED = (unsigned short *)"Completed";
unsigned short *g_txt_GEN_SELECT = (unsigned short *)"Select";
unsigned short *g_txt_GEN_BACK = (unsigned short *)"Back";
unsigned short *g_txt_GEN_VIBRATION = (unsigned short *)"Vibration";
unsigned short *apitxt_CONFIRMDELETE =
    (unsigned short *)"Are you sure you wish to delete this save file?";
unsigned short *g_txt_GEN_PROGRESS = (unsigned short *)"Progress: %.1f%%";
unsigned short *g_txt_GEN_TIMEPLAYED = (unsigned short *)"Time Played: %s";
unsigned short *g_txt_PC_CONTROLLERREMOVED =
    (unsigned short *)"The controller in controller port %i has been removed. "
                      "Please insert a controller into controller port %i to "
                      "continue with the game.";
unsigned short *g_txt_GEN_PCPRESSSTART = (unsigned short *)"Press START";
unsigned short *g_txt_GEN_OVERWRITEWARNING =
    (unsigned short *)"Overwriting this save file will delete all previous "
                      "progress stored in that file.";
unsigned short *g_txt_GEN_CONFIRMDISABLESAVE =
    (unsigned short
         *)"Are you sure you want to continue without progress being saved?";
unsigned short *g_txt_GEN_PCPRESSSTARTFE = (unsigned short *)"FE Start?";
unsigned short *g_txt_GEN_PCPRESSSTARTP1 = (unsigned short *)"P1 ?";
unsigned short *g_txt_GEN_PCPRESSSTARTP2 = (unsigned short *)"P2 ?";
unsigned short *g_txt_PC_GAMESAVING = (unsigned short *)"Saving game...";
unsigned short *g_txt_PC_GAMELOADING = (unsigned short *)"Loading game...";
unsigned short *g_txt_PC_FAILEDTOLOAD = (unsigned short *)"Failed to Load";
unsigned short *g_txt_PC_FAILEDTOSAVE = (unsigned short *)"Failed to Save";
unsigned short *g_txt_PC_FAILEDTOOVERWRITE =
    (unsigned short *)"Failed to Overwrite";
unsigned short *g_txt_PC_NODATAAVAILABLE =
    (unsigned short *)"No %s data present";
unsigned short *g_txt_PC_AUTOSAVE_ENABLED =
    (unsigned short *)"Autosave will now use Game %i";
unsigned short *g_txt_PC_FORMATTINGCOMPLETE =
    (unsigned short *)"Formatting complete";
unsigned short *g_txt_PC_DELETECOMPLETE = (unsigned short *)"Delete complete";
unsigned short *apitxt_NOTENOUGHSPACE =
    (unsigned short *)"Insufficient drive space to save games.";
f32 SmartTextLongestWidth = 0.0f;
f32 text3d_height = 0.0f;
GAMEMENU_s GameMenu[10] = {0};
f32 text3d_width = 0.0f;
Unk6befa0 g_unk00ad7294 = {0};
f32 MenuVideoConfirmDuration = 0.0f;
i32 MenuVideoConfirmWait = 0;
i32 MenuDisableHeaders = 0;
i32 MenuStopDraw = 0;
i32 MenuLoadOccurred = 0;
i32 MenuLoadStarted = 0;
i32 MenuSaveOccurred = 0;
i32 MenuResult = 0;
i32 Menu_Overwriteflag = 0;
i32 g_unk00ad72e0 = 0;
i32 MenuASCancelFinished = 0;
i32 MenuValidated = 0;
i32 Menu_InSaveFlow = 0;
i32 g_unk00ad72f0 = 0;
i32 g_unk00ad72f4 = 0;
i32 Menu_InHeaderSave = 0;
i32 Menu_LastFlow = 0;
f32 MenuAlpha = 0.0f;
i32 MenuA = 0;
i32 MenuFadeEnabled = 0;
i32 menu_pulsate_angle = 0;
f32 menu_pulsate_speed = 0.0f;
f32 menu_pulsate = 0.0f;
void (*predrawfn)(menu_s *menu) = 0;
i32 MenuDrawDropShadows = 0;
i32 Menu_DisableCancel = 0;
i32 lastslot = 0;
i32 slideright = 0;
i32 slideleft = 0;
NUMTL *MenuFadeMtl = 0;
i32 g_unk00ad7334 = 0;
i32 CurrentMenuId = 0;
i32 MenuSuppressUpHeld = 0;
i32 MenuSuppressDownHeld = 0;
i32 MenuSuppressLeftHeld = 0;
i32 MenuSuppressRightHeld = 0;
f32 sfx_wait = 0.0f;
u8 MENUNORMALB = 0;
u8 MENUENTRYR = 0;
u8 MENUWARNG = 0;
u8 MENUWARNB = 0;
u8 MENUFLASH0R = 0;
u8 MENUFLASH1G = 0;
