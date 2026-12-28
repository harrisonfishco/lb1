// batman/job_occlusion.cpp (anchors 0x0073bbc0 and 0x0073c770).
// This TU is unoptimized in the original (frame pointers, spilled locals).
#include "../nu2api/nucore/common.h"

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

#include "../nu2api/numath/nuvecclass_unk.h"

// The header's inlines, which this unoptimised file keeps out of line.
// FUNCTION: LEGOBATMAN 0x0073bd30
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x0073bd60
static void NuVecMinInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0073bd80
static void NuVecMaxInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0073bda0
static void NuVec4MulInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0073bdf0
static void NuVec4Copy(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x0073be30
static void NuVecAddInline(f32 *out, f32 *a, f32 *b);
// FUNCTION: LEGOBATMAN 0x0073be70
static void NuVec4MtxTransformInline(f32 *out, f32 *v, f32 *m);
// FUNCTION: LEGOBATMAN 0x0073bf40
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s);
// FUNCTION: LEGOBATMAN 0x0073bf70
static void NuVecSubInline(f32 *out, f32 *a, f32 *b);

// GLOBAL: LEGOBATMAN 0x02a11970
extern int g_jobOccCubeInitialised;

// GLOBAL: LEGOBATMAN 0x02a11a10
VuVec g_jobOccCube[8];

void JobOccInitCube();

// FUNCTION: LEGOBATMAN 0x0073bfb0
void JobOccInitCube() {
  if (g_jobOccCubeInitialised == 0) {
    g_jobOccCube[0].Set(1.0f, 1.0f, 1.0f, 1.0f);
    g_jobOccCube[1].Set(1.0f, 1.0f, -1.0f, 1.0f);
    g_jobOccCube[2].Set(-1.0f, 1.0f, -1.0f, 1.0f);
    g_jobOccCube[3].Set(-1.0f, 1.0f, 1.0f, 1.0f);
    g_jobOccCube[4].Set(-1.0f, -1.0f, 1.0f, 1.0f);
    g_jobOccCube[5].Set(-1.0f, -1.0f, -1.0f, 1.0f);
    g_jobOccCube[6].Set(1.0f, -1.0f, -1.0f, 1.0f);
    g_jobOccCube[7].Set(1.0f, -1.0f, 1.0f, 1.0f);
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

// SYNTHETIC: LEGOBATMAN 0x0073c4b0 VuVec::Mul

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

// FUNCTION: LEGOBATMAN 0x0073c610
void JobOccProject(VuVec *vec, const float *m) {
  VuVec t;
  NuVec4MtxTransformInline(&t.x, &vec->x, (f32 *)m);
  *vec = t;
  *vec *= 1.0f / vec->w;
}

// Unreferenced axis vectors and identity matrix from a header's statics.
// GLOBAL: LEGOBATMAN 0x02a11a00
VuVec g_unk02a11a00(1.0f, 0.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119f0
VuVec g_unk02a119f0(0.0f, 1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11980
VuVec g_unk02a11980(0.0f, 0.0f, 1.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11a90
VuVec g_unk02a11a90(0.0f, 1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119a0
VuVec g_unk02a119a0(0.0f, -1.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a11990
VuVec g_unk02a11990(0.0f, 0.0f, 0.0f, 1.0f);
// GLOBAL: LEGOBATMAN 0x02a119b0
VuMtx g_unk02a119b0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                    1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

// Counts edges of a 4-vertex polygon crossed by the horizontal ray from p;
// 0 as soon as two are hit.
// FUNCTION: LEGOBATMAN 0x0073c680
unsigned char JobOccPointInQuad(const float *p, VuVec *quad) {
  unsigned int count = 0;
  unsigned int i;
  for (i = 0; i < 4; i++) {
    VuVec *a = &quad[i];
    VuVec *b = &quad[(i + 1) % 4];
    VuVec d = *b - *a;
    float t = (p[1] - a->y) / d.y;
    float x = t * d.x + a->x;
    if (t > 0.0 && t < 1.0 && x > p[0])
      count++;
    if (count == 2)
      return 0;
  }
  return (unsigned char)count;
}

extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);
struct JobOccSrc {
  const VuVec *verts; // 0x0, 4 clip-space points per item
  int unk4;
  unsigned int *countPtr; // 0x8
};

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

// Projects each item's 4 points, builds a min/max pair per item and drops
// the items whose box is outside clip space; returns the number kept.
// FUNCTION: LEGOBATMAN 0x0073c770
int JobOccUnk0073c770(VuVec **out, JobOccSrc *src, const float *m) {
  // The local names and their declaration order give the /Od stack slots.
  VuVec *numP; // corner being projected
  unsigned int j;
  int outs; // first output of this item
  VuVec *max;
  VuVec *loPtr;
  unsigned int box;
  const VuVec *source;
  unsigned int item; // number of items
  int culled;
  item = *src->countPtr;
  source = src->verts;
  culled = 0;
  *out = (VuVec *)NuMemAllocFn(item * 6 * 16, ".\\job_occlusion.cpp", 0xcf);
  for (box = 0; box < item; box++) {
    outs = (box - culled) * 6;
    loPtr = &(*out)[outs + 4];
    max = &(*out)[outs + 5];
    loPtr->Set(2.0f, 2.0f, 2.0f, 1.0f);
    max->Set(-2.0f, -2.0f, -2.0f, 1.0f);
    for (j = 0; j < 4; j++) {
      (*out)[outs + j] = source[j + box * 4];
      numP = &(*out)[outs + j];
      JobOccProject(numP, m);
      loPtr->Min(*numP);
      max->Max(*numP);
    }
    if (JobOccBoxOutsideClip(&loPtr->x, &max->x)) {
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
  VuVec *pBox;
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
  keptData = (void *)JobOccUnk0073c770((VuVec **)&buffer, (JobOccSrc *)source,
                                       (const float *)countBuf);
  n = 0;
  pos = 0;
  numEntries = boxInfo->bits >> 5;
  pBox = (VuVec *)boxInfo->items;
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
  VuVec vecs[8];
  VuVec lo(2.0f, 2.0f, 2.0f, 1.0f);
  VuVec hi(-2.0f, -2.0f, -2.0f, 1.0f);
  for (unsigned int i = 0; i < 8; i++) {
    vecs[i] = g_jobOccCube[i].Mul(b);
    vecs[i] += *(VuVec *)a;
    vecs[i].w = 1.0f;
    JobOccProject(&vecs[i], m);
    lo.Min(vecs[i]);
    hi.Max(vecs[i]);
  }
  if (JobOccBoxOutsideClip(&lo.x, &hi.x)) {
    return 1;
  }
  for (unsigned int j = 0; j < count; j++) {
    VuVec *box = (VuVec *)buf + j * 6;
    const float *r0 = (const float *)box + 0x10;
    const float *r1 = (const float *)box + 0x14;
    if (!JobOccUnk0073c590(&lo.x, &hi.x, r0, r1)) {
      continue;
    }
    int all = 1;
    for (unsigned int k = 0; k < 8; k++) {
      if (!JobOccPointInQuad(&vecs[k].x, box)) {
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
