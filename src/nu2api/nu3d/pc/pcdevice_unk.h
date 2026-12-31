// The PC device calls and effect texture functions, with the types of their
// definitions (pc/nutex_pc.cpp, unk_006e8e90.cpp, unk_006f3b40.cpp).

#pragma once

#include "../../nucore/common.h"

struct IDirect3DVertexShader9;
struct IDirect3DPixelShader9;
struct nueffecttex_s;
struct GRAPHICS_RENDER_TEXTURE;
struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct PCEffectTexView;
struct Unk006f4a50Tex;
struct Unk006f48f0Arg;

extern "C" void PCDeviceCreateVertexDeclaration(const void *elements,
                                                void **out);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);

extern "C" nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                              i32 format, i32 usage);
void NuEffectTexDestroy(nueffecttex_s *tex);
i32 NuEffectTexGetLevels(nueffecttex_s *tex);
i32 PCGraphicsEffectTextureWidth(GRAPHICS_RENDER_TEXTURE *texture);
i32 PCGraphicsEffectTextureHeight(GRAPHICS_RENDER_TEXTURE *texture);
extern "C" void PCGraphicsEffectTextureDimensions(void *info, void *tex, i32 *a,
                                                  i32 *b);
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *tex, u32 low,
                                          u32 high); // NuEffectTexSetLODs
void PCGraphicsEffectTextureSetSamplerExtra(
    nueffecttex_s *tex, i32 value); // NuEffectTexSetBorderColour
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *tex, i32 first,
                                            i32 second, i32 third);
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *tex, i32 first,
                                          i32 second);
u32 *PCGraphicsEffectTextureSampler(UnkGraphicsRenderTexture *texture);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);

void FUN_006e8470();
void FUN_006e8480();
void FUN_006e8490(char flag);
void FUN_006e84b0(i32 a, f32 x, f32 y, f32 z, f32 w, bool b);
void FUN_006ea530(char flag);
bool FUN_006f48f0(Unk006f48f0Arg *arg, void *b, void *c, bool d);
void FUN_006f49b0(i32 mode);
void FUN_006f4a50(Unk006f4a50Tex *color, Unk006f4a50Tex *depth, u32 level);

// The shaders last set.
extern void *g_nutex_029dbbec;
extern void *g_nutex_029dbbf0;

extern i32 PCDeviceHardwareVertexProcessingPC;
extern i32 PCDeviceSamplerInvalidation[][2];
