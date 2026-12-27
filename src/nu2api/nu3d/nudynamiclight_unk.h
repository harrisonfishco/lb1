#pragma once

// Its own header: declaring it in nu3d_types.h changes FUN_006f9060's code.
struct NuDynamicLight {
  unsigned int data[0x12f0 / 4];
  NuDynamicLight();  // 0x0073a5b0
  ~NuDynamicLight(); // 0x006fec50
  static void destroy(NuDynamicLight *light);
};
