#pragma once

#include "pc_types.h"

struct RtView;
struct D3DSurfaceHolder;
typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;

struct GRAPHICS_RENDER_TEXTURE;
struct CD3DCoreStretch2 {
  void FUN_0052d240(GRAPHICS_RENDER_TEXTURE *texture);
};
struct CD3DCoreStretch {
  void FUN_0052d320(GRAPHICS_RENDER_TEXTURE *texture);
};

// The methods of g_d3dCoreGrab's class; the data layout is CD3DCoreGrab.
class CD3DCore {
public:
  void FUN_0052b0e0(char flag);
  void FUN_0052b1c0();
  i32 FUN_0052bac0();
  i32 FUN_0052bae0();
  void FUN_0052bb00(char a, char b, i32 mode);
  void FUN_0052b200();
  void FUN_0052d040();
  void FUN_0052df40(u32 color);
  void FUN_0052ddc0(char flag);
  void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
  void FUN_0052d130(RtView *rt, i32 index);
  void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
  i32 FUN_0052b020();
  void DrawGrid();
  void FUN_0052b2f0(char flag);
  void FUN_0052b3f0(char flag);
  void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                    char flag);
};
