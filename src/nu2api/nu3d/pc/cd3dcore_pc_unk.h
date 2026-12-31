#pragma once

#include "pc_types.h"

struct RtView;
struct D3DSurfaceHolder;
typedef enum _D3DTEXTUREFILTERTYPE D3DTEXTUREFILTERTYPE;

struct GRAPHICS_RENDER_TEXTURE;
struct CD3DCoreStretch2 {
  void FUN_0052d220(GRAPHICS_RENDER_TEXTURE *texture);
};
struct CD3DCoreStretch {
  void FUN_0052d300(GRAPHICS_RENDER_TEXTURE *texture);
};

// The methods of g_d3dCoreGrab's class; the data layout is CD3DCoreGrab.
class CD3DCore {
public:
  void FUN_0052b0c0(char flag);
  void FUN_0052b1a0();
  i32 FUN_0052baa0();
  i32 FUN_0052bac0();
  void FUN_0052bae0(char a, char b, i32 mode);
  void FUN_0052b1e0();
  void FUN_0052d020();
  void FUN_0052df20(u32 color);
  void FUN_0052dda0(char flag);
  void FUN_0052b130(char *target, D3DTEXTUREFILTERTYPE filter);
  void FUN_0052d110(RtView *rt, i32 index);
  void SetDepthSurfaceFrom(D3DSurfaceHolder *holder);
  i32 FUN_0052b000();
  void DrawGrid();
  void FUN_0052b2d0(char flag);
  void FUN_0052b3d0(char flag);
  void FUN_0052b450(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                    char flag);
};
