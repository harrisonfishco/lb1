// nu2api/nu3d/unk_00595380.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"
#include <d3d9.h>

// GLOBAL: LEGOBATMAN 0x0095e940
u8 g_unk0095e940[60] = {0,  2,   149, 63,  0,   67,  204, 63,  0,  0,  0,
                        0,  64,  227, 94,  191, 0,   2,   149, 63, 0,  64,
                        80, 191, 0,   108, 200, 190, 192, 154, 7,  63, 0,
                        2,  149, 63,  0,   0,   0,   0,   0,   36, 1,  64,
                        32, 116, 138, 191, 0,   0,   128, 63};
// GLOBAL: LEGOBATMAN 0x0095e97c
f32 g_unk0095e97c = 0.0f;
// GLOBAL: LEGOBATMAN 0x0095e980
D3DVERTEXELEMENT9 g_unk0095e980[24] = {{0, 0, 3, 0, 9},
                                       {0, 16, 1, 0, 5},
                                       {255, 0, 17},
                                       {0},
                                       {0, 16256},
                                       {0, 0, 0, 0, 128, 63},
                                       {0, 0, 0, 0, 128, 63},
                                       {0, 0, 0, 0, 128, 63},
                                       {0},
                                       {0, 16256, 0, 0, 128, 63},
                                       {0, 0, 0, 0, 128, 63},
                                       {0, 0, 0, 0, 128, 63},
                                       {0, 0, 0, 0, 128, 191},
                                       {0, 0, 0, 0, 128, 63},
                                       {0},
                                       {0, 0, 0, 0, 128, 63},
                                       {0, 16256},
                                       {0},
                                       {0, 0, 0, 0, 128, 63},
                                       {0},
                                       {0},
                                       {0, 16256},
                                       {0},
                                       {0, 0, 0, 0, 128, 63}};

// FUNCTION: LEGOBATMAN 0x00595380
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_00595380(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

struct Unk595Obj;
struct Unk595Vtbl {
  void *slot0;
  void *slot1;
  void(__stdcall *Release)(Unk595Obj *);
};
struct Unk595Obj {
  Unk595Vtbl *vtbl;
};
Unk595Obj *g_unk00a94728;
Unk595Obj *g_unk00a9472c;
Unk595Obj *g_unk00a94730;

// FUNCTION: LEGOBATMAN 0x005953a0
void Free_Bink_shaders(void) {
  if (g_unk00a94730 != 0) {
    g_unk00a94730->vtbl->Release(g_unk00a94730);
    g_unk00a94730 = 0;
  }
  if (g_unk00a94728 != 0) {
    g_unk00a94728->vtbl->Release(g_unk00a94728);
    g_unk00a94728 = 0;
  }
  if (g_unk00a9472c != 0) {
    g_unk00a9472c->vtbl->Release(g_unk00a9472c);
    g_unk00a9472c = 0;
  }
}

struct Unk595Buffer {
  virtual long __stdcall QueryInterface(const void *iid, void **object);
  virtual u32 __stdcall AddRef();
  virtual u32 __stdcall Release();
  virtual void *__stdcall GetBufferPointer();
};

extern "C" long __stdcall
D3DXCompileShader(const char *source, u32 length, const void *defines,
                  void *include, const char *function_name, const char *profile,
                  u32 flags, Unk595Buffer **shader, Unk595Buffer **errors,
                  void **constants);

static const char g_binkPixelShader[] =
    " sampler tex0   : register( s0 );       "
    "sampler tex1   : register( s1 );       "
    "sampler tex2   : register( s2 );       "
    "float4  tor    : register( c0 );       "
    "float4  tog    : register( c1 );       "
    "float4  tob    : register( c2 );       "
    "float4  consts : register( c3 );                                          "
    "    "
    "struct VS_OUT                          "
    "{                                          "
    "float2 T0: TEXCOORD0;              "
    "};                                                                        "
    "    "
    "float4 main( VS_OUT In ) : COLOR       "
    "{                                        "
    "float4 c;                              "
    "float4 p;                              "
    "c.x = tex2D( tex0, In.T0 ).x;          "
    "c.y = tex2D( tex1, In.T0 ).x;          "
    "c.z = tex2D( tex2, In.T0 ).x;          "
    "c.w = consts.x;                        "
    "p.x = dot( tor, c );                   "
    "p.y = dot( tog, c );                   "
    "p.z = dot( tob, c );                   "
    "p.w = consts.w;                        "
    "return p;                            "
    "}                                     ";

static const char g_binkPixelShaderAlpha[] =
    " sampler tex0   : register( s0 );       "
    "sampler tex1   : register( s1 );       "
    "sampler tex2   : register( s2 );       "
    "sampler tex3   : register( s3 );       "
    "float4  tor    : register( c0 );       "
    "float4  tog    : register( c1 );       "
    "float4  tob    : register( c2 );       "
    "float4  consts : register( c3 );                                          "
    "    "
    "struct VS_OUT                          "
    "{                                          "
    "float2 T0: TEXCOORD0;              "
    "};                                                                        "
    "    "
    "float4 main( VS_OUT In ) : COLOR       "
    "{                                        "
    "float4 c;                              "
    "float4 p;                              "
    "c.x = tex2D( tex0, In.T0 ).x;          "
    "c.y = tex2D( tex1, In.T0 ).x;          "
    "c.z = tex2D( tex2, In.T0 ).x;          "
    "c.w = consts.x;                        "
    "p.w = tex2D( tex3, In.T0 ).x;          "
    "p.x = dot( tor, c );                   "
    "p.y = dot( tog, c );                   "
    "p.z = dot( tob, c );                   "
    "p.w *= consts.w;                       "
    "return p;                            "
    "}                                     ";

// FUNCTION: LEGOBATMAN 0x00595400
i32 Create_Bink_shaders(IDirect3DDevice9 *device) {
  Unk595Buffer *code = 0;
  if (g_unk00a94730 == 0) {
    if (FAILED(device->CreateVertexDeclaration(
            g_unk0095e980, (IDirect3DVertexDeclaration9 **)&g_unk00a94730))) {
      return 0;
    }
  }
  if (g_unk00a94728 == 0) {
    if (SUCCEEDED(D3DXCompileShader(g_binkPixelShader,
                                    sizeof(g_binkPixelShader), 0, 0, "main",
                                    "ps_2_0", 0, &code, 0, 0))) {
      HRESULT hr =
          device->CreatePixelShader((const DWORD *)code->GetBufferPointer(),
                                    (IDirect3DPixelShader9 **)&g_unk00a94728);
      code->Release();
      if (FAILED(hr)) {
        Free_Bink_shaders();
        return 0;
      }
    }
  }
  if (g_unk00a9472c == 0) {
    if (SUCCEEDED(D3DXCompileShader(g_binkPixelShaderAlpha,
                                    sizeof(g_binkPixelShaderAlpha), 0, 0,
                                    "main", "ps_2_0", 0, &code, 0, 0))) {
      HRESULT hr =
          device->CreatePixelShader((const DWORD *)code->GetBufferPointer(),
                                    (IDirect3DPixelShader9 **)&g_unk00a9472c);
      code->Release();
      if (FAILED(hr)) {
        Free_Bink_shaders();
        return 0;
      }
    }
  }
  return 1;
}

struct Unk595520Vtbl {
  void *f0;
  void *f4;
  void(__stdcall *release)(void *);
};
struct Unk595520If {
  Unk595520Vtbl *vt;
};
struct Unk595520Slot {
  char pad0[0x10];
  Unk595520If *obj[4];
};

// FUNCTION: LEGOBATMAN 0x00595520
void FUN_00595520(int a, char *p, unsigned char flag) {
  char *arr[3];
  unsigned int i;
  arr[0] = p;
  arr[1] = p + 0x20;
  arr[2] = p + 0xb8;
  for (i = 0; i < 3; i++) {
    if (flag == 0 || i == 2) {
      Unk595520Slot *s = (Unk595520Slot *)arr[i];
      if (s->obj[0]) {
        s->obj[0]->vt->release(s->obj[0]);
        s->obj[0] = 0;
      }
      if (s->obj[1]) {
        s->obj[1]->vt->release(s->obj[1]);
        s->obj[1] = 0;
      }
      if (s->obj[2]) {
        s->obj[2]->vt->release(s->obj[2]);
        s->obj[2] = 0;
      }
      if (s->obj[3]) {
        s->obj[3]->vt->release(s->obj[3]);
        s->obj[3] = 0;
      }
    }
  }
}

struct Unk595670Dev;
struct Unk595670Rel {
  Unk595520Vtbl *vt;
};
struct Unk5955b0TexVtbl {
  void *f0;
  void *f4;
  void(__stdcall *release)(void *);
  char pad0c[0x4c - 0xc];
  i32(__stdcall *lock)(void *tex, i32 level, void *rect, void *area, i32 flags);
  i32(__stdcall *unlock)(void *tex, i32 level);
};
struct Unk5955b0Tex {
  Unk5955b0TexVtbl *vt;
};
struct Unk5955b0Lock {
  i32 pitch;
  void *bits;
};

struct Unk5955b0Com {
  virtual void __stdcall v00();
  virtual void __stdcall v01();
  virtual void __stdcall v02();
  virtual void __stdcall v03();
  virtual void __stdcall v04();
  virtual void __stdcall v05();
  virtual void __stdcall v06();
  virtual void __stdcall v07();
  virtual void __stdcall v08();
  virtual void __stdcall v09();
  virtual void __stdcall v10();
  virtual void __stdcall v11();
  virtual void __stdcall v12();
  virtual void __stdcall v13();
  virtual void __stdcall v14();
  virtual void __stdcall v15();
  virtual void __stdcall v16();
  virtual void __stdcall v17();
  virtual void __stdcall v18();
  virtual void __stdcall v19();
  virtual void __stdcall v20();
  virtual void __stdcall v21();
  virtual void __stdcall v22();
  virtual i32 __stdcall CreateTexture(i32 w, i32 h, i32 levels, i32 usage,
                                      i32 fmt, i32 pool, void **out,
                                      void *shared);
};

// FUNCTION: LEGOBATMAN 0x005955b0
static i32 FUN_005955b0(Unk595670Dev *dev, i32 w, i32 h, i32 usage, i32 fmt,
                        i32 pool, i32 c, Unk5955b0Tex **out, void **p1, i32 *p2,
                        i32 *src) {
  Unk5955b0Tex *tex = 0;
  if (((Unk5955b0Com *)dev)
          ->CreateTexture(w, h, 1, usage, fmt, pool, (void **)&tex, 0) >= 0) {
    Unk5955b0Lock r;
    *out = tex;
    *src = w * h * c;
    if (p1 != 0 && p2 != 0) {
      if (tex->vt->lock(tex, 0, &r, 0, 0) < 0)
        goto fail;
      *p2 = r.pitch;
      *p1 = r.bits;
      tex->vt->unlock(tex, 0);
    }
    return 1;
  }
  if (tex != 0)
    tex->vt->release(tex);
fail:
  return 0;
}

struct Unk595670Surf {
  u32 src[4];
  u32 slot[4];
};
struct Unk595670EntE {
  i32 present;
  i32 p1;
  i32 p2;
};
struct Unk595670Ent {
  Unk595670EntE e[4];
};

struct Unk595670Obj {
  Unk595670Surf surf[2];
  i32 count;
  i32 w0;
  i32 h0;
  i32 w1;
  i32 h1;
  i32 pad54;
  Unk595670Ent ent[2];
  i32 size[4];
  Unk595670Rel *tex[4];
};

static __forceinline i32 Unk_CreateTex(Unk595670Dev *dev, i32 w, i32 h,
                                       Unk595670Rel **out, i32 *size) {
  Unk595670Rel *tex = 0;
  if (((Unk5955b0Com *)dev)
          ->CreateTexture(w, h, 1, 0x200, 0x32, 0, (void **)&tex, 0) >= 0) {
    *out = tex;
    *size = w * h;
    return 1;
  }
  if (tex != 0)
    tex->vt->release(tex);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00595670
i32 FUN_00595670(Unk595670Dev *dev, char *obj, u8 flag) {
  Unk595670Obj *o = (Unk595670Obj *)obj;
  if (flag == 0) {
    for (i32 i = 0; i < o->count; i++) {
      Unk595670Surf *s = &o->surf[i];
      s->slot[0] = 0;
      s->slot[2] = 0;
      s->slot[1] = 0;
      s->slot[3] = 0;
      if (o->ent[i].e[0].present != 0 &&
          FUN_005955b0(dev, o->w0, o->h0, 0, 0x32, 2, 1,
                       (Unk5955b0Tex **)&s->slot[0],
                       (void **)&o->ent[i].e[0].p1, &o->ent[i].e[0].p2,
                       (i32 *)&s->src[0]) == 0)
        goto fail;
      if (o->ent[i].e[1].present != 0 &&
          FUN_005955b0(dev, o->w1, o->h1, 0, 0x32, 2, 1,
                       (Unk5955b0Tex **)&s->slot[1],
                       (void **)&o->ent[i].e[1].p1, &o->ent[i].e[1].p2,
                       (i32 *)&s->src[1]) == 0)
        goto fail;
      if (o->ent[i].e[2].present != 0 &&
          FUN_005955b0(dev, o->w1, o->h1, 0, 0x32, 2, 1,
                       (Unk5955b0Tex **)&s->slot[2],
                       (void **)&o->ent[i].e[2].p1, &o->ent[i].e[2].p2,
                       (i32 *)&s->src[2]) == 0)
        goto fail;
      if (o->ent[i].e[3].present != 0 &&
          FUN_005955b0(dev, o->w0, o->h0, 0, 0x32, 2, 1,
                       (Unk5955b0Tex **)&s->slot[3],
                       (void **)&o->ent[i].e[3].p1, &o->ent[i].e[3].p2,
                       (i32 *)&s->src[3]) == 0)
        goto fail;
    }
  }
  Unk595670Rel **t = o->tex;
  t[0] = 0;
  t[2] = 0;
  t[1] = 0;
  t[3] = 0;
  if (o->ent[0].e[0].present != 0 &&
      !Unk_CreateTex(dev, o->w0, o->h0, &o->tex[0], &o->size[0]))
    goto fail;
  if (o->ent[0].e[1].present != 0 &&
      !Unk_CreateTex(dev, o->w1, o->h1, &o->tex[1], &o->size[1]))
    goto fail;
  if (o->ent[0].e[2].present != 0 &&
      !Unk_CreateTex(dev, o->w1, o->h1, &o->tex[2], &o->size[2]))
    goto fail;
  if (o->ent[0].e[3].present != 0 &&
      !Unk_CreateTex(dev, o->w0, o->h0, &o->tex[3], &o->size[3]))
    goto fail;
  return 1;
fail:
  FUN_00595520((i32)dev, (char *)o, flag);
  return 0;
}

struct Unk595910Obj;
struct Unk595910Vtbl {
  char pad0[0x4c];
  i32(__stdcall *query)(Unk595910Obj *, i32, void *, i32, i32);
};
struct Unk595910Obj {
  Unk595910Vtbl *vtbl;
};
struct Unk595910Pair {
  u32 lo;
  u32 hi;
};

// FUNCTION: LEGOBATMAN 0x00595910
void FUN_00595910(char *obj) {
  i32 flag = *(i32 *)(obj + 0x54);
  i32 i = 0;
  if (i < *(i32 *)(obj + 0x40)) {
    Unk595910Obj **src = (Unk595910Obj **)(obj + 0x14);
    u32 *dst = (u32 *)(obj + 0x60);
    do {
      Unk595910Pair buf;
      i32 f = i != flag ? 0x10 : 0x8000;
      if (src[-1]->vtbl->query(src[-1], 0, &buf, 0, f) >= 0) {
        dst[-1] = buf.hi;
        dst[0] = buf.lo;
      }
      if (src[0]->vtbl->query(src[0], 0, &buf, 0, f) >= 0) {
        dst[2] = buf.hi;
        dst[3] = buf.lo;
      }
      if (src[1]->vtbl->query(src[1], 0, &buf, 0, f) >= 0) {
        dst[5] = buf.hi;
        dst[6] = buf.lo;
      }
      if (src[2] != 0) {
        if (src[2]->vtbl->query(src[2], 0, &buf, 0, f) >= 0) {
          dst[8] = buf.hi;
          dst[9] = buf.lo;
        }
      }
      i++;
      src += 8;
      dst += 12;
    } while (i < *(i32 *)(obj + 0x40));
  }
}

struct Unk595a20Obj;
struct Unk595a20Vtbl {
  char pad0[0x50];
  void(__stdcall *f50)(Unk595a20Obj *, i32);
  void(__stdcall *f54)(Unk595a20Obj *, i32 *);
  char pad1[0x7c - 0x58];
  void(__stdcall *f7c)(Unk595a20Obj *, Unk595a20Obj *, i32);
};
struct Unk595a20Obj {
  Unk595a20Vtbl *vtbl;
};
extern "C" __declspec(dllimport) i32 __stdcall BinkGetRects(void *bink,
                                                            i32 flags);

struct FMVBINK_s;
// FUNCTION: LEGOBATMAN 0x00595a20
void FUN_00595a20(void *a1, char *obj, FMVBINK_s *rects_) {
  char *rects = (char *)rects_;
  i32 i;
  Unk595a20Obj *dev = (Unk595a20Obj *)a1;
  i = 0;
  if (i < *(i32 *)(obj + 0x40)) {
    i32 *d = (i32 *)(obj + 0x68);
    Unk595a20Obj **s = (Unk595a20Obj **)(obj + 0x14);
    do {
      s[-1]->vtbl->f50(s[-1], 0);
      d[-3] = 0;
      s[0]->vtbl->f50(s[0], 0);
      d[0] = 0;
      s[1]->vtbl->f50(s[1], 0);
      d[3] = 0;
      if (s[2] != 0) {
        s[2]->vtbl->f50(s[2], 0);
        d[6] = 0;
      }
      i++;
      s += 8;
      d += 12;
    } while (i < *(i32 *)(obj + 0x40));
  }
  Unk595a20Obj **sl = (Unk595a20Obj **)(obj + *(i32 *)(obj + 0x54) * 0x20);
  i32 cnt = BinkGetRects(rects, 0);
  if (cnt > 0) {
    i32 *r = (i32 *)(rects + 0x3c);
    i32 n = cnt;
    do {
      i32 b[4];
      b[0] = r[-2];
      b[1] = r[-1];
      b[2] = r[0] + r[-2];
      b[3] = r[1] + r[-1];
      sl[0x10 / 4 + 0]->vtbl->f54(sl[4], b);
      if (sl[7] != 0) {
        sl[7]->vtbl->f54(sl[7], b);
      }
      b[0] >>= 1;
      b[1] >>= 1;
      b[2] >>= 1;
      b[3] >>= 1;
      sl[5]->vtbl->f54(sl[5], b);
      sl[6]->vtbl->f54(sl[6], b);
      r += 4;
    } while (--n != 0);
    dev->vtbl->f7c(dev, sl[4], *(i32 *)(obj + 0xc8));
    dev->vtbl->f7c(dev, sl[5], *(i32 *)(obj + 0xcc));
    dev->vtbl->f7c(dev, sl[6], *(i32 *)(obj + 0xd0));
    if (sl[7] != 0) {
      dev->vtbl->f7c(dev, sl[7], *(i32 *)(obj + 0xd4));
    }
  }
}

struct Unk595ba0Vtx {
  f32 x, y, z, w, u, v;
};

// FUNCTION: LEGOBATMAN 0x00595ba0
void FUN_00595ba0(IDirect3DDevice9 *d, char *obj, i32 a, i32 b, f32 x, f32 y,
                  f32 sx, f32 sy, f32 level) {
  void **slot = (void **)(obj + *(i32 *)(obj + 0x54) * 0x20);
  i32 i;
  Unk595ba0Vtx vtx[4];
  for (i = 0; i < 4; i++) {
    d->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    d->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    d->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    d->SetSamplerState(i, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
  }
  d->SetRenderState(D3DRS_ZENABLE, 0);
  d->SetRenderState(D3DRS_ZWRITEENABLE, 0);
  d->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
  d->SetTexture(0, *(IDirect3DTexture9 **)(obj + 0xc8));
  d->SetTexture(1, *(IDirect3DTexture9 **)(obj + 0xcc));
  d->SetTexture(2, *(IDirect3DTexture9 **)(obj + 0xd0));
  g_unk0095e97c = level;
  d->SetPixelShaderConstantF(0, (f32 *)g_unk0095e940, 4);
  if (slot[7] != 0) {
    d->SetTexture(3, *(IDirect3DTexture9 **)(obj + 0xd4));
    d->SetPixelShader((IDirect3DPixelShader9 *)g_unk00a9472c);
    goto blend;
  }
  d->SetPixelShader((IDirect3DPixelShader9 *)g_unk00a94728);
  if (level >= (f64)0.999f) {
    d->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
  } else {
  blend:
    d->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
    d->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    d->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
  }
  d->SetVertexDeclaration((IDirect3DVertexDeclaration9 *)g_unk00a94730);
  vtx[0].x = x;
  vtx[0].y = y;
  vtx[0].z = 0.0f;
  vtx[0].w = 1.0f;
  vtx[0].u = 0.0f;
  vtx[0].v = 0.0f;
  vtx[1] = vtx[0];
  vtx[2] = vtx[0];
  vtx[1].x = (f32)a * sx + x;
  vtx[1].u = 1.0f;
  vtx[2].y = (f32)b * sy + y;
  vtx[2].v = 1.0f;
  vtx[3] = vtx[1];
  vtx[3].y = vtx[2].y;
  vtx[3].v = vtx[2].v;
  d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vtx, 0x18);
  d->SetTexture(0, 0);
  d->SetTexture(1, 0);
  d->SetTexture(2, 0);
  d->SetTexture(3, 0);
}

// FUNCTION: LEGOBATMAN 0x00595e80
void Unk_00595e80(void) {}

// FUNCTION: LEGOBATMAN 0x00595e90
void Unk_00595e90(void) {}
