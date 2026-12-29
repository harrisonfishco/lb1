#pragma once

#include "../nu2api/nucore/common.h"

struct TEXTENTRY {
  i16 *text_id;
  i16 value;
  i16 pad;
};

typedef struct LANGUAGEDATA_s {
  i32 language;
  char *name;
} LANGUAGEDATA;
