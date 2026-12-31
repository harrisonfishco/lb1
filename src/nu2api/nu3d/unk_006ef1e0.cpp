// nu2api/nu3d/unk_006ef1e0.cpp: part of nu3d_pc_includes.cpp, 0x006ef1e0..
// 0x006f2090. File name unproven.

#include "../../batman/pcsettings_unk.h"
#include "../nucore/common.h"
#include "../nucore/nuapi_unk.h"
#include "../nucore/nustring.h"
#include "../nucore/nustub.h"
#include "../nucore/nuthread.h"
#include "../numath/nufloat.h"
#include "../numath/nuinline_fn_unk.h"
#include "../numath/nuvec_api.h"
#include "nu3d_types.h"
#include "nudisplaylist_unk.h"
#include "nulightstate_unk.h"
#include "nurndrstat.h"
#include "pc/cd3dcore_pc_unk.h"
#include "pc/nupostfilter_pc_unk.h"
#include "pc/pc_types.h"
#include "pc/pcdevice_pc_unk.h"
#include <math.h>
#include <stdio.h>
#include <xmemory>

void NuDisplayListAddCmd87(void *state, i32);
void NuDisplayListAddCmd87b(void *state, i32);
void NuDisplayListAddCmd87c(void *state, void *);
void NuDisplayListAddCmd87d(void *state, void *);

void FUN_006e4e80(struct Unk6e4da0Tex *t, i32 w, i32 h, i32 levels, i32 usage,
                  i32 pool, i32 format); // initialises the texture

extern u8 g_unk0299556c[32]; // effect texture pool: used flags

// takes a free texture from the pool, or reports and yields 0

#include "../numath/nuvec4.h"

#include "nugscn_unk.h"
#include "pc/devicestatecache_unk.h"

extern struct nugscn_s *PCRegisteredNativeScenes[100];

struct Unk006f0b80Item {
  char pad0[0x74];
  i32 f74;
  i32 f78;
  i32 f7c;
};
struct Unk006f0b80Obj {
  char pad0[4];
  u32 count;
  Unk006f0b80Item **items;
};
// Table counts and pointers of the scene being uploaded, cleared as one block.
struct SceneVideoResources {
  u16 vertex_buffer_count;
  void **vertex_buffers; // 0x04
  u16 index_buffer_count;
  void **index_buffers; // 0x0c
  u16 texture_count;
  void **textures; // 0x14
};
SceneVideoResources SceneVideoResourcesPC = {0};

void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);
extern i32 g_unk029d0040;
extern i32 g_unk029dbd54;
struct Unk029dbd34;
extern Unk029dbd34 **g_unk029dbd34;
extern void *g_unk029d006c;
struct InitMtl;
extern u8 g_unk029dbc13;
extern i32 g_unk029dbd38;

struct NULGTVERTEX {
  f32 x, y, z;
  u32 colour;
  f32 u, v;
};
union NUPRIM_SBP {
  NULGTVERTEX *vertex_ptr;
  u32 addr;
  void *void_ptr;
};
extern f32 NuPrimXScale;
extern f32 NuPrimYScale;
extern f32 NuPrimXBias;
extern f32 NuPrimYBias;

// 0x006ef1e0 to 0x006ef7d0 are here, not with their neighbours in
// nurndrstat_android_unk.cpp: they share the two statics above with the
// functions below (one unit in the original).
void NuPrimFlushCount(void) {
  *g_unk029dbd3c = g_unk029dbd38;
  g_unk029dbd54 += g_unk029dbd38;
  g_unk029dbd38 = 0;
}

void NuPrimFlushCount2(void) {
  *g_unk029dbd3c = g_unk029dbd38;
  g_unk029dbd54 += g_unk029dbd38;
  g_unk029dbd38 = 0;
}

// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z) {
  (*(NUPRIM_SBP **)&g_unk029dbd34)->vertex_ptr->x =
      NuPrimXScale * x + NuPrimXBias;
  (*(NUPRIM_SBP **)&g_unk029dbd34)->vertex_ptr->y =
      NuPrimYScale * y + NuPrimYBias;
  (*(NUPRIM_SBP **)&g_unk029dbd34)->vertex_ptr->z = z;
  (*(NUPRIM_SBP **)&g_unk029dbd34)->addr += sizeof(NULGTVERTEX);
  g_unk029dbd38++;

  if (g_unk009a0a2c == 0x10 && (g_unk029dbd38 & 1) == 0) {
    /* Expand the two sprite corners just written into two triangles. */
    NULGTVERTEX *next = (*(NUPRIM_SBP **)&g_unk029dbd34)->vertex_ptr;
    (*(NUPRIM_SBP **)&g_unk029dbd34)->void_ptr = next + 4;
    g_unk029dbd38 += 4;
    next[0] = next[-1];
    next[1] = next[-1];
    next[2].x = next[-2].x;
    next[2].y = next[-1].y;
    next[2].z = next[-1].z;
    next[2].colour = next[-1].colour;
    next[2].u = next[-2].u;
    next[2].v = next[-1].v;
    next[-1].x = next[0].x;
    next[-1].y = next[-2].y;
    next[-1].z = next[-2].z;
    next[-1].colour = next[-2].colour;
    next[-1].u = next[0].u;
    next[-1].v = next[-2].v;
    next[3] = next[-2];
  }
}

extern u32 g_unk029dbd4c;
extern void *g_unk029d006c;

extern u32 g_unk009a0a78;
extern u32 g_unk029dbd50;

void NuRndrRoundDownTo24(void) {
  u32 q = g_unk009a0a78 / 24;
  g_unk029dbd50 = q;
  g_unk029dbd4c = q * 24;
}

struct Unk_VtObj;
i32 FUN_00531500(Unk_VtObj *o);
extern i32 g_unk029d0040;

extern i32 g_unk029dbd40;
extern i32 g_unk00b0aab8[16];

void FUN_006ef3a0(i32 mode) {
  g_unk00b0aab8[g_unk029dbd40] = mode;
  switch (mode) {
  case 0:
    NuPrimXScale = 0.003125f;
    NuPrimYScale = -0.008928571827709675f;
    NuPrimXBias = -1.0f;
    NuPrimYBias = 1.0f;
    break;
  case 1:
    NuPrimYScale = NuPrimXScale = 1.0f;
    NuPrimYBias = NuPrimXBias = 0.0f;
    break;
  case 2:
    NuPrimXScale = 2.0f;
    NuPrimYScale = -2.0f;
    NuPrimXBias = -1.0f;
    NuPrimYBias = 1.0f;
    break;
  }
}

void NuRndrReleaseVertexBuffer(void) {
  if (g_unk029d0040 != 0) {
    NudxFw_D3DBeginCriticalSection();
    FUN_00531500((Unk_VtObj *)g_unk029d006c);
    NudxFw_D3DEndCriticalSection();
    g_unk029d0040 = 0;
  }
  PCDeviceReleaseTexture(&g_unk029d006c);
}

void FUN_006ef460(void) {
  PCDeviceCreateVertexBuffer(g_unk029dbd4c, 0x208, 0, 0, &g_unk029d006c);
}

extern u8 NuPortalVisibilityBits[];

extern "C" void Initialise_PS(void *state) {
  *(u8 **)((u8 *)state + 0x13c) = NuPortalVisibilityBits;
}

struct PFR_ROOM {
  i16 *indices;
  char pad4[8];
  i16 count;
};
struct PFR_INST {
  char pad0[0x44];
  u32 flags;
  char pad48[8];
};
struct PFR_SCN {
  char pad0[0x20];
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};
extern u8 NuPortalVisibilityBits[632];

void PortalFlagRoomVisible(PFR_ROOM *room, PFR_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    for (i = 0; i < room->count; ++i) {
      i32 index = room->indices[i];
      NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
    }
  } else {
    for (i = 0; i < room->count; ++i) {
      scene->instances[room->indices[i]].flags |= 4;
    }
  }
}

struct SAIV_SCN {
  char pad0[0x1c];
  i32 num_instances;
  PFR_INST *instances;
  char pad24[0xec];
  void *display_list;
};
void SetAllInstancesVisible(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 255, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags |= 4;
    }
  }
}

void SetAllInstancesHidden(SAIV_SCN *scene) {
  i32 i;
  if (scene->display_list != NULL) {
    memset(NuPortalVisibilityBits, 0, 0x271);
  } else {
    for (i = 0; i < scene->num_instances; ++i) {
      scene->instances[i].flags &= ~4U;
    }
  }
}

struct NUMTL_PS {
  char pad0[0x54];
  f32 diffuse_r, diffuse_g, diffuse_b;
  char pad60[0x74 - 0x60];
  i16 texture_id;
  char pad76[0xb4 - 0x76];
  char shader[4];
  i32 diffuse_map_id0;
  char padbc[0xc8 - 0xbc];
  u32 diffuse_colour0;
  char padcc[0x15c - 0xcc];
  u8 texture_unit_count;
  char pad15d[0x1f0 - 0x15d];
  u32 vertex_format;
};
void NuShaderMtlDescInit(char *shader);
typedef struct nuplane_s NUPLANE;
struct NUPORTALSPHERE {
  char pad0[0x10];
};
typedef struct NUGSCNROOM_s { // size 0x18
  i16 *instance_indices;      // 0x00
  NUPLANE *planes;            // 0x04
  i16 *portal_indices;        // 0x08
  i16 instance_count;         // 0x0c
} NUGSCNROOM;
typedef struct NUPORTAL_FRUSTUM {
  f32 transposed_planes[32]; // 0x00
  NUPLANE *planes;           // 0x80
  char pad84[0x9c - 0x84];
  i16 plane_count; // 0x9c
} NUPORTAL_FRUSTUM;
struct PortalBox {
  f32 center[4];
  f32 extent[4];
};
struct PortalDisplayList {
  char pad0[0x48];
  u8 *visibility_flags; // 0x48
  char pad4c[0x74 - 0x4c];
  u32 render_flags; // 0x74
  char pad78[0x88 - 0x78];
  u8 *portal_visibility_overrides; // 0x88
};
struct PortalScene {
  char pad0[0xf8];
  NUPORTALSPHERE *portal_spheres; // 0xf8
  PortalBox *portal_boxes;        // 0xfc
  char pad100[0x110 - 0x100];
  PortalDisplayList *display_list; // 0x110
};
struct Unk718b50Obj;
i32 FUN_00718b50(f32 *center, f32 *extent, Unk718b50Obj *frustum);
i32 clipTestSphere(NUPORTALSPHERE *sphere, NUPORTAL_FRUSTUM *frustum);
i32 clipTestBox(NUVEC *minimum, NUVEC *maximum, NUPLANE *planes,
                i32 plane_count);

// from saga-pc nu2api/nu3d_pc_includes.cpp
void FUN_006ef5b0(PortalScene *scene, NUGSCNROOM *room,
                  NUPORTAL_FRUSTUM *frustum) {
  PortalDisplayList *display = scene->display_list;
  i16 i;
  if (display != NULL && (display->render_flags & 0x4000) != 0) {
    for (i = 0; i < room->instance_count; ++i) {
      u32 index = (u32)(i32)room->instance_indices[i];
      if (((NuPortalVisibilityBits[index >> 3] >> (index & 7)) & 1) == 0) {
        if (((scene->display_list->portal_visibility_overrides[index >> 3] >>
              (index & 7)) &
             1) != 0) {
          NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
        } else if ((scene->display_list->visibility_flags[index] & 1) != 0) {
          if ((scene->display_list->visibility_flags[index] & 8) != 0) {
            NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
          } else if (FUN_00718b50(scene->portal_boxes[index].center,
                                  scene->portal_boxes[index].extent,
                                  (Unk718b50Obj *)frustum) != 0) {
            NuPortalVisibilityBits[index >> 3] |= (u8)(1 << (index & 7));
          }
        }
      }
    }
  } else {
    for (i = 0; i < room->instance_count; ++i) {
      u32 index = (u32)(i32)room->instance_indices[i];
      u32 byte_index = index >> 3;
      u32 bit = index & 7;
      u8 bits = NuPortalVisibilityBits[byte_index];
      if (((bits >> bit) & 1) != 0) {
        continue;
      }
      display = scene->display_list;
      if (((display->portal_visibility_overrides[byte_index] >> bit) & 1) !=
          0) {
        NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
        continue;
      }
      if ((display->visibility_flags[index] & 8) != 0) {
        NuPortalVisibilityBits[byte_index] = bits | (u8)(1 << bit);
        continue;
      }
      switch (clipTestSphere(&scene->portal_spheres[index], frustum)) {
      case 1:
        NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
        break;
      case 2:
        if (clipTestBox((NUVEC *)scene->portal_boxes[index].center,
                        (NUVEC *)scene->portal_boxes[index].extent,
                        frustum->planes, frustum->plane_count) != 0) {
          NuPortalVisibilityBits[byte_index] |= (u8)(1 << bit);
        }
        break;
      }
    }
  }
}

void NuMtlCreatePS(NUMTL_PS *mtl, i32 is_3d) {
  NuShaderMtlDescInit(mtl->shader);
  if (mtl->texture_id > 0) {
    mtl->diffuse_map_id0 = mtl->texture_id;
    if (mtl->texture_unit_count <= 0) {
      mtl->texture_unit_count = 1;
    }
    if ((mtl->vertex_format & 0x3800) <= 0) {
      mtl->vertex_format = (mtl->vertex_format & 0xffffcfff) | 0x800;
    }
  } else {
    u32 colour = static_cast<u8>(mtl->diffuse_b * 255.0) | 0xffffff00;
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_g * 255.0);
    colour = (colour << 8) | static_cast<u8>(mtl->diffuse_r * 255.0);
    mtl->diffuse_colour0 = colour;
  }
  if (is_3d == 0) {
    mtl->vertex_format |= 0x40000;
  }
}

#include "pc/numtl_pc_unk.cpp"

i32 NuInitItemLinks(Unk006f0b80Obj *obj, u32 *unused0, u32 unused1,
                    char *unused2) {
  u32 i;
  for (i = 0; i != obj->count; ++i) {
    obj->items[i]->f7c = ((i32 *)SceneVideoResourcesPC.textures)[i];
    obj->items[i]->f74 = 0;
    obj->items[i]->f78 = 0;
  }
  return 1;
}

struct Unk006f0ca0Item {
  u8 type;
  void *next;
  char pad8[8];
};
struct Unk006f0ca0PacketB0 {
  i32 kind;
  i32 texture_id;
  i32 extra_texture_ids[3];
};
struct Unk006f0ca0PacketAE {
  i32 texture_ids[3];
};
struct Unk006f0ca0Arr {
  i32 pad0;
  i32 count;
  Unk006f0ca0Item *items;
};
struct Unk006f0ca0Obj {
  char pad0[0x110];
  Unk006f0ca0Arr *arr;
};
int FUN_00731900(struct Unk00731900List *list, int tid);

int FUN_00731710(struct Unk00731710Scene *scene, int id);

void FUN_006f0bd0(Unk006f0ca0Obj *scene) {
  i32 i;
  i32 j;
  if (scene->arr == 0) {
    return;
  }
  for (i = 0; i < scene->arr->count; ++i) {
    if (scene->arr->items[i].type == 0xb0) {
      Unk006f0ca0PacketB0 *packet =
          (Unk006f0ca0PacketB0 *)scene->arr->items[i].next;
      if (packet->kind == 2 || packet->kind == 4) {
        for (j = 0; j < 3; ++j) {
          packet->extra_texture_ids[j] = ((i32 (*)(void *, i32))FUN_00731710)(
              scene, packet->extra_texture_ids[j]);
        }
      }
      packet->texture_id =
          ((i32 (*)(void *, i32))FUN_00731710)(scene, packet->texture_id);
    } else if (scene->arr->items[i].type == 0xae ||
               scene->arr->items[i].type == 0xaf) {
      Unk006f0ca0PacketAE *packet =
          (Unk006f0ca0PacketAE *)scene->arr->items[i].next;
      if (packet != 0) {
        for (j = 0; j < 3; ++j) {
          packet->texture_ids[j] = ((i32 (*)(void *, i32))FUN_00731710)(
              scene, packet->texture_ids[j]);
        }
      }
    }
  }
}

void Unk_006f0ca0(Unk006f0ca0Obj *scene) {
  i32 i;
  i32 j;
  if (scene->arr == 0) {
    return;
  }
  for (i = 0; i < scene->arr->count; ++i) {
    if (scene->arr->items[i].type == 0xb0) {
      Unk006f0ca0PacketB0 *packet =
          (Unk006f0ca0PacketB0 *)scene->arr->items[i].next;
      if (packet->kind == 2 || packet->kind == 4) {
        for (j = 0; j < 3; ++j) {
          packet->extra_texture_ids[j] = ((i32 (*)(void *, i32))FUN_00731900)(
              scene, packet->extra_texture_ids[j]);
        }
      }
      packet->texture_id =
          ((i32 (*)(void *, i32))FUN_00731900)(scene, packet->texture_id);
    } else if (scene->arr->items[i].type == 0xae ||
               scene->arr->items[i].type == 0xaf) {
      Unk006f0ca0PacketAE *packet =
          (Unk006f0ca0PacketAE *)scene->arr->items[i].next;
      if (packet != 0) {
        for (j = 0; j < 3; ++j) {
          packet->texture_ids[j] = ((i32 (*)(void *, i32))FUN_00731900)(
              scene, packet->texture_ids[j]);
        }
      }
    }
  }
}

struct Unk006f0d70Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  u32 padg1c;
  void **index_buffer;
  void **vertex_buffer;
  u32 vertex_format;
  u32 *remap;
  void *dynamic_buffer;
};
struct Unk006f0d70Stream {
  char pad0[8];
  void *vertex_buffer;
};
struct Unk006f0d70Native {
  u16 vertex_buffer_count;
  char pad2[2];
  void **vertex_buffers;
  u16 index_buffer_count;
  char pad6[2];
  void **index_buffers;
  Unk006f0d70Geom **geometries;
  u32 geometry_count;
  Unk006f0d70Stream **streams;
  u32 stream_count;
};
struct Unk006f0d70Scene {
  char pad0[0xc];
  void **materials;
  i32 material_count;
  char pad10[0x58];
  i32 max_portals;
  char pad70[0x160];
  Unk006f0d70Native *native;
};
struct Unk6f0f20Arg;
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);

void NuMtlUpdate(numtl_s *mtl);
void NuPortalMaxDepth(nugscn_s *scene, i32 depth);

void FUN_006f0d70(Unk006f0d70Scene *scene) {
  Unk006f0d70Native *native = scene->native;
  u8 dynamic = 0;
  for (u32 i = 0; i != native->geometry_count; ++i) {
    Unk006f0d70Geom *geometry = native->geometries[i];
    geometry->index_buffer =
        (void **)
            SceneVideoResourcesPC.index_buffers[(u32)geometry->index_buffer];
    geometry->vertex_buffer =
        (void **)
            SceneVideoResourcesPC.vertex_buffers[(u32)geometry->vertex_buffer];
    if (geometry->vertex_format != 0 &&
        (geometry->vertex_format & 0xf000) != 0) {
      for (u32 k = 0; k != (geometry->vertex_format & 0xfff); ++k) {
        u32 *slot = &geometry->remap[k];
        if (*slot != 0xffffffff) {
          *slot = (u32)SceneVideoResourcesPC.vertex_buffers[*slot];
        } else {
          *slot = 0;
        }
      }
    } else if (geometry->vertex_format != 0) {
      dynamic = 1;
      NudxFw_D3DBeginCriticalSection();
      PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                     geometry->vertex_count,
                                 0x208, 0, 0, &geometry->dynamic_buffer);
      NudxFw_D3DEndCriticalSection();
    }
  }
  if (dynamic != 0) {
    i32 r = 0;
    do {
      if (((Unk6f0f20Arg **)PCRegisteredNativeScenes)[r] == 0) {
        ((Unk6f0f20Arg **)PCRegisteredNativeScenes)[r] = (Unk6f0f20Arg *)scene;
        break;
      }
      ++r;
    } while (r != 100);
  }
  for (u32 i = 0; i != (native->stream_count & ~0x80u); ++i) {
    Unk006f0d70Stream *stream = native->streams[i];
    stream->vertex_buffer =
        SceneVideoResourcesPC.vertex_buffers[(u32)stream->vertex_buffer];
  }
  native->vertex_buffer_count = SceneVideoResourcesPC.vertex_buffer_count;
  native->index_buffer_count = SceneVideoResourcesPC.index_buffer_count;
  memcpy(native->vertex_buffers, SceneVideoResourcesPC.vertex_buffers,
         SceneVideoResourcesPC.vertex_buffer_count * 4);
  memcpy(native->index_buffers, SceneVideoResourcesPC.index_buffers,
         SceneVideoResourcesPC.index_buffer_count * 4);
  for (i32 m = 0; m < scene->material_count; ++m) {
    NuMtlUpdate((numtl_s *)scene->materials[m]);
  }
  NuPortalMaxDepth((nugscn_s *)scene, scene->max_portals);
}

struct Unk6f0f20Sub {
  u16 count0;
  u8 pad2[2];
  void **tex0;
  u16 count1;
  u8 pad6[2];
  void **tex1;
  struct Unk6f0f20Item **items;
  u32 item_count;
};
struct Unk6f0f20Cnt {
  i32 a;
  i32 b;
};
struct Unk6f0f20Item {
  u8 pad0[0x28];
  u32 flags;
  u8 pad2c[4];
  struct Unk6f0f20Com {
    struct Vt {
      void *p0, *p1;
      u32(__stdcall *Release)(Unk6f0f20Com *);
    } *vtbl;
  } *com;
};
struct Unk6f0f20Arg {
  u8 pad0[4];
  i32 count;
  u8 **textures;
  u8 **p0c;
  i32 count10;
  u8 pad14[0x1d0 - 0x14];
  Unk6f0f20Sub *sub;
};
extern void NudxFw_D3DBeginCriticalSection(void);
extern void NudxFw_D3DEndCriticalSection(void);
char *Unk_00693080(u32 index);

void FUN_006f0f20(Unk6f0f20Arg *arg) {
  Unk6f0f20Sub *sub = arg->sub;
  u32 i;
  for (i = 0; i != sub->count0; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(&sub->tex0[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != sub->count1; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture(&sub->tex1[i]);
    NudxFw_D3DEndCriticalSection();
  }
  for (i = 0; i != (u32)arg->count; i++) {
    NudxFw_D3DBeginCriticalSection();
    PCDeviceReleaseTexture((void **)(arg->textures[i] + 0x7c));
    NudxFw_D3DEndCriticalSection();
  }
  u32 j;
  bool any = false;
  for (j = 0; j != sub->item_count; j++) {
    Unk6f0f20Item *it = sub->items[j];
    if (it->flags != 0 && (it->flags & 0xf000) == 0) {
      any = true;
      NudxFw_D3DBeginCriticalSection();
      it->com->vtbl->Release(it->com);
      NudxFw_D3DEndCriticalSection();
    }
  }
  if (any) {
    for (i32 k = 0; k != 100; k++) {
      if (((Unk6f0f20Arg **)PCRegisteredNativeScenes)[k] == arg) {
        ((Unk6f0f20Arg **)PCRegisteredNativeScenes)[k] = 0;
        break;
      }
    }
  }
  char *base = (char *)*arg->p0c;
  for (i32 n = 0; n < arg->count10; n++) {
    u16 *q = (u16 *)(base + 0x1f4 + n * 0x2c4);
    for (i32 m = 2; m != 0; m--) {
      u16 v = *q;
      if ((i16)v > 0) {
        Unk6f0f20Cnt *c = (Unk6f0f20Cnt *)Unk_00693080((i16)v);
        c->b--;
      }
      q++;
    }
  }
}

void Unk_006f1080(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCRebaseNativeScene(NUGSCN *scene, u32 delta) {
  VARIPTR old_scene;
  i32 i;
  old_scene.void_ptr = scene;
  old_scene.addr -= delta;
  for (i = 0; i != 100; ++i) {
    if (PCRegisteredNativeScenes[i] == old_scene.void_ptr) {
      PCRegisteredNativeScenes[i] = scene;
      return;
    }
  }
}

f32 NuPow(f32, f32);

struct Unk006f10c0Vtbl;
struct Unk006f10c0Buf {
  Unk006f10c0Vtbl *vt;
};
struct Unk006f10c0Vtbl {
  void *s0;
  void *s1;
  void(__stdcall *release)(Unk006f10c0Buf *);
};
struct Unk006f10c0Geom {
  char pad0[8];
  u16 vertex_count;
  char pad1[0x0e];
  u32 vertex_stride;
  char pad2[0x0c];
  u32 vertex_format;
  char pad3[4];
  Unk006f10c0Buf *buf;
};
struct Unk006f10c0Native {
  char pad0[0x10];
  Unk006f10c0Geom **geometries;
  u32 geometry_count;
};
struct Unk006f10c0Scene {
  char pad0[0x1d0];
  Unk006f10c0Native *native_scene;
};
void NudxFw_D3DBeginCriticalSection(void);
void NudxFw_D3DEndCriticalSection(void);

void NuGScnReleaseDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10c0Scene *scene = (Unk006f10c0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10c0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10c0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          NudxFw_D3DBeginCriticalSection();
          geometry->buf->vt->release(geometry->buf);
          NudxFw_D3DEndCriticalSection();
        }
      }
    }
  }
}

void NuGScnRestoreDynamicBuffers(void) {
  i32 i;
  u32 j;
  for (i = 0; i != 100; ++i) {
    Unk006f10c0Scene *scene = (Unk006f10c0Scene *)PCRegisteredNativeScenes[i];
    if (scene != 0) {
      Unk006f10c0Native *native = scene->native_scene;
      for (j = 0; j != native->geometry_count; ++j) {
        Unk006f10c0Geom *geometry = native->geometries[j];
        if (geometry->vertex_format != 0 &&
            (geometry->vertex_format & 0xf000) == 0) {
          NudxFw_D3DBeginCriticalSection();
          PCDeviceCreateVertexBuffer(geometry->vertex_stride *
                                         geometry->vertex_count,
                                     0x208, 0, 0, (void **)&geometry->buf);
          NudxFw_D3DEndCriticalSection();
        }
      }
    }
  }
}

void Unk_006f11b0(void) {}

void Unk_006f11c0(void) {}

void Unk_006f11d0(void) {}

void Unk_006f11e0(void) {}

void Unk_006f11f0(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCSetGammaRamp(f32 gamma) {
  u16 ramp[3][256];
  for (i32 i = 0; i < 256; ++i) {
    i32 value = i * gamma * 255.0;
    i32 entry = 0;
    if (value > 0x7fff) {
      value -= 0x7fff;
      entry = 1;
      if (value > 0x7fff) {
        value = 0x7fff;
      }
    }
    entry = entry * -0x8000 | value;
    ramp[0][i] = entry;
    ramp[1][i] = entry;
    ramp[2][i] = entry;
  }
  PCDeviceSetGammaRamp(ramp);
}

void Unk_006f12b0(void) {}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCApplyGammaTable(u8 *colour, const u8 *table, i32 offset) {
  i32 r;
  i32 g;
  i32 b;
  if (colour[0] == 0 && colour[1] == 0 && colour[2] == 0) {
    b = g = r = table[0];
  } else {
    r = table[colour[0]] + offset;
    g = table[colour[1]] + offset;
    b = table[colour[2]] + offset;
  }
  if (r > 255) {
    r = 255;
  }
  if (g > 255) {
    g = 255;
  }
  if (b > 255) {
    b = 255;
  }
  if (r < 0) {
    r = 0;
  }
  if (g < 0) {
    g = 0;
  }
  if (b < 0) {
    b = 0;
  }
  colour[0] = r;
  colour[1] = g;
  colour[2] = b;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void PCBuildGammaTable(f32 exponent, f32 scale, u8 *table) {
  f32 factor = scale * 255.0f / NuPow(255.0f, exponent);
  for (i32 i = 0; i < 256; i++) {
    f32 value = NuPow(i, exponent) * factor;
    if (value > 255.0f) {
      value = 255.0f;
    }
    table[i] = value;
  }
}

#include "nuspecial.h"

#include <stddef.h>

#include "../numath/numtx.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
typedef struct DWA_WEIGHT_BLOCK { // size 0x208
  u32 unknown_00[2];              // 0x000
  f32 values[128];                // 0x008
} DWA_WEIGHT_BLOCK;

#include "nuhgobj_unk.h"

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h

i32 NuHGobjRndrMtxDwa(NUHGOBJ_EVAL *, struct numtx_s *, i32, i16 *,
                      struct numtx_s *, DWA_WEIGHT_BLOCK **, i32);

void NuHGobjEval(NUHGOBJ_EVAL *, i32, void *, numtx_s *);

#include <string.h>

// TCS layout, from saga-pc externals.h
typedef struct D3DXVECTOR3 D3DXVECTOR3;

// TCS layout, from saga-pc externals.h
typedef struct D3DXMATRIX D3DXMATRIX;

void NuMtxInv(numtx_s *m, numtx_s *m0);

extern "C" D3DXMATRIX *__stdcall D3DXMatrixLookAtLH(D3DXMATRIX *,
                                                    const D3DXVECTOR3 *,
                                                    const D3DXVECTOR3 *,
                                                    const D3DXVECTOR3 *);

void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);

void NuMtxGetTranslation(numtx_s *m, nuvec_s *t);

extern void (**CurrentItemTable)(void *);
void NuDisplayListExecute(struct nudisplaylistitem_s *item, void (**)(void *));

void FUN_006eb890(void);
void FUN_007329f0(int a, int b);
i32 NuThreadCreateCriticalSection(void);
struct UnkAnimSceneList;
extern UnkAnimSceneList PCDisplaySceneList;
struct NUDISPLAYSORTNODE;
extern int g_unk029f35f8;
struct DynItem7329f0;
extern int g_unk029dbac4;
struct Unk006f16a0Cursor;
struct DLVertexGroupCursor;
extern DLVertexGroupCursor *NuDisplayListStreamCursor;
extern int g_unk029ed87c;
extern int g_unk029f35f4;
extern char g_unk00b04ffc[];

void FUN_006f1410(int a, int b) {
  FUN_006eb890();
  (*(i32 *)&PCDisplaySceneList) = 0;
  PCDisplaySceneList.default_sort_flags = 0;
  PCDisplaySceneList.sort_list = 0;
  g_unk029f35f8 = 0;
  (*(void **)&PCDisplaySceneList.particles.first) =
      PCDisplaySceneList.particle_state;
  FUN_007329f0(a, b);
  PCDisplaySceneList.dynamic_scene.render_flags |= 0x10;
  PCDisplaySceneList.dynamic_scene.unknown_7c = 0;
  (*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor) =
      (Unk006f16a0Cursor *)g_unk00b04ffc;
  g_unk029ed87c = g_unk029dbac4;
  FUN_00733f00();
  FUN_00721680();
  g_unk029f35f4 = NuThreadCreateCriticalSection();
}

void NuDisplayListDrawItems(void *items) {
  NuDisplayListExecute((struct nudisplaylistitem_s *)items, CurrentItemTable);
}

struct Unk006f14b0SortPri {
  u32 f0;
  void *items;
  char pad8[0x1c];
};

struct Unk006f14b0List {
  char pad0[0x60];
  i32 sort_count;
  Unk006f14b0SortPri *sort_pris;
};

void NuDisplayListDrawSortPris(Unk006f14b0List *display) {
  for (i32 i = 0; i < display->sort_count; ++i) {
    NuDisplayListExecute(
        (struct nudisplaylistitem_s *)display->sort_pris[i].items,
        CurrentItemTable);
  }
}

struct Unk006f14f0Data {
  i32 type;
  i32 lightmap;
  i32 id0;
  i32 id1;
  i32 id2;
  f32 uv[4];
};
struct Unk006f14f0Cmd {
  u8 op;
  char pad1[3];
  Unk006f14f0Data *data;
};

i32 _DisplayListDebugPS(Unk006f14f0Cmd *cmd, char *out) {
  if (cmd->op == 0xb0) {
    Unk006f14f0Data *data = cmd->data;
    if (data->type == 1 || data->type == 3) {
      sprintf(out, "LIGHTMAP (%d - %.2f %.2f %.2f %.2f) ", data->lightmap,
              data->uv[0], data->uv[1], data->uv[2], data->uv[3]);
    } else if (data->type == 2 || data->type == 4) {
      sprintf(out, "LIGHTMAP (%d %d %d - %.2f %.2f %.2f %.2f) ", data->id0,
              data->id1, data->id2, data->uv[0], data->uv[1], data->uv[2],
              data->uv[3]);
      return 0;
    } else {
      sprintf(out, "LIGHTMAP (unknown ) ");
      return 0;
    }
  }
  return 0;
}

void NuDisplayListAddCmd87(void *state, i32) {
  PcDlItem *item = (PcDlItem *)state;
  item->type = 0x87;
  PcItemSetNext(item, NULL);
  PcItemSetSkip(item);
}

void NuDisplayListAddCmd87b(void *state, i32) {
  PcDlItem *item = (PcDlItem *)state;
  item->type = 0x87;
  PcItemSetNext(item, NULL);
  PcItemSetSkip(item);
}

void NuDisplayListAddMaterialState(void *state, u32 value) {
  PcItemInit((PcDlItem *)state, 0x80, 3, (void *)value);
}

struct NuDisplaySceneEntry {
  u8 cmd;
  u8 pad[15];
};

struct NuDisplayScene {
  u32 pad0;
  i32 count;                // 0x04
  NuDisplaySceneEntry *ent; // 0x08
};

struct Unk006f16a0Item {
  u8 pad0[0x14];
  Unk006f16a0Cmd *first; // 0x14
  u8 *tail_next;         // 0x18
  u8 pad1[0x24 - 0x1c];
  u8 *start; // 0x24
};

void NuDisplayListAddCmd87c(void *state, void *) {
  PcDlItem *item = (PcDlItem *)state;
  item->type = 0x87;
  PcItemSetNext(item, NULL);
  PcItemSetSkip(item);
}

void NuDisplayListAddCmd87d(void *state, void *) {
  PcDlItem *item = (PcDlItem *)state;
  item->type = 0x87;
  PcItemSetNext(item, NULL);
  PcItemSetSkip(item);
}

void Unk_006f1610(void) {}

Unk006f16a0Cursor *NuDisplayListLinkItem(Unk006f1620List *list, u8 type,
                                         void *target) {
  Unk006f16a0Cursor *cursor;
  (*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor)->p +
              0xf) &
             ~0xfU);
  cursor = (*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor);
  list->mtl_last->next = cursor->p;
  cursor->p[0] = type;
  cursor->p[1] = 3;
  if (target != 0) {
    *(void **)(cursor->p + 4) = target;
  } else {
    *(u8 **)(cursor->p + 4) = cursor->p + 0x20;
  }
  cursor->p[0x10] = 0x8d;
  cursor->p[0x11] = 1;
  *(u8 **)(cursor->p + 0x14) = list->dynamic_geometry + 0x10;
  list->mtl_last = (Unk006f16a0Cmd *)(cursor->p + 0x10);
  cursor->p += 0x20;
  return target != 0 ? 0 : cursor;
}

void NuDisplayListLinkItems(Unk006f16a0Item *item, i32 count) {
  (*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor)->p =
      (u8 *)(((u32)(*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor)->p +
              15) &
             ~15);
  Unk006f16a0Cursor *c = (*(Unk006f16a0Cursor **)&NuDisplayListStreamCursor);
  item->first->next = c->p;
  item->start = c->p;
  c->p += count << 4;
  c->p[0] = 0x8d;
  c->p[1] = 1;
  *(u8 **)(c->p + 4) = item->tail_next + 0x10;
  item->first = (Unk006f16a0Cmd *)c->p;
  c->p += 0x10;
}

struct DLVec {
  f32 x, y, z;
};
NUMTX *NuCameraGetScissorMtx(void);
NUMTX *NuCameraGetViewportMtx(void);
void NuMtxSetScale(numtx_s *m, nuvec_s *s);
void NuMtxSetTranslation(numtx_s *m, nuvec_s *v);
extern RPV_PREFIX RenderPostViewportPrefix;
extern DLMtx g_unk029dd348;
extern DLMtx g_unk029dd388;

void *DisplayListCreateGeomTransformPS(DLVari *buffer, DLMtx *matrix,
                                       void *material, void *geometry,
                                       void *existing) {
  DLVec translation;
  DLVec scale;
  DLMtx *result;
  NuCameraGetScissorMtx();
  ((DLMtx * (*)()) NuCameraGetViewportMtx)();
  scale.z = 1.0f;
  translation.z = translation.y = translation.x = 0.0f;
  scale.x = RenderPostViewportPrefix.projection_adjust.x_scale;
  scale.y = RenderPostViewportPrefix.projection_adjust.y_scale;
  NuMtxSetScale((numtx_s *)&g_unk029dd388, (nuvec_s *)&scale);
  translation.x = RenderPostViewportPrefix.projection_adjust.x_offset;
  translation.y = RenderPostViewportPrefix.projection_adjust.y_offset;
  NuMtxSetTranslation((numtx_s *)&g_unk029dd348, (nuvec_s *)&translation);
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  PCSpecialTransposeMatrix((NUMTX *)result, (NUMTX *)matrix);
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  return result;
}

union SkinCursor {
  u32 addr;
  i32 *i32_ptr;
  NUMTX *mtx_ptr;
};
struct SkinGeometry { // 0x38
  u8 pad0[8];
  u16 vertex_stride;            // 0x08
  u8 joint_indices[0x14 - 0xa]; // 0x0a
  u32 base_vertex;              // 0x14
  u32 vertex_count;             // 0x18
  u8 pad1c[0x24 - 0x1c];
  void *vertex_buffer;  // 0x24
  u32 morph_count;      // 0x28
  NUVEC **morph_deltas; // 0x2c
  u8 pad30[4];
  u8 *dynamic_vertices; // 0x34
};
struct SkinWeights {
  u8 pad0[8];
  f32 weights[1]; // 0x08
};
struct Unk_VtObj2;
void FUN_005314d0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
struct Unk_VtObj;
i32 FUN_00531500(Unk_VtObj *o);
void NuMemCpy(void *destination, const void *source, u32 count);

float NuVecMagSqr(nuvec_s *v);
void NuMtxTranspose(numtx_s *, numtx_s *);
void FUN_007306e0(f32 *m, nuvec_s *dir);

DLMtx *FUN_006f1780(DLVari *buffer, DLMtx *matrix, DLVec *vec, i32 *flag) {
  DLVec dir;
  DLMtx *result;
  f64 sum;
  buffer->p = (DLMtx *)(((u32)buffer->p + 3) & ~3u);
  result = buffer->p;
  *result = *matrix;
  sum = NuVecMagSqr((nuvec_s *)((u8 *)buffer->p + 0x10));
  sum = NuVecMagSqr((nuvec_s *)buffer->p) + sum;
  sum = NuVecMagSqr((nuvec_s *)((u8 *)buffer->p + 0x20)) + sum;
  f32 radius = NuFsqrt((f32)(sum * 0.3333333432674408));
  buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
  *(f32 *)buffer->p = radius;
  buffer->p = (DLMtx *)((u8 *)buffer->p + 4);
  if (*flag == 0) {
    dir.x = dir.y = dir.z = 0.0f;
    NuMtxTranspose((numtx_s *)buffer->p,
                   (numtx_s *)((DLMtx * (*)()) NuCameraGetViewportMtx)());
    ((f32 *)buffer->p)[3] = ((f32 *)buffer->p)[7] = ((f32 *)buffer->p)[0xb] =
        0.0f;
    buffer->p = (DLMtx *)((u8 *)buffer->p + 0x40);
    return result;
  }
  DLMtx *next = buffer->p;
  dir.x = ((f32 *)matrix)[4];
  dir.y = ((f32 *)matrix)[5];
  dir.z = ((f32 *)matrix)[6];
  buffer->p = (DLMtx *)((u8 *)next + 0x40);
  FUN_007306e0((f32 *)next, (nuvec_s *)&dir);
  return result;
}

i32 Unk_006f1880(i32 a, i32 b) { return b; }

void *FUN_006f1890(SkinCursor *buffer, NUMTX *skin, SkinWeights *weights,
                   SkinGeometry *geometry_in, void **render_geometry,
                   void *unused) {
  i32 *matrix_count;
  u32 vertex;
  u32 morph;
  u8 *destination;
  SkinGeometry *geometry = geometry_in;
  void *locked;
  SkinGeometry *copy;
  i32 i;
  if (weights != 0 && geometry->morph_count != 0) {
    *render_geometry = (void *)((buffer->addr + 31) & ~31u);
    buffer->addr = ((buffer->addr + 31) & ~31u) + sizeof(*copy);
    copy = (SkinGeometry *)*render_geometry;
    *copy = *geometry;
    locked = 0;
    NudxFw_D3DBeginCriticalSection();
    FUN_005314d0(geometry->base_vertex * geometry->vertex_stride,
                 geometry->vertex_count * geometry->vertex_stride, (i32)&locked,
                 0x10, (Unk_VtObj2 *)geometry->vertex_buffer);
    NudxFw_D3DEndCriticalSection();
    copy->dynamic_vertices = (u8 *)((buffer->addr + 31) & ~31u);
    buffer->addr = (buffer->addr + 31) & ~31u;
    buffer->addr += geometry->vertex_stride * geometry->vertex_count;
    destination = copy->dynamic_vertices;
    NuMemCpy(destination, locked,
             geometry->vertex_stride * geometry->vertex_count);
    for (vertex = 0; vertex != geometry->vertex_count; ++vertex) {
      for (morph = 0; morph != geometry->morph_count; ++morph) {
        f32 weight = weights->weights[morph];
        if (geometry->morph_deltas[morph] != 0 && weight != 0.0f) {
          ((NUVEC *)destination)->x +=
              geometry->morph_deltas[morph][vertex].x * weight;
          ((NUVEC *)destination)->y +=
              geometry->morph_deltas[morph][vertex].y * weight;
          ((NUVEC *)destination)->z +=
              geometry->morph_deltas[morph][vertex].z * weight;
        }
      }
      locked = (u8 *)locked + geometry->vertex_stride;
      destination += geometry->vertex_stride;
    }
    NudxFw_D3DBeginCriticalSection();
    FUN_00531500((Unk_VtObj *)geometry->vertex_buffer);
    NudxFw_D3DEndCriticalSection();
  } else {
    geometry->dynamic_vertices = 0;
    *render_geometry = geometry;
  }
  matrix_count = buffer->i32_ptr;
  buffer->addr += sizeof(*matrix_count);
  *matrix_count = 0;
  for (i = 0; geometry->joint_indices[i] != 255 && i < 8; ++i) {
    *buffer->mtx_ptr = skin[geometry->joint_indices[i]];
    buffer->addr += sizeof(NUMTX);
    ++*matrix_count;
  }
  return matrix_count;
}

i32 Unk_006f1a90(void) { return 0; }

i32 Unk_006f1aa0(void) { return 0; }

void Unk_006f1ab0(void) {}

void Unk_006f1ac0(void) {}

void Unk_006f1ad0(void *unused) {}

i32 Unk_006f1ae0(i32 a, i32 b, i32 c) { return b; }

void NuDisplaySceneAddPS(NuDisplayScene *scene) {
  for (i32 i = 0; i < scene->count; i++) {
    NuDisplaySceneEntry *e = &scene->ent[i];
    if (e->cmd == 0x82) {
      e->cmd = 0x82;
    }
  }
}

struct Unk006f1c50Inner {
  char pad0[0x3c];
  f32 value;
};
struct Unk006f1c50Obj {
  char pad0[4];
  Unk006f1c50Inner *inner;
};

void Unk_006f1b20(void *unused) {}

extern void (*PCDisplayItemHandlerPrefix[])(void *);
extern void (*PCDisplayShadowItemHandlers[])(void *);

struct Unk006f1b40Obj {
  char pad0[0x7c];
  u32 **p7c;
};

i32 Unk_006f1b30(void) { return 1; }

i32 Unk006f1b40(Unk006f1b40Obj *a, Unk006f1b40Obj *b, u32 *cursor, u32 limit) {
  if (a->p7c) {
    b->p7c = (u32 **)((*cursor + 3) & ~3);
  }
  u32 end = ((*cursor + 3) & ~3) + 4;
  *cursor = end;
  if (end > limit) {
    return 0;
  }
  if (b->p7c) {
    *b->p7c = *a->p7c;
  }
  return 1;
}

struct Unk006f1be0Packet {
  i32 count;
  NUVEC4 values[1];
};
extern void FUN_00692d00(i32 a, i32 b, i32 c);

struct Unk720ef0Special;

void FUN_006f1b90(Unk720ef0Special *special, NUMTX *m) {
  Unk_006e40a0(special, m);
}

struct Unk006f1ba0Packet {
  i32 count;
  i32 pad4;
  NUVEC4 values[1];
};

void FUN_006f1ba0(void *arg) {
  Unk006f1ba0Packet *packet = (Unk006f1ba0Packet *)arg;
  NUVEC4 *values = packet->values;
  i32 groups = (i32)((u32)packet->count + 3u) / 4;
  for (i32 i = 0; i < groups && i < 32; ++i, ++values) {
    FUN_00692d00(0x4e, i, (i32)values);
  }
}

void FUN_006f1be0(void *arg) {
  Unk006f1be0Packet *packet = (Unk006f1be0Packet *)arg;
  i32 count = packet->count;
  i32 i;
  NUVEC4 *values = packet->values;
  for (i = 0; i < count && i < 8; ++i, ++values) {
    FUN_00692d00(0x4d, i, (i32)&values->x);
  }
}

void PostShadowSelectHandlers(i32 mode) {
  switch (mode) {
  case 0:
    CurrentItemTable = PCDisplayItemHandlerPrefix;
    break;
  case 1:
    CurrentItemTable = PCDisplayShadowItemHandlers;
    break;
  default:
    Unk_006e40a0();
    break;
  }
}

void NuSetInnerClamped(Unk006f1c50Obj *obj, i32, f32 v) {
  Unk006f1c50Inner *in = obj->inner;
  if (in != 0) {
    in->value = v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
  }
}

struct Unk006f1ca0Inner {
  char pad[0x38];
  f32 f38;
};
struct Unk006f1ca0Obj {
  i32 f0;
  Unk006f1ca0Inner *inner;
};

void Unk_006f1ca0(Unk006f1ca0Obj *obj, i32 b, i32 c) {
  Unk006f1ca0Inner *p = obj->inner;
  if (p != 0) {
    p->f38 = (f32)(c + 1);
  }
}

struct Unk006f1cc0Obj {
  i32 id;
  NUMTX view;
  NUMTX projection;
  f32 viewport[4];
};

extern i32 g_unk009a11d4;
i32 NuMotionAccum_Process();
void FUN_006e7250(NUMTX *view, NUMTX *projection);
extern "C" void NuVpSubmit(const void *viewport);

extern D3DVIEWPORT9 g_nutex_viewport;

void Unk_006f1cc0(Unk006f1cc0Obj *obj) {
  if (obj->id == g_unk009a11d4) {
    return;
  }
  NUMTX *view = &obj->view;
  NUMTX *projection = view + 1;
  g_unk009a11d4 = obj->id;
  NUMTX *jitter = (NUMTX *)NuMotionAccum_Process();
  if (jitter != 0) {
    NUMTX jittered;
    NuMtxMulH(&jittered, projection, jitter);
    FUN_006e7250((numtx_s *)view, (numtx_s *)&jittered);
  } else {
    FUN_006e7250((numtx_s *)view, (numtx_s *)projection);
  }
  f32 *viewport = (f32 *)(projection + 1);
  i32 h = (i32)viewport[3];
  i32 w = (i32)viewport[2];
  i32 y = (i32)viewport[1];
  i32 x = (i32)viewport[0];
  g_nutex_viewport.X = x;
  g_nutex_viewport.Y = y;
  g_nutex_viewport.Width = w;
  g_nutex_viewport.Height = h;
  g_nutex_viewport.MinZ = 0.0f;
  g_nutex_viewport.MaxZ = 1.0f;
  NuVpSubmit(&g_nutex_viewport);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
extern "C" void NuCameraLookAt(NUMTX *camera, NUVEC *target) {
  NUVEC up = {0.0f, 1.0f, 0.0f};
  if (camera != NULL) {
    NUVEC position;
    NUMTX positioned;
    NUVEC at;
    NUVEC eye;
    NUMTX view;
    NUMTX result;

    NuMtxGetTranslation(camera, &position);
    NuMtxSetTranslation(&positioned, &position);
    at.x = target->x;
    at.y = target->y;
    at.z = target->z;
    eye.x = position.x;
    eye.y = position.y;
    eye.z = position.z;
    D3DXMatrixLookAtLH((D3DXMATRIX *)&view, (D3DXVECTOR3 *)&eye,
                       (D3DXVECTOR3 *)&at, (D3DXVECTOR3 *)&up);
    memcpy(&result, &view, sizeof(result));
    NuMtxInv(&result, &result);
    *camera = result;
  }
}

#include "../numath/numtx_inline_unk.h"
#include "nucamera.h"

extern "C" NUCAMERA global_camera;

struct Unk6f1e50Vp {
  f32 m[16];
};
extern Unk6f1e50Vp g_unk009a5f50;
extern numtx_s vpc_sci_mtx;
extern numtx_s vpc_vport_mtx;
void FUN_0072ff70(struct Unk0072fd40Cam *camera, i32 fast);
void FUN_0071a6c0(struct nuvpcurrent_s *out);

void NuCameraSet(i32 a) {
  FUN_0072ff70((struct Unk0072fd40Cam *)a, 0);
  ((void (*)(Unk6f1e50Vp *))FUN_0071a6c0)(&g_unk009a5f50);
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a5fd0, (NUMTX *)&g_unk009a5f50);
  vpc_sci_mtx = vpc_vport_mtx;
}

struct Unk6f1ea0Cam {
  NUMTX mtx;
  f32 f40;
  f32 pad44;
  f32 f48;
  f32 f4c;
  f32 f50;
  f32 pad54[2];
  f32 f5c;
  f32 pad60[3];
};

extern NUMTX g_unk009a5f10;

void FUN_006f1ea0(NUMTX *m, f32 a, f32 b, f32 c, f32 d, f32 e) {
  Unk6f1ea0Cam cam;
  cam.mtx = *m;
  cam.f40 = a;
  cam.f48 = b;
  cam.f4c = c;
  cam.f50 = d;
  cam.f5c = e;
  FUN_0072ff70((struct Unk0072fd40Cam *)&cam, 0);
  ((void (*)(Unk6f1e50Vp *))FUN_0071a6c0)(&g_unk009a5f50);
  NuMtxMulH(&vpc_vport_mtx, &g_unk009a5fd0, (NUMTX *)&g_unk009a5f50);
  vpc_sci_mtx = vpc_vport_mtx;
  PCDeviceSetTransform(2, &vmtx);
  PCDeviceSetTransform(3, &g_unk009a5f10);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_pc_includes.cpp
void NuCameraGetGlobalParameters(NUMTX *mtx, f32 *fov, f32 *aspect,
                                 f32 *near_clip, f32 *far_clip,
                                 f32 *portal_nearclip) {
  *mtx = global_camera.mtx;
  *fov = global_camera.fov;
  *aspect = global_camera.aspect;
  *near_clip = global_camera.near_clip;
  *far_clip = global_camera.far_clip;
  *portal_nearclip = global_camera.portal_nearclip;
}

struct Unk006f1fc0Entry {
  NUCAMERA camera;
  i32 camera_id;
};
extern Unk006f1fc0Entry *g_unk009a1010;
Unk006f1fc0Entry g_unk029931f8[64] = {0};

void FUN_006f1fb0(void) { g_unk009a1010 = g_unk029931f8; }

void FUN_006f1fc0(void) {
  if (g_unk009a1010 != g_unk029931f8 + 64) {
    g_unk009a1010->camera = global_camera;
    g_unk009a1010->camera_id = render_state.camera_id;
    g_unk009a1010++;
  } else {
    Unk_006e40a0();
  }
}

void FUN_006f2000(void) {
  if (g_unk009a1010 != g_unk029931f8) {
    g_unk009a1010--;
    if (g_unk009a1010->camera_id != render_state.camera_id) {
      FUN_0072ff70((struct Unk0072fd40Cam *)&g_unk009a1010->camera, 0);
      render_state.camera_id = g_unk009a1010->camera_id;
    }
  } else {
    Unk_006e40a0();
  }
}

extern NUMTX vmtx;

NUMTX *FUN_006f2050(NUMTX *m) {
  *m = vmtx;
  return m;
}

NUMTX *FUN_006f2070(NUMTX *m) {
  *m = g_unk009a5f10;
  return m;
}

NUMTX *NuCameraGetClippingMtx(void);

i32 NuCameraClipTestExtents(NUVEC *, NUVEC *, NUMTX *, f32, i32);

void NuMtxMul(NUMTX *m, NUMTX *m0, NUMTX *m1);
extern numtx_s numtx_identity;

struct NUVEC4BLOCK {
  f32 x[4];
  f32 y[4];
  f32 z[4];
};

extern i32 PCClipExtentsEnabled;
extern i32 CpuHasSse;
extern u32 ClipOutcodeMask32[4];
extern u32 ClipOutcodeMask16[4];
extern u32 ClipOutcodeMask1[4];
extern u32 ClipOutcodeMask2[4];
extern u32 ClipOutcodeMask8[4];
extern u32 ClipOutcodeMask4[4];
extern f32 ClipOutcodeMinusOne[4];
extern f32 ClipFarLimits[4];
extern f32 zx;
extern f32 zy;
extern NUMTX clip_test_mtx;
extern NUVEC4BLOCK ClipCornerBlocks[2];
extern NUVEC4BLOCK ClipTransformedBlocks[2];
extern u32 clip_outcode_workspace_prefix[8];

void NuVecMtxTransformBlock(NUVEC *out, NUVEC *vectors, NUMTX *matrix,
                            i32 count) {
  i32 index;

  for (index = 0; index < count; ++index) {
    out->x = (vectors->x * matrix->m00) + (vectors->y * matrix->m10) +
             (vectors->z * matrix->m20) + matrix->m30;
    out->y = (vectors->x * matrix->m01) + (vectors->y * matrix->m11) +
             (vectors->z * matrix->m21) + matrix->m31;
    out->z = (vectors->x * matrix->m02) + (vectors->y * matrix->m12) +
             (vectors->z * matrix->m22) + matrix->m32;
    out++;
    vectors++;
  }
}
