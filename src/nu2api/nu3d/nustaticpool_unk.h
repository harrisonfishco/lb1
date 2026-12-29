// A fixed number of slots with one "occupied" bit each; objects are placed in a
// slot with `new (pool) T`. The name is the Mac's.

#pragma once

#include "../nucore/common.h"

#include <string.h>

template <class T, int N> struct NuStaticPool {
  T items[N];
  i8 occupied[(N + 7) / 8];
  i32 cursor;

  NuStaticPool();
  bool Contains(const T *item) const;
  bool IsOccupied(i32 index) const;
  void SetOccupied(i32 index, bool set);
  void Free(T *item);
  T *Alloc();
};

// Out of the class: the members' order in the object needs it.
template <class T, int N> NuStaticPool<T, N>::NuStaticPool() {
  memset(occupied, 0, sizeof(occupied));
  cursor = 0;
}

template <class T, int N>
bool NuStaticPool<T, N>::Contains(const T *item) const {
  i32 index = item - items;
  return index >= 0 && index < N;
}

template <class T, int N> bool NuStaticPool<T, N>::IsOccupied(i32 index) const {
  return (occupied[index >> 3] >> (index & 7)) & 1;
}

template <class T, int N>
void NuStaticPool<T, N>::SetOccupied(i32 index, bool set) {
  i32 bit = index & 7;
  if (set) {
    occupied[index >> 3] |= 1 << bit;
  } else {
    occupied[index >> 3] &= ~(1 << bit);
  }
}

template <class T, int N> void NuStaticPool<T, N>::Free(T *item) {
  i32 index = item - items;
  SetOccupied(index, false);
  cursor = index;
}

template <class T, int N> T *NuStaticPool<T, N>::Alloc() {
  i32 i;
  for (i = cursor; i < N; i++) {
    if (!IsOccupied(i)) {
      SetOccupied(i, true);
      cursor = (i + 1) % N;
      return &items[i];
    }
  }
  for (i = 0; i < cursor; i++) {
    if (!IsOccupied(i)) {
      SetOccupied(i, true);
      cursor = (i + 1) % N;
      return &items[i];
    }
  }
  return 0;
}

template <class T, int N>
inline void *operator new(size_t size, NuStaticPool<T, N> &pool) {
  return pool.Alloc();
}
