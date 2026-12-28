// gameapi/edtools: one original object, 0x795900..0x7a4640 (saga
// gameapi/edtools/edtoolsall.cpp).

// This file has its own VuVec and VuMtx, with a NUVEC member.
#define VuVec EdVuVec
#define VuMtx EdVuMtx
#include "../../nu2api/nu3d/nucamera.h"
#include "../../nu2api/nu3d/nuhspecial.h"
#include "../../nu2api/nu3d/numtl.h"
#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nufloat.h"
#include "../../nu2api/numath/nuinline_fn_unk.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/numtx.h"
#include "../../nu2api/numath/numtx_inline_unk.h"
#undef VuVec
#undef VuMtx
#include "../../nu2api/numath/nutrig.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/numath/nuvec4.h"
#include "../basething_unk.h"
#include "../emptystring_unk.h"
#include "../gameapi_types.h"
#include "baseeditor_unk.h"
#include "edclass_unk.h"
#include "edref_unk.h"
#include "edtools_types.h"
#include "knothelper_unk.h"
#include <d3d9.h>
#include <stddef.h>
#include <string.h>

struct VuVec;
struct Unk_00795c50_s;
struct Unk_00795d30_s;
struct Unk_00795d40_s;
struct Unk_00795e00_s;
struct Unk_00795e20_s;
struct Unk_00795e30_s;
struct Unk_00795e40_s;
struct Unk_00795e50_s;
struct Unk_00795e60_s;
struct Unk_00795f20_s;
struct EdRefAttribute;
struct EdMember;
struct EdFlagBits;
struct EdClass;
struct ChainNodeB;
struct Unk_00795f40_s;
struct Unk_00796010_s;
struct ClassObject;
struct Unk_00796090_s;
struct Unk_007960a0_s;
struct Unk_00796200_s;
struct Unk_00796210_s;
struct Unk_00796220_s;
struct Unk_00796240_s;
struct Unk_00796250_s;
struct Unk_00796260_s;
struct PlaceableInterface;
struct Unk_00796290_s;
struct Unk_00796310_s;
struct Unk_00796500_s;
struct Unk_007965b0_s;
struct Unk_007965c0_s;
struct Unk_007965d0_s;
struct Unk_007965e0_s;
struct Unk_007965f0_s;
struct Unk_00796600_s;
struct EdType;
struct EdObjectNotifier;
struct EdDefunctListEntry;
struct EdRegistry;
class EditorSettings;
class LevelEditor;
struct Unk_00798b60_s;
struct Unk_00798ff0_s;
struct PlaceableHelper;
struct EdClassRenderSlots;
struct EdNameMapping;
class EdInputStream;
struct Unk_00799780_s;
struct EdStreamClassView;
struct EdStreamIncludeView;
struct Unk_007998b0_Pair;
struct Unk_007998b0_s;
class SpecialObject;
struct EdVec4;
class SceneObject;
struct VuMtx;
class SceneInstance;
struct Unk0079a240View;
struct ScenePool;
class SplinePointBlock;
class EdOutputStream;
struct EdFileBlockUnk;
struct EdFileBlockStackUnk;
struct Unk_0079bbc0_Stack;
class EdFileInputStream;
class EdFileOutputStream;
struct Unk_0079bb20_Block;
struct Unk_0079bb20_s;
struct Unk_0079bbd0_s;
struct Unk_0079bbe0_Link;
struct Unk_0079bbe0_List;
struct Unk_0079bc70_s;
struct Unk_0079bc80_s;
struct Unk_0079bc90_Link;
struct Unk_0079bc90_List;
struct Unk_0079bd20_s;
struct Unk_0079be00_Link;
struct Unk_0079be00_List;
struct Unk_0079be80_s;
struct Unk_0079bec0_Stack;
struct Unk_0079bee0_s;
struct Unk_0079bef0_s;
struct Unk_0079bf90_s;
struct Unk_0079bfc0_s;
struct Unk_0079bff0_s;
struct Unk_0079c010_s;
struct Unk_0079c100_s;
struct Unk_0079c110_s;
struct Unk_0079c200_s;
struct Unk_0079c300_s;
struct Unk_0079c330_s;
struct Unk_0079c3f0_s;
struct Unk_0079c4f0_s;
struct Unk_0079c520_s;
class EdStreamValueView;
struct Unk_0079c5f0_Mtx;
struct Unk_InlineUser_0079b1a0;
struct Unk_InlineUser_0079c600;
struct Unk_InlineUser_0079c650;
struct Unk_0079c7c0_s;
struct SplinePointList;
struct Unk_0079c9d0_s;
struct SplineKnot;
struct SplineKnotList;
struct Unk_0079ca60_s;
class SplineObject;
struct Unk_0079cba0_Mtx;
struct Unk_0079cdd0_s;
struct Unk_0079ce20_s;
struct ClassObjectListEntry;
struct ClassObjectList;
struct ViewLink;
struct ViewItemList;
struct ViewListItem;
struct ViewStackOwner;
struct Unk_0079d060_s;
struct EdRefConstruct;
struct EdRefSerialise;
struct EdRefConverted;
struct Unk_0079d770_s;
struct EdCreatedObject;
struct EdDefunctList;
struct Unk0079db10_s;
struct Unk_0079e130_Entry;
struct Unk_0079e130_s;
struct EdRefSpecialObject;
struct EDSPECIALOBJECT_s;
struct SceneInstanceList;
struct EdSubSystemList;
struct PlaceableObjectType;
struct PlaceableHelperView;
struct SceneObjectInterface;
class SceneObjectHelper;
struct SplinePointArray;
struct SplineObjectList;
struct SplineHelperBase;
struct SplineHelper;
struct SceneInstanceRenderView;
struct EdRefSpline;
struct EdRefPlaceable;
struct EdRefKnot;
struct SceneSplineEntry;
struct SceneSplineSource;
struct Unk_007a0570_s;
struct EdSystem;
struct EdViewItem;
struct EdView;
struct EdObjectWalkView;
struct EdViewOwner;
struct EdObjectSerialiseView;
struct Unk_007a2fc0_s;
struct Unk007a45b0;
struct Unk007a4600Value;
struct Unk007a4600;
struct Unk007a4620;
struct Unk007a4660Entry;

// TCS layout, from saga-pc editor/edlevelall.cpp
struct EdClass;

struct numtx_s;

struct BaseEditor;

typedef void (*EdTypeSerialiseFn)(EdStream &stream, void *data, i32 size,
                                  i32 count);

struct EdClassInterface;

typedef void (*EdTypeConvertFn)(i32 type, void *data, i32 size, void *source,
                                i32 source_size);

struct RiaScene;

struct EdSubSystem;

class EdFileInputStream;

class EdFileOutputStream;

// theEdRegistry (0x799ce0 is NotifyDestroyObject).
class EdStream;

class SplineObject;

struct ClassObjectList;

// GLOBAL: LEGOBATMAN 0x02a125cc
extern ChainOwnerB *g_unk02a125cc;

// GLOBAL: LEGOBATMAN 0x02a12598
extern i32 g_unk02a12598[8]; // saga BaseEditor::blockStart

// GLOBAL: LEGOBATMAN 0x02a125b8
extern i32 g_unk02a125b8; // saga BaseEditor::blockDepth

// GLOBAL: LEGOBATMAN 0x009a92f0
extern EdRegistry theRegistry;

// GLOBAL: LEGOBATMAN 0x009a9224
extern f32 g_unk009a9224;

// GLOBAL: LEGOBATMAN 0x02a12590
extern NUMTL *EdDrawMtl[2];

// GLOBAL: LEGOBATMAN 0x02a125c8
extern NUMTX *NewMtx;

// GLOBAL: LEGOBATMAN 0x009a9228
extern char *EdLevelFileExtension;

// GLOBAL: LEGOBATMAN 0x009a92e0
extern ClassEditor theClassEditor;

// Value type ids registered by the class editor.
// GLOBAL: LEGOBATMAN 0x02a125d8
extern i32 g_unk02a125d8; // "Char"

// GLOBAL: LEGOBATMAN 0x02a125dc
extern i32 g_unk02a125dc; // "Short"

// GLOBAL: LEGOBATMAN 0x02a125e0
extern i32 g_unk02a125e0;

// GLOBAL: LEGOBATMAN 0x02a125e4
extern i32 g_unk02a125e4; // "Int64"

// GLOBAL: LEGOBATMAN 0x02a125e8
extern i32 g_unk02a125e8; // "Float"

// GLOBAL: LEGOBATMAN 0x00969630
extern "C" struct numtx_s vumtx_identity;

extern LevelEditor g_unk02a126a8;

// saga: EdType_VuMtx
// GLOBAL: LEGOBATMAN 0x02a12604
extern i32 g_unk02a12604;

// GLOBAL: LEGOBATMAN 0x02a12608
extern i32 bezierline_depth;

// GLOBAL: LEGOBATMAN 0x02a12610
extern i32 g_unk02a12610;

// GLOBAL: LEGOBATMAN 0x02a12614
extern EdSubSystemList g_unk02a12614; // theEdSystem.subsystems

// GLOBAL: LEGOBATMAN 0x02a12620
extern PlaceableHelperView g_unk02a12620; // thePlaceableHelper

extern SceneObjectHelper theSceneObjectHelper;

// SYNTHETIC: LEGOBATMAN 0x0079c9b0 SceneObjectInterface::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x0079cde0 KnotHelper::`scalar deleting destructor'
extern SplineHelper theSplineHelper;

extern KnotHelper theKnotHelper;

// GLOBAL: LEGOBATMAN 0x02a1260c
extern i32 g_unk02a1260c;

// GLOBAL: LEGOBATMAN 0x02a125f0
extern i32 g_unk02a125f0;

// GLOBAL: LEGOBATMAN 0x02a125fc
extern i32 g_unk02a125fc; // saga: EdType_VuVec

// SYNTHETIC: LEGOBATMAN 0x007a22c0 SceneInstance::`scalar deleting destructor'

// GLOBAL: LEGOBATMAN 0x009a9234
extern f32 g_unk009a9234;

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC;

// GLOBAL: LEGOBATMAN 0x02a141a8
extern i32 g_unk02a141a8;

// GLOBAL: LEGOBATMAN 0x02a141b0
extern Unk007a4660Entry g_unk02a141b0[0x100];

// GLOBAL: LEGOBATMAN 0x009bd9e0
extern const char *PcControlText[670];

// GLOBAL: LEGOBATMAN 0x02a14db0
extern f32 animduration_blendouttime;

// GLOBAL: LEGOBATMAN 0x02a14e18
extern i32 TempSPosCount;

// GLOBAL: LEGOBATMAN 0x02a14e20
extern NUVEC temp_pos;

// GLOBAL: LEGOBATMAN 0x02a14f60
extern u32 TempSLoc[2];

void NuPrimFlushCount2(void);

__int64 NuFilePos(i32 file);

int NuFileAlign(int file, int mask);

__int64 NuFileSeek(int file, __int64 offset, int whence);

NUMTL *NuMtlCreate3D(i32 count);

void NuMtlUpdate(NUMTL *mtl);

char *NuStrRChr(char *s, char c);

void FUN_006f5cc0(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material, struct DLMtx *world_matrix);

extern "C" void NuVecRotateY(nuvec_s *v, nuvec_s *v0, i32 a);

void NuMtxTranslate(NUMTX *m, nuvec_s *v);

void NuMtxTranslateNeg(NUMTX *m, nuvec_s *v);

void NuMtxSetRotateXYZVU0(NUMTX *m, NUANGVEC *angles);

void Unk00797cb0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius,
                 i32 segments, u32 colour, i32 cap_bottom, i32 cap_top);

void NuVecRotateX(nuvec_s *v, nuvec_s *v0, i32 a);

void NuVecRotateZ(nuvec_s *v, nuvec_s *v0, i32 a);

// LB1 draw-range test on a point (camera distance against a threshold).
i32 Unk796a50(nuvec_s *point);

// EdDrawLineSegment
void Unk00796d40(NUVEC *a, NUVEC *b, i32 colour);

i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

char *NuSpecialGetName(nuhspecial_s *sp);

extern "C" void *NuSpecialGetMtl(nuhspecial_s *special, i32 index);

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 visible);

numtx_s *NuSpecialGetMtx(nuhspecial_s *sp);

void NuSpecialSetMtx(nuhspecial_s *sp, numtx_s *matrix);

void NuSpecialSetDrawMtx(nuhspecial_s *sp, numtx_s *matrix);

void NuSpecialSetDrawPos(nuhspecial_s *sp, nuvec_s *position);

nuvec_s *NuSpecialGetPos(nuhspecial_s *sp);

nuvec_s *NuSpecialGetDrawPos(nuhspecial_s *sp);

i32 NuSpecialExistsFn(nuhspecial_s *sp);

i32 NuSpecialNumMtls(nuhspecial_s *special);

i32 NuSpecialGetVisibilityFn(nuhspecial_s *sp);

void NuSpecialGetRadius(nuhspecial_s *sp, NUVEC *centre, f32 *radius);

i32 NuSpecialGetCollision(nuhspecial_s *sp);

void NuSpecialSetCollision(nuhspecial_s *sp, i32 on);

i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *matrix);

numtx_s *NuSpecialGetDrawMtx(nuhspecial_s *sp);

f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control);

i64 NuFileSeek(i32 file, i64 offset, i32 whence);

i32 NuFileRead(i32 file, void *buffer, i32 size);

i32 NuFileWrite(i32 file, void *data, i32 size);

extern "C" void EdFileSwapEndianess16(void *value);

extern "C" void EdFileSwapEndianess32(void *value);

extern "C" f32 NewShadow(NUVEC *position, f32 a, f32 height, i32 terrain_mask);

void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size);

void Unk_007958e0(void); // empty in the release build

void SerialiseChar(EdStream &stream, void *data, i32);

void SerialiseShort(EdStream &stream, void *data, i32);

void FUN_00799230(i32 type, void *dst, i32 unused, void *src);

void SerialiseConvertedInt(EdStream &stream, void *data, i32 unused, i32 type);

void Unk_0079d2f0(EdStream &stream, void *data, i32);

void Unk_0079d310(EdStream &stream, void *data, i32);

void SerialiseString(EdStream &stream, void *data, i32 count);

void Unk_00799380(EdStream &stream, void *data, i32);

void Unk_007993a0(EdStream &stream, void *data, i32);

void FUN_00799300(EdStream &stream, void *data, i32);

void FUN_00799320(EdStream &stream, void *data, i32);

void FUN_00799340(EdStream &stream, void *data, i32);

void NuSpecialClear(nuhspecial_s *special) throw();

void NuSpecialSetAppData(nuhspecial_s *sp, void *data);

extern "C" void NuSpecialSetVisibility(nuhspecial_s *sp, i32 on);

i32 NuGScnNumSpecials(struct NUGSCN_s *scene_);

void NuGScnGetSpecial(nuhspecial_s *out_, struct NUGSCN_s *scene_, i32 idx);

i32 BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control, VuVec &end,
                  VuVec &second_control, f32 t);

__int64 NuFilePos(int file);

i32 NuFileOpen(char *path, i32 mode);

void NuFileClose(i32 file);

i32 NuMemFileOpen(void *buf, i32 size, i32 mode);

i32 NuFileExtractPath(char *dest, char *path);

i32 NuFileExtractFile(char *dest, char *path);

extern "C" i32 NuFileLoadBuffer(char *name, void *buffer, i32 size);

extern "C" int sprintf(char *buf, const char *fmt, ...);

__int64 NuFileSeek(i32 file, __int64 offset, i32 whence);

void Unk796af0(void);

f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point,
                        VuVec *closest);

void Unk_007958e0();

static void PCVertexElementFill(D3DVERTEXELEMENT9 *element, u16 stream,
                                u16 offset, u8 type, u8 method, u8 usage,
                                u8 usage_index);

static __declspec(noinline) void Unk_007a4640(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w);

void NudxFw_D3DBeginCriticalSection(void);

void NudxFw_D3DEndCriticalSection(void);

extern "C" void
PCDeviceCreateVertexDeclaration(const D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl);

static __forceinline i32 PoolMax(i32 a, i32 b) { return a > b ? a : b; }

// Stand-in for 0x007958e0 (lives in batman/job_occlusion.cpp), same reason.
static void Unk007958e0(...) {}

// TCS layout, from saga-pc nu2api/nucore/nuvuvectype.h
struct __declspec(align(16)) VuVec { // size 0x10
  union {
    struct {
      f32 x;
      f32 y;
      f32 z;
    };
    NUVEC xyz;
  };
  f32 w; // 0xc

  VuVec() {}
  VuVec &operator=(const VuVec &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
    return *this;
  }
  f32 Length();
  void SetOrigin();
  void SetUnitX();
  void SetUnitY();
  void SetUnitZ();
  f32 &Component(i32 index);
  VuVec DividedBy(f32 value) const;
  VuVec &operator*=(f32 scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  VuVec &operator/=(i32 scale);
  f32 Dot(const VuVec &other) const;
  VuVec operator+(const VuVec &other) const;
  VuVec operator-(const VuVec &other) const;
  VuVec operator*(f32 scale) const;
};

// Array of 16-byte elements at offset 0 of a class of unknown name.
struct Unk_00795c50_s {
  u8 entries[1][0x10];
  u8 *Get(i32 i);
};

struct Unk_00795d30_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

struct Unk_00795d40_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  i32 Get();
};

// First byte of a string that may be missing.
struct Unk_00795e00_s {
  u8 *data;
  i32 Get();
};

// TCS layout, from saga-pc editor/edlevelall.cpp

// TCS layout, from saga-pc editor/edlevelall.h
struct Unk_00795e20_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

struct Unk_00795e30_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_00795e40_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  i32 Get();
};

struct Unk_00795e50_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

struct Unk_00795e60_s {
  u8 unk_00[0x10];
  i32 value; // 0x10
  void Set(i32 v);
};

struct Unk_00795f20_s {
  u8 unk_00[0x1c];
  i32 flags; // 0x1c
  i32 HasFlags(i32 mask);
};

// saga: EdRef::GetAttributeData; edref_unk.h has no declaration for it yet.
struct EdRefAttribute : EdRef {
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
  i32 SetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
};

struct EdMember {            // size 0x8
  void *object;              // 0x0
  EdRefAttribute *reference; // 0x4
  __forceinline i32 GetAttributeValue(i32 attribute, i32 requested_type,
                                      void *data, i32 data_size) {
    return reference->GetAttributeData(object, attribute, requested_type, data,
                                       data_size);
  }
};

// The flag word of an editor class, an object or a stream, tested bit by bit.
struct EdFlagBits {
  u32 unknown_0 : 22;
  u32 not_in_state : 1; // 0x400000, for a stream: this is a state stream
  u32 unknown_23 : 2;
  u32 named : 1;      // 0x2000000, the object is found by name
  u32 clone_only : 1; // 0x4000000
  u32 unknown_27 : 1;
  u32 not_in_file : 1; // 0x10000000
  u32 unknown_29 : 3;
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

template <class T> T *CSList<T>::First() { return first; }

template <class T> T *CSList<T>::Last() { return last; }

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

// A NULL position appends at the tail.
template <class T> void CSList<T>::InsertAfter(T *entry, T *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

struct EdClass { // size 0x28
  char *name;    // 0x0
  union {
    i32 flags; // 0x4
    EdFlagBits flag_bits;
  };
  u32 unknown_08;
  CSList<EdRef> members;              // 0x0c
  u32 unknown_18[3];                  // 0x18
  EdClassInterface *object_interface; // 0x24
  i32 HasFlags(i32 mask);
  void Serialise(EdStream &stream, i32 *class_mapping);
  void SerialiseObject(EdStream &stream, void *object, EdClass *stream_class,
                       EdRegistry *source);
  void SerialiseObject(EdStream &stream, void *object);
  i32 SerialiseObjectHeader(EdStream &stream, void *object);
  void CopyObject(void *destination, void *source);
  void AddType(EdRef *member);
  i32 GetStreamClasses(EdStream &stream, i32 *stream_classes, i32 &count,
                       i32 capacity);
  EdRef *FindTypeRef(char *member_name, i32 recursive);
  EdRef *FindTypeRef(i32 attributes, i32 recursive);
  i32 FindMember(EdMember *result, void *object, i32 attributes, i32 recursive);
  void *FindObject(char *object_name);
  // saga-pc's EdClass::GetAttributeData with 0x7994f0 left out of line.
  __forceinline i32 ForwardAttributeData(void *object, i32 attribute,
                                         i32 requested_type, void *data,
                                         i32 data_size) {
    EdMember member;
    if (FindMember(&member, object, attribute, 1)) {
      return member.GetAttributeValue(attribute, requested_type, data,
                                      data_size);
    }
    return 0;
  }
  __forceinline i32 GetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
    EdMember member;
    if (FindMember(&member, object, attribute, 1)) {
      EdRef *reference = (EdRef *)member.reference;
      if ((reference->attributes & attribute) != 0) {
        // Attribute 8 asks a matrix member for its translation.
        if ((attribute & 8) != 0) {
          __declspec(align(16)) NUMTX matrix;
          reference->GetMemberData(member.object, requested_type, &matrix, 0);
          memcpy(data, &matrix.m30, 4 * sizeof(float));
          return 1;
        }
        reference->GetMemberData(member.object, requested_type, data,
                                 data_size);
        return 1;
      }
    }
    return 0;
  }
};

// The pool allocator (layout as in gameapi_types.h).
struct ChainNodeB {
  ChainNodeB *next;
};

struct Unk_00795f40_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

struct Unk_00796010_s {
  u8 unk_00[0x8];
  char *data; // 0x8
  char *GetText();
};

struct ClassObject { // size 0xc
  EdClass *ed_class; // 0x0
  void *object;      // 0x4
  EdRefAttribute *reference;
  void ClearObject();
  i32 GetAttributeData(i32 attribute, i32 requested_type, void *data,
                       i32 data_size);
  void Set(char *name);
  void GetName(char *destination, i32 size);
};

struct Unk_00796090_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

struct Unk_007960a0_s {
  u32 unk_00;
  i32 unk_04; // 0x4
  i32 unk_08; // 0x8
  i32 IsSame(Unk_007960a0_s &other);
};

struct Unk_00796200_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_00796210_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  void Set(i32 v);
};

struct Unk_00796220_s {
  u8 unk_00[0x8];
  i32 flags; // 0x8
  i32 HasFlags(i32 mask);
};

struct Unk_00796240_s {
  u8 unk_00[0x14];
  i32 value; // 0x14
  i32 Get();
};

struct Unk_00796250_s {
  u8 unk_00[0x6];
  i8 value; // 0x6
  i32 Get();
};

struct Unk_00796260_s {
  u8 unk_00[0x6];
  u8 value; // 0x6
  void Set(u8 v);
};

// from saga-pc editor/edlevelall.cpp. Vtable 0x90acec, the one
// SceneObjectInterface has.
struct PlaceableInterface : EdClassInterface {
  i32 scene_id; // 0x08

  PlaceableInterface();
  Placeable *Find(char *name);
  i32 Find(char *name, Placeable **objects, i32 capacity);
  i32 DebugOutputObjects();
};

struct Unk_00796290_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_00796310_s {
  u8 unk_00[0xc];
  i32 value; // 0xc
  void Set(i32 v);
};

struct Unk_00796500_s {
  u8 unk_00[0x24];
  i32 value; // 0x24
  i32 Get();
};

struct Unk_007965b0_s {
  u8 unk_00[0x1648];
  i32 value; // 0x1648
  void Set(u8 v);
};

struct Unk_007965c0_s {
  u8 unk_00[0x24];
  u8 value; // 0x24
  void Set(u8 v);
};

struct Unk_007965d0_s {
  u8 unk_00[0x25];
  u8 value; // 0x25
  void Set(u8 v);
};

struct Unk_007965e0_s {
  u8 unk_00[0x1540];
  i32 value; // 0x1540
  void Set(i32 v);
};

struct Unk_007965f0_s {
  u8 unk_00[0x164c];
  u8 value; // 0x164c
  void Set(u8 v);
};

struct Unk_00796600_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  i32 Get();
};

// theRegistry's type table entry (saga EdType).
struct EdType { // size 0x10
  char *name;   // 0x0
  i32 size;     // 0x4
  void (*serialise)(EdStream &stream, void *data, i32 size, i32 type_id); // 0x8
  void (*extra)();                                                        // 0xc
  void Serialise(EdStream &stream);
};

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

struct EdDefunctListEntry : public CSListLink<EdDefunctListEntry> {
  EdClass *object_class; // 0x8
  void *object;          // 0xc
};

// theRegistry (0x009a92f0).
struct EdRegistry { // size 0x60
  static void *operator new(size_t, void *memory) { return memory; }
  EdRegistry() {
    unknown_04 = 0x10;
    unknown_08 = 0x10;
    unknown_0c = 0x10;
  }
  i32 initialised; // 0x00
  i32 unknown_04;
  i32 unknown_08;
  i32 unknown_0c;
  u32 unknown_10[1];
  char *table_14;                       // 0x14, 0x20-byte entries, inline name
  EdType *types;                        // 0x18
  EdClass *classes;                     // 0x1c
  EdNameMapping *mappings;              // 0x20
  EdObjectNotifier **notifiers;         // 0x24
  i32 (*create_object_guid)(i32 flags); // 0x28
  i32 table_14_capacity;                // 0x2c
  i32 table_14_count;                   // 0x30
  i32 type_cap;                         // 0x34
  i32 type_count;                       // 0x38
  i32 class_cap;                        // 0x3c
  i32 class_count;                      // 0x40
  i32 mapping_cap;                      // 0x44
  i32 mapping_count;                    // 0x48
  i32 notifier_cap;                     // 0x4c
  i32 notifier_count;                   // 0x50
  CSList<EdDefunctListEntry> defunct_objects; // 0x54

  i32 AddTable14Name(char *name);
  u32 *AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name);
  void Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32 table_1c_capacity,
                  i32 table_18_capacity, i32 mapping_capacity,
                  i32 notifier_capacity, i32 table_14_capacity);
  void RegisterBaseTypes();
  char *MapName(char *name);
  i32 FindTable14Index(char *name);
  u8 *FindTable14Entry(char *name);
  i32 FindTable18Index(char *name);
  u8 *FindTable18Entry(char *name);
  i32 FindTable1cIndex(char *name);
  u8 *FindTable1cEntry(char *name);
  u8 *GetTable14Entry(i32 index);
  i32 GetClassIndex(EdClass *object_class);
  EdClass *GetClass(i32 id);
  EdType *GetType(i32 id) {
    if (id >= 0 && id < type_count) {
      return &types[id];
    }
    return NULL;
  }
  void AddNotifier(EdObjectNotifier *notifier);
  void NotifyCreateObject(void *object, EdClass *object_class, void *source,
                          i32 index, i32 context, i32 flags);
  void NotifyDestroyObject(void *object, EdClass *object_class, i32 index,
                           i32 flags);
  void NotifyDefunctObject(void *object, EdClass *object_class, i32 flags);
  void NotifyReviveObject(void *object, EdClass *object_class, i32 flags);
  i32 RegisterType(char *name, i32 size, void (*serialise)(), void (*extra)()) {
    i32 index = type_count++;
    EdType *type = &types[index];
    type->name = name;
    type->size = size;
    type->serialise = (void (*)(EdStream &, void *, i32, i32))serialise;
    type->extra = extra;
    return index;
  }
  void ClassIFaceRender(i32 class_id, void *object, i32 flags);
  void Unk_00799c00(i32 class_id, void *object, i32 flags);
  void Unk_00799bd0(EdClass *object_class, void *object, i32 flags);
  void Unk_00799c40(EdClass *object_class, void *object, i32 flags);
  void *CreateObject(EdClassInterface *object_interface, void *source,
                     i32 index, i32 guid, i32 flags); // 0x79da20
  void DestroyObject(EdClassInterface *object_interface, void *object,
                     i32 index, i32 flags);
  void DefunctObject(EdClassInterface *object_interface, void *object,
                     i32 index, i32 flags);
  void *Unk_007a06d0(EdClassInterface *object_interface, void *source,
                     i32 flags);
  void GetStreamClassMapping(EdStream &stream, i32 *mapping, i32 &count,
                             i32 capacity);
  void Serialise(EdStream &stream);
  void SerialiseObjects(EdStream &stream, EdRegistry *source);
};

// TCS layout, from saga-pc editor/edlevelall.h
class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings() {} // only the vptr store shows in ~LevelEditor
  void AddMenuItems(struct eduimenu_s *menu);
  void Serialise(EdStream &stream);
  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};

// from saga-pc editor/edlevelall.cpp
class LevelEditor : public BaseThing {
public:
  LevelEditor();
  virtual const char *GetName();
  virtual void ProcessEvenWhenPaused(ThingProcessData *data);
  virtual void Display(ThingRenderData *data);
  EditorSettings settings; // 0x10
  i32 unknown_1c;          // 0x1c
  i32 active;              // 0x20
  char loading;            // 0x24
  u8 destroying_objects;   // 0x25
  char unknown_26[2];
  i32 buffer_from_front; // 0x28
  u32 unknown_2c;
  i32 scene_count; // 0x30
  struct Scene {   // size 0xa8
    char name[0x20];
    char directory[0x80];
    RiaScene *scene; // 0xa0
    union {          // 0xa4
      u32 flags;     // 2 editable, 4 saved
      struct {
        i32 active : 1;
        i32 editable : 1;
        i32 flag2 : 1;
        i32 visible : 1;
      };
    };
  } scenes[0x20];             // 0x34
  CSList<BaseEditor> editors; // 0x1534
  BaseEditor *current_editor; // 0x1540
  char save_filename[0x80];   // 0x1544
  char editor_filename[0x80]; // 0x15c4
  i32 file_version;           // 0x1644
  i32 multi_load_active;      // 0x1648
  char led_file_id;           // 0x164c
  VARIPTR buffer_cursor;      // 0x1650
  VARIPTR buffer_begin;       // 0x1654
  VARIPTR buffer_end;         // 0x1658

  i32 Load(char *filename, VARIPTR *buffer, VARIPTR *buffer_end, i32 flags);
  i32 Save();
  i32 ReadStream(EdFileInputStream &stream);
  i32 WriteStream(EdFileOutputStream &stream);
  i32 LoadState(VARIPTR *buffer, VARIPTR *buffer_end, VARIPTR *scratch_begin,
                VARIPTR *scratch_end, VARIPTR *file_begin, VARIPTR *file_end);
  i32 SaveState(VARIPTR *buffer, VARIPTR *buffer_end);
  i32 SaveState(i32 scene_index, VARIPTR *buffer, VARIPTR *buffer_end);
  void SetSaveFilename(char *name);
  i32 AddScene(char *name, u32 value, u32 flag, u32 extra);
  void SubInitialise(VARIPTR &buffer, VARIPTR &buffer_limit, i32 from_front);
  void RegisterEditor(BaseEditor *editor);
  void Flush();
  void ClearLevel(i32 index);
  void BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
  void EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end);
  void *FindScene(char *name);
  i32 FindSceneId(char *name);
  i32 IsSceneActive(void *scene);
  i32 IsEditable(i32 index);
  Scene *GetScene(u32 index);
  void *GetSceneHandle(u32 index);
  void SetSceneFlag3(u32 index, i32 value);
  i32 GetSceneFlag3(i32 index);
};

struct Unk_00798b60_s {
  u8 unk_00[0x30];
  i32 value; // 0x30
  void Set();
};

// Another constructor that clears its only member.
struct Unk_00798ff0_s {
  i32 value;
  Unk_00798ff0_s();
};

struct PlaceableHelper {
  struct ObjectType {
    char *name;
    PlaceableInterface *object_interface;
  };

  i32 object_type_count;       // 0x00
  i32 iteration_object_type;   // 0x04
  ObjectType object_types[16]; // 0x08

  void *GetNextObject(void *object);
  void *GetNextObject(void *object, i32 (*filter)(void *));
  Placeable *FindObject(char *name);
  Placeable *Find(char *name);
  i32 Find(char *name, Placeable **objects, i32 capacity);
  i32 IsEditorObject(ClassObject &object);
  void RegisterObjectType(char *name, PlaceableInterface *object_interface);
};

// The two render slots of the interface (vtable offsets 0x34 and 0x38).
struct EdClassRenderSlots {
  virtual void unknown_slot0();
  virtual void unknown_slot1();
  virtual void unknown_slot2();
  virtual void unknown_slot3();
  virtual void unknown_slot4();
  virtual void unknown_slot5();
  virtual void V6();
  virtual void unknown_slot7();
  virtual void unknown_slot8();
  virtual void unknown_slot9();
  virtual void unknown_slot10();
  virtual void unknown_slot11();
  virtual void unknown_slot12();
  virtual void Render(void *object, i32 flags);
  virtual void Unk_Slot14(void *object, i32 flags);
};

struct EdNameMapping {
  char *source;
  char *destination;
};

// TCS layout, from saga-pc editor/edlevelall.h
class EdInputStream : public EdStream {
public:
  EdInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);
  virtual ~EdInputStream() {}
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

struct Unk_00799780_s {
  u8 unk_00[0x38];
  i32 unk_38; // 0x38
  i32 unk_3c; // 0x3c
  i32 unk_40; // 0x40
  i32 unk_44; // 0x44
  i32 unk_48; // 0x48
  void Unk_00799780();
};

// The class record as the stream filter below reads it.
struct EdStreamClassView {
  u32 unknown_00;
  i32 flags;      // 0x4
  i32 unknown_08; // 0x8
};

// The stream fields the same filter reads.
struct EdStreamIncludeView {
  u8 unknown_00[0x14];
  i32 unknown_14; // 0x14
  u8 unknown_18[8];
  i32 flags; // 0x20
};

struct Unk_007998b0_Pair {
  u32 first;
  u32 second;
};

struct Unk_007998b0_s {
  u8 unk_00[0x20];
  Unk_007998b0_Pair *items; // 0x20
  u8 unk_24[0x24];
  i32 count; // 0x48
  i32 Add(u32 first, u32 second);
};

class SpecialObject : public Placeable { // size 0x24
public:
  nuhspecial_s special; // 0x18
  __forceinline SpecialObject() { NuSpecialClear(&special); }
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

struct EdVec4 {
  f32 x, y, z, w;
};

class SceneObject : public SpecialObject { // size 0x2c
public:
  SceneObject();
  // The body of SceneObject() again, inlined where LoadSlot constructs one.
  __forceinline SceneObject(i32 owned);
  static void *operator new(size_t size);
  static void operator delete(void *memory);
  virtual Placeable *Clone(i32 attributes) const;
  i32 editor_owned; // 0x24
  i32 hidden;       // 0x28
};

struct VuMtx {
  NUMTX matrix;
};

// TCS layout, from saga-pc editor/edlevelall.cpp; the getters copy into the
// caller's buffer instead of returning a pointer.
class SceneInstance : public SceneObject,
                      public CSListLink<SceneInstance> { // size 0xd0
public:
  SceneInstance();
  static void *operator new(size_t size);
  static void operator delete(void *memory);
  virtual const char *GetName() const;
  virtual void SetName(const char *value);
  virtual void GetInitialTransform(VuMtx *out) const;
  virtual void SetInitialTransform(const VuMtx *matrix);
  virtual void GetCurrentTransform(VuMtx *out) const;
  virtual void SetCurrentTransform(const VuMtx *matrix);
  virtual void GetInitialPosition(VuVec *out) const;
  virtual void SetInitialPosition(const VuVec *position);
  virtual void GetCurrentPosition(VuVec *out) const;
  virtual void SetCurrentPosition(const VuVec *position);
  virtual void Render(const VuMtx *matrix) const;
  virtual i32 GetVisibility() const;
  virtual void SetVisibility(i32 visible);
  __declspec(align(16)) VuMtx initial_transform; // 0x40
  VuMtx current_transform;                       // 0x80
  i32 visibility;                                // 0xc0
};

struct Unk0079a240View {
  u8 unknown_00[0x128];
  char name[1]; // 0x128
  void Unk_0079a240(const char *text);
};

// The pool as the class deletes use it: returns a block of an already rounded
// size to the free list for that size.
struct ScenePool : public ChainOwnerB {
  __forceinline void Free(void *memory, i32 size) {
    i32 slot = (size - 1) / 32;
    Unlink((char *)memory, size);
    *(ChainNodeB **)memory = bucket[slot];
    bucket[slot] = (ChainNodeB *)memory;
    count += 1;
    bucket_count[slot] += 1;
  }
  // ChainOwnerB::Release, inlined with the size rounded at run time.
  __forceinline void ReleaseBlock(void *memory, i32 size) {
    if (memory == NULL) {
      return;
    }
    i32 rounded = ((((size - 1) > 0 ? size - 1 : 0) / 32) + 1) * 32;
    i32 slot = (rounded - 1 > 0 ? rounded - 1 : 0) / 32;
    Unlink((char *)memory, rounded);
    if (slot < 0x8b) {
      *(ChainNodeB **)memory = bucket[slot];
      bucket[slot] = (ChainNodeB *)memory;
      count++;
      bucket_count[slot]++;
      return;
    }
    i32 used = Fn590ca0((ChainNodeB *)memory, rounded);
    if (used > peak) {
      peak = used;
    }
  }
  __forceinline void Delete(void *memory, i32 size) {
    if (memory == NULL) {
      return;
    }
    Free(memory, size);
  }

  // Release() with a constant size, as inlined into the class deletes.
  __forceinline void FreeChecked(void *p, i32 size) {
    if (p != NULL) {
      Unlink((char *)p, size);
      i32 index = (size - 1) / 32;
      ((ChainNodeB *)p)->next = bucket[index];
      bucket[index] = (ChainNodeB *)p;
      count++;
      bucket_count[index]++;
    }
  }

  // A string block with its capacity (rounded up to 32) in the first byte.
  __forceinline void AllocStringChecked(char *&out, i32 size) {
    i32 last = PoolMax(size - 1, 0);
    out = Alloc(size, 1, (i32)SOURCE_DIR "\\gameapi\\edlevel\\edstring.cpp",
                0x28);
    *out = (char)((last / 32 + 1) * 32);
  }
};

class SplinePointBlock : public CSListLink<SplinePointBlock> { // size 0x18
public:
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplinePointBlock", 0);
  }
  SplinePointBlock();
  SplinePointBlock(i32 requested_capacity);
  virtual ~SplinePointBlock() {
    if (points != NULL) {
      g_unk02a125cc->Release((ChainNodeB *)points, capacity * sizeof(VuVec), 0);
    }
  }
  static void operator delete(void *memory) {
    ((ScenePool *)g_unk02a125cc)->Free(memory, 0x20);
  }
  i32 capacity;    // 0x0c
  i32 point_count; // 0x10
  VuVec *points;   // 0x14
};

class EdOutputStream : public EdStream {
public:
  EdOutputStream();
  virtual ~EdOutputStream() {}
  virtual i32 SerialiseString(char *text, i32 count);
  virtual i32 SerialiseString(char **text);
  virtual i32 SerialiseString(char **text, i32 count);
};

struct EdFileBlockUnk { // size 0xc
  i32 position;
  i32 size;
  i32 name_offset;
};

struct EdFileBlockStackUnk {
  EdFileBlockUnk items[8]; // 0x0
  i32 count;               // 0x60
  EdFileBlockStackUnk();
};

struct Unk_0079bbc0_Stack {
  i32 items[8]; // 0x0
  i32 count;    // 0x20
  void Push(i32 item);
  i32 Pop();
};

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

class EdFileInputStream : public EdInputStream {
public:
  struct Block { // size 0xc
    i32 position;
    i32 size;
    i32 name_offset;
  };
  EdFileInputStream(MemoryBuffer *buffer, MemoryBuffer *secondary);
  void Close() { file = 0; }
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

class EdFileOutputStream : public EdOutputStream {
public:
  EdFileOutputStream();
  virtual ~EdFileOutputStream() {}
  void Open(i32 handle);
  void Close() { file = 0; }
  virtual i32 Eat(i32 size, i32 count);
  virtual i32 SerialiseBuffer(void *data, i32 size, i32 count);
  virtual char const *BeginBlock(char const *name);
  virtual void EndBlock();
  EdStack<i32, 8> block_positions; // 0x24
  i32 file;                        // 0x48
};

struct Unk_0079bb20_Block { // size 0xc
  i32 position;
  i32 size;
  i32 name_offset;
};

struct Unk_0079bb20_s {
  Unk_0079bb20_Block items[8]; // 0x0
  i32 count;                   // 0x60
  void Push(Unk_0079bb20_Block item);
  Unk_0079bb20_Block Pop();
  Unk_0079bb20_Block *Top();
};

struct Unk_0079bbd0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bbe0_Link {
  i32 unk_00;                  // 0x0
  Unk_0079bbe0_Link *next;     // 0x4
  Unk_0079bbe0_Link *previous; // 0x8
};

struct Unk_0079bbe0_List {
  Unk_0079bbe0_Link *first; // 0x0
  Unk_0079bbe0_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bbe0_Link *entry, Unk_0079bbe0_Link *position);
};

struct Unk_0079bc70_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bc80_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bc90_Link {
  Unk_0079bc90_Link *next;     // 0x0
  Unk_0079bc90_Link *previous; // 0x4
};

struct Unk_0079bc90_List {
  Unk_0079bc90_Link *first; // 0x0
  Unk_0079bc90_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079bc90_Link *entry, Unk_0079bc90_Link *position);
};

struct Unk_0079bd20_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079be00_Link {
  Unk_0079be00_Link *next;     // 0x0
  Unk_0079be00_Link *previous; // 0x4
};

struct Unk_0079be00_List {
  Unk_0079be00_Link *first; // 0x0
  Unk_0079be00_Link *last;  // 0x4
  i32 count;                // 0x8
  void InsertAfter(Unk_0079be00_Link *entry, Unk_0079be00_Link *position);
};

struct Unk_0079be80_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bec0_Stack {
  i32 items[16]; // 0x0
  i32 count;     // 0x40
  void Push(i32 value);
  i32 Pop();
  i32 *Top();
};

struct Unk_0079bee0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bef0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bf90_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079bfc0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079bff0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c010_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c100_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c110_s {
  u8 unk_00[0x4];
  i32 value; // 0x4
  i32 Get();
};

struct Unk_0079c200_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079c220_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c300_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079c330_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c3f0_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c410_s {
  i32 value; // 0x0
  i32 Get();
};

struct Unk_0079c4f0_s {
  u8 unk_00[0x8];
  i32 value; // 0x8
  i32 Get();
};

struct Unk_0079c520_s {
  i32 value; // 0x0
  i32 Get();
};

// Fixed-size serialisers: each passes one value's size to SerialiseBuffer.
class EdStreamValueView : public EdStream {
public:
  void Unk_0079c530(void *value);
  void Unk_0079c550(void *value);
  void Unk_0079c570(void *value);
  void Unk_0079c590(void *value);
  void Unk_0079c5b0(void *value);
  void Unk_0079c5d0(void *value);
};

struct Unk_0079c5f0_Mtx {
  f32 m[16]; // 0x0
  void SetIdentity();
};

// Keep the out-of-line copies of the inline stream constructors above.
struct __declspec(novtable) Unk_InlineUser_0079b1a0 : EdStream {
  Unk_InlineUser_0079b1a0(MemoryBuffer *buffer);
};

struct __declspec(novtable) Unk_InlineUser_0079c600 : EdInputStream {
  Unk_InlineUser_0079c600(MemoryBuffer *buffer);
};

struct __declspec(novtable) Unk_InlineUser_0079c650 : EdOutputStream {
  Unk_InlineUser_0079c650();
};

struct Unk_0079c7c0_s {
  u32 unknown_00[2];
  EdString name; // 0x8
  void SetName(const char *value);
};

// from saga-pc editor/edlevelall.cpp
struct SplinePointList : public CSList<SplinePointBlock> {
  i32 Count();
  void AddPoint(VuVec &point);
  void Clear();
  i32 GetPoint(i32 index, VuVec &point);
  ~SplinePointList();
  SplinePointArray *array; // 0x0c
};

struct Unk_0079c9d0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079c9d0_s();
};

struct SplineKnot : public CSListLink<SplineKnot> { // size 0x50
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineKnot", 0);
  }
  static void operator delete(void *memory);
  SplineKnot() { led_file = Placeable_CurrentLedFile; }
  void Smooth();
  __declspec(align(16)) VuVec position; // 0x10
  VuVec in_tangent;                     // 0x20
  VuVec out_tangent;                    // 0x30
  SplineObject *spline;                 // 0x40
  i16 led_file;                         // 0x44
};

struct SplineKnotList : public CSList<SplineKnot> {
  i32 GetPoint(i32 index, VuVec &point);
  ~SplineKnotList();
};

struct Unk_0079ca60_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079ca60_s();
};

// RTTI .?AVSplineObject@@, vtable 0x90af8c.
class SplineObject : public Placeable, // size 0x60
                     public CSListLink<SplineObject> {
public:
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "SplineObject", 0);
  }
  static void operator delete(void *memory);
  SplineObject() throw();
  virtual ~SplineObject();
  virtual Placeable *Clone(i32) const;
  virtual void GetInitialTransform(VuMtx *out) const;
  virtual void GetCurrentTransform(VuMtx *out) const;
  virtual void GetInitialPosition(VuVec *out) const;
  virtual void GetCurrentPosition(VuVec *out) const;
  SplineKnotList knots;   // 0x20
  SplinePointList points; // 0x2c
  u32 unknown_3c;         // 0x3c
  VuVec centre;           // 0x40
  f32 step;               // 0x50
  f32 height;             // 0x54
  i32 drop;               // 0x58
  i32 closed;             // 0x5c
  void DropPoint(VuVec &point);
  i32 ContainsPoint(VuVec *point);
  void GenBezierPoints();
  void GenLinearPoints();
  void ReverseKnots();
  void GenPointsAndCentre();
  void SmoothKnots();
};

struct Unk_0079cba0_Mtx {
  f32 m[16]; // 0x0
  void SetTranslation(nuvec_s *position);
};

struct Unk_0079cdd0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079cdd0_s();
};

struct Unk_0079ce20_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079ce20_s();
};

struct ClassObjectListEntry {
  ClassObjectListEntry *next;     // 0x0
  ClassObjectListEntry *previous; // 0x4
  ClassObject object;             // 0x8
};

struct ClassObjectList {
  ClassObjectListEntry *first; // 0x0
  i32 IsInList(ClassObject object);
  i32 IsInList(void *object, EdRef *reference);
  i32 IsInList(EdClass *editor_class);
  i32 GetAveragePosition(VuVec &average);
  i32 GetAveragePosition(VuVec &average, f32 &radius);
};

// View-list item (size 0x20) and view (stack of items at 0x10, count 0x50).
struct ViewLink {
  ViewLink *next;     // 0x0
  ViewLink *previous; // 0x4
  ViewLink() {
    ViewLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }
};

struct ViewItemList {
  struct ViewListItem *first;
  struct ViewListItem *last;
  i32 count;
  ViewItemList() : first(NULL), last(NULL), count(0) {}
};

struct ViewListItem : ViewLink {
  EdString name; // 0x8
  u32 unknown_0c;
  u32 unknown_10;
  ViewItemList list; // 0x14
  ViewListItem();
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdViewItem", 0);
  }
};

struct ViewStackOwner {
  u32 unknown_00[2];
  EdString name;           // 0x8
  ViewListItem *current;   // 0xc
  ViewListItem *items[16]; // 0x10: items[count - 1] is the current item
  i32 count;               // 0x50
  void AddItem(char *text);
  void PopItem();
  void Unk_0079cfe0(u32 a, u32 b);
};

struct Unk_0079d060_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079d060_s();
};

// saga EdRef::EdRef (0x79d330); allocated from the "EdRef" pool.
struct EdRefConstruct : EdRef {
  EdRefConstruct(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes,
                 EdControl *member_control, i32 group) throw();
  static void *operator new(size_t size);
};

// An EdRef read from a stream: EdRef (0x79d440 serialises it).
struct __declspec(novtable) EdRefSerialise : EdRef {
  static void *operator new(size_t, void *memory) throw() { return memory; }
  void Serialise(EdStream &stream, i32 *class_mapping);
};

struct EdRefConverted : EdRef {
  void GetConvertedData(void *object, i32 requested_type, void *data,
                        i32 data_size);
};

struct Unk_0079d770_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_0079d770_s();
};

struct EdCreatedObject {
  u8 pad0[8];
  u32 flags; // 0x8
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

struct Unk0079db10_s {
  i32 i0;
  i32 i4;
};

struct Unk_0079e130_Entry {
  Unk_0079e130_Entry *next; // 0x0
  i32 unk4;
  EdString name; // 0x8
};

struct Unk_0079e130_s {
  u8 pad0[0x18];
  Unk_0079e130_Entry *first; // 0x18

  Unk_0079e130_Entry *Unk_0079e130(const char *name);
};

struct EdRefSpecialObject : EdRefConstruct {
  EdRefSpecialObject(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control);
  EdRefSpecialObject(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control, i32 group) throw()
      : EdRefConstruct(type_name, member_name, offset, member_size,
                       member_attributes, member_control, group) {}
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);
};

// saga: SpecialObject; only the special is evidenced.
struct EDSPECIALOBJECT_s {
  u8 pad00[0x18];
  nuhspecial_s special; // 0x18
};

struct SceneInstanceList : public CSList<SceneInstance> {};

// theEdSystem.subsystems
struct EdSubSystemList {
  EdSubSystem *first;
  EdSubSystem *last;
  i32 count;
};

union EdFlags {
  i32 value;
  EdFlagBits bits;
};

struct PlaceableObjectType {
  char *name;
  void *object_interface;
};

struct PlaceableHelperView {
  i32 object_type_count;
  u32 unknown_04;
  PlaceableObjectType object_types[16];

  void Initialise();
};

struct SceneObjectInterface : public EdClassInterface {
  SceneObjectInterface() : scene_id(-1) {}
  virtual ~SceneObjectInterface() {}
  i32 scene_id; // 0x08
};

class SceneObjectHelper : public SceneObjectInterface,
                          public EdSubSystem { // 0x0c
public:
  SceneObjectHelper();
  virtual void ClearScene();
  virtual i32 GetObjectCount();
  virtual void *GetNextObject(void *object);
  virtual void *CreateObject(void *data, i32 index, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void LoadLevel(u32 slot);
  virtual void ClearLevel(i32 level);
  virtual void Unk54(i32 a, i32 b) { Unk58(a, b); }
  virtual void Unk58(i32, i32) {}
  virtual void GeneratePoints(i32, i32) {}
  virtual void SubRender();
  void Initialise();

  u32 unknown_18;
  u32 slots_1c[32]; // 0x1c
  u32 slots_9c[32]; // 0x9c
  u32 unknown_11c[1];
  i32 iteration_object_index; // 0x120
  i32 iteration_scene_index;  // 0x124
  char scene_filter[0x20];    // 0x128
  SceneInstanceList owned;    // 0x148
  i32 show_hidden_solid;      // 0x154
  i32 show_hidden_wire;       // 0x158
};

// An alternative, flat point array: i16 count at +0, 12-byte points at +8.
struct SplinePointArray {
  i16 count; // 0x00
  i16 unknown_02;
  u32 unknown_04;
  NUVEC *points; // 0x08
};

struct SplineObjectList : public CSList<SplineObject> {};

// Holds the -1 the constructor stores before the vtable pointer.
struct SplineHelperBase : public EdClassInterface {
  SplineHelperBase() : unknown_08(-1) {}
  i32 unknown_08; // 0x08
};

struct SplineHelper : public SplineHelperBase { // size 0x20
  SplineHelper();
  virtual ~SplineHelper() {}
  virtual void ClearScene();
  virtual i32 GetObjectCount();
  virtual void *GetNextObject(void *current);
  virtual void *CreateObject(void *data, i32 index, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void LoadLevel(u32 slot);
  virtual void ClearLevel(i32 level);
  virtual void Unk54(i32 a, i32 b);
  virtual void Unk58(i32, i32) {}
  virtual void GeneratePoints(i32 a, i32 b);
  virtual void SerialiseObject(EdStream &stream, void *object);

  SplineObjectList objects; // 0x0c
  i32 auto_generate_points; // 0x18
  u32 unknown_1c;

  void Initialise();
  SplineObject *Unk_0079ff10(const char *name);
  i32 Unk_0079ff50(char *name, SplineObject **found, i32 capacity);
};

// Slot 14 draws a scene instance.
struct SceneInstanceRenderView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void Unk18();
  virtual void Unk1c();
  virtual void Unk20();
  virtual void Unk24();
  virtual void Unk28();
  virtual void Unk2c();
  virtual void Unk30();
  virtual void Unk34();
  virtual void Render(void *context);
};

struct EdRefSpline : EdRefConstruct {
  EdRefSpline(char *type_name, char *member_name, i32 offset, i32 member_size,
              i32 member_attributes, EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

struct EdRefPlaceable : EdRefConstruct {
  EdRefPlaceable(char *type_name, char *member_name, i32 offset,
                 i32 member_size, i32 member_attributes,
                 EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

struct EdRefKnot : EdRefConstruct {
  EdRefKnot(char *type_name, char *member_name, i32 offset, i32 member_size,
            i32 member_attributes, EdControl *member_control) throw();
  void GetMemberData(void *object, i32 type, void *data, i32 size);
  void SetMemberData(void *object, i32 type, void *data, i32 size,
                     i16 *changed);
};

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

struct Unk_007a0570_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_007a0570_s();
};

struct EdSystem {
  CSList<EdSubSystem> subsystems;

  void RegisterSubSystem(EdSubSystem *subsystem);
  void Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front);
  void Reset();
  void Process(f32 value);
  void Unk_007a0630(f32 value);
  void Unk_007a0660();
};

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

struct EdView : public CSListLink<EdView> { // size 0x54
  static void *operator new(size_t size) {
    return g_unk02a125cc->Alloc(size, 1, (i32) "EdView", 0);
  }

  EdView();

  EdString name;                   // 0x08
  EdViewItem *current;             // 0x0c
  EdStack<EdViewItem *, 16> items; // 0x10
};

// The class's object interface; slot 4 walks the objects.
struct EdObjectWalkView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void *GetNextObject(void *current);
};

// An editor object that owns a list of views (list at 0x18).
struct EdViewOwner {
  u32 unknown_00[6];
  EdView *first; // 0x18
  EdView *last;  // 0x1c
  i32 count;     // 0x20

  EdView *AddView(char const *name);
};

// The object interface's slot 26 serialises the class-specific data.
struct EdObjectSerialiseView {
  virtual void Unk00();
  virtual void Unk04();
  virtual void Unk08();
  virtual void Unk0c();
  virtual void Unk10();
  virtual void Unk14();
  virtual void Unk18();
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
  virtual void Unk50();
  virtual void Unk54();
  virtual void Unk58();
  virtual void Unk5c();
  virtual void Unk60();
  virtual void Unk64();
  virtual void SerialiseObject(EdStream &stream, void *object);
};

struct Unk_007a2fc0_s {
  i32 field_00; // 0x0
  i32 field_04; // 0x4
  i32 field_08; // 0x8
  Unk_007a2fc0_s();
};

// Constructor of an unidentified class: clears its two dwords.
struct Unk007a45b0 {
  u32 unknown_00;
  u32 unknown_04;
  Unk007a45b0();
};

struct Unk007a4600Value {
  u32 first;
  u32 second;
};

struct Unk007a4600 {
  u32 key;
  Unk007a4600Value value;

  Unk007a4600(const u32 &new_key, const Unk007a4600Value &new_value);
};

// Unsigned comparisons on the first dword of an unidentified class.
struct Unk007a4620 {
  u32 key;
  i32 Unk_007a4620(const Unk007a4620 &other) const;
  i32 Unk_007a4630(const Unk007a4620 &other) const;
};

// A 12-byte entry of a table sorted by its key.
struct Unk007a4660Entry {
  Unk007a4660Entry() : unknown_04(0), unknown_08(0) {}
  u32 key;
  u32 unknown_04;
  u32 unknown_08;
};

i32 NewPrim;

// GLOBAL: LEGOBATMAN 0x02a125c4
static i32 NewMtl;

// Below the constructor so that it is inlined into the dynamic initialiser.
// GLOBAL: LEGOBATMAN 0x009a92e0
ClassEditor theClassEditor;

// theRegistry
// GLOBAL: LEGOBATMAN 0x009a92f0
EdRegistry theRegistry;

// GLOBAL: LEGOBATMAN 0x02a125bf
char Placeable_CurrentLedFile;

// GLOBAL: LEGOBATMAN 0x02a125c0
// The draw state is private to this TU here: SubRender only schedules like the
// original when the compiler knows nothing else aliases it.
static i32 g_unk02a125c0;

// GLOBAL: LEGOBATMAN 0x02a125c4

// Below the constructor so that it is inlined into the dynamic initialiser.
// GLOBAL: LEGOBATMAN 0x02a126a8
LevelEditor g_unk02a126a8;

// GLOBAL: LEGOBATMAN 0x009a9350
SceneObjectHelper theSceneObjectHelper;

// GLOBAL: LEGOBATMAN 0x009a94b0
SplineHelper theSplineHelper;

// GLOBAL: LEGOBATMAN 0x009a94d0
KnotHelper theKnotHelper;

// GLOBAL: LEGOBATMAN 0x02a141b0
Unk007a4660Entry g_unk02a141b0[0x100];

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h/
// numtx_inline_unk.h).
// FUNCTION: LEGOBATMAN 0x00795900
static f32 NuFabs(f32 f);

// FUNCTION: LEGOBATMAN 0x00795920
static f32 NuFdiv(f32 a, f32 b);

// FUNCTION: LEGOBATMAN 0x00795960
static i32 NuAngSubInline(i32 a, i32 b);

// FUNCTION: LEGOBATMAN 0x00795980
static f32 NuSinApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00795a20
static f32 NuCosApprox(i32 angle);

// FUNCTION: LEGOBATMAN 0x00795a30
static void NuVec4Copy(f32 *dst, f32 *src);

// FUNCTION: LEGOBATMAN 0x00795a50
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// FUNCTION: LEGOBATMAN 0x00795a70
static void NuVec4ZeroW1Inline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00795a80
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x00795aa0
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x00795ac0
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);

// FUNCTION: LEGOBATMAN 0x00795ae0
static f32 NuVecDotInline(f32 *a, f32 *b);

// FUNCTION: LEGOBATMAN 0x00795b00
static f32 NuVecMagSqrInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00795b30
static f32 NuVecMagInline(f32 *v);

// FUNCTION: LEGOBATMAN 0x00795b60
static void NuMtxCopyInline(f32 *dst, f32 *src);

// FUNCTION: LEGOBATMAN 0x00795bc0
static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m);

// FUNCTION: LEGOBATMAN 0x00795bd0
static void NuMtxSetTransInline(f32 *m, f32 *v);

// FUNCTION: LEGOBATMAN 0x00795bf0
static __declspec(noinline) f32 *NuMtxGetTransInline(f32 *m) { return m + 12; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c00
void VuVec::SetUnitY() {
  x = 0.0f;
  y = 1.0f;
  z = 0.0f;
  w = 1.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795c10
void VuVec::SetUnitZ() {
  x = 0.0f;
  y = 0.0f;
  z = 1.0f;
  w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x00795c20
VuVec &VuVec::operator/=(i32 scale) { return *this *= 1.0f / scale; }

// FUNCTION: LEGOBATMAN 0x00795c50
u8 *Unk_00795c50_s::Get(i32 i) { return entries[i]; }

// FUNCTION: LEGOBATMAN 0x00795c60
void Unk_00795c60(void) {}

// FUNCTION: LEGOBATMAN 0x00795c70
static void NuPrim2DAddCLR(u32 c);

// FUNCTION: LEGOBATMAN 0x00795ce0
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00795900(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = (f32)NuAngSubInline(i, (i32)a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Copy(v + 4, v);
  NuVec4Set(v, a, a, a, a);
  NuVec4ZeroW1Inline(v + 12);
  NuVecAddInline(v, v + 4, v + 8);
  NuVecSubInline(v, v + 4, v + 8);
  NuVecScaleInline(v + 8, v, a);
  v[6] = NuVecDotInline(v, v + 4);
  v[7] = NuVecMagSqrInline(v);
  v[48] = NuVecMagInline(v);
  NuMtxCopyInline(v + 32, v + 16);
  NuVecMtxTransformInline(v, v + 4, v + 8);
  NuMtxSetTransInline(v + 16, v);
  v[49] = NuMtxGetTransInline(v + 32)[0];
}

#define EDDRAW_PRIM_TRIANGLES 3

#define EDDRAW_PRIM_LINES 2

#define EDDRAW_PRIM_NONE 0

// SYNTHETIC: LEGOBATMAN 0x00795d20 CSList<struct EdRef>::First

// FUNCTION: LEGOBATMAN 0x00795d30
i32 Unk_00795d30_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00795d40
i32 Unk_00795d40_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x00795d50 MemoryBuffer::MemoryBuffer(void)

// Header inline (edtools_types.h).
// FUNCTION: LEGOBATMAN 0x00795d60
#if 0

void MemoryBuffer::Set(VARIPTR *begin, VARIPTR *finish);

#endif

// Header inline (edtools_types.h); its out-of-line copy is kept alive by
// Unk_AllocateUser at the end of this file.
// FUNCTION: LEGOBATMAN 0x00795d80
#if 0

void *MemoryBuffer::Allocate(u32 size, u32 alignment, i32 clear);

#endif

// SYNTHETIC: LEGOBATMAN 0x00795de0 EdString::EdString

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795df0
char *EdString::GetText() {
  if (data != NULL) {
    return data + 1;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00795e00
i32 Unk_00795e00_s::Get() {
  if (data != NULL) {
    return *data;
  }
  return 0;
}

// SYNTHETIC: LEGOBATMAN 0x00795e10 EdStream::~EdStream

// FUNCTION: LEGOBATMAN 0x00795e20
i32 Unk_00795e20_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00795e30
i32 Unk_00795e30_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00795e40
i32 Unk_00795e40_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00795e50
i32 Unk_00795e50_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00795e60
void Unk_00795e60_s::Set(i32 v) { value = v; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00795e70
void EdStream::SetLayer(i32 value) { layer = value; }

// SYNTHETIC: LEGOBATMAN 0x00795e80 EdStream::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x00795ea0 EdInputStream::~EdInputStream

// SYNTHETIC: LEGOBATMAN 0x00795eb0 EdOutputStream::~EdOutputStream

// SYNTHETIC: LEGOBATMAN 0x00795ec0 EdFileInputStream::Close

// SYNTHETIC: LEGOBATMAN 0x00795ed0 EdFileInputStream::~EdFileInputStream

// SYNTHETIC: LEGOBATMAN 0x00795ee0 EdFileOutputStream::Close

// SYNTHETIC: LEGOBATMAN 0x00795ef0 EdFileOutputStream::~EdFileOutputStream

// SYNTHETIC: LEGOBATMAN 0x00795f00 EdRefSerialise::operator new

// FUNCTION: LEGOBATMAN 0x00795f10
void Unk_00795f10(void) {}

// FUNCTION: LEGOBATMAN 0x00795f20
i32 Unk_00795f20_s::HasFlags(i32 mask) { return (flags & mask) != 0; }

// FUNCTION: LEGOBATMAN 0x00795f30
i32 EdClass::HasFlags(i32 mask) { return (flags & mask) != 0; }

// FUNCTION: LEGOBATMAN 0x00795f40
i32 Unk_00795f40_s::Get() { return value; }

// Pool news of the editor classes, tagged with the class name.
// SYNTHETIC: LEGOBATMAN 0x00795f50 EdViewItem::operator new

// FUNCTION: LEGOBATMAN 0x00795f70
void Unk_00795f70(void *p) {
  ((ScenePool *)g_unk02a125cc)->FreeChecked(p, 0x20);
}

// SYNTHETIC: LEGOBATMAN 0x00795fb0 EdView::operator new

// Pool delete of a 0x60-byte class.
// FUNCTION: LEGOBATMAN 0x00795fd0
void Unk_00795fd0(void *p) {
  ((ScenePool *)g_unk02a125cc)->FreeChecked(p, 0x60);
}

// FUNCTION: LEGOBATMAN 0x00796010
char *Unk_00796010_s::GetText() {
  if (data != NULL) {
    return data + 1;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00796020
i32 Unk_00796020(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796030
i32 Unk_00796030(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796040
i32 Unk_00796040(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796050
i32 Unk_00796050(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796060
i32 Unk_00796060(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796070
i32 Unk_00796070(void) { return 0; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796080
void ClassObject::ClearObject() {
  ed_class = NULL;
  object = NULL;
}

// FUNCTION: LEGOBATMAN 0x00796090
i32 Unk_00796090_s::Get() { return value != 0; }

// FUNCTION: LEGOBATMAN 0x007960a0
i32 Unk_007960a0_s::IsSame(Unk_007960a0_s &other) {
  if (unk_04 == other.unk_04 && unk_08 == other.unk_08) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x007960d0
i32 Unk_007960d0(void) { return 0; }

// SYNTHETIC: LEGOBATMAN 0x007960e0 BaseEditor::~BaseEditor

// FUNCTION: LEGOBATMAN 0x007960f0
const char *BaseEditor::GetName() { return ""; }

// FUNCTION: LEGOBATMAN 0x00796100
i32 BaseEditor::ReadBlock(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796110
void BaseEditor::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00796120
void BaseEditor::Serialise(EdStream &) {}

// FUNCTION: LEGOBATMAN 0x00796130
void BaseEditor::V6(i32) {}

// FUNCTION: LEGOBATMAN 0x00796140
void BaseEditor::ClearLevel(i32) {}

// FUNCTION: LEGOBATMAN 0x00796150
void BaseEditor::Flush() {}

// FUNCTION: LEGOBATMAN 0x00796160
void BaseEditor::Enter() {}

// FUNCTION: LEGOBATMAN 0x00796170
void BaseEditor::Exit() {}

// FUNCTION: LEGOBATMAN 0x00796180
void BaseEditor::V11(i32) {}

// FUNCTION: LEGOBATMAN 0x00796190
void BaseEditor::V12() {}

// TCS layout, from saga-pc editor/edlevelall.h

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// SYNTHETIC: LEGOBATMAN 0x007961a0 BaseEditor::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007961c0 ClassEditor::~ClassEditor

// SYNTHETIC: LEGOBATMAN 0x007961d0 EditorSettings::~EditorSettings

// SYNTHETIC: LEGOBATMAN 0x007961e0 EditorSettings::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00796200
i32 Unk_00796200_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00796210
void Unk_00796210_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00796220
i32 Unk_00796220_s::HasFlags(i32 mask) { return (flags & mask) != 0; }

// FUNCTION: LEGOBATMAN 0x00796230
char *Placeable::GetParams() { return params.data ? params.data + 1 : NULL; }

// FUNCTION: LEGOBATMAN 0x00796240
i32 Unk_00796240_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00796250
i32 Unk_00796250_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00796260
void Unk_00796260_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00796270
PlaceableInterface::PlaceableInterface() : scene_id(-1) {}

// FUNCTION: LEGOBATMAN 0x00796290
i32 Unk_00796290_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x007962a0 PlaceableInterface::~PlaceableInterface

// SYNTHETIC: LEGOBATMAN 0x007962b0 SplinePointBlock::operator new

// Pool delete of a 0x20-byte class.
// FUNCTION: LEGOBATMAN 0x007962d0
void Unk_007962d0(void *p) {
  ((ScenePool *)g_unk02a125cc)->FreeChecked(p, 0x20);
}

// FUNCTION: LEGOBATMAN 0x00796310
void Unk_00796310_s::Set(i32 v) { value = v; }

// SYNTHETIC: LEGOBATMAN 0x00796320 SplineKnot::operator new

// SYNTHETIC: LEGOBATMAN 0x00796340 SplineKnot::operator delete

// SYNTHETIC: LEGOBATMAN 0x00796380 SplineObject::operator new

// SYNTHETIC: LEGOBATMAN 0x007963a0 SplineObject::operator delete

// SYNTHETIC: LEGOBATMAN 0x007963e0 SplineHelper::~SplineHelper

// SYNTHETIC: LEGOBATMAN 0x007963f0 KnotHelper::KnotHelper

// SYNTHETIC: LEGOBATMAN 0x00796400 KnotHelper::ClearScene

// SYNTHETIC: LEGOBATMAN 0x00796410 KnotHelper::~KnotHelper

// SYNTHETIC: LEGOBATMAN 0x00796420 EdSubSystem::~EdSubSystem

// FUNCTION: LEGOBATMAN 0x00796430
void Unk_00796430(void) {}

// FUNCTION: LEGOBATMAN 0x00796440
void EdSubSystem::SubInitialise(VARIPTR &, VARIPTR &, i32) {}

// FUNCTION: LEGOBATMAN 0x00796450
void EdSubSystem::SubReset() {}

// FUNCTION: LEGOBATMAN 0x00796460
void EdSubSystem::Unk0c(f32) {}

// FUNCTION: LEGOBATMAN 0x00796470
void EdSubSystem::Unk10(f32) {}

// FUNCTION: LEGOBATMAN 0x00796480
void EdSubSystem::SubRender() {}

// SYNTHETIC: LEGOBATMAN 0x00796490 EdSubSystem::`scalar deleting destructor'
i32 NuFileWriteInt(i32 file, i32 value);

// SYNTHETIC: LEGOBATMAN 0x007964a0 SceneObject::operator new

// SYNTHETIC: LEGOBATMAN 0x007964c0 SceneObject::operator delete

// FUNCTION: LEGOBATMAN 0x00796500
i32 Unk_00796500_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x00796510 SceneInstance::operator new

// SYNTHETIC: LEGOBATMAN 0x00796530 SceneInstance::operator delete

// SYNTHETIC: LEGOBATMAN 0x00796570 SceneObjectHelper::~SceneObjectHelper

// FUNCTION: LEGOBATMAN 0x007965a0
i32 Unk_007965a0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x007965b0
void Unk_007965b0_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x007965c0
void Unk_007965c0_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x007965d0
void Unk_007965d0_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x007965e0
void Unk_007965e0_s::Set(i32 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x007965f0
void Unk_007965f0_s::Set(u8 v) { value = v; }

// FUNCTION: LEGOBATMAN 0x00796600
i32 Unk_00796600_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x00796610
void BaseEditor::Initialise(VARIPTR &begin, VARIPTR &finish, i32 value) {
  id = value;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796620
void BaseEditor::WriteBeginBlock(i32 file, i32 type) {
  g_unk02a12598[g_unk02a125b8++] = (i32)NuFilePos(file);
  NuFileWriteInt(file, type);
  NuFileWriteInt(file, 0);
  NuFileWriteInt(file, 0);
  NuFileWriteInt(file, 0);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796670
void BaseEditor::WriteEndBlock(i32 file) {
  g_unk02a125b8--;
  NuFileAlign(file, 15);
  i32 end = (i32)NuFilePos(file);
  NuFileSeek(file, g_unk02a12598[g_unk02a125b8] + 4, 0);
  NuFileWriteInt(file, end - g_unk02a12598[g_unk02a125b8]);
  NuFileSeek(file, end, 0);
}

// FUNCTION: LEGOBATMAN 0x007966d0
void BaseEditor::WriteMetaData(i32 file, i32 type, i32 version, i32 count) {
  NuFileWriteInt(file, 1);
  NuFileWriteInt(file, type);
  NuFileWriteInt(file, version);
  NuFileWriteInt(file, count);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796710
void BaseEditor::ReadBuffer(void **destination, void *source, i32 size) {
  if (id != 0) {
    memcpy(*destination, source, size);
  } else {
    *destination = source;
  }
}

// FUNCTION: LEGOBATMAN 0x00796740
i32 ClassEditor::ReadBlock(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x00796750
void ClassEditor::V4(i32) {}

// FUNCTION: LEGOBATMAN 0x00796760
void ClassEditor::V6(i32 level) {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    if (theRegistry.classes[i].object_interface != NULL) {
      theRegistry.classes[i].object_interface->LoadLevel(level);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007967b0
void ClassEditor::ClearLevel(i32 level) {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    if (theRegistry.classes[i].object_interface != NULL) {
      theRegistry.classes[i].object_interface->ClearLevel(level);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796800
void ClassEditor::Flush() {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    if (theRegistry.classes[i].object_interface != NULL) {
      theRegistry.classes[i].object_interface->ClearScene();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796840
void ClassEditor::Enter() {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    if (theRegistry.classes[i].object_interface != NULL) {
      theRegistry.classes[i].object_interface->v15();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796880
void ClassEditor::Exit() {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    if (theRegistry.classes[i].object_interface != NULL) {
      theRegistry.classes[i].object_interface->v16();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007968c0
void ClassEditor::Unk7968c0(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    EdClass *c = &theRegistry.classes[i];
    if (c->object_interface != NULL) {
      c->object_interface->Unk54((i32)a, (i32)b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796910
void ClassEditor::Unk796910(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    EdClass *c = &theRegistry.classes[i];
    if (c->object_interface != NULL) {
      c->object_interface->Unk58((i32)a, (i32)b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796960
void ClassEditor::Unk796960(MemoryBuffer *a, MemoryBuffer *b) {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    EdClass *c = &theRegistry.classes[i];
    if (c->object_interface != NULL) {
      c->object_interface->GeneratePoints((i32)a, (i32)b);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007969b0
void ClassEditor::Unk7969b0() {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    EdClass *c = &theRegistry.classes[i];
    if (c->object_interface != NULL) {
      c->object_interface->v24();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007969f0
void ClassEditor::Unk7969f0() {
  i32 i;
  for (i = 0; i < theRegistry.class_count; i++) {
    EdClass *c = &theRegistry.classes[i];
    if (c->object_interface != NULL) {
      c->object_interface->v25();
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00796a30
void Unk_00796a30(f32 value) { g_unk009a9224 = value; }

// FUNCTION: LEGOBATMAN 0x00796a40
f32 Unk_00796a40(void) { return g_unk009a9224; }

// FUNCTION: LEGOBATMAN 0x00796a50
i32 Unk796a50(NUVEC *p) {
  __declspec(align(16)) NUVEC a;
  __declspec(align(16)) NUVEC d;
  f32 dist;
  i32 result = 1;

  if (g_unk009a9224 > 0.0f) {
    a = (*(NUVEC *)&global_camera.mtx.m30);
    d.x = a.x - p->x;
    d.y = a.y - p->y;
    d.z = a.z - p->z;
    dist = d.x * d.x + d.y * d.y + d.z * d.z;
    if (dist > g_unk009a9224 * g_unk009a9224) {
      result = 0;
    }
  }
  return result;
}

// saga EdDrawBegin's first-use material setup; LB1 splits it off.
// FUNCTION: LEGOBATMAN 0x00796af0
void Unk796af0(void) {
  if (EdDrawMtl[0] == NULL) {
    EdDrawMtl[0] = NuMtlCreate3D(1);
    EdDrawMtl[0]->attribs.cull_mode = 2;
    EdDrawMtl[0]->attribs.alpha_mode = 1;
    NuMtlUpdate(EdDrawMtl[0]);
    EdDrawMtl[1] = NuMtlCreate3D(1);
    EdDrawMtl[1]->attribs.cull_mode = 2;
    EdDrawMtl[1]->attribs.z_mode = 3;
    EdDrawMtl[1]->attribs.alpha_mode = 1;
    NuMtlUpdate(EdDrawMtl[1]);
  }
}

#define EDDRAW_PRIM_PENDING 1

// saga EdDrawBegin without the material setup, which is Unk796af0.
// FUNCTION: LEGOBATMAN 0x00796b90
void EdDrawBegin(i32 mtl) {
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = mtl;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796bb0
void EdDrawEnd(void) {
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrimFlushCount2();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
}

// from saga-pc editor/edlevelall.cpp (EdDrawMtx)
// FUNCTION: LEGOBATMAN 0x00796be0
void Unk00796be0(NUMTX *matrix) {
  EdDrawEnd();
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = matrix;
}

// FUNCTION: LEGOBATMAN 0x00796c30
void Unk00796c30(NUVEC *a, NUVEC *b, NUVEC *c, i32 *colour) {
  FUN_006f5cc0(0xc, 5, (struct PrimMtl *)EdDrawMtl[0], (struct DLMtx *)NewMtx);
  u32 vertex_colour = 0xffff0000;
  if (colour != NULL) {
    vertex_colour = *colour;
  }
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(a->x, a->y, a->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(b->x, b->y, b->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(c->x, c->y, c->z);
  NuPrimFlushCount2();
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796d40
void Unk00796d40(NUVEC *a, NUVEC *b, i32 colour) {
  if (Unk796a50(a) && Unk796a50(b)) {
    if (NewPrim == EDDRAW_PRIM_PENDING) {
      FUN_006f5cc0(0xe, 5, (struct PrimMtl *)EdDrawMtl[NewMtl],
                   (struct DLMtx *)NewMtx);
      NewPrim = EDDRAW_PRIM_LINES;
    }
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZInline(a->x, a->y, a->z);
    NuPrim2DAddCLR(colour);
    NuPrim2DAddXYZInline(b->x, b->y, b->z);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796e40
void Unk00796e40(NUVEC *position, f32 size, i32 colour) {
  if (Unk796a50(position)) {
    VuVec start;
    __declspec(align(16)) VuVec end;
    start.y = end.y = position->y;
    start.z = end.z = position->z;
    start.x = position->x - size;
    end.x = position->x + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
    start.x = end.x = position->x;
    start.y = position->y - size;
    end.y = position->y + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
    start.y = end.y = position->y;
    start.z = position->z - size;
    end.z = position->z + size;
    Unk00796d40(&start.xyz, &end.xyz, colour);
  }
}

// d = VuVec(px, py, pz, 1.0f), member by member through a temporary.
#define VUSET(d, px, py, pz)                                                   \
  {                                                                            \
    VuVec t_;                                                                  \
    t_.x = px;                                                                 \
    t_.y = py;                                                                 \
    t_.z = pz;                                                                 \
    t_.w = 1.0f;                                                               \
    d.x = t_.x;                                                                \
    d.y = t_.y;                                                                \
    d.z = t_.z;                                                                \
    d.w = t_.w;                                                                \
  }

// saga-pc editor/edlevelall.cpp VuVec helpers
#define VuCopy4(d, s)                                                          \
  NuVec4Copy((f32 *)&(d).x, (f32 *)&static_cast<const VuVec &>(s).x)

#define VuScale4(d, s, k) NuVecScaleInline((f32 *)&(d).x, (f32 *)&(s).x, k)

static inline VuVec VuVecMake(f32 x, f32 y, f32 z, f32 w) {
  VuVec v;
  v.x = x;
  v.y = y;
  v.z = z;
  v.w = w;
  return v;
}

void EdDrawPolyTri(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour);

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00796f20
void EdDrawLineCircleX(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  if (Unk796a50((NUVEC *)centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = 0.0f;
    base.z = radius;
    VuCopy4(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuCopy4(previous, point);
      NuVecRotateX(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuCopy4(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour);
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797050
void EdDrawLineCircleY(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  if (Unk796a50((NUVEC *)centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = 0.0f;
    base.z = radius;
    VuCopy4(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuCopy4(previous, point);
      NuVecRotateY(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuCopy4(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour);
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797180
void EdDrawLineCircleZ(VuVec *centre, f32 radius, i32 colour, i32 segments) {
  i32 colour_local = colour;
  if (Unk796a50((NUVEC *)centre)) {
    VuVec base;
    VuVec point;
    __declspec(align(16)) VuVec previous;
    i32 i;
    base.x = 0.0f;
    base.y = radius;
    base.z = 0.0f;
    VuCopy4(point, base + *centre);
    for (i = 1; i <= segments; i++) {
      VuCopy4(previous, point);
      NuVecRotateZ(&point.xyz, &base.xyz, i * (0x10000 / segments));
      VuCopy4(point, point + *centre);
      Unk00796d40(&previous.xyz, &point.xyz, colour_local);
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007972b0
void EdDrawLineArrow(NUMTX *transform, f32 size, i32 colour) {
  VuVec points[4];
  __declspec(align(16)) VuVec point;
  i32 i;
  if (Unk796a50((NUVEC *)&transform->m30)) {
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = -size;
    point.w = 0.0f;
    VuCopy4(points[0], point);
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[1], point);
    point.x = size * 0.5f;
    point.y = 0.0f;
    point.z = 0.0f;
    point.w = 0.0f;
    VuCopy4(points[2], point);
    point.x = -size * 0.5f;
    point.y = 0.0f;
    point.z = 0.0f;
    point.w = 0.0f;
    VuCopy4(points[3], point);
    for (i = 0; i < 4; i++) {
      NuVecMtxTransform(&points[i].xyz, &points[i].xyz, (numtx_s *)transform);
    }
    Unk00796d40(&points[0].xyz, &points[1].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[3].xyz, colour);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007973b0
void EdDrawLineCube(NUMTX *transform, f32 size, i32 colour) {
  VuVec points[9];
  __declspec(align(16)) VuVec point;
  i32 i;
  if (Unk796a50((NUVEC *)&transform->m30)) {
    point.x = size;
    point.y = size;
    point.z = -size;
    point.w = 0.0f;
    VuCopy4(points[0], point);
    point.x = size;
    point.y = size;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[1], point);
    point.x = -size;
    point.y = size;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[2], point);
    point.x = -size;
    point.y = size;
    point.z = -size;
    point.w = 0.0f;
    VuCopy4(points[3], point);
    point.x = size;
    point.y = -size;
    point.z = -size;
    point.w = 0.0f;
    VuCopy4(points[4], point);
    point.x = size;
    point.y = -size;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[5], point);
    point.x = -size;
    point.y = -size;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[6], point);
    point.x = -size;
    point.y = -size;
    point.z = -size;
    point.w = 0.0f;
    VuCopy4(points[7], point);
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = size;
    point.w = 0.0f;
    VuCopy4(points[8], point);
    for (i = 0; i < 9; i++) {
      NuVecMtxTransform(&points[i].xyz, &points[i].xyz, (numtx_s *)transform);
    }
    Unk00796d40(&points[0].xyz, &points[1].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[3].xyz, &points[0].xyz, colour);
    Unk00796d40(&points[0].xyz, &points[2].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[3].xyz, colour);
    Unk00796d40(&points[4].xyz, &points[5].xyz, colour);
    Unk00796d40(&points[5].xyz, &points[6].xyz, colour);
    Unk00796d40(&points[6].xyz, &points[7].xyz, colour);
    Unk00796d40(&points[7].xyz, &points[4].xyz, colour);
    Unk00796d40(&points[0].xyz, &points[4].xyz, colour);
    Unk00796d40(&points[1].xyz, &points[5].xyz, colour);
    Unk00796d40(&points[2].xyz, &points[6].xyz, colour);
    Unk00796d40(&points[3].xyz, &points[7].xyz, colour);
    Unk00796d40(&points[5].xyz, &points[8].xyz, colour);
    Unk00796d40(&points[6].xyz, &points[8].xyz, colour);
  }
}

// from saga-pc editor/edlevelall.cpp _EdDrawLineSphere
// FUNCTION: LEGOBATMAN 0x00797690
void EdDrawLineSphere(NUVEC *center, f32 radius, f32 scale, i32 colour) {
  NUVEC *center_local = center;
  VuVec first;
  __declspec(align(16)) VuVec second;
  f64 radius_squared;
  f32 first_radius;
  f32 second_radius;
  f32 first_height;
  f32 second_height;
  i32 latitude;
  i32 angle;
  f32 cosine;
  f32 sine;
  if (Unk796a50(center_local)) {
    radius_squared = radius * radius;
    for (latitude = 0; latitude < 8; latitude++) {
      if (latitude < 4) {
        first_radius = NuSinApprox(latitude * 0x1000) * radius;
      } else {
        first_radius = NuSinApprox((8 - latitude) * 0x1000) * radius;
      }
      if (latitude < 3) {
        second_radius = NuSinApprox((latitude + 1) * 0x1000) * radius;
      } else {
        second_radius = NuSinApprox((7 - latitude) * 0x1000) * radius;
      }
      first_height =
          NuFsqrt((f32)(radius_squared - first_radius * first_radius)) * scale;
      second_height =
          NuFsqrt((f32)(radius_squared - second_radius * second_radius)) *
          scale;
      if (latitude > 4) {
        first_height = -first_height;
      }
      if (latitude > 3) {
        second_height = -second_height;
      }
      first_height += center_local->y;
      second_height += center_local->y;
      for (angle = 0; angle < 0x10000; angle += 0x2000) {
        cosine = NuCosApprox(angle);
        sine = NuSinApprox(angle);
        VuCopy4(first,
                VuVecMake(center_local->x + first_radius * cosine, first_height,
                          center_local->z + first_radius * sine, 1.0f));
        VuCopy4(second,
                VuVecMake(center_local->x + second_radius * cosine,
                          second_height, center_local->z + second_radius * sine,
                          1.0f));
        Unk00796d40(&first.xyz, &second.xyz, colour);
        if (latitude != 0) {
          VuCopy4(
              second,
              VuVecMake(
                  center_local->x + first_radius * NuCosApprox(angle + 0x2000),
                  first_height,
                  center_local->z + first_radius * NuSinApprox(angle + 0x2000),
                  1.0f));
          Unk00796d40(&first.xyz, &second.xyz, colour);
        }
      }
    }
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797910
void EdDrawPolyTri(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour) {
  i32 vertex_colour = colour;
  if (NewPrim == EDDRAW_PRIM_PENDING) {
    FUN_006f5cc0(0xc, 5, (struct PrimMtl *)EdDrawMtl[NewMtl],
                 (struct DLMtx *)NewMtx);
    NewPrim = EDDRAW_PRIM_TRIANGLES;
  }
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(a->x, a->y, a->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(b->x, b->y, b->z);
  NuPrim2DAddCLR(vertex_colour);
  NuPrim2DAddXYZInline(c->x, c->y, c->z);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00797a30
void EdDrawPolySector(NUVEC *center, f32 radius, i32 axis, i32 first_angle,
                      i32 last_angle, i32 colour, i32 segments) {
  __declspec(align(16)) VuVec first;
  __declspec(align(16)) VuVec second;
  i32 step;
  i32 angle;
  i32 remaining;
  if (segments == 0) {
    segments = 16;
  }
  step = 0x10000 / segments;
  if (first_angle < last_angle) {
    remaining = NuAngSubInline(last_angle, first_angle);
    angle = first_angle;
  } else {
    remaining = NuAngSubInline(first_angle, last_angle);
    angle = last_angle;
  }
  if (remaining <= 0) {
    return;
  }
  do {
    i32 delta;
    if (remaining > step) {
      delta = step;
      remaining -= step;
    } else {
      delta = remaining;
      remaining = 0;
    }
    i32 next_angle = angle + delta;
    switch (axis) {
    case 1:
      first.SetUnitZ();
      VuScale4(first, first, -radius);
      NuVecRotateY(&first.xyz, &first.xyz, -angle);
      second.SetUnitZ();
      VuScale4(second, second, -radius);
      NuVecRotateY(&second.xyz, &second.xyz, -next_angle);
      break;
    case 2:
      first.SetUnitY();
      VuScale4(first, first, radius);
      NuVecRotateZ(&first.xyz, &first.xyz, -angle);
      second.SetUnitY();
      VuScale4(second, second, radius);
      NuVecRotateZ(&second.xyz, &second.xyz, -next_angle);
      break;
    case 0:
      first.SetUnitZ();
      VuScale4(first, first, radius);
      NuVecRotateX(&first.xyz, &first.xyz, -angle);
      second.SetUnitZ();
      VuScale4(second, second, radius);
      NuVecRotateX(&second.xyz, &second.xyz, -next_angle);
      break;
    }
    first.x += center->x;
    first.y += center->y;
    first.z += center->z;
    second.x += center->x;
    second.y += center->y;
    second.z += center->z;
    EdDrawPolyTri(center, &first.xyz, &second.xyz, colour);
    angle = next_angle;
  } while (remaining > 0);
}

// from saga-pc editor/edlevelall.cpp EdDrawPolyCylinder
// FUNCTION: LEGOBATMAN 0x00797cb0
void Unk00797cb0(NUMTX *matrix, f32 half_height, f32 radius, f32 top_radius,
                 i32 segments, u32 colour, i32 cap_bottom, i32 cap_top) {
  VuVec a;
  __declspec(align(16)) VuVec b;
  VuVec c;
  f32 scale = top_radius / radius;
  u32 dark = ((((colour >> 16) & 0xff) * 0xdc00) & 0xff0000) |
             ((((colour & 0xff) * 0xdc) >> 8) & 0xff) |
             ((((colour >> 8) & 0xff) * 0xdc) & 0xff00) | (colour & 0xff000000);
  u32 tri_colour = 0;
  f32 s0;
  f32 c0;
  f32 s1;
  f32 c1;
  f32 s2;
  f32 c2;
  i32 i;

  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrimFlushCount2();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = matrix;
  s0 = NuSinApprox(0) * radius;
  c0 = NuCosApprox(0) * radius;
  for (i = 0; i < segments; i++) {
    i32 angle;
    tri_colour = (i & 1) ? dark : colour;
    angle = ((i + 1) << 16) / segments;
    s1 = NuSinApprox(angle) * radius;
    c1 = NuCosApprox(angle) * radius;
    VUSET(a, s0 * scale, c0 * scale, half_height);
    VUSET(b, s1 * scale, c1 * scale, half_height);
    VUSET(c, s1, c1, -half_height);
    EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
    VUSET(a, s0 * scale, c0 * scale, half_height);
    VUSET(b, s1, c1, -half_height);
    VUSET(c, s0, c0, -half_height);
    EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
    s0 = s1;
    c0 = c1;
  }
  if (cap_bottom != 0 || cap_top != 0) {
    i32 angle = 0x10000 / segments;
    s0 = NuSinApprox(0) * radius;
    c0 = NuCosApprox(0) * radius;
    s1 = NuSinApprox(angle) * radius;
    c1 = NuCosApprox(angle) * radius;
    for (i = 0; i < segments - 2; i++) {
      angle = ((i + 2) << 16) / segments;
      s2 = NuSinApprox(angle) * radius;
      c2 = NuCosApprox(angle) * radius;
      if (cap_top != 0) {
        VUSET(a, s0 * scale, c0 * scale, half_height);
        VUSET(b, s2 * scale, c2 * scale, half_height);
        VUSET(c, s1 * scale, c1 * scale, half_height);
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
      }
      if (cap_bottom != 0) {
        VUSET(a, s0, c0, -half_height);
        VUSET(b, s1, c1, -half_height);
        VUSET(c, s2, c2, -half_height);
        EdDrawPolyTri(&a.xyz, &b.xyz, &c.xyz, tri_colour);
      }
      s1 = s2;
      c1 = c2;
    }
  }
  if (NewPrim != EDDRAW_PRIM_NONE) {
    if (NewPrim == EDDRAW_PRIM_LINES || NewPrim == EDDRAW_PRIM_TRIANGLES) {
      NuPrimFlushCount2();
    }
    NewPrim = EDDRAW_PRIM_NONE;
  }
  Unk796af0();
  NewPrim = EDDRAW_PRIM_PENDING;
  NewMtl = 0;
  NewMtx = 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007981e0
void EdDrawPolyCylinderEx(VuVec *start, VuVec *end, i32 sides, i32 colour,
                          i32 cap_colour, f32 radius, f32 limit, f32 offset) {
  __declspec(align(16)) NUMTX transform;
  VuVec direction;
  VuVec center;
  NUANGVEC angles;
  f32 length;
  f32 inverse_length;
  f32 half_length;
  f32 first_radius;
  f32 second_radius;
  VuCopy4(direction, *end - *start);
  length = NuVecMagInline((f32 *)&direction);
  if (length > 0.0f) {
    NuVecScaleInline(&direction.x, &direction.x, 1.0f / length);
    if (direction.x == 0.0f && direction.z == 0.0f) {
      angles.x = 0x2000;
      angles.y = 0;
    } else {
      angles.y = NuAtan2D(direction.x, direction.z);
      NuVecRotateY(&direction.xyz, &direction.xyz, -angles.y);
      angles.x = -NuAtan2D(direction.y, direction.z);
    }
    angles.z = 0;
    VuCopy4(center, (*end + *start) * 0.5f);
    NuMtxSetRotateXYZVU0(&transform, &angles);
    NuMtxTranslate(&transform, &center.xyz);
    half_length = length * 0.5f;
    first_radius = radius * half_length;
    second_radius = first_radius * 0.1f;
    if (limit > first_radius) {
      first_radius = limit;
    }
    if (first_radius > offset) {
      first_radius = offset;
    }
    if (limit > second_radius) {
      second_radius = limit;
    }
    if (second_radius > offset) {
      second_radius = offset;
    }
    Unk00797cb0(&transform, half_length, first_radius, second_radius, sides,
                colour, 1, 1);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798470
void EdDrawPolyArrow(NUVEC *from, NUVEC *to, i32 segments, i32 colour,
                     f32 min_radius, f32 max_radius, f32 radius_scale,
                     f32 radius_bias) {
  __declspec(align(16)) NUMTX matrix;
  VuVec delta;
  __declspec(align(16)) NUVEC4 rotated;
  NUVEC4 position;
  NUANGVEC angles;
  f32 length;
  f32 inverse;
  f32 half_length;
  f32 radius;

  NuVecSubInline(&delta.x, &to->x, &from->x);
  length = NuFsqrt(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
  if (length > 0.0f) {
    inverse = 1.0f / length;
    VuCopy4(*(VuVec *)&rotated, delta * inverse);
    half_length = length * (f64)0.4f;
    radius = half_length * radius_scale + radius_bias;
    if (rotated.x == 0.0f && rotated.z == 0.0f) {
      angles.x = -0x4000;
      angles.y = 0;
    } else {
      angles.y = NuAtan2D(rotated.x, rotated.z);
      NuVecRotateY((nuvec_s *)&rotated, (nuvec_s *)&rotated, -angles.y);
      angles.x = -NuAtan2D(rotated.y, rotated.z);
    }
    angles.z = 0;
    if (radius < min_radius) {
      radius = min_radius;
    }
    if (radius > max_radius) {
      radius = max_radius;
    }
    VuCopy4(*(VuVec *)&position, *(VuVec *)from + delta * 0.4f);
    NuMtxSetRotateXYZVU0(&matrix, &angles);
    NuMtxTranslate(&matrix, (nuvec_s *)&position);
    Unk00797cb0(&matrix, half_length, radius, radius, segments, colour, 1, 0);
    NuMtxTranslateNeg(&matrix, (nuvec_s *)&position);
    VuCopy4(*(VuVec *)&position, *(VuVec *)to - delta * 0.1f);
    NuMtxTranslate(&matrix, (nuvec_s *)&position);
    radius *= (f64)1.6f;
    half_length *= 0.25f;
    Unk00797cb0(&matrix, half_length, radius, 0.0f, segments, colour, 1, 0);
  }
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007987b0
void EdDrawPolyAxis(NUMTX *transform, f32 size, i32 opacity) {
  NUVEC *origin = (NUVEC *)&transform->m30;
  __declspec(align(16)) VuVec tip;
  tip.x = transform->m00 * size;
  tip.y = transform->m01 * size;
  tip.z = transform->m02 * size;
  VuCopy4(tip, *(VuVec *)origin + tip);
  EdDrawPolyArrow(origin, &tip.xyz, 8, ((opacity & 0xff) | 0xff000000),
                  size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
  {
    VuVec axis;
    axis.x = transform->m10 * size;
    axis.y = transform->m11 * size;
    axis.z = transform->m12 * size;
    VuCopy4(tip, *(VuVec *)origin + axis);
    EdDrawPolyArrow(origin, &tip.xyz, 8, (((opacity & 0xff) << 8) | 0xff000000),
                    size * (f64)0.02f, size * (f64)0.02f, 0.02f, 0.0f);
  }
  {
    VuVec axis;
    axis.x = transform->m20 * size;
    axis.y = transform->m21 * size;
    axis.z = transform->m22 * size;
    VuCopy4(tip, *(VuVec *)origin + axis);
    EdDrawPolyArrow(origin, &tip.xyz, 8,
                    (((opacity & 0xff) << 16) | 0xff000000), size * (f64)0.02f,
                    size * (f64)0.02f, 0.02f, 0.0f);
  }
}

// SYNTHETIC: LEGOBATMAN 0x007989a0 LevelEditor::~LevelEditor

// FUNCTION: LEGOBATMAN 0x007989b0
void LevelEditor::BeginMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  source.Set(buffer, buffer_end);
  if (buffer_from_front == 0) {
    this->buffer_end = *buffer_end;
    this->buffer_begin.addr = buffer_end->addr - 0x40000;
  }
  buffer_cursor = this->buffer_begin;
  scratch.Set(&buffer_cursor, &this->buffer_end);
  multi_load_active = 1;
  theClassEditor.Unk796910(&source, &scratch);
}

// FUNCTION: LEGOBATMAN 0x00798a50
void LevelEditor::EndMultiLoad(VARIPTR *buffer, VARIPTR *buffer_end) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  source.Set(buffer, buffer_end);
  if (buffer_from_front == 0) {
    this->buffer_end = *buffer_end;
    this->buffer_begin.addr = buffer_end->addr - 0x40000;
  }
  buffer_cursor = this->buffer_begin;
  scratch.Set(&buffer_cursor, &this->buffer_end);
  theClassEditor.Unk796960(&source, &scratch);
  multi_load_active = 0;
  led_file_id = 0xff;
}

// FUNCTION: LEGOBATMAN 0x00798af0
i32 Unk_00798af0(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x00798b00
void LevelEditor::SetSaveFilename(char *name) {
  if (name != NULL) {
    NuStrCpy(save_filename, name);
    NuStrCpy(editor_filename, save_filename);
    char *extension = NuStrRChr(editor_filename, '.');
    if (extension != NULL) {
      *extension = 0;
    }
    NuStrCat(editor_filename, EdLevelFileExtension);
  } else {
    save_filename[0] = 0;
    editor_filename[0] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x00798b60
void Unk_00798b60_s::Set() { value = 0; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798b70
i32 LevelEditor::FindSceneId(char *name) {
  for (i32 i = 0; i < 32; i++) {
    if (NuStrICmp(scenes[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00798bb0
void *LevelEditor::FindScene(char *name) {
  for (i32 i = 0; i < scene_count; i++) {
    if (NuStrICmp(name, scenes[i].name) == 0) {
      return scenes[i].scene;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00798c00
void *LevelEditor::GetSceneHandle(u32 index) {
  if (index <= 31) {
    return scenes[index].scene;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00798c20
LevelEditor::Scene *LevelEditor::GetScene(u32 index) {
  if (index <= 31) {
    return &scenes[index];
  }
  return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798c40
i32 LevelEditor::IsSceneActive(void *scene) {
  for (i32 i = 0; i < scene_count; i++) {
    if (scene == scenes[i].scene) {
      return scenes[i].active;
    }
  }
  return 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798c90
i32 LevelEditor::IsEditable(i32 index) {
  if (index == -1) {
    return 1;
  }
  if ((u32)index <= 31 && (scenes[index].editable || !scenes[index].active)) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00798cc0
void LevelEditor::SetSceneFlag3(u32 index, i32 value) {
  if (index <= 31) {
    scenes[index].visible = value;
  }
}

// FUNCTION: LEGOBATMAN 0x00798cf0
i32 LevelEditor::GetSceneFlag3(i32 index) {
  if (index < 0) {
    return 1;
  }
  if (index < 32) {
    return scenes[index].visible;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00798d20
void LevelEditor::ProcessEvenWhenPaused(ThingProcessData *data) {}

// FUNCTION: LEGOBATMAN 0x00798d30
void LevelEditor::Display(ThingRenderData *data) {}

// FUNCTION: LEGOBATMAN 0x00798d40
inline EdString::~EdString() {
  if (data != NULL)
    g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00798d60
void EdString::Set(const char *value) {
  if (value != NULL) {
    u32 size = NuStrLen(value) + 2;
    if (data != NULL && size > *(u8 *)data) {
      g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
      data = NULL;
    }
    if (data == NULL) {
      ((ScenePool *)g_unk02a125cc)->AllocStringChecked(data, size);
    }
    NuStrNCpy(data + 1, value, 250);
  } else if (data != NULL) {
    g_unk02a125cc->Release((ChainNodeB *)data, *(u8 *)data, 0);
    data = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x00798e20
void Placeable::GetInitialPosition(VuVec *out) const {
  __declspec(align(16)) NUMTX m;
  GetInitialTransform((VuMtx *)&m);
  VuCopy4(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOBATMAN 0x00798e60
void Placeable::SetInitialPosition(const VuVec *position) {
  __declspec(align(16)) NUMTX m;
  GetInitialTransform((VuMtx *)&m);
  NuMtxTranslate(&m, (NUVEC *)position);
}

// FUNCTION: LEGOBATMAN 0x00798e90
void Placeable::GetCurrentPosition(VuVec *out) const {
  __declspec(align(16)) NUMTX m;
  GetCurrentTransform((VuMtx *)&m);
  VuCopy4(*out, *(VuVec *)&m.m30);
}

// FUNCTION: LEGOBATMAN 0x00798ed0
void Placeable::SetCurrentPosition(const VuVec *position) {
  __declspec(align(16)) NUMTX m;
  GetCurrentTransform((VuMtx *)&m);
  NuMtxTranslate(&m, (NUVEC *)position);
}

// FUNCTION: LEGOBATMAN 0x00798f00
Placeable *PlaceableInterface::Find(char *name) {
  for (Placeable *object = static_cast<Placeable *>(GetNextObject(NULL));
       object != NULL;
       object = static_cast<Placeable *>(GetNextObject(object))) {
    if (NuStrICmp(name, (char *)object->GetName()) == 0) {
      return object;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00798f50
i32 PlaceableInterface::Find(char *name, Placeable **objects, i32 capacity) {
  Placeable *object = static_cast<Placeable *>(GetNextObject(NULL));
  i32 count = 0;
  while (object != NULL && count < capacity) {
    if (NuStrIStr((char *)object->GetName(), name) != NULL) {
      objects[count++] = object;
    }
    object = static_cast<Placeable *>(GetNextObject(object));
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00798fc0
i32 PlaceableInterface::DebugOutputObjects() {
  void *object = GetNextObject(NULL);
  i32 count = 0;
  while (object != NULL) {
    count++;
    object = GetNextObject(object);
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x00798ff0
Unk_00798ff0_s::Unk_00798ff0_s() : value(0) {}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799000
void PlaceableHelper::RegisterObjectType(char *name,
                                         PlaceableInterface *object_interface) {
  ObjectType *type = &object_types[object_type_count++];
  type->name = name;
  type->object_interface = object_interface;
  object_interface->scene_id = object_type_count;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799020
Placeable *PlaceableHelper::FindObject(char *name) {
  for (i32 index = 0; index < object_type_count; index++) {
    PlaceableInterface *object_interface = object_types[index].object_interface;
    for (Placeable *object =
             static_cast<Placeable *>(object_interface->GetNextObject(NULL));
         object != NULL; object = static_cast<Placeable *>(
                             object_interface->GetNextObject(object))) {
      if (NuStrICmp((char *)object->GetName(), name) == 0) {
        return object;
      }
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x007990a0
void *PlaceableHelper::GetNextObject(void *object) {
  void *next = NULL;
  if (object == NULL) {
    iteration_object_type = 0;
  }
  if (iteration_object_type < object_type_count) {
    while (next == NULL && iteration_object_type < object_type_count) {
      next =
          object_types[iteration_object_type].object_interface->GetNextObject(
              object);
      if (next == NULL) {
        iteration_object_type++;
        object = NULL;
      }
    }
  }
  return next;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007990e0
void *PlaceableHelper::GetNextObject(void *object, i32 (*filter)(void *)) {
  for (object = GetNextObject(object); object != NULL;
       object = GetNextObject(object)) {
    if (filter(object) != 0) {
      break;
    }
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x00799150
Placeable *PlaceableHelper::Find(char *name) {
  for (i32 index = 0; index < object_type_count; index++) {
    Placeable *object = object_types[index].object_interface->Find(name);
    if (object != NULL) {
      return object;
    }
  }
  return NULL;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799190
i32 PlaceableHelper::Find(char *name, Placeable **objects, i32 capacity) {
  i32 count = 0;
  for (i32 index = 0; index < object_type_count; index++) {
    PlaceableInterface *object_interface = object_types[index].object_interface;
    count += object_interface->Find(name, objects + count, capacity - count);
  }
  return count;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x007991e0
i32 PlaceableHelper::IsEditorObject(ClassObject &object) {
  if (object.object != NULL) {
    for (i32 index = 0; index < object_type_count; index++) {
      if (object_types[index].object_interface->object_class ==
          object.ed_class) {
        return 1;
      }
    }
  }
  return 0;
}

// Stores a 16-bit source value as the given member type.
// FUNCTION: LEGOBATMAN 0x00799230
void FUN_00799230(i32 type, void *dst, i32 unused, void *src) {
  i16 *value = (i16 *)src;
  if (type == g_unk02a125d8) {
    *(char *)dst = *(char *)value;
  } else if (type == g_unk02a125e0) {
    *(i32 *)dst = *value;
  } else if (type == g_unk02a125e4) {
    *(__int64 *)dst = *value;
  } else if (type == g_unk02a125e8) {
    *(f32 *)dst = *value;
  }
}

// Stores an integer source value as the given member type.
// FUNCTION: LEGOBATMAN 0x007992a0
void Unk007992a0(i32 type, void *dst, i32 unused, void *src, i32 size) {
  if (type == g_unk02a125d8) {
    *(char *)dst = *(char *)src;
  } else if (type == g_unk02a125dc) {
    *(i16 *)dst = *(i16 *)src;
  } else if (type == g_unk02a125e4) {
    *(__int64 *)dst = *(i32 *)src;
  } else if (type == g_unk02a125e8) {
    *(f32 *)dst = (f32) * (i32 *)src;
  }
}

// Member type writers for the vector types (registered by RegisterBaseTypes).
// FUNCTION: LEGOBATMAN 0x00799300
void FUN_00799300(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 4, 3);
}

// FUNCTION: LEGOBATMAN 0x00799320
void FUN_00799320(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 4, 3);
}

// FUNCTION: LEGOBATMAN 0x00799340
void FUN_00799340(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 4, 16);
}

#pragma auto_inline(off)

// Keeps MemoryBuffer::Allocate(u32, u32, i32) (inline in edtools_types.h)
// alive as an out-of-line copy in this TU.
void *Unk_AllocateUser(MemoryBuffer *buffer, u32 size, u32 alignment,
                       i32 clear) {
  return buffer->Allocate(size, alignment, clear);
}

#pragma auto_inline()

// keep-alive for EdStream's vtable (scalar deleting destructor at 0x795e80)
#pragma auto_inline(off)

#pragma auto_inline()

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)

#pragma inline_depth()

// GLOBAL: LEGOBATMAN 0x009a9224
f32 g_unk009a9224 = 50.0f;

// GLOBAL: LEGOBATMAN 0x009a9228
char *EdLevelFileExtension = ".led";

// GLOBAL: LEGOBATMAN 0x02a12590
NUMTL *EdDrawMtl[2] = {0};

// GLOBAL: LEGOBATMAN 0x02a12598
i32 g_unk02a12598[8] = {0}; // saga BaseEditor::blockStart

// GLOBAL: LEGOBATMAN 0x02a125b8
i32 g_unk02a125b8 = 0; // saga BaseEditor::blockDepth

// GLOBAL: LEGOBATMAN 0x02a125c8
NUMTX *NewMtx = 0;

// GLOBAL: LEGOBATMAN 0x02a125cc
ChainOwnerB *g_unk02a125cc = 0;

// GLOBAL: LEGOBATMAN 0x02a125d8
i32 g_unk02a125d8 = 0; // "Char"

// GLOBAL: LEGOBATMAN 0x02a125dc
i32 g_unk02a125dc = 0;

// GLOBAL: LEGOBATMAN 0x02a125e0
i32 g_unk02a125e0 = 0;

// GLOBAL: LEGOBATMAN 0x02a125e4
i32 g_unk02a125e4 = 0;

// GLOBAL: LEGOBATMAN 0x02a125e8
i32 g_unk02a125e8 = 0;

// GLOBAL: LEGOBATMAN 0x009a922c
f32 BezierLineTolerance = 0.01f;

// GLOBAL: LEGOBATMAN 0x009a9230
i32 BezierLineMaxDepth = 2;

// TCS layout, from saga-pc editor/edlevelall.h

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799360
void SerialiseString(EdStream &stream, void *data, i32 count) {
  stream.SerialiseString(static_cast<char *>(data), count);
}

// FUNCTION: LEGOBATMAN 0x00799380
void Unk_00799380(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 4, 3);
}

#define Unk_007993a0_GetScene(index)                                           \
  ((u32)(index) <= 31 ? (nugscn_s *)g_unk02a126a8.scenes[index].scene : NULL)

// saga: SerialiseNuHSpecial
// FUNCTION: LEGOBATMAN 0x007993a0
void Unk_007993a0(EdStream &stream, void *data, i32) {
  nuhspecial_s *special = static_cast<nuhspecial_s *>(data);
  if (stream.mode == 2) {
    char *name = NuSpecialGetName(special);
    stream.SerialiseString(name, 0);
  }
  if (stream.mode == 1) {
    char name[128];
    stream.SerialiseString(name, 128);
    NuSpecialFind(NULL, special, name, 0);
    for (i32 index = 0; index < g_unk02a126a8.scene_count; index++) {
      if (NuSpecialFind(Unk_007993a0_GetScene(index), special, name, 0)) {
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00799470
void *EdClassInterface::GetNextObject(void *current, i32 (*filter)(void *)) {
  void *next = GetNextObject(current);
  while (next != NULL && filter(next) == 0) {
    next = GetNextObject(next);
  }
  return next;
}

// FUNCTION: LEGOBATMAN 0x007994c0
void *EdRef::GetMemberObject(void *object) {
  void *member = (u8 *)object + member_offset;
  if (member != 0) {
    if (attributes & 0x40000000)
      return *(void **)member;
    return member;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x007994e0
void __stdcall Unk_007994e0(i32 a, i32 b, i32 c, i32 d) {}

// FUNCTION: LEGOBATMAN 0x007994f0
i32 EdRefAttribute::GetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
  if (attributes & attribute) {
    if ((attribute & 8) && type_id == g_unk02a12604) {
      __declspec(align(16)) numtx_s matrix;
      GetMemberData(object, g_unk02a12604, &matrix, 0);
      NuMemCpy(data, &matrix.m30, 0x10);
      return 1;
    }
    GetMemberData(object, requested_type, data, data_size);
    return 1;
  }
  return 0;
}

// saga: EdRef::SetAttributeData
// FUNCTION: LEGOBATMAN 0x00799570
i32 EdRefAttribute::SetAttributeData(void *object, i32 attribute,
                                     i32 requested_type, void *data,
                                     i32 data_size) {
  if (attributes & attribute) {
    if ((attribute & 8) && type_id == g_unk02a12604) {
      __declspec(align(16)) numtx_s matrix;
      GetMemberData(object, g_unk02a12604, &matrix, 0);
      NuMemCpy(&matrix.m30, data, 0x10);
      SetMemberData(object, g_unk02a12604, &matrix, 0, 0);
      return 1;
    }
    SetMemberData(object, requested_type, data, data_size, 0);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00799620
void EdRegistry::Initialise(VARIPTR &buffer, VARIPTR &, i32 table_1c_capacity,
                            i32 table_18_capacity, i32 mapping_capacity,
                            i32 notifier_capacity, i32 table_14_capacity) {
  if (table_14_capacity < 1)
    table_14_capacity = 1;
  this->table_14_capacity = table_14_capacity;
  type_cap = table_18_capacity;
  class_cap = table_1c_capacity;
  mapping_cap = mapping_capacity;
  notifier_cap = notifier_capacity;
  table_14_count = 1;
  type_count = 0;
  class_count = 0;
  mapping_count = 0;
  notifier_count = 0;
  ((u8 *&)table_14) = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += this->table_14_capacity * 0x20;
  memset(((u8 *&)table_14), 0, this->table_14_capacity * 0x20);
  ((u8 *&)types) = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += type_cap * 0x10;
  memset(((u8 *&)types), 0, type_cap * 0x10);
  ((u8 *&)classes) = (u8 *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += class_cap * 0x28;
  memset(((u8 *&)classes), 0, class_cap * 0x28);
  mappings = (EdNameMapping *)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += mapping_cap * 8;
  memset(mappings, 0, mapping_cap * 8);
  notifiers = (EdObjectNotifier **)((buffer.addr + 15) & ~15);
  buffer.addr = (buffer.addr + 15) & ~15;
  buffer.addr += notifier_cap * 4;
  memset(notifiers, 0, notifier_cap * 4);
  initialised = 1;
}

// FUNCTION: LEGOBATMAN 0x00799780
void Unk_00799780_s::Unk_00799780() {
  unk_38 = 0;
  unk_40 = 0;
  unk_48 = 0;
}

// saga: EdStreamIncludesClass
// FUNCTION: LEGOBATMAN 0x00799790
i32 __fastcall EdStreamIncludesClass(EdStreamClassView *object_class,
                                     EdStreamIncludeView *stream) {
  i32 result = 1;
  if (stream->flags & 0x400000) {
    if (object_class->flags & 0x400000)
      result = 0;
  } else {
    if (object_class->flags & 0x10000000)
      result = 0;
    if (object_class->unknown_08 != stream->unknown_14)
      result = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x007997c0
i32 EdRegistry::AddTable14Name(char *name) {
  if (name == 0)
    return 0;
  i32 index = 1;
  while (index < table_14_count) {
    if (NuStrICmp((char *)(((u8 *&)table_14) + index * 0x20), name) == 0)
      return index;
    index++;
  }
  index = table_14_count;
  table_14_count++;
  NuStrNCpy((char *)(((u8 *&)table_14) + index * 0x20), name, 0x20);
  return index;
}

// SYNTHETIC: LEGOBATMAN 0x00799830 EdRegistry::RegisterType

// FUNCTION: LEGOBATMAN 0x00799860
u32 *EdRegistry::AddTable1cEntry(u32 a, u32 *prev, u32 b, char *name) {
  i32 slot = class_count;
  class_count = slot + 1;
  u32 *entry = (u32 *)(((u8 *&)classes) + slot * 0x28);
  entry[0] = a;
  entry[9] = (u32)prev;
  entry[1] = b;
  entry[2] = AddTable14Name(name);
  if (prev != 0)
    prev[1] = (u32)entry;
  return entry;
}

// FUNCTION: LEGOBATMAN 0x007998b0
i32 Unk_007998b0_s::Add(u32 first, u32 second) {
  Unk_007998b0_Pair *item = &items[count++];
  item->first = first;
  item->second = second;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x007998e0
char *EdRegistry::MapName(char *name) {
  for (i32 index = 0; index < mapping_count; index++) {
    if (NuStrICmp(mappings[index].source, name) == 0) {
      return mappings[index].destination;
    }
  }
  return name;
}

// FUNCTION: LEGOBATMAN 0x00799930
i32 EdRegistry::FindTable14Index(char *name) {
  for (i32 index = 0; index < table_14_count; index++) {
    if (NuStrICmp((char *)(((u8 *&)table_14) + index * 0x20), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799980
u8 *EdRegistry::FindTable14Entry(char *name) {
  for (i32 index = 0; index < table_14_count; index++) {
    if (NuStrICmp((char *)(((u8 *&)table_14) + index * 0x20), name) == 0) {
      return ((u8 *&)table_14) + index * 0x20;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x007999d0
u8 *EdRegistry::GetTable14Entry(i32 index) {
  if (index >= 0 && index < table_14_count)
    return ((u8 *&)table_14) + index * 0x20;
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x007999f0
i32 EdRegistry::FindTable18Index(char *name) {
  for (i32 index = 0; index < type_count; index++) {
    if (NuStrICmp(*(char **)(((u8 *&)types) + index * 0x10), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799a40
u8 *EdRegistry::FindTable18Entry(char *name) {
  for (i32 index = 0; index < type_count; index++) {
    if (NuStrICmp(*(char **)(((u8 *&)types) + index * 0x10), name) == 0) {
      return ((u8 *&)types) + index * 0x10;
    }
  }
  return NULL;
}

// SYNTHETIC: LEGOBATMAN 0x00799a90 EdRegistry::GetType

// FUNCTION: LEGOBATMAN 0x00799ab0
i32 EdRegistry::FindTable1cIndex(char *name) {
  for (i32 index = 0; index < class_count; index++) {
    if (NuStrICmp(*(char **)(((u8 *&)classes) + index * 0x28), name) == 0) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00799b00
i32 EdRegistry::GetClassIndex(EdClass *object_class) {
  return object_class - (EdClass *)((u8 *&)classes);
}

// FUNCTION: LEGOBATMAN 0x00799b20
u8 *EdRegistry::FindTable1cEntry(char *name) {
  for (i32 index = 0; index < class_count; index++) {
    if (NuStrICmp(*(char **)(((u8 *&)classes) + index * 0x28), name) == 0) {
      return ((u8 *&)classes) + index * 0x28;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x00799b70
EdClass *EdRegistry::GetClass(i32 id) {
  if (id >= 0 && id < class_count)
    return &((EdClass *)((u8 *&)classes))[id];
  return 0;
}

// saga: EdRegistry::ClassIFaceRender
// FUNCTION: LEGOBATMAN 0x00799b90
void EdRegistry::ClassIFaceRender(i32 class_id, void *object, i32 flags) {
  EdClass *object_class = GetClass(class_id);
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Render(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799bd0
void EdRegistry::Unk_00799bd0(EdClass *object_class, void *object, i32 flags) {
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Render(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799c00
void EdRegistry::Unk_00799c00(i32 class_id, void *object, i32 flags) {
  EdClass *object_class = GetClass(class_id);
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Unk_Slot14(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799c40
void EdRegistry::Unk_00799c40(EdClass *object_class, void *object, i32 flags) {
  if (object_class != NULL && object_class->object_interface != NULL) {
    ((EdClassRenderSlots *)object_class->object_interface)
        ->Unk_Slot14(object, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799c70
void EdRegistry::AddNotifier(EdObjectNotifier *notifier) {
  if (notifier_count < notifier_cap) {
    notifiers[notifier_count] = notifier;
    notifier_count++;
  }
}

// FUNCTION: LEGOBATMAN 0x00799c90
void EdRegistry::NotifyCreateObject(void *object, EdClass *object_class,
                                    void *source, i32 index, i32 context,
                                    i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyCreateObject(object, object_class, source, index,
                                     context, flags);
  }
}

// Kept out of line: the original calls it from ClearLevel.
#pragma auto_inline(off)
// FUNCTION: LEGOBATMAN 0x00799ce0
void EdRegistry::NotifyDestroyObject(void *object, EdClass *object_class,
                                     i32 index, i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyDestroyObject(object, object_class, index, flags);
  }
}
#pragma auto_inline()

// FUNCTION: LEGOBATMAN 0x00799d20
void EdRegistry::NotifyDefunctObject(void *object, EdClass *object_class,
                                     i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyDefunctObject(object, object_class, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x00799d60
inline void EdRegistry::NotifyReviveObject(void *object, EdClass *object_class,
                                           i32 flags) {
  for (i32 i = 0; i < notifier_count; i++) {
    notifiers[i]->NotifyReviveObject(object, object_class, flags);
  }
}

// saga: EdStreamIncludesMember
// FUNCTION: LEGOBATMAN 0x00799da0
static i32 EdStreamIncludesMember(EdStream &stream, EdRef *member,
                                  i32 *class_mapping) {
  i32 result = 1;
  if (stream.flags & 0x400000) {
    if (member->attributes & 0x400000) {
      result = 0;
    }
  } else {
    if (member->attributes & 0x10000000) {
      result = 0;
    }
    if ((member->attributes & 0x80000000) && class_mapping != NULL &&
        class_mapping[member->type_id] == -1) {
      result = 0;
    }
  }
  return result;
}

// Keeps EdStreamIncludesMember alive and static until its caller is in this
// file.
i32 Unk_InlineUser_00799da0(EdStream &stream, EdRef *members,
                            i32 *class_mapping) {
  i32 count = 0;
  for (EdRef *member = members; member != NULL; member = member->next) {
    if (EdStreamIncludesMember(stream, member, class_mapping))
      count++;
  }
  for (EdRef *member = members; member != NULL; member = member->next) {
    if (EdStreamIncludesMember(stream, member, class_mapping))
      count--;
  }
  return count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x00799de0
inline EditorSettings::EditorSettings() {
  cursor_radius = 1.0f;
  snap_terrain = 1;
}

// FUNCTION: LEGOBATMAN 0x00799e00
i32 SpecialObject::Exists() { return NuSpecialExistsFn(&special); }

// FUNCTION: LEGOBATMAN 0x00799e10
const char *SpecialObject::GetName() const {
  return NuSpecialGetName((nuhspecial_s *)&special);
}

// FUNCTION: LEGOBATMAN 0x00799e20
i32 SpecialObject::GetNumMtls() { return NuSpecialNumMtls(&special); }

// FUNCTION: LEGOBATMAN 0x00799e30
void *SpecialObject::GetMtl(i32 index) {
  return NuSpecialGetMtl(&special, index);
}

// FUNCTION: LEGOBATMAN 0x00799e50
i32 SpecialObject::GetVisibility() const {
  return NuSpecialGetVisibilityFn(const_cast<nuhspecial_s *>(&special));
}

// FUNCTION: LEGOBATMAN 0x00799e60
void SpecialObject::SetVisibility(i32 visible) {
  NuSpecialSetVisibility(&special, visible);
}

// FUNCTION: LEGOBATMAN 0x00799e80
i32 SpecialObject::GetCollision() const {
  return NuSpecialGetCollision(const_cast<nuhspecial_s *>(&special)) != 0;
}

// FUNCTION: LEGOBATMAN 0x00799ea0
void SpecialObject::SetCollision(i32 enabled) {
  NuSpecialSetCollision(const_cast<nuhspecial_s *>(&special), enabled);
}

// FUNCTION: LEGOBATMAN 0x00799ec0
f32 SpecialObject::GetRadius() const {
  f32 radius = 1.0f;
  f32 centre[3];
  nuhspecial_s *sp = const_cast<nuhspecial_s *>(&special);
  if (NuSpecialExistsFn(sp)) {
    NuSpecialGetRadius(sp, (NUVEC *)centre, &radius);
  }
  return radius;
}

// FUNCTION: LEGOBATMAN 0x00799f00
void SpecialObject::GetInitialTransform(VuMtx *out) const {
  *(numtx_s *)out = *NuSpecialGetMtx((nuhspecial_s *)&special);
}

// FUNCTION: LEGOBATMAN 0x00799f20
void SpecialObject::SetInitialTransform(const VuMtx *matrix) {
  NuSpecialSetMtx(&special, (numtx_s *)matrix);
}

// FUNCTION: LEGOBATMAN 0x00799f40
void SpecialObject::GetCurrentTransform(VuMtx *out) const {
  *(numtx_s *)out = *NuSpecialGetDrawMtx((nuhspecial_s *)&special);
}

// FUNCTION: LEGOBATMAN 0x00799f60
void SpecialObject::SetCurrentTransform(const VuMtx *matrix) {
  NuSpecialSetDrawMtx(&special, (numtx_s *)matrix);
}

// FUNCTION: LEGOBATMAN 0x00799f80
void SpecialObject::GetInitialPosition(VuVec *out) const {
  *(nuvec_s *)out = *NuSpecialGetPos((nuhspecial_s *)&special);
}

// FUNCTION: LEGOBATMAN 0x00799fb0
void SpecialObject::SetInitialPosition(const VuVec *) {}

// FUNCTION: LEGOBATMAN 0x00799fc0
void SpecialObject::GetCurrentPosition(VuVec *out) const {
  *(nuvec_s *)out = *NuSpecialGetDrawPos((nuhspecial_s *)&special);
}

// FUNCTION: LEGOBATMAN 0x00799ff0
void SpecialObject::SetCurrentPosition(const VuVec *position) {
  NuSpecialSetDrawPos(&special, (nuvec_s *)position);
}

// FUNCTION: LEGOBATMAN 0x0079a010
void SpecialObject::Render(const VuMtx *matrix) const {
  if (matrix != NULL) {
    NuSpecialDrawAt((nuhspecial_s *)&special, (numtx_s *)matrix);
  } else {
    NuSpecialDrawAt((nuhspecial_s *)&special,
                    NuSpecialGetDrawMtx((nuhspecial_s *)&special));
  }
}

#define EdCopyVec4(dst, src)                                                   \
  do {                                                                         \
    EdVec4 &copy_to = (dst);                                                   \
    const EdVec4 &copy_from = (src);                                           \
    copy_to.x = copy_from.x;                                                   \
    copy_to.y = copy_from.y;                                                   \
    copy_to.z = copy_from.z;                                                   \
    copy_to.w = copy_from.w;                                                   \
  } while (0)

// FUNCTION: LEGOBATMAN 0x0079a040
i32 SceneInstance::GetVisibility() const { return visibility; }

// FUNCTION: LEGOBATMAN 0x0079a050
void SceneInstance::SetVisibility(i32 visible) { visibility = visible; }

// FUNCTION: LEGOBATMAN 0x0079a060
void SceneInstance::GetInitialTransform(VuMtx *out) const {
  NuMtxCopyInline((f32 *)out, const_cast<f32 *>((f32 *)&initial_transform));
}

// FUNCTION: LEGOBATMAN 0x0079a070
void SceneInstance::SetInitialTransform(const VuMtx *matrix) {
  NuMtxCopyInline((f32 *)&initial_transform, (f32 *)matrix);
}

// FUNCTION: LEGOBATMAN 0x0079a080
void SceneInstance::GetCurrentTransform(VuMtx *out) const {
  NuMtxCopyInline((f32 *)out, const_cast<f32 *>(((f32 *)&current_transform)));
}

// FUNCTION: LEGOBATMAN 0x0079a0a0
void SceneInstance::SetCurrentTransform(const VuMtx *matrix) {
  NuMtxCopyInline(((f32 *)&current_transform), (f32 *)matrix);
}

// FUNCTION: LEGOBATMAN 0x0079a0c0
void SceneInstance::GetInitialPosition(VuVec *out) const {
  __declspec(align(16)) EdVec4 position;
  EdCopyVec4(position, *(const EdVec4 *)&((f32 *)&initial_transform)[12]);
  EdCopyVec4(*(EdVec4 *)out, position);
}

// FUNCTION: LEGOBATMAN 0x0079a110
void SceneInstance::SetInitialPosition(const VuVec *position) {
  EdCopyVec4((*(EdVec4 *)&current_transform.matrix.m30),
             *(const EdVec4 *)position);
  (*(EdVec4 *)&current_transform.matrix.m30).w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0079a150
void SceneInstance::GetCurrentPosition(VuVec *out) const {
  __declspec(align(16)) EdVec4 position;
  EdCopyVec4(position, (*(EdVec4 *)&current_transform.matrix.m30));
  EdCopyVec4(*(EdVec4 *)out, position);
}

// FUNCTION: LEGOBATMAN 0x0079a1b0
void SceneInstance::SetCurrentPosition(const VuVec *position) {
  EdCopyVec4((*(EdVec4 *)&current_transform.matrix.m30),
             *(const EdVec4 *)position);
  (*(EdVec4 *)&current_transform.matrix.m30).w = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0079a1f0
void SceneInstance::Render(const VuMtx *) const {
  NuSpecialDrawAt(const_cast<nuhspecial_s *>(&special),
                  (numtx_s *)((f32 *)&current_transform));
}

// SYNTHETIC: LEGOBATMAN 0x0079a210 SceneObjectHelper::Unk58

// SYNTHETIC: LEGOBATMAN 0x0079a220 SceneObjectHelper::GeneratePoints

// SYNTHETIC: LEGOBATMAN 0x0079a230 SceneObjectHelper::Unk54

// FUNCTION: LEGOBATMAN 0x0079a240
void Unk0079a240View::Unk_0079a240(const char *text) {
  if (text != NULL)
    NuStrCpy(name, text);
}

static inline void VuVecSub(VuVec &difference, const VuVec &a, const VuVec &b) {
  difference.x = a.x - b.x;
  difference.y = a.y - b.y;
  difference.z = a.z - b.z;
}

inline VuVec VuVec::operator+(const VuVec &other) const {
  VuVec sum;
  NuVecAddInline((f32 *)&sum, (f32 *)&*this, (f32 *)&other);
  return sum;
}

inline VuVec VuVec::operator-(const VuVec &other) const {
  VuVec difference;
  difference.x = x - other.x;
  difference.y = y - other.y;
  difference.z = z - other.z;
  return difference;
}

inline VuVec VuVec::operator*(f32 scale) const {
  VuVec product;
  NuVecScaleInline((f32 *)&product, (f32 *)&*this, scale);
  return product;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a260
f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control) {
  VuVec points[6];
  points[0] = (first_control + second_control) * 0.5;
  points[1] = (start + first_control) * 0.5;
  points[2] = (end + second_control) * 0.5;
  points[3] = (points[1] + points[0]) * 0.5;
  points[4] = (points[0] + points[2]) * 0.5;
  points[5] = (points[3] + points[4]) * 0.5;
  VuVec error = (start + end) * 0.5 - points[5];
  f32 length =
      NuFsqrt(error.x * error.x + error.y * error.y + error.z * error.z);
  if (!(length < BezierLineTolerance) &&
      bezierline_depth < BezierLineMaxDepth) {
    bezierline_depth++;
    length = BezierLineLength(start, points[1], points[5], points[3]);
    length += BezierLineLength(points[5], points[4], end, points[2]);
    bezierline_depth--;
  } else {
    VuVec chord = start - end;
    length = NuFsqrt(chord.x * chord.x + chord.y * chord.y + chord.z * chord.z);
  }
  return length;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a620
f32 BezierLineLength(VuVec &start, VuVec &first_control, VuVec &end,
                     VuVec &second_control, f32 t) {
  __declspec(align(16)) VuVec points[6];
  NuVec4Copy(
      (f32 *)&points[0],
      (f32 *)&(const VuVec &)(first_control * t + second_control * (1.0f - t)));
  NuVec4Copy((f32 *)&points[1],
             (f32 *)&(const VuVec &)(start * t + first_control * (1.0f - t)));
  NuVec4Copy((f32 *)&points[2],
             (f32 *)&(const VuVec &)(second_control * t + end * (1.0f - t)));
  NuVec4Copy((f32 *)&points[3],
             (f32 *)&(const VuVec &)(points[1] * t + points[0] * (1.0f - t)));
  NuVec4Copy((f32 *)&points[4],
             (f32 *)&(const VuVec &)(points[0] * t + points[2] * (1.0f - t)));
  NuVec4Copy((f32 *)&points[5],
             (f32 *)&(const VuVec &)(points[3] * t + points[4] * (1.0f - t)));
  return BezierLineLength(start, points[1], points[5], points[3]);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079a9b0
i32 BezierLinePos(VuVec &result, VuVec &start, VuVec &first_control, VuVec &end,
                  VuVec &second_control, f32 distance) {
  f32 t = 0.5f;
  f32 step = 0.25f;
  VuVec points[6];
  for (i32 count = 0; count < 256; count++) {
    NuVec4Copy((f32 *)&points[0],
               (f32 *)&(const VuVec &)(first_control * t +
                                       second_control * (1.0f - t)));
    NuVec4Copy((f32 *)&points[1],
               (f32 *)&(const VuVec &)(start * t + first_control * (1.0f - t)));
    NuVec4Copy((f32 *)&points[2],
               (f32 *)&(const VuVec &)(second_control * t + end * (1.0f - t)));
    NuVec4Copy((f32 *)&points[3],
               (f32 *)&(const VuVec &)(points[1] * t + points[0] * (1.0f - t)));
    NuVec4Copy((f32 *)&points[4],
               (f32 *)&(const VuVec &)(points[0] * t + points[2] * (1.0f - t)));
    NuVec4Copy((f32 *)&points[5],
               (f32 *)&(const VuVec &)(points[3] * t + points[4] * (1.0f - t)));
    points[5].w = 1.0f;
    f32 length = BezierLineLength(start, points[1], points[5], points[3]);
    f32 difference = distance - length;
    if (difference < 0.0f) {
      difference = -difference;
    }
    if (!(difference > BezierLineTolerance)) {
      break;
    }
    if (distance < length) {
      t += step;
    } else {
      t -= step;
    }
    step *= 0.5;
  }
  result.x = points[5].x;
  result.y = points[5].y;
  result.z = points[5].z;
  result.w = points[5].w;
  return 1;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079af10
void BezierLineEval(VuVec &result, VuVec &start, VuVec &first_control,
                    VuVec &end, VuVec &second_control, f32 along) {
  f32 squared = along * along;
  f32 complement = 1.0f - along;
  f32 complement_squared = complement * complement;
  f32 start_weight = complement_squared * complement;
  f32 first_weight = (along * 3.0) * complement_squared;
  f32 second_weight = (3.0 * squared) * complement;
  f32 end_weight = squared * along;
  __declspec(align(16)) VuVec point =
      start * start_weight + first_control * first_weight +
      second_control * second_weight + end * end_weight;
  result.x = point.x;
  result.y = point.y;
  result.z = point.z;
  result.w = point.w;
}

// FUNCTION: LEGOBATMAN 0x0079b090
void Unk_0079b090(void) {}

// FUNCTION: LEGOBATMAN 0x0079b0a0
void Unk_0079b0a0(void) {}

// FUNCTION: LEGOBATMAN 0x0079b0b0
void Unk_0079b0b0(void) {}

// The class writes it inline.
// FUNCTION: LEGOBATMAN 0x0079b0c0
#if 0

SplinePointBlock::~SplinePointBlock();

#endif

#pragma inline_depth(0)

#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x0079b0f0
void Unk_0079b0f0(void) {}

// FUNCTION: LEGOBATMAN 0x0079b100
void Unk_0079b100(void) {}

// FUNCTION: LEGOBATMAN 0x0079b110
void __stdcall Unk_0079b110(i32 a, i32 b, i32 c, i32 d) {}

// SYNTHETIC: LEGOBATMAN 0x0079b120 SplineHelper::Unk58

// SYNTHETIC: LEGOBATMAN 0x0079b130 KnotHelper::CreateObject

// FUNCTION: LEGOBATMAN 0x0079b140
EdStream::EdStream() {
  memory_buffer = NULL;
  secondary_buffer = NULL;
  version = 6;
  mode = 0;
  swap_endianness = 0;
  flags = 0;
}

// FUNCTION: LEGOBATMAN 0x0079b170
EdStream::EdStream(MemoryBuffer *buffer) {
  memory_buffer = buffer;
  secondary_buffer = NULL;
  version = 6;
  mode = 0;
  swap_endianness = 0;
  flags = 0;
}

// FUNCTION: LEGOBATMAN 0x0079b1a0
inline EdStream::EdStream(MemoryBuffer *buffer, MemoryBuffer *secondary) {
  memory_buffer = buffer;
  secondary_buffer = secondary;
  version = 6;
  mode = 0;
  swap_endianness = 0;
  flags = 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b1d0
i32 EdInputStream::SerialiseString(char **text, i32 count) {
  if (*text != NULL) {
    return SerialiseString(*text, count);
  }
  return SerialiseString(text);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b200
i32 EdOutputStream::SerialiseString(char **text) {
  return SerialiseString(*text, 0);
}

// from saga-pc editor/edlevelall.cpp; the two incoming arg slots are reused
// by the tail call, so this is 6 bytes longer than the one-arg override.
// FUNCTION: LEGOBATMAN 0x0079b220
i32 EdOutputStream::SerialiseString(char **text, i32) {
  return SerialiseString(*text, 0);
}

// FUNCTION: LEGOBATMAN 0x0079b240
i32 EdFileInputStream::Eat(i32 size, i32 count) {
  return (i32)NuFileSeek(file, (i64)(size * count), 1);
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b260
i32 EdFileInputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
  i32 result;
  u8 *cursor;
  i32 i;
  result = NuFileRead(file, data, size * count);
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  return result;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b2d0
i32 EdFileOutputStream::Eat(i32, i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x0079b2e0
i32 EdFileOutputStream::SerialiseBuffer(void *data, i32 size, i32 count) {
  i32 result;
  u8 *cursor;
  i32 i;
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  result = NuFileWrite(file, data, size * count);
  if (swap_endianness && size > 1) {
    cursor = (u8 *)data;
    for (i = 0; i < count; i++) {
      switch (size) {
      case 2:
        EdFileSwapEndianess16(cursor);
        break;
      case 4:
        EdFileSwapEndianess32(cursor);
        break;
      }
      cursor += size;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x0079b390
void Unk_0079b390(void) {}

// FUNCTION: LEGOBATMAN 0x0079b3a0
f32 Unk_0079b3a0(NUVEC *position, f32 height_above, f32 height_below,
                 i32 terrain_mask) {
  f32 height;
  if (g_unk02a12610 == 0) {
    height = NewShadow(position, height_above, height_below, terrain_mask);
  }
  return height;
}

// FUNCTION: LEGOBATMAN 0x0079b3e0
i32 Unk_0079b3e0(void) { return 0; }

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b3f0
f32 LineToPointDistance(VuVec &origin, VuVec &direction, VuVec &point,
                        VuVec *closest) {
  f32 length = NuFsqrt(direction.x * direction.x + direction.y * direction.y +
                       direction.z * direction.z);
  f32 inverse_length = 1.0f / length;
  VuVec normal;
  __declspec(align(16)) VuVec offset;
  f32 projection;
  f32 distance;
  normal.x = direction.x * inverse_length;
  normal.y = direction.y * inverse_length;
  normal.z = direction.z * inverse_length;
  offset.x = point.x - origin.x;
  offset.y = point.y - origin.y;
  offset.z = point.z - origin.z;
  projection = offset.x * normal.x + offset.y * normal.y + offset.z * normal.z;
  if (projection <= 0.0f) {
    normal.x = origin.x;
    normal.y = origin.y;
    normal.z = origin.z;
    normal.w = origin.w;
  } else {
    if (projection >= length) {
      offset.x = origin.x + direction.x;
      offset.y = origin.y + direction.y;
      offset.z = origin.z + direction.z;
    } else {
      normal.x *= projection;
      normal.y *= projection;
      normal.z *= projection;
      offset.x = origin.x + normal.x;
      offset.y = origin.y + normal.y;
      offset.z = origin.z + normal.z;
    }
    normal.x = offset.x;
    normal.y = offset.y;
    normal.z = offset.z;
    normal.w = offset.w;
  }
  offset.x = normal.x - point.x;
  offset.y = normal.y - point.y;
  offset.z = normal.z - point.z;
  distance =
      NuFsqrt(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
  if (closest != NULL) {
    closest->x = normal.x;
    closest->y = normal.y;
    closest->z = normal.z;
    closest->w = normal.w;
  }
  return distance;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b5f0
f32 LineToPlaneDistance(VuVec &origin, VuVec &direction, VuVec &plane) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = direction.y + origin.y;
  end.z = direction.z + origin.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance < 0.0f && end_distance < 0.0f) {
    return start_distance > end_distance ? start_distance : end_distance;
  }
  if (start_distance > 0.0f && end_distance > 0.0f) {
    return start_distance < end_distance ? start_distance : end_distance;
  }
  return 0.0f;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b700
i32 LineToPlaneIntersecion(VuVec &origin, VuVec &direction, VuVec &plane,
                           VuVec *intersection) {
  __declspec(align(16)) VuVec end;
  f32 dot;
  f32 start_distance;
  f32 end_distance;
  end.x = origin.x + direction.x;
  end.y = origin.y + direction.y;
  end.z = origin.z + direction.z;
  dot = (origin.x * plane.x) + (origin.y * plane.y) + (origin.z * plane.z);
  start_distance = dot + plane.w;
  dot = (plane.x * end.x) + (end.y * plane.y) + (end.z * plane.z);
  end_distance = dot + plane.w;
  if (start_distance * end_distance < 0.0) {
    if (intersection != NULL) {
      f32 t = -start_distance / (end_distance - start_distance);
      end.x = direction.x * t;
      end.y = direction.y * t;
      end.z = direction.z * t;
      intersection->x = end.x;
      intersection->y = end.y;
      intersection->z = end.z;
      intersection->w = end.w;
      intersection->x += origin.x;
      intersection->y += origin.y;
      intersection->z += origin.z;
    }
    return 1;
  }
  return 0;
}

// TCS layout, from saga-pc editor/edlevelall.h
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079b820
i32 LineToSphereIntersection(VuVec &origin, VuVec &direction, VuVec &center,
                             f32 radius, VuVec *far_intersection,
                             VuVec *near_intersection) {
  VuVec &start = origin;
  VuVec end = origin + direction;
  VuVec delta = end - origin;
  f32 c = NuVecMagSqrInline((f32 *)&center);
  f32 a = (delta.z * delta.z) + (delta.x * delta.x + delta.y * delta.y);
  VuVec offset = origin - center;
  f32 b = 2 * NuVecDotInline((f32 *)&delta, (f32 *)&offset);
  c += NuVecMagSqrInline((f32 *)&start);
  c -= 2.0 * NuVecDotInline((f32 *)&center, (f32 *)&start);
  c -= radius * radius;
  f32 discriminant = b * b - 4.0 * a * c;
  if (NuFabs(a) < 1.1920929e-7f || discriminant < 0.0f) {
    return 0;
  }
  f32 far_t = (-b + NuFsqrt(discriminant)) / (2.0 * a);
  f32 near_t = (-b - NuFsqrt(discriminant)) / (2.0 * a);
  if (far_intersection != NULL) {
    *far_intersection = origin + direction * far_t;
  }
  if (near_intersection != NULL) {
    *near_intersection = origin + direction * near_t;
  }
  return 1;
}

// SYNTHETIC: LEGOBATMAN 0x0079bb00 EdStack<struct EdFileInputStream::Block, 8>::EdStack<struct EdFileInputStream::Block, 8>

// SYNTHETIC: LEGOBATMAN 0x0079bb10 EdStack<struct EdFileInputStream::Block, 8>::Count

// FUNCTION: LEGOBATMAN 0x0079bb20
void Unk_0079bb20_s::Push(Unk_0079bb20_Block item) {
  if (count < 8) {
    items[count++] = item;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bb50
Unk_0079bb20_Block Unk_0079bb20_s::Pop() { return items[--count]; }

// FUNCTION: LEGOBATMAN 0x0079bb80
Unk_0079bb20_Block *Unk_0079bb20_s::Top() { return &items[count - 1]; }

// SYNTHETIC: LEGOBATMAN 0x0079bb90 EdStack<int, 8>::EdStack<int, 8>

// FUNCTION: LEGOBATMAN 0x0079bba0
void Unk_0079bbc0_Stack::Push(i32 item) {
  if (count < 8) {
    items[count++] = item;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bbc0
i32 Unk_0079bbc0_Stack::Pop() { return items[--count]; }

// FUNCTION: LEGOBATMAN 0x0079bbd0
i32 Unk_0079bbd0_s::Get() { return value; }

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bbe0
void Unk_0079bbe0_List::InsertAfter(Unk_0079bbe0_Link *entry,
                                    Unk_0079bbe0_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// SYNTHETIC: LEGOBATMAN 0x0079bc50 CSListLink<struct EdViewItem>::CSListLink<struct EdViewItem>

// FUNCTION: LEGOBATMAN 0x0079bc70
i32 Unk_0079bc70_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0079bc80
i32 Unk_0079bc80_s::Get() { return value; }

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079bc90
void Unk_0079bc90_List::InsertAfter(Unk_0079bc90_Link *entry,
                                    Unk_0079bc90_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// SYNTHETIC: LEGOBATMAN 0x0079bcf0 CSListLink<struct EdView>::CSListLink<struct EdView>

// SYNTHETIC: LEGOBATMAN 0x0079bd10 ViewItemList::ViewItemList

// FUNCTION: LEGOBATMAN 0x0079bd20
i32 Unk_0079bd20_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079bd30 CSList<struct EdDefunctListEntry>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079bd90 EdDefunctList::Remove

// SYNTHETIC: LEGOBATMAN 0x0079bdd0 EdDefunctListEntry::EdDefunctListEntry

// SYNTHETIC: LEGOBATMAN 0x0079bdf0 CSList<struct EdDefunctListEntry>::CSList<struct EdDefunctListEntry>

// saga: CSList<T>::InsertAfter
// FUNCTION: LEGOBATMAN 0x0079be00
void Unk_0079be00_List::InsertAfter(Unk_0079be00_Link *entry,
                                    Unk_0079be00_Link *position) {
  if (position != NULL) {
    entry->previous = position;
    entry->next = position->next;
    if (position->next != NULL) {
      position->next->previous = entry;
    } else {
      last = entry;
    }
    position->next = entry;
    count++;
  } else {
    entry->next = NULL;
    entry->previous = last;
    if (last != NULL) {
      last->next = entry;
    }
    last = entry;
    if (first == NULL) {
      first = entry;
    }
    count++;
  }
}

// SYNTHETIC: LEGOBATMAN 0x0079be60 CSListLink<struct EdDefunctListEntry>::CSListLink<struct EdDefunctListEntry>

// FUNCTION: LEGOBATMAN 0x0079be80
i32 Unk_0079be80_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079be90 EdStack<struct EdViewItem *, 16>::EdStack<struct EdViewItem *, 16>

// FUNCTION: LEGOBATMAN 0x0079bea0
void Unk_0079bec0_Stack::Push(i32 value) {
  if (count < 16) {
    items[count] = value;
    count++;
  }
}

// FUNCTION: LEGOBATMAN 0x0079bec0
i32 Unk_0079bec0_Stack::Pop() { return items[--count]; }

// FUNCTION: LEGOBATMAN 0x0079bed0
i32 *Unk_0079bec0_Stack::Top() { return &items[count - 1]; }

// FUNCTION: LEGOBATMAN 0x0079bee0
i32 Unk_0079bee0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0079bef0
i32 Unk_0079bef0_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079bf00 CSList<class BaseEditor>::CSList<class BaseEditor>

// SYNTHETIC: LEGOBATMAN 0x0079bf10 CSList<class BaseEditor>::First

// SYNTHETIC: LEGOBATMAN 0x0079bf20 CSList<class BaseEditor>::InsertAfter

// FUNCTION: LEGOBATMAN 0x0079bf90
i32 Unk_0079bf90_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079bfa0 CSListLink<class BaseEditor>::CSListLink<class BaseEditor>

// FUNCTION: LEGOBATMAN 0x0079bfc0
i32 Unk_0079bfc0_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079bfd0 CSListLink<class SplinePointBlock>::CSListLink<class SplinePointBlock>

// FUNCTION: LEGOBATMAN 0x0079bff0
i32 Unk_0079bff0_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c000 CSList<class SplinePointBlock>::CSList<class SplinePointBlock>

// FUNCTION: LEGOBATMAN 0x0079c010
i32 Unk_0079c010_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c020 CSList<class SplinePointBlock>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079c090 CSList<class SplinePointBlock>::Remove

// SYNTHETIC: LEGOBATMAN 0x0079c0e0 CSListLink<struct SplineKnot>::CSListLink<struct SplineKnot>

// FUNCTION: LEGOBATMAN 0x0079c100
i32 Unk_0079c100_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0079c110
i32 Unk_0079c110_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c120 CSList<struct SplineKnot>::CSList<struct SplineKnot>

// SYNTHETIC: LEGOBATMAN 0x0079c130 CSList<struct SplineKnot>::First

// SYNTHETIC: LEGOBATMAN 0x0079c140 CSList<struct SplineKnot>::Last

// SYNTHETIC: LEGOBATMAN 0x0079c150 CSList<struct SplineKnot>::Clear

// SYNTHETIC: LEGOBATMAN 0x0079c160 CSList<struct SplineKnot>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079c1c0 CSList<struct SplineKnot>::Remove

// FUNCTION: LEGOBATMAN 0x0079c200
i32 Unk_0079c200_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c210 CSList<class SplineObject>::CSList<class SplineObject>

// FUNCTION: LEGOBATMAN 0x0079c220
i32 Unk_0079c220_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c230 CSList<class SplineObject>::Clear

// SYNTHETIC: LEGOBATMAN 0x0079c240 CSList<class SplineObject>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079c2b0 CSList<class SplineObject>::Remove

// FUNCTION: LEGOBATMAN 0x0079c300
i32 Unk_0079c300_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c310 CSListLink<class SplineObject>::CSListLink<class SplineObject>

// FUNCTION: LEGOBATMAN 0x0079c330
i32 Unk_0079c330_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c340 SceneInstanceList::SceneInstanceList

// SYNTHETIC: LEGOBATMAN 0x0079c350 CSList<class EdSubSystem>::First

// SYNTHETIC: LEGOBATMAN 0x0079c360 CSList<class EdSubSystem>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079c3d0 CSListLink<class EdSubSystem>::CSListLink<class EdSubSystem>

// FUNCTION: LEGOBATMAN 0x0079c3f0
i32 Unk_0079c3f0_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c400 CSList<class SceneInstance>::CSList<class SceneInstance>

// FUNCTION: LEGOBATMAN 0x0079c410
i32 Unk_0079c410_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c420 CSList<class SceneInstance>::Clear

// SYNTHETIC: LEGOBATMAN 0x0079c430 CSList<class SceneInstance>::InsertAfter

// SYNTHETIC: LEGOBATMAN 0x0079c4a0 CSList<class SceneInstance>::Remove

// FUNCTION: LEGOBATMAN 0x0079c4f0
i32 Unk_0079c4f0_s::Get() { return value; }

// SYNTHETIC: LEGOBATMAN 0x0079c500 CSListLink<class SceneInstance>::CSListLink<class SceneInstance>

// FUNCTION: LEGOBATMAN 0x0079c520
i32 Unk_0079c520_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0079c530
void EdStreamValueView::Unk_0079c530(void *value) {
  SerialiseBuffer(value, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c550
void EdStreamValueView::Unk_0079c550(void *value) {
  SerialiseBuffer(value, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c570
void EdStreamValueView::Unk_0079c570(void *value) {
  SerialiseBuffer(value, 2, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c590
void EdStreamValueView::Unk_0079c590(void *value) {
  SerialiseBuffer(value, 8, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c5b0
void EdStreamValueView::Unk_0079c5b0(void *value) {
  SerialiseBuffer(value, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c5d0
void EdStreamValueView::Unk_0079c5d0(void *value) {
  SerialiseBuffer(value, 1, 1);
}

// FUNCTION: LEGOBATMAN 0x0079c5f0
void Unk_0079c5f0_Mtx::SetIdentity() {
  NuMtxCopyInline(m, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x0079c600
inline EdInputStream::EdInputStream(MemoryBuffer *buffer,
                                    MemoryBuffer *secondary)
    : EdStream(buffer, secondary) {
  mode = 1;
}

// SYNTHETIC: LEGOBATMAN 0x0079c630 EdInputStream::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079c650
inline EdOutputStream::EdOutputStream() { mode = 2; }

// SYNTHETIC: LEGOBATMAN 0x0079c680 EdOutputStream::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079c6a0
inline EdFileInputStream::EdFileInputStream(MemoryBuffer *buffer,
                                            MemoryBuffer *secondary)
    : EdInputStream(buffer, secondary) {
  file = 0;
  name_length = 0;
  pending = 0;
}

// SYNTHETIC: LEGOBATMAN 0x0079c6f0 EdFileInputStream::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079c710
inline EdFileOutputStream::EdFileOutputStream() { file = 0; }

#pragma inline_depth(0)

#pragma inline_depth()

// SYNTHETIC: LEGOBATMAN 0x0079c750 EdFileOutputStream::`scalar deleting destructor'

// The compiler writes this one; the array in Unk_InlineUser_0079c770 needs its
// out-of-line copy.
// FUNCTION: LEGOBATMAN 0x0079c770
#if 0

EdRef::EdRef();

#endif

// SYNTHETIC: LEGOBATMAN 0x0079c790 EdMember::GetAttributeValue

// FUNCTION: LEGOBATMAN 0x0079c7c0
void Unk_0079c7c0_s::SetName(const char *value) { name.Set(value); }

// FUNCTION: LEGOBATMAN 0x0079c7d0
BaseEditor::BaseEditor() throw() {}

// Header inline (edtools_types.h); Unk_InlineUser_0079c7f0 keeps the
// out-of-line copy alive.
// FUNCTION: LEGOBATMAN 0x0079c7f0
#if 0

Placeable::Placeable();

#endif

#pragma inline_depth(0)

#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x0079c820
Placeable *Placeable::Clone(i32) const { return NULL; }

// FUNCTION: LEGOBATMAN 0x0079c830
void Placeable::Reset() {}

// out-of-line copy of the virtual (saga-pc edlevelall.cpp: Placeable::GetName)
// FUNCTION: LEGOBATMAN 0x0079c840
const char *Placeable::GetName() const {
  const char *value = name.data ? name.data + 1 : NULL;
  return value ? value : "No Name";
}

// FUNCTION: LEGOBATMAN 0x0079c860
f32 Placeable::GetRadius() const { return 1.0f; }

// FUNCTION: LEGOBATMAN 0x0079c870
void Placeable::SetInitialTransform(const VuMtx *) {}

// FUNCTION: LEGOBATMAN 0x0079c880
void Placeable::SetCurrentTransform(const VuMtx *) {}

// FUNCTION: LEGOBATMAN 0x0079c890
void Placeable::Render(const VuMtx *) const {}

// FUNCTION: LEGOBATMAN 0x0079c8a0
Placeable::~Placeable() {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079c930
void Placeable::SetParams(const char *value) { params.Set(value); }

// FUNCTION: LEGOBATMAN 0x0079c940
void Placeable::SetName(const char *value) { name.Set(value); }

// FUNCTION: LEGOBATMAN 0x0079c950
void Placeable::GetInitialTransform(VuMtx *out) const {
  NuMtxCopyInline((f32 *)out, ((f32 *)&vumtx_identity));
}

// FUNCTION: LEGOBATMAN 0x0079c970
void Placeable::GetCurrentTransform(VuMtx *out) const {
  NuMtxCopyInline((f32 *)out, ((f32 *)&vumtx_identity));
}

// SYNTHETIC: LEGOBATMAN 0x0079c990 Placeable::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079c9d0
Unk_0079c9d0_s::Unk_0079c9d0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079c9e0
SplinePointList::~SplinePointList() {
  SplinePointBlock *block;
  while ((block = first) != NULL) {
    if (block->next != NULL) {
      block->next->previous = block->previous;
    } else {
      last = block->previous;
    }
    if (block->previous != NULL) {
      block->previous->next = block->next;
    } else {
      first = block->next;
    }
    block->next = NULL;
    block->previous = NULL;
    count--;
    delete block;
  }
}

// ChainOwnerB::Release with the 0x60-byte bucket (index 2) of SplineKnot and
// SplineObject folded in.
static inline void EdPoolPush(ChainNodeB **head, ChainNodeB *node) {
  node->next = *head;
  *head = node;
}

static inline void EdPoolDelete(ChainOwnerB *pool, void *memory) {
  if (memory == NULL)
    return;
  pool->Unlink((char *)memory, 0x60);
  EdPoolPush(&pool->bucket[2], (ChainNodeB *)memory);
  pool->count++;
  pool->bucket_count[2]++;
}

inline void SplineObject::operator delete(void *memory) {
  EdPoolDelete(g_unk02a125cc, memory);
}

// SYNTHETIC: LEGOBATMAN 0x0079ca40 SplineKnot::SplineKnot

// FUNCTION: LEGOBATMAN 0x0079ca60
Unk_0079ca60_s::Unk_0079ca60_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079caf0
SplineObject::SplineObject() {
  knots.first = NULL;
  knots.last = NULL;
  knots.count = 0;
  points.first = NULL;
  points.last = NULL;
  points.count = 0;
}

// Translation matrix: identity with the position in the last row (matrix in
// eax, position in ecx).
// FUNCTION: LEGOBATMAN 0x0079cb40
static void EdTranslationMatrix(f32 *m, nuvec_s *position) {
  NuVec4Set(m, 1.0f, 0.0f, 0.0f, 0.0f);
  NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
  NuVec4Set(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
  f32 y = position->y;
  f32 z = position->z;
  m[12] = position->x;
  m[13] = y;
  m[14] = z;
  m[15] = 1.0f;
}

void EdTranslationMatrixUse(f32 *m, nuvec_s *position) {
  EdTranslationMatrix(m, position);
}

// FUNCTION: LEGOBATMAN 0x0079cba0
void Unk_0079cba0_Mtx::SetTranslation(nuvec_s *position) {
  NuVec4Set(m, 1.0f, 0.0f, 0.0f, 0.0f);
  NuVec4Set(m + 4, 0.0f, 1.0f, 0.0f, 0.0f);
  NuVec4Set(m + 8, 0.0f, 0.0f, 1.0f, 0.0f);
  f32 y = position->y;
  f32 z = position->z;
  m[12] = position->x;
  m[13] = y;
  m[14] = z;
  m[15] = 1.0f;
}

// FUNCTION: LEGOBATMAN 0x0079cc00
void SplineObject::GetInitialTransform(VuMtx *out) const {
  __declspec(align(16)) f32 m[16];
  m[0] = 1.0f;
  m[1] = 0.0f;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = 0.0f;
  m[9] = 0.0f;
  m[10] = 1.0f;
  m[11] = 0.0f;
  m[12] = centre.x;
  m[13] = centre.y;
  m[14] = centre.z;
  m[15] = 1.0f;
  NuMtxCopyInline((f32 *)out, m);
}

// FUNCTION: LEGOBATMAN 0x0079cc70
void SplineObject::GetCurrentTransform(VuMtx *out) const {
  __declspec(align(16)) f32 m[16];
  m[0] = 1.0f;
  m[1] = 0.0f;
  m[2] = 0.0f;
  m[3] = 0.0f;
  m[4] = 0.0f;
  m[5] = 1.0f;
  m[6] = 0.0f;
  m[7] = 0.0f;
  m[8] = 0.0f;
  m[9] = 0.0f;
  m[10] = 1.0f;
  m[11] = 0.0f;
  m[12] = centre.x;
  m[13] = centre.y;
  m[14] = centre.z;
  m[15] = 1.0f;
  NuMtxCopyInline((f32 *)out, m);
}

// FUNCTION: LEGOBATMAN 0x0079cce0
void SplineObject::GetInitialPosition(VuVec *out) const {
  EdCopyVec4(*(EdVec4 *)out, *(const EdVec4 *)&centre);
}

// FUNCTION: LEGOBATMAN 0x0079cd00
void SplineObject::GetCurrentPosition(VuVec *out) const {
  EdCopyVec4(*(EdVec4 *)out, *(const EdVec4 *)&centre);
}

// FUNCTION: LEGOBATMAN 0x0079cd20
SplineObject::~SplineObject() {}

// SYNTHETIC: LEGOBATMAN 0x0079cd90 SplineObject::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079cdd0
Unk_0079cdd0_s::Unk_0079cdd0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079ce00
#if 0

EdSubSystem::EdSubSystem();

#endif

#pragma inline_depth(0)

#pragma inline_depth()

// FUNCTION: LEGOBATMAN 0x0079ce20
Unk_0079ce20_s::Unk_0079ce20_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x0079ce30
ClassEditor::ClassEditor() throw() {}

// FUNCTION: LEGOBATMAN 0x0079ce50
const char *ClassEditor::GetName() { return "Class Editor"; }

// SYNTHETIC: LEGOBATMAN 0x0079ce60 ClassEditor::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079ce80
i32 ClassObjectList::IsInList(ClassObject object) {
  for (ClassObjectListEntry *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->object.object == object.object &&
        entry->object.reference == object.reference) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079ceb0
i32 ClassObjectList::IsInList(void *object, EdRef *reference) {
  for (ClassObjectListEntry *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->object.object == object &&
        (reference == NULL || entry->object.reference == reference)) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079cef0
i32 ClassObjectList::IsInList(EdClass *editor_class) {
  for (ClassObjectListEntry *entry = first; entry != NULL;
       entry = entry->next) {
    if (entry->object.ed_class == editor_class) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079cf20
ViewListItem::ViewListItem() {}

// FUNCTION: LEGOBATMAN 0x0079cf40
void ViewStackOwner::AddItem(char *text) {
  ViewListItem *item = new ViewListItem;
  item->name.Set(text);
  ViewItemList *list = &items[count - 1]->list;
  item->next = NULL;
  item->previous = (ViewLink *)list->last;
  if (list->last != NULL)
    list->last->next = item;
  list->last = item;
  if (list->first == NULL)
    list->first = item;
  list->count++;
  if (count < 16)
    items[count++] = item;
}

// FUNCTION: LEGOBATMAN 0x0079cfd0
void ViewStackOwner::PopItem() { count--; }

// FUNCTION: LEGOBATMAN 0x0079cfe0
void ViewStackOwner::Unk_0079cfe0(u32 a, u32 b) {
  ViewListItem *item = new ViewListItem;
  item->unknown_0c = a;
  item->unknown_10 = b;
  ViewItemList *list = &items[count - 1]->list;
  item->next = NULL;
  item->previous = (ViewLink *)list->last;
  if (list->last != NULL)
    list->last->next = item;
  list->last = item;
  if (list->first == NULL)
    list->first = item;
  list->count++;
}

// FUNCTION: LEGOBATMAN 0x0079d060
Unk_0079d060_s::Unk_0079d060_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// saga: EdSystem::RegisterSubSystem
// FUNCTION: LEGOBATMAN 0x0079d070
void LevelEditor::RegisterEditor(BaseEditor *editor) {
  editor->next = NULL;
  editor->previous = editors.last;
  if (editors.last != NULL) {
    editors.last->next = editor;
  }
  editors.count++;
  editors.last = editor;
  if (editors.first == NULL) {
    editors.first = editor;
  }
}

// FUNCTION: LEGOBATMAN 0x0079d0b0
i32 LevelEditor::AddScene(char *name, u32 value, u32 flag, u32 extra) {
  i32 found = -1;
  for (i32 i = 0; i < scene_count; i++) {
    if (NuStrICmp(scenes[i].name, name) == 0) {
      scenes[i].scene = (RiaScene *)value;
      scenes[i].active = flag;
      scenes[i].visible = flag;
      found = i;
    }
  }
  if (found == -1 && scene_count < 0x20) {
    found = scene_count++;
    NuStrNCpy(scenes[found].name, name, 0x20);
    scenes[found].scene = (RiaScene *)value;
    scenes[found].active = flag;
    scenes[found].visible = flag;
  }
  for (BaseEditor *editor = editors.first; editor != NULL;
       editor = editor->next)
    editor->V6(found);
  return found;
}

// FUNCTION: LEGOBATMAN 0x0079d1b0
void LevelEditor::ClearLevel(i32 index) {
  scenes[index].active = 0;
  scenes[index].scene = 0;
  for (BaseEditor *editor = editors.first; editor != NULL;
       editor = editor->next) {
    editor->ClearLevel(index);
  }
}

// FUNCTION: LEGOBATMAN 0x0079d200
void LevelEditor::Flush() {
  for (BaseEditor *editor = editors.first; editor != NULL;
       editor = editor->next) {
    editor->Flush();
  }
  scene_count = 0;
  memset(scenes, 0, sizeof(scenes));
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079d240
void SerialiseChar(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 1, 1);
}

// saga: SerialiseShort
// FUNCTION: LEGOBATMAN 0x0079d260
void SerialiseShort(EdStream &stream, void *data, i32) {
  if (stream.version < 5)
    stream.SerialiseBuffer(data, 4, 1);
  else
    stream.SerialiseBuffer(data, 2, 1);
}

// FUNCTION: LEGOBATMAN 0x0079d290
void SerialiseConvertedInt(EdStream &stream, void *data, i32 unused, i32 type) {
  if (type != -1 && type != g_unk02a125e0) {
    i32 original = type;
    stream.SerialiseBuffer(&type, 4, 1);
    Unk007992a0(original, data, unused, &type, 4);
    return;
  }
  stream.SerialiseBuffer(data, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x0079d2f0
void Unk_0079d2f0(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 8, 1);
}

// FUNCTION: LEGOBATMAN 0x0079d310
void Unk_0079d310(EdStream &stream, void *data, i32) {
  stream.SerialiseBuffer(data, 4, 1);
}

// FUNCTION: LEGOBATMAN 0x0079d330
EdRefConstruct::EdRefConstruct(char *type_name, char *member_name, i32 offset,
                               i32 member_size, i32 member_attributes,
                               EdControl *member_control, i32 group) {
  char direct_type[32];
  i32 length;
  attributes = 0;
  length = NuStrLen(type_name);
  if (length > 0 && type_name[length - 1] == '*') {
    NuStrCpy(direct_type, type_name);
    attributes |= 0x40000000;
    direct_type[length - 1] = '\0';
    type_name = direct_type;
  }
  type_id = theRegistry.FindTable18Index(theRegistry.MapName(type_name));
  if (type_id >= 0) {
    u8 *type = type_id < theRegistry.type_count
                   ? ((u8 *&)theRegistry.types) + type_id * 0x10
                   : NULL;
    if (*(i32 *)(type + 4) < 0 && member_size <= 0) {
      ((void (*)(char *, ...))Unk_007958e0)(*(char **)type);
    }
  } else {
    type_id = theRegistry.FindTable1cIndex(type_name);
    attributes |= 0x80000000;
  }
  name = member_name;
  member_offset = offset;
  size = member_size;
  attributes |= member_attributes;
  control = member_control;
  replication_group = group;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079d440
void EdRefSerialise::Serialise(EdStream &stream, i32 *class_mapping) {
  if (stream.version == 0) {
    stream.SerialiseBuffer(&type_id, 4, 1);
    stream.SerialiseString(&name);
    stream.SerialiseBuffer(&member_offset, 4, 1);
    stream.SerialiseBuffer(&attributes, 4, 1);
    return;
  }
  if ((attributes & 0x80000000) && class_mapping != NULL) {
    stream.SerialiseBuffer(&class_mapping[type_id], 4, 1);
  } else {
    stream.SerialiseBuffer(&type_id, 4, 1);
  }
  stream.SerialiseString(&name);
  stream.SerialiseBuffer(&member_offset, 4, 1);
  stream.SerialiseBuffer(&size, 4, 1);
  stream.SerialiseBuffer(&attributes, 4, 1);
}

// Keeps the header-inline copies above alive until their real callers are
// matched.
#pragma inline_depth(0)

#pragma inline_depth()

// GLOBAL: LEGOBATMAN 0x02a125ec
i32 g_unk02a125ec = 0;

// GLOBAL: LEGOBATMAN 0x02a125f0
i32 g_unk02a125f0 = 0;

// GLOBAL: LEGOBATMAN 0x02a125f4
i32 g_unk02a125f4 = 0;

// GLOBAL: LEGOBATMAN 0x02a125f8
i32 g_unk02a125f8 = 0;

// GLOBAL: LEGOBATMAN 0x02a125fc
i32 g_unk02a125fc = 0; // a type id accepted for g_unk02a12600 (saga: VuVec)

// GLOBAL: LEGOBATMAN 0x02a12600
i32 g_unk02a12600 = 0; // saga: EdType_NuVec

// GLOBAL: LEGOBATMAN 0x02a12604
i32 g_unk02a12604 = 0;

// GLOBAL: LEGOBATMAN 0x02a12608
i32 bezierline_depth = 0;

#define EdRegisterAlias(from, to)                                              \
  do {                                                                         \
    EdNameMapping *alias = &mappings[mapping_count++];                         \
    alias->source = (from);                                                    \
    alias->destination = (to);                                                 \
  } while (0)

#define EdGetType(id)                                                          \
  ((id) >= 0 && (id) < theRegistry.type_count ? &theRegistry.types[id] : 0)

// FUNCTION: LEGOBATMAN 0x0079d510
void EdRef::CheckType(i32 requested_type) {
  if (requested_type == type_id ||
      (type_id == g_unk02a12600 && requested_type == g_unk02a125fc))
    return;
  EdType *requested = EdGetType(requested_type);
  EdType *own = EdGetType(type_id);
  ((i32 (*)(char *, ...))Unk_007958e0)(requested->name, own->name);
}

// FUNCTION: LEGOBATMAN 0x0079d580
i32 EdRef::GetTypeSize(i32 requested_type, i32 data_size) {
  CheckType(requested_type);
  i32 type_size = size;
  if (type_size <= 0)
    type_size = EdGetType(type_id)->size;
  if (data_size > 0 && type_size > data_size)
    type_size = ((i32 (*)(char *, ...))Unk_007958e0)(EdGetType(type_id)->name,
                                                     type_size);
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

// FUNCTION: LEGOBATMAN 0x0079d680
void EdRefConverted::GetConvertedData(void *object, i32 requested_type,
                                      void *data, i32 data_size) {
  if (type_id == requested_type) {
    GetMemberData(object, requested_type, data, data_size);
  } else {
    char buffer[0x80];
    EdType *own = EdGetType(type_id);
    EdType *requested = EdGetType(requested_type);
    GetMemberData(object, type_id, buffer, sizeof(buffer));
    if (own->extra != 0)
      ((EdTypeConvertFn)own->extra)(requested_type, data, requested->size,
                                    buffer, own->size);
    else
      ((i32 (*)(char *, ...))Unk_007958e0)(own->name, requested->name);
  }
}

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
  EdRegisterAlias("NuVec", "Vec3");
  EdRegisterAlias("VuVec", "Vec4");
  EdRegisterAlias("NuMtx", "Mtx");
  EdRegisterAlias("VuMtx", "Mtx");
}

#define EDREF_ATTR_CLASS 0x80000000

#define EDREF_ATTR_NOT_IN_STATE 0x400000

#define EDREF_ATTR_NOT_IN_FILE 0x10000000

#define EdGetClass(id)                                                         \
  ((id) >= 0 && (id) < theRegistry.class_count ? &theRegistry.classes[id] : 0)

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
        EdClass *member_class = EdGetClass(member->type_id);
        member_class->SerialiseObject(stream, member->GetMemberObject(object));
      } else {
        EdType *type = EdGetType(member->type_id);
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
      EdClass *member_class = EdGetClass(member->type_id);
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
  member->next = NULL;
  member->previous = members.last;
  if (members.last != NULL)
    members.last->next = member;
  members.last = member;
  if (members.first == NULL)
    members.first = member;
  members.count++;
  flags |= member->attributes & 0x17a;
  if (member->attributes & EDREF_ATTR_CLASS) {
    flags |= EdGetClass(member->type_id)->flags & 0x17a;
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
    EdGetClass(member->type_id)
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
            EdGetClass(member->type_id)->FindTypeRef(member_name, 1);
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
            EdGetClass(member->type_id)->FindTypeRef(attributes, 1);
        if (reference != NULL)
          return reference;
      }
    } else if (member->attributes & attributes) {
      return member;
    }
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079e130
Unk_0079e130_Entry *Unk_0079e130_s::Unk_0079e130(const char *name) {
  Unk_0079e130_Entry *entry;
  for (entry = first; entry != NULL; entry = entry->next) {
    if (NuStrICmp(entry->name.data != NULL ? entry->name.data + 1 : NULL,
                  name) == 0) {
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
        EdClass *member_class = EdGetClass(member->type_id);
        void *member_object = member->GetMemberObject(object);
        if (member_class->FindMember(result, member_object, attributes, 1))
          return 1;
      }
    } else if (member->attributes & attributes) {
      result->object = object;
      result->reference = (EdRefAttribute *)member;
      return 1;
    }
  }
  return 0;
}

// from saga-pc editor/edlevelall.cpp
// FUNCTION: LEGOBATMAN 0x0079e200
void EditorSettings::Serialise(EdStream &stream) {
  stream.SerialiseBuffer(&cursor_radius, sizeof(cursor_radius), 1);
  stream.SerialiseBuffer(&snap_terrain, sizeof(snap_terrain), 1);
}

// SYNTHETIC: LEGOBATMAN 0x0079e230 SpecialObject::SpecialObject

// FUNCTION: LEGOBATMAN 0x0079e270
nuhspecial_s *SpecialObject::GetSpecial() { return &special; }

// SYNTHETIC: LEGOBATMAN 0x0079e280 SpecialObject::~SpecialObject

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

#pragma inline_depth()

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

// FUNCTION: LEGOBATMAN 0x0079e3d0
SceneObject::SceneObject() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 0;
}

// SYNTHETIC: LEGOBATMAN 0x0079e420 SceneObject::~SceneObject

// FUNCTION: LEGOBATMAN 0x0079e430
SceneInstance::SceneInstance() {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = 1;
  NuMtxCopyInline(&initial_transform.matrix.m00, &vumtx_identity.m00);
  NuMtxCopyInline(&current_transform.matrix.m00, &vumtx_identity.m00);
  visibility = 1;
}

// FUNCTION: LEGOBATMAN 0x0079e490
const char *SceneInstance::GetName() const {
  return name.data != NULL ? name.data + 1 : NULL;
}

// FUNCTION: LEGOBATMAN 0x0079e4a0
void SceneInstance::SetName(const char *value) { name.Set(value); }

// SYNTHETIC: LEGOBATMAN 0x0079e4b0 SceneInstance::~SceneInstance

// FUNCTION: LEGOBATMAN 0x0079e4c0
void SceneObjectHelper::ClearScene() {
  for (i32 index = 0; index < 32; index++) {
    ClearLevel(index);
    slots_1c[index] = 0;
    slots_9c[index] = 0;
  }
  SceneInstance *next;
  for (SceneInstance *instance = owned.first; instance != NULL;
       instance = next) {
    next = instance->next;
    if (instance->reserved_14 != 0) {
      g_unk02a126a8.destroying_objects = 1;
      i32 scene = (i32)object_class;
      for (i32 index = 0; index < theRegistry.notifier_count; index++) {
        theRegistry.notifiers[index]->NotifyDestroyObject(
            instance, (EdClass *)scene, 0, 0);
      }
      DestroyObject(instance, 0);
      g_unk02a126a8.destroying_objects = 0;
    }
  }
  owned.Clear();
}

void *SceneObject::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "SceneObject", 0);
}

inline void *SceneInstance::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "SceneInstance", 0);
}

inline void *EdRefConstruct::operator new(size_t size) {
  return g_unk02a125cc->Alloc(size, 1, (i32) "EdRef", 0);
}

inline void SceneObject::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0x40);
}

inline void SceneInstance::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0xe0);
}

__forceinline SceneObject::SceneObject(i32 owned) {
  scene_id = (i16)theSceneObjectHelper.scene_id;
  editor_owned = owned;
}

// FUNCTION: LEGOBATMAN 0x0079e570
void SceneObjectHelper::LoadLevel(u32 slot) {
  if (slot > 0x1f) {
    return;
  }
  RiaScene *scene = g_unk02a126a8.scenes[slot].scene;
  if (scene == NULL) {
    return;
  }
  i32 count = NuGScnNumSpecials((struct NUGSCN_s *)scene);
  slots_9c[slot] = count;
  slots_1c[slot] = (u32)g_unk02a125cc->Alloc(
      count * 4, 1, (i32)SOURCE_DIR "\\gameapi\\edlevel\\edspecial.cpp", 0x173);
  for (i32 index = 0; index < (i32)slots_9c[slot]; index++) {
    SceneObject *object = new SceneObject(0);
    ((SceneObject **)slots_1c[slot])[index] = object;
    NuGScnGetSpecial((nuhspecial_s *)&object->special, (struct NUGSCN_s *)scene,
                     index);
    object->attributes = 0x12400000;
    object->led_file = (char)slot;
    NuSpecialSetAppData(&object->special, object);
    i32 scene_id_copy = (i32)object_class;
    for (i32 client = 0; client < theRegistry.notifier_count; client++) {
      theRegistry.notifiers[client]->NotifyCreateObject(
          object, (EdClass *)scene_id_copy, 0, 0, 0, 0);
    }
    unknown_11c[0]++;
  }
}

static inline void SceneDefunctObject(void *object, i32 scene) {
  for (i32 client = 0; client < theRegistry.notifier_count; client++) {
    theRegistry.notifiers[client]->NotifyDestroyObject(object, (EdClass *)scene,
                                                       0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0079e700
void SceneObjectHelper::ClearLevel(i32 level) {
  SceneInstance *following;
  SceneInstance *instance = owned.first;
  while (instance != NULL) {
    following = instance->next;
    if ((char)instance->led_file == level) {
      g_unk02a126a8.destroying_objects = 1;
      theRegistry.NotifyDestroyObject(instance, object_class, 0, 0);
      DestroyObject(instance, 0);
      g_unk02a126a8.destroying_objects = 0;
    }
    instance = following;
  }
  i32 count = slots_9c[level];
  for (i32 i = 0; i < count; i++) {
    SceneObject *object = ((SceneObject **)slots_1c[level])[i];
    NuSpecialSetAppData(&object->special, 0);
    SceneDefunctObject(((SceneObject **)slots_1c[level])[i], (i32)object_class);
    if (object != NULL) {
      delete object;
    }
    unknown_11c[0]--;
  }
  ((ScenePool *)g_unk02a125cc)
      ->ReleaseBlock((void *)slots_1c[level], slots_9c[level] * 4);
  slots_1c[level] = 0;
  slots_9c[level] = 0;
}

// FUNCTION: LEGOBATMAN 0x0079e8e0
i32 SceneObjectHelper::GetObjectCount() { return owned.count + unknown_11c[0]; }

// FUNCTION: LEGOBATMAN 0x0079e8f0
void *SceneObjectHelper::GetNextObject(void *object) {
  if (object == NULL) {
    iteration_object_index = 0;
    iteration_scene_index = 0;
  } else {
    iteration_object_index++;
  }
  while (iteration_scene_index < 32) {
    while (iteration_object_index < (i32)slots_9c[iteration_scene_index]) {
      if (((SceneObject **)
               slots_1c[iteration_scene_index])[iteration_object_index]
              ->hidden == 0) {
        if (scene_filter[0] == 0 ||
            NuStrIStr((char *)((SceneObject **)slots_1c[iteration_scene_index])
                          [iteration_object_index]
                              ->GetName(),
                      scene_filter) == NULL) {
          return ((SceneObject **)
                      slots_1c[iteration_scene_index])[iteration_object_index];
        }
      }
      iteration_object_index++;
    }
    iteration_scene_index++;
    iteration_object_index = 0;
  }
  if (object != NULL) {
    if (((SceneObject *)object)->editor_owned == 0) {
      return owned.first;
    }
    return ((SceneInstance *)object)->next;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079ea20
void *SceneObjectHelper::CreateObject(void *a, i32, i32) {
  SceneInstance *object = new SceneInstance;
  if (object != NULL) {
    owned.InsertAfter(object, NULL);
    if (a != 0) {
      object->SetName((const char *)a);
    } else {
      object->SetName("object");
    }
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x0079eac0
void SceneObjectHelper::DestroyObject(void *object, i32) {
  SceneInstance *instance = (SceneInstance *)object;
  g_unk02a126a8.destroying_objects = 1;
  if (instance->editor_owned == 0) {
    return;
  }
  owned.Remove(instance);
  delete instance;
}

#define EDSPLINE_FILE ((i32)SOURCE_DIR "\\gameapi\\edlevel\\edspline.cpp")

inline void SplineKnot::operator delete(void *memory) {
  ((ScenePool *)g_unk02a125cc)->Delete(memory, 0x60);
}

// EdMessage / EdTrace: 0x7958f0 takes strings, 0x7958e0 nothing; both are
// cdecl and empty in the release build.
// Stand-in for 0x007958f0 (lives in batman/job_occlusion.cpp): the callers
// keep registers across the call only when they see the body is empty. Not
// static, or the arguments are dropped.
void Unk007958f0(char *a, ...) {}

void Unk_HookUser_007958e0(void *p) { Unk007958e0(p); }

// Objects outside any scene are always visible.
static inline i32 SceneSlotVisible(i32 scene) {
  if (scene < 0) {
    return 1;
  }
  if (scene < 32) {
    return g_unk02a126a8.scenes[scene].visible;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0079eb30
void SceneObjectHelper::SubRender() {
  for (SceneInstance *object = owned.first; object != NULL;
       object = object->next) {
    if (object->hidden != 0) {
      continue;
    }
    if (SceneSlotVisible((char)object->led_file) != 0) {
      if (object->visibility == 0 &&
          (show_hidden_solid == 0 || g_unk02a126a8.unknown_1c == 0)) {
        continue;
      }
      Unk796af0();
      g_unk02a125c0 = 1;
      NewMtl = 0;
      ((SceneInstanceRenderView *)object)->Render(NULL);
      if (g_unk02a125c0 != 0) {
        if (g_unk02a125c0 == 2 || g_unk02a125c0 == 3) {
          NuPrimFlushCount2();
        }
        g_unk02a125c0 = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ebe0
__declspec(noinline) SplinePointBlock::SplinePointBlock() {
  capacity = 16;
  points = (VuVec *)g_unk02a125cc->Alloc(capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x105);
}

// SYNTHETIC: LEGOBATMAN 0x0079ec30 SplinePointBlock::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0079ec90
SplinePointBlock::SplinePointBlock(i32 requested_capacity) {
  capacity = requested_capacity;
  points = (VuVec *)g_unk02a125cc->Alloc(requested_capacity * sizeof(VuVec), 1,
                                         EDSPLINE_FILE, 0x10b);
}

// FUNCTION: LEGOBATMAN 0x0079ece0
inline i32 SplinePointList::Count() {
  i32 total = 0;
  if (array != NULL) {
    total = array->count;
  } else {
    for (SplinePointBlock *block = first; block != NULL; block = block->next) {
      total += block->point_count;
    }
  }
  return total;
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

// FUNCTION: LEGOBATMAN 0x0079ed80
void SplinePointList::AddPoint(VuVec &point) {
  SplinePointBlock *block;
  VuVec *slot;
  for (block = first; block != NULL; block = block->next) {
    if (block->point_count < block->capacity) {
      slot = &block->points[block->point_count++];
      slot->x = point.x;
      slot->y = point.y;
      slot->z = point.z;
      slot->w = point.w;
      return;
    }
  }
  block = new SplinePointBlock;
  if (block != NULL) {
    slot = &block->points[block->point_count++];
    slot->x = point.x;
    slot->y = point.y;
    slot->z = point.z;
    slot->w = point.w;
    InsertAfter(block, NULL);
  }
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

// FUNCTION: LEGOBATMAN 0x0079ef00
i32 SplineKnotList::GetPoint(i32 index, VuVec &point) {
  SplineKnot *knot = first;
  while (index != 0) {
    if (knot == NULL) {
      return 0;
    }
    index--;
    knot = knot->next;
  }
  if (knot != NULL) {
    NuVec4Copy((f32 *)&point, (f32 *)&knot->position);
    return 1;
  }
  return 0;
}

// saga: SplineKnotList::~SplineKnotList
// FUNCTION: LEGOBATMAN 0x0079ca70
SplineKnotList::~SplineKnotList() {
  SplineKnot *knot;
  while ((knot = first) != NULL) {
    Remove(knot);
    delete knot;
  }
}

// FUNCTION: LEGOBATMAN 0x0079ef50
void SplineObject::ReverseKnots() {
  SplineKnotList reversed = knots;
  knots.Clear();
  SplineKnot *knot;
  while ((knot = reversed.Last()) != NULL) {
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

// FUNCTION: LEGOBATMAN 0x0079f000
void SplineObject::DropPoint(VuVec &point) {
  if (drop != 0) {
    __declspec(align(16)) VuVec start;
    start.x = point.x;
    start.y = point.y;
    start.z = point.z;
    point.y -= 10.0;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f030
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

// FUNCTION: LEGOBATMAN 0x0079f100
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

#define SPLINE_CROSSING(a, b)                                                  \
  if ((a.x < px && b.x >= px) || (a.x > px && b.x <= px)) {                    \
    if (a.z >= pz && b.z >= pz) {                                              \
      crossings++;                                                             \
    } else if (a.z >= pz || b.z >= pz) {                                       \
      t = NuFdiv(px - a.x, b.x - a.x);                                         \
      f32 hit = (b.z - a.z) * t + a.z;                                         \
      if (hit >= pz) {                                                         \
        crossings++;                                                           \
      }                                                                        \
    }                                                                          \
  }

// FUNCTION: LEGOBATMAN 0x0079f210
i32 SplineObject::ContainsPoint(VuVec *point) {
  SplinePointList *list = &points;
  i32 i = 0;
  i32 crossings = 0;
  f32 t;
  i32 last = list->Count();
  f32 px = point->x;
  f32 pz = point->z;
  __declspec(align(16)) VuVec a;
  VuVec b;
  list->GetPoint(i, a);
  list->GetPoint(i + 1, b);
  last--;
  while (i < last) {
    SPLINE_CROSSING(a, b);
    i++;
    list->GetPoint(i, a);
    list->GetPoint(i + 1, b);
  }
  if (closed == 0) {
    list->GetPoint(last, a);
    if (list->array != NULL) {
      if (list->array->count > 0) {
        NUVEC *first_point = list->array->points;
        *(NUVEC *)&b = *first_point;
      }
    } else {
      for (SplinePointBlock *block = list->first; block != NULL;
           block = block->next) {
        if (block->point_count > 0) {
          VuVec *first_point = block->points;
          b.x = first_point->x;
          b.z = first_point->z;
          break;
        }
      }
    }
    SPLINE_CROSSING(a, b);
  }
  return crossings & 1;
}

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

// FUNCTION: LEGOBATMAN 0x0079f720
void EdRefKnot::GetMemberData(void *object, i32 requested_type, void *data,
                              i32 data_size) {
  SplineKnot *knot = static_cast<SplineKnot *>(object);
  CheckType(requested_type);
  switch (member_offset) {
  case (i32)0x80000001:
    NuStrNCpy(static_cast<char *>(data), knot->spline->GetName(), data_size);
    break;
  case (i32)0x80000002:
    *static_cast<f32 *>(data) = 1.0f;
    break;
  case (i32)0x80000003:
    NuVec4Copy((f32 *)&*static_cast<VuVec *>(data), (f32 *)&knot->position);
    break;
  case (i32)0x80000004:
    NuVec4Copy((f32 *)&*static_cast<VuVec *>(data), (f32 *)&knot->in_tangent);
    break;
  case (i32)0x80000005:
    NuVec4Copy((f32 *)&*static_cast<VuVec *>(data), (f32 *)&knot->out_tangent);
    break;
  case (i32)0x80000006:
    *static_cast<char *>(data) = knot->spline->led_file;
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    break;
  }
}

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
    NuVec4Copy((f32 *)&knot->in_tangent,
               (f32 *)&(const VuVec &)(*(VuVec *)data));
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  case (i32)0x80000005:
    NuVec4Copy((f32 *)&knot->out_tangent,
               (f32 *)&(const VuVec &)(*(VuVec *)data));
    if (theSplineHelper.auto_generate_points && knot->spline != NULL) {
      knot->spline->points.Clear();
    }
    break;
  default:
    EdRef::GetMemberData(object, requested_type, data, data_size);
    return;
  }
}

// FUNCTION: LEGOBATMAN 0x0079f980
void SplineHelper::ClearScene() {
  for (i32 level = 0; level < 32; level++) {
    ClearLevel(level);
  }
  objects.Clear();
}

// FUNCTION: LEGOBATMAN 0x0079f9b0
void SplineHelper::LoadLevel(u32 slot) {
  if (unknown_1c != 0 || slot > 0x1f) {
    return;
  }
  SceneSplineSource *scene =
      (SceneSplineSource *)g_unk02a126a8.scenes[slot].scene;
  if (scene == NULL) {
    return;
  }
  SceneSplineEntry *entry = scene->splines;
  for (i32 index = 0; index < scene->spline_count; index++, entry++) {
    i32 hook_result = 0;
    if (theRegistry.create_object_guid != NULL && object_class != NULL &&
        (object_class->flags & 0x100000) != 0) {
      hook_result = theRegistry.create_object_guid(6);
    }
    SplineObject *spline = (SplineObject *)CreateObject(0, 0, 6);
    if (spline != NULL) {
      SetObjectGuid(spline, hook_result);
      spline->led_file = (char)slot;
      spline->SetName((const char *)entry->name);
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
      theRegistry.NotifyCreateObject(spline, object_class, 0, 0, 0, 4);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079fb60
void SplineHelper::ClearLevel(i32 level) {
  if (level != -1) {
    SplineObject *spline = objects.first;
    while (spline != NULL) {
      SplineObject *next = spline->next;
      if ((i8)spline->led_file == level) {
        if (spline->knots.count == 0) {
          g_unk02a126a8.destroying_objects = 1;
          theRegistry.NotifyDestroyObject(spline, object_class, 0, 0);
          DestroyObject(spline, 0);
          g_unk02a126a8.destroying_objects = 0;
        } else {
          SplineKnot *knot = spline->knots.first;
          while (knot != NULL) {
            SplineKnot *following = knot->next;
            i32 knot_class = (i32)theKnotHelper.object_class;
            g_unk02a126a8.destroying_objects = 1;
            for (i32 index = 0; index < theRegistry.notifier_count; index++) {
              theRegistry.notifiers[index]->NotifyDestroyObject(
                  knot, (EdClass *)knot_class, 0, 0);
            }
            KnotHelper &helper = theKnotHelper;
            helper.DestroyObject(knot, 0);
            g_unk02a126a8.destroying_objects = 0;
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

// FUNCTION: LEGOBATMAN 0x0079fd50
i32 SplineHelper::GetObjectCount() { return objects.count; }

// FUNCTION: LEGOBATMAN 0x0079fd60
void *SplineHelper::GetNextObject(void *current) {
  if (current == NULL) {
    return objects.first;
  }
  return static_cast<SplineObject *>(current)->next;
}

// FUNCTION: LEGOBATMAN 0x0079fd80
void *SplineHelper::CreateObject(void *, i32, i32) {
  SplineObject *spline = new SplineObject;
  if (spline != NULL) {
    objects.InsertAfter(spline, NULL);
  }
  return spline;
}

// FUNCTION: LEGOBATMAN 0x0079fde0
void SplineHelper::DestroyObject(void *object, i32) {
  g_unk02a126a8.destroying_objects = 1;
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
          g_unk02a126a8.destroying_objects = 1;
          for (i32 index = 0; index < theRegistry.notifier_count; index++) {
            theRegistry.notifiers[index]->NotifyDestroyObject(
                knot, (EdClass *)knot_class, 0, 0);
          }
          KnotHelper &helper = theKnotHelper;
          helper.DestroyObject(knot, 0);
          g_unk02a126a8.destroying_objects = 0;
          knot = following;
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0079ff10
SplineObject *SplineHelper::Unk_0079ff10(const char *name) {
  SplineObject *spline = objects.first;
  while (spline != NULL) {
    if (NuStrICmp(name, spline->GetName()) == 0) {
      return spline;
    }
    spline = spline->next;
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x0079ff50
i32 SplineHelper::Unk_0079ff50(char *name, SplineObject **found, i32 capacity) {
  i32 count = 0;
  for (SplineObject *spline = objects.first; spline != NULL && count < capacity;
       spline = spline->next) {
    if (NuStrIStr((char *)spline->GetName(), name) != NULL) {
      found[count++] = spline;
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x0079ffa0
i32 KnotHelper::GetObjectCount() {
  i32 total = 0;
  for (SplineObject *spline = theSplineHelper.objects.first; spline != NULL;
       spline = spline->next) {
    total += spline->knots.count;
  }
  return total;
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

// FUNCTION: LEGOBATMAN 0x007a0020
void KnotHelper::DestroyObject(void *object, i32) {
  SplineKnot *knot = static_cast<SplineKnot *>(object);
  g_unk02a126a8.destroying_objects = 1;
  SplineObject *spline = knot->spline;
  spline->knots.Remove(knot);
  delete knot;
  if (spline->knots.count == 0) {
    g_unk02a126a8.destroying_objects = 1;
    theRegistry.NotifyDestroyObject(spline, theSplineHelper.object_class, 0, 0);
    SplineHelper &helper = theSplineHelper;
    helper.DestroyObject(spline, 0);
    g_unk02a126a8.destroying_objects = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007a00d0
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
  char *allocation = (char *)memory_buffer->Allocate(length);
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

// FUNCTION: LEGOBATMAN 0x007a0290
char const *EdFileInputStream::BeginBlock(char const *name) {
  i32 position = ((i32 (*)(i32))NuFilePos)(file);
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

// FUNCTION: LEGOBATMAN 0x007a03f0
void EdFileInputStream::EndBlock() {
  Block block = blocks.Pop();
  i32 end = block.position + block.size;
  if (((i32 (*)(i32))NuFilePos)(file) != end) {
    NuFileSeek(file, end, 0);
  }
  name_length = block.name_offset;
}

// FUNCTION: LEGOBATMAN 0x007a0460
void EdFileOutputStream::Open(i32 handle) {
  file = handle;
  version = 6;
  if (BeginBlock("StreamInfo")) {
    SerialiseBuffer(&version, sizeof(version), 1);
    EndBlock();
  }
}

// FUNCTION: LEGOBATMAN 0x007a04a0
char const *EdFileOutputStream::BeginBlock(char const *name) {
  i32 position = ((i32 (*)(i32))NuFilePos)(file);
  if (block_positions.count < 8) {
    block_positions.items[block_positions.count++] = position;
  } else {
    Unk007958e0();
  }
  SerialiseBuffer(&position, sizeof(position), 1);
  SerialiseString((char *)name, 0);
  return name;
}

// FUNCTION: LEGOBATMAN 0x007a0500
void EdFileOutputStream::EndBlock() {
  i32 position;
  i32 end;
  i32 size;
  if (block_positions.count < 1) {
    Unk007958e0();
  }
  position = block_positions.items[--block_positions.count];
  end = (i32)((i32 (*)(i32))NuFilePos)(file);
  size = end - position;
  NuFileSeek(file, position, 0);
  SerialiseBuffer(&size, sizeof(size), 1);
  NuFileSeek(file, end, 0);
}

// FUNCTION: LEGOBATMAN 0x007a0570
Unk_007a0570_s::Unk_007a0570_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x007a0580
void EdSystem::RegisterSubSystem(EdSubSystem *subsystem) {
  subsystems.InsertAfter(subsystem, NULL);
}

// FUNCTION: LEGOBATMAN 0x007a05b0
void EdSystem::Initalise(VARIPTR &buffer, VARIPTR &buffer_end, i32 from_front) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->SubInitialise(buffer, buffer_end, from_front);
  }
}

// FUNCTION: LEGOBATMAN 0x007a05e0
void EdSystem::Reset() {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->SubReset();
  }
}

// FUNCTION: LEGOBATMAN 0x007a0600
void EdSystem::Process(f32 value) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->Unk0c(value);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0630
void EdSystem::Unk_007a0630(f32 value) {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->Unk10(value);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0660
void EdSystem::Unk_007a0660() {
  for (EdSubSystem *subsystem = subsystems.First(); subsystem != NULL;
       subsystem = subsystem->next) {
    subsystem->SubRender();
  }
}

// SYNTHETIC: LEGOBATMAN 0x007a0680 EdClass::ForwardAttributeData

// FUNCTION: LEGOBATMAN 0x007a06d0
void *EdRegistry::Unk_007a06d0(EdClassInterface *object_interface, void *source,
                               i32 flags) {
  return CreateObject(object_interface, source, 4, 0, flags);
}

// FUNCTION: LEGOBATMAN 0x007a06f0
i32 ClassObject::GetAttributeData(i32 attribute, i32 requested_type, void *data,
                                  i32 data_size) {
  if (reference != NULL &&
      reference->GetAttributeData(object, attribute, requested_type, data,
                                  data_size)) {
    return 1;
  }
  return ed_class->ForwardAttributeData(object, attribute, requested_type, data,
                                        data_size);
}

// FUNCTION: LEGOBATMAN 0x007a0780
EdRefPlaceable::EdRefPlaceable(char *type_name, char *member_name, i32 offset,
                               i32 member_size, i32 member_attributes,
                               EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// FUNCTION: LEGOBATMAN 0x007a07c0
EdRefSpline::EdRefSpline(char *type_name, char *member_name, i32 offset,
                         i32 member_size, i32 member_attributes,
                         EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// FUNCTION: LEGOBATMAN 0x007a0800
EdRefKnot::EdRefKnot(char *type_name, char *member_name, i32 offset,
                     i32 member_size, i32 member_attributes,
                     EdControl *member_control) throw()
    : EdRefConstruct(type_name, member_name, offset, member_size,
                     member_attributes, member_control, 0) {}

// FUNCTION: LEGOBATMAN 0x007a0840
SplineHelper::SplineHelper() : auto_generate_points(1) {}

// FUNCTION: LEGOBATMAN 0x007a0870
void SplineHelper::Unk54(i32 a, i32 b) { GeneratePoints(a, b); }

// SYNTHETIC: LEGOBATMAN 0x007a0880 SplineHelper::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a08a0
SceneObjectHelper::SceneObjectHelper() : show_hidden_wire(1) {}

// SYNTHETIC: LEGOBATMAN 0x007a0900 SceneObjectHelper::`vector deleting destructor'`adjustor{12}'
// SYNTHETIC: LEGOBATMAN 0x007a0910 SceneObjectHelper::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a0940
void ClassEditor::Initialise(VARIPTR &buffer, VARIPTR &buffer_end, i32) {
  theRegistry.Initialise(buffer, buffer_end, 0x20, 0x20, 0xa, 4, 4);
  theRegistry.RegisterBaseTypes();
}

// EdRefAttribute::GetAttributeData (0x7994f0) as inlined into its callers.
#define EdMemberGetValue(member, attribute, requested_type, data, data_size)   \
  do {                                                                         \
    EdRefAttribute *value_ref = (member).reference;                            \
    if (value_ref->attributes & (attribute)) {                                 \
      if (((attribute) & 8) && value_ref->type_id == g_unk02a12604) {          \
        __declspec(align(16)) NUMTX matrix;                                    \
        value_ref->GetMemberData((member).object, g_unk02a12604, &matrix, 0);  \
        NuMemCpy(data, &matrix.m30, 0x10);                                     \
      } else {                                                                 \
        value_ref->GetMemberData((member).object, requested_type, data,        \
                                 data_size);                                   \
      }                                                                        \
    }                                                                          \
  } while (0)

// FUNCTION: LEGOBATMAN 0x007a0970
void ClassObject::Set(char *name) {
  ed_class = NULL;
  object = NULL;
  char *separator = NuStrChr(name, '.');
  if (separator == NULL) {
    return;
  }
  char class_name[128];
  char object_name[128];
  char candidate_name[128];
  EdMember member;
  *separator = '\0';
  NuStrCpy(class_name, name);
  *separator = '.';
  NuStrCpy(object_name, separator + 1);
  ed_class = (EdClass *)theRegistry.FindTable1cEntry(class_name);
  if (ed_class == NULL || !(ed_class->flags & 2) ||
      ((EdClass *)ed_class)->object_interface == NULL) {
    return;
  }
  for (object = ((EdObjectWalkView *)((EdClass *)ed_class)->object_interface)
                    ->GetNextObject(NULL);
       object != NULL;
       object = ((EdObjectWalkView *)((EdClass *)ed_class)->object_interface)
                    ->GetNextObject(object)) {
    if (ed_class->FindMember(&member, object, 2, 1)) {
      EdMemberGetValue(member, 2, g_unk02a125f0, candidate_name,
                       sizeof(candidate_name));
      if (NuStrICmp(object_name, candidate_name) == 0) {
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a0ab0
void ClassObject::GetName(char *destination, i32 size) {
  if (object != NULL) {
    char name[128];
    if (!GetAttributeData(2, g_unk02a125f0, name, sizeof(name))) {
      NuStrCpy(name, "NoName");
    }
    sprintf(destination, "%s.%s", ed_class->name, name);
  } else {
    NuStrNCpy(destination, "None", size);
  }
}

// FUNCTION: LEGOBATMAN 0x007a0b50
i32 ClassObjectList::GetAveragePosition(VuVec &average) {
  average.x = 0.0f;
  average.y = 0.0f;
  average.z = 0.0f;
  average.w = 1.0f;
  i32 count = 0;
  for (ClassObjectListEntry *entry = first; entry != NULL;
       entry = entry->next) {
    __declspec(align(16)) VuVec position;
    if (entry->object.GetAttributeData(8, g_unk02a125fc, &position, 0) &&
        entry->object.ed_class != theSplineHelper.object_class) {
      average.x += position.x;
      average.y += position.y;
      average.z += position.z;
      count++;
    }
  }
  if (count > 0) {
    f32 scale = 1.0f / count;
    average.x *= scale;
    average.y *= scale;
    average.z *= scale;
  }
  return count;
}

static __forceinline f32 VuVecMagnitude(VuVec &vector) {
  f32 z = vector.z;
  f32 y = vector.y;
  f64 x = vector.x;
  f32 squared = x * x + y * y + z * z;
  return NuFsqrt(squared);
}

// FUNCTION: LEGOBATMAN 0x007a0c10
i32 ClassObjectList::GetAveragePosition(VuVec &average, f32 &radius) {
  // Not VuVec: its constructor would change the multiplies below.
  __declspec(align(16)) NUVEC4 positions[64];
  __declspec(align(16)) f32 radii[64];
  i32 count = 0;
  average.x = 0.0f;
  average.y = 0.0f;
  average.z = 0.0f;
  average.w = 1.0f;
  for (ClassObjectListEntry *entry = first; entry != NULL && count < 64;
       entry = entry->next) {
    if (entry->object.GetAttributeData(8, g_unk02a125fc,
                                       (VuVec *)&positions[count], 0)) {
      average.x += positions[count].x;
      average.y += positions[count].y;
      average.z += positions[count].z;
      radii[count] = 1.0f;
      entry->object.GetAttributeData(0x40, g_unk02a125e8, &radii[count], 0);
      count++;
    }
  }
  if (count > 0) {
    f32 scale = 1.0f / count;
    average.x *= scale;
    average.y *= scale;
    average.z *= scale;
    radius = 0.0f;
    for (i32 i = 0; i < count; i++) {
      VuVec difference;
      NuVec4Copy((f32 *)&difference,
                 (f32 *)&(const VuVec &)(average - *(VuVec *)&positions[i]));
      f32 length =
          NuFsqrt(difference.y * difference.y + difference.x * difference.x +
                  difference.z * difference.z);
      if (radii[i] + length > radius) {
        radius = radii[i] + length;
      }
    }
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x007a0da0
EdView::EdView() {
  EdViewItem *item = new EdViewItem;
  item->name.Set("View");
  current = item;
  items.Push(item);
}

// FUNCTION: LEGOBATMAN 0x007a0e60
LevelEditor::LevelEditor() {
  active = 0;
  scene_count = 0;
}

// FUNCTION: LEGOBATMAN 0x007a0ea0
const char *LevelEditor::GetName() { return "LevelEditor"; }

// SYNTHETIC: LEGOBATMAN 0x007a0eb0 LevelEditor::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a0ee0
void LevelEditor::SubInitialise(VARIPTR &buffer, VARIPTR &buffer_limit,
                                i32 from_front) {
  buffer_from_front = from_front;
  if (from_front) {
    buffer_begin.addr = (buffer.addr + 0xf) & ~0xf;
    buffer.addr = ((buffer.addr + 0xf) & ~0xf) + 0x40000;
    buffer_end = buffer;
  }
  editors.InsertAfter(&theClassEditor, NULL);
  for (BaseEditor *editor = editors.First(); editor != NULL;
       editor = editor->next) {
    editor->Initialise(buffer, buffer_limit, from_front);
  }
  current_editor = &theClassEditor;
  ((EdSystem *)&g_unk02a12614)->Initalise(buffer, buffer_limit, from_front);
}

// FUNCTION: LEGOBATMAN 0x007a0fc0
i32 LevelEditor::ReadStream(EdFileInputStream &stream) {
  if (stream.BeginBlock("FileInfo")) {
    stream.SerialiseBuffer(&file_version, sizeof(file_version), 1);
    stream.EndBlock();
  }
  if (stream.BeginBlock("Settings")) {
    stream.SerialiseBuffer(&settings.cursor_radius,
                           sizeof(settings.cursor_radius), 1);
    stream.SerialiseBuffer(&settings.snap_terrain,
                           sizeof(settings.snap_terrain), 1);
    stream.EndBlock();
  }
  if (stream.BeginBlock("Editors")) {
    i32 count;
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (i32 index = 0; index < count; index++) {
      char const *name = stream.BeginBlock(NULL);
      for (BaseEditor *editor = editors.first; editor != NULL;
           editor = editor->next) {
        if (NuStrICmp(editor->GetName(), name) == 0) {
          editor->Serialise(stream);
          break;
        }
      }
      stream.EndBlock();
    }
    stream.EndBlock();
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x007a10f0
i32 LevelEditor::WriteStream(EdFileOutputStream &stream) {
  file_version++;
  stream.BeginBlock("FileInfo");
  stream.SerialiseBuffer(&file_version, sizeof(file_version), 1);
  stream.EndBlock();
  stream.BeginBlock("Settings");
  stream.SerialiseBuffer(&settings.cursor_radius,
                         sizeof(settings.cursor_radius), 1);
  stream.SerialiseBuffer(&settings.snap_terrain, sizeof(settings.snap_terrain),
                         1);
  stream.EndBlock();
  stream.BeginBlock("Editors");
  i32 count = editors.count;
  stream.SerialiseBuffer(&count, sizeof(count), 1);
  for (BaseEditor *editor = editors.first; editor != NULL;
       editor = editor->next) {
    stream.BeginBlock(editor->GetName());
    editor->Serialise(stream);
    stream.EndBlock();
  }
  stream.EndBlock();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x007a11e0
void PlaceableHelperView::Initialise() {
  i32 class_index = theRegistry.class_count++;
  EdClass *object_class = (EdClass *)&theRegistry.classes[class_index];
  object_class->name = "Placeable";
  object_class->object_interface = NULL;
  object_class->flags = 0;
  object_class->unknown_08 = 0;
  object_class->AddType(
      new EdRefConstruct("Int", "Attributes", 8, 0, 1, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("String", "Name", 0x80000004, 250, 2, NULL));
  object_class->AddType(
      new EdRefPlaceable("String", "Params", 0x80000006, 250, 0, NULL));
  object_class->AddType(
      new EdRefConstruct("Char", "LEDFile", 6, 0, 0x10000100, NULL, 0));
  object_class->AddType(
      new EdRefConstruct("Char", "Platform", 7, 0, 0x200, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("VuMtx", "Mtx", 0x80000007, 0, 0x38, NULL));
}

// LB1's Placeable vtable layout (slots 3..9 as the callers below use them).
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

// FUNCTION: LEGOBATMAN 0x007a14c0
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
      placeable->params.Set((char *)data);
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
    __declspec(align(16)) f32 sq; // the original realigns the frame here
    if ((sq = NuVecMagSqrInline(&m[0])) == 0.0f ||
        (sq = NuVecMagSqrInline(&m[4])) == 0.0f ||
        (sq = NuVecMagSqrInline(&m[8])) == 0.0f) {
      NuVec4Set(&m[0], 1.0f, 0.0f, 0.0f, 1.0f);
      NuVec4Set(&m[4], 0.0f, 1.0f, 0.0f, 1.0f);
      NuVec4Set(&m[8], 0.0f, 0.0f, 1.0f, 1.0f);
      m[15] = 1.0f;
    }
    placeable->SetInitialTransform((VuMtx *)data);
    placeable->SetCurrentTransform((VuMtx *)data);
    break;
  }
  }
}

static inline i32 EdStreamIncludesClass(EdStream &stream,
                                        EdClass *object_class) {
  i32 result = 1;
  if (((EdFlagBits &)stream.flags).not_in_state) {
    if (object_class->flag_bits.not_in_state) {
      result = 0;
    }
  } else {
    if (object_class->flag_bits.not_in_file) {
      result = 0;
    }
    if ((i32)object_class->unknown_08 != stream.layer) {
      result = 0;
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a1640
f32 EdClassInterface::DistanceToObject(VuVec &origin, VuVec &direction,
                                       void *object, EdRef **reference) {
  __declspec(align(16)) VuVec position;
  f32 radius = 1.0f;
  EdMember member;
  f32 distance = 3.402823466e38f;
  if (object_class->FindMember(&member, object, 8, 1)) {
    EdMemberGetValue(member, 8, g_unk02a125fc, &position, 0);
    if (object_class->FindMember(&member, object, 0x40, 1)) {
      EdMemberGetValue(member, 0x40, g_unk02a125e8, &radius, 0);
    }
    f32 line_distance = LineToPointDistance(origin, direction, position, NULL);
    distance = line_distance - radius;
    if (distance < 0.0f) {
      distance = 0.0f;
    }
  }
  if (reference != NULL) {
    *reference = NULL;
  }
  return distance;
}

// FUNCTION: LEGOBATMAN 0x007a1760
f32 EdClassInterface::DistanceToObject(VuVec &origin, void *object,
                                       EdRef **reference) {
  __declspec(align(16)) VuVec position;
  f32 radius = 1.0f;
  EdMember member;
  f32 distance = 3.402823466e38f;
  if (object_class->FindMember(&member, object, 8, 1)) {
    EdMemberGetValue(member, 8, g_unk02a125fc, &position, 0);
    if (object_class->FindMember(&member, object, 0x40, 1)) {
      EdMemberGetValue(member, 0x40, g_unk02a125e8, &radius, 0);
    }
    VuVec delta;
    NuVec4Copy((f32 *)&delta, (f32 *)&(const VuVec &)(origin - position));
    distance = VuVecMagnitude(delta) - radius;
    if (distance < 0.0f) {
      distance = 0.0f;
    }
  }
  if (reference != NULL) {
    *reference = NULL;
  }
  return distance;
}

// SYNTHETIC: LEGOBATMAN 0x007a18c0 EdRegistry::EdRegistry

// FUNCTION: LEGOBATMAN 0x007a18e0
void EdRegistry::GetStreamClassMapping(EdStream &stream, i32 *mapping,
                                       i32 &count, i32) {
  i32 used_classes[64];
  memset(used_classes, 0, sizeof(used_classes));
  for (i32 index = 0; index < class_count; index++) {
    EdClass *object_class = &classes[index];
    if (!EdStreamIncludesClass(stream, object_class)) {
      continue;
    }
    i32 stream_classes[64];
    i32 stream_class_count = 0;
    ((EdClass *)object_class)
        ->GetStreamClasses(stream, stream_classes, stream_class_count, 64);
    for (i32 stream_class = 0; stream_class < stream_class_count;
         stream_class++) {
      used_classes[stream_classes[stream_class]] = 1;
    }
  }
  count = 0;
  for (i32 other = 0; other < class_count; other++) {
    if (used_classes[other]) {
      mapping[other] = count;
      count++;
    } else {
      mapping[other] = -1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a19e0
static i32 IsStreamObject(EdStream &stream, EdClass *object_class,
                          void *object) {
  i32 result = 1;
  char group = 0;
  i32 object_flags = 0;
  object_class->GetAttributeData(object, 1, g_unk02a125e0, &object_flags, 0);
  object_class->GetAttributeData(object, 0x100, g_unk02a125d8, &group, 0);
  if (stream.led_file != group) {
    result = 0;
  }
  if (stream.flags & 0x400000) {
    if (object_flags & 0x400000) {
      result = 0;
    }
  } else if (object_flags & 0x10000000) {
    result = 0;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a1ab0
void EdRegistry::DefunctObject(EdClassInterface *object_interface, void *object,
                               i32, i32 flags) {
  if (object != NULL) {
    if (!(flags & 2)) {
      NotifyDefunctObject(object, object_interface->object_class, flags);
    }
    object_interface->DefunctObject(object);
    EdDefunctListEntry *entry = new EdDefunctListEntry;
    entry->object_class = object_interface->object_class;
    entry->object = object;
    defunct_objects.InsertAfter(entry, NULL);
  }
}

// FUNCTION: LEGOBATMAN 0x007a1b40
void EdClass::Serialise(EdStream &stream, i32 *class_mapping) {
  i32 count;
  if (stream.BeginBlock("Class") == NULL) {
    return;
  }
  stream.SerialiseString(&name);
  if (stream.version == 0) {
    i32 version_count;
    stream.SerialiseBuffer(&version_count, sizeof(version_count), 1);
  }
  if (stream.mode == 2) {
    count = 0;
    for (EdRef *member = members.First(); member != NULL;
         member = member->next) {
      if (!EdStreamIncludesMember(stream, member, class_mapping)) {
        continue;
      }
      count++;
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (EdRef *member = members.First(); member != NULL;
         member = member->next) {
      if (!EdStreamIncludesMember(stream, member, class_mapping)) {
        continue;
      }
      ((EdRefSerialise *)member)->Serialise(stream, class_mapping);
    }
  }
  if (stream.mode == 1) {
    if (stream.version < 3) {
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (i32 index = 0; index < count; index++) {
        EdRefSerialise *member =
            new (stream.secondary_buffer->Allocate(sizeof(EdRef)))
                EdRefSerialise;
        member->Serialise(stream, NULL);
        AddType(member);
      }
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (i32 index = 0; index < count; index++) {
      EdRefSerialise *member =
          new (stream.secondary_buffer->Allocate(sizeof(EdRef))) EdRefSerialise;
      if (member != NULL) {
        member->Serialise(stream, NULL);
        AddType(member);
      } else {
        Unk007958e0();
      }
    }
  }
  stream.EndBlock();
}

// FUNCTION: LEGOBATMAN 0x007a1de0
void EdClass::SerialiseObject(EdStream &stream, void *object,
                              EdClass *stream_class, EdRegistry *source) {
  if (stream.BeginBlock("Object") == NULL) {
    return;
  }
  if (object != NULL) {
    u8 data[256];
    for (EdRef *stream_member = stream_class->members.first;
         stream_member != NULL; stream_member = stream_member->next) {
      EdRef *member = FindTypeRef(stream_member->name, 0);
      if (member != NULL) {
        if (stream.mode == 1 ||
            (stream.mode == 2 &&
             EdStreamIncludesMember(stream, member, NULL))) {
          if (member->attributes & 0x80000000) {
            EdClass *source_class = source->GetClass(stream_member->type_id);
            EdClass *member_class = theRegistry.GetClass(member->type_id);
            void *member_object = member->GetMemberObject(object);
            member_class->SerialiseObject(stream, member_object, source_class,
                                          source);
          } else {
            EdType *stream_type = source->GetType(stream_member->type_id);
            u8 *entry = theRegistry.FindTable18Entry(
                theRegistry.MapName(stream_type->name));
            EdType *type = theRegistry.GetType(member->type_id);
            i32 type_size = member->size > 0 ? member->size : type->size;
            if (stream.mode == 2) {
              member->GetMemberData(object, member->type_id, data,
                                    sizeof(data));
            }
            ((EdType *)entry)
                ->serialise(stream, data, type_size, member->type_id);
            if (stream.mode == 1) {
              member->SetMemberData(object, member->type_id, data, sizeof(data),
                                    NULL);
            }
          }
        }
      } else {
        EdType *stream_type = source->GetType(stream_member->type_id);
        if (stream_member->size > 0) {
          if (NuStrICmp(stream_type->name, "String") == 0) {
            i32 length;
            stream.SerialiseBuffer(&length, sizeof(length), 1);
            stream.Eat(length, 1);
          } else {
            stream.Eat(stream_member->size, 1);
          }
        } else {
          stream.Eat(stream_type->size, 1);
        }
      }
    }
    if (object_interface != NULL) {
      ((EdObjectSerialiseView *)object_interface)
          ->SerialiseObject(stream, object);
    }
  }
  stream.EndBlock();
}

// FUNCTION: LEGOBATMAN 0x007a2090
EdView *EdViewOwner::AddView(char const *name) {
  EdView *view = new EdView;
  view->name.Set(name);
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

// FUNCTION: LEGOBATMAN 0x007a2140
void *EdClass::FindObject(char *object_name) {
  // LB1's class entry keeps the object interface at 0x24.
  EdClass *entry = (EdClass *)this;
  for (void *object =
           ((EdObjectWalkView *)entry->object_interface)->GetNextObject(NULL);
       object != NULL; object = ((EdObjectWalkView *)entry->object_interface)
                                    ->GetNextObject(object)) {
    char name[256];
    if (GetAttributeData(object, 2, g_unk02a125f0, name, sizeof(name)) &&
        NuStrICmp(object_name, name) == 0) {
      return object;
    }
  }
  return NULL;
}

// SYNTHETIC: LEGOBATMAN 0x007a2220 SpecialObject::`scalar deleting destructor'

// SYNTHETIC: LEGOBATMAN 0x007a2240 SceneObject::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007a2280
Placeable *SceneObject::Clone(i32 new_attributes) const {
  SceneInstance *clone =
      (SceneInstance *)theSceneObjectHelper.CreateObject(0, 0, 0);
  if (clone != NULL) {
    theSceneObjectHelper.object_class->CopyObject(clone, (void *)this);
    clone->attributes = new_attributes;
  }
  return clone;
}

// FUNCTION: LEGOBATMAN 0x007a2310
void SceneObjectHelper::Initialise() {
  i32 class_index = theRegistry.class_count++;
  EdClass *object_class = (EdClass *)&theRegistry.classes[class_index];
  object_class->name = "SceneObject";
  object_class->object_interface = this;
  object_class->flags = 0x100;
  object_class->unknown_08 = 0;
  if (this != NULL) {
    EdClassInterface::object_class = object_class;
  }
  object_class->AddType(
      new EdRefConstruct("Placeable", "Placeable", 0, 0, 0, NULL, 0));
  object_class->AddType(new EdRefSpecialObject("NuHSpecial", "Object",
                                               0x80000009, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefSpecialObject("Int", "Visible", 0x8000000a, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefSpecialObject("Int", "Collision", 0x8000000b, 0, 0, NULL, 0));
  object_class->AddType(
      new EdRefPlaceable("Int", "Attributes", 0x80000003, 0, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("Short", "LEDFile", 0x80000001, 0, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("String", "Name", 0x80000004, 250, 0x10400000, NULL));
  object_class->AddType(
      new EdRefPlaceable("VuMtx", "Pos", 0x80000007, 0, 0x10400000, NULL));
  PlaceableObjectType *type =
      &g_unk02a12620.object_types[g_unk02a12620.object_type_count++];
  type->name = "Scene Object";
  type->object_interface = this;
  scene_id = g_unk02a12620.object_type_count;
  EdSubSystem *link = &static_cast<EdSubSystem &>(*this);
  link->next = NULL;
  link->previous = g_unk02a12614.last;
  if (g_unk02a12614.last != NULL) {
    g_unk02a12614.last->next = link;
  }
  i32 was_empty = g_unk02a12614.first == NULL;
  g_unk02a12614.last = link;
  if (was_empty) {
    g_unk02a12614.first = link;
  }
  g_unk02a12614.count++;
  for (i32 index = 0; index < 32; index++) {
    slots_9c[index] = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x007a26e0
void SplineKnot::Smooth() {
  VuVec before;
  VuVec after;
  VuVec centre;
  __declspec(align(16)) VuVec out;
  VuVec in;
  before.x = 0.0f;
  before.y = 0.0f;
  before.z = 0.0f;
  after.x = 0.0f;
  after.y = 0.0f;
  after.z = 0.0f;
  NuVec4Copy((f32 *)&centre, (f32 *)&position);
  if (previous != NULL && next != NULL) {
    NuVec4Copy((f32 *)&before, (f32 *)&next->position);
    NuVec4Copy((f32 *)&after, (f32 *)&previous->position);
  } else {
    if (next != NULL) {
      NuVec4Copy((f32 *)&before, (f32 *)&next->position);
      NuVec4Copy((f32 *)&after, (f32 *)&position);
    }
    if (previous != NULL) {
      NuVec4Copy((f32 *)&before, (f32 *)&position);
      NuVec4Copy((f32 *)&after, (f32 *)&previous->position);
    }
  }
  VuVec delta = (before - after) * 0.1f;
  NuVec4Copy((f32 *)&out, (f32 *)&(const VuVec &)(delta + centre));
  NuVec4Copy((f32 *)&in, (f32 *)&(const VuVec &)(centre - delta));
  if (spline != NULL) {
    if (spline->drop) {
      out.y = out.y - 10.0;
    }
    if (spline->drop) {
      in.y = in.y - 10.0;
    }
  }
  NuVec4Copy((f32 *)&out_tangent, (f32 *)&out);
  NuVec4Copy((f32 *)&in_tangent, (f32 *)&in);
}

// FUNCTION: LEGOBATMAN 0x007a28b0
void SplineObject::SmoothKnots() {
  for (SplineKnot *knot = knots.First(); knot != NULL; knot = knot->next) {
    knot->Smooth();
  }
}

// FUNCTION: LEGOBATMAN 0x007a28d0
void SplineObject::GenPointsAndCentre() {
  if ((attributes & 0x2000000) == 0) {
    if (step < g_unk009a9234) {
      GenLinearPoints();
    } else {
      GenBezierPoints();
    }
  }
  i32 index = 0;
  i32 total = points.Count();
  centre.x = 0.0f;
  centre.y = 0.0f;
  centre.z = 0.0f;
  centre.w = 1.0f;
  if (total != 0) {
    __declspec(align(16)) VuVec point;
    for (index = 0; index < total; index++) {
      points.GetPoint(index, point);
      NuVecAddInline(&centre.x, &centre.x, &point.x);
    }
    f32 scale = 1.0f / total;
    NuVecScaleInline(&centre.x, &centre.x, scale);
  }
}

// FUNCTION: LEGOBATMAN 0x007a29b0
Placeable *SplineObject::Clone(i32) const {
  SplineObject *clone = new SplineObject;
  // Exact, but this spelling is a guess: a `?:` whose test folds only after
  // inlining keeps the name in its own register.
  clone->SetName(true ? GetName() : NULL);
  SplineKnot *source = knots.first;
  for (i32 index = 0; index < knots.count; index++) {
    SplineKnot *knot = new SplineKnot;
    knot->spline = clone;
    clone->knots.InsertAfter(knot, NULL);
    NuVec4Copy((f32 *)&knot->position, (f32 *)&source->position);
    NuVec4Copy((f32 *)&knot->in_tangent, (f32 *)&source->in_tangent);
    NuVec4Copy((f32 *)&knot->out_tangent, (f32 *)&source->out_tangent);
    source = source->next;
  }
  clone->step = step;
  clone->height = height;
  clone->drop = drop;
  clone->closed = closed;
  clone->GenPointsAndCentre();
  return clone;
}

// FUNCTION: LEGOBATMAN 0x007a2ae0
void SplineHelper::Initialise() {
  i32 class_index = theRegistry.class_count++;
  EdClass *spline_class = (EdClass *)&theRegistry.classes[class_index];
  spline_class->name = "Spline";
  spline_class->object_interface = this;
  spline_class->flags = 0x8400100;
  spline_class->unknown_08 = 0;
  if (this != NULL) {
    object_class = spline_class;
  }
  spline_class->AddType(
      new EdRefConstruct("Placeable", "Placeable", 0, 0, 0, NULL, 0));
  spline_class->AddType(
      new EdRefSpline("Float", "Height", 0x80000002, 0, 0, NULL));
  spline_class->AddType(
      new EdRefSpline("Float", "Step", 0x80000001, 0, 0, NULL));
  spline_class->AddType(new EdRefSpline("Int", "Drop", 0x80000003, 0, 0, NULL));
  spline_class->AddType(
      new EdRefSpline("Int", "Closed", 0x80000004, 0, 0, NULL));
  spline_class->AddType(
      new EdRefPlaceable("Short", "LEDFile", 0x80000001, 0, 0x10400000, NULL));
  spline_class->AddType(new EdRefPlaceable("String", "Spline", 0x80000004, 250,
                                           0x10400000, NULL));
  PlaceableObjectType *type =
      &g_unk02a12620.object_types[g_unk02a12620.object_type_count++];
  type->name = "Spline Object";
  type->object_interface = this;
  unknown_08 = g_unk02a12620.object_type_count;

  class_index = theRegistry.class_count++;
  EdClass *knot_class = (EdClass *)&theRegistry.classes[class_index];
  knot_class->name = "Knot";
  knot_class->object_interface = &theKnotHelper;
  knot_class->flags = 0x18400000;
  knot_class->unknown_08 = 0;
  theKnotHelper.object_class = knot_class;
  EdRef *position = new EdRefKnot("VuVec", "Pos", 0x80000003, 0, 8, NULL);
  theKnotHelper.position_member = position;
  EdRef *in_tangent = new EdRefKnot("VuVec", "In", 0x80000004, 0, 8, NULL);
  theKnotHelper.in_tangent_member = in_tangent;
  EdRef *out_tangent = new EdRefKnot("VuVec", "Out", 0x80000005, 0, 8, NULL);
  theKnotHelper.out_tangent_member = out_tangent;
  knot_class->AddType(
      new EdRefKnot("String", "Spline", 0x80000001, 0x20, 0x10000002, NULL));
  knot_class->AddType(
      new EdRefKnot("Char", "LEDFile", 0x80000006, 0, 0x10000100, NULL));
  knot_class->AddType(theKnotHelper.position_member);
  knot_class->AddType(theKnotHelper.in_tangent_member);
  knot_class->AddType(theKnotHelper.out_tangent_member);
  knot_class->AddType(
      new EdRefKnot("Float", "Radius", 0x80000002, 0, 0x10000040, NULL));
}

// FUNCTION: LEGOBATMAN 0x007a2fa0
void SplineHelper::GeneratePoints(i32, i32) {
  for (SplineObject *spline = objects.first; spline != NULL;
       spline = spline->next) {
    spline->GenPointsAndCentre();
  }
}

// FUNCTION: LEGOBATMAN 0x007a2fc0
Unk_007a2fc0_s::Unk_007a2fc0_s() {
  field_00 = 0;
  field_04 = 0;
  field_08 = 0;
}

// FUNCTION: LEGOBATMAN 0x007a2fd0
EdRegistry *Unk_007a2fd0(MemoryBuffer *buffer) {
  EdRegistry *object = NULL;
  void *memory = buffer->Allocate(sizeof(EdRegistry));
  if (memory != NULL) {
    object = new (memory) EdRegistry();
  }
  return object;
}

// FUNCTION: LEGOBATMAN 0x007a3040
i32 LevelEditor::Load(char *filename, VARIPTR *buffer, VARIPTR *buffer_end_in,
                      i32 flags) {
  MemoryBuffer source;
  MemoryBuffer scratch;
  i32 loaded;
  i32 scene;
  char scene_name[0x20];
  char directory[0x80];
  char path[0x80];
  source.Set(buffer, buffer_end_in);
  if (buffer_from_front == 0) {
    buffer_end = *buffer_end_in;
    buffer_begin.addr = buffer_end_in->addr - 0x40000;
  }
  NuFileExtractPath(directory, filename);
  NuFileExtractFile(scene_name, filename);
  Placeable_CurrentLedFile = AddScene(scene_name, 0, 1, 1);
  scene = Placeable_CurrentLedFile;
  if (scene != -1) {
    NuStrCpy(scenes[scene].directory, directory);
  }
  led_file_id = scene;
  buffer_cursor = buffer_begin;
  scratch.Set(&buffer_cursor, &buffer_end);
  SetSaveFilename(filename);
  if (multi_load_active == 0) {
    theClassEditor.Unk796910(&source, &scratch);
  }
  char *suffix = NULL;
  loaded = 0;
  for (i32 level = 0; level < theRegistry.table_14_count; level++) {
    if (level >= 0 && level < theRegistry.table_14_count) {
      suffix = theRegistry.table_14 + level * 0x20;
    } else {
      suffix = NULL;
    }
    sprintf(path, "%s%s%s.led", directory, scene_name, suffix);
    void *data = scratch.position->void_ptr;
    i32 size = NuFileLoadBuffer(path, data, scratch.remaining);
    if (size > 0) {
      scratch.Skip(size);
      i32 file = NuMemFileOpen(data, size, 0);
      if (file != 0) {
        EdFileInputStream stream(&source, &scratch);
        if (flags != 0) {
          stream.flags = 0x200000;
        }
        stream.Open(file);
        loaded |= ReadStream(stream);
        stream.Close();
        NuFileClose(file);
      } else {
        Unk007958f0(save_filename);
      }
    } else {
      Unk007958f0(save_filename);
    }
  }
  if (multi_load_active == 0) {
    theClassEditor.Unk796960(&source, &scratch);
  }
  if (loaded != 0) {
    scenes[scene].flags |= 2;
    Placeable_CurrentLedFile = -1;
    return scene;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x007a33b0
i32 LevelEditor::LoadState(VARIPTR *buffer, VARIPTR *buffer_end_in,
                           VARIPTR *scratch_begin, VARIPTR *scratch_end,
                           VARIPTR *file_begin, VARIPTR *file_end) {
  i32 result;
  loading = 1;
  MemoryBuffer source;
  MemoryBuffer scratch;
  scratch.Set(scratch_begin, scratch_end);
  result = 0;
  if (multi_load_active == 0) {
    theClassEditor.Unk796910(&source, &scratch);
  }
  i32 file_size = file_end->addr - file_begin->addr;
  i32 file = NuMemFileOpen(file_begin->void_ptr, file_size, 0);
  if (file != 0) {
    EdFileInputStream stream(&source, &scratch);
    stream.Open(file);
    stream.flags = 0x400000;
    result = ReadStream(stream);
    stream.Close();
    NuFileClose(file);
  }
  if (multi_load_active == 0) {
    theClassEditor.Unk796960(&source, &scratch);
  }
  loading = 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a3550
i32 LevelEditor::Save() {
  if (active == 0) {
    return 0;
  }
  i32 saved_any = 0;
  for (i32 scene = 0; scene < 0x20; scene++) {
    theClassEditor.Unk7969b0();
    for (i32 level = 0; level < theRegistry.table_14_count; level++) {
      char *suffix;
      if (level >= 0 && level < theRegistry.table_14_count) {
        suffix = theRegistry.table_14 + level * 0x20;
      } else {
        suffix = NULL;
      }
      sprintf(save_filename, "%s/%s%s.led", scenes[scene].directory,
              scenes[scene].name, suffix);
      if ((scenes[scene].flags & 2) && save_filename) {
        buffer_cursor = buffer_begin;
        VARIPTR *cursor = &buffer_cursor;
        VARIPTR *limit = &buffer_end;
        i32 room = limit->addr - cursor->addr;
        void *data = cursor->void_ptr;
        i32 file = NuMemFileOpen(data, room, 1);
        if (file != 0) {
          EdFileOutputStream stream;
          stream.Open(file);
          stream.led_file = scene;
          stream.layer = level;
          WriteStream(stream);
          i32 size = ((i32 (*)(i32))NuFilePos)(file);
          stream.Close();
          NuFileClose(file);
          i32 output = NuFileOpen(save_filename, 1);
          if (output != 0) {
            NuFileWrite(output, data, size);
            NuFileClose(output);
            scenes[scene].flags |= 4;
            saved_any = 1;
          } else {
            scenes[scene].flags &= ~4;
            Unk007958f0(save_filename);
          }
        } else {
          Unk007958f0(save_filename);
        }
      }
    }
  }
  theClassEditor.Unk7969f0();
  return saved_any;
}

// FUNCTION: LEGOBATMAN 0x007a37c0
i32 LevelEditor::SaveState(i32 scene_index, VARIPTR *buffer,
                           VARIPTR *buffer_end) {
  i32 size = buffer_end->addr - buffer->addr;
  i32 file = NuMemFileOpen(buffer->void_ptr, size, 1);
  if (file != 0) {
    loading = 1;
    EdFileOutputStream stream;
    stream.Open(file);
    stream.flags = 0x400000;
    stream.led_file = scene_index;
    WriteStream(stream);
    size = ((i32 (*)(i32))NuFilePos)(file);
    stream.Close();
    NuFileClose(file);
  } else {
    Unk007958f0(editor_filename);
  }
  loading = 0;
  return size;
}

// FUNCTION: LEGOBATMAN 0x007a38e0
i32 LevelEditor::SaveState(VARIPTR *buffer, VARIPTR *buffer_end) {
  i32 size = buffer_end->addr - buffer->addr;
  i32 result = 0;
  i32 file = NuMemFileOpen(buffer->void_ptr, size, 1);
  if (file != 0) {
    loading = 1;
    EdFileOutputStream stream;
    stream.Open(file);
    stream.flags = 0x400000;
    result = WriteStream(stream);
    ((i32 (*)(i32))NuFilePos)(file);
    stream.Close();
    NuFileClose(file);
  } else {
    Unk007958f0(editor_filename);
  }
  loading = 0;
  return result;
}

// FUNCTION: LEGOBATMAN 0x007a3a00
void EdRegistry::Serialise(EdStream &stream) {
  if (stream.BeginBlock("TypeList")) {
    stream.SerialiseBuffer(&type_count, sizeof(type_count), 1);
    for (i32 index = 0; index < type_count; index++) {
      EdType *type = &types[index];
      if (stream.BeginBlock("Type")) {
        stream.SerialiseString(&type->name);
        stream.SerialiseBuffer(&type->size, sizeof(type->size), 1);
        stream.EndBlock();
      }
    }
    stream.EndBlock();
  }
  if (stream.BeginBlock("ClassList")) {
    if (stream.mode == 2) {
      i32 count = 0;
      i32 mapping[64];
      GetStreamClassMapping(stream, mapping, count, 64);
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (i32 index = 0; index < class_count; index++) {
        if (mapping[index] != -1) {
          ((EdClass *)&classes[index])->Serialise(stream, mapping);
        }
      }
    }
    if (stream.mode == 1) {
      stream.SerialiseBuffer(&class_count, sizeof(class_count), 1);
      for (i32 index = 0; index < class_count; index++) {
        ((EdClass *)&classes[index])->Serialise(stream, NULL);
      }
    }
    stream.EndBlock();
  }
}

static __forceinline EdClass *FindClass(EdRegistry *registry, char *name) {
  for (i32 index = 0; index < registry->class_count; index++) {
    if (NuStrICmp(registry->classes[index].name, name) == 0) {
      return (EdClass *)&registry->classes[index];
    }
  }
  return NULL;
}

static __forceinline char *MapClassName(EdRegistry *registry, char *name) {
  for (i32 index = 0; index < registry->mapping_count; index++) {
    if (NuStrICmp(registry->mappings[index].source, name) == 0) {
      return registry->mappings[index].destination;
    }
  }
  return name;
}

static __forceinline void *CreateClassObject(EdClassInterface *interface_view,
                                             void *source, i32 context) {
  i32 hook_result = 0;
  if (theRegistry.create_object_guid != NULL &&
      interface_view->object_class != NULL &&
      (interface_view->object_class->flags & 0x100000) != 0) {
    hook_result = theRegistry.create_object_guid(context);
  }
  void *object = interface_view->CreateObject(source, 4, context);
  if (object != NULL) {
    interface_view->SetObjectGuid(object, hook_result);
  }
  return object;
}

static __forceinline void
NotifyCreateClassObject(void *object, EdClass *object_class, i32 flags) {
  for (i32 client = 0; client < theRegistry.notifier_count; client++) {
    theRegistry.notifiers[client]->NotifyCreateObject(object, object_class, 0,
                                                      0, 0, flags);
  }
}

// FUNCTION: LEGOBATMAN 0x007a3b70
void EdRegistry::SerialiseObjects(EdStream &stream, EdRegistry *source) {
  EdFlags object_flags;
  i32 layer_mask;
  char object_name[256];
  i32 object_count;
  i32 count;
  i32 index;
  EdClass *source_class;
  i32 object_index;
  void *object;

  if (stream.mode == 2) {
    count = 0;
    for (index = 0; index < class_count; index++) {
      EdClass *object_class = &classes[index];
      if (object_class->object_interface == NULL) {
        continue;
      }
      if (!EdStreamIncludesClass(stream, object_class)) {
        continue;
      }
      count++;
    }
    stream.SerialiseBuffer(&count, sizeof(count), 1);
    for (index = 0; index < class_count; index++) {
      EdClass *object_class = (EdClass *)&classes[index];
      if (object_class->object_interface == NULL) {
        continue;
      }
      if (!EdStreamIncludesClass(stream, (EdClass *)object_class)) {
        continue;
      }
      stream.BeginBlock("ObjectList");
      stream.SerialiseString(&object_class->name);
      object_count = 0;
      for (object = ((EdClassInterface *)object_class->object_interface)
                        ->GetNextObject(NULL);
           object != NULL;
           object = ((EdClassInterface *)object_class->object_interface)
                        ->GetNextObject(object)) {
        if (IsStreamObject(stream, object_class, object)) {
          object_count++;
        }
      }
      stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
      for (object = ((EdClassInterface *)object_class->object_interface)
                        ->GetNextObject(NULL);
           object != NULL;
           object = ((EdClassInterface *)object_class->object_interface)
                        ->GetNextObject(object)) {
        if (!IsStreamObject(stream, object_class, object)) {
          continue;
        }
        stream.BeginBlock("Object");
        object_flags.value = 0;
        object_class->GetAttributeData(object, 1, g_unk02a125e0, &object_flags,
                                       0);
        stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
        layer_mask = 0;
        object_class->GetAttributeData(object, 0x200, g_unk02a125d8,
                                       &layer_mask, 0);
        stream.SerialiseBuffer(&layer_mask, sizeof(layer_mask), 1);
        if (object_flags.bits.named || object_class->flag_bits.clone_only) {
          object_class->GetAttributeData(object, 4, g_unk02a125f0, object_name,
                                         sizeof(object_name));
          stream.SerialiseString(object_name, sizeof(object_name));
        }
        object_class->SerialiseObject(stream, object);
        stream.EndBlock();
      }
      stream.EndBlock();
    }
  }

  if (stream.mode == 1) {
    if (stream.version > 3) {
      stream.SerialiseBuffer(&count, sizeof(count), 1);
      for (index = 0; index < count; index++) {
        if (stream.BeginBlock("ObjectList") != NULL) {
          char class_name[128];
          stream.SerialiseString(class_name, sizeof(class_name));
          source_class = FindClass(source, class_name);
          EdClass *object_class =
              FindClass(this, MapClassName(this, source_class->name));
          if (object_class != NULL && object_class->object_interface != NULL) {
            stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
            if (object_count > 0 &&
                NuStrICmp(object_class->name, "aiscript") == 0) {
              Unk_007958e0();
              object_count = 0;
            }
            for (object_index = 0; object_index < object_count;
                 object_index++) {
              if (stream.version > 5) {
                stream.BeginBlock("Object");
              }
              stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
              layer_mask = 0;
              if (stream.version > 5) {
                stream.SerialiseBuffer(&layer_mask, sizeof(layer_mask), 1);
              }
              if (layer_mask != 0 && (unknown_0c & layer_mask) == 0) {
                unknown_10[0]++;
              } else {
                if (object_flags.bits.named) {
                  stream.SerialiseString(object_name, sizeof(object_name));
                  object = object_class->FindObject(object_name);
                } else if (object_class->flag_bits.clone_only) {
                  stream.SerialiseString(object_name, sizeof(object_name));
                  object = object_class->FindObject(object_name);
                  object = object != NULL
                               ? CreateClassObject(
                                     (EdClassInterface *)
                                         object_class->object_interface,
                                     object, 6)
                               : NULL;
                } else {
                  object = CreateClassObject(
                      (EdClassInterface *)object_class->object_interface, NULL,
                      6);
                }
                object_class->SerialiseObject(stream, object, source_class,
                                              source);
                if (object != NULL) {
                  NotifyCreateClassObject(object, object_class, 4);
                }
              }
              if (stream.version > 5) {
                stream.EndBlock();
              }
            }
          }
        }
        stream.EndBlock();
      }
    } else {
      for (index = 0; index < source->class_count; index++) {
        source_class = source->GetClass(index);
        EdClass *object_class =
            FindClass(this, MapClassName(this, source_class->name));
        if (object_class != NULL && object_class->object_interface != NULL) {
          if (stream.BeginBlock("ObjectList") != NULL) {
            stream.SerialiseBuffer(&object_count, sizeof(object_count), 1);
            for (object_index = 0; object_index < object_count;
                 object_index++) {
              stream.SerialiseBuffer(&object_flags, sizeof(object_flags), 1);
              if (object_flags.bits.named) {
                stream.SerialiseString(object_name, sizeof(object_name));
                object = object_class->FindObject(object_name);
              } else if (object_class->flag_bits.clone_only) {
                stream.SerialiseString(object_name, sizeof(object_name));
                object = object_class->FindObject(object_name);
                object =
                    object != NULL
                        ? CreateClassObject((EdClassInterface *)
                                                object_class->object_interface,
                                            object, 2)
                        : NULL;
              } else {
                object = CreateClassObject(
                    (EdClassInterface *)object_class->object_interface, NULL,
                    2);
              }
              object_class->SerialiseObject(stream, object, source_class,
                                            source);
              if (object != NULL) {
                NotifyCreateClassObject(object, object_class, 0);
              }
            }
          }
          stream.EndBlock();
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x007a4520
void ClassEditor::Serialise(EdStream &stream) {
  if (stream.mode == 2) {
    theRegistry.Serialise(stream);
    theRegistry.SerialiseObjects(stream, NULL);
  }
  if (stream.mode == 1) {
    MemoryBuffer *saved = stream.memory_buffer;
    stream.memory_buffer = stream.secondary_buffer;
    EdRegistry *source = Unk_007a2fd0(stream.secondary_buffer);
    source->Initialise(*stream.secondary_buffer->position,
                       *stream.secondary_buffer->end, 50, 50, 0, 0, 1);
    source->Serialise(stream);
    stream.memory_buffer = saved;
    theRegistry.SerialiseObjects(stream, source);
  }
}

// FUNCTION: LEGOBATMAN 0x007a45a0
i32 Unk_007a45a0() { return PCDeviceHardwareVertexProcessingPC; }

// Keeps PCVertexElementFill alive and static until its caller is in this file.
void Unk_InlineUser_007a45c0(D3DVERTEXELEMENT9 *element, u16 stream, u16 offset,
                             u8 type, u8 method, u8 usage, u8 usage_index) {
  PCVertexElementFill(element, stream, offset, type, method, usage,
                      usage_index);
  PCVertexElementFill(element + 1, stream, offset, type, method, usage,
                      usage_index);
}

// FUNCTION: LEGOBATMAN 0x007a45b0
Unk007a45b0::Unk007a45b0() : unknown_00(0), unknown_04(0) {}

// saga-pc VertexDeclarations.cpp PCVertexElementFill
// FUNCTION: LEGOBATMAN 0x007a45c0
static void PCVertexElementFill(D3DVERTEXELEMENT9 *element, u16 stream,
                                u16 offset, u8 type, u8 method, u8 usage,
                                u8 usage_index) {
  element->Stream = stream;
  element->Offset = offset;
  element->Type = type;
  element->Method = method;
  element->Usage = usage;
  element->UsageIndex = usage_index;
}

// SYNTHETIC: LEGOBATMAN 0x007a45f0 Unk007a4660Entry::Unk007a4660Entry

// FUNCTION: LEGOBATMAN 0x007a4600
Unk007a4600::Unk007a4600(const u32 &new_key, const Unk007a4600Value &new_value)
    : key(new_key), value(new_value) {}

// Keeps Unk_007a4640 alive and static until its caller is in this file.
void Unk_InlineUser_007a4640(f32 *out, const f32 *v) {
  Unk_007a4640(out, v[0], v[1], v[2], v[3]);
  Unk_007a4640(out + 4, v[4], v[5], v[6], v[7]);
}

// FUNCTION: LEGOBATMAN 0x007a4620
i32 Unk007a4620::Unk_007a4620(const Unk007a4620 &other) const {
  return key < other.key;
}

// FUNCTION: LEGOBATMAN 0x007a4630
i32 Unk007a4620::Unk_007a4630(const Unk007a4620 &other) const {
  return key > other.key;
}

// FUNCTION: LEGOBATMAN 0x007a4640
static __declspec(noinline) void Unk_007a4640(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = w;
}

// FUNCTION: LEGOBATMAN 0x007a4660
Unk007a4660Entry *Unk_007a4660(const Unk007a4660Entry *key,
                               Unk007a4660Entry *first, i32 count, u8 *found) {
  Unk007a4660Entry *last = first + count - 1;
  Unk007a4660Entry *middle;
  while (first <= last) {
    middle = first + (last - first) / 2;
    if (middle->key < key->key) {
      first = middle + 1;
    } else if (middle->key > key->key) {
      last = middle - 1;
    } else {
      *found = 1;
      return middle;
    }
  }
  *found = 0;
  return first;
}

static __forceinline void Unk007a46d0ElementSet(D3DVERTEXELEMENT9 *element,
                                                i32 stream, i32 offset,
                                                i32 type, i32 usage,
                                                i32 usage_index) {
  element->Stream = stream;
  element->Offset = offset;
  element->Type = type;
  element->Method = 0;
  element->Usage = usage;
  element->UsageIndex = usage_index;
}

// Looks a key up in the vertex declaration table.
static __forceinline Unk007a4660Entry *Unk007a46d0Find(Unk007a4660Entry key,
                                                       u8 *found) {
  return Unk_007a4660(&key, g_unk02a141b0, g_unk02a141a8, found);
}

// Returns the cached vertex declaration for a vertex format descriptor,
// building it on first use.
// FUNCTION: LEGOBATMAN 0x007a46d0
i32 FUN_007a46d0(i32 a, i32 b) {
  u32 descriptor = a;
  i32 *stride = (i32 *)b;
  u8 found = 0;
  Unk007a4660Entry key;
  key.key = descriptor;
  Unk007a4660Entry *record = Unk007a46d0Find(key, &found);
  if (!found) {
    D3DVERTEXELEMENT9 elements[24];
    i32 position;
    i32 normal;
    i32 tangent;
    i32 binormal;
    i32 diffuse;
    i32 specular;
    i32 texture_mode;
    i32 half_texture_mode;
    i32 weights;
    i32 colour2;
    i32 skinned;
    i32 instanced;
    i32 element_count;
    i32 offset;
    i32 offset1;
    NuMemCpy(record + 1, record,
             (g_unk02a141a8 - (record - g_unk02a141b0)) * sizeof(*record));
    ++g_unk02a141a8;
    if (descriptor & 0x10000000) {
      position = 2;
    } else {
      position = descriptor & 1;
    }
    if ((descriptor & 8) != 0 || (descriptor & 0x880000) != 0) {
      normal = 2;
    } else {
      normal = (descriptor >> 2) & 1;
    }
    if ((descriptor & 0x20) != 0 || (descriptor & 0x1000000) != 0) {
      tangent = 2;
    } else {
      tangent = (descriptor >> 4) & 1;
    }
    if ((descriptor & 0x80) != 0 || (descriptor & 0x2000000) != 0) {
      binormal = 2;
    } else {
      binormal = (descriptor >> 6) & 1;
    }
    diffuse = (descriptor >> 8) & 1;
    specular = (descriptor & 0x600) != 0;
    if ((descriptor >> 27) & 1) {
      texture_mode = 0;
    } else {
      texture_mode = (descriptor >> 11) & 7;
    }
    if ((descriptor >> 27) & 1) {
      half_texture_mode = (descriptor >> 11) & 7;
    } else {
      half_texture_mode = 0;
    }
    weights = (descriptor & 0x8000) ? 2 : (descriptor >> 14) & 1;
    colour2 = (descriptor & 0x20000) ? 2 : (descriptor >> 16) & 1;
    instanced = (descriptor >> 22) & 1;
    skinned = (descriptor >> 26) & 1;
    element_count = 0;
    offset = 0;
    offset1 = 0;
    switch (position) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 1, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 0);
      ++element_count;
      offset1 = 12;
      Unk007a46d0ElementSet(&elements[element_count], 2, 0, D3DDECLTYPE_FLOAT3,
                            D3DDECLUSAGE_POSITION, 1);
      ++element_count;
      break;
    }
    switch (normal) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_NORMAL, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_NORMAL, 0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (tangent) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_TANGENT, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TANGENT, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TANGENT, 0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (binormal) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_TANGENT, 1);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TANGENT, 1);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TANGENT, 1);
        ++element_count;
        offset += 4;
      }
      break;
    }
    if (diffuse) {
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0);
      ++element_count;
      offset += 4;
    }
    if (specular) {
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1);
      ++element_count;
      offset += 4;
    }
    switch (texture_mode) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      break;
    case 3:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 8;
      break;
    case 4:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 16;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT4, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 16;
      break;
    }
    switch (half_texture_mode) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_2, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 4;
      break;
    case 2:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      break;
    case 3:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_2, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 4;
      break;
    case 4:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 0);
      ++element_count;
      offset += 8;
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT16_4, D3DDECLUSAGE_TEXCOORD, 1);
      ++element_count;
      offset += 8;
      break;
    }
    switch (weights) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT2, D3DDECLUSAGE_BLENDWEIGHT, 0);
      ++element_count;
      offset += 8;
      break;
    case 2:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_BLENDWEIGHT, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_BLENDWEIGHT,
                              0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    switch (colour2) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_BLENDINDICES, 0);
      ++element_count;
      offset += 12;
      break;
    case 2:
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4, D3DDECLUSAGE_BLENDINDICES, 0);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_BLENDINDICES,
                              0);
        ++element_count;
        offset += 4;
      }
      break;
    }
    if (skinned) {
      if (PCDeviceHardwareVertexProcessingPC > 1) {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_UBYTE4N, D3DDECLUSAGE_TEXCOORD, 6);
        ++element_count;
        offset += 4;
      } else {
        Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                              D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TEXCOORD, 6);
        ++element_count;
        offset += 4;
      }
      Unk007a46d0ElementSet(&elements[element_count], 0, offset,
                            D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_TEXCOORD, 7);
      ++element_count;
      offset += 4;
    }
    switch (instanced) {
    case 1:
      Unk007a46d0ElementSet(&elements[element_count], 1, offset1,
                            D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_POSITION, 1);
      ++element_count;
      break;
    }
    Unk007a46d0ElementSet(&elements[element_count], 0xff, 0, D3DDECLTYPE_UNUSED,
                          0, 0);
    record->key = descriptor;
    NudxFw_D3DBeginCriticalSection();
    PCDeviceCreateVertexDeclaration(
        elements, (IDirect3DVertexDeclaration9 **)&record->unknown_04);
    NudxFw_D3DEndCriticalSection();
    record->unknown_08 = offset;
  }
  if (stride != NULL) {
    *stride = record->unknown_08;
  }
  return record->unknown_04;
}

// GLOBAL: LEGOBATMAN 0x02a14dc8
extern void (*APIObjPlaySfxByIdFn)(i32, nuvec_s *);

// GLOBAL: LEGOBATMAN 0x009a9234
f32 g_unk009a9234 = 0.1f; // saga: SplineMinStep

// GLOBAL: LEGOBATMAN 0x009bd9e0
const char *PcControlText[670] = {0};

// GLOBAL: LEGOBATMAN 0x02a1260c
i32 g_unk02a1260c = 0;

// GLOBAL: LEGOBATMAN 0x02a12610
i32 g_unk02a12610 = 0;

// GLOBAL: LEGOBATMAN 0x02a12614
EdSubSystemList g_unk02a12614 = {0}; // theEdSystem.subsystems

// GLOBAL: LEGOBATMAN 0x02a12620
PlaceableHelperView g_unk02a12620 = {0}; // thePlaceableHelper

// GLOBAL: LEGOBATMAN 0x02a141a8
i32 g_unk02a141a8 = 0;

// GLOBAL: LEGOBATMAN 0x02a14db0
f32 animduration_blendouttime = 0.0f;

// GLOBAL: LEGOBATMAN 0x02a14dc8
void (*APIObjPlaySfxByIdFn)(i32, nuvec_s *) = 0;

// GLOBAL: LEGOBATMAN 0x02a14e18
i32 TempSPosCount = 0;

// GLOBAL: LEGOBATMAN 0x02a14e20
NUVEC temp_pos = {0};

// GLOBAL: LEGOBATMAN 0x02a14f60
u32 TempSLoc[2] = {0};
