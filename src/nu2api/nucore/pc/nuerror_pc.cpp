// Where the messages of nuerror.cpp go on the PC: the console window.

#include "../../../batman/windowoptions_unk.h"
#include "../../nu2api_types.h"
#include "../../numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x006e25f0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern CNuConsole g_nuConsole;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x006e2610
i32 PC_WINDOW_OPTIONS::GetDeviceWidth() { return device_width; }

// FUNCTION: LEGOBATMAN 0x006e2620
void NuErrorPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2640
void NuSevereWarningPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2660
void NuWarningPrint(char *msg) { g_nuConsole.SendWarning("%s", msg); }

// FUNCTION: LEGOBATMAN 0x006e2680
void NuDebugMsgPrint(char *msg) { g_nuConsole.SendDebugText("%s", msg); }
