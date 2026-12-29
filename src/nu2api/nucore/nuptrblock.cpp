// Blocks of data with a table of the pointers to relocate.

#include "common.h"

// FUNCTION: LEGOBATMAN 0x006d6480
void *NuPtrBlockFix(void *block) {
  unsigned int buf;
  unsigned int ptr;
  void *start;
  int count;
  int i;

  start = (char *)block + 4;
  buf = *(unsigned int *)block + (unsigned int)block;
  count = *(int *)buf;
  buf += 4;

  for (i = 0; i < count; i++) {
    ptr = *(unsigned int *)buf + buf;
    if (*(unsigned int *)ptr != 0)
      *(unsigned int *)ptr = *(unsigned int *)ptr + ptr;
    buf += 4;
  }

  return start;
}

// FUNCTION: LEGOBATMAN 0x006d64c0
void NuPtrBlockRelocate(void *block, unsigned int base) {
  unsigned int buf;
  unsigned int ptr;
  int count;
  int i;

  buf = *(unsigned int *)block + (unsigned int)block;
  count = *(int *)buf;
  buf += 4;

  for (i = 0; i < count; i++) {
    ptr = *(unsigned int *)buf + buf;
    if (*(unsigned int *)ptr != 0)
      *(unsigned int *)ptr = *(unsigned int *)ptr + base;
    buf += 4;
  }
}
