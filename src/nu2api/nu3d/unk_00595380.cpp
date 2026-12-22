// nu2api/nu3d/unk_00595380.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "../numath/nuinline_unk.h"
#include "../numath/nutrig_unk.h"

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
extern Unk595Obj *g_unk00a94728;
extern Unk595Obj *g_unk00a9472c;
extern Unk595Obj *g_unk00a94730;

// FUNCTION: LEGOBATMAN 0x005953a0
void FUN_005953a0(void) {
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

struct Unk595670Vtbl {
  char pad0[0x5c];
  i32(__stdcall *CreateTexture)(void *dev, i32 w, i32 h, i32 levels, i32 usage,
                                i32 fmt, i32 pool, void **out, void *shared);
};
struct Unk595670Dev {
  Unk595670Vtbl *vt;
};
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

// STUB: LEGOBATMAN 0x00595670
i32 FUN_00595670(Unk595670Dev *dev, char *obj, u8 flag) {
  Unk595670Rel *tex;
  i32 w, h;
  i32 i;
  if (flag == 0) {
    for (i = 0; i < *(i32 *)(obj + 0x40); i++) {
      Unk595670Surf *sf = &((Unk595670Surf *)obj)[i];
      Unk595670Ent *ent = &((Unk595670Ent *)(obj + 0x58))[i];
      sf->slot[0] = 0;
      sf->slot[2] = 0;
      sf->slot[1] = 0;
      sf->slot[3] = 0;
      if (ent->e[0].present != 0 &&
          FUN_005955b0(dev, *(i32 *)(obj + 0x44), *(i32 *)(obj + 0x48), 0, 0x32,
                       2, 1, (Unk5955b0Tex **)&sf->slot[0],
                       (void **)&ent->e[0].p1, &ent->e[0].p2,
                       (i32 *)&sf->src[0]) == 0)
        goto fail;
      if (ent->e[1].present != 0 &&
          FUN_005955b0(dev, *(i32 *)(obj + 0x4c), *(i32 *)(obj + 0x50), 0, 0x32,
                       2, 1, (Unk5955b0Tex **)&sf->slot[1],
                       (void **)&ent->e[1].p1, &ent->e[1].p2,
                       (i32 *)&sf->src[1]) == 0)
        goto fail;
      if (ent->e[2].present != 0 &&
          FUN_005955b0(dev, *(i32 *)(obj + 0x4c), *(i32 *)(obj + 0x50), 0, 0x32,
                       2, 1, (Unk5955b0Tex **)&sf->slot[2],
                       (void **)&ent->e[2].p1, &ent->e[2].p2,
                       (i32 *)&sf->src[2]) == 0)
        goto fail;
      if (ent->e[3].present != 0 &&
          FUN_005955b0(dev, *(i32 *)(obj + 0x44), *(i32 *)(obj + 0x48), 0, 0x32,
                       2, 1, (Unk5955b0Tex **)&sf->slot[3],
                       (void **)&ent->e[3].p1, &ent->e[3].p2,
                       (i32 *)&sf->src[3]) == 0)
        goto fail;
    }
  }
  *(u32 *)(obj + 0xc8) = 0;
  *(u32 *)(obj + 0xd0) = 0;
  *(u32 *)(obj + 0xcc) = 0;
  *(u32 *)(obj + 0xd4) = 0;
  if (*(i32 *)(obj + 0x58) != 0) {
    h = *(i32 *)(obj + 0x48);
    w = *(i32 *)(obj + 0x44);
    tex = 0;
    if (dev->vt->CreateTexture(dev, w, h, 1, 0x200, 0x32, 0, (void **)&tex, 0) <
        0)
      goto release;
    *(Unk595670Rel **)(obj + 0xc8) = tex;
    *(i32 *)(obj + 0xb8) = w * h;
  }
  if (*(i32 *)(obj + 0x64) != 0) {
    h = *(i32 *)(obj + 0x50);
    w = *(i32 *)(obj + 0x4c);
    tex = 0;
    if (dev->vt->CreateTexture(dev, w, h, 1, 0x200, 0x32, 0, (void **)&tex, 0) <
        0)
      goto release;
    *(Unk595670Rel **)(obj + 0xcc) = tex;
    *(i32 *)(obj + 0xbc) = w * h;
  }
  if (*(i32 *)(obj + 0x70) != 0) {
    h = *(i32 *)(obj + 0x50);
    w = *(i32 *)(obj + 0x4c);
    tex = 0;
    if (dev->vt->CreateTexture(dev, w, h, 1, 0x200, 0x32, 0, (void **)&tex, 0) <
        0)
      goto release;
    *(Unk595670Rel **)(obj + 0xd0) = tex;
    *(i32 *)(obj + 0xc0) = w * h;
  }
  if (*(i32 *)(obj + 0x7c) != 0) {
    h = *(i32 *)(obj + 0x48);
    w = *(i32 *)(obj + 0x44);
    tex = 0;
    if (dev->vt->CreateTexture(dev, w, h, 1, 0x200, 0x32, 0, (void **)&tex, 0) <
        0) {
    release:
      if (tex != 0)
        tex->vt->release(tex);
    fail:
      FUN_00595520((i32)dev, obj, flag);
      return 0;
    }
    *(Unk595670Rel **)(obj + 0xd4) = tex;
    *(i32 *)(obj + 0xc4) = w * h;
  }
  return 1;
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
extern i32(__stdcall *g_unk02a17c84)(void *, i32);

// FUNCTION: LEGOBATMAN 0x00595a20
void FUN_00595a20(void *a1, char *obj, char *rects) {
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
  i32 cnt = g_unk02a17c84(rects, 0);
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

extern const double g_unk0085f330;
extern f32 g_unk0095e97c;
extern u8 g_unk0095e940[];

struct Unk595ba0Dev;
struct Unk595ba0Vt {
  char pad0[0xe4];
  void(__stdcall *SetRenderState)(Unk595ba0Dev *, i32, i32);
  char pad1[0x104 - 0xe8];
  void(__stdcall *SetTexture)(Unk595ba0Dev *, i32, void *);
  char pad2[0x114 - 0x108];
  void(__stdcall *SetSamplerState)(Unk595ba0Dev *, i32, i32, i32);
  char pad3[0x14c - 0x118];
  void(__stdcall *DrawPrimitiveUP)(Unk595ba0Dev *, i32, i32, void *, i32);
  char pad4[0x15c - 0x150];
  void(__stdcall *SetDecl)(Unk595ba0Dev *, Unk595Obj *);
  char pad5[0x1ac - 0x160];
  void(__stdcall *SetPixelShader)(Unk595ba0Dev *, Unk595Obj *);
  char pad6[0x1b4 - 0x1b0];
  void(__stdcall *SetPSConst)(Unk595ba0Dev *, i32, void *, i32);
};
struct Unk595ba0Dev {
  Unk595ba0Vt *vt;
  void SetRenderState(i32 a, i32 b) { vt->SetRenderState(this, a, b); }
  void SetTexture(i32 a, void *b) { vt->SetTexture(this, a, b); }
  void SetSamplerState(i32 a, i32 b, i32 c) {
    vt->SetSamplerState(this, a, b, c);
  }
  void DrawPrimitiveUP(i32 a, i32 b, void *c, i32 e) {
    vt->DrawPrimitiveUP(this, a, b, c, e);
  }
  void SetDecl(Unk595Obj *o) { vt->SetDecl(this, o); }
  void SetPixelShader(Unk595Obj *o) { vt->SetPixelShader(this, o); }
  void SetPSConst(i32 a, void *b, i32 c) { vt->SetPSConst(this, a, b, c); }
};
struct Unk595ba0Vtx {
  f32 x, y, z, w, u, v;
};

// STUB: LEGOBATMAN 0x00595ba0
void FUN_00595ba0(Unk595ba0Dev *d, char *obj, i32 a, i32 b, f32 x, f32 y,
                  f32 scale, f32 unused, f32 level) {
  void **slot = (void **)(obj + *(i32 *)(obj + 0x54) * 0x20);
  i32 i;
  Unk595ba0Vtx vtx[4];
  for (i = 0; i < 4; i++) {
    d->SetSamplerState(i, 5, 2);
    d->SetSamplerState(i, 6, 2);
    d->SetSamplerState(i, 1, 3);
    d->SetSamplerState(i, 2, 3);
    d->SetSamplerState(i, 3, 3);
  }
  d->SetRenderState(7, 0);
  d->SetRenderState(0xe, 0);
  d->SetRenderState(0x16, 1);
  d->SetTexture(0, *(void **)(obj + 0xc8));
  d->SetTexture(1, *(void **)(obj + 0xcc));
  d->SetTexture(2, *(void **)(obj + 0xd0));
  g_unk0095e97c = level;
  d->SetPSConst(0, g_unk0095e940, 4);
  if (slot[7] != 0) {
    d->SetTexture(3, *(void **)(obj + 0xd4));
    d->SetPixelShader(g_unk00a9472c);
    d->SetRenderState(0x1b, 1);
    d->SetRenderState(0x13, 5);
    d->SetRenderState(0x14, 6);
  } else {
    d->SetPixelShader(g_unk00a94728);
    if (g_unk0085f330 < level) {
      d->SetRenderState(0x1b, 1);
      d->SetRenderState(0x13, 5);
      d->SetRenderState(0x14, 6);
    } else {
      d->SetRenderState(0x1b, 0);
    }
  }
  d->SetDecl(g_unk00a94730);
  vtx[0].x = x;
  vtx[0].y = y;
  vtx[0].z = 0.0f;
  vtx[0].w = 1.0f;
  vtx[0].u = 0.0f;
  vtx[0].v = 0.0f;
  vtx[1].x = (f32)a * scale + x;
  vtx[1].y = y;
  vtx[1].z = 0.0f;
  vtx[1].w = 1.0f;
  vtx[1].u = 1.0f;
  vtx[1].v = 0.0f;
  vtx[2].x = x;
  vtx[2].y = (f32)b * scale + y;
  vtx[2].z = 0.0f;
  vtx[2].w = 1.0f;
  vtx[2].u = 0.0f;
  vtx[2].v = 1.0f;
  vtx[3].x = vtx[1].x;
  vtx[3].y = vtx[2].y;
  vtx[3].z = 0.0f;
  vtx[3].w = 1.0f;
  vtx[3].u = 1.0f;
  vtx[3].v = 1.0f;
  d->DrawPrimitiveUP(5, 2, vtx, 0x18);
  d->SetTexture(0, 0);
  d->SetTexture(1, 0);
  d->SetTexture(2, 0);
  d->SetTexture(3, 0);
}

// FUNCTION: LEGOBATMAN 0x00595e80
void Unk_00595e80(void) {}

// FUNCTION: LEGOBATMAN 0x00595e90
void Unk_00595e90(void) {}
