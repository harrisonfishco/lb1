// batman/shopmenu_unk.h: the icon menus of the Batcomputer's shop.

#pragma once

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;

// One strip of icons in the Batcomputer's shop.
struct SHOPMENU_s {
  void Init(WORLDINFO_s *world, i32 n, i32 value); // 0x511aa0
  void SetValue(i32 i, u32 value);                 // 0x511a70
  void Update(f32 dt);                             // 0x511b40
  void SetIndex(i32 idx, i32 update_ratio);        // 0x5149f0
  i32 GetSelected();                               // 0x514a50
  f32 GetRatio();                                  // 0x514a60
  f32 GetFade();                                   // 0x514a70
  void SetIcon(i32 index, void *icon) { icons[index] = icon; }
  void ResetScroll() {
    f1c = 1.0f;
    fade = 0.0f;
  }

  void **icons;     // 0x00
  i32 count;        // 0x04
  f32 fade;         // 0x08
  f32 fade_target;  // 0x0c
  f32 *sizes;       // 0x10, per icon
  f32 ratio_target; // 0x14
  f32 ratio;        // 0x18, where the strip is scrolled to
  f32 f1c;          // 0x1c
  i32 selected;     // 0x20
  i32 state;        // 0x24, 1/3: fade in, 2/4: fade out, 0: done
};

// Six values that seek random targets; the shop shows the icon of the largest.
struct SeekSixAt514880 {
  f32 cur[6]; // 0x00
  f32 tgt[6]; // 0x18
  i32 best;   // 0x30
  void Update(f32 dt);
};
