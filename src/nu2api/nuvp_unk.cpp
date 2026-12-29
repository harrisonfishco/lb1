// nu2api/nuvp_unk.cpp: placed by tools/new.py; file name unproven.

#include "nu2api_types.h"
#include "nu3d/nurndr_dbg.h"
#include "nu3d/nuwind.h"
#include "nucore/common.h"
#include "nucore/nuapi_unk.h"
#include "numath/nuinline_fn_unk.h"
#include "numath/numtx.h"
#include "numath/numtx_api.h"
#include "numath/nutrig_unk.h"
#include "numath/nuvec.h"
#include "numath/nuvec4.h"
#include <stddef.h>

// GLOBAL: LEGOBATMAN 0x00897b18
extern const u16 g_unk00897b18[36] = {0, 1, 2, 2, 3, 0, 3, 2, 6, 6, 7, 3,
                                      7, 6, 5, 5, 4, 7, 4, 5, 1, 1, 0, 4,
                                      1, 5, 6, 6, 2, 1, 4, 0, 3, 3, 7, 4};
// GLOBAL: LEGOBATMAN 0x00898220
extern const u16 g_unk00898220[24] = {0, 1, 1, 2, 2, 3, 3, 0, 4, 5, 5, 6,
                                      6, 7, 7, 4, 1, 5, 2, 6, 0, 4, 3, 7};
// GLOBAL: LEGOBATMAN 0x00898250
extern const u16 g_unk00898250[36] = {0, 1, 3, 3, 1, 2, 4, 0, 7, 7, 0, 3,
                                      3, 2, 7, 7, 2, 6, 6, 2, 5, 5, 2, 1,
                                      5, 1, 4, 4, 1, 0, 4, 7, 5, 5, 7, 6};
// GLOBAL: LEGOBATMAN 0x009a7220
__declspec(align(16)) numtx_s g_unk009a7220 = {
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};

typedef struct PC_SPECIAL_PROJECTION_ADJUST { // size 0x10
  f32 x_scale;                                // 0x0
  f32 y_scale;                                // 0x4
  f32 x_offset;                               // 0x8
  f32 y_offset;                               // 0xc
} PC_SPECIAL_PROJECTION_ADJUST;

typedef struct render_post_viewport_prefix_s {    // size 0x40
  f32 source_x;                                   // 0x00
  f32 source_y;                                   // 0x04
  f32 source_right;                               // 0x08
  f32 source_bottom;                              // 0x0c
  f32 dest_x;                                     // 0x10
  f32 dest_y;                                     // 0x14
  f32 dest_right;                                 // 0x18
  f32 dest_bottom;                                // 0x1c
  f32 width_scale;                                // 0x20
  f32 height_scale;                               // 0x24
  f32 x_offset;                                   // 0x28
  f32 y_offset;                                   // 0x2c
  PC_SPECIAL_PROJECTION_ADJUST projection_adjust; // 0x30
} RENDER_POST_VIEWPORT_PREFIX;

extern i32 vport_inval;

extern i32 PS2_VCNTR_Y;

extern i32 PS2_VREZ_H;

extern i32 PS2_REZ_H;

extern i32 PS2_VCNTR_X;

extern i32 PS2_VREZ_W;

extern i32 PS2_REZ_W;

// GLOBAL: LEGOBATMAN 0x029e3ae0
extern NUVPCURRENT vpCurrent_29e3ae0;

struct RPV_PREFIX;
// GLOBAL: LEGOBATMAN 0x009a19e8
extern RPV_PREFIX RenderPostViewportPrefix;

struct Unk00731760Scene {
  i32 *table;
  i32 count;
  NUNATIVETEX **texs;
  u8 padc[0x110 - 0xc];
  i32 *p110;
};

int FUN_00728340(Unk00731760Scene *scene, int id);

void NuTexAddReference(i32 tex_id, NUGSCN *scene);
int NuTexGetUnresolvedTextureTIDPS();

// FUNCTION: LEGOBATMAN 0x00731760
int FUN_00731760(Unk00731760Scene *scene, int id) {
  if (id == -1) {
    return 0;
  }
  int idx = id & 0x3fff;
  if (idx < scene->count && idx >= 0) {
    if (id & 0x4000) {
      int r = FUN_00728340(scene, id);
      if (r != 0) {
        return r;
      }
      Unk_006fcec0();
      int tid = NuTexGetUnresolvedTextureTIDPS();
      NuTexAddReference(tid, (NUGSCN *)scene);
      return tid;
    }
    return scene->table[id];
  }
  Unk_006fcec0(*scene->p110);
  return 0;
}
void FUN_006f0c00(struct Unk006f0cd0Obj *scene);

struct Unk007317d0Mtl {
  char pad0[0x44];
  u32 flags44;
  char pad48[0x74 - 0x48];
  i16 w74;
  char pad76[0xb8 - 0x76];
  i32 f_b8, f_bc, f_c0, f_c4;
  char pad_c8[0xe8 - 0xc8];
  i32 f_e8, f_ec;
  char pad_f0[0xfc - 0xf0];
  i32 f_fc, f_100, f_104, f_108, f_10c, f_110;
  char pad114[0x24c - 0x114];
  i32 f_24c;
  char pad250[0x298 - 0x250];
  i32 f_298, f_29c;
  char pad2a0[0x2c0 - 0x2a0];
  u16 w2c0;
};
struct Unk007317d0Scene {
  char pad0[0xc];
  Unk007317d0Mtl **mtls;
  i32 count;
};

// FUNCTION: LEGOBATMAN 0x007317d0
void FUN_007317d0(Unk007317d0Scene *s) {
  i32 i;
  for (i = 0; i < s->count; i++) {
    Unk007317d0Mtl *m = s->mtls[i];
    s->mtls[i]->w74 = 0;
    m->f_fc = FUN_00731760((Unk00731760Scene *)s, m->f_fc);
    m->f_e8 = FUN_00731760((Unk00731760Scene *)s, m->f_e8);
    m->f_100 = FUN_00731760((Unk00731760Scene *)s, m->f_100);
    m->f_ec = FUN_00731760((Unk00731760Scene *)s, m->f_ec);
    m->f_104 = FUN_00731760((Unk00731760Scene *)s, m->f_104);
    m->f_24c = FUN_00731760((Unk00731760Scene *)s, m->f_24c);
    m->f_108 = FUN_00731760((Unk00731760Scene *)s, m->f_108);
    m->f_b8 = FUN_00731760((Unk00731760Scene *)s, m->f_b8);
    m->f_bc = FUN_00731760((Unk00731760Scene *)s, m->f_bc);
    m->f_c0 = FUN_00731760((Unk00731760Scene *)s, m->f_c0);
    m->f_c4 = FUN_00731760((Unk00731760Scene *)s, m->f_c4);
    m->f_10c = FUN_00731760((Unk00731760Scene *)s, m->f_10c);
    m->f_110 = FUN_00731760((Unk00731760Scene *)s, m->f_110);
    m->f_298 = FUN_00731760((Unk00731760Scene *)s, m->f_298);
    m->f_29c = FUN_00731760((Unk00731760Scene *)s, m->f_29c);
    s->mtls[i]->flags44 &= 0xffbfffff;
    Unk007317d0Mtl *m2 = s->mtls[i];
    NuMtlUpdatePS((NUMTL *)m2);
    m2->w2c0 += 1;
  }
  FUN_006f0c00((struct Unk006f0cd0Obj *)s);
}

struct Unk00731950List {
  i32 *ids;
  i32 count;
  NUNATIVETEX **tex;
};

int FUN_00731950(Unk00731950List *list, int tid);

struct Unk00731a50Sub {
  int pad0;
  int f4, f8, fc, f10;
  char pad14[0x34 - 0x14];
  int f34, f38;
  char pad3c[0x48 - 0x3c];
  int f48, f4c, f50, f54, f58, f5c;
  char pad60[0x198 - 0x60];
  int f198;
  char pad19c[0x1e4 - 0x19c];
  int f1e4, f1e8;
};
struct Unk00731a50Item {
  char pad0[0xb4];
  Unk00731a50Sub sub;
};

void Unk_006f0cd0(struct Unk006f0cd0Obj *scene);

void NuTexRemoveReference(i32 tex_id);

NUNATIVETEX *NuTextureGetDimensions(i32 tex_id);

// FUNCTION: LEGOBATMAN 0x00731950
int FUN_00731950(Unk00731950List *list, int tid) {
  NUNATIVETEX *texture;
  i32 result = -1;
  u32 i;
  i32 j;
  i32 matched;

  if (tid != 0) {
    if (tid == NuTexGetUnresolvedTextureTIDPS()) {
      NuTexRemoveReference(tid);
    } else {
      texture = NuTextureGetDimensions(tid);
      for (i = 0; i != (u32)list->count; ++i) {
        matched = 1;
        for (j = 0; j < 16; ++j) {
          if (texture->checksum[j] != list->tex[i]->checksum[j]) {
            matched = 0;
            break;
          }
        }
        if (!matched) {
          continue;
        }
        if (list->ids[i] != tid) {
          continue;
        }
        if (list->tex[i]->ref_count < 0) {
          NuTexRemoveReference(tid);
          result = i | 0x4000;
        } else {
          result = i;
        }
        break;
      }
      if (result == -1) {
        Unk_006fcec0();
      }
    }
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00731a50
void FUN_00731a50(Unk00731950List *list) {
  for (int i = 0; i < *(int *)((char *)list + 0x10); i++) {
    Unk00731a50Sub *s = &(*(Unk00731a50Item ***)((char *)list + 0xc))[i]->sub;
    s->f48 = FUN_00731950(list, s->f48);
    s->f34 = FUN_00731950(list, s->f34);
    s->f4c = FUN_00731950(list, s->f4c);
    s->f38 = FUN_00731950(list, s->f38);
    s->f50 = FUN_00731950(list, s->f50);
    s->f198 = FUN_00731950(list, s->f198);
    s->f54 = FUN_00731950(list, s->f54);
    s->f4 = FUN_00731950(list, s->f4);
    s->f8 = FUN_00731950(list, s->f8);
    s->fc = FUN_00731950(list, s->fc);
    s->f10 = FUN_00731950(list, s->f10);
    s->f58 = FUN_00731950(list, s->f58);
    s->f5c = FUN_00731950(list, s->f5c);
    s->f1e4 = FUN_00731950(list, s->f1e4);
    s->f1e8 = FUN_00731950(list, s->f1e8);
  }
  Unk_006f0cd0((struct Unk006f0cd0Obj *)list);
}
i32 FUN_006f0520(VARIPTR *cursor, VARIPTR end, i32 file, void *a4,
                 struct Unk6f0520Scene *scene);
void FUN_006f0da0(struct Unk006f0da0Scene *scene);
void FUN_00720810(NUDISPLAY_LIST_VIEW *sc, u32 *p);

extern "C" int NuFileExtConvert(char *dest, char *path, i32 size);
u32 NuFileReadUnsignedInt(int file);
i32 NuInitItemLinks(struct Unk006f0bb0Obj *obj, u32 *unused0, u32 unused1,
                    char *unused2);
struct Unk00731b70Anim {
  Unk00731b70Anim *next; // 0x00
  Unk00731b70Anim *prev; // 0x04
  u32 ids;               // 0x08
  i16 count;             // 0x0c
  u8 flags;              // 0x0e
  u8 pad0f;
  u32 mtl;              // 0x10
  NuTexAnm *env;        // 0x14
  u32 pad18;            // 0x18
  const char *progname; // 0x1c
};
struct Unk00731b70Node {
  void *list;            // 0x00
  Unk00731b70Node *link; // 0x04
  Unk00731b70Node *back; // 0x08
};
static __forceinline void QfntTexAnimAddList(Unk00731b70Anim *anims) {
  Unk00731b70Node *node;
  if (anims == 0) {
    return;
  }
  NuThreadCriticalSectionBegin(nutexanm_critical_section);
  if (g_nta_free != 0) {
    node = (Unk00731b70Node *)g_nta_free;
    if (((Unk00731b70Node *)g_nta_free)->link == 0) {
      Unk_006fcea0();
    }
    g_nta_free = (NuTexAnmNode *)((Unk00731b70Node *)g_nta_free)->link;
    node->link = (*(Unk00731b70Node **)&ntal_first);
    node->back = 0;
    node->list = anims;
    if (node->link != 0) {
      node->link->back = node;
    }
    (*(Unk00731b70Node **)&ntal_first) = node;
  }
  NuThreadCriticalSectionEnd(nutexanm_critical_section);
}
struct Unk00731b70Prog {
  Unk00731b70Prog *next; // 0x00
  u32 f4;
  char name[1]; // 0x08
};
struct Unk00731b70Dl {
  char pad0[0x48];
  u8 *vis; // 0x48
  char pad4c[0x6c - 0x4c];
  i32 vcount; // 0x6c
  char pad70[0x80 - 0x70];
  u32 local_state; // 0x80
};

struct Unk00731b70Tex {
  char pad0[0x18];
  i32 refcnt;
};
struct Unk00731b70Scene {
  u32 *tids;             // 0x00
  i32 ntex;              // 0x04
  Unk00731b70Tex **texs; // 0x08
  u32 *mtls;             // 0x0c
  char pad10[0x40 - 0x10];
  u32 f40, f44;
  char pad48[0x60 - 0x48];
  i32 nanim;              // 0x60
  Unk00731b70Anim *anims; // 0x64
  u16 *idtab;             // 0x68
  u32 f6c;
  char pad70[0xe4 - 0x70];
  u32 fe4;
  char pade8[0x110 - 0xe8];
  Unk00731b70Dl *dl; // 0x110
  char pad114[0x168 - 0x114];
  i32 charver; // 0x168
  char pad16c[0x1d4 - 0x16c];
  u32 f1d4, f1d8;
  char pad1dc[0x1f4 - 0x1dc];
  i32 legacy; // 0x1f4
};

// FUNCTION: LEGOBATMAN 0x00731b70
static Unk00731b70Scene *FUN_00731b70(char *path, u32 *buf, variptr_u end,
                                      u32 *data) {
  char converted_path[1024 + 1];
  Unk00731b70Scene *scene;
  i32 file;
  i32 size;
  i32 version;
  i32 max_version;
  i32 i;
  u32 start;
  u32 data_start;
  g_unk029f4004 = 0;
  start = 0;
  // Exact, but this spelling is a guess: `size` is 0 on both paths and the
  // compiler only sees that late, so it keeps the zero in edi for the open.
  size = data != 0 ? (i32)start : 0;
  if (data == 0) {
    u32 magic;
    u32 file_version;
    u32 gfx_offset;
    NuFileExtConvert(converted_path, path, sizeof(converted_path) - 1);
    if (*buf >= end.addr || *buf == 0 || end.addr == 0) {
      return 0;
    }
    start = *buf;
    file = NuFileOpen(converted_path, 0);
    if (file == size) { // a guess too: 0, compared in edi
      Unk_006fcec0(converted_path);
      file = 0;
      goto fail;
    }
    magic = NuFileReadUnsignedInt(file);
    size = -NuFileReadInt(file);
    file_version = NuFileReadUnsignedInt(file);
    gfx_offset = NuFileReadUnsignedInt(file);
    if (magic != 0x3032554e) {
      i32 remaining;
      i32 uploaded;
      i32 done;
      i32 chunk;
      char *dest;
      u32 *header;
      NuFileClose(file);
      file = NuFileOpen(converted_path, 0);
      remaining = (i32)NuFileOpenSize(file);
      *buf = (*buf + 31) & ~31u;
      data_start = *buf;
      uploaded = ((i32 (*)(u32 *, u32, i32, char *, void *))FUN_006f0520)(
          buf, end.addr, file, converted_path, 0);
      if (uploaded < 0) {
        goto fail;
      }
      remaining -= uploaded;
      *buf = (*buf + 31) & ~31u;
      header = (u32 *)*buf;
      *buf += remaining;
      if (*buf > end.addr) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
      done = 0;
      dest = (char *)header;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = remaining - done;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      size = remaining;
      header += 2;
      version = header[0];
      header += 4;
      scene = *(Unk00731b70Scene **)NuPtrBlockFix(header);
    } else {
      i32 done;
      i32 chunk;
      i32 remaining;
      char *dest;
      if (gfx_offset == 0) {
        size = (i32)NuFileOpenSize(file);
      }
      data_start = (*buf + 31) & ~31u;
      *buf = data_start + size;
      if (*buf > end.addr) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
      ((u32 *)data_start)[0] = 0x3032554e;
      ((u32 *)data_start)[1] = size;
      ((u32 *)data_start)[2] = file_version;
      ((u32 *)data_start)[3] = gfx_offset;
      dest = (char *)data_start + 16;
      remaining = size - 16;
      done = 0;
      for (i = 0; i < remaining; i += 0x100000) {
        chunk = 0x100000;
        if (done + 0x100000 > remaining) {
          chunk = size - done - 16;
        }
        NuFileRead(file, dest, chunk);
        dest += chunk;
        done += chunk;
        if (g_unk029f4004 != 0) {
          goto fail;
        }
      }
      version = ((u32 *)data_start)[2];
      scene = *(Unk00731b70Scene **)NuPtrBlockFix((u32 *)data_start + 6);
      if (gfx_offset != 0) {
        *buf = (*buf + 31) & ~31u;
        if (((i32 (*)(u32 *, u32, i32, char *, void *))FUN_006f0520)(
                buf, end.addr, file, converted_path, scene) < 0) {
          goto fail;
        }
      }
    }
    NuFileClose(file);
    file = -1;
  } else {
    data_start = (u32)data;
    version = data[2];
    scene = *(Unk00731b70Scene **)NuPtrBlockFix(data + 6);
  }
  if (scene == 0) {
    return 0;
  }
  max_version = 3;
  if (scene->charver > 0) {
    max_version = 4;
  }
  if (version < 0 || version > max_version) {
    Unk_006fcea0(converted_path, version, 0, max_version);
    goto fail;
  }
  if (version < 2) {
    scene->legacy = 1;
  }
  scene->dl->local_state = (*buf + 15) & ~15u;
  *buf = ((*buf + 15) & ~15u) + 0x29c;
  if (*buf > end.addr) {
    Unk_006fcea0(converted_path);
    goto fail;
  }
  memset((void *)scene->dl->local_state, 0, 0x29c);
  scene->f1d4 = data_start;
  if (data == 0) {
    scene->f1d8 = size;
  } else {
    scene->f1d8 = 0;
  }
  if (NuInitItemLinks((struct Unk006f0bb0Obj *)scene, buf, end.addr,
                      converted_path) == 0) {
    goto fail;
  }
  for (i = 0; i < scene->ntex; i++) {
    Unk00731b70Tex *texture = scene->texs[i];
    if (texture->refcnt < 0) {
      scene->tids[i] = 0xabcdabcd;
    } else {
      scene->tids[i] = NuTexCreateNative((nunativetex_s *)texture);
      if (scene->tids[i] == 0) {
        Unk_006fcea0(converted_path);
        goto fail;
      }
    }
  }
  // Exact, but this spelling is a guess: both arms make the same call.
  if (version < 2) {
    FUN_007317d0((Unk007317d0Scene *)scene);
  } else {
    FUN_007317d0((Unk007317d0Scene *)scene);
  }
  {
    i32 texture_count = 0;
    i32 last;
    for (i = 0; i < scene->nanim; i++) {
      last = scene->anims[i].ids + scene->anims[i].count;
      if (last > texture_count) {
        texture_count = last;
      }
    }
    for (i = 0; i < texture_count; i++) {
      u16 index = scene->idtab[i];
      scene->idtab[i] = (u16)scene->tids[index];
    }
  }
  for (i = 0; i < scene->nanim; i++) {
    Unk00731b70Anim *anim = &scene->anims[i];
    Unk00731b70Prog *prog = (Unk00731b70Prog *)g_texAnmProgs;
    const char *name;
    anim->next = 0;
    anim->prev = 0;
    anim->ids = (u32)(scene->idtab + anim->ids);
    anim->flags = 0;
    anim->mtl = scene->mtls[anim->mtl];
    name = anim->progname;
    while (prog != 0) {
      if (NuStrICmp(name, prog->name) == 0) {
        break;
      }
      prog = prog->next;
    }
    anim->env = NuTexAnimEnvCreate((int *)buf, anim->mtl, anim->ids, (int)prog);
  }
  for (i = 0; i < scene->nanim - 1; i++) {
    scene->anims[i].next = &scene->anims[i + 1];
    scene->anims[i + 1].prev = &scene->anims[i];
  }
  QfntTexAnimAddList(scene->anims);
  if (scene->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)scene->dl, buf);
  }
  scene->fe4 = scene->f6c;
  FUN_006f0da0((struct Unk006f0da0Scene *)scene);
  scene->f1d8 = *buf - data_start;
  scene->f40 = 0;
  scene->f44 = 0;
  for (i = 0; i != scene->dl->vcount; i++) {
    if (nuapi.loading_hgobj != 0) {
      if (nuapi.force_shadows_on_characters != 0) {
        scene->dl->vis[i] |= 0x20;
      }
    } else {
      scene->dl->vis[i] &= ~0x20;
    }
  }
  return scene;
fail:
  if (file > 0) {
    NuFileClose(file);
  }
  if (start != 0) {
    i32 used = *buf - start;
    if (used > 0) {
      memset((void *)start, 0, used);
    }
    *buf = start;
  }
  g_unk029f4004 = 0;
  return 0;
}
void FUN_00720900(struct NUDISPLAY_LIST_VIEW *sc);
void NuPtrBlockRelocate(void *block, unsigned int base);

void NuTexDestroyPS(NUNATIVETEX *tex);

i32 NuTexGetRefCount(i32 tex_id);
// The original passes buf and size too; the callee reads only two arguments.
void PCRebaseNativeScene(nugscn_s *, u32);
void NuTexCreatePS(NUNATIVETEX *tex);
// GLOBAL: LEGOBATMAN 0x029ee878
extern i32 g_unk029ee878;
// GLOBAL: LEGOBATMAN 0x029f1aac
static i32 *g_unk029f1aac = 0;
static inline i32 QfntTexCreateNative(NUNATIVETEX *tex) {
  if (tex == 0) {
    return 0;
  }
  for (i32 i = 0; i < g_unk029ee878; i++) {
    if (g_unk029f1884[i] == 0) {
      g_unk029f1884[i] = tex;
      g_unk029f1aac[i] = g_unk029e6510++;
      NuTexCreatePS((nunativetex_s *)tex);
      return i + 1;
    }
  }
  Unk_006fcec0();
  return 0;
}
// Stand-in for 0x006f10b0 (empty, lives in unk_006f3b70.cpp).
static void Unk_006f10b0(...) {}

// FUNCTION: LEGOBATMAN 0x00732220
Unk00731b70Scene *FUN_00732220(Unk00731b70Scene *scene, u32 *buf) {
  u32 saved[0xa7];
  u32 size;
  u8 *source;
  i32 delta;
  i32 i;
  size = scene->f1d8;
  source = (u8 *)scene->f1d4;
  *buf = (*buf + 0x1f) & 0xffffffe0;
  delta = (u8 *)*buf - source;
  if (size == 0 || source == 0) {
    AnimationDiagnosticNoOp();
    return 0;
  }
  NuMemCpy((unsigned char *)saved, (unsigned char *)scene->dl->local_state,
           0x29c);
  FUN_00731a50((Unk00731950List *)scene);
  FUN_00712d80((i32)scene->anims);
  FUN_00720900((NUDISPLAY_LIST_VIEW *)((i32)scene->dl));
  for (i = 0; i < scene->ntex; i++) {
    {
      i32 index = scene->tids[i] - 1;
      if (NuTexGetRefCount(scene->tids[i]) <= 0) {
        NuTexDestroyPS((nunativetex_s *)g_unk029f1884[index]);
        g_unk029f1884[index] = 0;
      } else {
        NUNATIVETEX *t = g_unk029f1884[index];
        if (t != 0) {
          --t->ref_count;
        }
      }
    }
  }
  Unk_006f10b0(scene);
  NuDebugUnk006fced0(source, *buf);
  NuMemCpy((unsigned char *)*buf, source, size);
  Unk00731b70Scene *moved = (Unk00731b70Scene *)((u8 *)scene + delta);
  u32 data = moved->f1d4 + delta;
  NuPtrBlockRelocate(source + delta + 0x18, delta);
  moved->f1d4 = data;
  *buf += size;
  ((void (*)(struct nugscn_s *, u32, u32 *, u32))PCRebaseNativeScene)(
      (struct nugscn_s *)moved, delta, buf, size);
  for (i = 0; i != moved->nanim; i++) {
    Unk00731b70Anim *a = &moved->anims[i];
    a->mtl += delta;
    a->env = (NuTexAnm *)((u8 *)a->env + delta);
  }
  for (i = 0; i < moved->nanim - 1; i++) {
    moved->anims[i].next =
        (Unk00731b70Anim *)((u8 *)moved->anims[i].next + delta);
    moved->anims[i + 1].prev =
        (Unk00731b70Anim *)((u8 *)moved->anims[i + 1].prev + delta);
  }
  for (i = 0; i < moved->ntex; i++) {
    moved->tids[i] = QfntTexCreateNative((NUNATIVETEX *)moved->texs[i]);
  }
  FUN_007317d0((Unk007317d0Scene *)moved);
  QfntTexAnimAddList(moved->anims);
  moved->dl->local_state = (*buf + 0xf) & 0xfffffff0;
  *buf = ((*buf + 0xf) & 0xfffffff0) + 0x29c;
  NuMemCpy((unsigned char *)moved->dl->local_state, (unsigned char *)saved,
           0x29c);
  moved->f40 = 0;
  moved->f44 = 0;
  if (moved->dl != 0) {
    FUN_00720810((NUDISPLAY_LIST_VIEW *)moved->dl, buf);
  }
  return moved;
}

// FUNCTION: LEGOBATMAN 0x00732510
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u buf_end, char *path) {
  return (nugscn_s *)FUN_00731b70(path, (u32 *)buf, buf_end, 0);
}

struct Unk00732530Obj {
  char pad0[0xc];
  int *items;
  int count;
};

// FUNCTION: LEGOBATMAN 0x00732530
NUHGOBJ_EVAL *NuGHGRead(char *path, variptr_u *buf_, variptr_u end) {
  u32 *buf = (u32 *)buf_;
  int i = 0;
  nuapi.loading_hgobj = 1;
  Unk00732530Obj *obj = (Unk00732530Obj *)FUN_00731b70(path, buf, end, 0);
  if (obj != 0 && obj->count != 0) {
    do {
      char *m = (char *)obj->items[i];
      *(unsigned *)(m + 0x270) |= 0x400000;
      char *m2 = (char *)obj->items[i];
      NuMtlUpdatePS((NUMTL *)m2);
      *(short *)(m2 + 0x2c0) += 1;
      i++;
    } while (i != obj->count);
    nuapi.loading_hgobj = 0;
    return (NUHGOBJ_EVAL *)obj;
  }
  nuapi.loading_hgobj = i;
  return (NUHGOBJ_EVAL *)obj;
}
void FUN_006f0f50(struct Unk6f0f50Arg *arg);

// FUNCTION: LEGOBATMAN 0x007325c0
void NuGScnRemove(nugscn_s *obj_) {
  Unk007325c0Obj *obj = (Unk007325c0Obj *)obj_;
  if (obj->key != 0) {
    FUN_00712d80(obj->key);
  }
  FUN_00731a50((Unk00731950List *)obj);
  for (i32 i = 0; i < obj->count; i++) {
    if (obj->tex[i]->ref_count >= 0) {
      NuTexDestroy(obj->ids[i]);
    }
  }
  if (obj->p40 != 0) {
    for (i32 i = 0; obj->p40[i] != 0; i++) {
      FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->p40[i]->f110);
    }
  }
  FUN_00720900((struct NUDISPLAY_LIST_VIEW *)obj->f110);
  FUN_006f0f50((struct Unk6f0f50Arg *)obj);
}

// FUNCTION: LEGOBATMAN 0x00732690
void NuHGobjDestroy(void *obj) { NuGScnRemove((nugscn_s *)obj); }

// FUNCTION: LEGOBATMAN 0x007326a0
Unk00731b70Scene *FUN_007326a0(u32 *data) {
  variptr_u end;
  end.void_ptr = 0;
  return FUN_00731b70(0, 0, end, data);
}

// FUNCTION: LEGOBATMAN 0x007326c0
Unk00731b70Scene *FUN_007326c0(u32 *data, u32 *buf, variptr_u end) {
  return FUN_00731b70(0, buf, end, data);
}

void NuVpSetPosition2(f32 x, f32 y);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007326e0
void NuVpSetPosition(f32 x, f32 y) {
  f32 pixel_height = (f32)PS2_REZ_H;
  f32 virtual_height = (f32)PS2_VREZ_H;
  f32 y_ratio = NuFdiv(pixel_height, virtual_height);
  f32 y_offset = (f32)((f64)y * 0.0625 - ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1)));
  f32 new_y = NuFdiv(y_offset, y_ratio);
  f32 pixel_width = (f32)PS2_REZ_W;
  f32 virtual_width = (f32)PS2_VREZ_W;
  f32 x_ratio = NuFdiv(pixel_width, virtual_width);
  f32 x_offset = (f32)((f64)x * 0.0625 - ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1)));
  f32 new_x = NuFdiv(x_offset, x_ratio);
  NuVpSetPosition2(new_x, new_y);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a280
void NuVpSetPosition2(f32 x, f32 y) {
  x += (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).x_offset;
  y += (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).y_offset;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).x =
      (i32)((PS2_REZ_W * x / PS2_VREZ_W +
             ((f32)PS2_VCNTR_X - (PS2_REZ_W >> 1))) *
            16.0f);
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).y =
      (i32)((PS2_REZ_H * y / PS2_VREZ_H +
             ((f32)PS2_VCNTR_Y - (PS2_REZ_H >> 1))) *
            16.0f);
  vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a320
void NuVpGetPosition2(f32 *x, f32 *y) {
  *x = NuFdiv((f32)(*(NUVPCURRENT *)&vpCurrent_29e3ae0).x * 0.0625f -
                  ((f32)PS2_VCNTR_X - (f32)(PS2_REZ_W >> 1)),
              NuFdiv((f32)PS2_REZ_W, (f32)PS2_VREZ_W));
  *y = NuFdiv((f32)(*(NUVPCURRENT *)&vpCurrent_29e3ae0).y * 0.0625f -
                  ((f32)PS2_VCNTR_Y - (f32)(PS2_REZ_H >> 1)),
              NuFdiv((f32)PS2_REZ_H, (f32)PS2_VREZ_H));
}

void NuVpSetSize2(f32 width, f32 height);

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x00732840
void NuVpSetSize(f32 width, f32 height) {
  f32 new_height = (height * 0.0625) / ((f64)PS2_REZ_H / PS2_VREZ_H);
  f32 new_width = (width * 0.0625) / ((f64)PS2_REZ_W / PS2_VREZ_W);
  NuVpSetSize2(new_width, new_height);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a490
void NuVpSetSize2(f32 width, f32 height) {
  width *=
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).width_scale;
  height *=
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).height_scale;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).width =
      (i32)((f64)PS2_REZ_W * width / PS2_VREZ_W * 16.0);
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).height =
      (i32)((f64)PS2_REZ_H * height / PS2_VREZ_H * 16.0);
  vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a500
void NuVpGetSize2(f32 *width, f32 *height) {
  *width = (f32)(((*(NUVPCURRENT *)&vpCurrent_29e3ae0).width * 0.0625) /
                 ((f64)PS2_REZ_W / PS2_VREZ_W));
  *height = (f32)(((*(NUVPCURRENT *)&vpCurrent_29e3ae0).height * 0.0625) /
                  ((f64)PS2_REZ_H / PS2_VREZ_H));
}

void NuVpSetRegions(f32 source_x, f32 source_y, f32 source_right,
                    f32 source_bottom, f32 dest_x, f32 dest_y, f32 dest_right,
                    f32 dest_bottom);

// TCS layout, from saga-pc nu2api/nu3d_includes.cpp
typedef struct NUVIEWPORT2 { // size 0x40
  f32 x;                     // 0x00
  f32 y;                     // 0x04
  f32 width;                 // 0x08
  f32 height;                // 0x0c
  f32 min_z;                 // 0x10
  f32 max_z;                 // 0x14
  f32 center_x;              // 0x18
  f32 center_y;              // 0x1c
  f32 clip_min_x;            // 0x20
  f32 clip_min_y;            // 0x24
  f32 clip_max_x;            // 0x28
  f32 clip_max_y;            // 0x2c
  f32 projection_scale_x;    // 0x30
  f32 projection_scale_y;    // 0x34
  f32 scissor_scale_x;       // 0x38
  f32 scissor_scale_y;       // 0x3c
} NUVIEWPORT2;

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a540
void NuVpSetCurrent2(NUVIEWPORT2 *viewport) {
  NuVpSetPosition2(viewport->x, viewport->y);
  NuVpSetSize2(viewport->width, viewport->height);
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).center_x = viewport->center_x;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).center_y = viewport->center_y;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_min_x = viewport->clip_min_x;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_min_y = viewport->clip_min_y;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_max_x = viewport->clip_max_x;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_max_y = viewport->clip_max_y;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).projection_scale_x =
      viewport->projection_scale_x;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).projection_scale_y =
      viewport->projection_scale_y;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).scissor_scale_x =
      viewport->scissor_scale_x;
  (*(NUVPCURRENT *)&vpCurrent_29e3ae0).scissor_scale_y =
      viewport->scissor_scale_y;
  vport_inval = 1;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a5e0
void NuVpGetCurrent2(NUVIEWPORT2 *viewport) {
  NuVpGetPosition2(&viewport->x, &viewport->y);
  NuVpGetSize2(&viewport->width, &viewport->height);
  viewport->center_x = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).center_x;
  viewport->center_y = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).center_y;
  viewport->clip_min_x = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_min_x;
  viewport->clip_min_y = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_min_y;
  viewport->clip_max_x = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_max_x;
  viewport->clip_max_y = (*(NUVPCURRENT *)&vpCurrent_29e3ae0).clip_max_y;
  viewport->projection_scale_x =
      (*(NUVPCURRENT *)&vpCurrent_29e3ae0).projection_scale_x;
  viewport->projection_scale_y =
      (*(NUVPCURRENT *)&vpCurrent_29e3ae0).projection_scale_y;
  viewport->scissor_scale_x =
      (*(NUVPCURRENT *)&vpCurrent_29e3ae0).scissor_scale_x;
  viewport->scissor_scale_y =
      (*(NUVPCURRENT *)&vpCurrent_29e3ae0).scissor_scale_y;
}

void NuVpUpdate(void);

struct VpUnk029e3ae0 {
  i32 x, y, width, height;
};

// FUNCTION: LEGOBATMAN 0x0071a690
f32 FUN_0071a690(f32 x) {
  x = x / (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).width;
  return x;
}

// FUNCTION: LEGOBATMAN 0x0071a6b0
f32 FUN_0071a6b0(f32 y) {
  y = y / (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).height;
  return y;
}

// FUNCTION: LEGOBATMAN 0x0071a6d0
f32 FUN_0071a6d0(f32 x) {
  x = (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).width * x +
      (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).x;
  return x;
}

// FUNCTION: LEGOBATMAN 0x0071a6f0
f32 FUN_0071a6f0(f32 y) {
  y = (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).height * y +
      (*(VpUnk029e3ae0 *)&vpCurrent_29e3ae0).y;
  return y;
}
// FUNCTION: LEGOBATMAN 0x0071a710
void FUN_0071a710(NUVPCURRENT *out) {
  if (out)
    *out = (*(NUVPCURRENT *)&g_unk009a7220);
}
// GLOBAL: LEGOBATMAN 0x029f19d8
extern NUMTX NuCameraScalingTemplate;

// FUNCTION: LEGOBATMAN 0x0071a730
void FUN_0071a730(NUMTX *out) {
  if (out)
    *out = NuCameraScalingTemplate;
}

// FUNCTION: LEGOBATMAN 0x0071a750
char *NuVpGetCurrentViewport(void) {
  return (char *)(VpUnk029e3ae0 *)&vpCurrent_29e3ae0;
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a760
void NuViewPortSet(f32 left, f32 top, f32 right, f32 bottom) {
  static NUVIEWPORT2 vp = {
      0.0f,  0.0f,  640.0f, 224.0f, 8388607.0f, 0.0f, 0.5f, 0.5f,
      0.01f, 0.01f, 0.99f,  0.99f,  0.0f,       0.0f, 0.0f, 0.0f,
  };
  vp.x = left;
  vp.y = top;
  vp.width = right - left;
  vp.height = bottom - top;
  NuVpSetCurrent2(&vp);
  NuVpUpdate();
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a7a0
void NuVpSetSourceRect(f32 left, f32 top, f32 right, f32 bottom) {
  f32 source_width = right - left;
  f32 source_height = bottom - top;
  f32 width = (f32)PS2_VREZ_W;
  f32 scaled_width = width / source_width * width;
  f32 height = (f32)PS2_VREZ_H;
  f32 scaled_height = height / source_height * height;
  f32 position_y = -top * (scaled_height / source_height) * 0.5;
  f32 position_x = -left * (scaled_width / source_width) * 0.5;
  NuVpSetPosition2(position_x, position_y);
  NuVpSetSize2(scaled_width, scaled_height);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a860
void NuVpSetDestRect(f32 left, f32 top, f32 right, f32 bottom) {
  NuVpSetPosition2(left, top);
  NuVpSetSize2(right - left, bottom - top);
}

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a8b0
void NuVpGetRegions(f32 *source_x, f32 *source_y, f32 *source_right,
                    f32 *source_bottom, f32 *dest_x, f32 *dest_y,
                    f32 *dest_right, f32 *dest_bottom) {
  *source_x =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).source_x;
  *source_y =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).source_y;
  *source_right =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).source_right;
  *source_bottom =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).source_bottom;
  *dest_x = (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).dest_x;
  *dest_y = (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).dest_y;
  *dest_right =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).dest_right;
  *dest_bottom =
      (*(RENDER_POST_VIEWPORT_PREFIX *)&RenderPostViewportPrefix).dest_bottom;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071a920
void RenderPostViewportReset(void) {
  f32 height = (f32)PS2_VREZ_H;
  f32 width = (f32)PS2_VREZ_W;
  NuVpSetRegions(0.0f, 0.0f, width, height, 0.0f, 0.0f, width, height);
}

extern i32 g_unk029dcd40;
// GLOBAL: LEGOBATMAN 0x029f19d4
extern i32 g_unk029f19d4;
// GLOBAL: LEGOBATMAN 0x029f1880
extern u32 g_unk029f1880;
void NuRndrRoundDownTo24(void);
void FUN_006ef3d0(i32 mode);

// FUNCTION: LEGOBATMAN 0x0071a970
void FUN_0071a970(u32 *p, i32 b) {
  ((void (*)(u32 *, i32))NuRndrRoundDownTo24)(p, b);
  g_unk029dcd40++;
  FUN_006ef3d0(0);
  g_unk029f19d4 = 0;
  g_unk029f1880 = (*p + 15) & ~15;
  *p = ((*p + 15) & ~15) + 0xc00;
}

struct RndrStripVtx_s;
i32 FUN_0071d6a0(RndrStripVtx_s *, void *, void *, i32);

struct PrimVtx_s {
  f32 x, y, z, c, u, v;
};
struct PrimStream_s {
  union {
    PrimVtx_s *vertex_ptr;
    u32 addr;
  };
};
extern struct Unk029dcd34 **g_unk029dcd34;
extern i32 g_unk029dcd38;
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material, struct DLMtx *world_matrix);
extern u8 g_unk029dcc13;
void NuPrimFlushCount2(void);

#define OCC_POS(p)                                                             \
  {                                                                            \
    f32 py = (p)->y;                                                           \
    f32 pz = (p)->z;                                                           \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = (p)->x;                   \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = py;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = pz;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;                             \
    g_unk029dcd38++;                                                           \
  }

// FUNCTION: LEGOBATMAN 0x0071a9c0
void OccluderDrawTriangle(NUVEC *a, NUVEC *b, NUVEC *c, i32 colour) {
  i32 packed = colour;
  FUN_006f5cc0(12, 5, 0, 0);
  NuPrim2DAddCLR(packed);
  OCC_POS(a);
  NuPrim2DAddCLR(packed);
  OCC_POS(b);
  NuPrim2DAddCLR(packed);
  OCC_POS(c);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x0071aac0
void OccluderDrawTriangleOutline(f32 *a, f32 *b, f32 *c, i32 colour) {
  i32 packed = colour;
  FUN_006f5cc0(15, 5, 0, 0);
  NuPrim2DAddCLR(packed);
  OCC_POS((PrimVtx_s *)a);
  NuPrim2DAddCLR(packed);
  OCC_POS((PrimVtx_s *)b);
  NuPrim2DAddCLR(packed);
  OCC_POS((PrimVtx_s *)c);
  NuPrim2DAddCLR(packed);
  OCC_POS((PrimVtx_s *)a);
  NuPrimFlushCount2();
}
// FUNCTION: LEGOBATMAN 0x0071ac10
void FUN_0071ac10(NUVEC *points, u32 count, i32 colour, i32 closed) {
  i32 packed = colour;
  FUN_006f5cc0(15, 5, 0, 0);
  for (u32 i = 0; i < count; i++) {
    NuPrim2DAddCLR(packed);
    OCC_POS(&points[i]);
  }
  if (closed) {
    NuPrim2DAddCLR(packed);
    OCC_POS(&points[0]);
  }
  NuPrimFlushCount2();
}

void FUN_006f5b20(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material);
void NuPrim2DAddXYZ(f32 x, f32 y, f32 z);
void NuPrimFlushCount(void);

struct RndrLineVtx2d_s {
  f32 x, y;
  char pad0[8];
  u32 colour;
  f32 u, v;
};

// FUNCTION: LEGOBATMAN 0x0071ace0
void FUN_0071ace0(i32 x0, i32 y0, i32 x1, i32 y1, u32 colour, void *material) {
  u32 packed = colour;
  PrimVtx_s *o;
  FUN_006f5b20(14, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(packed);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ((f32)(x0 * 0.0625), (f32)(y0 * 0.0625), 0.0f);
  NuPrim2DAddCLR(packed);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  NuPrim2DAddXYZ((f32)(x1 * 0.0625), (f32)(y1 * 0.0625), 0.0f);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071ad90
extern "C" i32 NuRndrLine2d(RndrLineVtx2d_s *vertices, void *material) {
  f32 u;
  f32 v;
  PrimVtx_s *o;
  FUN_006f5b20(14, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(vertices[0].colour);
  v = vertices[0].v;
  u = vertices[0].u;
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u;
  o->v = v;
  NuPrim2DAddXYZ(vertices[0].x, vertices[0].y, 0.0f);
  NuPrim2DAddCLR(vertices[1].colour);
  v = vertices[1].v;
  u = vertices[1].u;
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u;
  o->v = v;
  NuPrim2DAddXYZ(vertices[1].x, vertices[1].y, 0.0f);
  NuPrimFlushCount();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0071ae30
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0,
                           f32 v0, f32 u1, f32 v1, u32 colour, void *material) {
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v0;
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x, y, z);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v1;
  NuPrim2DAddCLR(colour);
  y += height;
  x += width;
  NuPrim2DAddXYZ(x, y, z);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071aee0
extern "C" void NuRndrRect2d(f32 x, f32 y, f32 z, f32 width, f32 height,
                             u32 colour, void *material) {
  PrimVtx_s *o;
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(x, y, z);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  NuPrim2DAddXYZ(x + width, y + height, z);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071af80
void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colour);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b050
void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0,
                           f32 v0, f32 u1, f32 v1, u32 colour, void *material) {
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v0;
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(x, y, 0.0f);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v1;
  NuPrim2DAddCLR(colour);
  y += height;
  x += width;
  NuPrim2DAddXYZ(x, y, 0.0f);
  NuPrimFlushCount();
}

struct RndrVtx3d_s {
  f32 x, y, z;
  char pad0[0xc];
  u32 colour;
  f32 u, v;
};

// FUNCTION: LEGOBATMAN 0x0071b100
void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                     u32 colour, void *material) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v0;
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v1;
  NuPrim2DAddCLR(colour);
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b1e0
i32 FUN_0071b1e0(f32 *p, void *material, i32 count) {
  FUN_006f5b20(14, 7, (struct PrimMtl *)material);
  for (i32 i = 0; i < count; i++) {
    NuPrim2DAddCLR(0xffffffff);
    PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
    o->u = 0.0f;
    o->v = 0.0f;
    NuPrim2DAddXYZ(p[0] * 0.0625, p[1] * 0.0625, 0.0f);
    p += 7;
  }
  NuPrimFlushCount();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0071b270
void FUN_0071b270(i32 x, i32 y, i32 w, i32 h, u32 colour, void *material) {
  f64 k = 0.0625;
  f32 fx = (f32)(x * k);
  f32 fy = (f32)(y * k);
  f32 fw = (f32)(w * k);
  f32 fh = (f32)(h * k);
  PrimVtx_s *o;
  FUN_006f5b20(15, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx + fw, fy, 0.0f);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  NuPrim2DAddXYZ(fx + fw, fy + fh, 0.0f);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 1.0f;
  NuPrim2DAddXYZ(fx, fy + fh, 0.0f);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b3d0
void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours,
                       void *material) {
  f32 sx = (f32)((f64)x * 0.0625);
  f32 sy = (f64)y * 0.0625;
  f32 sw = (f64)w * 0.0625;
  f32 sh = (f64)h * 0.0625;
  PrimVtx_s *vertex;
  FUN_006f5b20(13, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colours[0]);
  vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  vertex->u = 0.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(sx, sy, 0.0f);
  NuPrim2DAddCLR(colours[1]);
  vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  vertex->u = 1.0f;
  vertex->v = 0.0f;
  NuPrim2DAddXYZ(sx + sw, sy, 0.0f);
  NuPrim2DAddCLR(colours[2]);
  vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  vertex->u = 0.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(sx, sy + sh, 0.0f);
  NuPrim2DAddCLR(colours[3]);
  vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  vertex->u = 1.0f;
  vertex->v = 1.0f;
  NuPrim2DAddXYZ(sx + sw, sy + sh, 0.0f);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b500
i32 NuRndrLine3d(RndrVtx3d_s *vertices, void *material, void *matrix) {
  FUN_006f5cc0(14, 7, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(vertices[0].colour);
  {
    f32 u = vertices[0].u;
    f32 v = vertices[0].v;
    PrimVtx_s *output = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
    output->u = u;
    output->v = v;
    f32 x = vertices[0].x;
    f32 y = vertices[0].y;
    f32 z = vertices[0].z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;
    ++g_unk029dcd38;
  }
  NuPrim2DAddCLR(vertices[1].colour);
  {
    f32 u = vertices[1].u;
    f32 v = vertices[1].v;
    PrimVtx_s *output = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
    output->u = u;
    output->v = v;
    f32 x = vertices[1].x;
    f32 y = vertices[1].y;
    f32 z = vertices[1].z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;
    ++g_unk029dcd38;
  }
  NuPrimFlushCount2();
  return 1;
}

#define GRID_VTX(vx, vy, vz)                                                   \
  {                                                                            \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = (vx);                     \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = (vy);                     \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = (vz);                     \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;                             \
    g_unk029dcd38++;                                                           \
  }

// FUNCTION: LEGOBATMAN 0x0071b5e0
void FUN_0071b5e0(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, u32 colour) {
  FUN_006f5cc0(14, 5, NULL, (struct DLMtx *)&numtx_identity.m00);
  NuPrim2DAddCLR(colour);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 0.0f;
  o->v = 0.0f;
  GRID_VTX(x0, y0, z0);
  NuPrim2DAddCLR(colour);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = 1.0f;
  o->v = 1.0f;
  GRID_VTX(x1, y1, z1);
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x0071b680
void NuRndrLine3dDbg(f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1,
                     i32 colour) {
  FUN_006f5cc0(14, 5, NULL, (struct DLMtx *)&numtx_identity.m00);
  NuPrim2DAddCLR(colour);
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x0;
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y0;
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z0;
  *(u32 *)(PrimStream_s *)g_unk029dcd34 += 0x18;
  ++g_unk029dcd38;
  NuPrim2DAddCLR(colour);
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x1;
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y1;
  ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z1;
  *(u32 *)(PrimStream_s *)g_unk029dcd34 += 0x18;
  ++g_unk029dcd38;
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x0071b710
void FUN_0071b710(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1, f32 v1,
                  u32 colour, void *material, i32 z) {
  f32 fx = (f32)(x * 0.0625);
  f32 fy = (f32)(y * 0.0625);
  f32 fz = (f32)(z * 5.960465188081798e-08);
  FUN_006f5b20(16, 7, (struct PrimMtl *)material);
  PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v0;
  NuPrim2DAddCLR(colour);
  NuPrim2DAddXYZ(fx, fy, fz);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v1;
  NuPrim2DAddCLR(colour);
  fy = (f32)(h * 0.0625) + fy;
  fx = (f32)(w * 0.0625) + fx;
  NuPrim2DAddXYZ(fx, fy, fz);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b800
void FUN_0071b800(i32 *pos, f32 *uv, i32 count, u32 colour, void *material) {
  i32 i;
  i32 component;
  FUN_006f5b20(14, 7, (struct PrimMtl *)material);
  for (i = 0, component = 0; i < count; ++i, component += 2) {
    NuPrim2DAddCLR(colour);
    if (uv != NULL) {
      f32 v = uv[component + 1];
      PrimVtx_s *vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
      vertex->u = uv[component];
      vertex->v = v;
    }
    NuPrim2DAddXYZ((f64)pos[component] * 0.0625,
                   (f64)pos[component + 1] * 0.0625, 0.0f);
  }
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071b8c0
void FUN_0071b8c0(i32 *pos, f32 *uv, i32 count, u32 colour, void *material) {
  i32 i;
  i32 component;
  FUN_006f5b20(13, 7, (struct PrimMtl *)material);
  for (i = 0, component = 0; i < count; ++i, component += 2) {
    NuPrim2DAddCLR(colour);
    if (uv != NULL) {
      f32 v = uv[component + 1];
      PrimVtx_s *vertex = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
      vertex->u = uv[component];
      vertex->v = v;
    }
    NuPrim2DAddXYZ((f64)pos[component] * 0.0625,
                   (f64)pos[component + 1] * 0.0625, 0.0f);
  }
  NuPrimFlushCount();
}

void AnimationDiagnosticNoOp(void);

// FUNCTION: LEGOBATMAN 0x0071b980
void Unk_0071b980(void) { AnimationDiagnosticNoOp(); }

// FUNCTION: LEGOBATMAN 0x0071b990
void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0, f32 u1,
                         f32 v1, u32 *colours, numtl_s *material) {
  f64 k = 0.0625;
  f32 fx = (f32)(x * k);
  f32 fy = (f32)(y * k);
  f32 fw = (f32)(w * k);
  f32 fh = (f32)(h * k);
  PrimVtx_s *o;
  FUN_006f5b20(13, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colours[0]);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v0;
  NuPrim2DAddXYZ(fx, fy, 0.0f);
  NuPrim2DAddCLR(colours[1]);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v0;
  NuPrim2DAddXYZ(fx + fw, fy, 0.0f);
  NuPrim2DAddCLR(colours[2]);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u0;
  o->v = v1;
  NuPrim2DAddXYZ(fx, fy + fh, 0.0f);
  NuPrim2DAddCLR(colours[3]);
  o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
  o->u = u1;
  o->v = v1;
  NuPrim2DAddXYZ(fx + fw, fy + fh, 0.0f);
  NuPrimFlushCount();
}

#define SET_COLOUR_INLINE(col)                                                 \
  if (g_unk029dcc13) {                                                         \
    *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =                  \
        (((col) & 0xff) << 16) + ((col) & 0xff000000) +                        \
        (((col) >> 16) & 0xff) + ((col) & 0xff00);                             \
  } else {                                                                     \
    *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =                  \
        (((col) & 0xfe) << 15) + ((col) & 0xff000000) +                        \
        (((col) >> 1) & 0x7f00) + (((col) >> 17) & 0x7f);                      \
  }

// FUNCTION: LEGOBATMAN 0x0071bae0
void FUN_0071bae0(i32 x, i32 y, i32 w, i32 h, u32 *colours, void *material,
                  i32 z) {
  f64 k = 0.0625;
  f32 fx = (f32)(x * k);
  f32 fy = (f32)(y * k);
  f32 fw = (f32)(w * k);
  f32 fh = (f32)(h * k);
  f32 fz = (f32)(z * (f64)(1.0f / 16777215.0f));
  FUN_006f5b20(13, 7, (struct PrimMtl *)material);
  NuPrim2DAddCLR(colours[0]);
  NuPrim2DAddXYZ(fx, fy, fz);
  NuPrim2DAddCLR(colours[1]);
  NuPrim2DAddXYZ(fx + fw, fy, fz);
  NuPrim2DAddCLR(colours[2]);
  NuPrim2DAddXYZ(fx, fy + fh, fz);
  NuPrim2DAddCLR(colours[3]);
  NuPrim2DAddXYZ(fx + fw, fy + fh, fz);
  NuPrimFlushCount();
}

// FUNCTION: LEGOBATMAN 0x0071bbf0
void NuRndrSphereMtx(void *matrix, u32 colour, i32 segments, void *material) {
  f32 step = (f32)(65536.0 / segments);
  f32 theta = 0.0f;
  i32 ring;
  i32 i;
  f32 angle;
  f32 radius;
  FUN_006f5cc0(15, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  for (ring = 0; ring < segments / 2; ++ring) {
    i32 t = (i32)theta;
    f32 sin_theta = NuSinApprox(t);
    f32 cos_theta = NuCosApprox(t);
    angle = 0.0f;
    for (i = 0; i <= segments; ++i) {
      i32 a = (i32)angle;
      radius = NuSinApprox(a);
      SET_COLOUR_INLINE(colour)
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = radius * sin_theta;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = NuCosApprox(a);
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = radius * cos_theta;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;
      g_unk029dcd38++;
      angle += step;
    }
    theta += step;
  }
  NuPrimFlushCount2();
  theta = step;
  for (ring = 1; ring < segments / 2; ++ring) {
    i32 t = (i32)theta;
    radius = NuSinApprox(t);
    f32 y = NuCosApprox(t);
    angle = 0.0f;
    FUN_006f5cc0(15, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
    for (i = 0; i <= segments; ++i) {
      i32 a;
      SET_COLOUR_INLINE(colour)
      a = (i32)angle;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = NuSinApprox(a) * radius;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = NuCosApprox(a) * radius;
      ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;
      g_unk029dcd38++;
      angle += step;
    }
    NuPrimFlushCount2();
    theta += step;
  }
}

#define BOX_VTX(px, py_, pz_)                                                  \
  NuPrim2DAddCLR(packed);                                                      \
  {                                                                            \
    f32 py = (py_);                                                            \
    f32 pz = (pz_);                                                            \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = (px);                     \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = py;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = pz;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;                             \
    g_unk029dcd38++;                                                           \
  }

// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x0071bef0
void NuRndrBoundingBox(NUVEC *minimum, NUVEC *maximum, NUMTX *matrix,
                       u32 colour) {
  u32 packed = colour;
  FUN_006f5cc0(15, 5, 0, (struct DLMtx *)matrix);
  BOX_VTX(minimum->x, minimum->y, minimum->z)
  BOX_VTX(minimum->x, maximum->y, minimum->z)
  BOX_VTX(maximum->x, maximum->y, minimum->z)
  BOX_VTX(maximum->x, minimum->y, minimum->z)
  BOX_VTX(minimum->x, minimum->y, minimum->z)
  BOX_VTX(minimum->x, minimum->y, maximum->z)
  BOX_VTX(minimum->x, maximum->y, maximum->z)
  BOX_VTX(maximum->x, maximum->y, maximum->z)
  BOX_VTX(maximum->x, minimum->y, maximum->z)
  BOX_VTX(minimum->x, minimum->y, maximum->z)
  NuPrimFlushCount2();
  FUN_006f5cc0(14, 5, 0, (struct DLMtx *)matrix);
  BOX_VTX(minimum->x, maximum->y, minimum->z)
  BOX_VTX(minimum->x, maximum->y, maximum->z)
  BOX_VTX(maximum->x, maximum->y, minimum->z)
  BOX_VTX(maximum->x, maximum->y, maximum->z)
  BOX_VTX(maximum->x, minimum->y, minimum->z)
  BOX_VTX(maximum->x, minimum->y, maximum->z)
  NuPrimFlushCount2();
}

struct __declspec(align(16)) BoxCorner {
  f32 x, y, z, w;
};
// GLOBAL: LEGOBATMAN 0x00897b60
extern const u16 cubeEdgeIndices[12][2];
struct InitMtl;
extern InitMtl *g_unk029e3c5c;
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);

// FUNCTION: LEGOBATMAN 0x0071c380
void FUN_0071c380(NUVEC *min, NUVEC *max, numtx_s *matrix, u32 colour) {
  BoxCorner corners[8];
  numtx_s copy;
  i32 i;
  corners[0].x = min->x;
  corners[0].y = min->y;
  corners[0].z = min->z;
  corners[0].w = 1.0f;
  corners[1].x = min->x;
  corners[1].y = max->y;
  corners[1].z = min->z;
  corners[1].w = 1.0f;
  corners[2].x = max->x;
  corners[2].y = max->y;
  corners[2].z = min->z;
  corners[2].w = 1.0f;
  corners[3].x = max->x;
  corners[3].y = min->y;
  corners[3].z = min->z;
  corners[3].w = 1.0f;
  corners[4].x = min->x;
  corners[4].y = min->y;
  corners[4].z = max->z;
  corners[4].w = 1.0f;
  corners[5].x = min->x;
  corners[5].y = max->y;
  corners[5].z = max->z;
  corners[5].w = 1.0f;
  corners[6].x = max->x;
  corners[6].y = max->y;
  corners[6].z = max->z;
  corners[6].w = 1.0f;
  corners[7].x = max->x;
  corners[7].y = min->y;
  corners[7].z = max->z;
  corners[7].w = 1.0f;
  for (i = 0; i < 8; ++i) {
    corners[i].w = 1.0f;
    copy.m00 = matrix->m00;
    copy.m01 = matrix->m01;
    copy.m02 = matrix->m02;
    copy.m03 = matrix->m03;
    copy.m10 = matrix->m10;
    copy.m11 = matrix->m11;
    copy.m12 = matrix->m12;
    copy.m13 = matrix->m13;
    copy.m20 = matrix->m20;
    copy.m21 = matrix->m21;
    copy.m22 = matrix->m22;
    copy.m23 = matrix->m23;
    copy.m30 = matrix->m30;
    copy.m31 = matrix->m31;
    copy.m32 = matrix->m32;
    copy.m33 = matrix->m33;
    NuVecMtxTransform((nuvec_s *)&corners[i], (nuvec_s *)&corners[i], &copy);
  }
  FUN_006f5cc0(12, 5, (struct PrimMtl *)g_unk029e3c5c, 0);
  u32 alpha = colour & 0xff000000;
  i32 off = 0;
  do {
    u16 idx = *(u16 *)((u8 *)g_unk00897b18 + off);
    if (g_unk029dcc13) {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =
          ((colour & 0xff) << 16) + alpha + ((colour >> 16) & 0xff) +
          (colour & 0xff00);
    } else {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =
          ((colour & 0xfe) << 15) + alpha + ((colour >> 1) & 0x7f00) +
          ((colour >> 17) & 0x7f);
    }
    OCC_POS(&corners[(i16)idx]);
    off += 2;
  } while (off != 0x48);
  NuPrimFlushCount2();
  FUN_006f5cc0(14, 5, (struct PrimMtl *)g_unk029e3c5c, 0);
  off = 0;
  do {
    u16 idx = *(u16 *)((u8 *)cubeEdgeIndices + off);
    if (g_unk029dcc13) {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0xffffffff;
    } else {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0xff7f7f7f;
    }
    OCC_POS(&corners[(i16)idx]);
    off += 2;
  } while (off != 0x30);
  NuPrimFlushCount2();
}

#define ScaleCornerTo(out, v, s)                                               \
  do {                                                                         \
    BoxCorner t;                                                               \
    t.x = (v)->x * (s);                                                        \
    t.y = (v)->y * (s);                                                        \
    t.z = (v)->z * (s);                                                        \
    (out)->x = t.x;                                                            \
    (out)->y = t.y;                                                            \
    (out)->z = t.z;                                                            \
    (out)->w = t.w;                                                            \
  } while (0)

// FUNCTION: LEGOBATMAN 0x0071c6c0
void FUN_0071c6c0(numtx_s *matrix, f32 fov, f32 aspect, f32 near_dist,
                  f32 far_dist, u32 colour) {
  BoxCorner corners[8];
  numtx_s copy;
  i32 i;
  i32 off;
  f32 half = fov * 0.5;
  i32 angle = (i32)(half * 182.04444885253906);
  f32 y = NuSinApprox(angle) * near_dist / NuCosApprox(angle);
  f32 x = y * aspect;
  f32 scale = far_dist / near_dist;
  corners[0].x = -x;
  corners[0].y = -y;
  corners[0].z = near_dist;
  corners[0].w = 1.0f;
  corners[1].x = -x;
  corners[1].y = y;
  corners[1].z = near_dist;
  corners[1].w = 1.0f;
  corners[2].x = x;
  corners[2].y = y;
  corners[2].z = near_dist;
  corners[2].w = 1.0f;
  corners[3].x = x;
  corners[3].y = -y;
  corners[3].z = near_dist;
  corners[3].w = 1.0f;
  ScaleCornerTo(&corners[4], &corners[0], scale);
  ScaleCornerTo(&corners[5], &corners[1], scale);
  ScaleCornerTo(&corners[6], &corners[2], scale);
  ScaleCornerTo(&corners[7], &corners[3], scale);
  for (i = 0; i < 8; ++i) {
    corners[i].w = 1.0f;
    copy.m00 = matrix->m00;
    copy.m01 = matrix->m01;
    copy.m02 = matrix->m02;
    copy.m03 = matrix->m03;
    copy.m10 = matrix->m10;
    copy.m11 = matrix->m11;
    copy.m12 = matrix->m12;
    copy.m13 = matrix->m13;
    copy.m20 = matrix->m20;
    copy.m21 = matrix->m21;
    copy.m22 = matrix->m22;
    copy.m23 = matrix->m23;
    copy.m30 = matrix->m30;
    copy.m31 = matrix->m31;
    copy.m32 = matrix->m32;
    copy.m33 = matrix->m33;
    NuVecMtxTransform((nuvec_s *)&corners[i], (nuvec_s *)&corners[i], &copy);
  }
  FUN_006f5cc0(12, 5, (struct PrimMtl *)g_unk029e3c5c, 0);
  u32 alpha = colour & 0xff000000;
  off = 0;
  do {
    u16 idx = *(u16 *)((u8 *)g_unk00898250 + off);
    if (g_unk029dcc13) {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =
          ((colour & 0xff) << 16) + alpha + ((colour >> 16) & 0xff) +
          (colour & 0xff00);
    } else {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c =
          ((colour & 0xfe) << 15) + alpha + ((colour >> 1) & 0x7f00) +
          ((colour >> 17) & 0x7f);
    }
    OCC_POS(&corners[(i16)idx]);
    off += 2;
  } while (off != 0x48);
  NuPrimFlushCount2();
  FUN_006f5cc0(14, 5, (struct PrimMtl *)g_unk029e3c5c, 0);
  off = 0;
  do {
    u16 idx = *(u16 *)((u8 *)g_unk00898220 + off);
    if (g_unk029dcc13) {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0xffffffff;
    } else {
      *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0xff7f7f7f;
    }
    OCC_POS(&corners[(i16)idx]);
    off += 2;
  } while (off != 0x30);
  NuPrimFlushCount2();
}

#define AXP(X, Y, Z)                                                           \
  {                                                                            \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = (X);                      \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = (Y);                      \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = (Z);                      \
    *(u32 *)(PrimStream_s *)g_unk029dcd34 += 0x18;                             \
    ++g_unk029dcd38;                                                           \
  }

// FUNCTION: LEGOBATMAN 0x0071cb10
void NuRndrAxisBright(void *matrix, f32 length, i32 brightness) {
  f32 base = length * 0.8f;
  f32 width = length * 0.1f;
  i32 red = (i32)(0xff000000u | (brightness & 0xff));
  i32 green = (i32)(0xff000000u | ((brightness & 0xff) << 8));
  i32 blue = (i32)(0xff000000u | ((brightness & 0xff) << 16));
  FUN_006f5cc0(14, 5, NULL, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(red);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(red);
  AXP(length, 0, 0)
  NuPrim2DAddCLR(green);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(green);
  AXP(0, length, 0)
  NuPrim2DAddCLR(blue);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(blue);
  AXP(0, 0, length)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, NULL, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(red);
  AXP(base, -width, 0)
  NuPrim2DAddCLR(red);
  AXP(length, 0, 0)
  NuPrim2DAddCLR(red);
  AXP(base, width, 0)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, NULL, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(green);
  AXP(0, base, width)
  NuPrim2DAddCLR(green);
  AXP(0, length, 0)
  NuPrim2DAddCLR(green);
  AXP(0, base, -width)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, NULL, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(blue);
  AXP(0, width, base)
  NuPrim2DAddCLR(blue);
  AXP(0, 0, length)
  NuPrim2DAddCLR(blue);
  AXP(0, -width, base)
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x0071cea0
void NuRndrAxisArrowsMtx(void *matrix, f32 length, void *material) {
  f32 base = length * 0.8f;
  f32 width = length * 0.1f;
  FUN_006f5cc0(14, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(0xff0000ff);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(0xff0000ff);
  AXP(length, 0, 0)
  NuPrim2DAddCLR(0xff00ff00);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(0xff00ff00);
  AXP(0, length, 0)
  NuPrim2DAddCLR(0xffff0000);
  AXP(0, 0, 0)
  NuPrim2DAddCLR(0xffff0000);
  AXP(0, 0, length)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(0xff0000ff);
  AXP(base, -width, 0)
  NuPrim2DAddCLR(0xff0000ff);
  AXP(length, 0, 0)
  NuPrim2DAddCLR(0xff0000ff);
  AXP(base, width, 0)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(0xff00ff00);
  AXP(0, base, width)
  NuPrim2DAddCLR(0xff00ff00);
  AXP(0, length, 0)
  NuPrim2DAddCLR(0xff00ff00);
  AXP(0, base, -width)
  NuPrimFlushCount2();
  FUN_006f5cc0(15, 5, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  NuPrim2DAddCLR(0xffff0000);
  AXP(0, width, base)
  NuPrim2DAddCLR(0xffff0000);
  AXP(0, 0, length)
  NuPrim2DAddCLR(0xffff0000);
  AXP(0, -width, base)
  NuPrimFlushCount2();
}

// FUNCTION: LEGOBATMAN 0x0071d230
extern "C" void NuRndrGrid(NUVEC *centre, NUVEC *size, i32 columns, i32 rows) {
  numtx_s matrix = numtx_identity;
  f32 dx;
  f32 dz;
  f32 pos;
  i32 i;
  matrix.m30 = centre->x;
  matrix.m31 = 0.0f;
  matrix.m32 = centre->z;
  matrix.m00 = (f32)(size->x * 0.5);
  matrix.m11 = 1.0f;
  matrix.m22 = (f32)(size->z * 0.5);
  dx = (f32)(2.0 / columns);
  dz = (f32)(2.0 / rows);
  FUN_006f5cc0(14, 5, NULL, (struct DLMtx *)&matrix);
  pos = -1.0f;
  for (i = 0; i <= columns; ++i) {
    NuPrim2DAddCLR(0xff00ff00);
    GRID_VTX(pos, 0.0f, -1.0f);
    NuPrim2DAddCLR(0xff00ff00);
    GRID_VTX(pos, 0.0f, 1.0f);
    pos += dx;
  }
  pos = -1.0f;
  for (i = 0; i <= rows; ++i) {
    SET_COLOUR_INLINE(0xff00ff00);
    GRID_VTX(-1.0f, 0.0f, pos);
    SET_COLOUR_INLINE(0xff00ff00);
    GRID_VTX(1.0f, 0.0f, pos);
    pos += dz;
  }
  NuPrimFlushCount2();
}

struct RndrStripVtx_s {
  NUVEC position;
  NUVEC normal;
  u32 colour;
  f32 u, v;
};

// FUNCTION: LEGOBATMAN 0x0071d6a0
i32 FUN_0071d6a0(RndrStripVtx_s *vertices, void *material, void *matrix,
                 i32 count) {
  i32 i;
  if (count == 0) {
    return 1;
  }
  FUN_006f5cc0(13, 7, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  for (i = 0; i < count; ++i) {
    PrimVtx_s *output;
    f32 u;
    f32 v;
    f32 x;
    f32 y;
    f32 z;
    NuPrim2DAddCLR(vertices[i].colour);
    u = vertices[i].u;
    v = vertices[i].v;
    output = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
    output->u = u;
    output->v = v;
    x = vertices[i].position.x;
    y = vertices[i].position.y;
    z = vertices[i].position.z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z;
    ((PrimStream_s *)g_unk029dcd34)->addr += sizeof(PrimVtx_s);
    ++g_unk029dcd38;
  }
  NuPrimFlushCount2();
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0071d740
i32 NuRndrTriStrip3dClip(void *vertices, i32 count, void *matrix,
                         void *material) {
  return FUN_0071d6a0((RndrStripVtx_s *)vertices, material, matrix, count);
}

// FUNCTION: LEGOBATMAN 0x0071d760
extern "C" i32 NuRndrTri3dClip(RndrVtx3d_s *vertices, i32 count, void *matrix,
                               void *material) {
  i32 i;
  if (count == 0) {
    return 1;
  }
  FUN_006f5cc0(12, 7, (struct PrimMtl *)material, (struct DLMtx *)matrix);
  for (i = 0; i < count; ++i) {
    PrimVtx_s *o;
    f32 u;
    f32 v;
    f32 x;
    f32 y;
    f32 z;
    NuPrim2DAddCLR(vertices[i].colour);
    u = vertices[i].u;
    v = vertices[i].v;
    o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
    o->u = u;
    o->v = v;
    x = vertices[i].x;
    y = vertices[i].y;
    z = vertices[i].z;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = x;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = y;
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = z;
    ((PrimStream_s *)g_unk029dcd34)->addr += sizeof(PrimVtx_s);
    ++g_unk029dcd38;
  }
  NuPrimFlushCount2();
  return 1;
}

extern "C" f32 NuFsqrt(f32 f);
// FUNCTION: LEGOBATMAN 0x0071d800
void NuRndrSphere(NUVEC *centre, f32 radius, i32 colour, f32 vertical_scale) {
  f64 radius_squared = radius * radius;
  i32 band;
  i32 angle;
  for (band = 0; band < 8; ++band) {
    f32 lower_radius;
    f32 upper_radius;
    f32 lower_y;
    f32 upper_y;
    if (band < 4) {
      lower_radius = NuSinApprox(band * 4096) * radius;
    } else {
      lower_radius = NuSinApprox((8 - band) * 4096) * radius;
    }
    if (band < 3) {
      upper_radius = NuSinApprox((band + 1) * 4096) * radius;
    } else {
      upper_radius = NuSinApprox((7 - band) * 4096) * radius;
    }
    lower_y = NuFsqrt((f32)(radius_squared - lower_radius * lower_radius)) *
              vertical_scale;
    upper_y = NuFsqrt((f32)(radius_squared - upper_radius * upper_radius)) *
              vertical_scale;
    if (band > 4) {
      lower_y = -lower_y;
    }
    if (band > 3) {
      upper_y = -upper_y;
    }
    lower_y += centre->y;
    upper_y += centre->y;
    for (angle = 0; angle < 65536; angle += 2048) {
      NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y,
                      centre->z + lower_radius * NuSinApprox(angle),
                      centre->x + upper_radius * NuCosApprox(angle), upper_y,
                      centre->z + upper_radius * NuSinApprox(angle), colour);
      NuRndrLine3dDbg(
          centre->x + lower_radius * NuCosApprox(angle), lower_y,
          centre->z + lower_radius * NuSinApprox(angle),
          centre->x + lower_radius * NuCosApprox(angle + 2048), lower_y,
          centre->z + lower_radius * NuSinApprox(angle + 2048), colour);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071da70
void NuRndrSphereEx(NUVEC *centre, f32 radius, i32 colour, f32 vertical_scale,
                    i32 angle_step) {
  f64 radius_squared = radius * radius;
  i32 band;
  i32 angle;
  for (band = 0; band < 8; ++band) {
    f32 lower_radius;
    f32 upper_radius;
    f32 lower_y;
    f32 upper_y;
    if (band < 4) {
      lower_radius = NuSinApprox(band * 4096) * radius;
    } else {
      lower_radius = NuSinApprox((8 - band) * 4096) * radius;
    }
    if (band < 3) {
      upper_radius = NuSinApprox((band + 1) * 4096) * radius;
    } else {
      upper_radius = NuSinApprox((7 - band) * 4096) * radius;
    }
    lower_y = NuFsqrt((f32)(radius_squared - lower_radius * lower_radius)) *
              vertical_scale;
    upper_y = NuFsqrt((f32)(radius_squared - upper_radius * upper_radius)) *
              vertical_scale;
    if (band > 4) {
      lower_y = -lower_y;
    }
    if (band > 3) {
      upper_y = -upper_y;
    }
    lower_y += centre->y;
    upper_y += centre->y;
    for (angle = 0; angle < 65536; angle += angle_step) {
      NuRndrLine3dDbg(centre->x + lower_radius * NuCosApprox(angle), lower_y,
                      centre->z + lower_radius * NuSinApprox(angle),
                      centre->x + upper_radius * NuCosApprox(angle), upper_y,
                      centre->z + upper_radius * NuSinApprox(angle), colour);
      NuRndrLine3dDbg(
          centre->x + lower_radius * NuCosApprox(angle), lower_y,
          centre->z + lower_radius * NuSinApprox(angle),
          centre->x + lower_radius * NuCosApprox(angle + angle_step), lower_y,
          centre->z + lower_radius * NuSinApprox(angle + angle_step), colour);
    }
  }
}

// Same layout as RndrVtx3d_s, without its char array (which would add a
// security cookie).
struct Unk71dce0Vtx {
  f32 x, y, z;
  u32 pad0[3];
  u32 colour;
  f32 u, v;
};

// FUNCTION: LEGOBATMAN 0x0071dce0
void FUN_0071dce0(f32 x, f32 y, f32 z, f32 size) {
  Unk71dce0Vtx line[2];
  line[0].colour = 0xffffffff;
  line[1].colour = 0xffffffff;
  line[0].x = x - size;
  line[0].y = y;
  line[0].z = z;
  line[1].x = x + size;
  line[1].y = y;
  line[1].z = z;
  NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
  line[0].x = x;
  line[0].y = y - size;
  line[0].z = z;
  line[1].x = x;
  line[1].y = y + size;
  line[1].z = z;
  NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
  line[0].x = x;
  line[0].y = y;
  line[0].z = z - size;
  line[1].x = x;
  line[1].y = y;
  line[1].z = z + size;
  NuRndrLine3d((RndrVtx3d_s *)line, 0, 0);
}

void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag);

// FUNCTION: LEGOBATMAN 0x007328a0
void FUN_007328a0(nuvec_s *p_, f32 r, i32 a, u16 b, u16 c, u16 d) {
  f32 *p = (f32 *)p_;
  FUN_0071ddc0(p, r, a, b, c, d, 0);
}

// FUNCTION: LEGOBATMAN 0x0071ddc0
void FUN_0071ddc0(f32 *p, f32 r, u16 a, u16 b, u16 c, u16 d, int flag) {
  struct E {
    u32 x, y, z;
    f32 r;
    u16 a, b, c, d;
  };
  if (flag == 0 && FUN_00716930((nuvec_s *)p, 1, 0) != 0) {
    return;
  }
  if (g_unk029f19d4 < 0x80) {
    E *e = &((E *)g_unk029f1880)[g_unk029f19d4];
    e->x = ((u32 *)p)[0];
    e->y = ((u32 *)p)[1];
    e->z = ((u32 *)p)[2];
    ((E *)g_unk029f1880)[g_unk029f19d4].r = r;
    ((E *)g_unk029f1880)[g_unk029f19d4].a = a;
    ((E *)g_unk029f1880)[g_unk029f19d4].b = b;
    ((E *)g_unk029f1880)[g_unk029f19d4].c = c;
    ((E *)g_unk029f1880)[g_unk029f19d4].d = d;
    g_unk029f19d4++;
  }
}

#define MARKER_UV(pu, pv)                                                      \
  {                                                                            \
    PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;                \
    o->u = (pu);                                                               \
    o->v = (pv);                                                               \
  }

#define MARKER_VTX(corner)                                                     \
  {                                                                            \
    f32 px = e->x + (corner)[0];                                               \
    f32 py = e->y + (corner)[1];                                               \
    f32 pz = e->z + (corner)[2];                                               \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->x = px;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->y = py;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr->z = pz;                       \
    ((PrimStream_s *)g_unk029dcd34)->vertex_ptr++;                             \
    g_unk029dcd38++;                                                           \
  }

// Draws each queued marker (see FUN_0071ddc0) as a rotated flat square, then
// empties the queue.
// FUNCTION: LEGOBATMAN 0x0071de90
void FUN_0071de90(i32 material) {
  struct M {
    f32 x, y, z, r;
    i16 a;
    u16 b;
    i16 c;
    u16 d;
  };
  for (i32 i = 0; i < g_unk029f19d4; i++) {
    M *e = &((M *)g_unk029f1880)[i];
    f32 s = e->r;
    i32 alpha = e->a;
    f32 n = -s;
    f32 v[12];
    f32 m[16];
    v[0] = n;
    v[1] = 0.0f;
    v[2] = n;
    v[6] = s;
    v[7] = 0.0f;
    v[8] = n;
    v[3] = s;
    v[4] = 0.0f;
    v[5] = s;
    v[9] = n;
    v[10] = 0.0f;
    v[11] = s;
    NuMtxSetRotationY((numtx_s *)m, e->c);
    if (((M *)g_unk029f1880)[i].d != 0) {
      NuMtxRotateZ((numtx_s *)m, (i16)((M *)g_unk029f1880)[i].d);
    }
    if (((M *)g_unk029f1880)[i].b != 0) {
      NuMtxRotateX((numtx_s *)m, (i16)((M *)g_unk029f1880)[i].b);
    }
    NuVecMtxRotate((nuvec_s *)&v[0], (nuvec_s *)&v[0], (numtx_s *)m);
    NuVecMtxRotate((nuvec_s *)&v[6], (nuvec_s *)&v[6], (numtx_s *)m);
    NuVecMtxRotate((nuvec_s *)&v[3], (nuvec_s *)&v[3], (numtx_s *)m);
    NuVecMtxRotate((nuvec_s *)&v[9], (nuvec_s *)&v[9], (numtx_s *)m);
    FUN_006f5cc0(12, 7, (struct PrimMtl *)material, 0);
    u32 colour = alpha << 24;
    NuPrim2DAddCLR(colour);
    MARKER_UV(0.0f, 0.0f);
    MARKER_VTX(&v[0]);
    NuPrim2DAddCLR(colour);
    MARKER_UV(1.0f, 0.0f);
    MARKER_VTX(&v[6]);
    NuPrim2DAddCLR(colour);
    MARKER_UV(1.0f, 1.0f);
    MARKER_VTX(&v[3]);
    NuPrim2DAddCLR(colour);
    MARKER_UV(0.0f, 0.0f);
    MARKER_VTX(&v[0]);
    NuPrim2DAddCLR(colour);
    MARKER_UV(1.0f, 1.0f);
    MARKER_VTX(&v[3]);
    NuPrim2DAddCLR(colour);
    MARKER_UV(0.0f, 1.0f);
    MARKER_VTX(&v[9]);
    NuPrimFlushCount2();
  }
  g_unk029f19d4 = 0;
}

struct NuAngVecUnk;
void NuMtxSetRotateXYZUnk(numtx_s *m, struct CutAngVec3 *angles);

// FUNCTION: LEGOBATMAN 0x0071e210
extern "C" void NuRndrSphereTRS(nuvec_s *translation, NuAngVecUnk *rotation,
                                nuvec_s *scale, u32 colour, i32 segments,
                                void *material) {
  numtx_s matrix;
  if (rotation != NULL) {
    NuMtxSetRotateXYZUnk(&matrix, (struct CutAngVec3 *)rotation);
  } else {
    matrix = numtx_identity;
  }
  if (translation != NULL) {
    NuMtxTranslate(&matrix, translation);
  }
  if (scale != NULL) {
    NuMtxPreScale(&matrix, scale);
  }
  NuRndrSphereMtx(&matrix, colour, segments, material);
}

// FUNCTION: LEGOBATMAN 0x0071e290
extern "C" void NuRndrAxisArrows(nuvec_s *position, void *unused, f32 length,
                                 void *material) {
  numtx_s matrix;
  NuMtxSetIdentity(&matrix);
  NuMtxTranslate(&matrix, position);
  NuRndrAxisArrowsMtx(&matrix, length, material);
}

struct __declspec(align(16)) CurveV4 {
  f32 x, y, z, w;
};
// The end of the last ribbon segment: its two corners (w of the first is the
// texture v) and the distance along the curve.
// GLOBAL: LEGOBATMAN 0x02a10c20
static CurveV4 g_unk02a10c20 = {0};
// GLOBAL: LEGOBATMAN 0x02a10c30
static CurveV4 g_unk02a10c30 = {0};
// GLOBAL: LEGOBATMAN 0x02a10c40
static f32 g_unk02a10c40 = 0.0f;
// GLOBAL: LEGOBATMAN 0x02a10c44
f32 g_unk02a10c44 = 0.0f;
extern i32 NuVideoGetAspect(void);

#define CURVE_VTX(px, py, pz, pu, pv)                                          \
  {                                                                            \
    NuPrim2DAddCLR(colour);                                                    \
    f32 v_ = (pv);                                                             \
    PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;                \
    o->u = (pu);                                                               \
    o->v = v_;                                                                 \
    NuPrim2DAddXYZ(px, py, pz);                                                \
  }

// FUNCTION: LEGOBATMAN 0x0071e2d0
static u8 _AddCurvePoint(CurveV4 *a, u8 draw, CurveV4 *c, f32 w, f32 *acc,
                         f32 h, i32 flag, f32 s, u32 colour, f32 v0, f32 v1,
                         CurveV4 **out) {
  f32 aspect;
  switch (NuVideoGetAspect()) {
  case 1:
    aspect = 1.7777778f;
    break;
  case 2:
    aspect = 1.6f;
    break;
  default:
    aspect = 1.3333334f;
    break;
  }
  CurveV4 p = *a;
  CurveV4 q = *c;
  q.z = p.z;
  f32 step = s * (1.0f / h);
  if (a->z <= 0.0f || c->z <= 0.0f) {
    *acc += step;
    return 0;
  }
  if (s <= 0.0f) {
    *acc += step;
    return 0;
  }
  CurveV4 d;
  d.x = q.x - p.x;
  d.y = q.y - p.y;
  d.z = q.z - p.z;
  if (d.x == 0.0f && d.y == 0.0f && d.z == 0.0f) {
    *acc += step;
    return 0;
  }
  NuVecNorm((nuvec_s *)&d, (nuvec_s *)&d);
  CurveV4 side;
  side.x = -d.y;
  side.y = d.x * aspect;
  side.z = 0.0f;
  NuVecNorm((nuvec_s *)&side, (nuvec_s *)&side);
  side.w = 1.0f;
  CurveV4 ra, rc;
  ra.x = NuFdiv(w, a->w);
  ra.y = ra.x;
  rc.x = NuFdiv(w, c->w);
  rc.y = rc.x;
  if (flag) {
    a = c;
    ra = rc;
    *acc += step;
  }
  p.x = a->x + ra.x * side.x;
  p.y = a->y + ra.y * side.y;
  p.z = a->z;
  q.x = a->x - ra.x * side.x;
  q.y = a->y - ra.y * side.y;
  q.z = a->z;
  if (*out) {
    (*out)->x = a->x;
    (*out)->y = a->y;
    (*out)->z = a->x + ra.x * side.x * 5.0;
    (*out)->w = a->y + ra.y * side.y * 5.0;
    (*out)++;
  }
  if (draw) {
    f32 start = v0 - g_unk02a10c40;
    f32 t = (v1 - start) / g_unk02a10c40;
    if (t > 1.0f) {
      t = 1.0f;
    } else if (t < 0.0f) {
      return 0;
    }
    p.x = (p.x - g_unk02a10c30.x) * t + g_unk02a10c30.x;
    p.y = (p.y - g_unk02a10c30.y) * t + g_unk02a10c30.y;
    p.z = (p.z - g_unk02a10c30.z) * t + g_unk02a10c30.z;
    q.x = (q.x - g_unk02a10c20.x) * t + g_unk02a10c20.x;
    q.y = (q.y - g_unk02a10c20.y) * t + g_unk02a10c20.y;
    q.z = (q.z - g_unk02a10c20.z) * t + g_unk02a10c20.z;
    *acc = (*acc - g_unk02a10c20.w) * t + g_unk02a10c20.w;
    CURVE_VTX(g_unk02a10c30.x, g_unk02a10c30.y, g_unk02a10c30.z, 0.0f,
              g_unk02a10c20.w);
    CURVE_VTX(p.x, p.y, p.z, 0.0f, *acc);
    CURVE_VTX(g_unk02a10c20.x, g_unk02a10c20.y, g_unk02a10c20.z, 1.0f,
              g_unk02a10c20.w);
    CURVE_VTX(g_unk02a10c20.x, g_unk02a10c20.y, g_unk02a10c20.z, 1.0f,
              g_unk02a10c20.w);
    CURVE_VTX(p.x, p.y, p.z, 0.0f, *acc);
    CURVE_VTX(q.x, q.y, q.z, 1.0f, *acc);
  }
  g_unk02a10c30 = p;
  g_unk02a10c20 = q;
  g_unk02a10c20.w = *acc;
  g_unk02a10c40 = s;
  *acc += step;
  if (*acc > 4.0f && !flag) {
    *acc -= 4.0;
    g_unk02a10c20.w -= 4.0;
  }
  return 1;
}

// GLOBAL: LEGOBATMAN 0x009a7050
extern numtx_s vpc_vport_mtx;
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 g_unk00b0bab8[];

// NuFabs writing straight to its result (the header's copies the bits).
static f32 NuFabsOut(f32 f) {
  f32 r;
  *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
  return r;
}

// Draws a ribbon along the points: a quadratic curve from the middle of one
// segment to the middle of the next, with the point between them as control.
// FUNCTION: LEGOBATMAN 0x0071e890
extern "C" void NuRndrCurve(CurveV4 *pts, i32 count, i32 sub, f32 width, f32 h,
                            void *material, u32 colour, f32 maxd) {
  if (maxd <= 0.0f) {
    maxd = 1000000.0f;
  }
  g_unk029dcd40++;
  FUN_006ef3d0(1);
  width = width / (f32)(PS2_VREZ_W >> 1);
  CurveV4 *out = 0;
  FUN_006f5b20(12, 7, (struct PrimMtl *)material);

  CurveV4 pos, spos, mid, smid, diff;
  f32 len;
  pos.x = pts[0].x;
  pos.y = pts[0].y;
  pos.z = pts[0].z;
  pos.w = 1.0f;
  NuVec4MtxTransformVU0((nuvec4_s *)&spos, (nuvec4_s *)&pos, &vpc_vport_mtx);
  len = NuFdiv(1.0f, NuFabsOut(spos.w));
  NuVecScale((nuvec_s *)&spos, (nuvec_s *)&spos, len);
  mid.x = (pts[1].x - pts[0].x) * 0.5 + pts[0].x;
  mid.y = (pts[1].y - pts[0].y) * 0.5 + pts[0].y;
  mid.z = (pts[1].z - pts[0].z) * 0.5 + pts[0].z;
  mid.w = 1.0f;
  NuVec4MtxTransformVU0((nuvec4_s *)&smid, (nuvec4_s *)&mid, &vpc_vport_mtx);
  len = NuFdiv(1.0f, NuFabsOut(smid.w));
  NuVecScale((nuvec_s *)&smid, (nuvec_s *)&smid, len);
  NuVecSubInline(&diff.x, &pos.x, &mid.x);
  len = NuVecMagInline(&diff.x);
  f32 acc = 0.0f;
  u8 draw = _AddCurvePoint(&spos, 0, &smid, width, &acc, h, 0, len, colour,
                           0.0f, maxd, &out);
  f32 dist = len + 0.0;
  i32 cnt = draw ? 6 : 0;
  f32 n = (f32)sub;
  f32 step = 1.0f / n;
  for (i32 i = 1; i < count - 1; i++) {
    CurveV4 ctl, sctl, next, snext, prev, cur;
    ctl.x = pts[i].x;
    ctl.y = pts[i].y;
    ctl.z = pts[i].z;
    ctl.w = 1.0f;
    NuVec4MtxTransformVU0((nuvec4_s *)&sctl, (nuvec4_s *)&ctl, &vpc_vport_mtx);
    len = NuFdiv(1.0f, NuFabsOut(sctl.w));
    NuVecScale((nuvec_s *)&sctl, (nuvec_s *)&sctl, len);
    next.x = (pts[i + 1].x - pts[i].x) * 0.5 + pts[i].x;
    next.y = (pts[i + 1].y - pts[i].y) * 0.5 + pts[i].y;
    next.z = (pts[i + 1].z - pts[i].z) * 0.5 + pts[i].z;
    next.w = 1.0f;
    NuVec4MtxTransformVU0((nuvec4_s *)&snext, (nuvec4_s *)&next,
                          &vpc_vport_mtx);
    len = NuFdiv(1.0f, NuFabsOut(snext.w));
    NuVecScale((nuvec_s *)&snext, (nuvec_s *)&snext, len);
    NuVecSubInline(&diff.x, &mid.x, &next.x);
    len = NuVecMagInline(&diff.x) / n;
    prev = smid;
    f32 t = 1.0f - step;
    for (i32 j = 0; j < sub; j++) {
      f32 u = 1.0f - t;
      f32 tt = t * t;
      f32 uu = u * u;
      f64 tu = 2.0f * t * u;
      cur.x = smid.x * tt + sctl.x * tu + snext.x * uu;
      cur.y = smid.y * tt + sctl.y * tu + snext.y * uu;
      cur.z = smid.z * tt + sctl.z * tu + snext.z * uu;
      cur.w = smid.w * tt + sctl.w * tu + snext.w * uu;
      draw = _AddCurvePoint(&prev, draw, &cur, width, &acc, h, 0, len, colour,
                            dist, maxd, &out);
      cnt += draw ? 6 : 0;
      dist += len;
      t -= step;
      prev = cur;
    }
    mid = next;
    smid = snext;
  }
  pos.x = pts[count - 1].x;
  pos.y = pts[count - 1].y;
  pos.z = pts[count - 1].z;
  pos.w = 1.0f;
  NuVec4MtxTransformVU0((nuvec4_s *)&spos, (nuvec4_s *)&pos, &vpc_vport_mtx);
  len = NuFdiv(1.0f, NuFabsOut(spos.w));
  NuVecScale((nuvec_s *)&spos, (nuvec_s *)&spos, len);
  NuVecSubInline(&diff.x, &mid.x, &pos.x);
  len = NuVecMagInline(&diff.x);
  draw = _AddCurvePoint(&smid, draw, &spos, width, &acc, h, 1, len, colour,
                        dist, maxd, &out);
  cnt += draw ? 6 : 0;
  if (cnt == 0) {
    for (i32 i = 0; i < 3; i++) {
      if (g_unk029dcc13)
        *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0;
      else
        *(u32 *)&((PrimStream_s *)g_unk029dcd34)->vertex_ptr->c = 0;
      PrimVtx_s *o = ((PrimStream_s *)g_unk029dcd34)->vertex_ptr;
      o->u = 0.0f;
      o->v = 0.0f;
      NuPrim2DAddXYZ(0.0f, 0.0f, 0.0f);
    }
  }
  NuPrimFlushCount();
  g_unk029dcd40--;
  FUN_006ef3d0(g_unk00b0bab8[g_unk029dcd40]);
}

struct Unk71f0e0 {
  i32 a[8];
  i32 b[8];
  i32 f40;
  i32 f44;
  i32 f48;
  f32 f4c;
  f32 f50;
  f32 f54, f58, f5c, f60;
  f32 f64;
  f32 f68;
  f32 f6c;
  f32 f70;
  f32 f74;
};

// FUNCTION: LEGOBATMAN 0x0071f0e0
void FUN_0071f0e0(Unk71f0e0 *p) {
  if (p) {
    for (i32 i = 0; i < 8; i++) {
      p->a[i] = -1;
      p->b[i] = -1;
    }
    p->f4c = 1.0f;
    p->f40 = 0;
    p->f50 = 10.0f;
    p->f44 = 0;
    p->f48 = -1;
    p->f54 = 0.0f;
    p->f58 = 0.0f;
    p->f5c = 0.0f;
    p->f60 = 0.0f;
    p->f64 = 7.5f;
    p->f68 = 5.0f;
    p->f6c = 0.5f;
    p->f70 = 0.2f;
    p->f74 = 0.5f;
  }
}

// FUNCTION: LEGOBATMAN 0x0071f170
extern "C" void NuWindSetCurrent(NUWIND *wind, u32 index) {
  if (wind == NULL || index >= 8) {
    nuapi.wind = NULL;
  } else if (wind->texture_ids[index] >= 0) {
    wind->current = index;
    nuapi.wind = wind;
  }
}

// FUNCTION: LEGOBATMAN 0x0071f1a0
void FUN_0071f1a0(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value >= 1.0f) {
      wind->unk4c = value;
    } else {
      wind->unk4c = 1.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f1d0
void FUN_0071f1d0(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value > 0.0f) {
      wind->unk50 = value;
    } else {
      wind->unk50 = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f200
void FUN_0071f200(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value > 0.0f) {
      wind->phase_speed_scale = value;
    } else {
      wind->phase_speed_scale = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f230
void FUN_0071f230(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value > 0.0f) {
      wind->scale64 = value;
    } else {
      wind->scale64 = 0.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f260
void FUN_0071f260(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value > 1.0f) {
      wind->unk68 = value;
    } else {
      wind->unk68 = 1.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f290
void FUN_0071f290(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value >= 0.0f && value < 1.0f) {
      wind->unk6c = value;
    } else {
      wind->unk6c = 1.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f2c0
void FUN_0071f2c0(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value >= 0.0f && value < 1.0f) {
      wind->unk70 = value;
    } else {
      wind->unk70 = 1.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f2f0
void FUN_0071f2f0(NUWIND *wind, f32 value) {
  if (wind != NULL) {
    if (value >= 0.0f && value < 1.0f) {
      wind->unk74 = value;
    } else {
      wind->unk74 = 1.0f;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0071f320
i32 FUN_0071f320(NUWIND *wind) {
  if (wind != NULL && wind->current >= 0) {
    return wind->texture_ids[wind->current];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0071f340
i32 FUN_0071f340(NUWIND *wind) {
  if (wind != NULL && wind->current >= 0) {
    return wind->texture_ids2[wind->current];
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0071f360
f32 FUN_0071f360(NUWIND *wind) {
  if (wind == NULL) {
    return 0.0f;
  }
  return wind->unk50;
}
