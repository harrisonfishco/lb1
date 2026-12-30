// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp,
// after NuPostFilter::copy/blur7x7): NuDeferredFilter (RTTI vtable 0x89835c),
// the PC NuDeferredFilterGen.

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../numath/nuvec4_state.h"
#include "nucamera.h"
#include "nurndrlibscene.h"

#include "pc/nupostfilter_pc_unk.h"
#include "pc/pcdevice_pc_unk.h"

extern nushaderprogram_s *blurSM1Program;

extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model

#include <stdarg.h>
#include <stddef.h>
#include <vector>

i32 NuRndrSwapScreen(i32 mode);

#include "../numath/numtx.h"
#include "pc/pc_types.h"

#include "pc/cd3dcore_pc_unk.h"

struct Unk_VtObj;

extern f32 g_unk009a2344;
extern NURNDRLIBSCENE g_unk029e3dc0[16];
extern i32 g_unk029df988;
extern f32 g_unk029de408[4];
extern i32 g_dwa_limit;
extern i32 g_dwa_count;
extern u8 g_unk029dcc12;
extern i32 g_unk029dcc24;
extern GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;
extern i32 g_unk029dcc2c;
extern i32 g_unk029d1040;
extern void *g_unk029d106c;
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;
extern i32 nuspecial_vertex_noffsets;
extern u32 nuspecial_vertex_offsets;
extern D3DVIEWPORT9 g_nutex_viewport;
extern NuStaticPool<EffectNativeTex, 16> g_Unk029dd080;
extern void (*g_unk029dcd08)(void);
extern i32 g_unk029dcac4;
extern i32 g_unk029ee87c;
struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern char g_unk00b05ffc[];

void FUN_00733f50(void);
void FUN_007216d0(void);
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
i32 FUN_00531520(Unk_VtObj *o);
extern "C" void NuVpSubmit(const void *viewport);
NUMTX *NuCameraGetViewportMtx(void);
NUMTX *NuCameraGetScissorMtx(void);
struct ShaderPair;
void NuShaderManagerBindShader(ShaderPair *s);
struct nunativetex_s;
nunativetex_s *NuTextureGetDimensions(i32 tex_id);

// The vector members VC8 instantiates for the two caches.
// The std templates the two caches' code instantiates.
