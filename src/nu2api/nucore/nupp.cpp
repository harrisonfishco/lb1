// Packed files ("PP20").

#include "common.h"

// One register of the 68000 routine this decoder was translated from, viewed at
// each operand size.
typedef union REG {
  i32 sl;
  u8 b;
  u16 h;
  u32 l;
  u8 *b_ptr;
  u16 *h_ptr;
  u32 *l_ptr;
} REG;

struct NUPPHEADER {
  unsigned int magic;
  unsigned int unpacked_size;
  unsigned int packed_size;
};

#define NUPP_SWAP32(value)                                                     \
  (((value) >> 24) | (((value) & 0x00ff0000) >> 8) |                           \
   (((value) & 0x0000ff00) << 8) | ((value) << 24))

// Shift the next control bit into `bit`; the marker bit refills the buffer from
// the next input byte.
#define NuPPGetBit(bits, bit, src)                                             \
  do {                                                                         \
    (bits)->l <<= 1;                                                           \
    (bit)->l = (bits)->l >> 8;                                                 \
    (bit)->l &= 1;                                                             \
    (bits)->l &= 0xff;                                                         \
    if ((bits)->l == 0) {                                                      \
      (bits)->l = *(src)->b_ptr;                                               \
      (src)->b_ptr++;                                                          \
      (bits)->l <<= 1;                                                         \
      (bits)->l += (bit)->l;                                                   \
      (bit)->l = (bits)->l >> 8;                                               \
      (bit)->l &= 1;                                                           \
    }                                                                          \
  } while (0)

// RNC method 2 decoder; the header is skipped since NuPPLoadBuffer already
// knows the sizes.
// FUNCTION: LEGOBATMAN 0x006d4c20
extern "C" void NuPPUnpack(void *source, void *destination) {
  REG temp;
  REG bit;
  REG second;
  i32 more_bits;
  i32 long_offset;
  REG bits;
  REG length;
  REG distance;
  REG count;
  REG copy;
  REG stack_top;
  REG src;
  REG dst;
  u8 stack[132];

  src.b_ptr = (u8 *)source + 0x12;
  // The packer's saved-byte stack holds the output size and an empty byte
  // count.
  stack_top.l = (u32)&stack[128];
  *stack_top.l_ptr = src.b_ptr[-0xe] << 24 | src.b_ptr[-0xd] << 16 |
                     src.b_ptr[-0xc] << 8 | src.b_ptr[-0xb];
  stack_top.l -= 2;
  *stack_top.h_ptr = 0;
  dst.b_ptr = (u8 *)destination;
  // Skip the lock and key flags at the head of the bit stream.
  bits.l = *src.b_ptr;
  src.b_ptr++;
  bits.l = bits.l * 2 + 1;
  bits.l <<= 1;
  for (;;) {
    // Literal bytes are the common case, so the empty-buffer test only follows
    // a set bit.
    for (;;) {
      bits.l <<= 1;
      bit.l = bits.l >> 8;
      bit.l &= 1;
      if (bit.l == 0) {
        temp.l = *src.b_ptr;
        src.b_ptr++;
        *dst.b_ptr = temp.b;
        dst.b_ptr++;
        bits.l <<= 1;
        bit.l = bits.l >> 8;
        bit.l &= 1;
      }
      if (bit.l != 0) {
        bits.l &= 0xff;
        if (bits.l != 0) {
          break;
        }
        bits.l = *src.b_ptr;
        src.b_ptr++;
        bits.l <<= 1;
        bits.l += bit.l;
        bit.l = bits.l >> 8;
        bit.l &= 1;
        if (bit.l != 0) {
          break;
        }
      }
      temp.l = *src.b_ptr;
      src.b_ptr++;
      *dst.b_ptr = temp.b;
      dst.b_ptr++;
    }
    length.l = 2;
    distance.l = 0;
    long_offset = 1;
    NuPPGetBit(&bits, &bit, &src);
    if (bit.l == 0) {
      NuPPGetBit(&bits, &bit, &src);
      length.l = length.l * 2 + bit.l;
      NuPPGetBit(&bits, &bit, &src);
      if (bit.l != 0) {
        length.l--;
        NuPPGetBit(&bits, &bit, &src);
        length.l = length.l * 2 + bit.l;
        temp.l = length.l - 9;
        if (temp.l == 0) {
          // Literal run of 12..72 bytes copied in groups of four.
          length.l = 3;
          do {
            NuPPGetBit(&bits, &bit, &src);
            distance.l = distance.l * 2 + bit.l;
            length.l--;
          } while (length.sl >= 0);
          distance.l += 2;
          do {
            temp.l = src.b_ptr[0];
            second.l = src.b_ptr[1];
            dst.b_ptr[0] = temp.b;
            dst.b_ptr[1] = second.b;
            temp.l = src.b_ptr[2];
            second.l = src.b_ptr[3];
            dst.b_ptr[2] = temp.b;
            dst.b_ptr[3] = second.b;
            src.b_ptr += 4;
            distance.l--;
            dst.b_ptr += 4;
          } while (distance.sl >= 0);
          continue;
        }
      }
    } else {
      NuPPGetBit(&bits, &bit, &src);
      if (bit.l == 0) {
        long_offset = 0;
      } else {
        length.l = 3;
        NuPPGetBit(&bits, &bit, &src);
        if (bit.l != 0) {
          length.l = *src.b_ptr;
          src.b_ptr++;
          if (length.l == 0) {
            NuPPGetBit(&bits, &bit, &src);
            if (bit.l != 0) {
              continue;
            }
            count.l = *stack_top.h_ptr;
            stack_top.l += 2;
            for (; count.l != 0; count.l--) {
              temp.l = *stack_top.h_ptr;
              stack_top.l += 2;
              *dst.b_ptr = temp.b;
              dst.b_ptr++;
            }
            return;
          }
          length.l += 8;
        }
      }
    }
    if (long_offset) {
      NuPPGetBit(&bits, &bit, &src);
    }
    if (long_offset && bit.l != 0) {
      NuPPGetBit(&bits, &bit, &src);
      distance.l = distance.l * 2 + bit.l;
      NuPPGetBit(&bits, &bit, &src);
      if (bit.l != 0) {
        NuPPGetBit(&bits, &bit, &src);
        distance.l = distance.l * 2 + bit.l;
        distance.l |= 4;
        NuPPGetBit(&bits, &bit, &src);
        if (bit.l != 0) {
          more_bits = 0;
        } else {
          more_bits = 1;
        }
      } else if (distance.l != 0) {
        more_bits = 0;
      } else {
        distance.l = 1;
        more_bits = 1;
      }
      if (more_bits) {
        NuPPGetBit(&bits, &bit, &src);
        distance.l = distance.l * 2 + bit.l;
      }
      temp.l = distance.l << 8;
      temp.l &= 0xff00;
      distance.l >>= 8;
      distance.l |= temp.l;
    }
    temp.l = distance.l & 0xff00;
    distance.l = *src.b_ptr;
    src.b_ptr++;
    distance.l |= temp.l;
    copy.l = dst.l - distance.l;
    copy.l--;
    bit.l = length.l & 1;
    length.l >>= 1;
    if (bit.l != 0) {
      temp.l = *copy.b_ptr;
      copy.b_ptr++;
      *dst.b_ptr = temp.b;
      dst.b_ptr++;
    }
    length.l--;
    if (distance.l != 0) {
      do {
        temp.l = copy.b_ptr[0];
        second.l = copy.b_ptr[1];
        dst.b_ptr[1] = second.b;
        dst.b_ptr[0] = temp.b;
        copy.b_ptr += 2;
        length.l--;
        dst.b_ptr += 2;
      } while (length.sl >= 0);
    }
    if (distance.l == 0) {
      // A zero offset repeats the previous byte.
      second.l = *copy.b_ptr;
      distance.l &= 0xff00;
      do {
        temp.l = second.l;
        temp.l |= distance.l;
        dst.b_ptr[0] = temp.b;
        length.l--;
        dst.b_ptr[1] = temp.b;
        dst.b_ptr += 2;
      } while (length.sl >= 0);
    }
  }
}

f32 NuTimeGetFrameTime(void);

// Relocates a memory file's self-relative pointer table in place and returns
// its data (Mac name unknown).
// FUNCTION: LEGOBATMAN 0x006db2d0
void *NuMemFileUnk006db2d0(int file) {
  char *p;
  void *data;
  int n;
  int *slot;
  int i;

  if (0) {
    // Its place says it calls a later function; which one isn't known.
    NuTimeGetFrameTime();
  }
  p = (char *)NuMemFileAddr(file);
  data = p + 4;
  p += *(int *)p;
  n = *(int *)p;
  p += 4;
  for (i = 0; i < n; i++) {
    slot = (int *)(p + *(int *)p);
    if (*slot != 0)
      *slot += (int)slot;
    p += 4;
  }
  return data;
}

// FUNCTION: LEGOBATMAN 0x006dfd20
extern "C" int NuPPGetSize(int file) {
  int size;
  int original_position;
  NUPPHEADER header;
  original_position = (int)NuFileSeek(file, 0, 1);
  NuFileSeek(file, 0, 0);
  NuFileRead(file, &header, sizeof(header));
  if (header.magic == 0x02434e52) {
    header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
    header.packed_size = NUPP_SWAP32(header.packed_size) + 6;
    size = header.unpacked_size;
  } else {
    size = (int)NuFileOpenSize(file);
  }
  NuFileSeek(file, original_position, 0);
  return size;
}

// FUNCTION: LEGOBATMAN 0x006dfde0
int NuPPLoadBuffer(int file, void *buf, int buf_size) {
  int size;
  int loaded;
  unsigned char *source;
  NUPPHEADER header;
  do {
    while (NuFileSeek(file, 0, 0) < 0) {
      Unk_006d24d0();
    }
    loaded = NuFileRead(file, &header, sizeof(header));
    if (loaded < 0) {
      Unk_006d24d0();
    }
  } while (loaded < 0);
  if (header.magic == 0x02434e52) {
    header.unpacked_size = NUPP_SWAP32(header.unpacked_size);
    header.packed_size = NUPP_SWAP32(header.packed_size) + 18;
    source = (unsigned char *)buf;
    source += header.unpacked_size + 256;
    source -= header.packed_size;
    do {
      Unk_006d24d0();
      while (NuFileSeek(file, 4, 0) < 0) {
        Unk_006d24d0();
      }
      Unk_006d24d0();
      loaded = NuFileRead(file, source, header.packed_size - 4);
      if (loaded < 0) {
        Unk_006d24d0(loaded);
      }
    } while (loaded < 0);
    NuPPUnpack(source - 4, buf);
    Unk_006d24d0(header.packed_size, header.unpacked_size, 0);
    size = header.unpacked_size;
  } else {
    size = (int)NuFileOpenSize(file);
    if (size > buf_size) {
      Unk006d24b0(buf_size, size);
    }
    do {
      while (NuFileSeek(file, 0, 0) < 0) {
        Unk_006d24d0();
      }
      loaded = NuFileRead(file, buf, size);
      if (loaded < 0) {
        Unk_006d24d0();
      }
    } while (loaded < 0);
  }
  return size;
}
