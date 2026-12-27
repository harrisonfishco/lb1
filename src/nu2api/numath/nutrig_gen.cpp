// nu2api/numath/nutrig_gen.cpp: functions ahead of the nutrig_gen.cpp
// __FILE__ anchor (0x0068fed0).

#include "../nu2api_types.h"
#include "../nucore/common.h"
#include "./nutrig_unk.h"
#include <float.h>
#include <math.h>

// GLOBAL: LEGOBATMAN 0x00969738
u16 ang[513] = {
    0,    20,   41,   61,   81,   102,  122,  143,  163,  183,  204,  224,
    244,  265,  285,  305,  326,  346,  367,  387,  407,  428,  448,  468,
    489,  509,  529,  550,  570,  590,  610,  631,  651,  671,  692,  712,
    732,  752,  773,  793,  813,  833,  854,  874,  894,  914,  935,  955,
    975,  995,  1015, 1036, 1056, 1076, 1096, 1116, 1136, 1156, 1177, 1197,
    1217, 1237, 1257, 1277, 1297, 1317, 1337, 1357, 1377, 1397, 1417, 1437,
    1457, 1477, 1497, 1517, 1537, 1557, 1577, 1597, 1617, 1637, 1656, 1676,
    1696, 1716, 1736, 1756, 1775, 1795, 1815, 1835, 1854, 1874, 1894, 1914,
    1933, 1953, 1973, 1992, 2012, 2031, 2051, 2071, 2090, 2110, 2129, 2149,
    2168, 2188, 2207, 2227, 2246, 2266, 2285, 2305, 2324, 2343, 2363, 2382,
    2401, 2421, 2440, 2459, 2478, 2498, 2517, 2536, 2555, 2574, 2594, 2613,
    2632, 2651, 2670, 2689, 2708, 2727, 2746, 2765, 2784, 2803, 2822, 2841,
    2860, 2879, 2897, 2916, 2935, 2954, 2973, 2991, 3010, 3029, 3047, 3066,
    3085, 3103, 3122, 3141, 3159, 3178, 3196, 3215, 3233, 3252, 3270, 3289,
    3307, 3325, 3344, 3362, 3380, 3399, 3417, 3435, 3453, 3472, 3490, 3508,
    3526, 3544, 3562, 3580, 3599, 3617, 3635, 3653, 3670, 3688, 3706, 3724,
    3742, 3760, 3778, 3796, 3813, 3831, 3849, 3867, 3884, 3902, 3920, 3937,
    3955, 3972, 3990, 4007, 4025, 4042, 4060, 4077, 4095, 4112, 4129, 4147,
    4164, 4181, 4199, 4216, 4233, 4250, 4267, 4284, 4302, 4319, 4336, 4353,
    4370, 4387, 4404, 4421, 4438, 4454, 4471, 4488, 4505, 4522, 4539, 4555,
    4572, 4589, 4605, 4622, 4639, 4655, 4672, 4688, 4705, 4721, 4738, 4754,
    4771, 4787, 4803, 4820, 4836, 4852, 4869, 4885, 4901, 4917, 4933, 4949,
    4966, 4982, 4998, 5014, 5030, 5046, 5062, 5078, 5094, 5109, 5125, 5141,
    5157, 5173, 5188, 5204, 5220, 5235, 5251, 5267, 5282, 5298, 5313, 5329,
    5344, 5360, 5375, 5391, 5406, 5421, 5437, 5452, 5467, 5483, 5498, 5513,
    5528, 5543, 5559, 5574, 5589, 5604, 5619, 5634, 5649, 5664, 5679, 5694,
    5708, 5723, 5738, 5753, 5768, 5782, 5797, 5812, 5826, 5841, 5856, 5870,
    5885, 5899, 5914, 5928, 5943, 5957, 5972, 5986, 6000, 6015, 6029, 6043,
    6058, 6072, 6086, 6100, 6114, 6128, 6142, 6157, 6171, 6185, 6199, 6213,
    6227, 6240, 6254, 6268, 6282, 6296, 6310, 6323, 6337, 6351, 6365, 6378,
    6392, 6406, 6419, 6433, 6446, 6460, 6473, 6487, 6500, 6514, 6527, 6540,
    6554, 6567, 6580, 6594, 6607, 6620, 6633, 6646, 6660, 6673, 6686, 6699,
    6712, 6725, 6738, 6751, 6764, 6777, 6790, 6803, 6815, 6828, 6841, 6854,
    6867, 6879, 6892, 6905, 6917, 6930, 6943, 6955, 6968, 6980, 6993, 7005,
    7018, 7030, 7043, 7055, 7068, 7080, 7092, 7105, 7117, 7129, 7141, 7154,
    7166, 7178, 7190, 7202, 7214, 7226, 7238, 7250, 7262, 7274, 7286, 7298,
    7310, 7322, 7334, 7346, 7358, 7369, 7381, 7393, 7405, 7416, 7428, 7440,
    7451, 7463, 7475, 7486, 7498, 7509, 7521, 7532, 7544, 7555, 7566, 7578,
    7589, 7601, 7612, 7623, 7635, 7646, 7657, 7668, 7679, 7691, 7702, 7713,
    7724, 7735, 7746, 7757, 7768, 7779, 7790, 7801, 7812, 7823, 7834, 7845,
    7856, 7866, 7877, 7888, 7899, 7910, 7920, 7931, 7942, 7952, 7963, 7974,
    7984, 7995, 8005, 8016, 8026, 8037, 8047, 8058, 8068, 8079, 8089, 8100,
    8110, 8120, 8131, 8141, 8151, 8161, 8172, 8182, 8192};
// GLOBAL: LEGOBATMAN 0x00969be0
int NuPowFirstTime = 1;
// GLOBAL: LEGOBATMAN 0x00969be4
static int NuLog10FirstTime = 1;
// GLOBAL: LEGOBATMAN 0x00969be8
static int NuExp10FirstTime = 1;
// GLOBAL: LEGOBATMAN 0x00ad3bdc
int NuPowHead = 0;
// GLOBAL: LEGOBATMAN 0x00ad3be0
static f32 *NuLog10Table = 0;
// GLOBAL: LEGOBATMAN 0x00ad3be4
static f32 *NuExp10Table = 0;

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0068f4c0
static f32 NuSinApprox(i32 angle);

// LUT helpers (static in saga nutrig.cpp); their own bodies are not matched
// yet.
u16 NuAngAtanQuadrant(f32 dx, f32 dy);
u16 fxyda(f32 dx, f32 dy);

static f32 NuSinApprox3(i32 angle) {
  f32 x;
  f64 x2;
  f64 x3;
  f64 x5;
  f64 x7;
  f64 term3;
  f64 term5;
  f64 term7;
  f64 term9;
  angle &= 0xffff;
  if (angle > 0xc000) {
    angle -= 0xc000;
  } else if (angle > 0x4000) {
    angle = 0xc000 - angle;
  } else {
    angle += 0x4000;
  }
  x = angle * 9.58738019107841e-05;
  x -= 1.5707963705062866;
  x2 = x * x;
  x3 = x * x2;
  x5 = x3 * x2;
  x7 = x5 * x2;
  term3 = x3 * -0.16666656732559204;
  term5 = x5 * 0.008333025500178337;
  term7 = -0.00019807413627859205 * x7;
  term9 = x7 * x2 * 2.601886990305502e-6;
  return x + term3 + term5 + term7 + term9;
}

// FUNCTION: LEGOBATMAN 0x0068f560
f32 Unk_0068f560(i32 angle) { return NuSinApprox(angle); }

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f570
extern "C" f32 NuCosApprox2(i32 angle) { return NuSinApprox3(angle + 0x4000); }

// FUNCTION: LEGOBATMAN 0x0068f590
static u16 NuAngAtanQuadrantI(u32 dx, u32 dy) {
  if (dx > dy) {
    return 0x4000 - ang[(dy << 9) / dx];
  }
  return ang[(dx << 9) / dy];
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f5c0
i32 NuAtani(i32 dx, i32 dy) {
  if (dx == 0) {
    return dy < 0 ? 0x8000 : 0;
  }
  if (dy == 0) {
    return dx < 0 ? 0xc000 : 0x4000;
  }
  if (dx < 0) {
    if (dy < 0) {
      return NuAngAtanQuadrantI(0U - (u32)dx, 0U - (u32)dy) + 0x8000;
    }
    return -NuAngAtanQuadrantI(0U - (u32)dx, (u32)dy);
  }
  if (dy < 0) {
    return 0x8000 - NuAngAtanQuadrantI((u32)dx, 0U - (u32)dy);
  }
  return NuAngAtanQuadrantI((u32)dx, (u32)dy);
}

// FUNCTION: LEGOBATMAN 0x0068f650
static f32 NuAngAtanQuadrantRadI(u32 dx, u32 dy) {
  if (dx > dy) {
    return (f32)((0x4000 - ang[(dy << 9) / dx]) * 9.58738019107841e-5);
  }
  return (f32)((u32)ang[(dx << 9) / dy] * 9.58738019107841e-5);
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f6b0
f32 NuAtanf(i32 dx, i32 dy) {
  if (dx == 0) {
    return dy < 0 ? 3.1415927f : 0.0f;
  }
  if (dy == 0) {
    return dx < 0 ? 4.712389f : 1.5707964f;
  }
  if (dx < 0) {
    if (dy < 0) {
      return (f32)(NuAngAtanQuadrantRadI(0U - (u32)dx, 0U - (u32)dy) +
                   3.1415927410125732);
    }
    return -NuAngAtanQuadrantRadI(0U - (u32)dx, (u32)dy);
  }
  if (dy < 0) {
    return (f32)(3.1415927410125732 -
                 NuAngAtanQuadrantRadI((u32)dx, 0U - (u32)dy));
  }
  return NuAngAtanQuadrantRadI((u32)dx, (u32)dy);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f760
u16 NuAngAtanQuadrant(f32 dx, f32 dy) {
  i32 index;
  if (dx > dy) {
    index = (i32)((dy * 512.0) / dx);
    return 0x4000 - ang[index];
  }
  index = (i32)((dx * 512.0) / dy);
  return ang[index];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068f7b0
u16 fxyda(f32 dx, f32 dy) {
  f32 fraction;
  i32 index;
  f32 result;

  if (dx > dy) {
    fraction = dy * 512.0f / dx;
    index = (i32)fraction;
    fraction -= index;
    result = (0x4000 - ang[index]) * (1.0f - fraction);
    result += (0x4000 - ang[index + 1]) * fraction;
    return (u16)result;
  }
  if (dx == dy) {
    return ang[512];
  }
  fraction = dx * 512.0f / dy;
  index = (i32)fraction;
  fraction -= index;
  result = ang[index] * (1.0f - fraction);
  result += ang[index + 1] * fraction;
  return (u16)result;
}

// FUNCTION: LEGOBATMAN 0x0068f8f0
// does not compile yet: C2375: 'NuAngAtanQuadrantInterpF' : redefinition;
// different linkage
#if 0
// from saga-pc nu2api/numath_includes.cpp
f32 NuAngAtanQuadrantInterpF(f32 dx, f32 dy) {
    f32 fraction;
    i32 index;
    f32 result;

    if (dx > dy) {
        fraction = dy * 512.0f / dx;
        index = (i32)fraction;
        fraction -= index;
        result = (0x4000 - ang[index]) * (1.0f - fraction);
        result += (0x4000 - ang[index + 1]) * fraction;
        return result;
    }
    if (dx == dy) {
        return (f32)ang[512];
    }
    fraction = dx * 512.0f / dy;
    index = (i32)fraction;
    fraction -= index;
    result = ang[index] * (1.0f - fraction);
    result += ang[index + 1] * fraction;
    return result;
}
#endif

// FUNCTION: LEGOBATMAN 0x0068fa00
i32 NuAtan2D(f32 dx, f32 dy) {
  if (dx == 0.0f)
    return dy < 0.0f ? 0x8000 : 0;
  if (dy == 0.0f)
    return dx < 0.0f ? 0xc000 : 0x4000;
  if (dx < 0.0f) {
    if (dy < 0.0f)
      return NuAngAtanQuadrant(-dx, -dy) + 0x8000;
    return -NuAngAtanQuadrant(-dx, dy);
  }
  if (dy < 0.0f)
    return 0x8000 - NuAngAtanQuadrant(dx, -dy);
  return NuAngAtanQuadrant(dx, dy);
}

// FUNCTION: LEGOBATMAN 0x0068fae0
extern "C" i32 NuAtan2DA(f32 dx, f32 dy) {
  if (dx == 0.0f)
    return dy < 0.0f ? 0x8000 : 0;
  if (dy == 0.0f)
    return dx < 0.0f ? 0xc000 : 0x4000;
  if (dx < 0.0f) {
    if (dy < 0.0f)
      return fxyda(-dx, -dy) + 0x8000;
    return -fxyda(-dx, dy);
  }
  if (dy < 0.0f)
    return 0x8000 - fxyda(dx, -dy);
  return fxyda(dx, dy);
}

static f32 NuAngAtanQuadrantInterpF(f32 dx, f32 dy) {
  f32 fraction;
  i32 index;
  f32 result;

  if (dx > dy) {
    fraction = dy * 512.0f / dx;
    index = (i32)fraction;
    fraction -= index;
    result = (0x4000 - ang[index]) * (1.0f - fraction);
    result += (0x4000 - ang[index + 1]) * fraction;
    return result;
  }
  if (dx == dy) {
    return (f32)ang[512];
  }
  fraction = dx * 512.0f / dy;
  index = (i32)fraction;
  fraction -= index;
  result = ang[index] * (1.0f - fraction);
  result += ang[index + 1] * fraction;
  return result;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fbc0
f32 NuAtan2DAF(f32 dx, f32 dy) {
  if (dx == 0.0f) {
    return dy < 0.0f ? 32768.0f : 0.0f;
  }
  if (dy == 0.0f) {
    return dx < 0.0f ? -16384.0f : 16384.0f;
  }
  if (dx < 0.0f) {
    if (dy < 0.0f) {
      return NuAngAtanQuadrantInterpF(-dx, -dy) - 32768.0f;
    }
    return -NuAngAtanQuadrantInterpF(-dx, dy);
  }
  if (dy < 0.0f) {
    return 32768.0f - NuAngAtanQuadrantInterpF(dx, -dy);
  }
  return NuAngAtanQuadrantInterpF(dx, dy);
}

typedef i32 NUANG;

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fcc0
NUANG NuAngAdd(NUANG a, NUANG b) {
  NUANG sum = (a + b) & 0xffff;
  // VC8 uses cmp 0x8000; jl for this normalization.
  if (sum >= 0x8000) {
    sum -= 0x10000;
  }
  return sum;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fce0
NUANG NuAngSub(NUANG a, NUANG b) {
  NUANG difference = (a - b) & 0xffff;
  if (difference >= 0x8000) {
    difference -= 0x10000;
  }
  return difference;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fd00
i32 NuPower2(i32 value) {
  i32 power;

  if (value >= 128) {
    power = 128;
  } else {
    power = 1;
  }
  while (power < value) {
    power += power;
  }
  return power;
}

// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x0068fd30
void NuAng2AltSol(NUANG *out_x, NUANG *out_y, NUANG *out_z, NUANG x, NUANG y,
                  NUANG z) {
  *out_x = x + 0x8000;
  *out_y = -0x8000 - y;
  *out_z = z + 0x8000;
}

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
// GLOBAL: LEGOBATMAN 0x00ad3ae0
extern f32 NuPowKeyX[32];
// GLOBAL: LEGOBATMAN 0x00ad39e0
extern f32 NuPowKeyY[32];
// GLOBAL: LEGOBATMAN 0x00ad3a60
extern f32 NuPowVal[32];

// FUNCTION: LEGOBATMAN 0x0068fd60
f32 NuPowCached(f32 base, f32 exponent) {
  i32 i;
  f32 result;
  if (base == 0.0f) {
    return 0.0f;
  }
  if (NuPowFirstTime != 0) {
    NuPowFirstTime = 0;
    for (i = 0; i < 32; ++i) {
      NuPowKeyX[i] = FLT_MAX;
    }
  }
  for (i = 0; i < 32; ++i) {
    if (NuPowKeyX[i] == base && NuPowKeyY[i] == exponent) {
      return NuPowVal[i];
    }
  }
  result = expf(exponent * logf(base));
  NuPowKeyX[NuPowHead] = base;
  NuPowKeyY[NuPowHead] = exponent;
  NuPowVal[NuPowHead] = result;
  NuPowHead = (NuPowHead + 1) & 31;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0068fed0
// from saga-pc nu2api/numath_includes.cpp
f32 NuLog10(f32 value) {
  f32 exponent;
  f32 counter;
  f32 position;
  f32 fraction;
  i32 index;
  if (NuLog10FirstTime) {
    NuLog10Table = static_cast<f32 *>(NuMemAllocFn(
        36000, SOURCE_DIR "\\nu2api\\numath\\nutrig_gen.cpp", 810));
    if (NuLog10Table == 0) {
      return 0.0f;
    }
    for (counter = 1000.0f; counter <= 9999.0f; counter += 1.0f) {
      f32 arg = (f32)(counter / 1000.0);
      NuLog10Table[(i32)counter - 1000] = (f32)log10((double)arg);
    }
    NuLog10FirstTime = 0;
  }
  if (value <= 0.0f) {
    return FLT_MAX;
  }
  exponent = 3.0f;
  if (value >= 10000.0f) {
    while (value > 10000.0f) {
      value *= 0.1f;
      exponent += 1.0f;
    }
  } else if (value < 1000.0f) {
    while (value < 1000.0f) {
      value *= 10.0f;
      exponent -= 1.0f;
    }
  }
  position = value - 1000.0f;
  index = (i32)position;
  fraction = position - index;
  if (index < 8999) {
    return NuLog10Table[index + 1] * fraction +
           NuLog10Table[index] * (1.0f - fraction) + exponent;
  }
  return NuLog10Table[index] + exponent;
}

// FUNCTION: LEGOBATMAN 0x006900c0
// from saga-pc nu2api/numath_includes.cpp
f32 NuExp10(f32 value) {
  f32 result;
  f32 counter;
  f32 position;
  f32 fraction;
  i32 exponent;
  i32 index;
  if (NuExp10FirstTime) {
    NuExp10Table = static_cast<f32 *>(NuMemAllocFn(
        40000, SOURCE_DIR "\\nu2api\\numath\\nutrig_gen.cpp", 871));
    if (NuExp10Table == 0) {
      return 0.0f;
    }
    for (counter = 0.0f; counter <= 9999.0f; counter += 1.0f) {
      f32 arg = (f32)(counter / 10000.0);
      NuExp10Table[(i32)counter] = (f32)pow(10.0, (double)arg);
    }
    NuExp10FirstTime = 0;
  }
  if (value == FLT_MAX) {
    return FLT_MAX;
  }
  exponent = (i32)value;
  value -= exponent;
  if (value < 0.0f) {
    --exponent;
    value += 1.0f;
  }
  position = (f32)(value * 10000.0);
  index = (i32)position;
  fraction = position - index;
  if (index < 9999) {
    result = NuExp10Table[index + 1] * fraction +
             NuExp10Table[index] * (1.0f - fraction);
  } else {
    result = NuExp10Table[index];
  }
  if (exponent > 0) {
    while (exponent > 0) {
      result *= 10.0f;
      --exponent;
    }
  } else if (exponent < 0) {
    while (exponent < 0) {
      result *= 0.1f;
      ++exponent;
    }
  }
  return result;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690350
i32 NuMiscNextPow2(i32 value) {
  i32 shift;
  for (shift = 0; (1 << shift) < value; shift++) {
  }
  return 1 << shift;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x00690380
extern "C" i32 NuMiscPow2Exp(i32 value) {
  i32 shift = 0;
  while (value > 1) {
    value >>= 1;
    ++shift;
  }
  return shift;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/numath_includes.cpp
// FUNCTION: LEGOBATMAN 0x006903a0
extern "C" i32 NuMiscNextPow2Exp(i32 value) {
  i32 shift = 0;
  while ((1 << shift) < value) {
    ++shift;
  }
  return shift;
}
