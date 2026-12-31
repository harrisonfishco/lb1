// batman/pc/unk_00532940.cpp: TU of unknown name, the game-side OpenAutomate
// glue (OpenAutomate::SetOptions 0x532ec0 is in it), found by its
// header-static copy. The oa* SDK client after it (openautomate_unk.cpp) is a
// separate TU: it passes an argument in ebx, impossible with common.h.

#include "../../nu2api/nu3d/pc/pc_types.h"
#include "../../nu2api/nucore/nuapi_unk.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../pcsettings_unk.h"

struct NUTIME_ {
  u32 low;
  i32 high;
};

i32 g_unk0094d494 = -4;
NUTIME_ g_unk009d5d0c = {0};

i32 GetUnk0094d494() { return g_unk0094d494; }

int Unk00532820(void) { return -3; }

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct Unk_005329a0 {
  i32 FUN_005329a0();
  char pad[0x475];
  u8 a;
  u8 b;
};

struct Unk_00532960_s {
  u8 unk_00[0x434];
  i32 value; // 0x434
  i32 Get();
};

i32 Unk_00532960_s::Get() { return value; }

struct Unk_00532990_s {
  u8 unk_00[0x464];
  u8 value; // 0x464
  u8 Get();
};

struct Unk_00532970_s {
  u8 unk_00[0x456];
  u8 a; // 0x456
  u8 b; // 0x457
  i32 Get();
};

i32 Unk_00532970_s::Get() {
  if (b && a)
    return 1;
  return 0;
}

u8 Unk_00532990_s::Get() { return value; }

i32 Unk_005329a0::FUN_005329a0() {
  if (b && a)
    return 1;
  return 0;
}

struct Unk532a70Option {
  u32 type;
  const char *name;
  const char *value;
  u32 pad0c[7];
  const char *dep_name;
  u32 dep_a;
  u32 dep_b;
  u32 tail;
};
extern "C" void oaInitOption(Unk532a70Option *option);
extern "C" void oaAddOption(const Unk532a70Option *option);

struct Unk_005329c0_s {
  u8 unk_00[0x47c];
  u8 value; // 0x47c
  u8 Get();
};

u8 Unk_005329c0_s::Get() { return value; }

struct Unk_005329d0_s {
  u8 unk_00[0x434];
  i32 value; // 0x434
  void Set(i32 v);
};

void Unk_005329d0_s::Set(i32 v) { value = v; }

struct Unk_005329e0_s {
  u8 unk_00[0x476];
  u8 value; // 0x476
  void Set(u8 v);
};

void Unk_005329e0_s::Set(u8 v) { value = v; }

struct Unk_005329f0_s {
  u8 unk_00[0x47c];
  u8 value; // 0x47c
  void Set(u8 v);
};

void Unk_005329f0_s::Set(u8 v) { value = v; }

struct Unk_00532a00_s {
  u8 unk_00[0x48c];
  i32 value; // 0x48c
  void Set(i32 v);
};

void Unk_00532a00_s::Set(i32 v) { value = v; }
struct nutime_s;
void NuTimeGet(nutime_s *t);
void NuTimeSub(nutime_s *t, nutime_s *a, nutime_s *b);
f32 NuTimeSeconds(nutime_s *t);
extern i32 g_unk0094b0cc;
extern "C" void oaStartBenchmark();
extern "C" void oaEndBenchmark();

void FUN_00532a10() {
  NuTimeGet((nutime_s *)&g_unk009d5d0c);
  oaStartBenchmark();
}

void FUN_00532a30() {
  oaEndBenchmark();
  g_unk0094b0cc = 0;
}

f32 FUN_00532a40() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet((nutime_s *)&now);
  NuTimeSub((nutime_s *)&diff, (nutime_s *)&now, (nutime_s *)&g_unk009d5d0c);
  return NuTimeSeconds((nutime_s *)&diff);
}

void FUN_00532a70(void) {
  Unk532a70Option opt;
  oaInitOption(&opt);
  opt.name = "Resolution";
  opt.type = 4;
  opt.value = "800x600";
  oaAddOption(&opt);
  opt.value = "1024x768";
  oaAddOption(&opt);
  opt.value = "1280x1024";
  oaAddOption(&opt);
  opt.value = "1600x1200";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "VSync";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Widescreen";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "HiresTextures";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EnhancedGraphics";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "FSAA";
  opt.type = 4;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  opt.value = "OFF";
  oaAddOption(&opt);
  opt.value = "2x";
  oaAddOption(&opt);
  opt.value = "4x";
  oaAddOption(&opt);
  opt.value = "8x";
  oaAddOption(&opt);
  opt.value = "16x";
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "EdgeAA";
  opt.type = 5;
  opt.dep_name = "EnhancedGraphics";
  opt.dep_a = 1;
  opt.dep_b = 0;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Shadows";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "Bloom";
  opt.type = 5;
  oaAddOption(&opt);
  oaInitOption(&opt);
  opt.name = "DoF";
  opt.type = 5;
  oaAddOption(&opt);
}

extern "C" void oaAddOptionValue(const char *name, i32 type, const void *value);

void FUN_00532c90(void) {
  union {
    const char *s;
    u32 v;
    u32 pad[2];
  } val;
  if (g_PCSettings.screen_width == 800) {
    if (g_PCSettings.screen_height == 600) {
      val.s = "800x600";
      goto add_resolution;
    }
  } else if (g_PCSettings.screen_width != 0x400) {
    if (g_PCSettings.screen_width == 0x500) {
      if (g_PCSettings.screen_height == 0x400) {
        val.s = "1280x1024";
        goto add_resolution;
      }
    } else if (g_PCSettings.screen_width == 0x640) {
      val.s = "1600x1200";
      if (g_PCSettings.screen_height == 0x4b0) {
        goto add_resolution;
      }
    }
  }
  val.s = "1024x768";
add_resolution:
  oaAddOptionValue("Resolution", 4, &val);
  val.v = g_PCSettings.vertical_sync != 0;
  oaAddOptionValue("VSync", 5, &val);
  val.v = g_PCSettings.widescreen != 0;
  oaAddOptionValue("Widescreen", 5, &val);
  val.v = g_PCSettings.texture_quality == 1;
  oaAddOptionValue("HiresTextures", 5, &val);
  val.v = g_PCSettings.use_hires != 0;
  oaAddOptionValue("EnhancedGraphics", 5, &val);
  if (g_PCSettings.fsaa == 0) {
    val.s = "OFF";
  } else if (g_PCSettings.fsaa == 1) {
    val.s = "2x";
  } else if (g_PCSettings.fsaa == 2) {
    val.s = "4x";
  } else if (g_PCSettings.fsaa == 3) {
    val.s = "8x";
  } else if (g_PCSettings.fsaa == 4) {
    val.s = "16x";
  }
  oaAddOptionValue("FSAA", 4, &val);
  val.v = (u8)((g_PCSettings.edge_aaenabled == 0 || g_PCSettings.f475 == 0)
                   ? 0
                   : 1) != 0;
  oaAddOptionValue("EdgeAA", 5, &val);
  val.v = g_PCSettings.shadows_enabled != 0;
  oaAddOptionValue("Shadows", 5, &val);
  val.v = (u8)((g_PCSettings.bloom_enabled == 0 || g_PCSettings.f456 == 0)
                   ? 0
                   : 1) != 0;
  oaAddOptionValue("Bloom", 5, &val);
  val.v =
      (u8)((g_PCSettings.dof_enabled == 0 || g_PCSettings.f459 == 0) ? 0 : 1) !=
      0;
  oaAddOptionValue("DoF", 5, &val);
}

struct Unk532ec0Option {
  u32 type;
  const char *name;
  union {
    const char *s;
    i32 i;
  } value;
};
struct Unk532ec0Message {
  i32 type;
  const char *text;
};
struct CD3DCore {
  void SetNextDisplayMode(u32 width, u32 height, u32 depth);
  i32 HaveVideoChangesPending();
  void BuildDeviceFromResolution(i32 flag);
};
extern "C" const Unk532ec0Option *oaGetNextOption();
extern "C" void oaInitMessage(Unk532ec0Message *message);
extern "C" i32 oaSendSignal(i32 signal, Unk532ec0Message *message);
extern "C" void PcQuitToWindows(void);
struct CD3DCoreGrab;
extern CD3DCoreGrab g_d3dCoreGrab;

namespace OpenAutomate {
void SetOptions() {
  const Unk532ec0Option *opt;
  while ((opt = oaGetNextOption()) != 0) {
    if (NuStrICmp(opt->name, "Resolution") == 0) {
      if (NuStrICmp(opt->value.s, "800x600") == 0) {
        (*(CD3DCore *)&g_d3dCoreGrab)
            .SetNextDisplayMode(800, 600, g_PCSettings.screen_refresh_rate);
      } else if (NuStrICmp(opt->value.s, "1024x768") == 0) {
        (*(CD3DCore *)&g_d3dCoreGrab)
            .SetNextDisplayMode(1024, 768, g_PCSettings.screen_refresh_rate);
      } else if (NuStrICmp(opt->value.s, "1280x1024") == 0) {
        (*(CD3DCore *)&g_d3dCoreGrab)
            .SetNextDisplayMode(1280, 1024, g_PCSettings.screen_refresh_rate);
      } else if (NuStrICmp(opt->value.s, "1600x1200") == 0) {
        (*(CD3DCore *)&g_d3dCoreGrab)
            .SetNextDisplayMode(1600, 1200, g_PCSettings.screen_refresh_rate);
      } else {
        (*(CD3DCore *)&g_d3dCoreGrab)
            .SetNextDisplayMode(1024, 768, g_PCSettings.screen_refresh_rate);
      }
    } else if (NuStrICmp(opt->name, "VSync") == 0) {
      g_d3dCoreGrab.next_vsync = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Widescreen") == 0) {
      g_PCSettings.SetV(opt->value.i == 1);
      g_PCSettings.FUN_00524310();
      i32 t = g_PCSettings.widescreen;
      if (t == 3) {
        t = g_d3dCoreGrab.aspect_mode2;
      }
      nuapi.video_aspect = t;
    } else if (NuStrICmp(opt->name, "HiresTextures") == 0) {
      g_PCSettings.texture_quality = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "EnhancedGraphics") == 0) {
      g_PCSettings.use_hires_pending = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "FSAA") == 0) {
      if (NuStrICmp(opt->value.s, "OFF") == 0) {
        g_d3dCoreGrab.next_multisample = 0;
      } else if (NuStrICmp(opt->value.s, "2x") == 0) {
        g_d3dCoreGrab.next_multisample = 1;
      } else if (NuStrICmp(opt->value.s, "4x") == 0) {
        g_d3dCoreGrab.next_multisample = 2;
      } else if (NuStrICmp(opt->value.s, "8x") == 0) {
        g_d3dCoreGrab.next_multisample = 3;
      } else {
        g_d3dCoreGrab.next_multisample =
            NuStrICmp(opt->value.s, "16x") == 0 ? 4 : 0;
      }
    } else if (NuStrICmp(opt->name, "EdgeAA") == 0) {
      g_PCSettings.edge_aaenabled = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Shadows") == 0) {
      g_PCSettings.shadows_enabled = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "Bloom") == 0) {
      g_PCSettings.bloom_enabled = opt->value.i == 1;
    } else if (NuStrICmp(opt->name, "DoF") == 0) {
      g_PCSettings.dof_enabled = opt->value.i == 1;
    }
  }
  if ((char)(*(CD3DCore *)&g_d3dCoreGrab).HaveVideoChangesPending()) {
    Unk532ec0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Rebuilding D3D device due to options changes!";
    oaSendSignal(1, &msg);
    (*(CD3DCore *)&g_d3dCoreGrab).BuildDeviceFromResolution(0);
  }
  if (g_PCSettings.use_hires_pending == g_PCSettings.use_hires) {
    return;
  }
  {
    Unk532ec0Message msg;
    oaInitMessage(&msg);
    msg.type = 2;
    msg.text = "Need to restart the game for some of the changes (probably "
               "hires/lowres assets switch) to take effect.";
    oaSendSignal(1, &msg);
    oaSendSignal(0xf, 0);
  }
  PcQuitToWindows();
}
} // namespace OpenAutomate

extern "C" void oaDisplayFrame(double t);
extern "C" void oaAddBenchmark(const char *name);

void FUN_00533290() { oaAddBenchmark("Test1"); }

void FUN_005332a0(const char *name) {
  g_unk0094b0cc = NuStrICmp(name, "Test1") == 0;
}

void FUN_005332c0() {
  NuTimeGet((nutime_s *)&g_unk009d5d0c);
  oaStartBenchmark();
}

void FUN_005332e0() {
  oaEndBenchmark();
  g_unk0094b0cc = 0;
}

f32 FUN_005332f0() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet((nutime_s *)&now);
  NuTimeSub((nutime_s *)&diff, (nutime_s *)&now, (nutime_s *)&g_unk009d5d0c);
  return NuTimeSeconds((nutime_s *)&diff);
}

// The command loop's buffer.
struct oaCommand {
  i32 type;
  const char *name;
};
extern "C" int oaGetNextCommand(struct oaCommand *command);
extern u8 g_unk0094b0c8;

namespace OpenAutomate {
void RunCommandLoop() {
  if (g_unk0094b0c8) {
    for (;;) {
      oaCommand command;
      switch (oaGetNextCommand(&command)) {
      case 0:
        PcQuitToWindows();
        break;
      case 2:
        FUN_00532a70();
        break;
      case 3:
        FUN_00532c90();
        break;
      case 4:
        SetOptions();
        break;
      case 5:
        oaAddBenchmark("Test1");
        break;
      case 1: {
        Unk532ec0Message message;
        oaInitMessage(&message);
        message.type = 1;
        message.text =
            "The OA_CMD_RUN is only partially supported. You'll be able to run "
            "the game normally,but when you quit the game will actually exit "
            "(instead of returning the OA message loop).This is because I "
            "can't "
            "guarantee a complete cleanup of the app's resources without "
            "quitting.";
        oaSendSignal(1, &message);
        return;
      }
      case 6:
        g_unk0094b0cc = NuStrICmp(command.name, "Test1") == 0;
        return;
      }
    }
  }
}
} // namespace OpenAutomate

void FUN_005333e0() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet((nutime_s *)&now);
  NuTimeSub((nutime_s *)&diff, (nutime_s *)&now, (nutime_s *)&g_unk009d5d0c);
  oaDisplayFrame(NuTimeSeconds((nutime_s *)&diff));
}

void Unk_00533420(void) { OpenAutomate::RunCommandLoop(); }

void FUN_00533430() {
  NUTIME_ now;
  NUTIME_ diff;
  NuTimeGet((nutime_s *)&now);
  NuTimeSub((nutime_s *)&diff, (nutime_s *)&now, (nutime_s *)&g_unk009d5d0c);
  oaDisplayFrame(NuTimeSeconds((nutime_s *)&diff));
}
