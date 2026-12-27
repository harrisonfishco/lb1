#ifndef NU2API_NUMATH_VUVEC_UNK_H
#define NU2API_NUMATH_VUVEC_UNK_H

#include "nuvecclass_unk.h"

// Vector whose methods are out of line in hub_unk.cpp and unk_00512060.cpp.
struct __declspec(align(16)) JobOccVec {
  float v[4];
  JobOccVec();
  JobOccVec &Set(const float *src);
  JobOccVec &operator*=(float s);
  JobOccVec &Add(const float *o);
};

#endif
