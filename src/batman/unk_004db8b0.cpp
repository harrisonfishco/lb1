// batman/unk_004db8b0.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameobject_unk.h"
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
// The static at 0x9ca360: its destructor drops every message's references.
struct MessageDataPool {
  NETMESSAGE::MessageData items[4];

  MessageDataPool();
  void ReleaseAll();
  ~MessageDataPool();
};

void *LevelHackData = 0;
i32 LevelHackDataSize = 0;
void *OldLevelHackData = 0;
i32 netclient = 0;
i32 g_unk009ca340 = 0;
i32 g_unk009ca344 = 0;
i32 g_unk009ca34c = 0;
u8 net_recievedFreePlayList = 0; // 0x009ca358
i8 net_FreePlayModelCount = 0;   // 0x009ca359
f32 LevelHackSendTimer = 0.0f;
MessageDataPool g_unk009ca360;
i32 g_unk009cba68 = 0;

static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

void Unk_004db8e0(void) {}

// from saga-pc legoapi/netplay.cpp
void *SetLevelHack(i32 size) {
  memset(OldLevelHackData, 0, 0x80);
  memset(LevelHackData, 0, 0x80);
  LevelHackSendTimer = 0.0f;
  LevelHackDataSize = size;
  return OldLevelHackData;
}

extern i32 g_unk0095f53c;

i32 NetCharMatches(GameObject_s *p, i32 v) {
  if (g_unk0095f53c != -1 && p && p->character_context == g_unk0095f53c &&
      p->context_animation == v) {
    return 1;
  }
  return 0;
}

void Unk_004db990(GameObject_s *p, i32 v) {
  if (p) {
    p->character_context = g_unk0095f53c;
    p->context_animation = v;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack16x2(i16 high, u16 low) {
  return (high << 16) | low;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" i32 NetPlay_Pack8x4(i8 a, u8 b, u8 c, u8 d) {
  return (((((a << 8) | b) << 8) | c) << 8) | d;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc legoapi/netplay.cpp
extern "C" void NetPlay_Unpack16x2(u32 value, u16 *high, u16 *low) {
  *high = (value >> 16);
  *low = value;
}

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

ThisReturner *ThisReturner::GetSelf() { return this; }

struct Unk_004dba80_s {
  u8 unk_00[0x12d0];
  i32 value; // 0x12d0
  i32 *Get();
};

i32 *Unk_004dba80_s::Get() { return &value; }

// from saga-pc gamelib/util/gamelib_util_types.h
NETMESSAGE::MessageData::MessageData() { references = 0; }

NETMESSAGE::MessageData::~MessageData() {}

i32 NETMESSAGE::MessageData::IsReferenced() const { return references > 0; }

void Unk_004dbac0(void) {}

MessageDataPool::MessageDataPool() {}

struct Unk_004dbb20_s {
  u8 unk_00[0x4b0];
  i32 value; // 0x4b0
  void Set();
};

void Unk_004dbb20_s::Set() { value = 0; }

void MessageDataPool::ReleaseAll() {
  if (0) {
    // Called somewhere in this object and optimised out; where isn't known.
    ((NETMESSAGE::MessageData *)0)->~MessageData();
  }
  for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
    if (p->references > 0) {
      p->references = 0;
    }
  }
}

MessageDataPool::~MessageDataPool() {
  for (NETMESSAGE::MessageData *p = items; p != items + 4; ++p) {
    if (p->references > 0) {
      p->references = 0;
    }
  }
}
