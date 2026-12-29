// nu2api/numusic/sfx_unk.c: the CRC-32 over the table built by CRC_Init (after
// ref/saga/src/gamelib/crc/crc.cpp), the sound groups, the sfx config, the
// music and the debris emitters. File name unproven. First part of
// gameapi/debrisall_unk.c.

// The object's debug print, its output compiled out.
// FUNCTION: LEGOBATMAN 0x00557d10
static void Unk_00557d10(const void *fmt, ...) {
  const void **args = &fmt;
  *args = 0;
}

#include "../gamelib/crc_unk.h"
#include "../nucore/common.h"
#include "../numath/nuinline_unk.h"
#include "../numath/numtx_inline_unk.h"
#include "../numath/nutrig_unk.h"
#include <string.h>

u32 NuRandIntSeeded(u32 *seed);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00557fc0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00558020
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005580f0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005581c0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00557d20
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00557d40
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00557d80
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00557db0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00557ef0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557f90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557fa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define CRC32_POLY 0x04c11db7

#include "../nucore/numem.h"
// GLOBAL: LEGOBATMAN 0x00a28b5c
extern i32 g_crc_initialised;
// GLOBAL: LEGOBATMAN 0x00a0f9c0
extern u32 *g_crc_table;

// FUNCTION: LEGOBATMAN 0x00558290
void CRC_Init(VARIPTR *buffer_start, VARIPTR buffer_end) {
  u32 i;
  u32 crc;
  u32 top;
  i32 j;

  if (g_crc_initialised != 0)
    return;
  g_crc_table = (u32 *)((buffer_start->addr + 3) & ~3);
  buffer_start->addr = ((buffer_start->addr + 3) & ~3) + 0x400;
  for (i = 0; i < 0x100; i++) {
    crc = i << 24;
    for (j = 0; j < 8; j++) {
      top = crc >> 31;
      crc <<= 1;
      if (top != 0)
        crc ^= CRC32_POLY;
    }
    g_crc_table[i] = crc;
  }
  g_crc_initialised = 1;
}

// FUNCTION: LEGOBATMAN 0x00558370
u32 CRC_Process(const void *data, u32 size) {
  u32 crc = 0;
  u32 i;

  for (i = 0; i < size; i++)
    crc = (crc << 8) ^ g_crc_table[((const u8 *)data)[i] ^ (crc >> 24)];
  return crc;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583b0
u32 CRC_ProcessString(const char *str) {
  u32 reg = 0;
  u32 top;

  while (*str != '\0') {
    top = (reg >> 24) ^ *str++;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583f0
u32 CRC_ProcessStringN(const char *str, u32 size) {
  u32 reg = 0;
  u32 i;
  u32 top;

  i = 0;
  while (str[i] != '\0' && i < size) {
    top = (reg >> 24) ^ str[i++];
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHash there)
// FUNCTION: LEGOBATMAN 0x00558440
u32 CRC_ProcessStringIgnoreCase(const char *str) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0') {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHashN there)
// FUNCTION: LEGOBATMAN 0x00558480
u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0' && i < size) {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct SFX_GROUP { // size 0x8
  i16 first_sample;        // 0x0
  i16 sample_count;        // 0x2
  i16 cursor;              // 0x4
  i16 unknown_0006;        // 0x6
} SFX_GROUP;

extern u32 nusound_seed;

extern i16 NuSound3GroupSampleIds[1200];

extern SFX_GROUP NuSound3Groups[240];

// GLOBAL: LEGOBATMAN 0x009e9468
extern u16 SfxBits[100];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005584d0
void SetSfxBit_OnEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558500
void SetSfxBit_OffEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      SfxBits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558540
i32 SfxBitEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      if (SfxBits[word] & (u16)(1 << (sfx_id & 0xf))) {
        return 1;
      }
      return 0;
    }
  }
  return -1;
}

typedef struct SOUNDINFO_00558580 {
  char pad0[4];
  i32 sfx_id : 15;
  char pad1[0x38];
} SOUNDINFO_00558580;

typedef struct nusoundinfo_s {
  char *sfx_name; // 0x00
  u32 pad4[3];
  i16 next; // 0x10
  u16 pad12;
  u32 pad14[(0x40 - 0x14) / 4];
} NUSOUNDINFO;
// GLOBAL: LEGOBATMAN 0x00a0f7e4
extern NUSOUNDINFO *g_soundInfo;

// FUNCTION: LEGOBATMAN 0x00558580
void SetSfxBitOnByIndex(i32 index) {
  i32 sfx_id;
  i32 word;
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    sfx_id = ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id;
    if ((u32)sfx_id <= 0x63f) {
      word = sfx_id / 16;
      if (word < 100) {
        SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005585d0
void SetSfxBit_Off(i32 index) {
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    SetSfxBit_OffEx(((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// FUNCTION: LEGOBATMAN 0x00558630
i32 SfxBit(i32 index) {
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    return SfxBitEx(((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
  return 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558660
void SetSfxBitTab_OnEx(u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      bits[word] |= (u16)(1u << (sfx_id & 0xf));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005586a0
void SetSfxBitTab_OffEx(u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      bits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005586e0
i32 SfxBitTabEx(const u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      if (bits[word] & (u16)(1 << (sfx_id & 0xf))) {
        return 1;
      }
      return 0;
    }
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558720
void SetSfxBitTab_On(u16 *bits, i32 index) {
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    SetSfxBitTab_OnEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558770
void SetSfxBitTab_Off(u16 *bits, i32 index) {
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    SetSfxBitTab_OffEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// FUNCTION: LEGOBATMAN 0x005587d0
i32 SfxBitTab(const u16 *bits, i32 index) {
  if (index >= 0 && (SOUNDINFO_00558580 *)g_soundInfo != 0) {
    return SfxBitTabEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558800
void SfxBitsSetAll(u16 *bits) { memset(bits, -1, 200); }

// FUNCTION: LEGOBATMAN 0x00558820
void SfxBitsCopyFromGlobal(u16 *bits) { NuMemCpy(bits, SfxBits, 200); }

// FUNCTION: LEGOBATMAN 0x00558840
void SfxBitsRestore(u16 *bits) { NuMemCpy(SfxBits, bits, 200); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558860
void SfxBitMaskTable(u16 *bits, const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    bits[index] &= mask[index];
  }
}

// GLOBAL: LEGOBATMAN 0x00a0f8f0
extern u16 g_globalSfxBits[100];

// FUNCTION: LEGOBATMAN 0x005588c0
void SfxBitsCopyGlobalToGlobal(void) {
  NuMemCpy(SfxBits, g_globalSfxBits, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005588e0
void PrepareSounds(const u16 *sounds) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] |= sounds[index];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558940
void PrepareAllSounds(void) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] = 0xffff;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558960
void MaskSounds(const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    SfxBits[index] &= mask[index];
  }
}

extern i32 g_numGroups;
extern i32 g_lenGroupBuffer;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005589c0
void GroupBuffer_MoveToEnd(i32 group_id) {
  i32 buffer_length = g_lenGroupBuffer;
  i32 first_sample = NuSound3Groups[group_id].first_sample;
  i32 sample_count = NuSound3Groups[group_id].sample_count;
  i32 group_end = sample_count + first_sample;
  i32 index;

  if (group_end == buffer_length) {
    return;
  }
  NuSound3Groups[group_id].first_sample = (i16)buffer_length;
  NuMemCpy(&NuSound3GroupSampleIds[buffer_length],
           &NuSound3GroupSampleIds[first_sample], sample_count * 2);
  NuMemCpy(&NuSound3GroupSampleIds[first_sample],
           &NuSound3GroupSampleIds[group_end],
           (g_lenGroupBuffer - first_sample) * 2);
  for (index = 0; index < g_numGroups; index++) {
    if (NuSound3Groups[index].first_sample > first_sample) {
      NuSound3Groups[index].first_sample -= (i16)sample_count;
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558a60
void GroupBuffer_AddToGroup(i32 group_id, i32 sample_id) {
  if (g_lenGroupBuffer == 0x4b0) {
    return;
  }
  NuSound3GroupSampleIds[g_lenGroupBuffer++] = (i16)sample_id;
  NuSound3Groups[group_id].sample_count++;
  NuSound3Groups[group_id].cursor = 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558aa0
void GroupBuffer_RemoveFromGroup(i32 group_id, i32 sample_id) {
  i32 first_sample = NuSound3Groups[group_id].first_sample;
  i32 group_end = first_sample + NuSound3Groups[group_id].sample_count;
  i32 found = -1;
  i32 index;

  for (index = first_sample; index < group_end; index++) {
    if (NuSound3GroupSampleIds[index] == sample_id) {
      found = index;
      break;
    }
  }
  if (found == -1) {
    return;
  }
  NuMemCpy(&NuSound3GroupSampleIds[found], &NuSound3GroupSampleIds[found + 1],
           (g_lenGroupBuffer - found - 1) * 2);
  g_lenGroupBuffer--;
  NuSound3Groups[group_id].sample_count--;
  NuSound3Groups[group_id].cursor = 0;
}

typedef struct SOUNDINFO_00558c20 {
  char pad0[0x14];
  i16 group;
  char pad1[0x2a];
} SOUNDINFO_00558c20;

// GLOBAL: LEGOBATMAN 0x00a28b34
static i32 g_soundNameIndex = 0;
// GLOBAL: LEGOBATMAN 0x00a28b38
i32 g_lenGroupBuffer = 0;
i32 g_numGroups = 0;
extern i32 g_sfxFileCount;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558b20
void GroupBuffer_RemoveGroup(i32 group_id) {
  i32 first_sample;
  i32 sample_count;
  i32 index;

  if (group_id == -1) {
    return;
  }
  first_sample = NuSound3Groups[group_id].first_sample;
  sample_count = NuSound3Groups[group_id].sample_count;
  NuMemCpy(&NuSound3GroupSampleIds[first_sample],
           &NuSound3GroupSampleIds[first_sample + sample_count],
           (g_lenGroupBuffer - sample_count - first_sample) * 2);
  g_lenGroupBuffer -= sample_count;
  for (index = 0; index < g_numGroups; index++) {
    if (NuSound3Groups[index].first_sample > first_sample) {
      NuSound3Groups[index].first_sample -= (i16)sample_count;
    }
  }
  NuMemCpy(&NuSound3Groups[group_id], &NuSound3Groups[group_id + 1],
           (g_numGroups - 1) * sizeof(SFX_GROUP));
  g_numGroups--;
  if ((SOUNDINFO_00558c20 *)g_soundInfo != 0) {
    i32 count;

    index = g_sfxFileCount;
    for (count = g_soundNameIndex; index < count; index++) {
      if (((SOUNDINFO_00558c20 *)g_soundInfo)[index].group > group_id) {
        ((SOUNDINFO_00558c20 *)g_soundInfo)[index].group--;
      } else if (((SOUNDINFO_00558c20 *)g_soundInfo)[index].group == group_id) {
        ((SOUNDINFO_00558c20 *)g_soundInfo)[index].group = -1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00558c20
i32 GroupBuffer_MakeGroup(i32 sound_index) {
  i32 n = g_numGroups;
  if (n != 0xf0 && (SOUNDINFO_00558c20 *)g_soundInfo != 0 &&
      g_lenGroupBuffer != 0x4b0) {
    NuSound3Groups[n].first_sample = (i16)g_lenGroupBuffer;
    NuSound3Groups[n].sample_count = 1;
    NuSound3Groups[g_numGroups].cursor = 0;
    ((SOUNDINFO_00558c20 *)g_soundInfo)[sound_index].group = (i16)n;
    NuSound3GroupSampleIds[g_lenGroupBuffer] = (i16)sound_index;
    g_lenGroupBuffer++;
    return g_numGroups++;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ca0
i32 GroupBuffer_InGroup(i32 group_id, i32 sample_id) {
  i32 index = NuSound3Groups[group_id].first_sample;
  i32 group_end = index + NuSound3Groups[group_id].sample_count;

  for (; index < group_end; index++) {
    if (NuSound3GroupSampleIds[index] == sample_id) {
      return 1;
    }
  }
  return 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ce0
i32 GroupBuffer_GetSample(i32 group_id, i32 sequential) {
  SFX_GROUP *group = &NuSound3Groups[group_id];
  i32 first_sample = group->first_sample;
  i32 sample_count = group->sample_count;

  if (sequential != 0) {
    i32 cursor = group->cursor;
    i32 next_cursor = (u16)group->cursor + 1;
    group->cursor = (i16)next_cursor;
    if (group->cursor >= sample_count) {
      group->cursor = 0;
    }
    return NuSound3GroupSampleIds[first_sample + cursor];
  }

  nusound_seed = NuRandIntSeeded(&nusound_seed);
  if (sample_count == 0) {
    sample_count = 1;
  }
  return NuSound3GroupSampleIds[first_sample +
                                ((nusound_seed >> 16) % sample_count)];
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d60
i32 GroupBuffer_GetNumInGroup(i32 group_id) {
  return NuSound3Groups[group_id].sample_count;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d70
i32 GroupBuffer_GetSampleByIndex(i32 group_id, i32 sample_index) {
  return NuSound3GroupSampleIds[NuSound3Groups[group_id].first_sample +
                                sample_index];
}

#include "../nucore/numem.h"
#include "../nucore/nustring.h"
#include "../numath/nufloat.h"
#include "../nusound/nusound_api.h"
#include "numusic_types.h"
#include "sfx_id.h"
#include <string.h>

i32 NuStrNICmp(const char *a, const char *b, i32 n);

// GLOBAL: LEGOBATMAN 0x009f7a30
extern i16 *g_soundMap;

// FUNCTION: LEGOBATMAN 0x00558d90
// close: block layout only; orig puts the map/flag "return -1" inline and
// does not align the loop head, this moves it to the end and pads the loop.
i32 GetSfxId(const char *name) {
  NUSOUNDINFO *info;
  i16 *map;
  i32 index;
  if (name == 0)
    return -1;
  info = g_soundInfo;
  if (info == 0)
    return -1;
  map = g_soundMap;
  if (map == 0)
    return -1;
  if (g_crc_table == 0)
    return -1;
  index = map[CRC_ProcessStringIgnoreCase(name) & 0xff];
  if (index != -1) {
    do {
      if (NuStrNICmp(name, info[index].sfx_name, 32) == 0) {
        return index;
      }
      info = g_soundInfo;
      index = info[index].next;
    } while (index != -1);
  }
  return -1;
}

#include "../nufile/nufpar.h"
#include "../numath/nuvec.h"

void PlaySfxByIdEx(i32 sfx_id, struct nuvec_s *position, f32 volume, f32 pitch);

// GLOBAL: LEGOBATMAN 0x00a28c80
extern f32 debris_render_global_time;

// FUNCTION: LEGOBATMAN 0x00558e20
i32 FindSfxByName(const char *name, i32 n) {
  i32 i;
  if (g_soundInfo == 0) {
    return -1;
  }
  i = 0;
  do {
    if (NuStrNICmp(name, g_soundInfo[i].sfx_name, n) == 0) {
      return i;
    }
    i++;
  } while (i < 1600);
  Unk_00557d10(name);
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00558e80
char *FUN_00558e80(i32 sfx_id) {
  if (sfx_id >= 0 && g_soundInfo != 0) {
    return g_soundInfo[sfx_id].sfx_name;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095da18
extern f32 g_masterVolume;

// FUNCTION: LEGOBATMAN 0x00558ea0
void SetSfxGlobalF32(f32 v) { g_masterVolume = v; }

// GLOBAL: LEGOBATMAN 0x0095da1c
extern f32 g_audioFadeLevel;

// FUNCTION: LEGOBATMAN 0x00558eb0
f32 Unk_00558eb0(void) { return g_masterVolume; }

// FUNCTION: LEGOBATMAN 0x00558ec0
void Unk_00558ec0(f32 level) { g_audioFadeLevel = level; }

// FUNCTION: LEGOBATMAN 0x00558ed0
f32 Unk_00558ed0(void) { return g_audioFadeLevel; }

// FUNCTION: LEGOBATMAN 0x00558ee0
i32 IsSfxLooping(i32 id) {
  if (id == -1 || g_soundInfo == 0)
    return -1;
  return (g_soundInfo[id].pad4[0] >> 15) & 1;
}

typedef struct SfxPlayInfo {
  char *name; // 0x00
  union {
    u32 sample_flags;
    struct {
      i32 index : 15;
      u32 loop : 1;
      u32 seq : 1;
      u32 global : 1;
      u32 disabled : 1;
      u32 comment : 1;
      u32 dirty : 1;
      u32 revertable : 1;
      u32 nofade : 1;
    };
  }; // 0x04
  i32 pitch;   // 0x08
  i8 priority; // 0x0c
  u8 pad0d[5];
  i16 volume; // 0x12
  i16 group;  // 0x14
  u16 pad16;
  f32 pan;             // 0x18
  f32 pitch_rnd;       // 0x1c
  f32 volume_rnd;      // 0x20
  f32 falloff_near;    // 0x24
  f32 falloff_far;     // 0x28
  f32 buzz_timer;      // 0x2c
  i32 rumble_strength; // 0x30
  f32 rumble_sustain;  // 0x34
  f32 rumble_release;  // 0x38
  u8 pad3c[4];
} SfxPlayInfo;

typedef struct SfxListenerView {
  u8 pad0[0x20];
  struct nuvec_s forward; // 0x20
  f32 pad2c;
  struct nuvec_s position; // 0x30
} SfxListenerView;

extern i32 GroupBuffer_GetSample(i32 group_id, i32 sequential);
void *FUN_00533d90(void);
extern f32 numusicGetDuckVolume();
unsigned int NuRandIntSeeded(unsigned int *seed);
float NuRandFloatSeeded(unsigned int *seed);
void NuVecAdd(struct nuvec_s *out, struct nuvec_s *a, struct nuvec_s *b);
void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5,
                          float p6, int p7, float p8, float p9);
void NuSoundUnk00535360(const float *pos, int chan, int vol, int p4, int p5,
                        float p6, int p7, float p8, float p9, int p10);
void NuSoundUnk00535470(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9);
void NuSoundUnk005352a0(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9);
void NuSoundUnk00535320(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8);

// GLOBAL: LEGOBATMAN 0x0094eaac
extern f32 g_nuSoundFadeStart;
// GLOBAL: LEGOBATMAN 0x0094eaa8
extern f32 g_unk0094eaa8;
// GLOBAL: LEGOBATMAN 0x009e7bd8
extern NUVEC nusound_special_positions[5];
// GLOBAL: LEGOBATMAN 0x00a2957c
extern struct nuvec_s g_listenerLoopPosition;

#define SFX_INFO(i) (((SfxPlayInfo *)g_soundInfo)[i])

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558f10
void PlaySfxByIdEx(i32 sfx_id, struct nuvec_s *position, f32 volume,
                   f32 pitch) {
  SfxListenerView *listener;
  i32 priority;
  i32 sample_id;
  i32 voice_volume;
  i32 pitch_parameter;
  i32 volume_left;
  i32 volume_right;
  i32 loop;
  i32 rumble_strength;
  f32 pan;
  f32 buzz_timer;
  f32 rumble_sustain;
  f32 rumble_release;
  f32 saved_fade_start = 0.0f;
  f32 saved_fade_end = 0.0f;
  f32 volume_scale;

  if (sfx_id == -1) {
    return;
  }

  if (g_soundInfo == 0 || SFX_INFO(sfx_id).disabled != 0 ||
      SFX_INFO(sfx_id).comment != 0) {
    return;
  }

  priority = SFX_INFO(sfx_id).priority;
  if ((i16)SFX_INFO(sfx_id).group != -1) {
    sfx_id = GroupBuffer_GetSample((i16)SFX_INFO(sfx_id).group,
                                   SFX_INFO(sfx_id).seq);
  }

  sample_id = SFX_INFO(sfx_id).index;
  pitch_parameter = (i32)((f64)SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  pan = SFX_INFO(sfx_id).pan;
  loop = SFX_INFO(sfx_id).loop;
  buzz_timer = SFX_INFO(sfx_id).buzz_timer;
  rumble_sustain = SFX_INFO(sfx_id).rumble_sustain;
  rumble_strength = SFX_INFO(sfx_id).rumble_strength;
  rumble_release = SFX_INFO(sfx_id).rumble_release;

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    saved_fade_start = g_nuSoundFadeStart;
    saved_fade_end = g_unk0094eaa8;
    g_nuSoundFadeStart = saved_fade_start * SFX_INFO(sfx_id).falloff_near * 0.5;
    g_unk0094eaa8 = SFX_INFO(sfx_id).falloff_far * saved_fade_end / 15.0;
  }

  listener = (SfxListenerView *)FUN_00533d90();
  if (((u32)position < (u32)nusound_special_positions ||
       (u32)position > (u32)nusound_special_positions + 0x30) &&
      position != NULL) {
    if ((position->x - listener->position.x) *
                (position->x - listener->position.x) +
            (position->y - listener->position.y) *
                (position->y - listener->position.y) +
            (position->z - listener->position.z) *
                (position->z - listener->position.z) >
        g_unk0094eaa8 * g_unk0094eaa8) {
      if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
          SFX_INFO(sfx_id).falloff_far != 0.0f) {
        g_nuSoundFadeStart = saved_fade_start;
        g_unk0094eaa8 = saved_fade_end;
      }
      return;
    }
  }

  if (pitch != 1.0f) {
    pitch_parameter =
        (i32)((f64)pitch * SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  }
  if (volume != 1.0f) {
    if (volume > 1.0f) {
      volume = 1.0f;
    }
    volume_scale = (f32)SFX_INFO(sfx_id).volume * volume;
  } else {
    volume_scale = (f32)SFX_INFO(sfx_id).volume;
  }
  if (SFX_INFO(sfx_id).nofade == 0) {
    volume_scale *= g_audioFadeLevel;
    volume_scale *= numusicGetDuckVolume();
  }
  voice_volume = (i32)(volume_scale * g_masterVolume);

  if (SFX_INFO(sfx_id).pitch_rnd != 0.0f) {
    f32 pitch_variation =
        NuRandFloatSeeded(&nusound_seed) * SFX_INFO(sfx_id).pitch_rnd;
    if ((NuRandIntSeeded(&nusound_seed) & 1u) != 0) {
      pitch_variation = 1.0f + pitch_variation;
    } else {
      pitch_variation = (f32)(1.0 - (f64)pitch_variation * 0.5);
    }
    pitch_parameter = (i32)(pitch_parameter * pitch_variation);
    if (SFX_INFO(sfx_id).loop) {
      pitch_parameter = -pitch_parameter;
    }
  }
  if (SFX_INFO(sfx_id).volume_rnd != 0.0f) {
    f32 volume_factor =
        1.0f + NuRandFloatSeeded(&nusound_seed) * SFX_INFO(sfx_id).volume_rnd;
    voice_volume = (i32)((f64)volume_factor * (f64)voice_volume);
  }

  if ((u32)sample_id <= 1599u) {
    if (position != NULL) {
      if (loop != 0) {
        NuSoundPlay3dLoopSfx((const float *)position, sample_id, voice_volume,
                             voice_volume, pitch_parameter, buzz_timer,
                             rumble_strength, rumble_sustain, rumble_release);
      } else if (priority != 0) {
        NuSoundUnk00535360((const float *)position, sample_id, voice_volume,
                           voice_volume, pitch_parameter, buzz_timer,
                           rumble_strength, rumble_sustain, rumble_release,
                           priority);
      } else {
        NuSoundUnk00535470((i32)position, sample_id, voice_volume, voice_volume,
                           pitch_parameter, buzz_timer, rumble_strength,
                           rumble_sustain, rumble_release);
      }
    } else {
      volume_left =
          pan < 0.0f ? voice_volume : (i32)((1.0f - pan) * voice_volume);
      volume_right =
          pan > 0.0f ? voice_volume : (i32)((1.0f + pan) * voice_volume);
      if (loop == 0) {
        if (priority != 0) {
          NuSoundUnk005352a0(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release, priority);
        } else {
          NuSoundUnk00535320(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release);
        }
      } else {
        listener = (SfxListenerView *)FUN_00533d90();
        g_listenerLoopPosition = listener->position;
        NuVecAdd(&g_listenerLoopPosition, &g_listenerLoopPosition,
                 &listener->forward);
        NuSoundPlay3dLoopSfx((const float *)&g_listenerLoopPosition, sample_id,
                             volume_left, volume_right, pitch_parameter,
                             buzz_timer, rumble_strength, rumble_sustain,
                             rumble_release);
      }
    }
  }

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    g_nuSoundFadeStart = saved_fade_start;
    g_unk0094eaa8 = saved_fade_end;
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x00559480
void PlaySfxAndSetVolume(char *name, struct nuvec_s *position, f32 volume) {
  i32 id = GetSfxId(name);
  if (id != -1) {
    PlaySfxByIdEx(id, position, volume, 1.0f);
  }
}

i32 NuFParGetWord(NUFPAR *parser);
f32 NuFParGetFloat(NUFPAR *parser);
i32 NuFParPushCom(NUFPAR *parser, void *commands);
i32 NuFParGetInt(NUFPAR *parser);
int NuSoundParseReverbEffect(struct nufpar_s *parser, void *buffer, void *ptr);
int NuSoundCreateReverbEffect(void *buffer, void *ptr);
extern i32 GroupBuffer_MakeGroup(i32 sfx_id);

typedef struct SoundGroup {
  i16 first_sample;
  i16 sample_count;
  i16 field_0x4;
  i16 field_0x6;
} SoundGroup;

typedef struct reverbdef_s {
  char name[0x20]; // 0x00
  void *effect;    // 0x20
} REVERBDEF;

// GLOBAL: LEGOBATMAN 0x00a28b48
extern f32 g_audioVersion;
// GLOBAL: LEGOBATMAN 0x009e81c8
SFX_GROUP NuSound3Groups[240] = {0};
// GLOBAL: LEGOBATMAN 0x009e8a08
i16 NuSound3GroupSampleIds[1200] = {0};
// GLOBAL: LEGOBATMAN 0x00a28c60
extern i32 num_reverb_defs;
// GLOBAL: LEGOBATMAN 0x009f5f00
extern REVERBDEF reverb_defs[64];
// GLOBAL: LEGOBATMAN 0x009e8948
extern char reverb_buffer[4];
// GLOBAL: LEGOBATMAN 0x00a28b60
extern char g_audioBasePath[256];
typedef struct nufpcomjmp_s {
  char *fn_name;
  void (*fn)(NUFPAR *parser);
} NUFPCOMJMP;

extern NUFPCOMJMP audioCom[];

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005594c0
void PlaySfxAndSetPitch(char *name, NUVEC *position, f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00559500
void PlaySfxAndSetVolumeAndPitch(char *name, NUVEC *position, f32 volume,
                                 f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, volume, pitch);
  }
}

typedef struct SfxEntryView {
  char *name; // 0x00
  u32 flags;  // 0x04
  i32 f08;    // 0x08
  u8 f0c;     // 0x0c
  u8 pad0d[3];
  i16 f10;         // 0x10
  u16 f12;         // 0x12
  u16 f14;         // 0x14
  u16 f16;         // 0x16
  f32 f18;         // 0x18
  f32 f1c;         // 0x1c
  f32 f20;         // 0x20
  f32 f24;         // 0x24
  f32 f28;         // 0x28
  f32 f2c;         // 0x2c
  i32 f30;         // 0x30
  f32 f34;         // 0x34
  f32 f38;         // 0x38
  const char *f3c; // 0x3c
} SfxEntryView;

// GLOBAL: LEGOBATMAN 0x009f7a34
extern SfxEntryView *g_soundInfoDefaults;
// GLOBAL: LEGOBATMAN 0x00a02fa0
extern char g_soundNames[51232];

// FUNCTION: LEGOBATMAN 0x00559540
void SfxResetEntry(i32 id) {
  if (g_soundInfo == 0) {
    return;
  }
#define SFXE ((SfxEntryView *)g_soundInfo)[id]
  SFXE.flags |= 0x7fff;
  SFXE.name = g_soundNames + g_soundNameIndex * 32;
  SFXE.f08 = 0x5622;
  SFXE.f0c = 0;
  SFXE.f18 = 0.0f;
  SFXE.flags &= 0xffbfffff;
  SFXE.f12 = 0x3fff;
  SFXE.f1c = 0.0f;
  SFXE.f20 = 0.0f;
  SFXE.f14 = 0xffff;
  SFXE.flags &= 0xffff7fff;
  SFXE.flags &= 0xfffeffff;
  SFXE.flags &= 0xfffdffff;
  SFXE.flags &= 0xfffbffff;
  SFXE.flags &= 0xffefffff;
  SFXE.f24 = 0.0f;
  SFXE.f28 = 0.0f;
  SFXE.f2c = 0.0f;
  SFXE.f30 = 0;
  SFXE.f34 = 0.0f;
  SFXE.f38 = 0.0f;
  SFXE.f16 = 0;
  SFXE.flags &= 0xffdfffff;
  g_soundInfoDefaults[id] = SFXE;
#undef SFXE
}

// keyword "Audio" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x00559690
void fnAudioAudio(NUFPAR *fpar) { g_audioVersion = NuFParGetFloat(fpar); }

// GLOBAL: LEGOBATMAN 0x00a0f9b8
extern SFX_FILE_INFO *g_sfxFileInfo;
// GLOBAL: LEGOBATMAN 0x00a0fa50
extern char g_sfxFilenameSlots[1601][64];
// GLOBAL: LEGOBATMAN 0x00a28b2c
static i32 g_unk00a28b2c = 0;
// GLOBAL: LEGOBATMAN 0x00a28b30
static i32 g_numSfxNames = 0;
// GLOBAL: LEGOBATMAN 0x009e9580
extern i32 g_sfxRefCounts[1601];

// keyword "Sample" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x005596b0
void fnAudioSample(NUFPAR *fpar) {
  u32 hash;
  i32 i;
  f32 pan;
  f32 pitch_rnd;
  f32 volume_rnd;
  f32 falloff_near;
  f32 falloff_far;
  f32 buzz_timer;
  f32 rumble_sustain;
  f32 rumble_release;
  i32 priority;
  i32 volume;
  i32 rumble_strength;
  i32 category;
  char path[256];

  if (g_soundInfo == 0) {
    return;
  }
#define SFXE ((SfxEntryView *)g_soundInfo)[g_soundNameIndex]
  SfxResetEntry(g_soundNameIndex);
  while (NuFParGetWord(fpar) != 0) {
    if (NuStrICmp(fpar->word_buf, "disable") == 0) {
      SFXE.flags |= 0x40000;
    } else if (NuStrICmp(fpar->word_buf, "comment") == 0) {
      SFXE.flags |= 0x80000;
    } else if (NuStrICmp(fpar->word_buf, "name") == 0) {
      NuFParGetWord(fpar);
      NuStrNCpy(g_soundNames + g_soundNameIndex * 32, fpar->word_buf, 0x20);

      SFXE.name = g_soundNames + g_soundNameIndex * 32;
      hash = CRC_ProcessStringIgnoreCase(g_soundNames + g_soundNameIndex * 32) &
             0xff;

      if (g_soundMap[hash] != -1) {
        SFXE.f10 = g_soundMap[hash];
        g_soundMap[hash] = g_soundNameIndex;
      } else {
        g_soundMap[hash] = g_soundNameIndex;
        SFXE.f10 = -1;
      }
    } else if (NuStrICmp(fpar->word_buf, "fname") == 0) {
      NuFParGetWord(fpar);
      NuStrCpy(path, g_audioBasePath);
      NuStrCat(path, fpar->word_buf);
      NuStrCat(path, ".wav");

      if ((SFXE.flags & 0xc0000) == 0) {
        i = 0;
        for (; i < g_unk00a28b2c; i++) {
          if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
            SFXE.flags = (SFXE.flags & ~0x7fffu) | (i & 0x7fff);
            SFXE.f3c = g_sfxFileInfo[i].filename;
            g_sfxRefCounts[i]++;
            break;
          }
        }
        if (i == g_unk00a28b2c) {
          g_sfxFileInfo[g_unk00a28b2c].filename =
              g_sfxFilenameSlots[g_numSfxNames];
          g_sfxFileInfo[g_unk00a28b2c].pitch = 0x75a;
          g_sfxFileInfo[g_unk00a28b2c].index = i - g_sfxFileCount + 0x1000;
          g_sfxFileInfo[g_unk00a28b2c].static_sample = 0;
          NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
          g_sfxRefCounts[g_unk00a28b2c] = 1;
          SFXE.f3c = g_sfxFileInfo[g_unk00a28b2c].filename;
          SFXE.flags = (SFXE.flags & ~0x7fffu) | (g_unk00a28b2c & 0x7fff);
          g_unk00a28b2c++;
        }
      } else {
        SFXE.flags = (SFXE.flags & ~0x7fffu) | (-1 & 0x7fff);
        i = 0;
        for (; i < g_unk00a28b2c; i++) {
          if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
            SFXE.f3c = g_sfxFileInfo[i].filename;
            g_sfxRefCounts[i]++;
            break;
          }
        }
        if (i == g_unk00a28b2c) {
          NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
          SFXE.f3c = g_sfxFilenameSlots[g_numSfxNames - 1];
        }
      }
    } else if (NuStrICmp(fpar->word_buf, "pitch") == 0) {
      SFXE.f08 = NuFParGetInt(fpar);
    } else if (NuStrICmp(fpar->word_buf, "pan") == 0) {
      pan = NuFParGetFloat(fpar);
      if (pan < -1.0f) {
        pan = -1.0f;
      } else if (pan > 1.0f) {
        pan = 1.0f;
      }
      SFXE.f18 = pan;
    } else if (NuStrICmp(fpar->word_buf, "pri") == 0) {
      priority = NuFParGetInt(fpar);
      SFXE.f0c = priority < -128 ? -128 : priority > 127 ? 127 : priority;
    } else if (NuStrICmp(fpar->word_buf, "loop") == 0) {
      SFXE.flags |= 0x8000;
    } else if (NuStrICmp(fpar->word_buf, "pitch_rnd") == 0) {
      pitch_rnd = NuFParGetFloat(fpar);
      if (pitch_rnd < 0.0f) {
        pitch_rnd = 0.0f;
      } else if (pitch_rnd > 1.0f) {
        pitch_rnd = 1.0f;
      }
      SFXE.f1c = pitch_rnd;
    } else if (NuStrICmp(fpar->word_buf, "volume") == 0) {
      volume = NuFParGetInt(fpar);
      SFXE.f12 = volume < 0 ? 0 : volume > 0x3fff ? 0x3fff : volume;
    } else if (NuStrICmp(fpar->word_buf, "nofade") == 0) {
      SFXE.flags |= 0x400000;
    } else if (NuStrICmp(fpar->word_buf, "volume_rnd") == 0) {
      volume_rnd = NuFParGetFloat(fpar);
      if (volume_rnd < -1.0f) {
        volume_rnd = -1.0f;
      } else if (volume_rnd > 0.0f) {
        volume_rnd = 0.0f;
      }
      SFXE.f20 = volume_rnd;
    } else if (NuStrICmp(fpar->word_buf, "near") == 0) {
      falloff_near = NuFParGetFloat(fpar);
      if (falloff_near < 0.0f) {
        falloff_near = 0.0f;
      }
      if (falloff_near > 250.0) {
        falloff_near = 250.0f;
      }
      SFXE.f24 = falloff_near;
    } else if (NuStrICmp(fpar->word_buf, "far") == 0) {
      falloff_far = NuFParGetFloat(fpar);
      if (falloff_far < 0.0f) {
        falloff_far = 0.0f;
      }
      if (falloff_far > 250.0) {
        falloff_far = 250.0f;
      }
      SFXE.f28 = falloff_far;
    } else if (NuStrICmp(fpar->word_buf, "global") == 0) {
      SFXE.flags |= 0x20000;
    } else if (NuStrICmp(fpar->word_buf, "rumble") == 0) {
      buzz_timer = NuFParGetFloat(fpar);
      rumble_strength = NuFParGetInt(fpar);
      if (buzz_timer < 0.0f) {
        buzz_timer = 0.0f;
      } else if (buzz_timer > 5.0f) {
        buzz_timer = 5.0f;
      }
      SFXE.f2c = buzz_timer;
      SFXE.f30 = rumble_strength < 0      ? 0
                 : rumble_strength > 0xff ? 0xff
                                          : rumble_strength;
      rumble_sustain = NuFParGetFloat(fpar);
      if (rumble_sustain < 0.0f) {
        rumble_sustain = 0.0f;
      } else if (rumble_sustain > 5.0f) {
        rumble_sustain = 5.0f;
      }
      SFXE.f34 = rumble_sustain;
      rumble_release = NuFParGetFloat(fpar);
      if (rumble_release < 0.0f) {
        rumble_release = 0.0f;
      } else if (rumble_release > 5.0f) {
        rumble_release = 5.0f;
      }
      SFXE.f38 = rumble_release;
    } else if (NuStrICmp(fpar->word_buf, "fcat") == 0) {
      category = NuFParGetInt(fpar);
      SFXE.f16 = category < 0 ? 0 : category > 0xffff ? 0xffff : category;
    }
  }
  SFXE.flags &= ~0x100000u;
  SFXE.flags |= 0x200000u;
  NuMemCpy(&g_soundInfoDefaults[g_soundNameIndex], &SFXE, 0x40);
  g_soundNameIndex++;
#undef SFXE
}

// keyword "Group" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x0055a060
void fnAudioGroup(NUFPAR *fpar) {
  i32 first = 1;
  i32 group_id = -1;

  while (NuFParGetWord(fpar) != 0) {
    i32 sfx_id = GetSfxId(fpar->word_buf);
    if (first) {
      if (sfx_id == -1) {
        return;
      }
      group_id = GroupBuffer_MakeGroup(sfx_id);
      first = 0;
    } else {
      sfx_id = GetSfxId(fpar->word_buf);
      if (sfx_id != -1 && g_lenGroupBuffer != 1200) {
        NuSound3GroupSampleIds[g_lenGroupBuffer++] = sfx_id;
        ((SoundGroup *)NuSound3Groups)[group_id].sample_count++;
        ((SoundGroup *)NuSound3Groups)[group_id].field_0x4 = 0;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009f6800
extern char g_reverbBase[4096];

// FUNCTION: LEGOBATMAN 0x0055a100
void fnReverb(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  if (num_reverb_defs < 0x40) {
    void *effect;
    NuStrNCpy(reverb_defs[num_reverb_defs].name, fpar->word_buf, 0x20);
    effect =
        (void *)NuSoundParseReverbEffect((struct nufpar_s *)fpar, reverb_buffer,
                                         g_reverbBase + sizeof(g_reverbBase));
    if (effect != 0 ||
        (effect = (void *)NuSoundCreateReverbEffect(
             reverb_buffer, g_reverbBase + sizeof(g_reverbBase))) != 0) {
      reverb_defs[num_reverb_defs++].effect = effect;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055a180
REVERBDEF *FUN_0055a180(i32 index) {
  if (index >= 0 && index < num_reverb_defs) {
    return &reverb_defs[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0055a1a0
void *FUN_0055a1a0(const char *name) {
  i32 i;
  for (i = 0; i < num_reverb_defs; i++) {
    if (NuStrICmp(reverb_defs[i].name, name) == 0) {
      return reverb_defs[i].effect;
    }
  }
  return 0;
}

void NuFParPopCom(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0055a1f0
void Unk_0055a1f0(NUFPAR *fpar) { NuFParPopCom(fpar); }

// FUNCTION: LEGOBATMAN 0x0055a200
void fnIfPlatform(NUFPAR *fpar) {
  i32 match = 0;
  NuFParGetWord(fpar);
  while (fpar->word_buf[0] != '\0' && fpar->word_buf[0] != ';') {
    if (NuStrICmp(fpar->word_buf, "WINPC") == 0) {
      match = 1;
    }
    NuFParGetWord(fpar);
  }
  if (!match) {
    NuFParPushCom(fpar, audioCom);
  }
}

// FUNCTION: LEGOBATMAN 0x0055a270
void fnBasePath(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  NuStrCpy(g_audioBasePath, fpar->word_buf);
}

#define NUSOUND3_TAG_END 1 /* ends the list */

#define NUSOUND3_TAG_NONE 0 /* no value */

#define NUSOUND3_TAG_VOLUME 6 /* both channels */

#define NUSOUND3_TAG_SAMPLE                                                    \
  3 /* a single sample (first, and last = first + 1) */

#define NUSOUND3_TAG_STREAM 2 /* the stream index */

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct music_playback_s { // size 0x24
  i16 state;                      // 0x00
  i16 requested_track;            // 0x02
  i16 primary_stream;             // 0x04
  i16 current_track;              // 0x06
  i16 transition_frames;          // 0x08
  i16 queued_track;               // 0x0a
  i16 secondary_stream;           // 0x0c
  i16 resume_frames;              // 0x0e
  u8 pause_requested;             // 0x10
  u8 restore_requested;           // 0x11
  u8 stream_ready;                // 0x12
  u8 stream_ready_secondary;      // 0x13
  f32 seek_offset;                // 0x14
  f32 transition;                 // 0x18
  u16 update_delay;               // 0x1c
  i16 resume_track;               // 0x1e
  void *track_data;               // 0x20
} MUSICPLAYBACK;

// GLOBAL: LEGOBATMAN 0x0095da68
extern MUSICPLAYBACK Music;

extern i32 NuSoundPlayStereoV(i32 token, ...);

void NuSound3Update(void);

extern i32 NOMUSIC;

// GLOBAL: LEGOBATMAN 0x00a28b4c
extern i32 g_unk00a28b4c;

void NuSound3SetSFXPitch(i32 pitch);

void NuSound3StopSFX(void);

typedef struct sfxent_s {
  i32 a, b, c, d, e, f, g;
} SFXENT;

extern NUFPCOMJMP g_audioCom2[];
i32 g_sfxEntIdx;

NUFPAR *NuFParCreate(char *filename);
i32 NuFParGetLine(NUFPAR *parser);
i32 NuFParInterpretWord(NUFPAR *parser);
void NuFParDestroy(NUFPAR *parser);
void FUN_00534c90(int a, int b, int c);
void NuSoundUnk00535970(int value, int count);

// FUNCTION: LEGOBATMAN 0x0055a2a0
void LoadAudioConfig(char *filename, i32 a, i32 b) {
  NUFPAR *fpar;
  i32 count;
  (*(char **)reverb_buffer) = g_reverbBase;
  num_reverb_defs = 0;
  fpar = NuFParCreate(filename);
  if (fpar != 0) {
    NuFParPushCom(fpar, g_audioCom2);
    while (NuFParGetLine(fpar) != 0) {
      NuFParGetWord(fpar);
      if (*fpar->word_buf != 0) {
        NuFParInterpretWord(fpar);
      }
    }
    NuFParDestroy(fpar);
  }
  count = g_sfxEntIdx;
  g_sfxFileInfo[count].filename = 0;
  g_sfxFileInfo[count].pitch = 0;
  g_sfxFileInfo[count].static_sample = 0;
  g_sfxFileInfo[count].index = -1;
  FUN_00534c90((i32)g_sfxFileInfo, a, b);
  memset(((char *)SfxBits), 0, 0xc8);
  if (g_unk00a28b4c == 0) {
    NuSoundUnk00535970((i32)(((char *)SfxBits)), 100);
  }
  NuSound3Update();
}

// GLOBAL: LEGOBATMAN 0x00a28b40
typedef struct sfx_file_info_s sfx_file_info_s;
extern struct sfx_file_info_s *SfxFileTable;
// GLOBAL: LEGOBATMAN 0x0095d918
extern char g_sfxConfigFilename[16];
// FUNCTION: LEGOBATMAN 0x0055a3b0
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file) {
  i32 i;
  i32 sample;
  cursor->addr = (cursor->addr + 3) & ~3u;
  g_soundMap = (i16 *)cursor->void_ptr;
  cursor->addr += 0x200;
  g_sfxFileInfo = (SFX_FILE_INFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(SFX_FILE_INFO);
  memset(g_sfxFileInfo, 0, 1600 * sizeof(SFX_FILE_INFO));
  g_soundInfo = (NUSOUNDINFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfo, 0, 1600 * sizeof(NUSOUNDINFO));
  g_soundInfoDefaults = (SfxEntryView *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfoDefaults, 0, 1600 * sizeof(NUSOUNDINFO));
  CRC_Init(cursor, end);
  for (i = 0; i < 256; ++i) {
    g_soundMap[i] = -1;
  }
  g_sfxEntIdx = 0;
  g_soundNameIndex = 0;
  for (i = 0; i < g_sfxFileCount; ++i) {
    g_sfxFileInfo[i] = SfxFileTable[i];
    g_sfxFileInfo[i].index = i;
    NuStrCpy(g_sfxFilenameSlots[i], g_sfxFileInfo[i].filename);
    ++g_sfxEntIdx;
    ++g_numSfxNames;
    g_sfxFileInfo[i].filename = g_sfxFilenameSlots[i];
  }
  g_sfxFileInfo[i].filename = 0;
  g_sfxFileInfo[i].pitch = 0;
  g_sfxFileInfo[i].static_sample = 0;
  g_sfxFileInfo[i].index = -1;
  NuStrCpy(g_sfxConfigFilename, file);
  LoadAudioConfig((char *)file, (i32)cursor, end.addr);
  memset(g_globalSfxBits, 0, 200);
  if (g_soundInfo != 0) {
    for (i = 0; i < g_soundNameIndex; ++i) {
      if (g_soundInfo[i].pad4[0] & 0x20000) {
        sample = ((i32)(g_soundInfo[i].pad4[0] << 17)) >> 17;
        g_globalSfxBits[sample >> 4] |= (u16)(1 << (sample & 15));
      }
    }
  }
  NuMemCpy(((u16 *)SfxBits), g_globalSfxBits, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a600
void PauseGameAudio(i32 ignored) {
  if (g_unk00a28b4c == 0) {
    NuSound3StopSFX();
    NuSound3SetSFXPitch(0);
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/gameliball.h

// FUNCTION: LEGOBATMAN 0x0055a620
void Unk_0055a620(void) {}

// FUNCTION: LEGOBATMAN 0x0055a630
i32 Unk_0055a630(void) { return g_unk00a28b2c; }

// FUNCTION: LEGOBATMAN 0x0055a640
i32 Unk_0055a640(void) { return g_soundNameIndex; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a650
void SfxSetFileTable(SFX_FILE_INFO *records) {
  i32 index;

  SfxFileTable = records;
  g_sfxFileCount = 0;
  if (records == NULL) {
    return;
  }

  index = 0;
  while (records[index].filename != NULL) {
    NuStrLen(records[index].filename);
    index++;
    g_sfxFileCount++;
  }
}

#define NUSOUND3_TAG_START_OFFSET 10 /* a double */

#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13

#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12

#define MUSIC_PLAYBACK_DUAL_STREAM 11

#define MUSIC_PLAYBACK_STOPPED 0

#define MUSIC_PLAYBACK_PLAYING 4

// FUNCTION: LEGOBATMAN 0x0055a6a0
static void MusicPlayStream(i32 stream, i32 track, i32 volume, f32 seek_offset,
                            i32 one_shot) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                       NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                       seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                       NUSOUND3_TAG_END);
    NuSound3Update();
    Music.secondary_stream = (i16)stream;
    Music.transition_frames = 0;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a710
void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                       NUSOUND3_TAG_VOLUME, volume,
                       one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                       NUSOUND3_TAG_END);
    NuSound3Update();
    Music.secondary_stream = (i16)stream;
    Music.transition_frames = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0055a770
i32 Unk_0055a770(void) { return Music.current_track; }

// FUNCTION: LEGOBATMAN 0x0055a780
i32 Unk_0055a780(void) { return Music.queued_track; }

// FUNCTION: LEGOBATMAN 0x0055a790
void Unk_0055a790(f32 value) { Music.seek_offset = value; }

// GLOBAL: LEGOBATMAN 0x0095d908
extern f32 MusicVolume;

void NuSound3SetStreamVolume(int which, int vol);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a7a0
void SetMusicVolume(f32 volume) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    MusicVolume = volume;
    if (Music.state == MUSIC_PLAYBACK_PLAYING) {
      NuSound3SetStreamVolume(
          Music.primary_stream,
          (i32)((f32)SfxFileTable[Music.current_track].index * volume));
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095d90c
extern f32 g_unk0095d90c;

// FUNCTION: LEGOBATMAN 0x0055a800
void Unk_0055a800(f32 value) { g_unk0095d90c = value; }

// FUNCTION: LEGOBATMAN 0x0055a810
i32 Unk_0055a810(void) { return Music.requested_track; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a820
void ResetPreSeek(void) {
  if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM) {
    Music.current_track = -1;
  } else {
    Music.queued_track = -1;
    Music.requested_track = -1;
    Music.pause_requested = 0;
  }
  Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a860
void MusicPreSeek(i32 track) {
  if (g_unk00a28b4c != 0 || NOMUSIC != 0 || track < 0) {
    return;
  }
  if (track <= g_sfxFileCount - 1 &&
      (Music.state == MUSIC_PLAYBACK_PLAYING ||
       Music.state == MUSIC_PLAYBACK_STOPPED) &&
      (Music.requested_track != track || Music.pause_requested != 0)) {
    Music.resume_track = (i16)track;
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.transition_frames < 0x40 &&
        Music.state != MUSIC_PLAYBACK_STOPPED) {
      Music.pause_requested = 1;
    } else {
      Music.pause_requested = 0;
      MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
      Music.seek_offset = 0.0f;
    }
  }
  if (track <= g_sfxFileCount - 1 &&
      (Music.state == MUSIC_PLAYBACK_DUAL_STREAM ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) &&
      (Music.current_track != track || Music.pause_requested != 0)) {
    Music.current_track = (i16)track;
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    Music.state = MUSIC_PLAYBACK_DUAL_STREAM;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.transition_frames >= 0x40) {
      Music.pause_requested = 0;
      MusicPlayStream(Music.primary_stream, track, 0, Music.seek_offset, 1);
      Music.seek_offset = 0.0f;
      Music.transition_frames = 0;
    } else {
      Music.pause_requested = 1;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a9f0
void MusicPreSeekNow(i32 track) {
  if (track < 0 || track > g_sfxFileCount - 1) {
    return;
  }
  Music.queued_track = (i16)track;
  Music.requested_track = (i16)track;
  (&Music.stream_ready)[Music.primary_stream] = 0;
  Music.pause_requested = 0;
  MusicPlayStream(1 - Music.primary_stream, track, 0, Music.seek_offset, 1);
  Music.seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055aab0
void MusicSeekOffset(i32 track, f32 seek_offset) {
  if (seek_offset < 0.0f) {
    seek_offset = Music.seek_offset;
  }
  if (track < 0) {
    return;
  }
  if (track <= g_sfxFileCount - 1 &&
      (Music.state == MUSIC_PLAYBACK_DUAL_STREAM ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
       Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING)) {
    if (Music.current_track != track || Music.pause_requested != 0) {
      Music.current_track = (i16)track;
      Music.queued_track = (i16)track;
      Music.requested_track = -1;
      Music.state = MUSIC_PLAYBACK_DUAL_STREAM;
      (&Music.stream_ready)[Music.primary_stream] = 0;
      if (Music.transition_frames >= 0x40) {
        Music.pause_requested = 0;
        MusicPlayStream(Music.primary_stream, track,
                        (i32)((f32)SfxFileTable[track].index * MusicVolume),
                        seek_offset, 1);
        Music.seek_offset = 0.0f;
        Music.transition_frames = 0;
      } else {
        Music.pause_requested = 1;
      }
    }
    return;
  }
  if (track <= g_sfxFileCount - 1) {
    Music.current_track = (i16)track;
    Music.queued_track = (i16)track;
    Music.requested_track = (i16)track;
    Music.state = MUSIC_PLAYBACK_PLAYING;
    Music.pause_requested = 0;
    Music.transition_frames = 0;
    (&Music.stream_ready)[Music.primary_stream] = 0;
    MusicPlayStream(Music.primary_stream, track,
                    (i32)((f32)SfxFileTable[track].index * MusicVolume),
                    seek_offset, 1);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ac40
void SoundStopMusic(void) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(0);
    NuSound3StopStereoStream(1);

    Music.transition = 0.0f;
    Music.state = MUSIC_PLAYBACK_STOPPED;
    Music.requested_track = -1;
    Music.current_track = -1;
    Music.queued_track = -1;
    Music.primary_stream = 0;
    Music.transition_frames = 0;
    Music.pause_requested = 0;
    Music.resume_frames = 0;
    Music.stream_ready = 0;
    Music.stream_ready_secondary = 0;
    Music.update_delay = 0;
    Music.restore_requested = 0;
    Music.resume_track = -1;
  }
}

i32 NuSoundGetStereoStreamStatus(i32 stream);

void NuSound3FlushLoops(void);
void NuSoundMgrUnk00536140(void);

// FUNCTION: LEGOBATMAN 0x0055acd0
void FUN_0055acd0(void) {
  SoundStopMusic();
  NuSound3FlushLoops();
  NuSoundMgrUnk00536140();
  NuSound3Update();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055acf0
i32 PlayingCutMusic(void) {
  u8 *delay = &(&Music.stream_ready)[1 - Music.primary_stream];
  if (*delay != 0) {
    --*delay;
    return 0;
  }
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return 0;
  }
  return NuSoundGetStereoStreamStatus(1 - Music.primary_stream) != 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad40
void ClearLinkedCutSceneMusic(void *context) {
  if (context == NULL || context == Music.track_data) {
    Music.track_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad60
void SetLinkedCutSceneMusic(void *context, i32 state) {
  Music.track_data = context;
  if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM ||
      Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
      Music.state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    Music.state = state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      : MUSIC_PLAYBACK_DUAL_STREAM;
  }
}

#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10

#define MUSIC_PLAYBACK_CROSSFADE_FAST 9

#define MUSIC_PLAYBACK_CROSSFADE_START 8

#define MUSIC_PLAYBACK_CROSSFADE 7

#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6

#define MUSIC_PLAYBACK_SWAP_FADE 5

i32 NuSound3ResumeStereoStream(i32 index);

extern i32 PCStereoChannel1B;

int NuSound3PauseStereoStream(int which);
void NuSound3CancelCheckStereo(void);
int NuSoundGetStereoStreamStatus(int flag);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ada0
i32 PlayCutMusic(i32 track, i32 state, void *context) {
  i32 started = 0;
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return 0;
  }
  if (track >= 0 && track <= g_sfxFileCount - 1) {
    Music.transition_frames = 0;
    Music.queued_track = (i16)track;
    (&Music.stream_ready)[1 - Music.primary_stream] = 6;
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(Music.primary_stream);
    NuSound3SetStreamVolume(
        Music.primary_stream,
        (i32)((f32)SfxFileTable[track].index * g_unk0095d90c));
    if (Music.requested_track == track && Music.pause_requested == 0 &&
        NuSoundGetStereoStreamStatus(1 - Music.primary_stream) != 2) {
      NuSound3ResumeStereoStream(1 - Music.primary_stream);
      NuSound3SetStreamVolume(
          1 - Music.primary_stream,
          (i32)((f32)SfxFileTable[track].index * g_unk0095d90c));
      NuSound3Update();
    } else {
      started = 1;
      PlayAMusic(1 - Music.primary_stream, track,
                 (i32)((f32)SfxFileTable[track].index * g_unk0095d90c), 0);
    }
    Music.transition = 1.0f;
    Music.requested_track = -1;
    Music.pause_requested = 0;
    if (state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
      Music.state = MUSIC_PLAYBACK_DUAL_STREAM_PENDING;
    } else if (state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
      Music.state = MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
    } else {
      Music.state = Music.state != MUSIC_PLAYBACK_STOPPED
                        ? MUSIC_PLAYBACK_DUAL_STREAM
                        : MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
    }
    Music.track_data = context;
  }
  return started;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055af60
void PauseGameMusic(void) {
  if (NOMUSIC == 0 && g_unk00a28b4c == 0 && PCStereoChannel1B != -1 &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream(Music.primary_stream);
    switch (Music.state) {
    case MUSIC_PLAYBACK_SWAP_FADE:
    case MUSIC_PLAYBACK_SWAP_FADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE:
    case MUSIC_PLAYBACK_CROSSFADE_START:
    case MUSIC_PLAYBACK_CROSSFADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
      NuSound3PauseStereoStream(1 - Music.primary_stream);
      break;
    }
  }
  Music.restore_requested = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055afe0
void RestoreGameMusic(void) {
  if ((NOMUSIC == 0 || g_unk00a28b4c == 0) && PCStereoChannel1B != -1) {
    if (Music.transition_frames <= 0x18) {
      Music.restore_requested = 1;
      return;
    }
    if (Music.state != MUSIC_PLAYBACK_DUAL_STREAM &&
        Music.state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
        Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
      NuSound3ResumeStereoStream(Music.primary_stream);
      switch (Music.state) {
      case MUSIC_PLAYBACK_SWAP_FADE:
      case MUSIC_PLAYBACK_SWAP_FADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE:
      case MUSIC_PLAYBACK_CROSSFADE_START:
      case MUSIC_PLAYBACK_CROSSFADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
        NuSound3ResumeStereoStream(1 - Music.primary_stream);
        break;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b060
void PlayAltGameMusic(i32 track) {
  Music.update_delay = 1;
  if (Music.requested_track == track && Music.pause_requested == 0) {
    NuSound3ResumeStereoStream(1 - Music.primary_stream);
    NuSound3SetStreamVolume(
        1 - Music.primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3Update();
    Music.resume_track = -1;
  } else {
    PlayAMusic(1 - Music.primary_stream, track,
               (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b160
void StopAltGameMusic(void) {
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - Music.primary_stream);
  Music.update_delay = 0;
  Music.queued_track = -1;
  Music.requested_track = -1;
  if (Music.resume_track >= 0) {
    MusicPreSeek(Music.resume_track);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b1b0
void PauseGameCut(void) {
  struct music_playback_s *music;
  if (NOMUSIC != 0 || g_unk00a28b4c != 0 || PCStereoChannel1B == -1) {
    return;
  }

  music = &Music;
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b200
void RestoreGameCut(void) {
  MUSICPLAYBACK *music = &Music;

  if (NOMUSIC != 0 && g_unk00a28b4c != 0) {
    return;
  }
  if (PCStereoChannel1B == -1) {
    return;
  }
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3ResumeStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b250
void PauseGameSfx(void) {
  NuSound3StopSFX();
  NuSound3FlushLoops();
  NuSound3SetSFXPitch(0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b270
void PlayMusic(i32 track, i32 mode) {
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return;
  }
  if (track < 0 || track > g_sfxFileCount - 1) {
    Music.primary_stream = (i16)(1 - Music.primary_stream);
    Music.restore_requested = 0;
    Music.state =
        mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
    Music.queued_track = Music.current_track;
    Music.current_track = (i16)track;
    Music.transition = 0.0f;
    return;
  }
  Music.queued_track = Music.current_track;
  Music.current_track = (i16)track;
  Music.transition_frames = 0;
  if (Music.state != MUSIC_PLAYBACK_STOPPED && mode != 1 &&
      PCStereoChannel1B != -1) {
    Music.primary_stream = (i16)(1 - Music.primary_stream);
    (&Music.stream_ready)[Music.primary_stream] = 0;
    if (Music.requested_track == track && Music.pause_requested == 0) {
      Music.state =
          mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
      NuSound3ResumeStereoStream(Music.primary_stream);
      NuSound3SetStreamVolume(Music.primary_stream, 0);
      NuSound3Update();
    } else {
      Music.state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST_START
                              : MUSIC_PLAYBACK_CROSSFADE_START;
      PlayAMusic(Music.primary_stream, track, 0, 0);
    }
    Music.pause_requested = 0;
    Music.transition = 0.0f;
    Music.restore_requested = 0;
    Music.requested_track = -1;
    return;
  }
  (&Music.stream_ready)[Music.primary_stream] = 0;
  if (Music.requested_track == track &&
      Music.state != MUSIC_PLAYBACK_DUAL_STREAM) {
    Music.primary_stream = (i16)(1 - Music.primary_stream);
  }
  NuSound3StopStereoStream(1 - Music.primary_stream);
  if (Music.requested_track == track && Music.pause_requested == 0 &&
      NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
    NuSound3ResumeStereoStream(Music.primary_stream);
    NuSound3SetStreamVolume(
        Music.primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3Update();
  } else {
    PlayAMusic(Music.primary_stream, track,
               (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
  }
  Music.pause_requested = 0;
  Music.transition = 1.0f;
  Music.restore_requested = 0;
  Music.state = MUSIC_PLAYBACK_PLAYING;
  Music.requested_track = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b520
void SwapMusic(i32 mode) {
  i32 previous_track;
  i32 track;
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return;
  }
  previous_track = Music.current_track;
  Music.primary_stream = (i16)(1 - Music.primary_stream);
  Music.current_track = Music.queued_track;
  Music.queued_track = (i16)previous_track;
  track = Music.current_track;
  NuSound3ResumeStereoStream(Music.primary_stream);
  if (mode == 1) {
    NuSound3SetStreamVolume(
        Music.primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3PauseStereoStream(1 - Music.primary_stream);
    NuSound3SetStreamVolume(1 - Music.primary_stream, 0);
    Music.transition = 1.0f;
    Music.state = MUSIC_PLAYBACK_PLAYING;
  } else {
    if (Music.state == 5 || Music.state == 6) {
      Music.transition = 1.0f - Music.transition;
    } else {
      Music.transition = 0.0f;
    }
    NuSound3SetStreamVolume(
        Music.primary_stream,
        (i32)((f32)SfxFileTable[track].index * Music.transition));
    Music.state = mode == 3 ? 6 : 5;
  }
  NuSound3Update();
}

typedef struct INSTNUGCUTSCENE {
  char pad0[0x88];
  u32 flags_88;
} INSTNUGCUTSCENE;
#define NUGCUTSCENE_INST_PLAYING 2
// FUNCTION: LEGOBATMAN 0x0055b660
void SoundUpdate(f32 frame_time) {
  if (Music.update_delay != 0 || frame_time == 0.0f) {
    return;
  }
  switch (Music.state) {
  case MUSIC_PLAYBACK_CROSSFADE_START:
  case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
    if (NuSoundGetStereoStreamStatus(Music.primary_stream) != 2) {
      Music.state = MUSIC_PLAYBACK_CROSSFADE;
    }
    break;
  case MUSIC_PLAYBACK_SWAP_FADE:
  case MUSIC_PLAYBACK_SWAP_FADE_FAST:
  case MUSIC_PLAYBACK_CROSSFADE:
  case MUSIC_PLAYBACK_CROSSFADE_FAST:
    if (Music.state == MUSIC_PLAYBACK_CROSSFADE_FAST ||
        Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
      Music.transition = frame_time + frame_time + Music.transition;
    } else {
      Music.transition = frame_time * 0.2f + Music.transition;
    }
    if (Music.transition >= 1.0f) {
      Music.transition = 1.0f;
      if (Music.state == MUSIC_PLAYBACK_SWAP_FADE ||
          Music.state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
        NuSound3PauseStereoStream(1 - Music.primary_stream);
      } else {
        NuSound3StopStereoStream(1 - Music.primary_stream);
      }
      Music.state = MUSIC_PLAYBACK_PLAYING;
      Music.transition_frames = 0;
    }
    if (Music.current_track != -1) {
      NuSound3SetStreamVolume(
          Music.primary_stream,
          (i32)((f32)SfxFileTable[Music.current_track].index *
                Music.transition * MusicVolume));
    }
    if (Music.queued_track != -1) {
      NuSound3SetStreamVolume(
          1 - Music.primary_stream,
          (i32)((f32)SfxFileTable[Music.queued_track].index *
                (1.0f - Music.transition) * MusicVolume));
    }
    break;
  case MUSIC_PLAYBACK_DUAL_STREAM:
  case MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP:
  case MUSIC_PLAYBACK_DUAL_STREAM_PENDING:
    if ((Music.track_data != NULL &&
         (((INSTNUGCUTSCENE *)Music.track_data)->flags_88 &
          NUGCUTSCENE_INST_PLAYING) != 0) ||
        NuSoundGetStereoStreamStatus(1 - Music.primary_stream) == 2) {
      Music.resume_frames = 0;
    } else {
      if (Music.resume_frames < 0x40) {
        Music.resume_frames++;
      }
      if (Music.resume_frames > 8 && Music.current_track != -1 &&
          Music.state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING &&
          NuSoundGetStereoStreamStatus(Music.primary_stream) != 2 &&
          Music.pause_requested == 0) {
        if (Music.state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
          Music.state = MUSIC_PLAYBACK_STOPPED;
          NuSound3StopStereoStream(1 - Music.primary_stream);
          NuSound3StopStereoStream(Music.primary_stream);
        } else {
          Music.state = MUSIC_PLAYBACK_PLAYING;
          NuSound3StopStereoStream(1 - Music.primary_stream);
          NuSound3ResumeStereoStream(Music.primary_stream);
        }
        Music.transition = 1.0f;
        NuSound3SetStreamVolume(
            Music.primary_stream,
            (i32)((f32)SfxFileTable[Music.current_track].index * MusicVolume));
        NuSound3Update();
        Music.transition_frames = 0;
        Music.requested_track = -1;
      }
    }
    if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
      if (Music.transition_frames < 0x80) {
        Music.transition_frames++;
      }
      if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
        MusicPreSeek(Music.requested_track);
      }
    }
    break;
  case MUSIC_PLAYBACK_PLAYING:
    if (NuSoundGetStereoStreamStatus(Music.secondary_stream) != 2) {
      if (Music.transition_frames < 0x80) {
        Music.transition_frames++;
      }
      if (Music.transition_frames > 0x40 && Music.pause_requested != 0) {
        MusicPreSeek(Music.requested_track);
      }
      if (Music.transition_frames > 0x18 && Music.restore_requested != 0) {
        RestoreGameMusic();
        Music.restore_requested = 0;
      }
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0055ba10
i32 Unk_0055ba10(void) { return Music.state; }

// FUNCTION: LEGOBATMAN 0x0055ba20
i32 Unk_0055ba20(void) { return 0; }

__declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// FUNCTION: LEGOBATMAN 0x0055ba30
static void NuSleep(u32 milliseconds) { Sleep(milliseconds); }

i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second);

#include <stdlib.h>

#include "debris_types.h"

// GLOBAL: LEGOBATMAN 0x00a28c74
static volatile i32 g_unk00a28c74 = 0;
__declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ba40
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
  f64 four_ac;
  f64 b_squared;
  f32 root;
  if (a == 0.0f) {
    if (b == 0.0f) {
      return 0;
    }
    *first = *second = -c / b;
    return 1;
  }
  four_ac = 4.0 * a * c;
  b_squared = (f64)b * b;
  if (four_ac > b_squared) {
    return 0;
  }
  if (four_ac == b_squared) {
    *first = *second = -b / (a * 2.0f);
    return 1;
  }
  root = NuFsqrt(b_squared - four_ac);
  *first = (-b - root) / (a * 2.0f);
  *second = (root - b) / (a * 2.0f);
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0055bb40
void FUN_0055bb40() {
  while (g_unk00a28c74 != 0)
    NuSleep(1);
  g_unk00a28c74 = 1;
}
// write it here

// FUNCTION: LEGOBATMAN 0x0055bb70
void Unk_0055bb70(void) { g_unk00a28c74 = 0; }

// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;

typedef struct Unk0055bb80Entry {
  char pad0[0x185];
  char flag;
  char pad1[0x330 - 0x186];
} Unk0055bb80Entry;
typedef struct debris_key_s debris_key_s;
extern struct debris_key_s *debkeydata;

// FUNCTION: LEGOBATMAN 0x0055bb80
void FUN_0055bb80(i32 index) {
  if (((Unk0055bb80Entry *)debkeydata)[index].flag != 0) {
    do {
      NuSleep(1);
    } while (((Unk0055bb80Entry *)debkeydata)[index].flag != 0);
  }
  ((Unk0055bb80Entry *)debkeydata)[index].flag = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bbc0
void FUN_0055bbc0(i32 index) {
  ((Unk0055bb80Entry *)debkeydata)[index].flag = 0;
}

// FUNCTION: LEGOBATMAN 0x0055bbe0
void DebrisInfoLock(i32 index) {
  if (effecttypes[index].disabled != 0) {
    do {
      NuSleep(1);
    } while (effecttypes[index].disabled != 0);
  }
  effecttypes[index].disabled = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bc20
void FUN_0055bc20(i32 index) { effecttypes[index].disabled = 0; }

void NuVecScale(NUVEC *out, NUVEC *v, f32 s);

// GLOBAL: LEGOBATMAN 0x0095dedc
extern i32 debrisseed;

void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);

void FUN_006eea60(DEBRIS_INFO *effect);

// FUNCTION: LEGOBATMAN 0x0055bc40
// from saga-pc gameapi/gameliball.cpp
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
  DEBRISPARTICLE *particle;
  NUVEC random_position;
  NUVEC displacement;
  i32 trail;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  particle = effect->particle_type == 7
                 ? &key->particle_chunks[key->particle_cursor / 12]
                        ->particles[key->particle_cursor % 12]
                 : &key->particle_chunks[key->particle_cursor / 32]
                        ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);

  random_position.x = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.x -
                      effect->emitter_random_extent.x;
  random_position.y = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.y -
                      effect->emitter_random_extent.y;
  random_position.z = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.z -
                      effect->emitter_random_extent.z;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->position.x = random_position.x + displacement.x;
  particle->position.y = random_position.y + displacement.y;
  particle->position.z = random_position.z + displacement.z;

  random_position.x =
      NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->momentum_random_x -
      effect->momentum_random_x;
  random_position.y =
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->momentum_base;
  random_position.z =
      NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_y -
      effect->rotor_speed_y;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->momentum.x = random_position.x;
  particle->momentum.y = random_position.y;
  particle->momentum.z = random_position.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;

  for (trail = 0; trail < effect->trail_count; ++trail) {
    DEBRISPARTICLE *trail_particle;
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    trail_particle = effect->particle_type == 7
                         ? &key->particle_chunks[key->particle_cursor / 12]
                                ->particles[key->particle_cursor % 12]
                         : &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *trail_particle = *particle;
    trail_particle->start_time += (f32)(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

void NuVecRotateZ(NUVEC *out, NUVEC *v, i32 a);

extern void NuVecRotateY(NUVEC *v, NUVEC *v0, i32 a);

// FUNCTION: LEGOBATMAN 0x0055bf20
DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                  float time) {
  DEBRISPARTICLE *particle;
  i32 angle_y;
  i32 angle_z;
  NUVEC vector;
  i32 trail;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  particle = &key->particle_chunks[key->particle_cursor / 32]
                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  angle_y = (i32)((NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                       effect->rotor_speed_x -
                   effect->rotor_speed_x) +
                  effect->emitter_random_extent.y);
  angle_z = (i32)((NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                       effect->rotor_speed_y -
                   effect->rotor_speed_y) +
                  effect->emitter_random_extent.z);

  vector.y = effect->scale_in_time != 0.0f &&
                     effect->scale_in_time > globaltime - key->last_update_time
                 ? (globaltime - key->last_update_time) /
                       effect->scale_in_time * effect->emitter_random_extent.x
                 : effect->emitter_random_extent.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (trail = 0; trail < effect->trail_count; ++trail) {
    DEBRISPARTICLE *copy;
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    copy = &key->particle_chunks[key->particle_cursor / 32]
                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += (f32)(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c210
DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect,
                                       float time) {
  DEBRISPARTICLE *particle;
  NUVEC displacement;
  i32 angle_y;
  i32 angle_z;
  NUVEC vector;
  i32 trail;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  particle = &key->particle_chunks[key->particle_cursor / 32]
                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  angle_y = (i32)(displacement.y + (f32)key->emitter_rotation_x);
  angle_z = (i32)(displacement.z + (f32)key->emitter_rotation_y);

  vector.y = displacement.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (trail = 0; trail < effect->trail_count; ++trail) {
    DEBRISPARTICLE *copy;
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    copy = &key->particle_chunks[key->particle_cursor / 32]
                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += (f32)(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  if (effect->rotor_speed_x == 0.0f) {
    key->emitter_rotation_x = 0;
  } else {
    key->emitter_rotation_x += (i16)((i32)effect->rotor_speed_x);
  }
  if (effect->rotor_speed_y == 0.0f) {
    key->emitter_rotation_y = 0;
  } else {
    key->emitter_rotation_y += (i16)((i32)effect->rotor_speed_y);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c540
DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                          float time) {
  DEBRISPARTICLE *particle;
  NUVEC displacement;
  i32 random_angle;
  f32 lower_sine;
  f32 upper_sine;
  f32 sine;
  i32 angle_z;
  i32 angle_y;
  NUVEC vector;
  i32 trail;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  particle = &key->particle_chunks[key->particle_cursor / 32]
                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  random_angle =
      (i32)(NuRandFloatSeeded((u32 *)&debrisseed) * 65536.0 - 32768.0);
  lower_sine = NuSinApprox((i32)(displacement.z - effect->rotor_speed_y));
  upper_sine = NuSinApprox((i32)(effect->rotor_speed_y + displacement.z));
  sine = NuRandFloatSeeded((u32 *)&debrisseed) * (upper_sine - lower_sine) +
         lower_sine;
  angle_z = (i16)(NuASin(sine));
  angle_y =
      (i32)displacement.y +
      (i32)((f32)random_angle * effect->rotor_speed_x * 0.000030517578125);

  vector.x = displacement.x;
  vector.z = 0.0f;
  vector.y = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.y = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (trail = 0; trail < effect->trail_count; ++trail) {
    DEBRISPARTICLE *copy;
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    copy = &key->particle_chunks[key->particle_cursor / 32]
                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += (f32)(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c890
DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect,
                                      float time) {
  DEBRISPARTICLE *particle;
  NUVEC vector;
  i32 angle_y;
  i32 angle_z;
  i32 segment_angle;
  f32 fraction;
  i32 phase;
  i32 trail;
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  particle = &key->particle_chunks[key->particle_cursor / 32]
                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  angle_y = (i32)((NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                       effect->rotor_speed_x -
                   effect->rotor_speed_x) +
                  effect->emitter_random_extent.y);
  angle_z = (i32)((NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                       effect->rotor_speed_y -
                   effect->rotor_speed_y) +
                  effect->emitter_random_extent.z);
  if (effect->scale_in_time != 0.0f &&
      effect->scale_in_time > globaltime - key->last_update_time) {
    vector.y = (globaltime - key->last_update_time) / effect->scale_in_time *
               effect->emitter_random_extent.x;
  } else {
    vector.y = effect->emitter_random_extent.x;
  }
  segment_angle = 0x10000 / effect->radial_segments;
  fraction = (f32)((angle_y + 0x10000) % segment_angle) / segment_angle;
  phase = (i32)(fraction * 32768.0);
  fraction = 1.0f - NuSinApprox(phase);
  fraction = (1.0f - effect->radial_floor) * fraction + effect->radial_floor;
  vector.y = fraction * vector.y;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (trail = 0; trail < effect->trail_count; ++trail) {
    DEBRISPARTICLE *copy;
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    copy = &key->particle_chunks[key->particle_cursor / 32]
                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += (f32)(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055cbf0
DEBRISPARTICLE *FUN_0055cbf0(DEBRISKEY *key, DEBRIS_INFO *effect, f32 time) {
  return GenDebIndex(key, effect, time);
}

// FUNCTION: LEGOBATMAN 0x0055cc10
void FUN_0055cc10(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)2.0f;
  particle->momentum.z = particle->position.z * (f64)2.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc30
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)5.4f;
  particle->momentum.y = particle->position.y * (f64)5.4f;
  particle->momentum.z = particle->position.z * (f64)5.4f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc60
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = -particle->position.x;
  particle->momentum.z = -particle->position.z;
}

// FUNCTION: LEGOBATMAN 0x0055cc80
void FUN_0055cc80(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)4.0f;
  particle->momentum.z = particle->position.z * (f64)4.0f;
}

// FUNCTION: LEGOBATMAN 0x0055cca0
void FUN_0055cca0(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)16.0f;
  particle->momentum.z = particle->position.z * (f64)16.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ccc0
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect,
                                DEBRISPARTICLE *particle) {
  particle->momentum.x += particle->position.x * -(f64)0.6f;
  particle->momentum.z += particle->position.z * -(f64)0.6f;
  particle->position.y -= NuFsqrt(particle->position.x * particle->position.x +
                                  particle->position.z * particle->position.z) *
                          (f64)0.4f;
  particle->inverse_lifetime =
      64.0 / ((f32)rand() * effect->particle_lifetime / 1503238528.0 +
              effect->particle_lifetime);
}

#include "../numath/numtx.h"

extern u32 debris_trash_size;

extern i32 EDPP_MAX_DMADEBTYPES;

extern i32 debrischunksglass;

extern i32 debrischunks;

extern u32 debris_trash_space;

// Local view of the debris materials (NUMTL).
typedef struct CopyMtl {
  u8 pad0[0x40];
  union {
    u32 attr;
    struct {
      u32 alpha_mode : 4;
      u32 filter_mode : 2;
      u32 attrib6 : 2;
      u32 u_address : 2;
      u32 v_address : 2;
      u32 cull_mode : 2;
      u32 z_mode : 2;
      u32 lighting : 2;
      u32 vertex_colour : 1;
      u32 attrib19 : 1;
      u32 alpha_test : 3;
      u32 attrib23 : 9;
    };
  };
  union {
    u32 flags;
    struct {
      u32 alpha_fail : 2;
      u32 flags2 : 30;
    };
  };
  u8 pad48[0x54 - 0x48];
  f32 dx, dy, dz;      // 0x54
  f32 transform_scale; // 0x60
  u8 pad64[0x70 - 0x64];
  f32 opacity; // 0x70
  i16 tex;     // 0x74
  u16 prio;    // 0x76
  u8 pad78[0x99 - 0x78];
  u8 material_kind; // 0x99
  u8 pad9a[0x1f0 - 0x9a];
  u32 vertex_format; // 0x1f0
} CopyMtl;
typedef struct numtl_s numtl_s;
struct numtl_s *NuMtlCreate3D(i32 count);
typedef struct numtl_s numtl_s;
void NuMtlUpdate(struct numtl_s *mtl);
// FUNCTION: LEGOBATMAN 0x0055cd50
CopyMtl *CreateCopyMat(CopyMtl *source, i32 enable_uv_mode, i32 alpha_mode,
                       i32 depth_mode, i32 filter_mode) {
  CopyMtl *material;
  CopyMtl *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = (CopyMtl *)NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->attr =
      (material->attr & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->flags |= 4;
  }
  material->attr = (material->attr & 0xfffff5ff) | 0x500;
  material->tex = original->tex;
  material->prio = original->prio;
  material->flags = (material->flags & 0xfffffffd) | 1;
  NuMtlUpdate((struct numtl_s *)material);
  return material;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ce00
void DebrisReserveTrashableSpace(VARIPTR *buffer, VARIPTR end, i32 chunk_count,
                                 i32 glass_chunk_count) {
  if (debris_trash_space == 0) {
    u32 start = (buffer->addr + 0x7f) & ~0x7f;
    buffer->addr = start;
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
    debris_trash_space = start;
    buffer->addr += EDPP_MAX_DMADEBTYPES * 0xa4c + chunk_count * 0x430 +
                    glass_chunk_count * 0x1b0;
    debris_trash_size = buffer->addr - start;
  }
}

typedef struct debris_particle_chunk_s debris_particle_chunk_s;
extern struct debris_particle_chunk_s **freedebchunks;
extern struct debris_particle_chunk_s **freedebchunksglass;
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
extern i32 freedebchkptrg;
extern struct debris_part_header_s **DmaDebTypes;

int NuTexRead(char *path, struct Unk6e6060Tex **cursor, void *buf_end);

// GLOBAL: LEGOBATMAN 0x00a0f7e0
extern i32 freechunkcontrolsptr;
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOBATMAN 0x009f7890
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOBATMAN 0x009f79a4
extern struct debris_render_chunk_s *ParticleChunkRenderStack[5];
struct debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size);
struct debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory,
                                                          i32 *size);
struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);
// GLOBAL: LEGOBATMAN 0x00a0f9d0
extern DEBRIS_CHUNK_CONTROL *debris_chunk_controls;
// GLOBAL: LEGOBATMAN 0x00a28c94
extern i32 debris_setup_called;

// FUNCTION: LEGOBATMAN 0x0055ce60
// from saga-pc gameapi/gameliball.cpp
void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
  u32 cursor;
  i32 i;
  i32 size;
  if (debris_setup_called == 0) {
    return;
  }
  cursor = debris_trash_space;
  if (cursor == 0) {
    if (buffer == NULL) {
      return;
    }
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    cursor = buffer->addr;
  }
  memset(debris_chunk_controls, 0,
         (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL));
  memset(freechunkcontrols, 0,
         (debrischunks + debrischunksglass) * 2 *
             sizeof(DEBRIS_CHUNK_CONTROL *));
  memset(freedebchunks, 0,
         debrischunks * sizeof(struct debris_particle_chunk_s *));
  memset(freedebchunksglass, 0,
         debrischunksglass * sizeof(struct debris_particle_chunk_s *));
  memset(ParticleChunkToRender, 0,
         (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK));
  for (i = 0; i < debrischunks; ++i) {
    freedebchunks[i] = (struct debris_particle_chunk_s *)CreateDmaParticleSet(
        (void *)cursor, &size);
    cursor += size;
  }
  for (i = 0; i < debrischunksglass; ++i) {
    freedebchunksglass[i] =
        (struct debris_particle_chunk_s *)CreateDmaParticleSetGlass(
            (void *)cursor, &size);
    cursor += size;
  }
  freedebchkptr = 0;
  freedebchkptrg = 0;
  for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
    DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
    cursor += size;
  }
  if (cursor > end->addr) {
    // The trash space's overflow report, compiled out. The test in front of it
    // is what tells DebrisSetup2's compile that the end is read.
  }
  if (debris_trash_space == 0) {
    debris_trash_space = buffer->addr;
    debris_trash_size = cursor - buffer->addr;
    buffer->addr = cursor;
  }
  debris_chunk_control_stack[0] = NULL;
  debris_chunk_control_stack[1] = NULL;
  for (i = 0; i < (debrischunks + debrischunksglass) * 2; ++i) {
    freechunkcontrols[i] = &debris_chunk_controls[i];
  }
  freechunkcontrolsptr = 0;
  for (i = 0; i < (debrischunks + debrischunksglass); ++i) {
    ParticleChunkToRender[i].particle_chunk = NULL;
    ParticleChunkToRender[i].effect = NULL;
    ParticleChunkToRender[i].key = NULL;
    ParticleChunkToRender[i].previous = NULL;
    ParticleChunkToRender[i].next = NULL;
  }
  for (i = 0; i < 5; ++i) {
    ParticleChunkRenderStack[i] = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x0055d0c0
static CopyMtl *FUN_0055d0c0(char *path, VARIPTR *buffer, VARIPTR buffer_end,
                             i32 disable_depth_write, i32 alpha_mode,
                             i32 sort_priority, i32 depth_mode) {
  i32 texture_id = ((i32 (*)(char *, VARIPTR *, VARIPTR))NuTexRead)(
      path, buffer, buffer_end);
  CopyMtl *material;
  buffer->addr = (buffer->addr + 15) & ~15;
  material = (CopyMtl *)NuMtlCreate3D(1);
  material->dx = 1.0f;
  material->dy = 1.0f;
  material->dz = 1.0f;
  material->opacity = 0.999f;
  material->attr = (material->attr & 0xfffe2ff0) |
                   (((u32)depth_mode & 3) << 14) | ((u32)alpha_mode & 15) |
                   0x22000;
  if (disable_depth_write != 0) {
    material->flags |= 4;
  }
  material->tex = (u16)texture_id;
  material->prio = (u16)sort_priority;
  NuMtlUpdate((struct numtl_s *)material);
  return material;
}

// FUNCTION: LEGOBATMAN 0x0055d150
void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                           DEBRIS_RENDER_CHUNK **stack) {
  DEBRIS_RENDER_CHUNK *current;
  DEBRIS_RENDER_CHUNK *next;
  chunk->next = NULL;
  chunk->previous = NULL;
  if (*stack == NULL) {
    *stack = chunk;
    return;
  }
  current = *stack;
  next = current->next;
  if (chunk->render_priority > current->render_priority) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  if (chunk->render_priority == current->render_priority &&
      (u32)chunk->effect <= (u32)current->effect) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  while (next != NULL && (chunk->render_priority < next->render_priority ||
                          (chunk->render_priority == next->render_priority &&
                           (u32)chunk->effect > (u32)next->effect))) {
    current = next;
    next = next->next;
  }
  current->next = chunk;
  chunk->previous = current;
  if (next != NULL) {
    chunk->next = next;
    next->previous = chunk;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d1d0
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack) {
  if (*stack == chunk) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    *stack = next;
    if (next != NULL) {
      next->previous = NULL;
    }
  } else if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

void NuVecAdd(NUVEC *out, NUVEC *a, NUVEC *b);

// GLOBAL: LEGOBATMAN 0x00a28cd8
extern i32 debris_sort_this_stack;

typedef struct DdMaterial DdMaterial;
// GLOBAL: LEGOBATMAN 0x009f79c0
extern DdMaterial *DebMat[20];

// GLOBAL: LEGOBATMAN 0x00a28cdc
extern i32 debris_update_this_stack;

// GLOBAL: LEGOBATMAN 0x0095df40
extern i32 debris_update_delay;

// FUNCTION: LEGOBATMAN 0x0055d220
void RemoveParticleChunkFromRenderStack(struct debris_render_chunk_s *chunk) {
  struct debris_render_chunk_s **p;
  for (p = ParticleChunkRenderStack;
       (i32)p < (i32)(ParticleChunkRenderStack + 5); p++) {
    if (*p == chunk) {
      *p = chunk->next;
      if (*p != NULL) {
        (*p)->previous = NULL;
      }
      chunk->previous = NULL;
      chunk->next = NULL;
    }
  }
  if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

// GLOBAL: LEGOBATMAN 0x0095df3c
extern i32 g_unk0095df3c;

// FUNCTION: LEGOBATMAN 0x0055d280
void SortDebrisRenderStack(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--g_unk0095df3c > 0) {
    return;
  }
  g_unk0095df3c = 6;
  stack_index = debris_sort_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_sort_this_stack = stack_index;
  }
  chunk = ParticleChunkRenderStack[stack_index];
  while (chunk != NULL) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    if (next == NULL) {
      return;
    }
    if (chunk->render_priority < next->render_priority ||
        (chunk->render_priority == next->render_priority &&
         (u32)chunk->effect > (u32)next->effect)) {
      break;
    }
    chunk = chunk->next;
  }
  if (chunk != NULL) {
    chunk = chunk->next;
    if (chunk != NULL) {
      RemoveChunkFromRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
      AddChunkToRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d330
void UpdateDebrisRenderStackPriority(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--debris_update_delay > 0) {
    return;
  }
  debris_update_delay = 6;
  stack_index = debris_update_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_update_this_stack = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
      return;
    }
  }
  for (chunk = ParticleChunkRenderStack[debris_sort_this_stack]; chunk != NULL;
       chunk = chunk->next) {
    DEBRISKEY *key = chunk->key;
    if (key != NULL) {
      if (key->timed_flags != 0) {
        f32 priority = key->render_priority + key->cutoff_distance * 25.0;
        if (priority > 65535.0) {
          priority = 65535.0f;
        }
        chunk->render_priority = (u16)(i32)priority;
      } else {
        chunk->render_priority = key->render_priority;
      }
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009e89a4
extern i32 freedebkeyptr;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d440
i32 DebAlloc(void) {
  i32 i;
  i32 slot;
  if (freedebkeyptr >= maxdebkeys) {
    return -1;
  }

  slot = freedebkeys[freedebkeyptr++];
  for (i = 0; i < 32; ++i) {
    debkeydata[slot].particle_chunks[i] = NULL;
  }
  debkeydata[slot].allocated_chunk_count = 0;
  debkeydata[slot].particle_cursor = 0;
  debkeydata[slot].particle_count = 0;
  debkeydata[slot].previous_allocated_chunk_count = 0;
  debkeydata[slot].previous_particle_count = 0;
  debkeydata[slot].controlled_chunk_count = 0;
  debkeydata[slot].portal_room = -1;
  debkeydata[slot].gscene = NULL;
  debkeydata[slot].status = 1;
  debkeydata[slot].visible = 1;
  debkeydata[slot].draw_enabled = 1;
  debkeydata[slot].user_data = NULL;
  debkeydata[slot].allocation_index = slot;
  debkeydata[slot].custom_facing = 0;
  return slot;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d560
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5a0
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack) {
  DEBRIS_CHUNK_CONTROL **link = stack;
  while (*link != NULL) {
    if (*link == control) {
      *link = control->next;
      break;
    }
    link = &(*link)->next;
  }
  control->next = NULL;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct debris_particle_chunk_s DEBRIS_PARTICLE_CHUNK;

// GLOBAL: LEGOBATMAN 0x00a0f878
extern i32 edanim_next_param;
// GLOBAL: LEGOBATMAN 0x00a0f880
__declspec(align(16)) NUMTX xzfacingmtx;
typedef struct nugscn_s nugscn_s;
// GLOBAL: LEGOBATMAN 0x00a0f8cc
extern struct nugscn_s *edanim_page_scene[8];

// GLOBAL: LEGOBATMAN 0x009f78a0
extern i32 g_unk009f78a0[8];
// GLOBAL: LEGOBATMAN 0x009f78c0
extern i32 edgra_page_calculate_done[8];
// GLOBAL: LEGOBATMAN 0x009f795c
extern NUMTX *edgra_page_matrix_stack[8];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5e0
void RemoveAnyChunkControls(DEBRIS_PARTICLE_CHUNK *chunk) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    DEBRIS_CHUNK_CONTROL *control = debris_chunk_control_stack[i];
    while (control != NULL) {
      DEBRIS_CHUNK_CONTROL *next = control->next;
      if (control->particle_chunk == chunk) {
        RemoveChunkControlFromStack(control, &debris_chunk_control_stack[i]);
        freechunkcontrols[--freechunkcontrolsptr] = control;
        control->particle_chunk = NULL;
      }
      control = next;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d650
void DebrisStatusAlwaysOff(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d670
void DebrisStatusAlwaysOn(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 2;
  }
}

void DebFreeChunksInstantly(i32 *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d690
void DebrisStatusNormal(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 1;
  }
}

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6b0
void DebrisTypeStatusAlwaysOff(i32 type) {
  if (type != -1) {
    debtab[type]->status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6d0
void DebrisTypeStatusAlwaysOn(i32 type) {
  if (type != -1) {
    debtab[type]->status = 2;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6f0
void DebrisTypeStatusNormal(i32 index) {
  if (index != -1) {
    debtab[index]->status = 1;
  }
}

// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;

extern i32 debinf_count;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d710
void DebrisTypesReleaseDmaData(void) {
  i32 i;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      DmaDebTypes[--freeDmaDebType] = debtab[i]->native_data;
      debtab[i]->native_data = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055d780
void DebFreeChunksInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (debkeydata[*handle].effect_index == 0) {
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count == 0) {
    return;
  }
  FUN_0055bb40();
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        debkeydata[*handle].particle_chunks[i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 9;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 2;
    }
    freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
      panel_time = 0;
    }
    control = freechunkcontrols[freechunkcontrolsptr];
    AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].particle_chunk ==
        debkeydata[*handle].particle_chunks[0]) {
      if (debkeydata[*handle].visible != 0) {
        RemoveChunkFromRenderStack(
            &ParticleChunkToRender[i],
            &ParticleChunkRenderStack[effect->time_group]);
      }
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].particle_count = 0;
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].previous_particle_count = 0;
  debkeydata[*handle].previous_allocated_chunk_count = 0;
  debkeydata[*handle].controlled_chunk_count = 0;
  debkeydata[*handle].particle_cursor = 0;
}

// FUNCTION: LEGOBATMAN 0x0055dab0
void DebFreeOrphansInstantly(DEBRIS_INFO *effect) {
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  FUN_0055bb40();
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].key == NULL &&
        ParticleChunkToRender[i].effect == effect) {
      RemoveAnyChunkControls(ParticleChunkToRender[i].particle_chunk);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          ParticleChunkToRender[i].particle_chunk;
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 9;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 2;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
      RemoveChunkFromRenderStack(&ParticleChunkToRender[i],
                                 &ParticleChunkRenderStack[effect->time_group]);
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  g_unk00a28c74 = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dc80
void DebFreeAllChunksInstantly(void) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    i32 handle;
    if (debkeydata[i].effect_index == 0) {
      continue;
    }
    handle = i;
    DebFreeChunksInstantly(&handle);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dcd0
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].position.x = x;
    debkeydata[handle].position.y = y;
    debkeydata[handle].position.z = z;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd30
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].emitter_momentum.x = x;
    debkeydata[handle].emitter_momentum.y = y;
    debkeydata[handle].emitter_momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd80
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].momentum.x = x;
    debkeydata[handle].momentum.y = y;
    debkeydata[handle].momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ddd0
void DebrisPosOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].position.x = source->m30;
    debkeydata[handle].position.y = source->m31;
    debkeydata[handle].position.z = source->m32;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055de60
void DebrisOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dec0
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].emitter_orientation = *source;
    debkeydata[handle].emitter_orientation.m30 = 0.0f;
    debkeydata[handle].emitter_orientation.m31 = 0.0f;
    debkeydata[handle].emitter_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df30
void DebrisReflectionOrientation(i32 handle, i16 x, i16 y, f32 plane,
                                 f32 scale) {
  if (handle != -1) {
    debkeydata[handle].reflection_x = x;
    debkeydata[handle].reflection_y = y;
    debkeydata[handle].collision_plane = plane;
    debkeydata[handle].reflection_scale = scale;
  }
}

#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */

#define DEBRIS_DRAW_PANEL 4 /* timed by panelglobaltime */

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df90
i32 DebrisGetParticleCount(i32 handle) {
  if (handle == -1) {
    return 0;
  }
  return debkeydata[handle].allocated_chunk_count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dfc0
void DebrisStartOffsetEx(DEBRISKEY *key, f32 offset) {
  i32 frame_count = (i32)(60.0 * offset);
  DEBRIS_INFO *effect;
  f32 now;
  f32 start;
  f32 interval;
  if (key == NULL) {
    return;
  }
  effect = debtab[key->effect_index];
  now = effect->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime : globaltime;

  if (effect->emission_period_random == 0.0f &&
      effect->emission_pause_random == 0.0f) {
    interval = effect->emission_period + effect->emission_pause;
    start = (f32)((i32)(now / interval)) * interval;
    if (effect->generator_type == DEBRIS_GENERATOR_RADIAL_ROTOR &&
        effect->emission_pause == 0.0f) {
      key->emitter_rotation_x =
          (i16)((i32)(effect->rotor_speed_x * (f32)frame_count));
      key->emitter_rotation_y =
          (i16)((i32)(effect->rotor_speed_y * (f32)frame_count));
      key->emission_time = start + interval;
    } else {
      key->emission_time = start + offset + interval;
    }
    while (now < key->emission_time) {
      key->emission_time -= interval;
    }
  } else {
    key->emission_time = now;
  }
  key->emission_end_time =
      NuRandFloatSeeded((u32 *)&debrisseed) * effect->emission_period_random +
      (effect->emission_period + key->emission_time);
  key->previous_emission_time = -10.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e130
void DebrisStartOffset(i32 handle, f32 offset) {
  DebrisStartOffsetEx(debkeydata + handle, offset);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e160
void DebrisSetTrigger(i32 handle, i32 first, i32 second, f32 third) {
  if (handle != -1) {
    debkeydata[handle].trigger_first = first;
    debkeydata[handle].trigger_second = second;
    debkeydata[handle].switch_variable = third;
  }
}

extern struct debris_key_s *debris_keystack;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1b0
void DebrisSetGroupID(i32 handle, i16 group) {
  if (handle != -1) {
    debkeydata[handle].render_group = group;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1e0
void DebrisSetPriority(i32 handle, i16 priority, u8 automatic) {
  if (handle != -1) {
    debkeydata[handle].timed_flags = automatic;
    if (automatic == 0) {
      debkeydata[handle].render_priority = priority;
    }
  }
}

#define DEBRIS_PARTICLE_GLASS 7

#define DEBRIS_PARTICLE_SUBTRACTIVE 3

#define DEBRIS_PARTICLE_MODULATIVE 2

#define DEBRIS_PARTICLE_ADDITIVE 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e220
u16 DebrisQueryPriority(i32 effect_index) {
  if (effect_index >= 0 && effect_index < debinf_count &&
      debtab[effect_index] != NULL) {
    switch (debtab[effect_index]->particle_type) {
    case DEBRIS_PARTICLE_ADDITIVE:
      return 20000;
    case DEBRIS_PARTICLE_MODULATIVE:
      return 40000;
    case DEBRIS_PARTICLE_SUBTRACTIVE:
      return 30000;
    case DEBRIS_PARTICLE_GLASS:
      return 10000;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e290
void DebrisSetDrawFlag(i32 handle, i8 draw_flag) {
  if (handle != -1) {
    debkeydata[handle].draw_enabled = draw_flag;
  }
}

typedef struct nugscn_s nugscn_s;
i16 NuPortalWhichRoom(struct nugscn_s *scene, NUVEC *pos);
// FUNCTION: LEGOBATMAN 0x0055e2c0
void DebrisSetRoomID(i32 handle, struct nugscn_s *scene) {
  if (scene != NULL) {
    debkeydata[handle].portal_room =
        NuPortalWhichRoom(scene, &debkeydata[handle].position);
    debkeydata[handle].gscene =
        debkeydata[handle].portal_room != -1 ? scene : NULL;
  } else {
    debkeydata[handle].portal_room = -1;
    debkeydata[handle].gscene = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e350
void DebrisSetDetailLevels(i32 handle, i32 detail_levels) {
  debkeydata[handle].orientation_flags = (u8)detail_levels;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e370
void AddDebrisEffectToStack(DEBRISKEY *key) {
  if (debris_keystack != NULL) {
    debris_keystack->next = key;
  }
  key->previous = debris_keystack;
  debris_keystack = key;
}

// FUNCTION: LEGOBATMAN 0x0055e3a0
void RemoveDebrisEffectFromStack(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

// GLOBAL: LEGOBATMAN 0x00a28c84
extern f32 debris_render_panel_time;

void DebrisTimeSlip(i32);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e410
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite) {
  if (time >= key->sphere_next_time) {
    if (key->sphere_skip_count > 0) {
      --key->sphere_skip_count;
      return;
    }
    key->process_spheres[key->sphere_index].time = time;
    key->process_spheres[key->sphere_index].position.x =
        key->position.x + particle->position.x;
    key->process_spheres[key->sphere_index].position.y =
        key->position.y + particle->position.y;
    key->process_spheres[key->sphere_index].position.z =
        key->position.z + particle->position.z;
    key->process_spheres[key->sphere_index].momentum = particle->momentum;
    if (++key->sphere_index >= effect->process_spheres) {
      key->sphere_index = 0;
    }
    if (finite != 0) {
      key->sphere_skip_count = key->sphere_index;
    }
    key->sphere_next_time =
        time + effect->particle_lifetime / (f32)effect->process_spheres;
  }
}

#include "../numath/numtx_inline_unk.h"
#define DebrisMtxCopyPrivate(d, s) NuMtxCopyInline((f32 *)(d), (f32 *)(s))
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif
void NuMtxTranslate(struct numtx_s *m, struct nuvec_s *v);
void NuVecMtxRotate(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);

// GLOBAL: LEGOBATMAN 0x00a28cd0
extern i32 debris_render_group;

// FUNCTION: LEGOBATMAN 0x0055e560
void SetUnk00a28cd0(i32 v) { debris_render_group = v; }

// FUNCTION: LEGOBATMAN 0x0055e570
// from saga-pc gameapi/gameliball.cpp
void DebrisDrawCalculateClipBoxes(DEBRIS_INFO *effect, DEBRISKEY *key) {
  NUMTX matrix;
  f32 padding;
  f32 radius;
  NUVEC extent;
  NUVEC minimum;
  DebrisMtxCopyPrivate(&matrix, &key->effect_orientation);
  NuMtxTranslate(&matrix, &key->position);
  extent.x = (NuFabs(effect->emitter_velocity.x) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->momentum_random_x * effect->particle_lifetime) +
             effect->emitter_random_extent.x;
  extent.y = (NuFabs(effect->emitter_velocity.y) *
                  (effect->emission_period_random + effect->emission_period) +
              (NuFabs(effect->momentum_base) + effect->rotor_speed_x) *
                  effect->particle_lifetime) +
             effect->emitter_random_extent.y;
  extent.z = (NuFabs(effect->emitter_velocity.z) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->rotor_speed_y * effect->particle_lifetime) +
             effect->emitter_random_extent.z;
  NuVecMtxRotate(&extent, &extent, &key->emitter_orientation);
  if (extent.x < 0.0f) {
    extent.x = -extent.x;
  }
  if (extent.y < 0.0f) {
    extent.y = -extent.y;
  }
  if (extent.z < 0.0f) {
    extent.z = -extent.z;
  }
  padding = 0.0001f * effect->max_size;
  /* Rounds after each padding pass. */
  extent.x += padding;
  extent.y += padding;
  extent.z += padding;
  extent.x = (f32)(extent.x + (f64)0.2f);
  extent.y = (f32)(extent.y + (f64)0.2f);
  extent.z = (f32)(extent.z + (f64)0.2f);
  minimum.x = -extent.x;
  minimum.y = -extent.y;
  minimum.z = -extent.z;
  if (effect->gravity > 0.0f) {
    extent.y += (effect->gravity * effect->particle_lifetime) *
                effect->particle_lifetime;
  } else if (effect->gravity < 0.0f) {
    minimum.y += (effect->gravity * effect->particle_lifetime) *
                 effect->particle_lifetime;
  }
  radius = MAX(MAX(extent.x, extent.z), MAX(extent.y, -minimum.y));
  key->clip_radius = radius;
  key->clip_min = minimum;
  key->clip_max = extent;
  DebrisMtxCopyPrivate(&key->clip_matrix, &matrix);
}

// FUNCTION: LEGOBATMAN 0x0055e830
DEBRISKEY *FUN_0055e830(i32 id) {
  DEBRISKEY *key;
  for (key = debris_keystack; key != NULL; key = key->previous) {
    if (key->trigger_second != -1 && key->trigger_second == id) {
      return key;
    }
  }
  return NULL;
}

void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count);
extern i16 *freedebkeys;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e860
void DebrisProcessControlChunks(i32 panel_time) {
  const f32 now = panel_time == 1 ? panelglobaltime : globaltime;
  DEBRIS_CHUNK_CONTROL *control;
  i32 i;
  FUN_0055bb40();
  control = debris_chunk_control_stack[panel_time];

  while (control != NULL && control->expiry_time <= now) {
    debris_chunk_control_stack[panel_time] = control->next;
    control->next = NULL;

    if (control->active == 5) {
      DEBRIS_INFO *effect = debtab[control->effect_index];
      i32 requeued = 0;
      if (effect != NULL) {
        DEBRISPARTICLE *particle =
            &control->particle_chunk->particles[control->particle_index];
        f32 old_momentum;
        f32 new_momentum;
        f32 old_term;
        f32 new_term;
        f32 first;
        f32 second;
        f32 interval;
        old_term = particle->momentum.y * control->collision_time;
        old_momentum = particle->momentum.y +
                       effect->gravity * control->collision_time * 2.0f;
        new_momentum = -control->restitution * old_momentum;
        particle->momentum.y =
            new_momentum - effect->gravity * control->collision_time * 2.0f;
        new_term = particle->momentum.y * control->collision_time;
        particle->position.y -= new_term - old_term;
        if (SolveQuadratic(effect->gravity, particle->momentum.y,
                           particle->position.y - control->collision_plane,
                           &first, &second) != 0) {
          if (MAX(first, second) < effect->particle_lifetime) {
            interval = MAX(first, second) - control->collision_time;
            control->collision_time = MAX(first, second);
            if (!(interval <= 0.02f)) {
              control->expiry_time += interval;
              AddChunkControlToStack(control,
                                     &debris_chunk_control_stack[panel_time]);
              requeued = 1;
            }
          }
        }
      }
      if (requeued == 0) {
        freechunkcontrols[--freechunkcontrolsptr] = control;
        control->particle_chunk = NULL;
      }
    } else if (control->active == 6) {
      NUVEC normal = {1.0f, 0.0f, 0.0f};
      DEBRISPARTICLE *particle =
          &control->particle_chunk->particles[control->particle_index];
      f32 dot_product;
      f32 old_x;
      f32 old_z;
      f32 new_x;
      f32 new_z;
      NuVecRotateY(&normal, &normal, control->rotation_y);
      dot_product =
          normal.x * particle->momentum.x + normal.z * particle->momentum.z;
      dot_product = -(dot_product * (control->restitution + 1.0));
      old_x = particle->momentum.x * control->collision_time;
      old_z = particle->momentum.z * control->collision_time;
      particle->momentum.x = dot_product * normal.x + particle->momentum.x;
      particle->momentum.z = dot_product * normal.z + particle->momentum.z;
      new_x = particle->momentum.x * control->collision_time;
      new_z = particle->momentum.z * control->collision_time;
      particle->position.x -= new_x - old_x;
      particle->position.z -= new_z - old_z;
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 3) {
      --freedebchkptr;
      freedebchunks[freedebchkptr] = control->particle_chunk;
      for (i = 0; i < 32; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 8) {
      --freedebchkptrg;
      freedebchunksglass[freedebchkptrg] = control->particle_chunk;
      for (i = 0; i < 12; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 2) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 3;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 9) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 8;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 0 || control->active == 7) {
      for (i = 0; i < debrischunks + debrischunksglass; ++i) {
        if (ParticleChunkToRender[i].particle_chunk ==
            control->particle_chunk) {
          RemoveChunkFromRenderStack(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[ParticleChunkToRender[i]
                                            .effect->time_group]);
          ParticleChunkToRender[i].particle_chunk = NULL;
          ParticleChunkToRender[i].effect = NULL;
          ParticleChunkToRender[i].key = NULL;
          break;
        }
      }
      control->expiry_time += 0.1f;
      if (control->active == 0) {
        control->active = 2;
      } else if (control->active == 7) {
        control->active = 9;
      }
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 1) {
      DEBRIS_INFO *effect = debtab[control->owner->effect_index];
      i32 chunk_index = 0;
      for (i = 0; i < control->owner->allocated_chunk_count; ++i) {
        if (control->owner->particle_chunks[i] == control->particle_chunk) {
          chunk_index = i;
          break;
        }
      }
      for (i = chunk_index; i < control->owner->allocated_chunk_count - 1;
           ++i) {
        control->owner->particle_chunks[i] =
            control->owner->particle_chunks[i + 1];
      }
      control->owner
          ->particle_chunks[control->owner->allocated_chunk_count - 1] = NULL;
      --control->owner->allocated_chunk_count;
      --control->owner->previous_allocated_chunk_count;
      --control->owner->controlled_chunk_count;

      if (control->owner->allocated_chunk_count > 0) {
        if (effect != NULL && effect->particle_type == 7) {
          control->owner->particle_count -= 12;
          control->owner->previous_particle_count -= 12;
          if (control->owner->particle_cursor > (chunk_index + 1) * 12) {
            control->owner->particle_cursor -= 12;
          }
        } else {
          control->owner->particle_count -= 32;
          control->owner->previous_particle_count -= 32;
          if (control->owner->particle_cursor > (chunk_index + 1) * 32) {
            control->owner->particle_cursor -= 32;
          }
        }
      } else {
        control->owner->particle_count = 0;
        control->owner->previous_particle_count = 0;
      }
      if (control->owner->allocated_chunk_count > 0) {
        LinkDmaParticalSets(control->owner->particle_chunks,
                            control->owner->allocated_chunk_count);
      } else if (effect != NULL) {
        for (i = 0; i < 8; ++i) {
          if (effect->particle_keys[i] != -1 &&
              &debkeydata[effect->particle_keys[i]] == control->owner) {
            control->owner->effect_index = 0;
            control->owner->allocation_index = -1;
            --freedebkeyptr;
            freedebkeys[freedebkeyptr] = effect->particle_keys[i];
            effect->particle_keys[i] = -1;
          }
        }
        control->owner->particle_chunks[0] = NULL;
      }

      if (chunk_index == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk ==
              control->particle_chunk) {
            ParticleChunkToRender[i].particle_chunk =
                control->owner->particle_chunks[0];
            if (control->owner->allocated_chunk_count == 0) {
              if (effect != NULL) {
                RemoveChunkFromRenderStack(
                    &ParticleChunkToRender[i],
                    &ParticleChunkRenderStack[effect->time_group]);
              } else {
                RemoveParticleChunkFromRenderStack(&ParticleChunkToRender[i]);
              }
              ParticleChunkToRender[i].effect = NULL;
              ParticleChunkToRender[i].key = NULL;
            }
            break;
          }
        }
      }

      control->expiry_time += 0.1f;
      if (effect != NULL && effect->particle_type == 7) {
        control->active = 9;
      } else {
        control->active = 2;
      }
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    }
    control = debris_chunk_control_stack[panel_time];
  }
  g_unk00a28c74 = 0;
}

extern f32 g_debrisSetterF32;

// FUNCTION: LEGOBATMAN 0x0055f190
void SetDebrisF32(f32 v) { g_debrisSetterF32 = v; }

typedef struct debris_part_header_s {
  char pad0[0x14];
  f32 last_render_time; // 0x14
} debris_part_header_s;

typedef struct debris_glass_chunk_slip_s {
  char pad0[0x20];
  DEBRISPARTICLE particles[12];
} debris_glass_chunk_slip_s;

typedef union debris_chunk_pointer_slip_u {
  struct debris_particle_chunk_s *normal;
  struct debris_glass_chunk_slip_s *glass;
} debris_chunk_pointer_slip_u;

typedef struct debris_key_slip_s {
  char pad0[0x100];
  union debris_chunk_pointer_slip_u particle_chunks[32]; // 0x100
  i16 allocated_chunk_count;                             // 0x180
  i16 effect_index;                                      // 0x182
  char pad184[0x1dc - 0x184];
  f32 previous_emission_time; // 0x1dc
  f32 emission_time;          // 0x1e0
  f32 emission_end_time;      // 0x1e4
  char pad1e8[0x320 - 0x1e8];
  f32 last_update_time; // 0x320
  f32 emission_epoch;   // 0x324
  char pad328[0x330 - 0x328];
} debris_key_slip_s;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f1a0
void DebrisTimeSlip(i32 group) {
#define SLIP_KEYS ((struct debris_key_slip_s *)debkeydata)
  DEBRIS_CHUNK_CONTROL *control;
  i32 i;
  i32 chunk_index;
  i32 particle_index;
  i32 glass;
  if (group == 0) {
    globaltime = debris_render_global_time;
    for (control = debris_chunk_control_stack[0]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  } else if (group == 1) {
    panelglobaltime = debris_render_panel_time;
    for (control = debris_chunk_control_stack[1]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    if ((debtab[SLIP_KEYS[i].effect_index]->time_group == 4 && group == 1) ||
        (debtab[SLIP_KEYS[i].effect_index]->time_group != 4 && group == 0)) {
      if (debtab[SLIP_KEYS[i].effect_index]->particle_type == 7) {
        glass = 1;
      } else {
        glass = 0;
      }
      SLIP_KEYS[i].last_update_time -= 800.0;
      SLIP_KEYS[i].emission_epoch -= 800.0;
      SLIP_KEYS[i].emission_time -= 800.0;
      SLIP_KEYS[i].previous_emission_time -= 800.0;
      SLIP_KEYS[i].emission_end_time -= 800.0;
      for (chunk_index = 0; chunk_index < 32; ++chunk_index) {
        if (SLIP_KEYS[i].particle_chunks[chunk_index].normal != NULL) {
          if (glass) {
            for (particle_index = 0; particle_index < 12; ++particle_index) {
              SLIP_KEYS[i]
                  .particle_chunks[chunk_index]
                  .glass->particles[particle_index]
                  .start_time -= 800.0;
            }
          } else {
            for (particle_index = 0; particle_index < 32; ++particle_index) {
              SLIP_KEYS[i]
                  .particle_chunks[chunk_index]
                  .normal->particles[particle_index]
                  .start_time -= 800.0;
            }
          }
        }
      }
    }
  }
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && ((debtab[i]->time_group == 4 && group == 1) ||
                              (debtab[i]->time_group != 4 && group == 0))) {
      debtab[i]->last_render_time -= 800.0;
      if (debtab[i]->native_data != NULL) {
        debtab[i]->native_data->last_render_time -= 800.0;
      }
    }
  }
#undef SLIP_KEYS
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f570
void DebrisProcessTimeSlip(void) {
  if (debris_render_global_time < globaltime - 1.0) {
    DebrisTimeSlip(0);
  } else if (globaltime > 900.0) {
    debris_render_global_time -= 800.0;
  }
  if (debris_render_panel_time < panelglobaltime - 1.0) {
    DebrisTimeSlip(1);
  } else if (panelglobaltime > 900.0) {
    debris_render_panel_time -= 800.0;
  }
}

// GLOBAL: LEGOBATMAN 0x00a28c88
extern i32 globalframes;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f610
void DebrisFreeOldestDmaDebTypeTable(void) {
  i32 i;
  i32 oldest = 0;
  f32 oldest_age = 0.0f;
  f32 age;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      age = (debtab[i]->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime
                                                        : globaltime) -
            debtab[i]->last_render_time;
      if (age > oldest_age) {
        oldest_age = age;
        oldest = i;
      }
    }
  }
  if (oldest != 0) {
    DmaDebTypes[--freeDmaDebType] = debtab[oldest]->native_data;
    debtab[oldest]->native_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f850
void DebrisResetGlobalTime(void) {
  globalframes = 0;
  panelglobaltime = 0.0f;
  debris_render_panel_time = 0.0f;
  globaltime = 0.0f;
  debris_render_global_time = 0.0f;
}

#define DEBRIS_GENERATOR_NORMAL 0
#define DEBRIS_GENERATOR_SPHEROID 8
#define DEBRIS_GENERATOR_BOUNCE_Y 9
#define DEBRIS_GENERATOR_BOUNCE_XZ 10
#define DEBRIS_GENERATOR_RADIAL 6
#define DEBRIS_GENERATOR_IMPROVED_RADIAL 11
#define DEBRIS_GENERATOR_STAR_RADIAL 12

// FUNCTION: LEGOBATMAN 0x0055f880
// from saga-pc gameapi/gameliball.cpp
void DebrisReScale(i32 effect_index, f32 scale) {
  DEBRIS_INFO *effect;
  i32 i;
  u8 generator;
  if (effect_index < 0 || effect_index >= debinf_count) {
    return;
  }
  effect = debtab[effect_index];
  if (effect == NULL) {
    return;
  }
  for (i = 0; i < 8; ++i) {
    effect->width_keys[i].value *= scale;
    effect->height_keys[i].value *= scale;
  }
  effect->min_size *= scale;
  effect->max_size *= scale;
  effect->momentum_base *= scale;
  effect->gravity *= scale;
  generator = (u8)effect->generator_type;
  if (generator == DEBRIS_GENERATOR_NORMAL ||
      generator == DEBRIS_GENERATOR_SPHEROID ||
      generator == DEBRIS_GENERATOR_BOUNCE_Y ||
      generator == DEBRIS_GENERATOR_BOUNCE_XZ) {
    effect->emitter_random_extent.x *= scale;
    effect->emitter_random_extent.y *= scale;
    effect->emitter_random_extent.z *= scale;
    effect->momentum_random_x *= scale;
    effect->rotor_speed_x *= scale;
    effect->rotor_speed_y *= scale;
  } else if (generator == DEBRIS_GENERATOR_RADIAL ||
             generator == DEBRIS_GENERATOR_RADIAL_ROTOR ||
             generator == DEBRIS_GENERATOR_IMPROVED_RADIAL ||
             generator == DEBRIS_GENERATOR_STAR_RADIAL) {
    effect->emitter_random_extent.x *= scale;
    effect->momentum_random_x *= scale;
  }
  effect->jib_x_amplitude *= scale;
  effect->jib_y_amplitude *= scale;
  FUN_006eea60(effect);
}

typedef struct DebColView {
  char pad0[0xc4];
  u8 col[8][8];
} DebColView;

// FUNCTION: LEGOBATMAN 0x0055fa60
void DebrisReColour(i32 index, i32 r, i32 g, i32 b) {
  if (index >= 0 && index < debinf_count) {
    DebColView *e = (DebColView *)debtab[index];
    if (e != NULL) {
      f32 fr = (f32)r / 255.0;
      f32 fg = (f32)g / 255.0;
      f32 fb = (f32)b / 255.0;
      i32 i;
      for (i = 0; i < 8; i++) {
        e->col[i][0] = (u8)(e->col[i][0] * fr);
        e->col[i][1] = (u8)(e->col[i][1] * fg);
        e->col[i][2] = (u8)(e->col[i][2] * fb);
      }
      FUN_006eea60((DEBRIS_INFO *)e);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fb90
DEBRIS_INFO *DebrisGetInfo(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    return debtab[index];
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fbc0
f32 DebrisGetCycleTime(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    DEBRIS_INFO *info = debtab[index];
    return info->emission_period_random + info->emission_period +
           info->emission_pause + info->emission_pause_random;
  }
  return 0.0f;
}

extern i32 edpp_page_used[8];
// FUNCTION: LEGOBATMAN 0x0055fc00
i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore) {
  i32 i;

  if (name == NULL) {
    return -1;
  }

  if ((u8)page <= 7 && edpp_page_used[page] != 0) {
    for (i = 1; i < debinf_count; ++i) {
      if (i != ignore && debtab[i] != NULL && (i8)debtab[i]->page == page &&
          NuStrICmp(debtab[i]->name, name) == 0) {
        return i;
      }
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        (((i8)debtab[i]->page == 0 && edpp_page_used[0] != 0) ||
         ((i8)debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        edpp_page_used[(i8)debtab[i]->page] != 0 &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x0095da20
extern NUFPCOMJMP audioCom[2];

// GLOBAL: LEGOBATMAN 0x0095da30
extern NUFPCOMJMP g_audioCom2[7];

// GLOBAL: LEGOBATMAN 0x0095d910
extern char *audio_ps2_music_ext;
// GLOBAL: LEGOBATMAN 0x0095da8c
extern i32 g_unk0095da8c;

// GLOBAL: LEGOBATMAN 0x0095d908
f32 MusicVolume = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095d90c
f32 g_unk0095d90c = 0.8f;
// GLOBAL: LEGOBATMAN 0x0095d910
char *audio_ps2_music_ext = ".vag";
// GLOBAL: LEGOBATMAN 0x0095d914
extern u32 nusound_seed = 0x20558057;
// GLOBAL: LEGOBATMAN 0x0095d918
char g_sfxConfigFilename[16] = "Audio/audio.cfg";
// GLOBAL: LEGOBATMAN 0x0095da18
f32 g_masterVolume = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095da1c
f32 g_audioFadeLevel = 1.0f;
// GLOBAL: LEGOBATMAN 0x0095da20
NUFPCOMJMP audioCom[2] = {{"EndIfPlatform", Unk_0055a1f0}, {0, 0}};
// GLOBAL: LEGOBATMAN 0x0095da30
NUFPCOMJMP g_audioCom2[7] = {{"IfPlatform", fnIfPlatform},
                             {"BasePath", fnBasePath},
                             {"Audio", fnAudioAudio},
                             {"Sample", fnAudioSample},
                             {"Group", fnAudioGroup},
                             {"Reverb", fnReverb},
                             {0, 0}};
// GLOBAL: LEGOBATMAN 0x0095da68
MUSICPLAYBACK Music = {0, -1, 0, -1,   0,    -1, 0,  0, 0,
                       0, 0,  0, 0.0f, 0.0f, 0,  -1, 0};
// GLOBAL: LEGOBATMAN 0x0095da8c
i32 g_unk0095da8c = -1;
// GLOBAL: LEGOBATMAN 0x009e8188
i32 edanim_nearest_sound = 0;
// GLOBAL: LEGOBATMAN 0x009e818c
i32 numtoruscolldata = 0;
// GLOBAL: LEGOBATMAN 0x009e8194
f32 DebrisGlassV1 = 0.0f;
// GLOBAL: LEGOBATMAN 0x009e8198
i32 edgra_page_used[8] = {0};
// GLOBAL: LEGOBATMAN 0x009e8948
char reverb_buffer[4] = {0};
// GLOBAL: LEGOBATMAN 0x009e894e
i8 edbits_what_game = 0;
// GLOBAL: LEGOBATMAN 0x009e8954
i32 g_unk009e8954[8] = {0};
// GLOBAL: LEGOBATMAN 0x009e8984
i32 edgra_page_on[8] = {0};
// GLOBAL: LEGOBATMAN 0x009e89a4
i32 freedebkeyptr = 0;
// GLOBAL: LEGOBATMAN 0x009e89a8
i32 g_unk009e89a8 = 0;
// GLOBAL: LEGOBATMAN 0x009e89b0
struct debris_particle_chunk_s **freedebchunksglass = 0;
// GLOBAL: LEGOBATMAN 0x009e89b4
struct debris_particle_chunk_s **freedebchunks = 0;
u16 SfxBits[100] = {0};
// GLOBAL: LEGOBATMAN 0x009e9580
i32 g_sfxRefCounts[1601] = {0};
// GLOBAL: LEGOBATMAN 0x009eae84
i32 edanim_nearest = 0;
// GLOBAL: LEGOBATMAN 0x009eae88
DEBRIS_CHUNK_CONTROL **freechunkcontrols = 0;
// GLOBAL: LEGOBATMAN 0x009eae90
i32 g_unk009eae90 = 0;
// GLOBAL: LEGOBATMAN 0x009eaea4
i32 edanim_particle_type = 0;
// GLOBAL: LEGOBATMAN 0x009eaeac
i32 edanim_sound_mode = 0;
// GLOBAL: LEGOBATMAN 0x009eaeb0
i32 edanim_sound_type = 0;
// GLOBAL: LEGOBATMAN 0x009eaeec
i32 freeDmaDebType = 0;
// GLOBAL: LEGOBATMAN 0x009f5f00
REVERBDEF reverb_defs[64] = {0};
// GLOBAL: LEGOBATMAN 0x009f6800
char g_reverbBase[4096] = {0};
// GLOBAL: LEGOBATMAN 0x009f7808
char g_credits_flags[0x80] = {0};
// GLOBAL: LEGOBATMAN 0x009f7890
DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2] = {0};
// GLOBAL: LEGOBATMAN 0x009f78a0
i32 g_unk009f78a0[8] = {0};
// GLOBAL: LEGOBATMAN 0x009f78c0
i32 edgra_page_calculate_done[8] = {0};
// GLOBAL: LEGOBATMAN 0x009f795c
NUMTX *edgra_page_matrix_stack[8] = {0};
// GLOBAL: LEGOBATMAN 0x009f797c
i32 edanim_nearest_particle = 0;
// GLOBAL: LEGOBATMAN 0x009f7980
i32 numspherecolldata = 0;
// GLOBAL: LEGOBATMAN 0x009f7984
i32 edgra_page_vectors_valid[8] = {0};
// GLOBAL: LEGOBATMAN 0x009f79a4
struct debris_render_chunk_s *ParticleChunkRenderStack[5] = {0};
// GLOBAL: LEGOBATMAN 0x009f79c0
DdMaterial *DebMat[20] = {0};
// GLOBAL: LEGOBATMAN 0x009f7a10
i32 edanim_page_on[8] = {0};
// GLOBAL: LEGOBATMAN 0x009f7a30
i16 *g_soundMap = 0;
// GLOBAL: LEGOBATMAN 0x009f7a34
SfxEntryView *g_soundInfoDefaults = 0;
// GLOBAL: LEGOBATMAN 0x009f7a38
NUVEC edanim_cam_pos = {0};
typedef struct DebCollEntry DebCollEntry;
// GLOBAL: LEGOBATMAN 0x009f7a50
DebCollEntry *spherecolldata = 0;
// GLOBAL: LEGOBATMAN 0x00a02fa0
char g_soundNames[51232] = {0};
// GLOBAL: LEGOBATMAN 0x00a0f7c0
NUVEC debris_collide_pt = {0};
// GLOBAL: LEGOBATMAN 0x00a0f7e0
i32 freechunkcontrolsptr = 0;
// GLOBAL: LEGOBATMAN 0x00a0f878
i32 edanim_next_param = 0;
// GLOBAL: LEGOBATMAN 0x00a0f880
__declspec(align(16)) NUMTX xzfacingmtx = {0};
// GLOBAL: LEGOBATMAN 0x00a0f8cc
struct nugscn_s *edanim_page_scene[8] = {0};
u16 g_globalSfxBits[100] = {0};
// GLOBAL: LEGOBATMAN 0x00a0f9b8
SFX_FILE_INFO *g_sfxFileInfo = 0;
// GLOBAL: LEGOBATMAN 0x00a0f9c0
u32 *g_crc_table = 0;
// GLOBAL: LEGOBATMAN 0x00a0f9c4
i32 freedebchkptrg = 0;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
DEBRIS_CHUNK_CONTROL *debris_chunk_controls = 0;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
i32 freedebchkptr = 0;
// GLOBAL: LEGOBATMAN 0x00a0fa1c
i32 g_unk00a0fa1c[8] = {0};
// GLOBAL: LEGOBATMAN 0x00a0fa50
char g_sfxFilenameSlots[1601][64] = {0};
// GLOBAL: LEGOBATMAN 0x00a28ab4
i32 edanim_particle_mode = 0;
// GLOBAL: LEGOBATMAN 0x00a28ab8
i32 edanim_page_used[8] = {0};
// GLOBAL: LEGOBATMAN 0x00a28ae4
f32 DebrisGlassU1 = 0.0f;
typedef struct DebCollEntry DebCollEntry;
// GLOBAL: LEGOBATMAN 0x00a28b10
DebCollEntry *toruscolldata = 0;
// GLOBAL: LEGOBATMAN 0x00a28b14
DEBRIS_RENDER_CHUNK *ParticleChunkToRender = 0;
// GLOBAL: LEGOBATMAN 0x00a28b28
i32 edanim_nearest_param_id = 0;
// GLOBAL: LEGOBATMAN 0x00a28b40
struct sfx_file_info_s *SfxFileTable = 0;
// GLOBAL: LEGOBATMAN 0x00a28b44
i32 g_sfxFileCount = 0;
// GLOBAL: LEGOBATMAN 0x00a28b4c
i32 g_unk00a28b4c = 0;
// GLOBAL: LEGOBATMAN 0x00a28b50
i32 NOMUSIC = 0;
// GLOBAL: LEGOBATMAN 0x00a28b5c
i32 g_crc_initialised = 0;
// GLOBAL: LEGOBATMAN 0x00a28b60
char g_audioBasePath[256] = {0};
// GLOBAL: LEGOBATMAN 0x00a28c60
i32 num_reverb_defs = 0;
// GLOBAL: LEGOBATMAN 0x00a28c68
i32 DebrisCutSceneMode = 0;
