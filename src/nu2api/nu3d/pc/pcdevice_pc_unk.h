#pragma once

// The PCDevice layer's wrappers over IDirect3DDevice9.

#include "../../nucore/common.h"

extern "C" {
void PCDeviceClear(u32 count, const void *rectangles, u32 flags, u32 colour,
                   f32 depth, u32 stencil);
void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format,
                                i32 multisample, u32 quality, i32 discard,
                                void **surface, void *shared_handle);
void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format, i32 pool,
                               void **resource, void *shared_handle);
void PCDeviceCreatePixelShader(const u32 *function, void **shader);
void PCDeviceCreateTexture(u32 width, u32 height, u32 levels, u32 usage,
                           i32 format, i32 pool, void **texture);
void PCDeviceCreateTextureFromMemoryEx(const void *data, u32 size, u32 width,
                                       u32 height, u32 levels, u32 usage,
                                       i32 format, i32 pool, u32 filter,
                                       u32 mip_filter, u32 colour_key,
                                       void *information, void *palette,
                                       void **resource);
void PCDeviceCreateVertexBuffer(u32 size, u32 usage, u32 vertex_format,
                                i32 pool, void **resource);
void PCDeviceCreateVertexDeclaration(const void *elements, void **decl);
void PCDeviceCreateVertexShader(const u32 *function, void **shader);
void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex, u32 minimum_vertex,
                                  u32 vertex_count, u32 start_index,
                                  u32 primitive_count);
void PCDeviceDrawPrimitive(i32 type, u32 start, u32 count);
void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count, const void *vertices,
                               u32 stride);
void PCDeviceLoadFileLockedUnk(const char *path, void *out);
void PCDeviceLoadFileUnk(const char *path, void *out);
void PCDeviceReleaseTexture(void *texture);
void PCDeviceResetSamplerDefaults(void);
void PCDeviceSetGammaRamp(const void *ramp);
void PCDeviceSetIndices(void *indices);
void PCDeviceSetPixelShader(void *shader);
void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data, u32 count);
void PCDeviceSetRenderState(i32 state, u32 value);
void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset, u32 stride);
void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting);
void PCDeviceSetTexture(u32 stage, void *texture);
void PCDeviceSetTextureStageState(u32 stage, u32 type, u32 value);
void PCDeviceSetTransform(i32 state, const void *matrix);
void PCDeviceSetVertexDeclaration(void *decl);
void PCDeviceSetVertexShader(void *shader);
void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data, u32 count);
void PCDeviceSetWorldIdentity(void);
void PCDeviceStretchRect(void *src, const void *src_rect, void *dst,
                         const void *dst_rect, i32 filter);
void PCDeviceUnk005313d0(u32 a, u32 b, u32 c);
}
