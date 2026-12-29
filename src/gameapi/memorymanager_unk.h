#pragma once
// gameapi: the block allocator of the editor, the bug pit and the cutscenes.
// The class and member function names are the Mac's; the header's is not known.

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nucore/common.h"
#include <stddef.h>

class MemoryManager {
public:
  enum { POOLS = 139 }; // pool i holds blocks of (i + 1) * 32 bytes

  // In front of a block while debugging is on, with 16 bytes of trash after it.
  struct dbgHeader { // size 0x10
    i32 size : 31;
    i32 has_line : 1; // name is a source file, not a type
    const char *name;
    dbgHeader *next;
    dbgHeader *previous;
  };

  struct PoolBlock {
    PoolBlock *next;
  };

  struct FreeBlock {
    FreeBlock *next;
    u32 size;
  };

  MemoryManager();
  void Initialise(VARIPTR &buffer, VARIPTR &end, i32 size);
  i32 MemoryRemaining();
  void Halt(const char *message) const;
  u32 HeaderSize() const;
  u32 TrashSize() const;
  i32 AddToFreeList(void *memory, u32 size);
  char *RemFreeMemory(u32 size);
  void Print2d(f32 x, f32 y, char *text, f32 scale, u32 colour);
  void RenderTypes();
  void Defrag(i32 max_blocks);
  void CheckBounds(dbgHeader *header) const;
  void RenderMemory();
  void VerifyAlloc();
  void AddHeader(void *memory, u32 size, const char *name, i32 line);
  void RemoveAlloc(void *memory, u32 size);

  char *AllocMem(u32 size, i32 align, i32 clear);
  char *_AllocMem(u32 size, i32 align, i32 clear);
  char *_AllocPool(u32 size, i32 clear, const char *name, i32 line);

  void FreePool(void *memory, u32 size, bool to_free_list) {
    if (memory == NULL) {
      return;
    }
    i32 rounded = (((i32)size - 1 > 0 ? (i32)size - 1 : 0) / 32 + 1) * 32;
    i32 index = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    RemoveAlloc(memory, rounded);
    if (index < POOLS && !to_free_list) {
      ((PoolBlock *)memory)->next = pools[index];
      pools[index] = (PoolBlock *)memory;
      pool_blocks++;
      pool_counts[index]++;
      return;
    }
    i32 freed = AddToFreeList(memory, rounded);
    if (freed > largest_free) {
      largest_free = freed;
    }
  }

  i32 pool_blocks;         // 0x000
  i32 largest_free;        // 0x004
  FreeBlock *free_list;    // 0x008, by address
  i32 pool_counts[POOLS];  // 0x00c
  VARIPTR own_buffer;      // 0x238
  VARIPTR own_buffer_end;  // 0x23c
  VARIPTR *buffer;         // 0x240
  VARIPTR *buffer_end;     // 0x244
  VARIPTR last;            // 0x248
  i32 used;                // 0x24c
  i32 remaining;           // 0x250
  bool debug;              // 0x254
  PoolBlock *pools[POOLS]; // 0x258
  dbgHeader *allocs;       // 0x484
  dbgHeader *verified;     // 0x488
  dbgHeader *checked;      // 0x48c
};
