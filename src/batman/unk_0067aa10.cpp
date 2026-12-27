// batman/, file unknown: HiresTextureManager (Mac: IsLoaded,
// GetTexture_Internal, DumpLevel), 0x67aa10..0x67abc8.

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nuinline_unk.h"
#include <new>

struct HWND__;

// GLOBAL: LEGOBATMAN 0x00ad2db8
char PcExecutableFilename[1024] = {0};
// GLOBAL: LEGOBATMAN 0x00ad31b8
i32 g_unk00ad31b8 = 0;
// GLOBAL: LEGOBATMAN 0x00ad31bc
i32 g_unk00ad31bc = 0;
// GLOBAL: LEGOBATMAN 0x00ad31c4
HWND__ *g_hwnd = 0;
// GLOBAL: LEGOBATMAN 0x00ad31c8
i32 g_ncmdshow_00ad31c8 = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0067aa10
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

struct WORLDINFO_s;

// Raw view of the WORLDINFO_s level buffer (0x104).
struct HTWORLD_s {
  u8 pad0[0x104];
  variptr_u buf;     // 0x104
  variptr_u buf_end; // 0x108
};

int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);
void NuTexDestroy(i32 tid);

void NuSevereWarning(const char *fmt, ...);

struct HiresTexture {
  HiresTexture();

  WORLDINFO_s *world; // 0x0
  i32 tid;            // 0x4
  char *name;         // 0x8
};

class HiresTextureManager {
public:
  i32 IsLoaded(char *name, WORLDINFO_s *world);
  i32 GetTexture_Internal(char *name, WORLDINFO_s *world);
  static void DumpLevel(WORLDINFO_s *world);

  // GLOBAL: LEGOBATMAN 0x00ad2d78
  static HiresTextureManager m_oSingleton;

  HiresTexture *textures[0x10]; // 0x00
};

// FUNCTION: LEGOBATMAN 0x0067aa30
HiresTexture::HiresTexture() : tid(0), name(0) {}

// FUNCTION: LEGOBATMAN 0x0067aa40
i32 HiresTextureManager::IsLoaded(char *name, WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = textures[i];
    if (tex != 0 && tex->world == world && tex->tid > 0 &&
        NuStrICmp(tex->name, name) == 0)
      return tex->tid;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0067aaa0
void HiresTextureManager::DumpLevel(WORLDINFO_s *world) {
  for (i32 i = 0; i < 0x10; i++) {
    HiresTexture *tex = m_oSingleton.textures[i];
    if (tex != 0 && tex->world == world) {
      if (tex->tid != 0)
        NuTexDestroy(tex->tid);
      m_oSingleton.textures[i] = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0067aae0
i32 HiresTextureManager::GetTexture_Internal(char *name, WORLDINFO_s *world) {
  if (name == 0 || NuStrLen(name) == 0)
    return 0;
  i32 tid = IsLoaded(name, world);
  if (tid != 0)
    return tid;
  HTWORLD_s *w = (HTWORLD_s *)world;
  variptr_u *buf = &w->buf;
  void *saved = buf->void_ptr;
  HiresTexture *tex;
  i32 slot = -1;
  for (i32 i = 0; i < 0x10; i++) {
    tex = textures[i];
    if (tex == 0) {
      slot = i;
      break;
    }
  }
  if (tex == 0) {
    buf->addr = (buf->addr + 0xf) & ~0xf;
    tex = new (buf->void_ptr) HiresTexture;
    textures[slot] = tex;
    buf->addr += sizeof(HiresTexture);
    tex->world = 0;
    tex->tid = 0;
    tex->name = "";
    tid = ((i32 (*)(char *, variptr_u *, variptr_u))NuTexRead)(name, buf,
                                                               w->buf_end);
    tex->tid = tid;
    if (tid != 0) {
      tex->name = name;
      tex->world = world;
    } else {
      buf->void_ptr = saved;
      textures[slot] = 0;
    }
    return tid;
  }
  NuSevereWarning(name);
  return 0;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0067aa10(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}
