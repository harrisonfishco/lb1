// batman/interactivedisplay_unk.h: InteractiveDisplay, the base class of the
// screens in a level: world map, shop computer, security camera, load screen
// (functions in unk_005c3640.cpp, inline virtuals in unk_004f6ca0.cpp; Mac:
// InteractiveDisplay.cpp; file name unproven).
#pragma once
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "dynamicmaterialmanager_unk.h"

struct IDMTL_s;
struct IDVEC2_s;
struct WORLDINFO_s;
struct nugscn_s;
struct numtl_s;

// Vtable 0x0085d75c.
class InteractiveDisplay {
public:
  InteractiveDisplay();

  virtual void InitializePerm(char *name, variptr_u *buf, variptr_u *end); // 0
  virtual void InitializeLevel(WORLDINFO_s *world);                        // 1
  virtual void ActivateLevel(WORLDINFO_s *world);                          // 2
  virtual void DumpLevel(WORLDINFO_s *world);                              // 3
  virtual i32 GetDoesLevelLoadRender() const;                              // 4
  virtual const char *GetClassNameA() const;                               // 5
  virtual i32 GetUsesStrobePattern() const;                                // 6
  virtual i32 GetUsesWhiteNoise() const;                                   // 7
  virtual i32 GetUsesInterlacePattern() const;                             // 8
  virtual i32 GetUsesOverlayTexture() const;                               // 9
  virtual void Update(f32 dt);                                             // 10
  virtual void Render();                                                   // 11
  virtual i32 ShouldUpdate() const;                                        // 12
  virtual i32 IsVisible() const;                                           // 13
  virtual i32 RenderWhenPaused() const;                                    // 14
  virtual i32 IsCameraTarget() const;                                      // 15
  virtual i32 IsInteractiveMode() const;                                   // 16
  virtual f32 GetDisplayAspectRatio() const;                               // 17
  virtual void LoadSettings(char *name);                                   // 18
  virtual f32 GetTextScaleMultiplier() const;                              // 19
  virtual void UpdateGameCamera(nuvec_s &pos, nuvec_s &target);            // 20
  virtual i32 IsCameraTransitioning() const;                               // 21

  // The colour scaled by the material's; a dynamic material's only with force.
  static u32 MakeColour32(u8 r, u8 g, u8 b, u8 a, numtl_s *mtl, i32 force) {
    i32 dyn = DynamicMaterialManager::IsDynamicMaterial(mtl);
    if (mtl != 0 && (!dyn || force != 0)) {
      r = (u8)(i32)(mtl->diffuse_r * (f32)r);
      g = (u8)(i32)(mtl->diffuse_g * (f32)g);
      b = (u8)(i32)(mtl->diffuse_b * (f32)b);
    }
    return ((u32)a << 24) | ((u32)b << 16) | ((u32)g << 8) | r;
  }
  static void *GetFirstSpecialMaterial(nugscn_s *scene, char *name);
  void RenderSquare(const VuVec &pos, f32 size, const u32 &colour, numtl_s *mtl,
                    f32 depth) const;
  i32 Unk005c3ed0(WORLDINFO_s *world);
  void UpdateWhiteNoise(f32 dt);
  void RenderWhiteNoise(f32 alpha) const;
  void UpdateInGameSurfaceData();
  void UpdateBackgroundAlpha(f32 dt);
  void *GetCharacterIconMaterial(WORLDINFO_s *world, i32 character,
                                 i32 alt) const;
  void Unk005c5e50(i32 slot, f32 x, f32 y, f32 depth, f32 h, i32 frame,
                   f32 alpha, f32 alpha2, i32 u0, i32 u1);
  i32 RenderText(char *str, f32 *pos, f32 lh, i32 p5, u8 p6, u8 p7, u8 p8,
                 u8 p9, u8 wrap, i32 nodraw);
  void Unk005c5070(f32 *c, f32 r, f32 width, i32 segs, void *mtl, u32 colour);
  void RenderSolidCircle(IDVEC2_s *c, f32 r, i32 segs, void *mtl, u32 colour);
  void Unk005c5660(f32 *pts, i32 count, i32 p3, f32 width, f32 p5, void *mtl,
                   u32 colour, i32 closed, i32 aspect, f32 *cap_a, f32 *cap_b);
  void Unk005c7400(f32 *a, f32 *b, f32 f, i32 c, void *d, f32 *e, f32 *g);
  void *GetFrameMaterial(WORLDINFO_s *world, i32 index) const;
  void Unk005c3f20(const VuVec &v);
  static const char *Unk005c3f50();
  char *Unk005c3f60();
  IDMTL_s *Unk005c3f70() const;
  char *Unk005c3f80();
  u8 Unk005c3f90() const;
  void RenderStrobePattern();
  void RenderInterlacePattern();
  void RenderOverlay();
  void RenderBackground(u8 r, u8 g, u8 b, numtl_s *mtl);
  void Unk005c47e0(IDVEC2_s *pos, IDVEC2_s *size, u32 colour, numtl_s *mtl,
                   f32 depth, i32 flag) const;
  void RenderRectangle(IDVEC2_s *pos, f32 w, f32 h, u32 *colour, numtl_s *mtl,
                       f32 depth) const;
  void Unk005c3fd0(void *a, void *b);
  void Unk005c40b0(f32 *out, f32 *in) const;
  void Unk005c4310(f32 *out, f32 x, f32 y, f32 z) const;
  void Unk005c4550(f32 *screen, f32 x, f32 y, f32 z) const;
  __declspec(noinline) void Unk005c45a0(f32 x, f32 y, f32 z) const;
  void FUN_00512eb0(f32 level, numtl_s *mtl); // levels_unk.cpp
  char *Unk004f7000();
  i32 Unk004f6d40() const;

  // Defined in credits_unk.cpp.
  // GLOBAL: LEGOBATMAN 0x009cf56c
  static i32 m_bForceAllVisible;

  // The 16-aligned members make VC8 start the fields at 0x10.
  char level_name[0x40];      // 0x010
  char transition_name[0x40]; // 0x050
  nuhspecial_s screen;        // 0x090
  f32 f9c;                    // 0x09c, length of vc0
  f32 fa0;                    // 0x0a0, length of v0d0
  u8 pad0a4[0xb0 - 0xa4];
  VuVec vb0;  // 0x0b0
  VuVec vc0;  // 0x0c0
  VuVec v0d0; // 0x0d0
  VuVec ve0;  // 0x0e0, vc0 x v0d0
  VuVec vf0;  // 0x0f0
  VuVec v100; // 0x100
  VuVec v110; // 0x110, camera - vb0
  VuMtx m120; // 0x120
  VuMtx m160; // 0x160
  f32 f1a0;   // 0x1a0, length of v1d0
  u8 pad1a4[0x1b0 - 0x1a4];
  VuVec v1b0;                 // 0x1b0
  VuVec v1c0;                 // 0x1c0
  VuVec v1d0;                 // 0x1d0
  VuVec v1e0;                 // 0x1e0, v1c0 x v1d0
  VuVec v1f0;                 // 0x1f0
  VuVec v200;                 // 0x200
  VuVec v210;                 // 0x210
  f32 f220;                   // 0x220
  i32 i224;                   // 0x224
  i32 i228;                   // 0x228
  f32 depth;                  // 0x22c
  i32 reverse_direction;      // 0x230
  f32 f234;                   // 0x234
  f32 f238;                   // 0x238, strobe phase
  char background_name[0x40]; // 0x23c
  char overlay_name[0x40];    // 0x27c
  IDMTL_s *background_mtl;    // 0x2bc
  IDMTL_s *overlay_mtl;       // 0x2c0
  IDMTL_s *interlace_mtl;     // 0x2c4
  IDMTL_s *strobe_mtl;        // 0x2c8
  IDMTL_s *white_noise_mtl;   // 0x2cc
  u16 noise[50];              // 0x2d0
  f32 f334;                   // 0x334
  f32 transition;             // 0x338
  i32 i33c;                   // 0x33c
};
