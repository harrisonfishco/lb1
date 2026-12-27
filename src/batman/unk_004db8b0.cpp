// batman/unk_004db8b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include <string.h>

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
class NETMESSAGE {
public:
  class MessageData { // size 0x4b4
  public:
    u8 bytes[0x4b0]; // 0x000
    u32 references;  // 0x4b0

    MessageData();
    ~MessageData();
    i32 IsReferenced() const;
  };
};
// The static at 0x9cb360: its destructor drops every message's references.
struct MessageDataPool {
  NETMESSAGE::MessageData items[4];

  MessageDataPool();
  void ReleaseAll();
  ~MessageDataPool();
};

// GLOBAL: LEGOBATMAN 0x009cb1e4
void *LevelHackData = 0;
// GLOBAL: LEGOBATMAN 0x009cb1e8
i32 LevelHackDataSize = 0;
// GLOBAL: LEGOBATMAN 0x009cb1ec
void *OldLevelHackData = 0;
// GLOBAL: LEGOBATMAN 0x009cb33c
i32 netclient = 0;
// GLOBAL: LEGOBATMAN 0x009cb340
i32 g_unk009cb340 = 0;
// GLOBAL: LEGOBATMAN 0x009cb344
i32 g_unk009cb344 = 0;
// GLOBAL: LEGOBATMAN 0x009cb34c
i32 g_unk009cb34c = 0;
// GLOBAL: LEGOBATMAN 0x009cb358
u8 net_recievedFreePlayList = 0; // 0x009cb358
// GLOBAL: LEGOBATMAN 0x009cb359
i8 net_FreePlayModelCount = 0; // 0x009cb359
// GLOBAL: LEGOBATMAN 0x009cb35c
f32 LevelHackSendTimer = 0.0f;
// GLOBAL: LEGOBATMAN 0x009cb360
MessageDataPool g_unk009cb360;
// GLOBAL: LEGOBATMAN 0x009cca68
i32 g_unk009cca68 = 0;

// FUNCTION: LEGOBATMAN 0x004db8b0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_004db8b0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// FUNCTION: LEGOBATMAN 0x004db8e0
void Unk_004db8e0(void) {}

// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db8f0
void *SetLevelHack(i32 size) {
  memset(OldLevelHackData, 0, 0x80);
  memset(LevelHackData, 0, 0x80);
  LevelHackSendTimer = 0.0f;
  LevelHackDataSize = size;
  return OldLevelHackData;
}

extern i32 g_unk0096053c;

struct NetCharView {
  char pad0[0x9d0];
  i16 v9d0;
  char pad1[0x9db - 0x9d2];
  char v9db;
};

// FUNCTION: LEGOBATMAN 0x004db940
i32 NetCharMatches(NetCharView *p, i32 v) {
  if (g_unk0096053c != -1 && p && p->v9db == g_unk0096053c && p->v9d0 == v) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x004db990
void Unk_004db990(NetCharView *p, i32 v) {
  if (p) {
    p->v9db = g_unk0096053c;
    p->v9d0 = v;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db9c0
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
  return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004db9e0
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
  return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
// FUNCTION: LEGOBATMAN 0x004dba10
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
  *high = (value >> 16);
  *low = value;
}

// FUNCTION: LEGOBATMAN 0x004dba30
extern "C" void NetPlay_Unpack8x4(i32 value, u8 *a, u8 *b, u8 *c, u8 *d) {
  *a = ((u32)value >> 26) & 0x3f;
  *b = value >> 16;
  *c = value >> 8;
  *d = value;
}

class ThisReturner {
public:
  ThisReturner *GetSelf();
};

// FUNCTION: LEGOBATMAN 0x004dba70
ThisReturner *ThisReturner::GetSelf() { return this; }

struct Unk_004dba80_s {
  u8 unk_00[0x12d0];
  i32 value; // 0x12d0
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x004dba80
i32 *Unk_004dba80_s::Get() { return &value; }

// from saga-pc gamelib/util/gamelib_util_types.h
// FUNCTION: LEGOBATMAN 0x004dba90
NETMESSAGE::MessageData::MessageData() { references = 0; }

// FUNCTION: LEGOBATMAN 0x004dbaa0
NETMESSAGE::MessageData::~MessageData() {}

// FUNCTION: LEGOBATMAN 0x004dbab0
i32 NETMESSAGE::MessageData::IsReferenced() const { return references > 0; }

// FUNCTION: LEGOBATMAN 0x004dbac0
void Unk_004dbac0(void) {}

// FUNCTION: LEGOBATMAN 0x004dbad0
MessageDataPool::MessageDataPool() {}

// SYNTHETIC: LEGOBATMAN 0x004dbb00 NETMESSAGE::MessageData::`scalar deleting destructor'

// The explicit destructor call that leaves the deleting destructor above.
void Unk_InlineUser_004dbb00(NETMESSAGE::MessageData *p) { p->~MessageData(); }

struct Unk_004dbb20_s {
  u8 unk_00[0x4b0];
  i32 value; // 0x4b0
  void Set();
};

// FUNCTION: LEGOBATMAN 0x004dbb20
void Unk_004dbb20_s::Set() { value = 0; }

// FUNCTION: LEGOBATMAN 0x004dbb30
void MessageDataPool::ReleaseAll() {
  for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
    if (p->references > 0) {
      p->references = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x004dbb70
MessageDataPool::~MessageDataPool() {
  for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
    if (p->references > 0) {
      p->references = 0;
    }
  }
}
