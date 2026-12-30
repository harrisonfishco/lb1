// Where the messages of nuerror.cpp go on the PC: the console window.

#include "../../../batman/windowoptions_unk.h"
#include "../../nu2api_types.h"
#include "../../numath/nuinline_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

extern CNuConsole g_nuConsole;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
i32 PC_WINDOW_OPTIONS::GetDeviceWidth() { return device_width; }

void NuErrorPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

void NuSevereWarningPrint(char *msg) { g_nuConsole.SendError("%s", msg); }

void NuWarningPrint(char *msg) { g_nuConsole.SendWarning("%s", msg); }

void NuDebugMsgPrint(char *msg) { g_nuConsole.SendDebugText("%s", msg); }
