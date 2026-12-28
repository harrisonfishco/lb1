// batman/job_occlusion.cpp (anchors 0x0073bbc0 and 0x0073c770).
// This TU is unoptimized in the original (frame pointers, spilled locals).
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/vuvec_unk.h"

i32 Unk_0058fdb0(const char *name, i32 value);
u32 HashStringFNV(const char *s);
struct JobOccJob;
void JobOccRun(JobOccJob *job);

// The job's registration and its name hash (optimised, unlike the rest).
// GLOBAL: LEGOBATMAN 0x029f82a4
i32 g_unk029f82a4 = Unk_0058fdb0("job_occlusion", (i32)JobOccRun);
// GLOBAL: LEGOBATMAN 0x029f557c
i32 g_unk029f557c = HashStringFNV("job_occlusion");

#pragma optimize("", off)
#pragma inline_depth(0)

// FUNCTION: LEGOBATMAN 0x0073bd30
void JobOccVec4Set(float *v, float x, float y, float z, float w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

struct nuvec_s;

struct nuvec_s;

void NuVecMin(nuvec_s *, nuvec_s *, nuvec_s *);

// FUNCTION: LEGOBATMAN 0x0073bd60
void JobOccUnk0073bd60(float *a, float *b, float *c) {
  NuVecMin((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

void NuVecMax(nuvec_s *, nuvec_s *, nuvec_s *);

// FUNCTION: LEGOBATMAN 0x0073bd80
void JobOccUnk0073bd80(float *a, float *b, float *c) {
  NuVecMax((nuvec_s *)a, (nuvec_s *)b, (nuvec_s *)c);
}

// FUNCTION: LEGOBATMAN 0x0073bda0
void JobOccVec4Mul(float *d, const float *a, const float *b) {
  d[0] = a[0] * b[0];
  d[1] = a[1] * b[1];
  d[2] = a[2] * b[2];
  d[3] = a[3] * b[3];
}

// FUNCTION: LEGOBATMAN 0x0073bdf0
void JobOccVec4Copy(float *d, const float *s) {
  d[0] = s[0];
  d[1] = s[1];
  d[2] = s[2];
  d[3] = s[3];
}

// FUNCTION: LEGOBATMAN 0x0073be30
void JobOccVec3Add(float *d, const float *a, const float *b) {
  d[0] = a[0] + b[0];
  d[1] = a[1] + b[1];
  d[2] = a[2] + b[2];
}

// Transform a 3-vector by a 4x4 matrix (16 floats, m[col*4+row]) into a
// 4-vector. FUNCTION: LEGOBATMAN 0x0073be70
void JobOccVec3TransformMtx(float *d, const float *v, const float *m) {
  d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
  d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// FUNCTION: LEGOBATMAN 0x0073be70
void JobOccVec3Transform(float *d, const float *v, const float *m) {
  d[0] = v[0] * m[0] + v[1] * m[4] + v[2] * m[8] + m[12];
  d[1] = v[0] * m[1] + v[1] * m[5] + v[2] * m[9] + m[13];
  d[2] = v[0] * m[2] + v[1] * m[6] + v[2] * m[10] + m[14];
  d[3] = v[0] * m[3] + v[1] * m[7] + v[2] * m[11] + m[15];
}

// FUNCTION: LEGOBATMAN 0x0073bf40
void JobOccVec3Scale(float *d, const float *a, float s) {
  d[0] = a[0] * s;
  d[1] = a[1] * s;
  d[2] = a[2] * s;
}

// FUNCTION: LEGOBATMAN 0x0073bf70
void JobOccVec3Sub(float *d, const float *a, const float *b) {
  d[0] = a[0] - b[0];
  d[1] = a[1] - b[1];
  d[2] = a[2] - b[2];
}

// GLOBAL: LEGOBATMAN 0x02a11970
extern int g_jobOccCubeInitialised;

// GLOBAL: LEGOBATMAN 0x02a11a10
JobOccVec g_jobOccCube[8];

struct __declspec(align(16)) NUVEC4 {
  float x, y, z, w;
  void SetXYZW(float nx, float ny, float nz, float nw);
  NUVEC4 operator-(const NUVEC4 &o) const;
};

void JobOccInitCube();

// FUNCTION: LEGOBATMAN 0x0073bfb0
void JobOccInitCube() {
  if (g_jobOccCubeInitialised == 0) {
    ((NUVEC4 *)&g_jobOccCube[0])->SetXYZW(1.0f, 1.0f, 1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[1])->SetXYZW(1.0f, 1.0f, -1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[2])->SetXYZW(-1.0f, 1.0f, -1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[3])->SetXYZW(-1.0f, 1.0f, 1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[4])->SetXYZW(-1.0f, -1.0f, 1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[5])->SetXYZW(-1.0f, -1.0f, -1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[6])->SetXYZW(1.0f, -1.0f, -1.0f, 1.0f);
    ((NUVEC4 *)&g_jobOccCube[7])->SetXYZW(1.0f, -1.0f, 1.0f, 1.0f);
    g_jobOccCubeInitialised = 1;
  }
}

// FUNCTION: LEGOBATMAN 0x0073c110
bool JobOccGetBit(unsigned int index, const unsigned char *bits) {
  unsigned int byteIndex = index >> 3;
  unsigned int bitIndex = index - (byteIndex << 3);
  bool result = (bits[byteIndex] >> bitIndex) & 1;
  return result;
}
int JobOccGet2Bits(const unsigned char *bits, unsigned int index);
void JobOccVec3TransformMtx(float *d, const float *v, const float *m);

// `mask` must be block-scoped: /Od places inner-block locals below the
// function-scope ones.
// FUNCTION: LEGOBATMAN 0x0073c150
void JobOccSet2Bits(unsigned char *bits, unsigned int index,
                    unsigned char value) {
  unsigned int byteIndex = index >> 2;
  unsigned int shift = (index & 3) << 1;
  {
    unsigned char mask = 3 << shift;
    bits[byteIndex] |= mask;
    bits[byteIndex] ^= mask;
  }
  bits[byteIndex] |= value << shift;
}

// FUNCTION: LEGOBATMAN 0x0073c1d0
int JobOccGet2Bits(const unsigned char *bits, unsigned int index) {
  return (bits[index >> 2] >> ((index & 3) << 1)) & 3;
}

struct JobOccVecHolder {
  float v[4];
  JobOccVec Mul(const float *other);
};

// FUNCTION: LEGOBATMAN 0x0073c4b0
JobOccVec JobOccVecHolder::Mul(const float *other) {
  JobOccVec result;
  JobOccVec4Mul(result.v, v, other);
  return result;
}

// True when the box [min, max] (xy in clip space, z >= 0) is not fully inside.
// FUNCTION: LEGOBATMAN 0x0073c510
bool JobOccBoxOutsideClip(const float *max, const float *min) {
  bool result;
  if (!(min[0] < -1.0) && !(min[1] < -1.0) && !(min[2] < 0.0) &&
      !(max[0] > 1.0) && !(max[1] > 1.0))
    result = false;
  else
    result = true;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0073c590
bool JobOccUnk0073c590(const float *a, const float *b, const float *c,
                       const float *d) {
  bool result;
  if (a[2] > d[2] && a[0] > c[0] && a[1] > c[0] && b[0] < d[0] && b[1] < d[1])
    result = true;
  else
    result = false;
  return result;
}

void JobOccAlignedVec4Mul(JobOccVec *vec, const float *m);

// FUNCTION: LEGOBATMAN 0x0073c610
void JobOccProject(JobOccVec *vec, const float *m) {
  JobOccVec t;
  JobOccVec3TransformMtx(t.v, vec->v, m);
  vec->Set(t.v);
  *vec *= 1.0f / vec->v[3];
}

struct JobOccVecSet {
  float v[4];
};

// Unreferenced axis vectors and identity matrix from a header's statics.
// GLOBAL: LEGOBATMAN 0x02a11a00
Unk00404420 g_unk02a11a00(1.0f, 0.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119f0
Unk00404420 g_unk02a119f0(0.0f, 1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11980
Unk00404420 g_unk02a11980(0.0f, 0.0f, 1.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11a90
Unk00404420 g_unk02a11a90(0.0f, 1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119a0
Unk00404420 g_unk02a119a0(0.0f, -1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11990
Unk00404420 g_unk02a11990(0.0f, 0.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119b0
Unk00404450 g_unk02a119b0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
                          0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

// Same 16-byte aligned layout, no constructor (no ctor call in the original).
struct __declspec(align(16)) JobOccVecB {
  float v[4];
};

// Counts edges of a 4-vertex polygon crossed by the horizontal ray from p;
// 0 as soon as two are hit.
// FUNCTION: LEGOBATMAN 0x0073c680
unsigned char JobOccPointInQuad(const float *p, JobOccVecB *quad) {
  unsigned int count = 0;
  unsigned int i;
  for (i = 0; i < 4; i++) {
    JobOccVecB *a = &quad[i];
    JobOccVecB *b = &quad[(i + 1) % 4];
    NUVEC4 d = *(NUVEC4 *)b - *(NUVEC4 *)a;
    float t = (p[1] - a->v[1]) / d.y;
    float x = t * d.x + a->v[0];
    if (t > 0.0 && t < 1.0 && x > p[0])
      count++;
    if (count == 2)
      return 0;
  }
  return (unsigned char)count;
}

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
struct JobOccSrc {
  const JobOccVec *verts; // 0x0, 4 clip-space points per item
  int unk4;
  unsigned int *countPtr; // 0x8
};

struct VecMinView {
  float v[4];
  void Min(VecMinView *o);
  void Max(VecMinView *o);
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// Projects each item's 4 points, builds a min/max pair per item and drops
// the items whose box is outside clip space; returns the number kept.
// FUNCTION: LEGOBATMAN 0x0073c770
int JobOccUnk0073c770(JobOccVec **out, JobOccSrc *src, const float *m) {
  // The local names and their declaration order give the /Od stack slots.
  JobOccVec *numP; // corner being projected
  unsigned int j;
  int outs; // first output of this item
  JobOccVecSet *max;
  JobOccVecSet *loPtr;
  unsigned int box;
  const JobOccVec *source;
  unsigned int item; // number of items
  int culled;
  item = *src->countPtr;
  source = src->verts;
  culled = 0;
  *out = (JobOccVec *)NuMemAllocFn(item * 6 * 16, ".\\job_occlusion.cpp", 0xcf);
  for (box = 0; box < item; box++) {
    outs = (box - culled) * 6;
    loPtr = (JobOccVecSet *)&(*out)[outs + 4];
    max = (JobOccVecSet *)&(*out)[outs + 5];
    ((NUVEC4 *)loPtr)->SetXYZW(2.0f, 2.0f, 2.0f, 1.0f);
    ((NUVEC4 *)max)->SetXYZW(-2.0f, -2.0f, -2.0f, 1.0f);
    for (j = 0; j < 4; j++) {
      (*out)[outs + j].Set(source[j + box * 4].v);
      numP = &(*out)[outs + j];
      JobOccProject(numP, m);
      ((VecMinView *)loPtr)->Min((VecMinView *)numP);
      ((VecMinView *)max)->Max((VecMinView *)numP);
    }
    if (JobOccBoxOutsideClip(loPtr->v, max->v)) {
      culled++;
    }
  }
  return item - culled;
}
unsigned char JobOccUnk0073c1f0(const float *item, const float *m, void *buf,
                                unsigned int count);

struct JobOccHeader {
  unsigned int unk0;
  unsigned char pad[4];
  unsigned int *countPtr;
};
struct JobOccList {
  unsigned char *items;
  unsigned int bits;
  int count;
};
struct JobOccJob {
  JobOccHeader *header;
  unsigned int *flags;
  JobOccList *list;
  int unk0c;
};

struct JobOccItem {
  unsigned char b[0x20];
};

// FUNCTION: LEGOBATMAN 0x0073bbc0
// The local names and their declaration order are chosen for their stack
// slots: /Od orders the slots by name hash, then by declaration.
void JobOccRun(JobOccJob *job) {
  unsigned int j;
  unsigned int numEntries;
  JobOccVecB *pBox;
  int pos; // box bit index
  int source;
  unsigned int bit; // enabled-box word
  void *buffer;
  void *keptData; // occluders kept
  JobOccHeader *theHeader;
  JobOccList *boxInfo;
  int countBuf;           // the list's matrix
  unsigned int limit;     // number to test
  unsigned int *flagBits; // job->flags
  unsigned int occlusion; // 2 result bits per box
  unsigned int n;         // boxes tested
  JobOccInitCube();
  theHeader = job->header;
  flagBits = job->flags;
  boxInfo = job->list;
  source = job->unk0c;
  occlusion = theHeader->unk0;
  bit = *flagBits;
  countBuf = boxInfo->count;
  limit = *theHeader->countPtr;
  buffer = 0;
  keptData = (void *)JobOccUnk0073c770(
      (JobOccVec **)&buffer, (JobOccSrc *)source, (const float *)countBuf);
  n = 0;
  pos = 0;
  numEntries = boxInfo->bits >> 5;
  pBox = (JobOccVecB *)boxInfo->items;
  for (j = 0; j < numEntries && n < limit; j++) {
    while (!JobOccGetBit(pos, (const unsigned char *)bit))
      pos++;
    int state =
        (signed char)JobOccGet2Bits((const unsigned char *)occlusion, pos);
    if (state == 1) {
      if (JobOccUnk0073c1f0((const float *)&pBox[j * 2],
                            (const float *)countBuf, (void *)buffer,
                            (unsigned int)keptData))
        JobOccSet2Bits((unsigned char *)occlusion, pos, 0);
    }
    n++;
    pos++;
  }
  NuMemFreeFn(buffer, ".\\job_occlusion.cpp", 0x124);
}

// Tests the 8 corners of a box (item origin + cube corners * item extent)
// projected with m against the clip box and the per-entry rectangles in buf
// (0x60 each).
// FUNCTION: LEGOBATMAN 0x0073c1f0
unsigned char JobOccUnk0073c1f0(const float *item, const float *m, void *buf,
                                unsigned int count) {
  const float *a = item;
  const float *b = item + 4;
  JobOccVec vecs[8];
  Unk00404420 lo(2.0f, 2.0f, 2.0f, 1.0f);
  Unk00404420 hi(-2.0f, -2.0f, -2.0f, 1.0f);
  for (unsigned int i = 0; i < 8; i++) {
    vecs[i].Set(((JobOccVecHolder *)&g_jobOccCube[i])->Mul(b).v);
    vecs[i].Add(a);
    vecs[i].v[3] = 1.0f;
    JobOccProject(&vecs[i], m);
    ((VecMinView *)&lo)->Min((VecMinView *)&vecs[i]);
    ((VecMinView *)&hi)->Max((VecMinView *)&vecs[i]);
  }
  if (JobOccBoxOutsideClip(&lo.f0, &hi.f0)) {
    return 1;
  }
  for (unsigned int j = 0; j < count; j++) {
    JobOccVecB *box = (JobOccVecB *)buf + j * 6;
    const float *r0 = (const float *)box + 0x10;
    const float *r1 = (const float *)box + 0x14;
    if (!JobOccUnk0073c590(&lo.f0, &hi.f0, r0, r1)) {
      continue;
    }
    int all = 1;
    for (unsigned int k = 0; k < 8; k++) {
      if (!JobOccPointInQuad(vecs[k].v, box)) {
        all = 0;
        break;
      }
    }
    if (all == 0) {
      continue;
    }
    return 1;
  }
  return 0;
}

// Empty functions at the end of the TU's address neighbourhood.
#pragma inline_depth()
#pragma optimize("", on)
// FUNCTION: LEGOBATMAN 0x0073c8fa
void Unk_0073c8fa() {}

// FUNCTION: LEGOBATMAN 0x007958e0
void Unk_007958e0() {}

// FUNCTION: LEGOBATMAN 0x007958f0
void Unk_007958f0() {}

// GLOBAL: LEGOBATMAN 0x02a11970
extern int g_jobOccCubeInitialised;

// GLOBAL: LEGOBATMAN 0x02a11970
int g_jobOccCubeInitialised = 0;
