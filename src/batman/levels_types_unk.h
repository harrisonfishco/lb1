// batman/levels_types_unk.h: types that several of the level files use.

#pragma once

#include "../gameapi/splinepos_unk.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nuhspecial.h"

struct AILOCATORSET_s;
typedef struct GAMEANIMSET_s GAMEANIMSET;
struct GIZMOBLOWUP_s;
struct GIZMO_s;
struct NuDynamicLight;
struct PART_s;
struct Unk0050b6a0Obj;
struct View50b7f0Cam;

struct TRENCHRUN_s { // size 0x20
  GameObject_s *objects[3];
  GameObject_s *copter;   // 0x0c
  GIZMOBLOWUP_s *safe;    // 0x10
  nuhspecial_s heli_bomb; // 0x14
};

struct GIZAIMESSAGE_s {
  u8 pad0[0x28];
  f32 value;
};

struct Unk00503f10View {
  char pad0[0x28];
  f32 value;
};

struct Unk505b70Entry {
  GameObject_s *obj;
  u8 flag;
  char pad5[3];
};

struct EvilArcticCState {
  void *f00;                  // 0x00
  f32 f04;                    // 0x04
  f32 f08;                    // 0x08
  SPLINEPOS_s f0c;            // 0x0c
  nuhspecial_s f2c;           // 0x2c
  nuhspecial_s f38;           // 0x38
  f32 f44;                    // 0x44
  f32 f48;                    // 0x48
  struct View50b7f0Cam *f4c;  // 0x4c
  f32 f50;                    // 0x50
  nuhspecial_s f54;           // 0x54
  void **f60;                 // 0x60
  u8 *f64;                    // 0x64
  struct Unk0050b6a0Obj *f68; // 0x68
  struct Unk0050b6a0Obj *f6c; // 0x6c
  char *f70;                  // 0x70
  char *f74;                  // 0x74
};

struct View_00510220 {
  char pad0[0x28];
  f32 f28;
};

struct Unk5103a0Obj {
  i32 i0;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  char pad20[0x10];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  i32 v48[3];
};

struct Unk510a90W7 {
  u32 w[7];
};

struct Unk510a90State {
  u8 pad0[0x28];
  f32 f28;
};

struct Unk510a90Cam {
  u8 pad0[0x10];
  nuvec_s v10;
  u32 pad1c;
  Unk510a90W7 w20;
};

struct Unk510a90Blow {
  u8 pad0[0x30];
  nuvec_s v30;
  u8 pad3c[0xa0 - 0x3c];
  u32 flags;
  u8 pada4[0xf6 - 0xa4];
  u16 angle;
};

struct Unk510a90Src {
  u8 pad0[0x246];
  u16 angle;
  u8 pad248[0x257 - 0x248];
  u8 b257;
  u8 pad258[0x3e8 - 0x258];
  Unk510a90W7 w3e8;
  u8 pad404[0xbc8 - 0x404];
  nuvec_s vbc8;
  u8 padbd4[0xc08 - 0xbd4];
  nuvec_s vc08;
};

struct Unk510a90S {
  Unk510a90Cam *p0;
  u32 pad4;
  Unk510a90Blow *p8;
  Unk510a90Blow *pc;
  Unk510a90State *p10;
  Unk510a90State *p14;
  Unk510a90State *p18;
  Unk510a90Src *p1c;
  void *p20;
  GIZMO_s *p24;
};

struct Unk504850Msg {
  char pad0[0x28];
  f32 value;
};

struct Unk00509fe0PathInfo {
  i32 d[7];
};

struct Unk509160State {       // size 0x70
  nuvec_s pos;                // 0x00
  f32 descent;                // 0x0c
  i32 drop;                   // 0x10
  GameObject_s *chopper;      // 0x14
  nuhspecial_s flare;         // 0x18
  nuhspecial_s bomb;          // 0x24
  AILOCATORSET_s *chop_locs;  // 0x30
  AILOCATORSET_s *flare_locs; // 0x34
  GIZAIMESSAGE_s *goto_msg;   // 0x38
  GIZAIMESSAGE_s *flare_msg;  // 0x3c
  GIZAIMESSAGE_s *bomb_msg;   // 0x40
  nuvec_s target;             // 0x44
  f32 f50;                    // 0x50
  f32 f54;                    // 0x54
  f32 f58;                    // 0x58
  u16 h60;                    // 0x5c
  u16 h62;                    // 0x5e
  GIZMOBLOWUP_s *blowups[3];  // 0x60
  NuDynamicLight *light;      // 0x6c
};

struct ZooDState {
  nuvec_s f00;         // 0x00
  GameObject_s *f0c;   // 0x0c
  AILOCATORSET_s *f10; // 0x10
  GIZMOBLOWUP_s *f14;  // 0x14
  nuhspecial_s f18;    // 0x18
  nuhspecial_s f24;    // 0x24
  GIZAIMESSAGE_s *f30; // 0x30
  GIZAIMESSAGE_s *f34; // 0x34
  f32 f38;             // 0x38
  u16 f3c;             // 0x3c
  u8 candidates[10];   // 0x3e
  u8 used[4];          // 0x48
};

struct Unk509160Light {
  i32 mode;
  u8 pad4;
  u8 b5;
  u8 b6;
  char pad7[0x29];
  f32 f30;
  f32 f34;
  char pad38[0x10];
  NUVEC pos;
};

struct Fun509410Part {
  char pad0[0x30];
  f32 x, y, z;
  char pad1[0x44];
  f32 f80, f84, f88;
  char pad2[0x74];
  f32 f100, f104;
  char pad3[0x40];
  u32 flags148;
  char pad4[0xca];
  u8 b216;
};

struct __declspec(align(16)) V4_509410 {
  f32 x, y, z, w;
  V4_509410(f32 x, f32 y, f32 z, f32 w) : x(x), y(y), z(z), w(w) {}
};

struct Fun509410Entry {
  char pad0[0x44];
  u8 flags;
  char pad1[0xb];
};

struct Fun509410World {
  char pad0[0x47a0];
  Fun509410Entry *entries;
  u32 count;
};

struct Unk00509fe0AiSys {
  u8 pad0[0x244];
  struct AIAREA_s *areas; // 0x244
};

struct Unk50b530Part {
  numtx_s *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc[2];
  f32 start_radius;
  f32 end_radius;
  f32 gravity;
  u32 pad20;
  nuhspecial_s *special;
  u32 pad28;
  u32 flags;
  u32 pad30[3];
  void (*impact_fn)(PART_s *);
  void (*collide)(PART_s *);
  void (*kill_fn)(PART_s *);
  u32 pad48[2];
  u32 pad50;
  u32 pad54;
  u32 f58;
  u32 f5c;
  u32 pad60[(0x9c - 0x60) / 4];
  f32 time_step;
  u32 pada0[(0xb4 - 0xa0) / 4];
  f32 fade_time;
  u32 padb8;
  u32 fbc;
  u32 padc0[2];
  u32 fc8;
  u32 padcc[(0xd4 - 0xcc) / 4];
  u8 flicker;
  u8 padd5;
  u16 padd6;
};

struct Unk50a3e0Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  i32 f228;
  f32 f22c;
};

struct Unk50a3e0Dims {
  u8 pad0[0x219];
  i8 locator;
};

struct Unk00492cb0 {
  void SetPos(const f32 *v);
};

struct Unk0050a8c0Obj {
  u8 pad00[0x68];
  GAMEANIMSET *anim; // 0x68
  u8 pad6c[4];
  f32 ratio; // 0x70
  u8 pad74[8];
  u16 i7c; // 0x7c
};

struct Unk0050a950Char {
  u8 pad00[0x24c];
  i8 c24c; // 0x24c
};

struct Unk0050a950Obj {
  u8 pad00[0x24];
  Unk0050a950Char *p24; // 0x24
};

struct Unk0050b6a0V3 {
  f32 x, y, z;
};

struct Unk0050b6a0Obj {
  i32 mode;
  u8 f4;
  u8 b5;
  u8 b6;
  char pad7[9];
  f32 v10[4];
  f32 v[4];
  f32 f30;
  f32 f34;
  f32 f38;
  char pad3c[4];
  f32 f40;
  char pad44[4];
  Unk0050b6a0V3 c48;
};

struct Unk510930Obj {
  char pad0[0xa0];
  u32 flags : 1;
};

struct __declspec(align(16)) View50b7f0Vec {
  f32 x, y, z, w;
};

struct Unk00510a30Obj {
  i32 i00, i04, i08, i0c, i10, i14, i18, i1c, i20, i24;
};

struct Unk508b40Part {
  u8 pad0[0x148];
  u32 flags148;
  u8 pad14c[0x210 - 0x14c];
  i32 f210;
  u8 pad214[2];
  u8 b216;
  u8 pad217[0x228 - 0x217];
  f32 f228;
  f32 f22c;
  f32 f230;
};

struct Unk00508a10Part {
  u8 pad0[0x228];
  f32 f228;
  f32 f22c;
  f32 f230;
};

struct Unk00508a10Blowup {
  u8 pad0[0x54];
  nuvec_s pos; // 0x54
};

struct View50b7f0Obj {
  char pad0[0x80];
  nuvec_s v80;
  char pad8c[0xac - 0x8c];
  f32 fac;
  char pad_b0[0x1fc - 0xb0];
  u32 f1fc;
  char pad200[0x257 - 0x200];
  u8 b257;
};

struct View50b7f0Cam {
  char pad0[0x28];
  f32 f28;
};

struct Unk50af50Vec3 {
  f32 x, y, z;
};

struct Unk0050bc50Obj {
  u8 pad00[0x24];
  GameObject_s *obj; // 0x24
  u8 pad28[0x30 - 0x28];
  f32 f30; // 0x30
};
