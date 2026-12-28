#pragma once
// gameapi/edtools: EdRef (saga gameapi_edtools_types.h), shared by the
// EdRef* files.

#include "../../nu2api/nucore/common.h"
#include "../gameapi_types.h"
#include <stddef.h>

struct EdControl;
class EdStream;

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

struct ChainNodeB {
  ChainNodeB *next;
};

inline void ChainOwnerB::Release(ChainNodeB *node, i32 size, char keep) {
  if (node == NULL) {
    return;
  }
  i32 rounded = ((size - 1 > 0 ? size - 1 : 0) / 32 + 1) * 32;
  i32 index = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
  Unlink((char *)node, rounded);
  if (index < 0x8b && !keep) {
    node->next = bucket[index];
    bucket[index] = node;
    count++;
    bucket_count[index]++;
    return;
  }
  i32 used = Fn590ca0(node, rounded);
  if (used > peak) {
    peak = used;
  }
}

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *Next() { return next; }
  T *Previous() { return previous; }

  T *next;
  T *previous;
};

struct EdRef : public CSListLink<EdRef> { // links at 0x04
  static void *operator new(size_t, void *memory) throw() { return memory; }
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdRef", 0);
  }
  EdRef() throw() {}
  EdRef(char *type_name, char *member_name, i32 offset, i32 member_size,
        i32 member_attributes, EdControl *member_control, i32 group);

  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);

  i32 HasFlags(i32 mask);
  void CheckType(i32 requested_type);
  i32 GetTypeSize(i32 requested_type, i32 data_size);
  void Serialise(EdStream &stream, i32 *class_mapping);
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
  i32 SetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
  void GetConvertedData(void *object, i32 requested_type, void *data,
                        i32 data_size);

  i32 type_id;           // 0x0c
  char *name;            // 0x10
  i32 member_offset;     // 0x14
  i32 size;              // 0x18
  i32 attributes;        // 0x1c
  EdControl *control;    // 0x20
  i32 replication_group; // 0x24
};
