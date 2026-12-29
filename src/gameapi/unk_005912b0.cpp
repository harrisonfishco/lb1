// gameapi/, file unknown: BaseThing (RTTI .?AVBaseThing@@, vtable 0x86855c)
// and ThingManager (vtable 0x868590), 0x5912b0..0x591990. BaseThing slot
// names follow the Mac emission order (RemoveDependancies .. Effects), which
// the ThingManager loops confirm (ResetThings calls slot 5, ProcessThings
// slots 6..8, RenderThings 9, DisplayThings 10, EffectsThings 11).

// Two empty functions, in the exe in front of the math header's functions.
// FUNCTION: LEGOBATMAN 0x00590bc0
void Unk_00590bc0(...) {}

// FUNCTION: LEGOBATMAN 0x00590bd0
void Unk_00590bd0(void) {}

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nucore/nuthread.h"
#include "../nu2api/numath/nuinline_fn_unk.h"
#include "../nu2api/numath/nuvecclass_unk.h"
#include "basething_unk.h"
#include "cslist_unk.h"
#include "emptystring_unk.h"
#include "memorymanager_unk.h"
#include "rtlhelper_unk.h"
#include <new>
#include <string.h>

extern "C" int sprintf(char *dst, const char *fmt, ...);
#pragma intrinsic(strlen)

struct ThingProcessData {
  u32 u00;
  i32 paused; // 0x04
};

void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 timer, i32 colour);
i32 NuTimeBarCreateSet(i32 *colours);
extern "C" void NuTimeBarSetRender(i32 set);

// GLOBAL: LEGOBATMAN 0x00a93ffc
extern ThingManager *theThingManager;

extern i32 g_unk00a93ff8;

// FUNCTION: LEGOBATMAN 0x00590be0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// A set flag bit switches the action off.
// FUNCTION: LEGOBATMAN 0x00590c00
i32 BaseThing::IsActionEnabled(i32 action) {
  // Called somewhere in this object and optimised out; where isn't known.
  if (0) {
    NuVec4Set(0, 0, 0, 0, 0);
  }
  return (flags & (1 << action)) == 0;
}

// FUNCTION: LEGOBATMAN 0x00590c20
i32 BaseThing::IsTimed() { return timed; }

// FUNCTION: LEGOBATMAN 0x00590c30
i32 MemoryManager::MemoryRemaining() {
  i32 total = remaining;
  for (i32 i = 0; i < POOLS; i++) {
    i32 size = (i + 1) * 32;
    if (pool_counts[i]) {
      total += pool_counts[i] * size;
    }
  }
  for (FreeBlock *block = free_list; block; block = block->next) {
    total += block->size;
  }
  return total;
}

// FUNCTION: LEGOBATMAN 0x00590c70
void MemoryManager::Halt(const char *message) const {}

// FUNCTION: LEGOBATMAN 0x00592fb0
void MemoryManager::AddHeader(void *memory, u32 size, const char *name,
                              i32 line) {
  if (debug) {
    dbgHeader *header = (dbgHeader *)((char *)memory - 0x20);
    header->size = size;
    header->name = name;
    if (line) {
      header->has_line = 1;
    } else {
      header->has_line = 0;
    }
    header->next = allocs;
    header->previous = NULL;
    if (allocs) {
      allocs->previous = header;
    }
    allocs = header;
    VerifyAlloc();
  }
}

// FUNCTION: LEGOBATMAN 0x00593020
void MemoryManager::RemoveAlloc(void *memory, u32 size) {
  if (debug) {
    dbgHeader *header = (dbgHeader *)((char *)memory - 0x20);
    if (header->next) {
      header->next->previous = header->previous;
    }
    if (header->previous) {
      header->previous->next = header->next;
      verified = header;
      VerifyAlloc();
    } else {
      allocs = header->next;
      verified = header;
      VerifyAlloc();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00592740
void MemoryManager::VerifyAlloc() {
  if (debug && g_unk00a93ff8) {
    dbgHeader *header = allocs;
    while (header) {
      verified = header;
      CheckBounds(header);
      dbgHeader *other = header->next;
      while (other) {
        checked = other;
        other = other->next;
      }
      header = header->next;
    }
  }
}

// Gives the blocks of the pools back to the free list.
// FUNCTION: LEGOBATMAN 0x00591f90
void MemoryManager::Defrag(i32 max_blocks) {
  i32 blocks = 0;
  for (i32 i = 0; i < POOLS; i++) {
    while (pools[i]) {
      PoolBlock *block = pools[i];
      pools[i] = block->next;
      i32 freed = AddToFreeList(block, (i + 1) * 32);
      if (freed > largest_free) {
        largest_free = freed;
      }
      pool_blocks--;
      pool_counts[i]--;
      if (++blocks == max_blocks) {
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591ff0
void MemoryManager::CheckBounds(dbgHeader *header) const {
  char *memory = (char *)header + (HeaderSize() + TrashSize());
  char *end = memory + header->size;
  if (memcmp(memory - 0x10, "BAADFOODBAADFOOD", TrashSize()) != 0) {
  }
  if (memcmp(end, "BAADFOODBAADFOOD", TrashSize()) != 0) {
  }
}

// FUNCTION: LEGOBATMAN 0x00592080
void MemoryManager::RenderMemory() {
  char text[100];
  i32 initSize = used + remaining;
  sprintf(text, "InitSize = %i = %iK", initSize, initSize / 1024);
  Print2d(25.0f, 120.0f, text, 1.0f, 0xff00ff00);
  sprintf(text, "Remaining = %i = %iK", remaining, remaining / 1024);
  Print2d(25.0f, 135.0f, text, 1.0f, 0xff00ff00);
  f32 y = 165.0f;
  i32 total = 0;
  for (i32 index = 0; index < POOLS; index++) {
    if (pool_counts[index] != 0) {
      i32 size = (index + 1) * 0x20;
      i32 bytes = pool_counts[index] * size;
      sprintf(text, "Pool(%i) = %ib * %i = %i = %iK", index, size,
              pool_counts[index], bytes, bytes / 1024);
      Print2d(25.0f, y, text, 1.0f, 0xff00ff00);
      y = y + 15.0;
      total += bytes;
    }
  }
  f32 fInit = (f32)initSize;
  sprintf(text, "Total In Pools = %i = %iK = %i%%", total, total / 1024,
          (i32)(total / fInit * 100.0));
  Print2d(25.0f, y, text, 1.0f, 0xff00ff00);
  y = y + 15.0;
  FreeBlock *node = free_list;
  total = 0;
  i32 freeCount = 0;
  i32 largest = 0;
  i32 smallest = 0;
  if (node != 0) {
    largest = node->size;
    smallest = largest;
    do {
      i32 s = node->size;
      if (s > largest) {
        largest = s;
      }
      if (s < smallest) {
        smallest = s;
      }
      node = node->next;
      total += s;
      freeCount++;
    } while (node != 0);
  }
  y = y + 15.0;
  sprintf(text, "Total In Free Memory = %i = %iK = %i%% ( %i )", total,
          total / 1024, (i32)(total / fInit * 100.0), freeCount);
  Print2d(25.0f, y, text, 1.0f, 0xff00ff00);
  sprintf(text, "Largest = %ib = %iK -- Smallest = %ib = %iK", largest,
          largest / 1024, smallest, smallest / 1024);
  y = y + 15.0;
  Print2d(25.0f, y, text, 1.0f, 0xff00ff00);
  RenderTypes();
}

// FUNCTION: LEGOBATMAN 0x00590c80
u32 MemoryManager::HeaderSize() const {
  if (debug) {
    return 0x10;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590c90
u32 MemoryManager::TrashSize() const {
  if (debug) {
    return 0x10;
  }
  return 0;
}

struct vufnt_s;
typedef struct vufnt_s VUFNT;
void NuQFntPushPrintMode(u32 mode);
void NuQFntPopPrintMode(void);
void NuQFntPushCoordinateSystem(i32 mode);
void NuQFntPopCoordinateSystem(void);
void NuQFntSet(vufnt_s *font);
void NuQFntSetScale(vufnt_s *font, f32 x_scale, f32 y_scale);
void NuQFntSetPointSize(vufnt_s *fontp, f32 width, f32 height);
struct QFntFile_s;
void NuQFntMove2d(QFntFile_s *font, f32 x, f32 y, f32 z);
void NuQFntSetColour2d(vufnt_s *font, u32 colour);
void NuQFntPrint2dU(vufnt_s *font, char *text);
float NuQFntGetLengthScale(void);
float NuQFntGetHeightScale(void);

// Returns the usable size of the free block the memory ends up in.
// FUNCTION: LEGOBATMAN 0x00590ca0
i32 MemoryManager::AddToFreeList(void *memory, u32 bytes) {
  i32 n = bytes;
  char *ptr = (char *)memory;
  FreeBlock *cur = free_list;
  i32 m = n - 1 > 0 ? n - 1 : 0;
  i32 b1 = TrashSize();
  u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + HeaderSize();
  const i32 &hdr = TrashSize() + HeaderSize();
  FreeBlock *node = (FreeBlock *)(ptr - hdr);
  FreeBlock *end;
  FreeBlock *nx;
  u32 sz;
  FreeBlock *&first = free_list;
  if (first == 0 || (end = (FreeBlock *)((char *)node + size)) < cur) {
    node->next = first;
    free_list = node;
    node->size = size;
    return size - TrashSize() * 2 - HeaderSize();
  }
  end = (FreeBlock *)((char *)node + size);
  if (end == first) {
    sz = cur->size;
    node->next = cur->next;
    free_list = node;
    sz += size;
    node->size = sz;
    return sz - TrashSize() * 2 - HeaderSize();
  }
  nx = cur->next;
  do {
    if (node == (FreeBlock *)((char *)cur + cur->size) && end == nx) {
      sz = nx->size + cur->size + size;
      cur->next = nx->next;
      cur->size = sz;
      return sz - TrashSize() * 2 - HeaderSize();
    }
    if (node == (FreeBlock *)((char *)cur + cur->size)) {
      sz = cur->size + size;
      cur->size = sz;
      return sz - TrashSize() * 2 - HeaderSize();
    }
    if (nx != 0) {
      if (end == nx) {
        sz = nx->size;
        node->next = nx->next;
        cur->next = node;
        sz += size;
        node->size = sz;
        return sz - TrashSize() * 2 - HeaderSize();
      }
      if (end < nx) {
        cur->next = node;
        node->next = nx;
        node->size = size;
        break;
      }
    } else {
      cur->next = node;
      node->next = 0;
      node->size = size;
      break;
    }
    cur = nx;
    nx = nx->next;
  } while (cur != 0);
  return size - TrashSize() * 2 - HeaderSize();
}

// First fit.
// FUNCTION: LEGOBATMAN 0x00590df0
char *MemoryManager::RemFreeMemory(u32 bytes) {
  i32 n = bytes;
  i32 m = n - 1 > 0 ? n - 1 : 0;
  i32 b1 = TrashSize();
  u32 size = (b1 + ((m / 32) + 1) * 16) * 2 + HeaderSize();
  FreeBlock *cur = free_list;
  FreeBlock *prev = 0;
  while (cur != 0) {
    u32 have = cur->size;
    if (have > size) {
      if (prev != 0) {
        prev->next = (FreeBlock *)((char *)cur + size);
        prev->next->next = cur->next;
        prev->next->size = have - size;
      } else {
        free_list = (FreeBlock *)((char *)cur + size);
        free_list->next = cur->next;
        free_list->size = have - size;
      }
      break;
    }
    if (have == size) {
      if (prev != 0) {
        prev->next = cur->next;
      } else {
        free_list = cur->next;
      }
      break;
    }
    prev = cur;
    cur = cur->next;
  }
  if (free_list == 0) {
    largest_free = 0;
  }
  if (cur != 0) {
    NuMemCpy((char *)cur + HeaderSize(), "BAADFOODBAADFOOD", TrashSize());
    NuMemCpy((char *)cur - TrashSize() + size, "BAADFOODBAADFOOD", TrashSize());
    return (char *)cur + TrashSize() + HeaderSize();
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590f20
void MemoryManager::Print2d(f32 x, f32 y, char *text, f32 scale, u32 colour) {
  if (text) {
    x = x * 640.0 * 16.0 / 640.0;
    y = y * 224.0 * 16.0 * 0.001953125;
    NuQFntPushPrintMode(2);
    NuQFntPushCoordinateSystem(1);
    NuQFntSet(0);
    NuQFntSetScale(0, scale, scale);
    NuQFntSetPointSize(0, scale, scale);
    NuQFntMove2d(0, x, y, 0.0f);
    NuQFntSetColour2d(0, 0x80000000);
    NuQFntPrint2dU(0, text);
    x += NuQFntGetLengthScale() * 2;
    y = y - NuQFntGetHeightScale();
    NuQFntMove2d(0, x, y, 0.0f);
    NuQFntSetColour2d(0, colour);
    NuQFntPrint2dU(0, text);
    NuQFntPopCoordinateSystem();
    NuQFntPopPrintMode();
  }
  return;
}

// FUNCTION: LEGOBATMAN 0x00591040
void MemoryManager::RenderTypes() {
  if (debug) {
    i32 unknownCount = 0;
    i32 unknownTotal = 0;
    i32 counts[128];
    dbgHeader *types[128];
    char text[100];
    memset(counts, 0, 0x200);
    i32 numTypes = 0;
    i32 total = 0;
    for (dbgHeader *e = allocs; e != 0; e = e->next) {
      if (!e->has_line) {
        for (i32 j = 0; j < numTypes; j++) {
          if (e->name == types[j]->name) {
            counts[j]++;
            goto counted;
          }
        }
        counts[numTypes] = 1;
        types[numTypes] = e;
        numTypes++;
      } else {
        unknownCount++;
        unknownTotal += e->size;
      }
    counted:
      total += 0x30 + e->size;
    }
    sprintf(text, "Unknown -- %i = %ib = %iK", unknownCount, unknownTotal,
            unknownTotal / 1024);
    Print2d(315.0f, 30.0f, text, 1.0f, 0xff00ff00);
    f32 y = 45.0f;
    for (i32 k = 0; k < numTypes; k++) {
      i32 size = types[k]->size;
      i32 sum = counts[k] * size;
      sprintf(text, "%s -- %i x %ib = %i = %iK", types[k]->name, counts[k],
              size, sum, sum / 1024);
      Print2d(315.0f, y, text, 1.0f, 0xff00ff00);
      y = y + 15.0;
    }
    sprintf(text, "Total Memory Alloted - %ib = %iK", total, total / 1024);
    y = y + 15.0;
    Print2d(315.0f, y, text, 1.0f, 0xff00ff00);
  }
}

// FUNCTION: LEGOBATMAN 0x00591290
BaseThing::BaseThing() : u04(0), flags(0), timed(0) {}

// FUNCTION: LEGOBATMAN 0x005912b0
i32 BaseThing::RemoveDependancies(ThingRemoveData *data) { return 1; }

// FUNCTION: LEGOBATMAN 0x005912c0
void BaseThing::EnterLevel(ThingLevelData *data) {}

// FUNCTION: LEGOBATMAN 0x005912d0
void BaseThing::ExitLevel(ThingLevelData *data) {}

// FUNCTION: LEGOBATMAN 0x005912e0
void BaseThing::Reset(ThingResetData *data) {}

// FUNCTION: LEGOBATMAN 0x005912f0
void BaseThing::Process(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591300
void BaseThing::ProcessEvenWhenPaused(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591310
void BaseThing::ProcessOnlyWhenPaused(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00591320
void BaseThing::Render(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591330
void BaseThing::Display(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591340
void BaseThing::Effects(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00591350
BaseThing::~BaseThing() {}

// FUNCTION: LEGOBATMAN 0x00591360
ThingManager::ThingManager() {
  timer = NuTimeBarCreateSet(0);
  show_timing = 0;
  theThingManager = this;
  count = 0;
  permanent = 0;
  pending = 0;
}

// SYNTHETIC: LEGOBATMAN 0x005913b0 ThingManager::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005913d0
BaseThing *ThingManager::AddThing(BaseThing *thing) {
  if (thing != 0 && count < 0x40) {
    things[count] = thing;
    count++;
  }
  count += pending;
  pending = 0;
  return thing;
}

// FUNCTION: LEGOBATMAN 0x00591410
BaseThing *ThingManager::AddThingAfterThis(BaseThing *thing) {
  if (thing != 0) {
    pending++;
    i32 index = count + pending;
    if (index < 0x40)
      things[index] = thing;
    return thing;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00591440
void ThingManager::EnableActions(u32 id, u32 flags, i32 clear) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != NULL && things[i]->u04 == id) {
      if (clear != 0) {
        things[i]->flags &= ~flags;
      } else {
        things[i]->flags |= flags;
      }
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005914a0
void ThingManager::RenderTimingBars() const {
  if (show_timing)
    NuTimeBarSetRender(timer);
}

// FUNCTION: LEGOBATMAN 0x005914c0
void ThingManager::RemoveTemporaryThings() {
  for (i32 i = count - 1; i >= permanent; i--) {
    delete things[i];
    things[i] = 0;
  }
  count = permanent;
}

// FUNCTION: LEGOBATMAN 0x00591530
i32 ThingManager::RemoveDependanciesThings(ThingRemoveData *data) {
  i32 ok = 1;
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~things[i]->flags & 1))
      ok &= things[i]->RemoveDependancies(data);
  }
  return ok;
}

// FUNCTION: LEGOBATMAN 0x00591580
void ThingManager::ResetThings(ThingResetData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 3) & 1)) {
      if (things[i]->timed)
        ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 4, "Res");
      things[i]->Reset(data);
      if (things[i]->timed)
        NuTimeBarSlotEnd(timer, 4);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591600
void ThingManager::EnterLevelThings(ThingLevelData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 1) & 1))
      things[i]->EnterLevel(data);
  }
}

// FUNCTION: LEGOBATMAN 0x00591650
void ThingManager::ExitLevelThings(ThingLevelData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 2) & 1))
      things[i]->ExitLevel(data);
  }
}

// FUNCTION: LEGOBATMAN 0x005916a0
void ThingManager::ProcessThings(ThingProcessData *data) {
  i32 i;
  for (i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 5) & 1)) {
      if (things[i]->timed)
        ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 0,
                                                               "PROC");
      things[i]->ProcessEvenWhenPaused(data);
      if (things[i]->timed)
        NuTimeBarSlotEnd(timer, 0);
    }
  }
  if (data->paused) {
    for (i = 0; i < count; i++) {
      if (things[i] != 0 && (~(things[i]->flags >> 6) & 1)) {
        if (things[i]->timed)
          ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 0,
                                                                 "PROC");
        things[i]->ProcessOnlyWhenPaused(data);
        if (things[i]->timed)
          NuTimeBarSlotEnd(timer, 0);
      }
    }
  } else {
    for (i = 0; i < count; i++) {
      if (things[i] != 0 && (~(things[i]->flags >> 4) & 1)) {
        if (things[i]->timed)
          ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 0,
                                                                 "PROC");
        things[i]->Process(data);
        if (things[i]->timed)
          NuTimeBarSlotEnd(timer, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591810
void ThingManager::RenderThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 7) & 1)) {
      if (things[i]->timed)
        ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 1, "Rnd");
      things[i]->Render(data);
      if (things[i]->timed)
        NuTimeBarSlotEnd(timer, 1);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591890
void ThingManager::DisplayThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 8) & 1)) {
      if (things[i]->timed)
        ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 3, "Dis");
      things[i]->Display(data);
      if (things[i]->timed)
        NuTimeBarSlotEnd(timer, 3);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00591910
void ThingManager::EffectsThings(ThingRenderData *data) {
  for (i32 i = 0; i < count; i++) {
    if (things[i] != 0 && (~(things[i]->flags >> 9) & 1)) {
      if (things[i]->timed)
        ((void (*)(i32, i32, const char *))NuTimeBarSlotBegin)(timer, 5, "Fx");
      things[i]->Effects(data);
      if (things[i]->timed)
        NuTimeBarSlotEnd(timer, 5);
    }
  }
}

// A field of a file's struct.
struct SEndianSwapData {
  i32 offset; // 0x0
  u32 size;   // 0x4, of one element
  i32 count;  // 0x8
};

// Reverses the bytes of every element of the fields, in place.
// FUNCTION: LEGOBATMAN 0x00591990
void SwapEndianness(char *data, SEndianSwapData *fields, i32 count) {
  for (i32 i = 0; i < count; i++) {
    u32 size = fields[i].size;
    for (i32 j = 0; j < fields[i].count; j++) {
      char *element = data + fields[i].offset + j * size;
      for (u32 k = 0; k < size / 2; k++) {
        char byte = element[k];
        element[k] = element[size - 1 - k];
        element[size - 1 - k] = byte;
      }
    }
  }
}

// A string in a buffer of fixed size.
class FixedString {
public:
  FixedString() {}
  // FUNCTION: LEGOBATMAN 0x005923c0
  FixedString(i32 size, char *memory) {
    capacity = size;
    data = memory;
    Set("");
  }
  // FUNCTION: LEGOBATMAN 0x00592410
  FixedString(i32 size, char *memory, const char *text) {
    capacity = size;
    data = memory;
    Set(text);
  }
  // FUNCTION: LEGOBATMAN 0x00592450
  FixedString(i32 size, char *memory, const FixedString &other) {
    capacity = size;
    data = memory;
    Set(other.data);
  }

  // FUNCTION: LEGOBATMAN 0x00591a30
  char *Data() { return data; }

  // FUNCTION: LEGOBATMAN 0x00591a40
  i32 Length() { return length; }

  // FUNCTION: LEGOBATMAN 0x00591a50
  void Set(const char *text) {
    memset(data, 0, capacity);
    length = NuStrLen(text);
    NuStrNCpy(data, text, length + 1);
  }

  // FUNCTION: LEGOBATMAN 0x00591a90
  i32 operator==(const char *text) { return NuStrCmp(data, text) == 0; }

  // FUNCTION: LEGOBATMAN 0x00591ab0
  i32 operator==(const FixedString &other) {
    return NuStrCmp(data, other.data) == 0;
  }

  // FUNCTION: LEGOBATMAN 0x00591ad0
  u8 operator!=(const char *text) { return NuStrCmp(data, text) != 0; }

  // FUNCTION: LEGOBATMAN 0x00591af0
  void Append(char c) {
    if (length + 1 < capacity) {
      data[length] = c;
      length++;
      data[length] = 0;
    }
  }

  // FUNCTION: LEGOBATMAN 0x00591b20
  void Append(const char *text) {
    while (length + 1 < capacity) {
      char c = *text;
      if (!c) {
        break;
      }
      data[length] = c;
      length++;
      text++;
    }
    data[length] = 0;
  }

  // FUNCTION: LEGOBATMAN 0x00591b60
  void operator=(const FixedString &other) { Set(other.data); }

  i32 length;   // 0x0
  i32 capacity; // 0x4
  char *data;   // 0x8
};

template <int N> class TFixedString : public FixedString {
public:
  TFixedString() : FixedString(N, buffer) {}
  TFixedString(const char *text) : FixedString(N, buffer, text) {}
  TFixedString(const TFixedString &other) : FixedString(N, buffer, other) {}

  char buffer[N]; // 0xc
};

struct PointF {
  f32 x;
  f32 y;
};

class ISerialise;
class ParseNode;

// Names unproven.
class ParseNodeList : public CSListHeader<ParseNode> {};
class ISerialiseList : public CSListHeader<ISerialise> {};

// What an object reads or writes its members with.
class ISerialiser {
public:
  virtual bool SerialiseOut();
  virtual bool SerialiseIn();
  virtual void Serialise(char *label, PointF &value);
  virtual void Serialise(char *label, FixedString &value);
  virtual void Serialise(char *label, i32 &value, char **names);
  virtual void Serialise(char *label, i32 &value);
  virtual void Serialise(char *label, f32 &value);
  virtual void Serialise(char *label, u32 &value);
  virtual ISerialise *GetNewObject(FixedString *type, ISerialise *parent);
};

// An object of the text format. Nothing in the exe derives from it.
class ISerialise : public CSListLink<ISerialise> {
public:
  virtual ~ISerialise();
  virtual void Serialise(ISerialiser &serialiser);
  virtual void SerialiseParseTree(ParseNode &node);

  // FUNCTION: LEGOBATMAN 0x00591ba0
  FixedString &GetTypeName() { return type_name; }

  // FUNCTION: LEGOBATMAN 0x00591bb0
  void SetParent(ISerialise *object) { parent = object; }

  void SetName(char *text) { name = text; }

  TFixedString<32> name;      // 0x0c
  TFixedString<32> type_name; // 0x38
  ISerialise *parent;         // 0x64
};

// SYNTHETIC: LEGOBATMAN 0x00591bc0 TFixedString<32>::operator=

// A named node of the parsed tree: a block of the file or an object.
class ParseNode : public CSListLink<ParseNode> {
public:
  // FUNCTION: LEGOBATMAN 0x00592790
  ParseNode(char *text) throw() {
    name = text;
    object = NULL;
  }
  ParseNode(ISerialise *serialise);

  // FUNCTION: LEGOBATMAN 0x00592830
  virtual ~ParseNode() { children.Clear(); }

  FixedString &ToString();
  ParseNode *Find(TFixedString<32> key);
  ParseNode *Add(ISerialise *serialise);
  ParseNode *Add(char *text);
  void SerialiseList(char *label, ISerialiseList &list);

  // FUNCTION: LEGOBATMAN 0x00591c20
  i32 IsBlock() { return object == NULL; }

  TFixedString<32> name;  // 0x0c
  ISerialise *object;     // 0x38
  ParseNodeList children; // 0x3c
  ParseNode *parent;      // 0x48
};

// Reads the text format.
class TreeParser : public ISerialiser {
public:
  virtual bool SerialiseOut();
  virtual bool SerialiseIn();
  virtual void Serialise(char *label, PointF &value);
  virtual void Serialise(char *label, FixedString &value);
  virtual void Serialise(char *label, i32 &value, char **names);
  virtual void Serialise(char *label, i32 &value);
  virtual void Serialise(char *label, f32 &value);
  virtual void Serialise(char *label, u32 &value);
  virtual ISerialise *GetNewObject(FixedString *type, ISerialise *parent);

  i32 ReadChar();
  i32 GetCurrentWordStartColumn();
  void GetNextWord(FixedString *out);
  f32 GetNextFloat();
  i32 GetNextInt();
  ParseNode *AddNewObject(FixedString &type, ParseNode &parent);
  void Read(PointF &value);
  void Read(FixedString &value);
  void Read(i32 &value, char **names);
  void Read(i32 &value);
  void Read(f32 &value);
  void Read(u32 &value);
  void SetDirectory(char *path);
  void SerialiseSkipLabel(char *label);
  void ReadObjects(ParseNode &parent);
  i32 Load(char *path);

  // FUNCTION: LEGOBATMAN 0x00591c30
  static bool IsLoading() { return loading; }

  static bool loading;

  TFixedString<256> directory; // 0x004
  i32 file;                    // 0x110
  TFixedString<256> file_name; // 0x114
  i32 line;                    // 0x220
  i32 column;                  // 0x224
  i32 unknown_228;
  TFixedString<256> word; // 0x22c
  ParseNode root;         // 0x338
};

// A ring of N entries. Name unproven.
template <class T, int N> class FixedQueue {
public:
  FixedQueue() {
    tail = 0;
    head = 0;
  }
  void Add(T entry) {
    entries[tail] = entry;
    tail++;
    if (tail >= N) {
      tail = 0;
    }
  }
  T Remove() {
    T entry = entries[head];
    head++;
    if (head >= N) {
      head = 0;
    }
    return entry;
  }
  bool IsEmpty() { return head == tail; }

  T entries[N];
  i32 head;
  i32 tail;
};

// FUNCTION: LEGOBATMAN 0x00591c40
void ISerialise::Serialise(ISerialiser &serialiser) {
  serialiser.Serialise("name", name);
}

// FUNCTION: LEGOBATMAN 0x00591c60
FixedString &ParseNode::ToString() {
  if (IsBlock()) {
    return name;
  }
  return object->GetTypeName();
}

// Not in the exe itself; the string's assignment is, at its place.
inline void TreeParser::SetDirectory(char *path) { directory = path; }

// SYNTHETIC: LEGOBATMAN 0x00591c70 TFixedString<256>::operator=

unsigned char NuFileReadUnsignedChar(int file);

// FUNCTION: LEGOBATMAN 0x00591cd0
i32 TreeParser::ReadChar() {
  column++;
  return (char)NuFileReadUnsignedChar(file);
}

// FUNCTION: LEGOBATMAN 0x00591cf0
i32 TreeParser::GetCurrentWordStartColumn() { return column - word.Length(); }

// SYNTHETIC: LEGOBATMAN 0x00591d00 CSListHeader<class ParseNode>::CSListHeader<class ParseNode>
// SYNTHETIC: LEGOBATMAN 0x00591d10 CSListHeader<class ParseNode>::First
// SYNTHETIC: LEGOBATMAN 0x00591d20 CSListHeader<class ParseNode>::Clear
// SYNTHETIC: LEGOBATMAN 0x00591d70 CSListHeader<class ISerialise>::First
// SYNTHETIC: LEGOBATMAN 0x00591d80 CSListHeader<class ISerialise>::InsertAfter
// SYNTHETIC: LEGOBATMAN 0x00591df0 CSListHeader<class ISerialise>::Clear
// SYNTHETIC: LEGOBATMAN 0x00591e40 CSListLink<class ISerialise>::Next
// SYNTHETIC: LEGOBATMAN 0x00591e50 CSListLink<class ParseNode>::CSListLink<class ParseNode>
// SYNTHETIC: LEGOBATMAN 0x00591e70 CSListLink<class ParseNode>::Next
// SYNTHETIC: LEGOBATMAN 0x00591e80 FixedQueue<class ParseNode *, 256>::FixedQueue<class ParseNode *, 256>
// SYNTHETIC: LEGOBATMAN 0x00591ea0 FixedQueue<class ParseNode *, 256>::Add
// SYNTHETIC: LEGOBATMAN 0x00591ed0 FixedQueue<class ParseNode *, 256>::Remove
// SYNTHETIC: LEGOBATMAN 0x00591f00 FixedQueue<class ParseNode *, 256>::IsEmpty
// SYNTHETIC: LEGOBATMAN 0x00591f20 CSListHeader<class ParseNode>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x005923a0 BaseThing::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x005913a0
#if 0
ThingManager::~ThingManager();
#endif
// SYNTHETIC: LEGOBATMAN 0x005924a0 ParseNodeList::ParseNodeList

// Breadth first.
// FUNCTION: LEGOBATMAN 0x005924b0
ParseNode *ParseNode::Find(TFixedString<32> key) {
  FixedQueue<ParseNode *, 256> queue;
  queue.Add(this);
  do {
    ParseNode *node = queue.Remove();
    if (node->ToString() == key) {
      return node;
    }
    for (ParseNode *child = node->children.First(); child;
         child = child->Next()) {
      queue.Add(child);
    }
  } while (!queue.IsEmpty());
  return NULL;
}

// SYNTHETIC: LEGOBATMAN 0x00592590 CSListHeader<class ParseNode>::Add
// SYNTHETIC: LEGOBATMAN 0x005925a0 TFixedString<32>::TFixedString<32>(void)
// SYNTHETIC: LEGOBATMAN 0x005925f0 TFixedString<32>::TFixedString<32>(char const *)
// SYNTHETIC: LEGOBATMAN 0x00592640 TFixedString<32>::TFixedString<32>(class TFixedString<32> const &)
// SYNTHETIC: LEGOBATMAN 0x005926a0 TFixedString<256>::TFixedString<256>(char const *)
// SYNTHETIC: LEGOBATMAN 0x005926f0 TFixedString<256>::TFixedString<256>(class TFixedString<256> const &)

// SYNTHETIC: LEGOBATMAN 0x00592840 ParseNode::`scalar deleting destructor'

int NuFileOpen(char *path, int mode);
void NuFileClose(int file);
char NuFilePeekCharUnk006deb50(int file);
f32 NuAToF(char *string);
int NuAToI(const char *s);

// FUNCTION: LEGOBATMAN 0x00592870
ParseNode::ParseNode(ISerialise *serialise) {
  name = "";
  object = serialise;
  if (serialise && !TreeParser::IsLoading()) {
    serialise->SerialiseParseTree(*this);
  }
}

// FUNCTION: LEGOBATMAN 0x00592930
ParseNode *ParseNode::Add(ISerialise *serialise) {
  ParseNode *node = new ParseNode(serialise);
  node->parent = this;
  children.Add(node, NULL);
  return node;
}

// FUNCTION: LEGOBATMAN 0x005929c0
ParseNode *ParseNode::Add(char *text) {
  ParseNode *node = new ParseNode(text);
  node->parent = this;
  children.Add(node, NULL);
  return node;
}

// Fills the list from the children of the node called label, or adds such a
// node for the list.
// FUNCTION: LEGOBATMAN 0x00592a10
void ParseNode::SerialiseList(char *label, ISerialiseList &list) {
  if (TreeParser::IsLoading()) {
    TFixedString<32> key(label);
    ParseNode *node = Find(key);
    if (node) {
      list.Clear();
      for (ParseNode *child = node->children.First(); child;
           child = child->Next()) {
        child->object->SetParent(object);
        list.InsertAfter(child->object, NULL);
      }
    }
  } else {
    ParseNode *node = Add(label);
    for (ISerialise *entry = list.First(); entry; entry = entry->Next()) {
      node->Add(entry);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00593080
void TreeParser::ReadObjects(ParseNode &parent) {
  GetNextWord(NULL);
  ParseNode *node = AddNewObject(word, parent);
  GetNextWord(NULL);
  while (word == "begin") {
    ReadObjects(*node);
    GetNextWord(NULL);
    if (word == "end" && node->object) {
      node->object->SerialiseParseTree(*node);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00593120
void TreeParser::Serialise(char *label, PointF &value) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value);
  }
}

// FUNCTION: LEGOBATMAN 0x00593180
void TreeParser::Serialise(char *label, FixedString &value) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value);
  }
}

// FUNCTION: LEGOBATMAN 0x005931b0
void TreeParser::Serialise(char *label, i32 &value, char **names) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value, names);
  }
}

// FUNCTION: LEGOBATMAN 0x005931e0
void TreeParser::Serialise(char *label, i32 &value) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value);
  }
}

// FUNCTION: LEGOBATMAN 0x00593220
void TreeParser::Serialise(char *label, f32 &value) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value);
  }
}

// FUNCTION: LEGOBATMAN 0x00593260
void TreeParser::Serialise(char *label, u32 &value) {
  if (SerialiseIn()) {
    SerialiseSkipLabel(label);
    Read(value);
  }
}

// FUNCTION: LEGOBATMAN 0x00593290
i32 TreeParser::Load(char *path) {
  root.children.Clear();
  file = NuFileOpen(path, 0);
  if (!file) {
    TFixedString<256> full(directory);
    full.Append(path);
    file = NuFileOpen(full.Data(), 0);
  }
  if (file) {
    loading = true;
    line = 1;
    column = 0;
    file_name = path;
    while (NuFilePeekCharUnk006deb50(file) >= 0) {
      GetNextWord(NULL);
      while (word.Length() > 0) {
        if (word == "begin") {
          ReadObjects(root);
        }
        GetNextWord(NULL);
      }
    }
    NuFileClose(file);
  }
  return file;
}

// The places of these three in the exe say that they called something of this
// object and that the call was optimised out; which isn't known.
// FUNCTION: LEGOBATMAN 0x00593450
void Unk_00593450(void) {
  if (0) {
    ((TreeParser *)NULL)->Load(NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x00593460
void Unk_00593460(void) {
  if (0) {
    ((TreeParser *)NULL)->Load(NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x00593470
void Unk_00593470(void) {
  if (0) {
    ((TreeParser *)NULL)->Load(NULL);
  }
}

// Words end at blanks, commas, semicolons and line ends, except in quotes.
// FUNCTION: LEGOBATMAN 0x00592b00
void TreeParser::GetNextWord(FixedString *out) {
  bool done;
  i32 c;
  word = "";
  if (file != 0 && NuFilePeekCharUnk006deb50(file) >= 0) {
    done = false;
    // The read stands before the loop and at its end. The compiler folds the
    // two into one after it has chosen registers and placed the loop padding.
    c = ReadChar();
    for (;;) {
      if (c == '"') {
        c = ReadChar();
        while (c != '"') {
          word.Append((char)c);
          c = ReadChar();
        }
        c = ReadChar();
      }
      if (c == ' ' || c == ',' || c <= 13 || c == ';') {
        if (word.Length() > 0) {
          done = true;
        } else if (c == ',') {
          done = true;
        }
      } else {
        word.Append((char)c);
      }
      if (c == '\n') {
        line++;
        column = 0;
      }
      if (NuFilePeekCharUnk006deb50(file) < 0 || done) {
        break;
      }
      c = ReadChar();
    }
  }
  if (out != 0) {
    *out = word;
  }
}

// FUNCTION: LEGOBATMAN 0x00592cf0
f32 TreeParser::GetNextFloat() {
  GetNextWord(NULL);
  return NuAToF(word.Data());
}

// FUNCTION: LEGOBATMAN 0x00592d10
i32 TreeParser::GetNextInt() {
  GetNextWord(NULL);
  return NuAToI(word.Data());
}

// FUNCTION: LEGOBATMAN 0x00592d30
ParseNode *TreeParser::AddNewObject(FixedString &type, ParseNode &parent) {
  ParseNode *node;
  ISerialise *object = GetNewObject(&type, NULL);
  if (object) {
    node = parent.Add(object);
    if (node) {
      goto done;
    }
  }
  if (type == root.name) {
    node = &root;
  } else {
    node = parent.Add(type.Data());
  }
done:
  if (node->object) {
    node->object->Serialise(*this);
  }
  return node;
}

// FUNCTION: LEGOBATMAN 0x00592da0
void TreeParser::Read(PointF &value) {
  value.x = GetNextFloat();
  value.y = GetNextFloat();
}

// FUNCTION: LEGOBATMAN 0x00592de0
void TreeParser::Read(FixedString &value) { GetNextWord(&value); }

// The value is the index of the word in names.
// FUNCTION: LEGOBATMAN 0x00592df0
void TreeParser::Read(i32 &value, char **names) {
  GetNextWord(NULL);
  for (i32 i = 0; *names[i]; i++) {
    if (word == names[i]) {
      value = i;
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00592e50
void TreeParser::Read(i32 &value) { value = GetNextInt(); }

// FUNCTION: LEGOBATMAN 0x00592e80
void TreeParser::Read(f32 &value) { value = GetNextFloat(); }

// A colour, written as alpha, blue, green, red.
// FUNCTION: LEGOBATMAN 0x00592eb0
void TreeParser::Read(u32 &value) {
  i32 a = GetNextInt();
  i32 b = GetNextInt();
  i32 c = GetNextInt();
  i32 d = GetNextInt();
  value = (((((a << 8) | (d & 0xff)) << 8) | (c & 0xff)) << 8) | (b & 0xff);
}

// FUNCTION: LEGOBATMAN 0x00592f50
void TreeParser::SerialiseSkipLabel(char *label) {
  GetNextWord(NULL);
  if (word != label) {
    Unk_00590bc0(file_name.Data(), line, GetCurrentWordStartColumn(), label,
                 word.Data());
  }
}

// GLOBAL: LEGOBATMAN 0x00a93ff0
bool TreeParser::loading = false;
// GLOBAL: LEGOBATMAN 0x00a93ff8
i32 g_unk00a93ff8 = 0;
// GLOBAL: LEGOBATMAN 0x00a93ffc
ThingManager *theThingManager = 0;
