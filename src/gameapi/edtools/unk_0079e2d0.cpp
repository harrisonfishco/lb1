// gameapi/edtools, file unknown (just before edspecial.cpp's anchor at
// 0x79e570): EdRefSpecialObject (saga edtoolsall.cpp).

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#include "../gameapi_types.h"
#include "edref_unk.h"
#include <stddef.h>
#include <string.h>

struct nuhspecial_s {
  void *scene;
  void *special;
  void *display_special;
};

// saga: SpecialObject; only the special is evidenced.
struct EDSPECIALOBJECT_s {
  u8 pad00[0x18];
  nuhspecial_s special; // 0x18
};

void NuSpecialClear(nuhspecial_s *special) throw();
void NuSpecialSetAppData(nuhspecial_s *sp, void *data) throw();
i32 NuSpecialGetCollision(nuhspecial_s *sp);
i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);
void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);
void NuSpecialSetVisibility(nuhspecial_s *sp, i32 on);

struct EdRefSpecialObject : EdRef {
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079e2d0
void EdRefSpecialObject::GetMemberData(void *object, i32 type, void *data,
                                       i32 size) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    *(nuhspecial_s *)data = special_object->special;
    break;
  case (i32)0x8000000a:
    *(i32 *)data = NuSpecialGetVisibilityFn(&special_object->special);
    break;
  case (i32)0x8000000b:
    *(i32 *)data = NuSpecialGetCollision(&special_object->special);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079e350
void EdRefSpecialObject::SetMemberData(void *object, i32 type, void *data,
                                       i32 size, i16 *changed) {
  EDSPECIALOBJECT_s *special_object = (EDSPECIALOBJECT_s *)object;
  CheckType(type);
  switch (member_offset) {
  case (i32)0x80000009:
    special_object->special = *(nuhspecial_s *)data;
    break;
  case (i32)0x8000000a:
    NuSpecialSetVisibility(&special_object->special, *(i32 *)data);
    break;
  case (i32)0x8000000b:
    NuSpecialSetCollision(&special_object->special, *(i32 *)data);
    break;
  }
}

// Types for the editor classes below (saga edlevelall.cpp / edlevelall.h);
// LB1's layouts, from the disassembly. Placeable is private to this file: its
// led_file is a byte here.
struct VuVec { // size 0x10
  union {
    struct {
      f32 x;
      f32 y;
      f32 z;
    };
    NUVEC xyz;
  };
  f32 w;
};

struct VuMtx {
  NUMTX matrix;
};

template <class T> class CSListLink {
public:
  CSListLink() {
    CSListLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
  T *next;
  T *previous;
};

template <class T> class CSList {
public:
  CSList() : first(NULL), last(NULL), count(0) {}
  T *First();
  T *Last();
  void Clear() {
    last = NULL;
    first = NULL;
    count = 0;
  }
  void InsertBefore(T *entry, T *position);
  void InsertAfter(T *entry, T *position);
  void Remove(T *entry);
  i32 Count();

  T *first;
  T *last;
  i32 count;
};

// GLOBAL: LEGOBATMAN 0x02a125bf
char Placeable_CurrentLedFile;

struct EdString { // size 0x4
  char *data;     // 0x0
  EdString() : data(NULL) {}
  void Assign(char const *text); // 0x798d60
};

class Placeable { // size 0x18
public:
  i16 scene_id;    // 0x04
  u8 led_file;     // 0x06
  i32 attributes;  // 0x08
  EdString name;   // 0x0c
  EdString params; // 0x10
  u32 reserved_14; // 0x14

  Placeable()
      : scene_id(0), led_file(Placeable_CurrentLedFile), attributes(0),
        reserved_14(0) {}
  virtual ~Placeable();
  virtual Placeable *Clone(i32) const { return NULL; }
  virtual void Reset() {}
  virtual const char *GetName() const {
    const char *value = name.data ? name.data + 1 : NULL;
    return value ? value : "No Name";
  }
  virtual void SetName(const char *value) {}
  virtual f32 GetRadius() const { return 1.0f; }
  virtual void Unk18() {}
  virtual void SetInitialTransform(const struct VuMtx *) {}
  virtual void GetCurrentTransform(struct VuMtx *) const {}
  virtual void SetCurrentTransform(const struct VuMtx *) {}
};

class SpecialObject : public Placeable { // size 0x24
public:
  __forceinline SpecialObject() { NuSpecialClear(&special); }
  nuhspecial_s special; // 0x18
};

class SceneObject : public SpecialObject { // size 0x2c
public:
  SceneObject();
  static void *operator new(size_t size);
  virtual ~SceneObject();
  i32 editor_owned; // 0x24
  i32 hidden;       // 0x28
};

template <class T> void CSList<T>::Remove(T *entry) {
  if (entry->next != NULL) {
    entry->next->previous = entry->previous;
  } else {
    last = entry->previous;
  }
  if (entry->previous != NULL) {
    entry->previous->next = entry->next;
  } else {
    first = entry->next;
  }
  entry->next = NULL;
  entry->previous = NULL;
  count--;
}

// GLOBAL: LEGOBATMAN 0x02a126cd
extern u8 g_unk02a126cd; // saga: theLevelEditor.destroying_objects

class SceneInstance : public SceneObject, public CSListLink<SceneInstance> {
public:
  SceneInstance();
  const char *GetName() const;
  __declspec(align(16)) VuMtx initial_transform; // 0x40
  VuMtx current_transform;                       // 0x80
  i32 visibility;                                // 0xc0
};

struct SceneInstanceList : public CSList<SceneInstance> {};

// The registered editor classes (saga EdClassInterface); only slot 1 is
// evidenced here.
class SceneClassInterface {
public:
  virtual void Unk00(void *object, i32 scene_id, i32 a, i32 b, i32 c, i32 d);
  virtual void DefunctObject(void *object, i32 scene_id, i32 a, i32 b);
};

// GLOBAL: LEGOBATMAN 0x009a9340
extern i32 g_unk009a9340;
// GLOBAL: LEGOBATMAN 0x009a9314
extern SceneClassInterface **g_unk009a9314;

class SceneObjectHelper {
public:
  virtual ~SceneObjectHelper();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void DestroyObject(void *object, i32 flags);
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24();
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Unk38();
  virtual void Unk3c();
  virtual void Unk40();
  virtual void Unk44();
  virtual void Unk48();
  virtual void Unk4c();
  virtual void ResetSlot(i32 index);
  void ClearScene();
  void LoadSlot(u32 slot);

  u32 unknown_04; // 0x04
  i32 scene_id;   // 0x08
  u32 unknown_0c[4];
  u32 slots_1c[32]; // 0x1c
  u32 slots_9c[32]; // 0x9c
  u32 unknown_11c[(0x148 - 0x11c) / 4];
  SceneInstanceList owned; // 0x148
};

// GLOBAL: LEGOBATMAN 0x009a9350
extern SceneObjectHelper theSceneObjectHelper;
// GLOBAL: LEGOBATMAN 0x00969630
extern NUMTX g_unk00969630;

// FUNCTION: LEGOBATMAN 0x0079e3d0
SceneObject::SceneObject() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 0;
}

// FUNCTION: LEGOBATMAN 0x0079e430
SceneInstance::SceneInstance() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 1;
  NuMtxCopyInline(&initial_transform.matrix.m00, &g_unk00969630.m00);
  NuMtxCopyInline(&current_transform.matrix.m00, &g_unk00969630.m00);
  visibility = 1;
}

// FUNCTION: LEGOBATMAN 0x0079e490
const char *SceneInstance::GetName() const {
  return name.data != NULL ? name.data + 1 : NULL;
}

// FUNCTION: LEGOBATMAN 0x0079e4c0
void SceneObjectHelper::ClearScene() {
  for (i32 index = 0; index < 32; index++) {
    ResetSlot(index);
    slots_1c[index] = 0;
    slots_9c[index] = 0;
  }
  SceneInstance *next;
  for (SceneInstance *instance = owned.first; instance != NULL;
       instance = next) {
    next = instance->next;
    if (instance->reserved_14 != 0) {
      g_unk02a126cd = 1;
      i32 scene = unknown_04;
      for (i32 index = 0; index < g_unk009a9340; index++) {
        g_unk009a9314[index]->DefunctObject(instance, scene, 0, 0);
      }
      DestroyObject(instance, 0);
      g_unk02a126cd = 0;
    }
  }
  owned.Clear();
}

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

void *SceneObject::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "SceneObject", 0);
}

struct PortalRefOut;
struct RiaScene;
i32 Unk_00719c70(RiaScene *scene);
void Unk_00719c90(PortalRefOut *out, RiaScene *scene, i32 idx);

struct SceneSlotEntry {
  RiaScene *scene; // 0x00
  u32 unknown_04[0x29];
};

// GLOBAL: LEGOBATMAN 0x02a1277c
extern SceneSlotEntry g_unk02a1277c[32];

// STUB: LEGOBATMAN 0x0079e570
void SceneObjectHelper::LoadSlot(u32 slot) {
  if (slot > 0x1f) {
    return;
  }
  RiaScene *scene = g_unk02a1277c[slot].scene;
  if (scene == NULL) {
    return;
  }
  i32 count = Unk_00719c70(scene);
  slots_9c[slot] = count;
  slots_1c[slot] = (u32)g_unk02a125cc->Alloc(
      count * 4, 1,
      (i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\edlevel\\"
            "edspecial.cpp",
      0x173);
  for (i32 index = 0; index < (i32)slots_9c[slot]; index++) {
    SceneObject *object = new SceneObject;
    ((SceneObject **)slots_1c[slot])[index] = object;
    Unk_00719c90((PortalRefOut *)&object->special, scene, index);
    object->attributes = 0x12400000;
    object->led_file = (char)slot;
    NuSpecialSetAppData(&object->special, object);
    i32 scene_id_copy = unknown_04;
    for (i32 client = 0; client < g_unk009a9340; client++) {
      g_unk009a9314[client]->Unk00(object, scene_id_copy, 0, 0, 0, 0);
    }
    unknown_11c[0]++;
  }
}

struct EdClass;

// theEdRegistry (0x799ce0 is NotifyDestroyObject, see unk_007994c0.cpp).
struct EdRegistryView {
  void NotifyDestroyObject(void *object, EdClass *object_class, i32 index,
                           i32 flags);
  void NotifyCreateObject(void *object, EdClass *object_class, void *source,
                          i32 index, i32 context, i32 flags);
};

// GLOBAL: LEGOBATMAN 0x009a92f0
extern EdRegistryView g_unk009a92f0;

// STUB: LEGOBATMAN 0x0079e700
void SceneObjectHelper::ResetSlot(i32 index) {
  SceneInstance *following;
  SceneInstance *instance = owned.first;
  while (instance != NULL) {
    following = instance->next;
    if ((char)instance->led_file == index) {
      g_unk02a126cd = 1;
      g_unk009a92f0.NotifyDestroyObject(instance, (EdClass *)unknown_04, 0, 0);
      DestroyObject(instance, 0);
      g_unk02a126cd = 0;
    }
    instance = following;
  }
  i32 count = slots_9c[index];
  for (i32 i = 0; i < count; i++) {
    SceneObject *object = ((SceneObject **)slots_1c[index])[i];
    NuSpecialSetAppData(&object->special, 0);
    SceneObject *listed = ((SceneObject **)slots_1c[index])[i];
    i32 scene = unknown_04;
    for (i32 client = 0; client < g_unk009a9340; client++) {
      g_unk009a9314[client]->DefunctObject(listed, scene, 0, 0);
    }
    if (object != NULL) {
      delete object;
    }
    unknown_11c[0]--;
  }
  ChainOwnerB *pool = g_unk02a125cc;
  char *block = (char *)slots_1c[index];
  if (block != NULL) {
    i32 bytes = slots_9c[index] * 4 - 1;
    bytes = bytes & ((bytes < 1) - 1);
    i32 size = (bytes / 32 + 1) * 32;
    i32 rounded = size - 1;
    rounded = rounded & ((rounded < 1) - 1);
    i32 bucket = rounded / 32;
    pool->Unlink(block, size);
    if (bucket < 0x8b) {
      ChainNodeB **buckets = pool->bucket;
      *(ChainNodeB **)block = buckets[bucket];
      buckets[bucket] = (ChainNodeB *)block;
      pool->count += 1;
      pool->bucket_count[bucket] += 1;
    } else {
      i32 peak = pool->Fn590ca0((ChainNodeB *)block, size);
      if (pool->peak < peak) {
        pool->peak = peak;
      }
    }
  }
  slots_1c[index] = 0;
  slots_9c[index] = 0;
}

// FUNCTION: LEGOBATMAN 0x0079eac0
void SceneObjectHelper::DestroyObject(void *object, i32) {
  SceneInstance *instance = (SceneInstance *)object;
  g_unk02a126cd = 1;
  if (instance->editor_owned == 0) {
    return;
  }
  owned.Remove(instance);
  delete instance;
}

#define EDSPLINE_FILE                                                          \
  ((i32) "c:\\tt\\legobatman1_clean\\batman_resub2\\gameapi\\edlevel\\"        \
         "edspline.cpp")

class SplineObject;

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineKnot", 0);
  }

  static void operator delete(void *memory);

  SplineKnot() { led_file = Placeable_CurrentLedFile; }

  __declspec(align(16)) VuVec position; // 0x10
  VuVec in_tangent;                     // 0x20
  VuVec out_tangent;                    // 0x30
  SplineObject *spline;                 // 0x40
  i16 led_file;                         // 0x44
};

struct SplineKnotPool {
  i32 count;
  u32 unknown_04[4];
  i32 count2;
  u32 unknown_18[(0x260 - 0x18) / 4 - 0];
  void *head; // 0x260

  void Unlink(char *arg, i32 unused);
  void Delete(void *memory) {
    Unlink((char *)memory, 0x60);
    *(void **)memory = head;
    head = memory;
    count += 1;
    count2 += 1;
  }
};

inline void SplineKnot::operator delete(void *memory) {
  ((SplineKnotPool *)g_unk02a125cc)->Delete(memory);
}

struct SplineKnotList : public CSList<SplineKnot> {
  ~SplineKnotList() throw();
};

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
public:
  SplinePointBlock();
  SplinePointBlock(i32 requested_capacity);
  virtual ~SplinePointBlock();

  i32 capacity;    // 0x0c
  i32 point_count; // 0x10
  VuVec *points;   // 0x14
};

// An alternative, flat point array: i16 count at +0, 12-byte points at +8.
struct SplinePointArray {
  i16 count; // 0x00
  i16 unknown_02;
  u32 unknown_04;
  NUVEC *points; // 0x08
};

struct SplinePointList : public CSList<SplinePointBlock> {
  i32 Count() {
    i32 total = 0;
    if (array != NULL) {
      total = array->count;
    } else {
      for (SplinePointBlock *block = first; block != NULL;
           block = block->next) {
        total += block->point_count;
      }
    }
    return total;
  }
  void AddPoint(VuVec &point);
  void Clear();
  i32 GetPoint(i32 index, VuVec &point);

  SplinePointArray *array; // 0x0c
};

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control);
void BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control,
                   VuVec &end, VuVec &second_control, f32 t);

class SplineObject { // size unknown
public:
  virtual ~SplineObject();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void SetName(void *name);
  i16 scene_id;           // 0x04
  char led_file;          // 0x06
  u32 attributes;         // 0x08
  u32 unknown_0c[3];      // 0x0c
  SplineObject *next;     // 0x18
  SplineObject *previous; // 0x1c
  SplineKnotList knots;   // 0x20
  SplinePointList points; // 0x2c
  u32 unknown_3c;         // 0x3c
  VuVec centre;           // 0x40
  f32 step;               // 0x50
  f32 height;             // 0x54
  i32 drop;               // 0x58
  i32 closed;             // 0x5c

  void DropPoint(VuVec &point) {
    if (drop != 0) {
      __declspec(align(16)) VuVec start;
      start.x = point.x;
      start.y = point.y;
      start.z = point.z;
      point.y = start.y - 10.0;
    }
  }

  void GenBezierPoints();
  void GenLinearPoints();
  void ReverseKnots();
  void GenPointsAndCentre();
};

// Editor streams (saga edlevelall.h); LB1's EdStream is 0x24 bytes.
struct MemoryBuffer { // size 0x10
  VARIPTR *position;  // 0x0
  VARIPTR *end;       // 0x4
  u32 used;           // 0x8
  u32 remaining;      // 0xc

  void *Allocate(u32 size) {
    void *allocation = NULL;
    if (size < end->addr - position->addr) {
      position->addr = (position->addr + 15) & ~15;
      allocation = position->void_ptr;
      position->addr += size;
      memset(allocation, 0, size);
      used += size;
      remaining -= size;
    }
    return allocation;
  }
};

class EdStream { // size 0x24
public:
  virtual ~EdStream() {}
  virtual i32 Eat(i32, i32) = 0;
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count) = 0;
  // Overloaded virtuals are laid out in reverse declaration order.
  virtual i32 SerialiseString(char *text, i32 count) = 0;
  virtual i32 SerialiseString(char **text) = 0;
  virtual i32 SerialiseString(char **text, i32 count) = 0;
  virtual char const *BeginBlock(char const *name) = 0;
  virtual void EndBlock() = 0;

  i32 version;                    // 0x04
  i32 mode;                       // 0x08
  i32 swap_endianness;            // 0x0c
  i32 led_file;                   // 0x10
  MemoryBuffer *memory_buffer;    // 0x14
  MemoryBuffer *secondary_buffer; // 0x18
  i32 flags;                      // 0x1c
  u32 unknown_20;                 // 0x20
};

class EdOutputStream : public EdStream {
public:
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

class EdInputStream : public EdStream {
public:
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

// EdMessage / EdTrace: 0x7958f0 takes strings, 0x7958e0 nothing; both are
// cdecl and empty in the release build.
void Unk007958f0(char *a, ...);
void Unk007958e0(...);

template <class T, i32 N> class EdStack {
public:
  EdStack() {
    EdStack *stack = this;
    if (stack != NULL) {
      stack->count = 0;
    }
  }
  i32 Count() { return count; }
  void Push(T item) {
    if (count < N) {
      items[count++] = item;
    } else {
      Unk007958e0();
    }
  }
  T Pop() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[--count];
  }
  T &Top() {
    if (count < 1) {
      Unk007958e0();
    }
    return items[count - 1];
  }

  T items[N];
  i32 count;
};

class EdFileOutputStream : public EdOutputStream {
public:
  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();

  EdStack<i32, 8> block_positions; // 0x24
  i32 file;                        // 0x48
};

class EdFileInputStream : public EdInputStream {
public:
  struct Block { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
  };

  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();
  void Open(i32 handle);

  EdStack<Block, 8> blocks; // 0x24
  char block_names[256];    // 0x88
  i32 name_length;          // 0x188
  Block pending_block;      // 0x18c
  i32 pending;              // 0x198
  i32 file;                 // 0x19c
};

i32 NuFilePos(i32 file);
__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

struct EdRefAttribute : EdRef {
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
};

struct EdMember { // size 0x8
  void *object;
  EdRefAttribute *reference;
};

struct EdClass;

struct EdClass { // size 0x18
  char *name;
  i32 flags;
  CSList<EdRef> members;
  void *object_interface;

  i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
  void SerialiseObject(EdStream &stream, void *object);
};

struct ClassObject { // size 0xc
  EdClass *ed_class;
  void *object;
  EdRefAttribute *reference;

  i32 GetAttributeData(i32 attribute, i32 requested_type, void *data,
                       i32 data_size);
};

struct SplineObjectList : public CSList<SplineObject> {};

struct SplineHelper { // size 0x20
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual SplineObject *CreateObject(i32 a, i32 b, i32 c);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24(void *object, i32 flags);

  EdClass *object_class; // 0x04
  u32 unknown_08;
  SplineObjectList objects; // 0x0c
  i32 auto_generate_points; // 0x18
  u32 unknown_1c;

  void SerialiseObject(EdStream &stream, void *object);
  void LoadSceneSplines(u32 slot);
  void ClearLevel(i32 level);
};

struct KnotHelper { // size 0x14
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  EdClass *object_class;

  void *GetNextObject(void *current);
  virtual void DestroyObject(void *object, i32 flags);
};

// GLOBAL: LEGOBATMAN 0x009a94b0
extern SplineHelper theSplineHelper;
// GLOBAL: LEGOBATMAN 0x009a94d0
extern KnotHelper theKnotHelper;

// FUNCTION: LEGOBATMAN 0x0079ebe0
SplinePointBlock::SplinePointBlock() {
  capacity = 16;
  points = (VuVec *)g_unk02a125cc->Alloc(capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x105);
}

// FUNCTION: LEGOBATMAN 0x0079ec90
SplinePointBlock::SplinePointBlock(i32 requested_capacity) {
  capacity = requested_capacity;
  points = (VuVec *)g_unk02a125cc->Alloc(requested_capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x10b);
}

// FUNCTION: LEGOBATMAN 0x0079ed00
i32 SplinePointList::GetPoint(i32 index, VuVec &point) {
  if (array != NULL) {
    if (index >= 0 && index < array->count) {
      NUVEC *source = &array->points[index];
      *(NUVEC *)&point = *source;
      return 1;
    }
  } else {
    for (SplinePointBlock *block = first; block != NULL; block = block->next) {
      if (index < block->point_count) {
        VuVec *source = &block->points[index];
        point.x = source->x;
        point.y = source->y;
        point.z = source->z;
        point.w = source->w;
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079eea0
void SplinePointList::Clear() {
  SplinePointBlock *next;
  for (SplinePointBlock *block = first; block != NULL; block = next) {
    next = block->next;
    if (block->capacity == 16) {
      Remove(block);
      delete block;
    } else {
      block->point_count = 0;
    }
  }
}

// STUB: LEGOBATMAN 0x0079ef50
void SplineObject::ReverseKnots() {
  SplineKnotList reversed;
  reversed.count = knots.count;
  reversed.first = knots.first;
  reversed.last = knots.last;
  knots.Clear();
  for (SplineKnot *knot = reversed.last; knot != NULL; knot = reversed.last) {
    reversed.Remove(knot);
    knot->previous = knots.last;
    if (knots.last != NULL) {
      knots.last->next = knot;
    }
    knots.last = knot;
    if (knots.first == NULL) {
      knots.first = knot;
    }
    knots.count++;
  }
}

// STUB: LEGOBATMAN 0x0079f030
void SplineObject::GenLinearPoints() {
  points.Clear();
  VuVec point;
  SplineKnot *knot;
  for (knot = knots.first; knot != NULL; knot = knot->next) {
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
  if (closed != 0 && knots.first != NULL) {
    knot = knots.first;
    point.x = knot->position.x;
    point.y = knot->position.y;
    point.z = knot->position.z;
    point.w = knot->position.w;
    DropPoint(point);
    point.y += height;
    points.AddPoint(point);
  }
}

// STUB: LEGOBATMAN 0x0079f100
void SplineObject::GenBezierPoints() {
  i32 closing = 0;
  points.Clear();
  f32 distance = 0.0f;
  SplineKnot *start = knots.first;
  if (start == NULL) {
    return;
  }
  SplineKnot *end = start->next;
  while (start != NULL && end != NULL) {
    f32 length = BezierLineLength(start->position, start->out_tangent,
                                  end->position, end->in_tangent);
    for (; distance < length; distance += step) {
      VuVec point;
      BezierLinePos(point, start->position, start->out_tangent, end->position,
                    end->in_tangent, distance);
      DropPoint(point);
      point.y += height;
      points.AddPoint(point);
    }
    distance -= length;
    start = end;
    end = end->next;
    if (closing) {
      return;
    }
    if (end == NULL && closed != 0) {
      end = knots.first;
      closing = 1;
    }
  }
}

#define EDREF_SPLINE_STEP ((i32)0x80000001)
#define EDREF_SPLINE_HEIGHT ((i32)0x80000002)
#define EDREF_SPLINE_DROP ((i32)0x80000003)
#define EDREF_SPLINE_CLOSED ((i32)0x80000004)

// EdRef::GetMemberData (0x79d600), visible here so it is inlined.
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

struct EdRefSpline : EdRef {
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079f590
void EdRefSpline::GetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    *static_cast<f32 *>(data) = spline->step;
    break;
  case EDREF_SPLINE_HEIGHT:
    *static_cast<f32 *>(data) = spline->height;
    break;
  case EDREF_SPLINE_DROP:
    *static_cast<i32 *>(data) = spline->drop != 0;
    break;
  case EDREF_SPLINE_CLOSED:
    *static_cast<i32 *>(data) = spline->closed;
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f650
void EdRefSpline::SetMemberData(void *object, i32 requested_type, void *data,
                                i32 data_size, i16 *) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case EDREF_SPLINE_STEP:
    spline->step = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_HEIGHT:
    spline->height = *static_cast<f32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_DROP:
    spline->drop = *static_cast<i32 *>(data) != 0;
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  case EDREF_SPLINE_CLOSED:
    spline->closed = *static_cast<i32 *>(data);
    if (theSplineHelper.auto_generate_points) {
      spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

static inline void VuVecCopy(VuVec &destination, const VuVec &source) {
  destination.x = source.x;
  destination.y = source.y;
  destination.z = source.z;
  destination.w = source.w;
}

struct EdRefKnot : EdRef {
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x0079f850
void EdRefKnot::SetMemberData(void *object, i32 requested_type, void *data,
                              i32 data_size, i16 *) {
  SplineKnot *knot = (SplineKnot *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000001:
  case (i32)0x80000002:
  case (i32)0x80000006:
    return;
  case (i32)0x80000003: {
    VuVec *position = (VuVec *)data;
    __declspec(align(16)) VuVec delta;
    delta.x = position->x - knot->position.x;
    delta.y = position->y - knot->position.y;
    delta.z = position->z - knot->position.z;
    VuVec &moved = knot->position;
    moved.x += delta.x;
    moved.y += delta.y;
    moved.z += delta.z;
    knot->position.w = 1.0f;
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  }
  case (i32)0x80000004:
    VuVecCopy(knot->in_tangent, *(VuVec *)data);
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  case (i32)0x80000005:
    VuVecCopy(knot->out_tangent, *(VuVec *)data);
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    return;
  }
}

struct SceneSplineEntry { // size 0xc, read as a SplinePointArray
  i16 point_count;        // 0x00
  i16 unknown_02;
  i32 name; // 0x04
  i32 unknown_08;
};

struct SceneSplineSource {
  u32 unknown_00[12];
  i32 spline_count;          // 0x30
  SceneSplineEntry *splines; // 0x34
};

// GLOBAL: LEGOBATMAN 0x009a9318
extern i32 (*g_unk009a9318)(i32);

// FUNCTION: LEGOBATMAN 0x0079f9b0
void SplineHelper::LoadSceneSplines(u32 slot) {
  if (unknown_1c != 0 || slot > 0x1f) {
    return;
  }
  SceneSplineSource *scene = (SceneSplineSource *)g_unk02a1277c[slot].scene;
  if (scene == NULL) {
    return;
  }
  SceneSplineEntry *entry = scene->splines;
  for (i32 index = 0; index < scene->spline_count; index++, entry++) {
    i32 hook_result = 0;
    if (g_unk009a9318 != NULL && object_class != NULL &&
        (object_class->flags & 0x100000) != 0) {
      hook_result = g_unk009a9318(6);
    }
    SplineObject *spline = CreateObject(0, 0, 6);
    if (spline != NULL) {
      Unk24(spline, hook_result);
      spline->led_file = (char)slot;
      spline->SetName((void *)entry->name);
      spline->points.array = (SplinePointArray *)entry;
      spline->attributes = 0x32000000;
      __declspec(align(16)) VuVec first;
      VuVec last;
      spline->points.GetPoint(0, first);
      i32 total = 0;
      total = spline->points.Count();
      spline->points.GetPoint(total - 1, last);
      VuVec delta;
      delta.x = first.x - last.x;
      delta.y = first.y - last.y;
      delta.z = first.z - last.z;
      f32 length = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
      if (length < 0.1f) {
        spline->closed = 1;
      }
      g_unk009a92f0.NotifyCreateObject(spline, object_class, 0, 0, 0, 4);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fb60
void SplineHelper::ClearLevel(i32 level) {
  if (level != -1) {
    SplineObject *spline = objects.first;
    while (spline != NULL) {
      SplineObject *next = spline->next;
      if (spline->led_file == level) {
        if (spline->knots.count == 0) {
          g_unk02a126cd = 1;
          g_unk009a92f0.NotifyDestroyObject(spline, object_class, 0, 0);
          DestroyObject(spline, 0);
          g_unk02a126cd = 0;
        } else {
          SplineKnot *knot = spline->knots.first;
          while (knot != NULL) {
            SplineKnot *following = knot->next;
            i32 knot_class = (i32)theKnotHelper.object_class;
            g_unk02a126cd = 1;
            for (i32 index = 0; index < g_unk009a9340; index++) {
              g_unk009a9314[index]->DefunctObject(knot, knot_class, 0, 0);
            }
            KnotHelper &helper = theKnotHelper;
            helper.DestroyObject(knot, 0);
            g_unk02a126cd = 0;
            knot = following;
          }
        }
      }
      spline = next;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fc50
void SplineHelper::SerialiseObject(EdStream &stream, void *object) {
  SplineObject *spline = static_cast<SplineObject *>(object);
  i32 knot_count;
  if (stream.mode == 2) {
    knot_count = spline->knots.count;
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (SplineKnot *knot = spline->knots.first; knot != NULL;
         knot = knot->next) {
      theKnotHelper.object_class->SerialiseObject(stream, knot);
    }
  }
  if (stream.mode == 1) {
    stream.SerialiseBuffer(&knot_count, sizeof(knot_count), 1);
    for (i32 index = 0; index < knot_count; index++) {
      SplineKnot *knot = new SplineKnot;
      theKnotHelper.object_class->SerialiseObject(stream, knot);
      if (knot != NULL) {
        knot->spline = spline;
        knot->next = NULL;
        knot->previous = spline->knots.last;
        if (spline->knots.last != NULL) {
          spline->knots.last->next = knot;
        }
        spline->knots.last = knot;
        if (spline->knots.first == NULL) {
          spline->knots.first = knot;
        }
        spline->knots.count++;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x02a1260c
extern i32 g_unk02a1260c;

// FUNCTION: LEGOBATMAN 0x0079fde0
void SplineHelper::DestroyObject(void *object, i32) {
  g_unk02a126cd = 1;
  SplineObject *spline = (SplineObject *)object;
  for (SplineObject *other = objects.first; other != NULL;
       other = other->next) {
    if (other == spline) {
      if (spline->knots.count == 0) {
        objects.Remove(spline);
        delete spline;
        return;
      }
      if (g_unk02a1260c != 0) {
        SplineKnot *knot = spline->knots.first;
        while (knot != NULL) {
          SplineKnot *following = knot->next;
          i32 knot_class = (i32)theKnotHelper.object_class;
          g_unk02a126cd = 1;
          for (i32 index = 0; index < g_unk009a9340; index++) {
            g_unk009a9314[index]->DefunctObject(knot, knot_class, 0, 0);
          }
          KnotHelper &helper = theKnotHelper;
          helper.DestroyObject(knot, 0);
          g_unk02a126cd = 0;
          knot = following;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ffc0
void *KnotHelper::GetNextObject(void *current) {
  SplineKnot *next = NULL;
  if (current == NULL) {
    for (SplineObject *spline = theSplineHelper.objects.first; spline != NULL;
         spline = spline->next) {
      if (spline->knots.count != 0) {
        return spline->knots.first;
      }
    }
  } else {
    next = static_cast<SplineKnot *>(current)->next;
    if (next == NULL) {
      for (SplineObject *spline =
               static_cast<SplineKnot *>(current)->spline->next;
           spline != NULL; spline = spline->next) {
        if (spline->knots.count != 0) {
          return spline->knots.first;
        }
      }
      return NULL;
    }
  }
  return next;
}

// STUB: LEGOBATMAN 0x007a0020
void KnotHelper::DestroyObject(void *object, i32) {
  SplineKnot *knot = static_cast<SplineKnot *>(object);
  g_unk02a126cd = 1;
  SplineObject *spline = knot->spline;
  spline->knots.Remove(knot);
  delete knot;
  if (spline->knots.count == 0) {
    g_unk02a126cd = 1;
    g_unk009a92f0.NotifyDestroyObject(spline, theSplineHelper.object_class, 0,
                                      0);
    SplineHelper &helper = theSplineHelper;
    helper.DestroyObject(spline, 0);
    g_unk02a126cd = 0;
  }
}

// STUB: LEGOBATMAN 0x007a00d0
i32 EdInputStream::SerialiseString(char *text, i32 count) {
  i32 length;
  char buffer[256];
  SerialiseBuffer(&length, sizeof(length), 1);
  if (length > count) {
    SerialiseBuffer(buffer, 1, sizeof(buffer));
    NuStrNCpy(text, buffer, count);
    text[count - 1] = 0;
    Unk007958f0(buffer, text);
    return count;
  }
  return SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0170
i32 EdInputStream::SerialiseString(char **text) {
  i32 length;
  SerialiseBuffer(&length, sizeof(length), 1);
  char *allocation = (char *)secondary_buffer->Allocate(length);
  *text = allocation;
  return SerialiseBuffer(allocation, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a01e0
i32 EdOutputStream::SerialiseString(char *text, i32) {
  i32 length;
  i32 written;
  if (text == NULL) {
    text = (char *)"(NULL)";
  }
  length = NuStrLen(text) + 1;
  written = SerialiseBuffer(&length, sizeof(length), 1);
  return written + SerialiseBuffer(text, 1, length);
}

// FUNCTION: LEGOBATMAN 0x007a0230
void EdFileInputStream::Open(i32 handle) {
  file = handle;
  version = 0;
  if (BeginBlock("StreamInfo")) {
    SerialiseBuffer(&version, sizeof(version), 1);
    EndBlock();
  }
  if (version != 6) {
    Unk007958f0((char *)version, 6);
  }
}

// STUB: LEGOBATMAN 0x007a0290
char const *EdFileInputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  char *block_name;
  if (blocks.Count() > 0) {
    Block &parent = blocks.Top();
    if (position >= parent.position + parent.size) {
      Unk007958f0(block_names + parent.name_offset);
      return NULL;
    }
  }
  if (!pending) {
    pending_block.position = position;
    pending_block.name_offset = name_length;
    pending = 1;
    SerialiseBuffer(&pending_block.size, sizeof(pending_block.size), 1);
    block_name = block_names + name_length;
    SerialiseString(block_name, sizeof(block_names) - name_length);
    name_length += NuStrLen(block_name) + 1;
  } else {
    block_name = block_names + pending_block.name_offset;
  }
  if (name != NULL && NuStrICmp(name, block_name)) {
    Unk007958f0((char *)name, block_name);
    return NULL;
  }
  blocks.Push(pending_block);
  pending = 0;
  return block_name;
}

// STUB: LEGOBATMAN 0x007a03f0
void EdFileInputStream::EndBlock() {
  Block block = blocks.Pop();
  i32 end = block.position + block.size;
  if (NuFilePos(file) != end) {
    NuFileSeek(file, end, 0);
  }
  name_length = block.name_offset;
}

// FUNCTION: LEGOBATMAN 0x007a04a0
char const *EdFileOutputStream::BeginBlock(char const *name) {
  i32 position = NuFilePos(file);
  if (block_positions.count < 8) {
    block_positions.items[block_positions.count++] = position;
  } else {
    Unk007958e0();
  }
  SerialiseBuffer(&position, sizeof(position), 1);
  SerialiseString((char *)name, 0);
  return name;
}

// STUB: LEGOBATMAN 0x007a06f0
i32 ClassObject::GetAttributeData(i32 attribute, i32 requested_type, void *data,
                                  i32 data_size) {
  EdMember member;
  if (reference != NULL &&
      reference->GetAttributeData(object, attribute, requested_type, data,
                                  data_size)) {
    return 1;
  }
  if (ed_class->FindMember(&member, object, attribute, 1)) {
    return member.reference->GetAttributeData(member.object, attribute,
                                              requested_type, data, data_size);
  }
  return 0;
}

struct EdViewItem : public CSListLink<EdViewItem> { // size 0x20
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdViewItem", 0);
  }

  EdViewItem() : unknown_14(0), unknown_18(0), unknown_1c(0) {}

  EdString name;  // 0x08
  u32 unknown_0c; // 0x0c
  u32 unknown_10; // 0x10
  u32 unknown_14; // 0x14
  u32 unknown_18; // 0x18
  u32 unknown_1c; // 0x1c
};

// EdString with a real destructor (0x798bb0 family); the destructor shows in
// EdView's constructor as an unwind state.
struct EdViewString : public EdString {
  ~EdViewString();
};

struct EdView : public CSListLink<EdView> { // size 0x54
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdView", 0);
  }

  EdView();

  EdViewString name;               // 0x08
  EdViewItem *current;             // 0x0c
  EdStack<EdViewItem *, 16> items; // 0x10
};

// FUNCTION: LEGOBATMAN 0x007a0da0
EdView::EdView() {
  EdViewItem *item = new EdViewItem;
  item->name.Assign("View");
  current = item;
  items.Push(item);
}

// LB1's Placeable vtable layout (slots 3..9 as the callers below use them).
struct EdRefPlaceable : EdRef {
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

// FUNCTION: LEGOBATMAN 0x007a13e0
void EdRefPlaceable::GetMemberData(void *object, i32 requested_type, void *data,
                                   i32 data_size) {
  Placeable *placeable = (Placeable *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000004: {
    const char *object_name = placeable->GetName();
    if (object_name != NULL) {
      NuStrNCpy((char *)data, object_name, data_size);
    } else {
      NuStrNCpy((char *)data, "", data_size);
    }
    break;
  }
  case (i32)0x80000006: {
    const char *params =
        placeable->params.data ? placeable->params.data + 1 : NULL;
    if (name != NULL) {
      NuStrNCpy((char *)data, params, data_size);
    } else {
      NuStrNCpy((char *)data, "", data_size);
    }
    break;
  }
  case (i32)0x80000007:
    placeable->GetCurrentTransform((VuMtx *)data);
    break;
  case (i32)0x80000008:
    *(f32 *)data = placeable->GetRadius();
    break;
  }
}

// STUB: LEGOBATMAN 0x007a14c0
void EdRefPlaceable::SetMemberData(void *object, i32 requested_type, void *data,
                                   i32, i16 *) {
  Placeable *placeable = (Placeable *)object;
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000004:
    if (NuStrLen((char *)data) > 0) {
      placeable->SetName((char *)data);
    } else {
      placeable->SetName(NULL);
    }
    break;
  case (i32)0x80000006:
    if (NuStrLen((char *)data) > 0) {
      placeable->params.Assign((char *)data);
    } else {
      u8 *text = (u8 *)placeable->params.data;
      if (text != NULL) {
        g_unk02a125cc->Release((ChainNodeB *)text, *text, 0);
        placeable->params.data = NULL;
      }
    }
    break;
  case (i32)0x80000007: {
    f32 *m = (f32 *)data;
    if (NuVecMagSqrInline(&m[0]) == 0.0f || NuVecMagSqrInline(&m[4]) == 0.0f ||
        NuVecMagSqrInline(&m[8]) == 0.0f) {
      m[0] = 1.0f;
      m[3] = 1.0f;
      m[1] = 0.0f;
      m[2] = 0.0f;
      m[4] = 0.0f;
      m[5] = 1.0f;
      m[7] = 1.0f;
      m[6] = 0.0f;
      m[8] = 0.0f;
      m[9] = 0.0f;
      m[10] = 1.0f;
      m[11] = 1.0f;
      m[15] = 1.0f;
    }
    placeable->SetInitialTransform((VuMtx *)data);
    placeable->SetCurrentTransform((VuMtx *)data);
    break;
  }
  }
}

// An editor object that owns a list of views (list at 0x18).
struct EdViewOwner {
  u32 unknown_00[6];
  EdView *first; // 0x18
  EdView *last;  // 0x1c
  i32 count;     // 0x20

  EdView *AddView(char const *name);
};

// FUNCTION: LEGOBATMAN 0x007a2090
EdView *EdViewOwner::AddView(char const *name) {
  EdView *view = new EdView;
  view->name.Assign(name);
  view->next = NULL;
  view->previous = last;
  if (last != NULL) {
    last->next = view;
  }
  last = view;
  if (first == NULL) {
    first = view;
  }
  count++;
  return view;
}

// GLOBAL: LEGOBATMAN 0x009a9234
extern f32 g_unk009a9234; // saga: SplineMinStep

// STUB: LEGOBATMAN 0x007a28d0
void SplineObject::GenPointsAndCentre() {
  if ((attributes & 0x2000000) == 0) {
    if (step < g_unk009a9234) {
      GenLinearPoints();
    } else {
      GenBezierPoints();
    }
  }
  i32 index = 0;
  i32 total = 0;
  if (points.array != NULL) {
    total = points.array->count;
  } else {
    for (SplinePointBlock *block = points.first; block != NULL;
         block = block->next) {
      total += block->point_count;
    }
  }
  centre.x = 0.0f;
  centre.y = 0.0f;
  centre.z = 0.0f;
  centre.w = 1.0f;
  if (total != 0) {
    __declspec(align(16)) VuVec point;
    for (index = 0; index < total; index++) {
      points.GetPoint(index, point);
      centre.x += point.x;
      centre.y = point.y + centre.y;
      centre.z += point.z;
    }
    f32 scale = 1.0f / (f32)total;
    centre.x = scale * centre.x;
    centre.y = centre.y * scale;
    centre.z = scale * centre.z;
  }
}
