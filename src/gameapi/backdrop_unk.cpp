// gameapi/, file unknown: backdrop keyword parsers (0x00657f30..0x006581b0),
// reached through the Backdrop_ keyword table.

#include "../batman/nufpjmp_unk.h"
#include "../batman/worldinfo_type_unk.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_api.h"
#include "emptystring_unk.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

i32 NuFParGetInt(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/numath/nuvec.h"
#include "gamecamera_unk.h"

struct BDPIECE_s {
  nuhspecial_s special;        // 0x00
  BDPIECE_s *followed_by[10];  // 0x0c
  BDPIECE_s *preceeded_by[10]; // 0x34
  i32 followed_count;          // 0x5c
  i32 preceeded_count;         // 0x60
};
// Where a backdrop is and how it moves.
struct BDSCROLL_s {     // size 0x20
  nulisthdr_s nodes;    // 0x00, the live pieces
  f32 velx, vely, velz; // 0x08
  f32 posx, posy, posz; // 0x14
};
struct BACKDROP_s {
  BDPIECE_s pieces[12]; // 0x000
  BDSCROLL_s scroll;    // 0x4b0
  f32 sizex;            // 0x4d0
  f32 sizey;            // 0x4d4
  f32 sizez;            // 0x4d8
  i32 use_bb;           // 0x4dc
  u8 piece_count;       // 0x4e0
  u8 pad4e1[0x4e8 - 0x4e1];
  f32 delete_dist; // 0x4e8
};

// A live piece instance.
struct BDNODE_s {       // size 0x50
  nulistlnk_s link;     // 0x00
  BDPIECE_s *piece;     // 0x08
  BACKDROP_s *backdrop; // 0x0c
  numtx_s mtx;          // 0x10
};

struct BDSYS_s {           // size 0x3170
  BDNODE_s nodes[32];      // 0x0000
  BACKDROP_s backdrops[8]; // 0x0a00
  nulisthdr_s free_nodes;  // 0x3160
  i32 count;               // 0x3168
  i32 direction;           // 0x316c, 0/1 = +-x, 2/3 = +-y, 4/5 = +-z
};
void Backdrop_piece(NUFPAR *parser);
void Backdrop_velx(NUFPAR *parser);
void Backdrop_vely(NUFPAR *parser);
void Backdrop_velz(NUFPAR *parser);
void Backdrop_posx(NUFPAR *parser);
void Backdrop_posy(NUFPAR *parser);
void Backdrop_posz(NUFPAR *parser);
void Backdrop_useBB(NUFPAR *parser);
void Backdrop_sizex(NUFPAR *parser);
void Backdrop_sizey(NUFPAR *parser);
void Backdrop_sizez(NUFPAR *parser);
void Backdrop_deletedist(NUFPAR *parser);
void Backdrop_piece2(NUFPAR *parser);
void Backdrop_followed_by(NUFPAR *parser);
void Backdrop_preceeded_by(NUFPAR *parser);

nufpcomjmp_s g_unk009663a8[13] = {
    {"obj", (void (*)(NUFPAR *))Backdrop_piece},
    {"velx", (void (*)(NUFPAR *))Backdrop_velx},
    {"vely", (void (*)(NUFPAR *))Backdrop_vely},
    {"velz", (void (*)(NUFPAR *))Backdrop_velz},
    {"startposx", (void (*)(NUFPAR *))Backdrop_posx},
    {"startposy", (void (*)(NUFPAR *))Backdrop_posy},
    {"startposz", (void (*)(NUFPAR *))Backdrop_posz},
    {"useBB", (void (*)(NUFPAR *))Backdrop_useBB},
    {"sizex", (void (*)(NUFPAR *))Backdrop_sizex},
    {"sizey", (void (*)(NUFPAR *))Backdrop_sizey},
    {"sizez", (void (*)(NUFPAR *))Backdrop_sizez},
    {"deletedist", (void (*)(NUFPAR *))Backdrop_deletedist},
    {0, 0},
};
nufpcomjmp_s g_unk00966410[4] = {
    {"obj", (void (*)(NUFPAR *))Backdrop_piece2},
    {"followed_by", (void (*)(NUFPAR *))Backdrop_followed_by},
    {"preceeded_by", (void (*)(NUFPAR *))Backdrop_preceeded_by},
    {0, 0},
};
// The backdrop piece being configured.
BACKDROP_s *g_unk00ad0bfc = 0;
// The piece being configured.
static BDPIECE_s *g_unk00ad0c00 = 0;
WORLDINFO_s *g_unk00ad0c04 = 0;

i32 NuFParGetWord(NUFPAR *parser);
char *NuSpecialGetName(nuhspecial_s *sp);

struct nugscn_s;
i32 NuSpecialFind(nugscn_s *scene, nuhspecial_s *dest, char *name, i32 flags);

union variptr_u;

// only the g_unk00ad0c00 store is scheduled earlier than the original
void Backdrop_piece(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad0bfc != 0) {
    BDPIECE_s *piece = &g_unk00ad0bfc->pieces[g_unk00ad0bfc->piece_count++];
    g_unk00ad0c00 = piece;
    if (NuSpecialFind((nugscn_s *)g_unk00ad0c04->current_gscn, &piece->special,
                      parser->word_buf, 1) == 0)
      g_unk00ad0c00 = 0;
  }
}

void Backdrop_piece2(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad0bfc != 0) {
    g_unk00ad0c00 = 0;
    for (i32 i = 0; i < g_unk00ad0bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad0bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        g_unk00ad0c00 = &g_unk00ad0bfc->pieces[i];
        return;
      }
    }
  }
}

void Backdrop_followed_by(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad0bfc != 0 && g_unk00ad0c00 != 0 &&
      g_unk00ad0c00->followed_count < 10) {
    for (i32 i = 0; i < g_unk00ad0bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad0bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        BDPIECE_s *piece = g_unk00ad0c00;
        piece->followed_by[piece->followed_count] = &g_unk00ad0bfc->pieces[i];
        piece->followed_count++;
        return;
      }
    }
  }
}

void Backdrop_preceeded_by(NUFPAR *parser) {
  if (NuFParGetWord(parser) && g_unk00ad0bfc != 0 && g_unk00ad0c00 != 0 &&
      g_unk00ad0c00->preceeded_count < 10) {
    for (i32 i = 0; i < g_unk00ad0bfc->piece_count; i++) {
      char *name = NuSpecialGetName(&g_unk00ad0bfc->pieces[i].special);
      if (name != 0 && NuStrICmp(parser->word_buf, name) == 0) {
        BDPIECE_s *piece = g_unk00ad0c00;
        piece->preceeded_by[piece->preceeded_count] = &g_unk00ad0bfc->pieces[i];
        piece->preceeded_count++;
        return;
      }
    }
  }
}

void Backdrop_velx(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.velx = NuFParGetFloat(parser);
}

void Backdrop_vely(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.vely = NuFParGetFloat(parser);
}

void Backdrop_velz(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.velz = NuFParGetFloat(parser);
}

void Backdrop_posx(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.posx = NuFParGetFloat(parser);
}

void Backdrop_posy(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.posy = NuFParGetFloat(parser);
}

void Backdrop_posz(NUFPAR *parser) {
  g_unk00ad0bfc->scroll.posz = NuFParGetFloat(parser);
}

void Backdrop_sizex(NUFPAR *parser) {
  g_unk00ad0bfc->sizex = NuFParGetFloat(parser);
}

void Backdrop_sizey(NUFPAR *parser) {
  g_unk00ad0bfc->sizey = NuFParGetFloat(parser);
}

void Backdrop_sizez(NUFPAR *parser) {
  g_unk00ad0bfc->sizez = NuFParGetFloat(parser);
}

void Backdrop_useBB(NUFPAR *parser) {
  g_unk00ad0bfc->use_bb = NuFParGetInt(parser);
}

void Backdrop_deletedist(NUFPAR *parser) {
  g_unk00ad0bfc->delete_dist = NuFParGetFloat(parser);
}

i32 BackdropIsCurrentPlatform(NUFPAR *parser) {
  i32 n = 0;
  while (NuFParGetWord(parser) != 0) {
    n++;
    if (NuStrICmp(parser->word_buf, "PC") == 0) {
      return 1;
    }
  }
  return n == 0;
}

NUFPAR *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParPopCom(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void *GameBufferAlloc(variptr_u *buf, variptr_u *buf_end, i32 size);

void BackdropSys_Configure(WORLDINFO_s *world, char *config) {
  world->bd_sys = 0;
  if (world->current_gscn == 0) {
    return;
  }
  NUFPAR *parser = NuFParCreateMem("backdrop", config, 0xffff);
  if (parser == 0) {
    return;
  }
  world->bd_sys = (BDSYS_s *)GameBufferAlloc(
      &world->buffer_ptr, &world->buffer_end, sizeof(BDSYS_s));
  if (world->bd_sys == 0) {
    return;
  }
  g_unk00ad0c04 = world;
  g_unk00ad0c00 = 0;
  g_unk00ad0bfc = 0;
  NuFParPushCom(parser, g_unk009663a8);
  i32 inside = 0;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0 &&
                 BackdropIsCurrentPlatform(parser)) {
        g_unk00ad0bfc = &world->bd_sys->backdrops[world->bd_sys->count];
        inside = 1;
        world->bd_sys->count++;
        g_unk00ad0bfc->pieces[0].special.scene = 0;
        g_unk00ad0bfc->scroll.velx = -1.0f;
      }
    }
  }
  NuFParDestroy(parser);
  parser = NuFParCreateMem("backdrop", config, 0xffff);
  if (parser == 0) {
    return;
  }
  NuFParPushCom(parser, g_unk00966410);
  inside = 0;
  i32 n = 0;
  while (NuFParGetLine(parser)) {
    if (NuFParGetWord(parser)) {
      if (inside) {
        if (NuStrICmp(parser->word_buf, "backdrop_end") == 0) {
          inside = 0;
        } else {
          NuFParInterpretWord(parser);
        }
      } else if (NuStrICmp(parser->word_buf, "backdrop_start") == 0) {
        inside = 1;
        g_unk00ad0bfc = &world->bd_sys->backdrops[n];
        n++;
      }
    }
  }
  NuFParPopCom(parser);
  NuFParDestroy(parser);
  g_unk00ad0c04 = 0;
}

extern "C" void NuListAppend(NULISTHDR *list, NULISTLNK *node);
extern "C" void *memset(void *dest, int c, unsigned int n);
#pragma intrinsic(memset)

void Backdrop_initLists(BDSYS_s *sys) {
  if (sys != 0) {
    memset(&sys->free_nodes, 0, sizeof(nulisthdr_s));
    for (i32 i = 0; i < 32; i++) {
      NuListAppend(&sys->free_nodes, &sys->nodes[i].link);
    }
    for (i32 i = 0; i < 8; i++) {
      memset(&sys->backdrops[i].scroll.nodes, 0, sizeof(nulisthdr_s));
    }
  }
}

NULISTLNK *NuListGetHead(NULISTHDR *list);
NULISTLNK *NuListGetNext(NULISTHDR *list, NULISTLNK *node);
NULISTLNK *NuListGetTail(NULISTHDR *list);
extern "C" void NuListRemove(NULISTHDR *list, NULISTLNK *node);
int NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" void NuSpecialGetBounds(nuhspecial_s *special, nuvec_s *min,
                                   nuvec_s *max);
i32 qrand(void);

extern f32 FRAMETIME;

// Adds the next piece at the end the backdrop scrolls in from.
static BDNODE_s *FUN_006584c0(BACKDROP_s *bd, BDSYS_s *sys) {
  BDPIECE_s *next = 0;
  if (bd->piece_count == 0) {
    return 0;
  }
  BDNODE_s *node = (BDNODE_s *)NuListGetHead(&sys->free_nodes);
  if (node != 0) {
    NULISTHDR *list = &bd->scroll.nodes;
    BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
    nuvec_s pos;
    f32 prev_size;
    f32 size;
    nuvec_s mx, mn;
    i32 mode;
    if (tail != 0) {
      i32 idx = tail->piece - bd->pieces;
      if (bd->use_bb == 1) {
        NuSpecialGetBounds(&bd->pieces[idx].special, &mn, &mx);
      }
      mode = sys->direction;
      if (mode == 0 || mode == 1) {
        prev_size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
      } else if (mode == 2 || mode == 3) {
        prev_size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
      } else if (mode == 4 || mode == 5) {
        prev_size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
      }
      if (mode == 0 || mode == 2 || mode == 4) {
        if (tail->piece->preceeded_count != 0) {
          next =
              tail->piece
                  ->preceeded_by[qrand() /
                                 (0xffff / tail->piece->preceeded_count + 1)];
        } else {
          next = &bd->pieces[(idx + 1) % bd->piece_count];
        }
      } else if (mode == 1 || mode == 3 || mode == 5) {
        if (tail->piece->followed_count != 0) {
          next = tail->piece
                     ->followed_by[qrand() /
                                   (0xffff / tail->piece->followed_count + 1)];
        } else {
          next = &bd->pieces[(idx + 1) % bd->piece_count];
        }
      }
      pos.x = tail->mtx.m30;
      pos.y = tail->mtx.m31;
      pos.z = tail->mtx.m32;
    } else {
      prev_size = 0.0f;
      pos.z = pos.y = pos.x = 0.0f;
      next = &bd->pieces[0];
      mode = sys->direction;
      if (mode == 0) {
        pos.x = bd->delete_dist + GameCam->position.x;
      } else if (mode == 1) {
        pos.x = GameCam->position.x - bd->delete_dist;
      } else if (mode == 2) {
        pos.y = bd->delete_dist + GameCam->position.y;
      } else if (mode == 3) {
        pos.y = GameCam->position.y - bd->delete_dist;
      } else if (mode == 4) {
        pos.z = bd->delete_dist + GameCam->position.z;
      } else if (mode == 5) {
        pos.z = GameCam->position.z - bd->delete_dist;
      }
    }
    if (bd->use_bb == 1) {
      NuSpecialGetBounds(&next->special, &mn, &mx);
    }
    mode = sys->direction;
    if (mode == 0 || mode == 1) {
      size = bd->use_bb == 1 ? mx.x - mn.x : bd->sizex;
    } else if (mode == 2 || mode == 3) {
      size = bd->use_bb == 1 ? mx.y - mn.y : bd->sizey;
    } else if (mode == 4 || mode == 5) {
      size = bd->use_bb == 1 ? mx.z - mn.z : bd->sizez;
    }
    if (mode == 0) {
      pos.x = pos.x - (size + prev_size) * 0.5;
    } else if (mode == 1) {
      pos.x = (size + prev_size) * 0.5 + pos.x;
    } else if (mode == 2) {
      pos.y = pos.y - (size + prev_size) * 0.5;
    } else if (mode == 3) {
      pos.y = (size + prev_size) * 0.5 + pos.y;
    } else if (mode == 4) {
      pos.z = pos.z - (size + prev_size) * 0.5;
    } else if (mode == 5) {
      pos.z = (size + prev_size) * 0.5 + pos.z;
    }
    NuListRemove(&sys->free_nodes, &node->link);
    memset(node, 0, sizeof(BDNODE_s));
    NuListAppend(list, &node->link);
    nuvec_s t;
    mode = sys->direction;
    if (mode == 0 || mode == 1) {
      t.x = pos.x;
      t.y = bd->scroll.posy;
      t.z = bd->scroll.posz;
    } else if (mode == 2 || mode == 3) {
      t.x = bd->scroll.posx;
      t.y = pos.y;
      t.z = bd->scroll.posz;
    } else if (mode == 4 || mode == 5) {
      t.x = bd->scroll.posx;
      t.y = bd->scroll.posy;
      t.z = pos.z;
    }
    NuMtxSetTranslation(&node->mtx, &t);
    node->backdrop = bd;
    node->piece = next;
  }
  return node;
}

static void FUN_00658920(BDSYS_s *sys, BDNODE_s *node) {
  if (sys != 0 && node != 0) {
    NuListRemove(&node->backdrop->scroll.nodes, &node->link);
    node->link.next = 0;
    NuListAppend(&sys->free_nodes, &node->link);
  }
}

void FUN_00658960(BDSYS_s *sys) {
  if (sys == 0) {
    return;
  }
  i32 *mode = &sys->direction;
  BACKDROP_s *bd = &sys->backdrops[0];
  if (sys->backdrops[0].scroll.velx > 0.0f) {
    *mode = 0;
  } else if (bd->scroll.velx < 0.0f) {
    *mode = 1;
  } else if (bd->scroll.vely > 0.0f) {
    *mode = 2;
  } else if (bd->scroll.vely < 0.0f) {
    *mode = 3;
  } else if (bd->scroll.velz > 0.0f) {
    *mode = 4;
  } else if (bd->scroll.velz < 0.0f) {
    *mode = 5;
  }
  for (i32 i = 0; i < sys->count; i++, bd++) {
    BDSCROLL_s *scroll = &bd->scroll;
    NULISTHDR *list = &scroll->nodes;
    BDNODE_s *node = (BDNODE_s *)NuListGetHead(list);
    BDNODE_s *next;
    for (; node != 0; node = next) {
      next = (BDNODE_s *)NuListGetNext(list, &node->link);
      BACKDROP_s *nbd = node->backdrop;
      node->mtx.m30 = nbd->scroll.velx * FRAMETIME + node->mtx.m30;
      node->mtx.m31 = nbd->scroll.vely * FRAMETIME + node->mtx.m31;
      node->mtx.m32 = nbd->scroll.velz * FRAMETIME + node->mtx.m32;
      if (*mode == 0) {
        if (node->mtx.m30 > nbd->delete_dist + GameCam->position.x) {
          FUN_00658920(sys, node);
        }
      } else if (*mode == 1) {
        if (node->mtx.m30 < GameCam->position.x - nbd->delete_dist) {
          FUN_00658920(sys, node);
        }
      } else if (*mode == 2) {
        if (node->mtx.m31 > nbd->delete_dist + GameCam->position.y) {
          FUN_00658920(sys, node);
        }
      } else if (*mode == 3) {
        if (node->mtx.m31 < GameCam->position.y - nbd->delete_dist) {
          FUN_00658920(sys, node);
        }
      } else if (*mode == 4) {
        if (node->mtx.m32 > nbd->delete_dist + GameCam->position.z) {
          FUN_00658920(sys, node);
        }
      } else if (*mode == 5) {
        if (node->mtx.m32 < GameCam->position.z - nbd->delete_dist) {
          FUN_00658920(sys, node);
        }
      }
    }
    BDNODE_s *tail = (BDNODE_s *)NuListGetTail(list);
    if (*mode == 0) {
      while (tail == 0 || tail->mtx.m30 > scroll->posx + GameCam->position.x) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 1) {
      while (tail == 0 || tail->mtx.m30 < scroll->posx + GameCam->position.x) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
    if (*mode == 2) {
      while (tail == 0 || tail->mtx.m31 > scroll->posy + GameCam->position.y) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 3) {
      while (tail == 0 || tail->mtx.m31 < scroll->posy + GameCam->position.y) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
    if (*mode == 4) {
      while (tail == 0 || tail->mtx.m32 > scroll->posz + GameCam->position.z) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    } else if (*mode == 5) {
      while (tail == 0 || tail->mtx.m32 < scroll->posz + GameCam->position.z) {
        tail = FUN_006584c0(bd, sys);
        if (tail == 0) {
          break;
        }
      }
    }
  }
}

void Unk00658d90(BDSYS_s *sys) {
  if (sys) {
    for (i32 i = 0; i < sys->count; i++) {
      NULISTHDR *list = &sys->backdrops[i].scroll.nodes;
      for (NULISTLNK *n = NuListGetHead(list); n; n = NuListGetNext(list, n)) {
        NuSpecialDrawAt(&((BDNODE_s *)n)->piece->special,
                        &((BDNODE_s *)n)->mtx);
      }
    }
  }
}

void FUN_00658e00(void) {}
