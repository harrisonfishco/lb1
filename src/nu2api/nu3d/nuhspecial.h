// nu2api/nu3d/nuhspecial.h: the 12-byte special handle alone, for headers
// that embed one without needing the scene layouts (nuspecial.h has those).
// After ref/saga/src/nu2api/nu3d/nuhspecial.h.

#pragma once

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuhspecial_s {
  struct nugscn_s *scene;
  struct nuspecial_s *special;
  struct NUDISPLAYSPECIAL *display_special;
};
typedef struct nuhspecial_s NUHSPECIAL;
