// batman/nuwin32_unk.cpp: placed by tools/new.py; file name unproven.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "pcsettings_unk.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>

// needs windows.h first
#include "../nu2api/nu3d/pc/pcframestats.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "batman_types.h"
#include <shellapi.h>

// Shared between instances, so a second one can raise the first's window.
#pragma data_seg(".shr")
#pragma data_seg()

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00525e30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Swaps the current dat (0x00b03884), returning the old one.
extern "C" void *NuDatSet(void *value);

// GLOBAL: LEGOBATMAN 0x009d10cc
extern i32 StartupDatCount;
typedef struct nudathdr_s NUDATHDR; // saga-pc nu2api/nufile/nufile.h
extern NUDATHDR *StartupDatList[7];

struct Unk_00525e50_s {
  u8 unk_00[0x480];
  i32 value; // 0x480
  i32 Get();
};

// FUNCTION: LEGOBATMAN 0x00525e50
i32 Unk_00525e50_s::Get() { return value; }

struct Unk_00525e60_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00525e60
i32 *Unk_00525e60_s::Get() { return &value; }

struct Unk_00525e70_s {
  u8 unk_00[0x1ac];
  i32 value; // 0x1ac
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00525e70
i32 *Unk_00525e70_s::Get() { return &value; }

struct Unk_00525e80_s {
  u8 unk_00[0x600];
  u8 value; // 0x600
  void Set(u8 v);
};

// FUNCTION: LEGOBATMAN 0x00525e80
void Unk_00525e80_s::Set(u8 v) { value = v; }

extern PC_FRAME_STATS PcFrameStats;

// FUNCTION: LEGOBATMAN 0x00525e90
extern "C" void PcFrameStatsReset(void) {
  memset(&PcFrameStats, 0, sizeof(PcFrameStats));
}

extern i32 NuLanguageGet(void);

// The fields of the D3D device object (class in pc/d3dCore.cpp) read here.
struct Unk525eb0Device {
  u8 pad0[0xd4];
  u32 vertex_shader_version; // caps.VertexShaderVersion
  u8 padd8[0xdc - 0xd8];
  u32 pixel_shader_version; // caps.PixelShaderVersion
  u8 pade0[0x5d4 - 0xe0];
  u32 vendor_id;
  u32 device_id;
  u8 pad5dc[0x600 - 0x5dc];
  u8 force_software;

  u32 GetVendorId() { return vendor_id; }
  i32 GetDeviceId() { return device_id; }
  void SetForceSoftware(u8 value) { force_software = value; }
};
struct CD3DCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d08d0
extern CD3DCoreGrab g_d3dCoreGrab;
// GLOBAL: LEGOBATMAN 0x009d10d0
extern u8 g_unk009d10d0;
// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;
// GLOBAL: LEGOBATMAN 0x009d10c8
extern u8 g_unk009d10c8;

// g_PCSettings.force_shader_model.

class CNuConsole {
public:
  void ExitNow(char *fmt, ...);
};
extern CNuConsole g_nuConsole;

// from saga-pc nu2api/input_runtime.cpp (PcConfigureInputGraphicsCaps)
// FUNCTION: LEGOBATMAN 0x00525eb0
extern "C" i32 FUN_00525eb0(void) {
  if (g_unk009d10d0) {
    return 1;
  }
  u32 vertex = (*(Unk525eb0Device *)&g_d3dCoreGrab).vertex_shader_version;
  u32 pixel = (*(Unk525eb0Device *)&g_d3dCoreGrab).pixel_shader_version;
  g_unk009d10d0 = 1;
  if (vertex >= 0xfffe0101 && pixel >= 0xffff0101) {
    PCDeviceHardwareVertexProcessingPC = 1;
  }
  if (vertex >= 0xfffe0200 && pixel >= 0xffff0200) {
    PCDeviceHardwareVertexProcessingPC = 2;
  }
  if (vertex > 0xfffe0200 && pixel > 0xffff0200) {
    PCDeviceHardwareVertexProcessingPC = 3;
  }
  if (vertex >= 0xfffe0300 && pixel >= 0xffff0300) {
    PCDeviceHardwareVertexProcessingPC = 4;
  }
  if (!PCDeviceHardwareVertexProcessingPC) {
    if (pixel >= 0xffff0100) {
      (*(Unk525eb0Device *)&g_d3dCoreGrab).SetForceSoftware(1);
      PCDeviceHardwareVertexProcessingPC = 1;
    } else if ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetVendorId() == 0x8086) {
      (*(Unk525eb0Device *)&g_d3dCoreGrab).SetForceSoftware(1);
      PCDeviceHardwareVertexProcessingPC = 1;
      if ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId() == 0x2572 ||
          (*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId() == 0x3582 ||
          (*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId() == 0x2562 ||
          (*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId() == 0x3577) {
        g_unk009d10c8 = 1;
      }
    }
  }
  if ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetVendorId() == 0x10de) {
    switch ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId()) {
    case 0x311:
    case 0x312:
    case 0x314:
    case 0x321:
    case 0x322:
    case 0x323:
    case 0x326:
    case 0x341:
    case 0x342:
    case 0x343:
    case 0x344:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        PCDeviceHardwareVertexProcessingPC = 1;
      }
      break;
    }
  } else if ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetVendorId() == 0x8086) {
    switch ((*(Unk525eb0Device *)&g_d3dCoreGrab).GetDeviceId()) {
    case 0x2582:
    case 0x2772:
    case 0x29b2:
    case 0x2e22:
      PCDeviceHardwareVertexProcessingPC = 1;
      break;
    }
  }
  switch (g_PCSettings.force_shader_model) {
  case 1:
    PCDeviceHardwareVertexProcessingPC = 1;
    break;
  case 2:
    PCDeviceHardwareVertexProcessingPC = 2;
    break;
  case 3:
    PCDeviceHardwareVertexProcessingPC = 4;
    break;
  }
  if (!PCDeviceHardwareVertexProcessingPC) {
    switch (NuLanguageGet()) {
    case 5: // French
      g_nuConsole.ExitNow(
          "Impossible de lancer ce jeu sur votre ordinateur.\nUne carte "
          "graphique compatible avec Pixel Shaders v.1.1 est n\351cessaire."
          "\nLe jeu va maintenant \352tre ferm\351.");
      break;
    case 4: // German
      g_nuConsole.ExitNow(
          "Das Spiel kann auf diesem System leider nicht ausgef\374hrt "
          "werden.\nDu brauchst eine Pixel Shader v1.1-kompatible "
          "Grafikkarte.\nDas Spiel wird nun beendet.");
      break;
    case 7: // Italian
      g_nuConsole.ExitNow(
          "Purtroppo, il tuo sistema non \350 in grado di eseguire il gioco."
          "\n\310 necessaria una scheda video che supporti Pixel Shaders "
          "v1.1.\nIl gioco verr\340 chiuso.");
      break;
    case 6: // Spanish
      g_nuConsole.ExitNow(
          "Lo sentimos, pero tu ordenador no puede ejecutar este juego.\nSe "
          "necesita una tarjeta gr\341fica compatible con Pixel Shaders v1.1."
          "\nEl juego finalizar\341 ahora.");
      break;
    case 10: // Danish
      g_nuConsole.ExitNow(
          "Beklager, men din maskine kan ikke k\370re dette spil.\nDen skal "
          "have et grafikkort der underst\370tter Pixel Shaders v1.1."
          "\nSpillet vil nu blive lukket.");
      break;
    case 8: // Dutch
      g_nuConsole.ExitNow(
          "Helaas is je pc niet geschikt voor dit spel.\nJe hebt een "
          "grafische kaart met Pixel Shaders v1.1-ondersteuning nodig.\nHet "
          "spel wordt nu afgesloten.");
      break;
    default:
      g_nuConsole.ExitNow(
          "Sorry, but your machine is unable to run this game.\nIt requires "
          "a graphics card which supports Pixel Shaders v1.1.\nThe game will "
          "now exit!\n");
      break;
    }
  }
  return 1;
}
void FUN_00528e60(i32 a, i32 b);
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
// GLOBAL: LEGOBATMAN 0x00ad31c0
extern HINSTANCE g_hinstance;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd;
// FUNCTION: LEGOBATMAN 0x00526160
i32 NuKeyboardPlatformStartup(void) {
  FUN_00525eb0();
  FUN_00528e60((i32)g_hwnd, (i32)g_hinstance);
  SetCursor(NULL);
  PCDeviceShowCursor(0);
  PCDeviceSetRenderState(0x16, 1);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x005261a0
extern "C" void NuIsRenderingPossible() {}

struct nudathdr_s *NuDatOpen(char *filepath, variptr_u *buf, i32 *unused);
extern void NuSoundSetUnk009e6e18(int value);

// FUNCTION: LEGOBATMAN 0x005261b0
void NuWin32InitDATFiles(const char **names, i32 count, void *arena) {
  i32 index;

  StartupDatCount = count;
  if (names != NULL && count > 0) {
    for (index = 0; index < StartupDatCount; index++) {
      StartupDatList[index] =
          NuDatOpen((char *)names[index], (variptr_u *)arena, NULL);
    }
    NuDatSet(StartupDatList[0]);
    NuSoundSetUnk009e6e18((int)StartupDatList[0]);
  }
}

// FUNCTION: LEGOBATMAN 0x00526230
extern "C" void NuWin32SetDFS(i32 index) {
  if (StartupDatCount > 0 && StartupDatList[0] != NULL)
    NuDatSet(StartupDatList[index]);
}

// GLOBAL: LEGOBATMAN 0x009d1354
extern i32 g_nuWin32Unk009d1354; // launched from Media Center

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
// FUNCTION: LEGOBATMAN 0x00526260
void StartupDats_SelectFirst(void) {
  if (g_PCSettings.use_hires != 0 && StartupDatCount > 0 &&
      StartupDatList[0] != NULL) {
    NuDatSet(StartupDatList[0]);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/startup_dats.c
// FUNCTION: LEGOBATMAN 0x00526290
void StartupDats_SelectSecond(void) {
  if (g_PCSettings.use_hires != 0 && StartupDatCount > 0 &&
      StartupDatList[0] != NULL) {
    NuDatSet(StartupDatList[1]);
  }
}
