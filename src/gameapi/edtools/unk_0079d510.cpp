// gameapi/edtools, file unknown: EdRef (saga edtoolsall.cpp), between
// edstring.cpp and edspecial.cpp.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "edref_unk.h"
#include "edtools_types.h"

// saga: EdType (0x10 bytes here).
struct EdType {
  char *name;          // 0x0
  i32 size;            // 0x4
  void (*serialise)(); // 0x8
  void (*extra)();     // 0xc

  void Serialise(EdStream &stream);
};

typedef void (*EdTypeSerialiseFn)(EdStream &stream, void *data, i32 size,
                                  i32 count);

// theRegistry's type table.
// GLOBAL: LEGOBATMAN 0x009a9308
EdType *g_unk009a9308;
// GLOBAL: LEGOBATMAN 0x009a9328
i32 g_unk009a9328;
// GLOBAL: LEGOBATMAN 0x02a125fc
i32 g_unk02a125fc; // a type id accepted for g_unk02a12600 (saga: VuVec)
// GLOBAL: LEGOBATMAN 0x02a12600
i32 g_unk02a12600; // saga: EdType_NuVec

void Unk_007958e0(void); // empty in the release build

static inline EdType *GetType(i32 id) {
  if (id >= 0 && id < g_unk009a9328)
    return &g_unk009a9308[id];
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079d510
void EdRef::CheckType(i32 requested_type) {
  if (requested_type == type_id ||
      (type_id == g_unk02a12600 && requested_type == g_unk02a125fc))
    return;
  EdType *requested = GetType(requested_type);
  EdType *own = GetType(type_id);
  ((i32 (*)(char *, ...))Unk_007958e0)(requested->name, own->name);
}

// FUNCTION: LEGOBATMAN 0x0079d580
i32 EdRef::GetTypeSize(i32 requested_type, i32 data_size) {
  CheckType(requested_type);
  i32 type_size = size;
  if (type_size <= 0)
    type_size = GetType(type_id)->size;
  if (data_size > 0 && type_size > data_size)
    type_size =
        ((i32 (*)(char *, ...))Unk_007958e0)(GetType(type_id)->name, type_size);
  return type_size;
}

// FUNCTION: LEGOBATMAN 0x0079d600
inline void EdRef::GetMemberData(void *object, i32 requested_type, void *data,
                                 i32 data_size) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(data, member, type_size);
  }
}

// FUNCTION: LEGOBATMAN 0x0079d640
void EdRef::SetMemberData(void *object, i32 requested_type, void *data,
                          i32 data_size, i16 *changed) {
  void *member = (u8 *)object + member_offset;
  i32 type_size = GetTypeSize(requested_type, data_size);
  if (member != 0) {
    if (attributes & 0x40000000)
      member = *(void **)member;
    NuMemCpy(member, data, type_size);
  }
}

typedef void (*EdTypeConvertFn)(i32 type, void *data, i32 size, void *source,
                                i32 source_size);

struct EdRefConverted : EdRef {
  void GetConvertedData(void *object, i32 requested_type, void *data,
                        i32 data_size);
};

// FUNCTION: LEGOBATMAN 0x0079d680
void EdRefConverted::GetConvertedData(void *object, i32 requested_type,
                                      void *data, i32 data_size) {
  if (type_id == requested_type) {
    GetMemberData(object, requested_type, data, data_size);
  } else {
    char buffer[0x80];
    EdType *own = GetType(type_id);
    EdType *requested = GetType(requested_type);
    GetMemberData(object, type_id, buffer, sizeof(buffer));
    if (own->extra != 0)
      ((EdTypeConvertFn)own->extra)(requested_type, data, requested->size,
                                    buffer, own->size);
    else
      ((i32 (*)(char *, ...))Unk_007958e0)(own->name, requested->name);
  }
}

struct EdTypeAlias {
  char *name;
  char *type_name;
};

struct EdClass;
struct EdClassInterface;

struct EdObjectNotifier {
  virtual void NotifyCreateObject(void *object, EdClass *object_class,
                                  void *source, i32 index, i32 context,
                                  i32 flags) = 0;
  virtual void NotifyDestroyObject(void *object, EdClass *object_class,
                                   i32 index, i32 flags) = 0;
  virtual void NotifyDefunctObject(void *object, EdClass *object_class,
                                   i32 flags) = 0;
  virtual void NotifyReviveObject(void *object, EdClass *object_class,
                                  i32 flags) = 0;
};

// theRegistry (0x009a92f0), only the fields this file touches.
struct EdRegistry {
  u8 pad0[0x18];
  EdType *types;                        // 0x18
  EdClass *classes;                     // 0x1c
  EdTypeAlias *aliases;                 // 0x20
  EdObjectNotifier **notifiers;         // 0x24
  i32 (*create_object_guid)(i32 flags); // 0x28
  u8 pad2c[0x38 - 0x2c];
  i32 type_count; // 0x38
  u8 pad3c[0x40 - 0x3c];
  i32 class_count; // 0x40
  u8 pad44[4];
  i32 alias_count; // 0x48
  i32 notifier_cap;
  i32 notifier_count; // 0x50

  void RegisterBaseTypes();
  void *CreateObject(EdClassInterface *object_interface, void *source,
                     i32 index, i32 guid, i32 flags);
  void DestroyObject(EdClassInterface *object_interface, void *object,
                     i32 index, i32 flags);
  void NotifyCreateObject(void *object, EdClass *object_class, void *source,
                          i32 index, i32 context, i32 flags);
  void NotifyDestroyObject(void *object, EdClass *object_class, i32 index,
                           i32 flags);
  void NotifyReviveObject(void *object, EdClass *object_class, i32 flags) {
    for (i32 i = 0; i < notifier_count; i++) {
      notifiers[i]->NotifyReviveObject(object, object_class, flags);
    }
  }
  i32 RegisterType(char *name, i32 size, void (*serialise)(), void (*extra)()) {
    i32 index = type_count++;
    EdType *type = &types[index];
    type->name = name;
    type->size = size;
    type->serialise = serialise;
    type->extra = extra;
    return index;
  }
  void RegisterAlias(char *name, char *type_name) {
    EdTypeAlias *alias = &aliases[alias_count++];
    alias->name = name;
    alias->type_name = type_name;
  }
};

void SerialiseChar(EdStream &stream, void *data, i32);
void SerialiseShort(EdStream &stream, void *data, i32);
void FUN_00799230(i32 type, void *dst, i32 unused, void *src);
void SerialiseConvertedInt(EdStream &stream, void *data, i32 unused, i32 type);
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size);
void Unk_0079d2f0(EdStream &stream, void *data, i32);
void Unk_0079d310(EdStream &stream, void *data, i32);
void SerialiseString(EdStream &stream, void *data, i32 count);
void Unk_00799380(EdStream &stream, void *data, i32);
void Unk_007993a0(EdStream &stream, void *data, i32);
void FUN_00799300(EdStream &stream, void *data, i32);
void FUN_00799320(EdStream &stream, void *data, i32);
void FUN_00799340(EdStream &stream, void *data, i32);

// GLOBAL: LEGOBATMAN 0x02a125d8
extern i32 g_unk02a125d8;
// GLOBAL: LEGOBATMAN 0x02a125dc
i32 g_unk02a125dc;
// GLOBAL: LEGOBATMAN 0x02a125e0
i32 g_unk02a125e0;
// GLOBAL: LEGOBATMAN 0x02a125e4
i32 g_unk02a125e4;
// GLOBAL: LEGOBATMAN 0x02a125e8
i32 g_unk02a125e8;
// GLOBAL: LEGOBATMAN 0x02a125ec
i32 g_unk02a125ec;
// GLOBAL: LEGOBATMAN 0x02a125f0
i32 g_unk02a125f0;
// GLOBAL: LEGOBATMAN 0x02a125f4
i32 g_unk02a125f4;
// GLOBAL: LEGOBATMAN 0x02a125f8
i32 g_unk02a125f8;
// GLOBAL: LEGOBATMAN 0x02a12604
i32 g_unk02a12604;

struct Unk_0079d770_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079d770_s();
};

// FUNCTION: LEGOBATMAN 0x0079d770
Unk_0079d770_s::Unk_0079d770_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079d780
void EdRegistry::RegisterBaseTypes() {
  g_unk02a125d8 = RegisterType("Char", 1, ((void (*)())SerialiseChar), 0);
  g_unk02a125dc = RegisterType("Short", 2, ((void (*)())SerialiseShort),
                               ((void (*)())FUN_00799230));
  g_unk02a125e0 = RegisterType("Int", 4, ((void (*)())SerialiseConvertedInt),
                               ((void (*)())Unk007992a0));
  g_unk02a125e4 = RegisterType("Int64", 8, ((void (*)())Unk_0079d2f0), 0);
  g_unk02a125e8 = RegisterType("Float", 4, ((void (*)())Unk_0079d310), 0);
  g_unk02a125ec =
      RegisterType("Enum", 4, ((void (*)())SerialiseConvertedInt), 0);
  g_unk02a125f0 = RegisterType("String", -1, ((void (*)())SerialiseString), 0);
  g_unk02a125f4 = RegisterType("Colour3", 12, ((void (*)())Unk_00799380), 0);
  g_unk02a125f8 = RegisterType("NuHSpecial", 12, ((void (*)())Unk_007993a0), 0);
  g_unk02a125fc = RegisterType("Vec3", 12, ((void (*)())FUN_00799300), 0);
  g_unk02a12600 = RegisterType("Vec4", 16, ((void (*)())FUN_00799320), 0);
  g_unk02a12604 = RegisterType("Mtx", 64, ((void (*)())FUN_00799340), 0);
  RegisterAlias("NuVec", "Vec3");
  RegisterAlias("VuVec", "Vec4");
  RegisterAlias("NuMtx", "Mtx");
  RegisterAlias("VuMtx", "Mtx");
}

#include <stddef.h>
#include <string.h>

// GLOBAL: LEGOBATMAN 0x009a92f0
extern EdRegistry theRegistry;
// theLevelEditor (unk_0079e2d0.cpp), as far as this file needs it.
class LevelEditor {
public:
  u8 unknown_00[0x25];
  u8 destroying_objects; // 0x25
};
extern LevelEditor g_unk02a126a8;

// LB1 view of the editor object-class interface (saga EdClassInterface).
struct EdClassInterface {
  virtual ~EdClassInterface();
  virtual void ClearLevel(i32);
  virtual void Flush();
  virtual i32 GetNumObjects();
  virtual void *GetNextObject(void *object);
  virtual void *CreateObject(void *data, i32 index, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void DefunctObject(void *object);
  virtual void ReviveObject(void *object);
  virtual void SetObjectGuid(void *object, i32 guid);
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void SerialiseObject(EdStream &stream, void *object);

  EdClass *object_class; // 0x4
};

struct EdCreatedObject {
  u8 pad0[8];
  u32 flags; // 0x8
};

struct EdDefunctListEntry {
  EdDefunctListEntry *next;     // 0x0
  EdDefunctListEntry *previous; // 0x4
  EdClass *object_class;        // 0x8
  void *object;                 // 0xc
};

struct EdDefunctList {
  EdDefunctListEntry *first; // 0x0
  EdDefunctListEntry *last;  // 0x4
  i32 count;                 // 0x8

  void Remove(EdDefunctListEntry *entry) {
    if (entry->next != NULL)
      entry->next->previous = entry->previous;
    else
      last = entry->previous;
    if (entry->previous != NULL)
      entry->previous->next = entry->next;
    else
      first = entry->next;
    entry->next = NULL;
    entry->previous = NULL;
    count--;
  }

  void ReviveAll(i32 flags);
};

struct EdMember {
  void *object;     // 0x0
  EdRef *reference; // 0x4
};

#define EDREF_ATTR_CLASS 0x80000000
#define EDREF_ATTR_NOT_IN_STATE 0x400000
#define EDREF_ATTR_NOT_IN_FILE 0x10000000

struct EdRefList {
  void *vtable; // 0x0
  EdRef *first; // 0x4
  EdRef *last;  // 0x8
  i32 count;    // 0xc

  void Append(EdRef *item) {
    item->next = NULL;
    item->previous = last;
    if (last != NULL)
      last->next = item;
    last = item;
    if (first == NULL)
      first = item;
    count++;
  }
};

struct EdClass {     // size 0x28
  char *name;        // 0x0
  i32 flags;         // 0x4
  EdRefList members; // 0x8
  u8 pad18[0x24 - 0x18];
  EdClassInterface *object_interface; // 0x24

  void SerialiseObject(EdStream &stream, void *object);
  void CopyObject(void *destination, void *source);
  void AddType(EdRef *member);
  i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count,
                       i32 capacity);
  EdRef *FindTypeRef(char *member_name, i32 recursive);
  EdRef *FindTypeRef(i32 attributes, i32 recursive);
  i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
  i32 SerialiseObjectHeader(EdStream &stream, void *object);
};

static inline EdClass *GetClass(i32 id) {
  if (id >= 0 && id < theRegistry.class_count)
    return &theRegistry.classes[id];
  return 0;
}

static inline i32 EdStreamIncludesMember(EdStream &stream, EdRef *member) {
  i32 result = 1;
  if (stream.flags & EDREF_ATTR_NOT_IN_STATE) {
    if (member->attributes & EDREF_ATTR_NOT_IN_STATE)
      result = 0;
  } else {
    if (member->attributes & EDREF_ATTR_NOT_IN_FILE)
      result = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0079da20
void *EdRegistry::CreateObject(EdClassInterface *object_interface, void *source,
                               i32 index, i32 guid, i32 flags) {
  if (guid == 0 && create_object_guid != NULL &&
      object_interface->object_class != NULL &&
      (object_interface->object_class->flags & 0x100000)) {
    guid = create_object_guid(flags);
  }
  void *object = object_interface->CreateObject(source, index, flags);
  if (object != NULL) {
    if (flags & 8)
      static_cast<EdCreatedObject *>(object)->flags |= 0x10000000;
    object_interface->SetObjectGuid(object, guid);
    if (!(flags & 2)) {
      NotifyCreateObject(object, object_interface->object_class, source, index,
                         guid, flags);
    }
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x0079dac0
void EdRegistry::DestroyObject(EdClassInterface *object_interface, void *object,
                               i32 index, i32 flags) {
  g_unk02a126a8.destroying_objects = 1;
  if (object != NULL) {
    if (!(flags & 2)) {
      NotifyDestroyObject(object, object_interface->object_class, index, flags);
    }
    object_interface->DestroyObject(object, flags);
  }
  g_unk02a126a8.destroying_objects = 0;
}

struct Unk0079db10_s {
  i32 i0;
  i32 i4;
};

// FUNCTION: LEGOBATMAN 0x0079db10
Unk0079db10_s *__fastcall FUN_0079db10(Unk0079db10_s *p) {
  if (p != NULL) {
    p->i0 = 0;
    p->i4 = 0;
  }
  return p;
}

// FUNCTION: LEGOBATMAN 0x0079db30
void EdDefunctList::ReviveAll(i32 flags) {
  for (EdDefunctListEntry *entry = first; entry != NULL; entry = first) {
    entry->object_class->object_interface->ReviveObject(entry->object);
    if (!(flags & 2)) {
      theRegistry.NotifyReviveObject(entry->object, entry->object_class, flags);
    }
    Remove(entry);
    delete entry;
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079dc00
void EdType::Serialise(EdStream &stream) {
  if (stream.BeginBlock("Type")) {
    stream.SerialiseString(&name);
    stream.SerialiseBuffer(&size, sizeof(size), 1);
    stream.EndBlock();
  }
}

// FUNCTION: LEGOBATMAN 0x0079dc50
void EdClass::SerialiseObject(EdStream &stream, void *object) {
  if (stream.BeginBlock("Object") == NULL)
    return;
  if (object != NULL) {
    u8 data[256];
    for (EdRef *member = members.first; member != NULL; member = member->next) {
      if (!EdStreamIncludesMember(stream, member))
        continue;
      if (member->attributes & EDREF_ATTR_CLASS) {
        EdClass *member_class = GetClass(member->type_id);
        member_class->SerialiseObject(stream, member->GetMemberObject(object));
      } else {
        EdType *type = GetType(member->type_id);
        i32 type_size = member->size > 0 ? member->size : type->size;
        if (stream.mode == 2) {
          member->GetMemberData(object, member->type_id, data, sizeof(data));
        }
        ((EdTypeSerialiseFn)type->serialise)(stream, data, type_size, -1);
        if (stream.mode == 1) {
          member->SetMemberData(object, member->type_id, data, sizeof(data),
                                NULL);
        }
      }
    }
    if (object_interface != NULL) {
      object_interface->SerialiseObject(stream, object);
    }
  }
  stream.EndBlock();
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079dde0
i32 EdClass::SerialiseObjectHeader(EdStream &stream, void *object) {
  u8 present = 0;
  if (stream.mode == 2 && object != NULL) {
    present = 1;
  }
  stream.SerialiseBuffer(&present, 1, 1);
  return present;
}

// FUNCTION: LEGOBATMAN 0x0079de20
void EdClass::CopyObject(void *destination, void *source) {
  for (EdRef *member = members.first; member != NULL; member = member->next) {
    if (member->attributes & 0x1800000)
      continue;
    if (member->attributes & EDREF_ATTR_CLASS) {
      EdClass *member_class = GetClass(member->type_id);
      void *source_member = member->GetMemberObject(source);
      void *destination_member = member->GetMemberObject(destination);
      member_class->CopyObject(destination_member, source_member);
    } else {
      u8 data[256];
      member->GetMemberData(source, member->type_id, data, sizeof(data));
      member->SetMemberData(destination, member->type_id, data, sizeof(data),
                            NULL);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079df00
void EdClass::AddType(EdRef *member) {
  members.Append(member);
  flags |= member->attributes & 0x17a;
  if (member->attributes & EDREF_ATTR_CLASS) {
    flags |= GetClass(member->type_id)->flags & 0x17a;
  }
}

// FUNCTION: LEGOBATMAN 0x0079df90
i32 EdClass::GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count,
                              i32 capacity) {
  i32 result = 0;
  if (count < capacity) {
    stream_classes[count] = this - theRegistry.classes;
    count++;
  }
  for (EdRef *member = members.first; member != NULL; member = member->next) {
    if (!(member->attributes & EDREF_ATTR_CLASS))
      continue;
    if (!EdStreamIncludesMember(stream, member))
      continue;
    GetClass(member->type_id)
        ->GetStreamClasses(stream, stream_classes, count, capacity);
    result = 1;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0079e040
EdRef *EdClass::FindTypeRef(char *member_name, i32 recursive) {
  for (EdRef *member = members.first; member != NULL; member = member->next) {
    if (member->attributes & EDREF_ATTR_CLASS) {
      if (recursive) {
        EdRef *reference =
            GetClass(member->type_id)->FindTypeRef(member_name, 1);
        if (reference != NULL)
          return reference;
      } else if (NuStrICmp(member->name, member_name) == 0) {
        return member;
      }
    } else if (NuStrICmp(member->name, member_name) == 0) {
      return member;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079e0c0
EdRef *EdClass::FindTypeRef(i32 attributes, i32 recursive) {
  for (EdRef *member = members.first; member != NULL; member = member->next) {
    if (member->attributes & EDREF_ATTR_CLASS) {
      if (recursive) {
        EdRef *reference =
            GetClass(member->type_id)->FindTypeRef(attributes, 1);
        if (reference != NULL)
          return reference;
      }
    } else if (member->attributes & attributes) {
      return member;
    }
  }
  return NULL;
}

struct Unk_0079e130_Entry {
  Unk_0079e130_Entry *next; // 0x0
  i32 unk4;
  EdString name; // 0x8

  char *Name() { return name.data != NULL ? name.data + 1 : NULL; }
};

struct Unk_0079e130_s {
  u8 pad0[0x18];
  Unk_0079e130_Entry *first; // 0x18

  Unk_0079e130_Entry *Unk_0079e130(const char *name);
};

// FUNCTION: LEGOBATMAN 0x0079e130
Unk_0079e130_Entry *Unk_0079e130_s::Unk_0079e130(const char *name) {
  Unk_0079e130_Entry *entry;
  for (entry = first; entry != NULL; entry = entry->next) {
    if (NuStrICmp(entry->Name(), name) == 0) {
      break;
    }
  }
  return entry;
}

// FUNCTION: LEGOBATMAN 0x0079e170
i32 EdClass::FindMember(EdMember *result, void *object, i32 attributes,
                        i32 recursive) {
  for (EdRef *member = members.first; member != NULL; member = member->next) {
    if (member->attributes & EDREF_ATTR_CLASS) {
      if (recursive) {
        EdClass *member_class = GetClass(member->type_id);
        void *member_object = member->GetMemberObject(object);
        if (member_class->FindMember(result, member_object, attributes, 1))
          return 1;
      }
    } else if (member->attributes & attributes) {
      result->object = object;
      result->reference = member;
      return 1;
    }
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings();
  void AddMenuItems(struct eduimenu_s *menu);
  void Serialise(EdStream &stream);
  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079e200
void EditorSettings::Serialise(EdStream &stream) {
  stream.SerialiseBuffer(&cursor_radius, sizeof(cursor_radius), 1);
  stream.SerialiseBuffer(&snap_terrain, sizeof(snap_terrain), 1);
}

#include "../../nu2api/nu3d/nuhspecial.h"

void NuSpecialClear(nuhspecial_s *special) throw();

class SpecialObject : public Placeable { // size 0x24
public:
  nuhspecial_s special; // 0x18
  SpecialObject();
  virtual const char *GetName() const;
  virtual f32 GetRadius() const;
  virtual void GetInitialTransform(struct VuMtx *out) const;
  virtual void SetInitialTransform(const struct VuMtx *matrix);
  virtual void GetCurrentTransform(struct VuMtx *out) const;
  virtual void SetCurrentTransform(const struct VuMtx *matrix);
  virtual void GetInitialPosition(struct VuVec *out) const;
  virtual void SetInitialPosition(const struct VuVec *position);
  virtual void GetCurrentPosition(struct VuVec *out) const;
  virtual void SetCurrentPosition(const struct VuVec *position);
  virtual void Render(const struct VuMtx *matrix) const;
  virtual nuhspecial_s *GetSpecial();
  virtual i32 Exists();
  virtual i32 GetNumMtls();
  virtual void *GetMtl(i32 index);
  virtual i32 GetVisibility() const;
  virtual void SetVisibility(i32 visible);
  virtual i32 GetCollision() const;
  virtual void SetCollision(i32 enabled);
};

// FUNCTION: LEGOBATMAN 0x0079e230
inline SpecialObject::SpecialObject() { NuSpecialClear(&special); }

// FUNCTION: LEGOBATMAN 0x0079e270
nuhspecial_s *SpecialObject::GetSpecial() { return &special; }

// SYNTHETIC: LEGOBATMAN 0x0079e280 SpecialObject::~SpecialObject

struct EdRefConstruct : EdRef {
  EdRefConstruct(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes,
                 EdControl *member_control, i32 group);
};

struct EdRefSpecialObject : EdRefConstruct {
  EdRefSpecialObject(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079e290
EdRefSpecialObject::EdRefSpecialObject(char *type_name, char *member_name,
                                       i32 offset, i32 member_size,
                                       i32 member_attributes,
                                       EdControl *member_control)
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)
void Unk_InlineUser_0079d600(EdRef *r, SpecialObject *o) {
  r->EdRef::GetMemberData(o, 0, o, 0);
  new SpecialObject;
  o->SpecialObject::~SpecialObject();
}
#pragma inline_depth()
