// The engine's PC files of nu3d, compiled as one unit as in the original
// (0x6e40d0..0x6fcc50). File name from saga-pc. The files are in address order.

#include "../nucore/nustub.h"

// The header hooks. 40d0 is empty; the calls stay because nutex_pc.cpp passes
// it arguments. 40e0 keeps its calls through the store to its own local.
struct NuTexAnmProg;
// GLOBAL: LEGOBATMAN 0x029f1888
extern NuTexAnmProg *g_texAnmProg;
// FUNCTION: LEGOBATMAN 0x006e40d0
void Unk_006e40d0(...) {}

// FUNCTION: LEGOBATMAN 0x006e40e0
void Unk_006e40e0(...) {
  int length;
  int *out = &length;
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x006e40f0
void Unk_006e40f0(void) {}

// clang-format off: the order is the original's.
#include "pc/nutex_pc.cpp"
#include "unk_006e8ec0.cpp"
#include "pc/NuMovieGrab_PC.cpp"
#include "nurndrstat_android_unk.cpp"
#include "unk_006ef210.cpp"
// clang-format on

// FUNCTION: LEGOBATMAN 0x006f22c0
void PCVecMtxTransformClipBlocks(NUVEC4BLOCK *destination, NUVEC4BLOCK *source,
                                 NUMTX *matrix, i32 count, u32 *outcodes) {
  count = (count + 3) >> 2;
  if (count <= 0) {
    return;
  }
  __asm {
    push esi
    push edi
    push ebx
    push ecx
    push edx
    mov edi, destination
    mov esi, source
    mov ebx, outcodes
    mov ecx, matrix
    mov edx, count
    movaps xmm4, [ecx]
    movaps xmm5, [ecx + 0x10]
    movaps xmm6, [ecx + 0x20]
    movaps xmm7, [ecx + 0x30]
  next_block:
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x0
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x0
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x0
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0x55
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0x55
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0x55
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0x55
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm0, [esi]
    movaps xmm1, xmm4
    shufps xmm1, xmm1, 0xaa
    mulps xmm1, xmm0
    movaps xmm0, [esi + 0x10]
    movaps xmm2, xmm5
    shufps xmm2, xmm2, 0xaa
    mulps xmm2, xmm0
    movaps xmm0, [esi + 0x20]
    movaps xmm3, xmm6
    shufps xmm3, xmm3, 0xaa
    mulps xmm3, xmm0
    movaps xmm0, xmm7
    shufps xmm0, xmm0, 0xaa
    addps xmm0, xmm1
    addps xmm0, xmm2
    addps xmm0, xmm3
    movaps [edi], xmm0
    add edi, 0x10
    movaps xmm3, xmm0
    movss xmm1, global_camera.near_clip
    shufps xmm1, xmm1, 0x0
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask32
    movaps xmm2, xmm0
    movaps xmm0, xmm3
    cmpnleps xmm0, ClipFarLimits
    andps xmm0, ClipOutcodeMask16
    orps xmm2, xmm0
    movss xmm1, zx
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask1
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x30]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask2
    orps xmm2, xmm0
    movss xmm1, zy
    shufps xmm1, xmm1, 0x0
    mulps xmm1, xmm3
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpltps xmm0, xmm1
    andps xmm0, ClipOutcodeMask8
    orps xmm2, xmm0
    mulps xmm1, ClipOutcodeMinusOne
    movaps xmm0, [edi - 0x20]
    cmpnleps xmm0, xmm1
    andps xmm0, ClipOutcodeMask4
    orps xmm2, xmm0
    movaps [ebx], xmm2
    add ebx, 0x10
    add esi, 0x30
    dec edx
    jne next_block
    pop edx
    pop ecx
    pop ebx
    pop edi
    pop esi
  }
}

// clang-format off: the order is the original's.
#include "unk_006f3b70.cpp"
#include "unk_006fa8f0.cpp"
#include "unk_006fcad0.cpp"
// clang-format on
