// batman/charconfig_batman_unk.cpp: Batman-specific character config
// keyword parsers (keyword table 0x00936288); between pcbatman.cpp and
// pcapi.cpp by link order, file name unproven.

#include "../gameapi/emptystring_unk.h"
#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "nufpjmp_unk.h"

// GLOBAL: LEGOBATMAN 0x00936284
i32 g_unk00936284 = -1;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0041cff0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

i32 NuFParGetWord(NUFPAR *parser);
i32 CharVariant_Find(char *name);
i32 SecurityDoor_FindTypeIX(char *name);

struct CHARCONFIG_RUNTIME_s {
  u8 pad0[0x22b];
  i8 variant; // 0x22b
  u8 pad22c[0x234 - 0x22c];
  u8 security_guard;  // 0x234
  u8 security_access; // 0x235
};

// The parser state (charconfig_unk.cpp).
struct CCState00628a70 {
  void *character;
  CHARCONFIG_RUNTIME_s *runtime;
};

extern CCState00628a70 CCS;

// FUNCTION: LEGOBATMAN 0x0041d020
static void CC_variant(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    if (NuStrICmp(parser->word_buf, "off") == 0)
      CCS.runtime->variant = -1;
    else
      CCS.runtime->variant = CharVariant_Find(parser->word_buf);
  }
}

// keywords "security_guard" and "security_type"
// FUNCTION: LEGOBATMAN 0x0041d090
static void CC_security_guard(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    CCS.runtime->security_guard = SecurityDoor_FindTypeIX(parser->word_buf);
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
      CCS.runtime->security_guard = 0xff;
  }
}

// FUNCTION: LEGOBATMAN 0x0041d110
static void CC_security_access(NUFPAR *parser) {
  if (NuFParGetWord(parser) != 0) {
    CCS.runtime->security_access = SecurityDoor_FindTypeIX(parser->word_buf);
    if (NuFParGetWord(parser) != 0 && NuStrICmp(parser->word_buf, "off") == 0)
      CCS.runtime->security_access = 0xff;
  }
}

// GLOBAL: LEGOBATMAN 0x00936288
nufpcomjmp_s g_unk00936288[5] = {
    {"variant", (void (*)(NUFPAR *))CC_variant},
    {"security_type", (void (*)(NUFPAR *))CC_security_guard},
    {"security_guard", (void (*)(NUFPAR *))CC_security_guard},
    {"security_access", (void (*)(NUFPAR *))CC_security_access},
    {0, 0},
};
// GLOBAL: LEGOBATMAN 0x00936e38
extern i32 g_unk00936e38;
// GLOBAL: LEGOBATMAN 0x00936e34
extern i32 g_unk00936e34;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_unk009c5a04;

// Name from the Mac order (after CC_security_access); same shape there.
// FUNCTION: LEGOBATMAN 0x0041d190
i32 InitDefaultGame(void) {
  i32 ok = 0;
  if (g_unk00936e38 == 0) {
    g_unk009c5a04 = 0;
    g_unk00936e34 = 1;
    g_unk009c5a00 = 0;
    ok = 1;
  }
  return ok;
}
