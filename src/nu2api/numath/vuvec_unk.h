#ifndef NU2API_NUMATH_VUVEC_UNK_H
#define NU2API_NUMATH_VUVEC_UNK_H

// The 16-byte vector and 4x4 matrix whose constructors are out of line in
// pcbatman.cpp. Names unknown.

struct __declspec(align(16)) Unk00404420 {
  float f0;
  float f4;
  float f8;
  float fc;

  Unk00404420() {}
  Unk00404420(float a, float b, float c, float d);
};

struct __declspec(align(16)) Unk00404450 {
  float f0;
  float f4;
  float f8;
  float fc;
  float f10;
  float f14;
  float f18;
  float f1c;
  float f20;
  float f24;
  float f28;
  float f2c;
  float f30;
  float f34;
  float f38;
  float f3c;

  Unk00404450(float a, float b, float c, float d, float e, float f, float g,
              float h, float i, float j, float k, float l, float m, float n,
              float o, float p);
};

// Vector whose methods are out of line in hub_unk.cpp and unk_00512060.cpp.
struct __declspec(align(16)) JobOccVec {
  float v[4];
  JobOccVec();
  JobOccVec &Set(const float *src);
  JobOccVec &operator*=(float s);
  JobOccVec &Add(const float *o);
};

#endif
