// gameapi/lightningmanager_unk.h: LightningManager, the lightning of a level:
// the strikes, their specials and the flash over the screen.
// WORLDINFO_s.lightning.

#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct numtl_s;

// A strike at a frame of the cutscene.
struct LIGHTNINGCUTSTRIKE {
  u8 on; // 0x00
  u8 pad1[3];
  i32 frame;       // 0x04
  nuhspecial_s sp; // 0x08
  u8 pad14[4];
};

struct LightningManager {
  u8 strikes; // 0x00, left
  union {
    u8 flags; // 0x01
    struct {
      u8 b0 : 1;
      u8 b1 : 1;
      u8 b2 : 1;
      u8 b3 : 1;
      u8 b4 : 1; // strikes by itself
      u8 b5 : 1;
      u8 b6 : 2;
    };
    u8 low2 : 2;
  };
  i8 special_count;                   // 0x02
  i8 cut_strike_count;                // 0x03
  nuhspecial_s *special;              // 0x04, the one shown
  nuhspecial_s specials[16];          // 0x08
  LIGHTNINGCUTSTRIKE cut_strikes[32]; // 0xc8
  f32 flash_time;                     // 0x3c8, left
  f32 flash_duration;                 // 0x3cc
  f32 hold_time;                      // 0x3d0, left
  f32 hold_duration;                  // 0x3d4
  f32 wait_time;                      // 0x3d8, until the next by itself
  numtl_s *mtl_a;                     // 0x3dc
  numtl_s *mtl_b;                     // 0x3e0

  LightningManager();
  void Init();
  static void Lightning_Configure(struct WORLDINFO_s *world, char *buffer);
  int Add(void *frame, nuhspecial_s *sp);
  int AddId(void *frame);
  void AddHidden(struct WORLDINFO_s *world, char *name);
  void Reset();
  void Start(LIGHTNINGCUTSTRIKE *strike);
  nuhspecial_s *Pick();
  void Strike(i32 hold, i32 bit);
  void Set(i32 unused, i32 randomise, i32 flag);
  void SetAutomatic(i32 on);
  i32 IsIdle();
  void Trigger();
  void UpdateAutomatic();
  void Update();
  void Render();
  void Destroy();
  void DestroyMtls();
};
