#pragma once
// gameapi/edtools: EdRef (saga gameapi_edtools_types.h), shared by the
// EdRef* files.

#include "../../nu2api/nucore/common.h"
#include "../cslist_unk.h"
#include "../gameapi_types.h"
#include "../memorymanager_unk.h"
#include <stddef.h>

struct EdControl;
class EdStream;

// GLOBAL: LEGOBATMAN 0x02a125cc
extern MemoryManager *g_unk02a125cc;

struct EdRef : public CSListLink<EdRef> { // links at 0x04
  static void *operator new(size_t, void *memory) throw() { return memory; }
  static void *operator new(size_t size) {
    return g_unk02a125cc->_AllocPool(size, 1, "EdRef", 0);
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
