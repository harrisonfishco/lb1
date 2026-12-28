#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct Unk50c100Sp {
  u32 d[3];
};

// The disco floor. One object: SlumsB_Init clears its 0x3e8 bytes at once, and
// a store into tile[] makes the original reload count and select.
struct DiscoFloor {
  void *area;                 // 0x000
  Unk50c100Sp dot_off[16];    // 0x004
  Unk50c100Sp dot_flash[16];  // 0x0c4
  Unk50c100Sp dot_select[16]; // 0x184
  Unk50c100Sp dot_finish[16]; // 0x244
  Unk50c100Sp dot_on[16];     // 0x304
  char tile[16];              // 0x3c4
  char count;                 // 0x3d4
  char state;                 // 0x3d5
  char select[2];             // 0x3d6
  f32 timer;                  // 0x3d8
  char lit;                   // 0x3dc
  void *message_3e0;          // 0x3e0
  void *message_3e4;          // 0x3e4
};

struct AIAREA_s;
struct GIZAIMESSAGE_s;
struct GIZOBSTACLE_s;
struct GIZTURRET_s;
struct Obj00507520Y;
struct TORPEDOPACKET_s;

struct Searchlight {
  GIZTURRET_s *turret;
  struct GIZOBSTACLE_s *obstacle;
  GIZAIMESSAGE_s *message;
  nuhspecial_s detect;
  AIAREA_s *area;
  Obj00507520Y *packet;
  u8 *target;
  u8 *rider;
};

// A searchlight turret of the harbour boss fight, 0x28 bytes.
struct Unk507d70Turret {
  GIZTURRET_s *turret;       // 0x00
  u32 unknown_04;            // 0x04
  GIZAIMESSAGE_s *spotlight; // 0x08
  nuhspecial_s detect;       // 0x0c
  AIAREA_s *area;            // 0x18
  TORPEDOPACKET_s *packet;   // 0x1c
  u32 unknown_20[2];         // 0x20
};

struct FLIGHTBLOWUP;
struct FLIGHTTURRET;
typedef struct FLIGHTOBJ_s FLIGHTOBJ;
typedef struct GIZAIMESSAGE_s GIZAIMESSAGE;

struct FLIGHTTURRETENT {
  FLIGHTTURRET *turret; // 0x00
  FLIGHTBLOWUP *blowup; // 0x04
  u16 count;            // 0x08
  u16 index;            // 0x0a
  nuvec_s *vecs;        // 0x0c
  u16 state;            // 0x10
  f32 timer;            // 0x14
};

typedef struct FLIGHTDATA_s {
  i32 count;                   // 0x00
  FLIGHTTURRETENT ent[3];      // 0x04
  i32 vcount;                  // 0x4c
  nuvec_s vecs[10];            // 0x50
  GIZAIMESSAGE *mad_turret[2]; // 0xc8
  FLIGHTOBJ *boss_chopper;     // 0xd0
} FLIGHTDATA;
