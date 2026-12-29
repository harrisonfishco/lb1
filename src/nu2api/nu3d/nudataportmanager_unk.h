// The data ports of the post filters: named slots that one filter fills and the
// next one reads. (saga-pc nucore/NuDataPortManager.h)

#pragma once

#include "../nucore/common.h"

struct NuDataPortEntry { // size 0xc
  NuDataPortEntry();
  ~NuDataPortEntry();
  i32 IsKey(i32 v);
  void Push(i32 key, void *value);
  void Release();
  i32 GetReferences();
  void SetData(void *value);
  void *GetData();

  void *data; // 0x00
  u32 hash;   // 0x04, of the name
  i32 refs;   // 0x08
};

class NuDataPortManager {
public:
  NuDataPortManager();
  ~NuDataPortManager();
  NuDataPortEntry *Release(i32 index);
  void SetData(i32 index, void *data);
  void *GetData(i32 index);
  i32 registerPort(char const *name, void *data);
  i32 FUN_00702340(char const *name);

  NuDataPortEntry ports[256];
};

// The Mac has the release as a member of its own, `unregister`. Here no copy of
// one exists, and the filter's members call the manager.
template <class T> class NuDataPort {
public:
  NuDataPort() : index(-1), manager(0) {}
  ~NuDataPort() {
    if (index >= 0)
      manager->Release(index);
  }
  void registerData(char const *name, T data, NuDataPortManager &mgr) {
    if (index >= 0)
      manager->Release(index);
    manager = &mgr;
    index = mgr.registerPort(name, data);
  }

  i32 index;                  // 0x00
  NuDataPortManager *manager; // 0x04
};
