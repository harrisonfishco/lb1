#pragma once
// Character model loading (gameapi/apiobject_unk.cpp).

#include "../nu2api/nucore/common.h"

struct APICHARACTERMODELLIST_s;

// Another name for a character (characters_unk.cpp).
struct CHARVARIANT {
  char *name;
};

typedef struct EXTRAMODEL_s {
  i16 *required; // model that must already be loaded (may be NULL)
  i32 type;      // GameCollection variant type (when list is NULL)
  i16 *list;     // -1 terminated model ids
} EXTRAMODEL;

void APILoadCharacterModels(APICHARACTERMODELLIST_s *list, i32 append,
                            VARIPTR *buffer, VARIPTR buffer_end,
                            i32 area_models, void *pak_buffer,
                            void *pak_buffer_end, i32 state);
