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

// GLOBAL: LEGOBATMAN 0x029dcbf8
extern nushaderprogram_s *blurSM1Program;

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model

#include <stdarg.h>
#include <stddef.h>
#include <vector>

i32 NuRndrSwapScreen(i32 mode);

#include "../numath/numtx.h"
#include "pc/pc_types.h"

#include "pc/cd3dcore_pc_unk.h"

struct Unk_VtObj;

// GLOBAL: LEGOBATMAN 0x009a2344
extern f32 g_unk009a2344;
// GLOBAL: LEGOBATMAN 0x029e3dc0
extern NURNDRLIBSCENE g_unk029e3dc0[16];
// GLOBAL: LEGOBATMAN 0x029df988
extern i32 g_unk029df988;
// GLOBAL: LEGOBATMAN 0x029de408
extern f32 g_unk029de408[4];
// GLOBAL: LEGOBATMAN 0x009a1970
extern i32 g_dwa_limit;
// GLOBAL: LEGOBATMAN 0x009a1974
extern i32 g_dwa_count;
// GLOBAL: LEGOBATMAN 0x029dcc12
extern u8 g_unk029dcc12;
// GLOBAL: LEGOBATMAN 0x029dcc24
extern i32 g_unk029dcc24;
// GLOBAL: LEGOBATMAN 0x029dcc28
extern GRAPHICS_RENDER_TEXTURE *g_unk029dcc28;
// GLOBAL: LEGOBATMAN 0x029dcc2c
extern i32 g_unk029dcc2c;
// GLOBAL: LEGOBATMAN 0x029d1040
extern i32 g_unk029d1040;
// GLOBAL: LEGOBATMAN 0x029d106c
extern void *g_unk029d106c;
// GLOBAL: LEGOBATMAN 0x029dcbec
extern void *g_nutex_029dcbec;
// GLOBAL: LEGOBATMAN 0x029dcbf0
extern void *g_nutex_029dcbf0;
// GLOBAL: LEGOBATMAN 0x029f3f14
extern i32 nuspecial_vertex_noffsets;
// GLOBAL: LEGOBATMAN 0x029f3f18
extern u32 nuspecial_vertex_offsets;
// GLOBAL: LEGOBATMAN 0x00b0ba90
extern D3DVIEWPORT9 g_nutex_viewport;
// GLOBAL: LEGOBATMAN 0x029dd080
extern NuStaticPool<EffectNativeTex, 16> g_Unk029dd080;
// GLOBAL: LEGOBATMAN 0x029dcd08
extern void (*g_unk029dcd08)(void);
// GLOBAL: LEGOBATMAN 0x029dcac4
extern i32 g_unk029dcac4;
// GLOBAL: LEGOBATMAN 0x029ee87c
extern i32 g_unk029ee87c;
struct DLVertexGroupCursor;
// GLOBAL: LEGOBATMAN 0x029f3d18
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
// GLOBAL: LEGOBATMAN 0x00b05ffc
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
// SYNTHETIC: LEGOBATMAN 0x006fb4a0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::begin
// SYNTHETIC: LEGOBATMAN 0x006fb4d0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::end
// SYNTHETIC: LEGOBATMAN 0x006fb500 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::begin
// SYNTHETIC: LEGOBATMAN 0x006fb530 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::end
// SYNTHETIC: LEGOBATMAN 0x006fb560 stdext::unchecked_uninitialized_fill_n<struct POST_VERTEX_SHADER_CACHE_ENTRY *, unsigned int, struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb590 stdext::unchecked_uninitialized_fill_n<struct POST_PIXEL_SHADER_CACHE_ENTRY *, unsigned int, struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb5c0 std::_Destroy_range<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>(struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY> &)
// SYNTHETIC: LEGOBATMAN 0x006fb5d0 stdext::_Unchecked_move_backward<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006fb610 std::_Destroy_range<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>(struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY> &)
// SYNTHETIC: LEGOBATMAN 0x006fb620 stdext::_Unchecked_move_backward<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006fb660 std::_Uninit_move<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>, struct std::_Undefined_move_tag>
// SYNTHETIC: LEGOBATMAN 0x006fb680 std::_Uninit_move<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>, struct std::_Undefined_move_tag>
// SYNTHETIC: LEGOBATMAN 0x006fb6a0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Ufill
// SYNTHETIC: LEGOBATMAN 0x006fb6e0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Ufill
// SYNTHETIC: LEGOBATMAN 0x006fb720 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Destroy
// SYNTHETIC: LEGOBATMAN 0x006fb730 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Destroy
// SYNTHETIC: LEGOBATMAN 0x006fb740 stdext::_Unchecked_uninitialized_move<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb770 stdext::_Unchecked_uninitialized_move<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb7a0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Tidy
// SYNTHETIC: LEGOBATMAN 0x006fb7d0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Tidy
// SYNTHETIC: LEGOBATMAN 0x006fb800 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Umove<struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006fb830 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Umove<struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006fb860 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::~vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb890 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::~vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fb8c0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Xlen
// SYNTHETIC: LEGOBATMAN 0x006fb940 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Xlen
// SYNTHETIC: LEGOBATMAN 0x006fb9c0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Buy
// SYNTHETIC: LEGOBATMAN 0x006fba10 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Buy
// SYNTHETIC: LEGOBATMAN 0x006fba60 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Insert_n
// SYNTHETIC: LEGOBATMAN 0x006fbcc0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Insert_n
// SYNTHETIC: LEGOBATMAN 0x006fbf20 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fbf30 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fbf40 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::insert
// SYNTHETIC: LEGOBATMAN 0x006fbfd0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::insert
// SYNTHETIC: LEGOBATMAN 0x006fc060 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::push_back
// SYNTHETIC: LEGOBATMAN 0x006fc0f0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::push_back
// The std templates the two caches' code instantiates.
// SYNTHETIC: LEGOBATMAN 0x006f6cb0 std::_Uninit_copy<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f6ce0 std::_Uninit_copy<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa470 std::fill<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006fa4a0 std::fill<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006fa4d0 std::_Uninit_fill_n<struct POST_VERTEX_SHADER_CACHE_ENTRY *, unsigned int, struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa500 std::_Uninit_fill_n<struct POST_PIXEL_SHADER_CACHE_ENTRY *, unsigned int, struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa5d0 stdext::unchecked_uninitialized_copy<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa600 stdext::unchecked_uninitialized_copy<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f2fc0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::capacity
// SYNTHETIC: LEGOBATMAN 0x006f2fe0 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::size
// SYNTHETIC: LEGOBATMAN 0x006f3000 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>(void)
// SYNTHETIC: LEGOBATMAN 0x006f3010 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::capacity
// SYNTHETIC: LEGOBATMAN 0x006f3030 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::size
// SYNTHETIC: LEGOBATMAN 0x006f3050 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>(void)
// SYNTHETIC: LEGOBATMAN 0x006f3060 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator*
// SYNTHETIC: LEGOBATMAN 0x006f3090 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator==
// SYNTHETIC: LEGOBATMAN 0x006f30c0 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator*
// SYNTHETIC: LEGOBATMAN 0x006f30f0 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator==
// SYNTHETIC: LEGOBATMAN 0x006f3120 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>(class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY> const &)
// SYNTHETIC: LEGOBATMAN 0x006f3130 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::deallocate
// SYNTHETIC: LEGOBATMAN 0x006f3140 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>(class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY> const &)
// SYNTHETIC: LEGOBATMAN 0x006f3150 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::deallocate
// SYNTHETIC: LEGOBATMAN 0x006f3160 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator++
// SYNTHETIC: LEGOBATMAN 0x006f3190 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator++
// SYNTHETIC: LEGOBATMAN 0x006f31c0 std::_Ranit<struct POST_VERTEX_SHADER_CACHE_ENTRY, int, struct POST_VERTEX_SHADER_CACHE_ENTRY const *, struct POST_VERTEX_SHADER_CACHE_ENTRY const &>::_Ranit<struct POST_VERTEX_SHADER_CACHE_ENTRY, int, struct POST_VERTEX_SHADER_CACHE_ENTRY const *, struct POST_VERTEX_SHADER_CACHE_ENTRY const &>
// SYNTHETIC: LEGOBATMAN 0x006f31d0 std::_Ranit<struct POST_PIXEL_SHADER_CACHE_ENTRY, int, struct POST_PIXEL_SHADER_CACHE_ENTRY const *, struct POST_PIXEL_SHADER_CACHE_ENTRY const &>::_Ranit<struct POST_PIXEL_SHADER_CACHE_ENTRY, int, struct POST_PIXEL_SHADER_CACHE_ENTRY const *, struct POST_PIXEL_SHADER_CACHE_ENTRY const &>
// SYNTHETIC: LEGOBATMAN 0x006f31e0 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::max_size
// SYNTHETIC: LEGOBATMAN 0x006f31f0 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::max_size
// SYNTHETIC: LEGOBATMAN 0x006f3200 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator-
// SYNTHETIC: LEGOBATMAN 0x006f3230 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator-
// SYNTHETIC: LEGOBATMAN 0x006f3260 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator+=
// SYNTHETIC: LEGOBATMAN 0x006f32a0 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator+=
// SYNTHETIC: LEGOBATMAN 0x006f32e0 NuStaticPool<struct EffectNativeTex, 16>::NuStaticPool<struct EffectNativeTex, 16>
// SYNTHETIC: LEGOBATMAN 0x006f3300 NuStaticPool<struct EffectNativeTex, 16>::Contains
// SYNTHETIC: LEGOBATMAN 0x006f3330 NuStaticPool<struct POST_SHADER_PROGRAM, 64>::NuStaticPool<struct POST_SHADER_PROGRAM, 64>
// SYNTHETIC: LEGOBATMAN 0x006f3410 NuStaticPool<struct EffectNativeTex, 16>::SetOccupied
// SYNTHETIC: LEGOBATMAN 0x006f3440 std::_Ptr_cat<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f3450 std::_Ptr_cat<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f3460 std::_Fill<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f3490 std::_Iter_random<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f34a0 std::_Move_cat<struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f34b0 std::_Fill<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f34e0 std::_Iter_random<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f34f0 std::_Move_cat<struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f3500 NuStaticPool<struct EffectNativeTex, 16>::IsOccupied
// SYNTHETIC: LEGOBATMAN 0x006f3520 NuStaticPool<struct POST_SHADER_PROGRAM, 64>::IsOccupied
// SYNTHETIC: LEGOBATMAN 0x006f3540 NuStaticPool<struct POST_SHADER_PROGRAM, 64>::SetOccupied
// SYNTHETIC: LEGOBATMAN 0x006f3570 std::_Checked_base<struct POST_VERTEX_SHADER_CACHE_ENTRY *>(struct POST_VERTEX_SHADER_CACHE_ENTRY *&, struct std::_Unchanged_checked_iterator_base_type_tag)
// SYNTHETIC: LEGOBATMAN 0x006f3580 std::_Checked_base<struct POST_PIXEL_SHADER_CACHE_ENTRY *>(struct POST_PIXEL_SHADER_CACHE_ENTRY *&, struct std::_Unchanged_checked_iterator_base_type_tag)
// SYNTHETIC: LEGOBATMAN 0x006f3590 std::_Construct<struct POST_VERTEX_SHADER_CACHE_ENTRY, struct POST_VERTEX_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f35b0 std::_Destroy<struct POST_VERTEX_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f35c0 std::_Construct<struct POST_PIXEL_SHADER_CACHE_ENTRY, struct POST_PIXEL_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f35e0 std::_Destroy<struct POST_PIXEL_SHADER_CACHE_ENTRY>
// SYNTHETIC: LEGOBATMAN 0x006f35f0 std::_Copy_backward_opt<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct std::forward_iterator_tag>
// SYNTHETIC: LEGOBATMAN 0x006f3620 std::_Copy_backward_opt<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct std::forward_iterator_tag>
// SYNTHETIC: LEGOBATMAN 0x006f6730 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator*
// SYNTHETIC: LEGOBATMAN 0x006f6760 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator!=
// SYNTHETIC: LEGOBATMAN 0x006f6790 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator*
// SYNTHETIC: LEGOBATMAN 0x006f67c0 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator!=
// SYNTHETIC: LEGOBATMAN 0x006f67f0 std::_Vector_val<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Vector_val<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f6800 std::_Vector_val<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Vector_val<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f6810 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator++(void)
// SYNTHETIC: LEGOBATMAN 0x006f6840 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator++(void)
// SYNTHETIC: LEGOBATMAN 0x006f6870 std::vector<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::max_size
// SYNTHETIC: LEGOBATMAN 0x006f6880 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::allocate
// SYNTHETIC: LEGOBATMAN 0x006f68a0 std::vector<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::max_size
// SYNTHETIC: LEGOBATMAN 0x006f68b0 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::allocate
// SYNTHETIC: LEGOBATMAN 0x006f68d0 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator-
// SYNTHETIC: LEGOBATMAN 0x006f6900 std::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Vector_const_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f6940 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator-
// SYNTHETIC: LEGOBATMAN 0x006f6970 std::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Vector_const_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006f69b0 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator+=
// SYNTHETIC: LEGOBATMAN 0x006f69f0 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator+=
// SYNTHETIC: LEGOBATMAN 0x006f6a30 NuStaticPool<struct EffectNativeTex, 16>::Free
// SYNTHETIC: LEGOBATMAN 0x006f6a70 NuStaticPool<struct EffectNativeTex, 16>::Alloc
// SYNTHETIC: LEGOBATMAN 0x006f6b10 NuStaticPool<struct POST_SHADER_PROGRAM, 64>::Alloc
// SYNTHETIC: LEGOBATMAN 0x006f6bb0 std::_Checked_base<struct POST_VERTEX_SHADER_CACHE_ENTRY *>(struct POST_VERTEX_SHADER_CACHE_ENTRY *&)
// SYNTHETIC: LEGOBATMAN 0x006f6bc0 std::_Checked_base<struct POST_PIXEL_SHADER_CACHE_ENTRY *>(struct POST_PIXEL_SHADER_CACHE_ENTRY *&)
// SYNTHETIC: LEGOBATMAN 0x006f6bd0 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::construct
// SYNTHETIC: LEGOBATMAN 0x006f6bf0 std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>::destroy
// SYNTHETIC: LEGOBATMAN 0x006f6c00 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::construct
// SYNTHETIC: LEGOBATMAN 0x006f6c20 std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>::destroy
// SYNTHETIC: LEGOBATMAN 0x006f6c30 std::_Copy_backward_opt<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006f6c70 std::_Copy_backward_opt<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *>
// SYNTHETIC: LEGOBATMAN 0x006fa2d0 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator++(int)
// SYNTHETIC: LEGOBATMAN 0x006fa310 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator++(int)
// SYNTHETIC: LEGOBATMAN 0x006fa350 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa390 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>
// SYNTHETIC: LEGOBATMAN 0x006fa3d0 std::_Vector_iterator<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>::operator+
// SYNTHETIC: LEGOBATMAN 0x006fa410 std::_Vector_iterator<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>::operator+
// SYNTHETIC: LEGOBATMAN 0x006fa450 operator new<struct EffectNativeTex, 16>
// SYNTHETIC: LEGOBATMAN 0x006fa460 operator new<struct POST_SHADER_PROGRAM, 64>
// SYNTHETIC: LEGOBATMAN 0x006fa530 std::_Destroy_range<struct POST_VERTEX_SHADER_CACHE_ENTRY, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY>>(struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_VERTEX_SHADER_CACHE_ENTRY> &, struct std::_Nonscalar_ptr_iterator_tag)
// SYNTHETIC: LEGOBATMAN 0x006fa540 std::_Move_backward_opt<struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct POST_VERTEX_SHADER_CACHE_ENTRY *, struct std::random_access_iterator_tag, struct std::_Undefined_move_tag>
// SYNTHETIC: LEGOBATMAN 0x006fa580 std::_Destroy_range<struct POST_PIXEL_SHADER_CACHE_ENTRY, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY>>(struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, class std::allocator<struct POST_PIXEL_SHADER_CACHE_ENTRY> &, struct std::_Nonscalar_ptr_iterator_tag)
// SYNTHETIC: LEGOBATMAN 0x006fa590 std::_Move_backward_opt<struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct POST_PIXEL_SHADER_CACHE_ENTRY *, struct std::random_access_iterator_tag, struct std::_Undefined_move_tag>
