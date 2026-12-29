// Files on disk, in memory and in .dat archives; packs of files; file name
// extensions (saga nu2api/nufile/nufile.c).

#include "../nufile/nupsfile.h"
#include "common.h"
#include "nufile.h"
#include "numem.h"
#include "nustring.h"
#include "nuthread.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// GLOBAL: LEGOBATMAN 0x00ad7640
int file_criticalsection = 0;

// GLOBAL: LEGOBATMAN 0x00ad7648
extern "C" char read_buffer[0x8000] = {0};

// GLOBAL: LEGOBATMAN 0x00ae434c
extern "C" int decode_buffer_pos = 0;

// Both buffers end where the next global starts.
// GLOBAL: LEGOBATMAN 0x00ae4558
extern "C" char decode_buffer[0x8000] = {0};

// GLOBAL: LEGOBATMAN 0x00af3188
static int n = 0;

// GLOBAL: LEGOBATMAN 0x00af318c
int numdevices = 0;

// GLOBAL: LEGOBATMAN 0x00af41b8
static unsigned char *len = 0;

struct nudathdr_s;

// ids 1..0x3ff: saga's FILEINFO (file_info[id - 1])
struct FILEBUFINFO;

typedef struct fileinfo_s {
  int handle;              // 0x00
  __int64 pos;             // 0x08, read position
  __int64 file_pos;        // 0x10
  __int64 file_len;        // 0x18
  __int64 buf_start;       // 0x20
  int buf_len;             // 0x28
  int use_buf;             // 0x2c
  int unused;              // 0x30
  int i34;                 // 0x34
  int mode;                // 0x38
  struct FILEBUFINFO *buf; // 0x3c
} FILEINFO;

struct FILEBUFINFO {
  FILEINFO *file_info;
  int time;
  char data[0x400];
};

// ids 0x400..0x7ff
struct NuFileUnk0afa0a8 {
  int start;
  int end;
  int i8;
  int ic;
  int i10;
};

// ids 0x800..0xfff
struct NuFileUnk0ae3f80 {
  int *p0;
  int i4;
  __int64 i8;
  __int64 i10;
  int i18;
  int i1c;
  int i20;
  volatile int i24; // is_used
  int i28;
  unsigned char pad[0x30 - 0x2c];
};

// ids 0x2000..
struct NuFileUnk0b00878 {
  int i0;
  int i4;
  int i8;
  int ic;
};

// GLOBAL: LEGOBATMAN 0x00ae3740
FILEINFO file_info[0x21] = {0};

// GLOBAL: LEGOBATMAN 0x00afa0a8
struct numemfile_s {
  char *buffer;
  char *end;
  char *ptr;
  i32 mode;
  i32 used;
};

extern numemfile_s memfiles[20];

// GLOBAL: LEGOBATMAN 0x00ae3f80
NuFileUnk0ae3f80 g_nuFileUnk0ae3f80[20] = {0};

// GLOBAL: LEGOBATMAN 0x00b00878
NuFileUnk0b00878 g_nuFileUnk0b00878[256] = {0};

// GLOBAL: LEGOBATMAN 0x00b038a4
int g_nuFileUnk0b038a4 = 0;

struct NUFILEDEVICE {
  int id;      // 0x0
  int unit_id; // 0x4
  int f08;
  int f0c;
  char separator; // 0x10
  unsigned char pad11[3];
  int f14;
  int f18;
  int f1c;
  int f20;
  unsigned char pad24[0x34 - 0x24];
  char name[16];      // 0x34
  int match_len;      // 0x44
  int name_len;       // 0x48
  char root[0x20];    // 0x4c
  char desc[0x40];    // 0x6c
  char app_dir[0x80]; // 0xac (saga cur_dir)
  char sys_dir[0x80]; // 0x12c
  char dll_dir[0x80]; // 0x1ac
  int (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                        int size);             // 0x22c
  int (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};

struct NuFileDevice_s;

// GLOBAL: LEGOBATMAN 0x0099f288
extern NuFileDevice_s *g_unk0099f288;

// GLOBAL: LEGOBATMAN 0x00af6528
NUFILEDEVICE devices[16] = {0};

// GLOBAL: LEGOBATMAN 0x00af41c0
NUFILEDEVICE enum_devices[16] = {0};

// GLOBAL: LEGOBATMAN 0x00b00850
int enum_numdevices = 0;

extern int nufile_lasterror;

// GLOBAL: LEGOBATMAN 0x0099f280
extern char *iop_image_name;

u8 NuToLower(u8 c);
__int64 NuDatFilePos(int file);
void NuDatFileClose(int file);
// File extension table (saga nu2api/nufile/nufile.cpp, PC order).
typedef struct fileextinfo_s {
  char extension[13];
  char type;
  char platform;
  char len;
} FILEEXTINFO;

// GLOBAL: LEGOBATMAN 0x00ad7630
extern "C" int num_extensions;

// GLOBAL: LEGOBATMAN 0x0099f270
int g_unk0099f270 = -1;

bool IsUnk0094c0bbSet(void);

struct NUDATOPENFILEINFO {
  int dat_file; // 0x0
  int info_idx; // 0x4
  __int64 pos;  // 0x8
};

void NuPSFileInitDevices(int device_id, int reboot_iop, int eject);

// GLOBAL: LEGOBATMAN 0x00ad7638
static volatile __int64 unpack_file_pos = {0};

// NuFileInitAddress's address tables (saga nufile_plain.cpp); 0x006d37a0
// frees them.
struct NuFileAddress;

struct NuFileAddress {
  void *address;
  __int64 position;
};

struct nufile_info_s {
  unsigned char pad0[0x10];
  char second; // 0x10
  char minute; // 0x11
  char hour;   // 0x12
  char day;    // 0x13
  char month;  // 0x14
  char pad15;
  short year; // 0x16
};

// GLOBAL: LEGOBATMAN 0x00b0389c
int NuFile_SwapEndianOnWrite = 0;

// GLOBAL: LEGOBATMAN 0x00aecb84
static int decode_buffer_left = 0;

// GLOBAL: LEGOBATMAN 0x00aecb88
static FILEEXTINFO extensions[0x60] = {0};

struct NUDATHDR;

struct NUDATFILEINFO {
  int i0;
  int i4;
  int len; // 0x8
  int ic;
};

struct NUDFNODE {
  short child_idx;   // 0x0
  short sibling_idx; // 0x2
  char *name;        // 0x4
};

struct NUDATHDR {
  int version;
  int file_count;
  NUDATFILEINFO *file_info;        // 0x8
  int tree_node_count;             // 0xc
  NUDFNODE *file_tree;             // 0x10
  int leaf_names_len;              // 0x14
  char *leaf_names;                // 0x18
  unsigned int *hash_idxs;         // 0x1c
  int hash_count;                  // 0x20
  int hashes_len;                  // 0x24
  char *hashes;                    // 0x28
  NUDATOPENFILEINFO open_files[8]; // 0x30
  short unknown;                   // 0xb0
  short mode;                      // 0xb2
  int unknown2;                    // 0xb4
  int unknown3;                    // 0xb8
  char *name;                      // 0xbc
};

// GLOBAL: LEGOBATMAN 0x00b0388c
int nufile_buffering_enabled = 0;

// GLOBAL: LEGOBATMAN 0x00b03880
int DontDoFileUpperCaseHack = 0;

// GLOBAL: LEGOBATMAN 0x00b03898
int datsys_offset = 0;

// GLOBAL: LEGOBATMAN 0x0099f284
int nufile_lsn_allowed = 1;

struct NuFileReadBlock {
  int tag;
  int size;
  __int64 position;
};

// GLOBAL: LEGOBATMAN 0x00aed188
static NuFileReadBlock nufile_blkinfo[1024] = {0};

// GLOBAL: LEGOBATMAN 0x00af3190
static FILEBUFINFO file_buff[4] = {0};

// GLOBAL: LEGOBATMAN 0x0099f274
static int blkcnt = 1;

struct NuFileWriteBlock {
  int tag;
  int size_sign;
  __int64 position;
};

// GLOBAL: LEGOBATMAN 0x0099f278
static int wblkcnt = 1;

// GLOBAL: LEGOBATMAN 0x0099f27c
static int iff_padsize = 16;

int NuFileExists(char *name);

typedef struct nufilepakhdr_s {
  u32 type;
  u32 item_count;
  u32 file_size;
  u32 checksum;
  u32 flags;
  u32 decrypted_checksum;
} NUFILEPAKHDR;

typedef struct nufilepakitemattr_s {
  u32 required : 1;
  u32 removed : 1;
} NUFILEPAKITEMATTR;

typedef struct nufilepakitem_s {
  i32 name_offset;
  i32 data_offset;
  i32 size;
  i32 alignment;
  NUFILEPAKITEMATTR attr;
  void *pre_move_fn;
  void *post_move_fn;
} NUFILEPAKITEM;

// GLOBAL: LEGOBATMAN 0x00b03890
int nufile_try_packed = 0;

struct nudev_s;

int DEV_FormatName(nudev_s *device, char *formatted_name, char *path,
                   int buf_size);

int DEVHOST_Interrogate(nudev_s *dev);

// GLOBAL: LEGOBATMAN 0x0099f4a0
extern NUFILEDEVICE g_unk0099f4a0;

// GLOBAL: LEGOBATMAN 0x0099f280
char *iop_image_name = "ioprp300.img";

// GLOBAL: LEGOBATMAN 0x0099f288
NuFileDevice_s *g_unk0099f288 = (NuFileDevice_s *)&g_unk0099f4a0;

// GLOBAL: LEGOBATMAN 0x0099f4a0
NUFILEDEVICE g_unk0099f4a0 = {
    0,
    0,
    0xe,
    0,
    '\\',
    {0},
    0x400,
    -1,
    -1,
    -1,
    {0},
    "",
    4,
    6,
    "",
    "Host pc filesystem",
    "",
    "",
    "",
    (int (*)(NUFILEDEVICE *, char *, char *, int))DEV_FormatName,
    (int (*)(NUFILEDEVICE *))DEVHOST_Interrogate};

// GLOBAL: LEGOBATMAN 0x00af886c
static volatile int read_buffer_size = 0;

// GLOBAL: LEGOBATMAN 0x00af90b4
static volatile NUDATOPENFILEINFO *unpack_file_odi = 0;

// GLOBAL: LEGOBATMAN 0x00afa0a8
numemfile_s memfiles[20] = {0};

// GLOBAL: LEGOBATMAN 0x00afa23c
static volatile int read_buffer_decoded_size = 0;

// GLOBAL: LEGOBATMAN 0x00afc850
static NuFileWriteBlock nufile_wblkinfo[1024] = {0};

// GLOBAL: LEGOBATMAN 0x00b00854
static volatile NuFileUnk0ae3f80 *unpack_file_info = 0;

// GLOBAL: LEGOBATMAN 0x00b0085c
static int pos_count = 0;

// GLOBAL: LEGOBATMAN 0x00b03878
static int ref_count = 0;

// GLOBAL: LEGOBATMAN 0x00b03884
static NUDATHDR *curr_dat = 0;

// GLOBAL: LEGOBATMAN 0x00b03888
static int file_time_count = 0;

// GLOBAL: LEGOBATMAN 0x00b038a0
int nufile_lasterror = 0;

// GLOBAL: LEGOBATMAN 0x00b038a8
static int MAX_FILE_ADDRESS = 0;

// GLOBAL: LEGOBATMAN 0x00b038ac
static NuFileAddress *addr_ref = 0;

// GLOBAL: LEGOBATMAN 0x00b038b0
static NuFileAddress *addr_pos = 0;

// GLOBAL: LEGOBATMAN 0x00b038b4
static i32 fpk_err = 0;

void NuFileUnk006d9400(int id);
int NuDatFileFindTree(NUDATHDR *header, char *name);
int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode);
__int64 NuFileSeek(int file, __int64 offset, int whence);
int Unk006d2fe0(int file, int offset, int whence);
int Unk006d3060(int file);
int NuFileStatus(int file);
int NuFileWrite(int file, void *data, int size);
int NuFileWriteInt(int file, int value);
__int64 NuDatCalcPos(NUDATHDR *header, int index);
__int64 NuDatFileSeek(int file, __int64 offset, int whence);
int NuDatFileGetFreeInfo(void);
int NuDatFileGetFreeHandleIX(NUDATHDR *hdr, int info_idx);
static int OpenDatFileBase(NUDATHDR *hdr, int file_idx);
int NuDatFileFindHash(NUDATHDR *header, char *name);
extern "C" void NuFileExtInit(void);
i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf);
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size);
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name);
int NuFileRead(int file, void *buf, int size);
int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size);
int NuDatFileRead(int file, void *buf, int size);
void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                             i32 alignment, unsigned char *key, u32 key_len,
                             i32 pre_pad);
int NuPPLoadBuffer(int file, void *buf, int buf_size);
int ExplodeBufferNoHeader(char *in_buf, char *out_buf, int compressed_size,
                          int orig_size);
int ExplodeBufferSize(char *buf);
int ExplodeCompressedSize(char *buf);
void NuStrCat(char *dst, const char *src);
int NuStrCpy(char *dst, const char *src);
char *NuStrRChr(char *s, char c);
int NuStrICmp(const char *a, const char *b);
int NuStrNICmp(const char *a, const char *b, int n);
int NuStrLen(const char *s);
char *NuStrStr(char *haystack, const char *needle);
int NuStrCmp(const char *a, const char *b);

// FUNCTION: LEGOBATMAN 0x006d2ab0
static void NuDatFileDecodeInit(void) {
  unpack_file_info = 0;
  unpack_file_odi = 0;
  unpack_file_pos = -1;
}

// FUNCTION: LEGOBATMAN 0x006d2ad0
void Unk_006d2ad0(void) {}

// FUNCTION: LEGOBATMAN 0x006d2ae0
static void NuDatFileDecodeNewFile(NuFileUnk0ae3f80 *file,
                                   NUDATOPENFILEINFO *open_file) {
  unpack_file_info = file;
  unpack_file_odi = open_file;
  unpack_file_pos = file->i8;
  decode_buffer_left = 0;
}

// FUNCTION: LEGOBATMAN 0x006d2b10
static void NuFileEndianSwap16(void *value) {
  unsigned char *value_ptr;
  unsigned short swapped;
  unsigned char *swap_ptr;

  value_ptr = (unsigned char *)value;
  swap_ptr = (unsigned char *)&swapped;
  swap_ptr[0] = value_ptr[1];
  swap_ptr[1] = value_ptr[0];
  *((unsigned short *)value) = swapped;
}

// FUNCTION: LEGOBATMAN 0x006d2b30
static void NuFileEndianSwap32(void *value) {
  unsigned char *value_ptr;
  unsigned int swapped;
  unsigned char *swap_ptr;

  value_ptr = (unsigned char *)value;
  swap_ptr = (unsigned char *)&swapped;
  swap_ptr[0] = value_ptr[3];
  swap_ptr[1] = value_ptr[2];
  swap_ptr[2] = value_ptr[1];
  swap_ptr[3] = value_ptr[0];
  *((unsigned int *)value) = swapped;
}

// FUNCTION: LEGOBATMAN 0x006d2b60
int NuFileSwapEndianOnWrite(int enabled) {
  int previous = NuFile_SwapEndianOnWrite;
  NuFile_SwapEndianOnWrite = enabled;
  return previous;
}

// FUNCTION: LEGOBATMAN 0x006d2b70
int NuFileGetEndianSwap(void) { return NuFile_SwapEndianOnWrite; }

// FUNCTION: LEGOBATMAN 0x006d2b80
void NuFileUpCase(NUFILEDEVICE *device, char *filepath) {
  char separator;

  if (device != NULL)
    separator = device->separator;
  else
    separator = '\\';

  if (DontDoFileUpperCaseHack) {
    for (; *filepath != '\0'; filepath++) {
      if (*filepath == '\\' || *filepath == '/')
        *filepath = separator;
    }
  } else {
    for (; *filepath != '\0'; filepath++) {
      switch (*filepath) {
      case 'a':
      case 'b':
      case 'c':
      case 'd':
      case 'e':
      case 'f':
      case 'g':
      case 'h':
      case 'i':
      case 'j':
      case 'k':
      case 'l':
      case 'm':
      case 'n':
      case 'o':
      case 'p':
      case 'q':
      case 'r':
      case 's':
      case 't':
      case 'u':
      case 'v':
      case 'w':
      case 'x':
      case 'y':
      case 'z':
        *filepath -= 0x20;
        break;
      case '/':
      case '\\':
        *filepath = separator;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006d2c50
void NuFileReldirFix(NUFILEDEVICE *device, char *path) {
  char *cursor;
  char *inner;

  cursor = inner = path;
  while (*cursor != '\0') {
    if (*cursor == device->separator && cursor[1] == '.' && cursor[2] == '.' &&
        cursor[3] == device->separator) {
      inner = cursor;
      while (inner > path) {
        inner--;
        if (*inner == device->separator) {
          cursor += 3;
          break;
        }
        if (*inner == ':') {
          inner++;
          cursor += 4;
          break;
        }
      }
    }
    *inner = *cursor;
    inner++;
    cursor++;
  }
  *inner = '\0';
}

// FUNCTION: LEGOBATMAN 0x006d2cc0
extern "C" int NuFileGetLastError(void) { return nufile_lasterror; }

// FUNCTION: LEGOBATMAN 0x006d2cd0
NUFILEDEVICE *NuFileFindDevice(int id, int unit) {
  if (id == -3)
    return (*(NUFILEDEVICE **)&g_unk0099f288);
  if (id == 1 || id == 3)
    id = 2;
  for (int index = 0; index < numdevices; ++index) {
    if (devices[index].id == id && (unit < 0 || unit == devices[index].unit_id))
      return &devices[index];
  }
  return NULL;
}

// FUNCTION: LEGOBATMAN 0x006d2d40
int NuFileEnumerateDevices(NUFILEDEVICE **result) {
  int count = 0;
  for (int index = 0; index < numdevices; ++index) {
    if ((devices[index].interrogate_fn(&devices[index]) & 2) != 0)
      continue;
    enum_devices[count] = devices[index];
    ++count;
  }
  *result = enum_devices;
  enum_numdevices = count;
  return count;
}

// FUNCTION: LEGOBATMAN 0x006d2dc0
int NuFileGetDevices(NUFILEDEVICE **result) {
  if (result != NULL)
    *result = enum_devices;
  return enum_numdevices;
}

// FUNCTION: LEGOBATMAN 0x006d2de0
int NuFileRefreshDevices(NUFILEDEVICE **result) {
  for (int index = 0; index < numdevices; ++index) {
    if (devices[index].id == 1)
      devices[index].id = -1;
  }
  if (result != NULL)
    *result = devices;
  return numdevices;
}

// FUNCTION: LEGOBATMAN 0x006d2e20
void DebugHandler(void) { printf("Waiting for restart...\n"); }

// FUNCTION: LEGOBATMAN 0x006d2e30
int NuFileGetMediaMode(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006d2e40
NUFILEDEVICE *NuFileGetCurrentDevice(void) {
  return (*(NUFILEDEVICE **)&g_unk0099f288);
}

// FUNCTION: LEGOBATMAN 0x006d2e50
void NuFileSetCurrentDevice(NUFILEDEVICE *device) {
  (*(NUFILEDEVICE **)&g_unk0099f288) = device;
}

// FUNCTION: LEGOBATMAN 0x006d2e60
int NuFileGetCurrentPath(char *dest) {
  return (*(NUFILEDEVICE **)&g_unk0099f288)
      ->format_name_fn((*(NUFILEDEVICE **)&g_unk0099f288), dest, "", 0x7fff);
}

// FUNCTION: LEGOBATMAN 0x006d2e90
int NuFileGetCurrentSysPath(char *dest) {
  return (*(NUFILEDEVICE **)&g_unk0099f288)
      ->format_name_fn((*(NUFILEDEVICE **)&g_unk0099f288), dest, "", 0x7fff);
}

// FUNCTION: LEGOBATMAN 0x006d2ec0
int NuFileFormatName(char *dest, char *name, int capacity) {
  return (*(NUFILEDEVICE **)&g_unk0099f288)
      ->format_name_fn((*(NUFILEDEVICE **)&g_unk0099f288), dest, name,
                       capacity);
}

// FUNCTION: LEGOBATMAN 0x006d2ef0
int NuMemFileOpenSize(int file) {
  file -= 0x400;
  return ((NuFileUnk0afa0a8 *)memfiles)[file].end -
         ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

// FUNCTION: LEGOBATMAN 0x006d2f10
int NuMcFileOpenSize(int file) { return 0; }

// Small-file (pak item, ids 0x2000..) slot, close, read, seek and size;
// Mac NuFileSmallFileManager::GetNextSlot/Close/Read/Seek/Size.
// FUNCTION: LEGOBATMAN 0x006d2f20
int Unk006d2f20(void) {
  while (g_nuFileUnk0b00878[0].i0 != -1) {
  }
  g_nuFileUnk0b00878[0].i0 = -2;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d2f40
void Unk006d2f40(int file) {
  int idx;

  if (g_nuFileUnk0b038a4 != 0) {
    idx = file - 0x2000;
    g_nuFileUnk0b00878[idx].i0 = -1;
    g_nuFileUnk0b00878[idx].i4 = -1;
    g_nuFileUnk0b00878[idx].i8 = -1;
    g_nuFileUnk0b00878[idx].ic = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006d2f80
int Unk006d2f80(int file, void *buf, int size) {
  int idx;
  int n;

  if (g_nuFileUnk0b038a4 == 0)
    return 0;
  idx = file - 0x2000;
  n = g_nuFileUnk0b00878[idx].ic - g_nuFileUnk0b00878[idx].i4;
  if (n > size)
    n = size;
  NuMemCpy((unsigned char *)buf,
           (unsigned char *)(g_nuFileUnk0b00878[idx].i8 +
                             g_nuFileUnk0b00878[idx].i4),
           n);
  g_nuFileUnk0b00878[idx].i4 += n;
  return n;
}

// FUNCTION: LEGOBATMAN 0x006d8ed0
static void NuDatFileDecodeNext(void) {
  char char_buf[12];

  NuFileRead(unpack_file_odi->dat_file, char_buf, 0xc);
  read_buffer_decoded_size = ExplodeBufferSize(char_buf);
  read_buffer_size = ExplodeCompressedSize(char_buf) - 0xc;
  NuFileRead(unpack_file_odi->dat_file, read_buffer, read_buffer_size);
  unpack_file_info->i10 += read_buffer_size + 0xc;
  unpack_file_odi->pos = unpack_file_info->i10;
}

// FUNCTION: LEGOBATMAN 0x006d8f90
void FixFilenamePath(char *path) {
  char *p;
  char *q;

  while (NuStrStr(path, "../") == path || NuStrStr(path, "..\\") == path)
    path += NuStrLen("../");
  for (;;) {
    p = NuStrStr(path, "../");
    if (p == NULL) {
      p = NuStrStr(path, "..\\");
      if (p == NULL)
        return;
    }
    q = p - 1;
    if (*q == '\\' || *q == '/')
      q--;
    while (*q != '\\' && *q != '/' && q > path)
      q--;
    q[1] = '\0';
    NuStrCat(path, p + 3);
  }
}

// FUNCTION: LEGOBATMAN 0x006d9060
NUFILEDEVICE *AddDevice(NUFILEDEVICE *device) {
  devices[numdevices] = *device;
  NuStrCpy(devices[numdevices].app_dir,
           (*(NUFILEDEVICE **)&g_unk0099f288)->app_dir);
  NuStrCpy(devices[numdevices].sys_dir,
           (*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir);
  NuStrCpy(devices[numdevices].dll_dir,
           (*(NUFILEDEVICE **)&g_unk0099f288)->dll_dir);
  ++numdevices;
  return &devices[numdevices - 1];
}

// FUNCTION: LEGOBATMAN 0x006d9130
extern "C" void NuFileGetAppDirectory(char *dest) {
  NuStrCpy(dest, (*(NUFILEDEVICE **)&g_unk0099f288)->app_dir);
}

// FUNCTION: LEGOBATMAN 0x006d9160
extern "C" void NuFileSetAppDirectory(char *path) {
  int length;
  char separator[2] = "\\";
  if (*path != '\0') {
    length = NuStrCpy((*(NUFILEDEVICE **)&g_unk0099f288)->app_dir, path);
    if (length != 0 && path[length - 1] != '\\' && path[length - 1] != '/') {
      separator[0] = (*(NUFILEDEVICE **)&g_unk0099f288)->separator;
      NuStrCat((*(NUFILEDEVICE **)&g_unk0099f288)->app_dir, separator);
    }
  } else {
    (*(NUFILEDEVICE **)&g_unk0099f288)->app_dir[0] = '\0';
  }
}

// FUNCTION: LEGOBATMAN 0x006d91d0
void NuFileSetCurrentSysDirectory(char *path) {
  char *source;
  char *dest;
  char *separator = "\\";
  if (*path != '\0') {
    NuStrCpy((*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir, path);
    NuStrCat((*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir, separator);
  } else {
    NuStrCpy((*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir, "sys");
    source = iop_image_name + 5;
    dest = (*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir +
           strlen((*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir);
    while (*source != '.') {
      *dest = *source;
      ++dest;
      ++source;
    }
    *dest++ = '\\';
    *dest = '\0';
  }
  NuFileUpCase((*(NUFILEDEVICE **)&g_unk0099f288),
               (*(NUFILEDEVICE **)&g_unk0099f288)->sys_dir);
}

// FUNCTION: LEGOBATMAN 0x006d9290
void NuFileGetCurrentDllPath(char *dest) {
  NuStrCpy(dest, (*(NUFILEDEVICE **)&g_unk0099f288)->root);
  NuStrCat(dest, (*(NUFILEDEVICE **)&g_unk0099f288)->dll_dir);
  NuFileUpCase((*(NUFILEDEVICE **)&g_unk0099f288),
               dest + NuStrLen((*(NUFILEDEVICE **)&g_unk0099f288)->root));
}

// FUNCTION: LEGOBATMAN 0x006d9320
void NuFileSetCurrentDllDirectory(char *path) {
  char *separator = "\\";
  if (*path != '\0') {
    NuStrCpy((*(NUFILEDEVICE **)&g_unk0099f288)->dll_dir, path);
    NuStrCat((*(NUFILEDEVICE **)&g_unk0099f288)->dll_dir, separator);
  } else {
    (*(NUFILEDEVICE **)&g_unk0099f288)->dll_dir[0] = '\0';
  }
}

// FUNCTION: LEGOBATMAN 0x006d9370
__int64 NuFileOpenSize(int id) {
  if (id >= 0x2000)
    return Unk006d3060(id);
  if (id >= 0x1000)
    return 0;
  if (id >= 0x800) {
    NuFileUnk0ae3f80 *e = &g_nuFileUnk0ae3f80[id - 0x800];
    if (e->i28)
      return e->i1c;
    return e->i18;
  }
  if (id >= 0x400)
    return ((NuFileUnk0afa0a8 *)memfiles)[id - 0x400].end -
           ((NuFileUnk0afa0a8 *)memfiles)[id - 0x400].start;
  return file_info[id - 1].file_len;
}

// FUNCTION: LEGOBATMAN 0x006dc990
bool NuFileIsTxt(char *path) {
  if (NuStrICmp(NuStrRChr(path, '.'), ".txt") == 0)
    return true;
  return false;
}

// FUNCTION: LEGOBATMAN 0x006dc9e0
NUFILEDEVICE *NuFileGetDeviceFromPath(char *path) {
  NUFILEDEVICE *device;
  int i;
  int device_idx;

  device = NULL;
  for (i = 0; i < 8; i++) {
    if (path[i] == ':')
      break;
  }
  if (i < 8) {
    for (device_idx = 0; device_idx < numdevices; device_idx++) {
      if (NuStrNICmp(path, devices[device_idx].name,
                     devices[device_idx].match_len) == 0) {
        device = &devices[device_idx];
        break;
      }
    }
  }
  return device;
}

// FUNCTION: LEGOBATMAN 0x006dca60
int NuFileInitEx(int device_id, int reboot_iop, int eject) {
  NuPSFileInitDevices(device_id, reboot_iop, eject);
  memset(((NuFileUnk0afa0a8 *)memfiles), 0, 0x190);
  memset(g_nuFileUnk0ae3f80, 0, 0x3c0);
  file_criticalsection = NuThreadCreateCriticalSection();
  NuFileExtInit();
  NuDatFileDecodeInit();
  return device_id;
}

// FUNCTION: LEGOBATMAN 0x006dcae0
void NuFileInit(int device_id) { NuFileInitEx(device_id, 1, 0); }

// FUNCTION: LEGOBATMAN 0x006dcb00
void NuFileClose(int file) {
  FILEINFO *info;

  if (file >= 0x2000) {
    if (g_nuFileUnk0b038a4) {
      g_nuFileUnk0b00878[file - 0x2000].i0 = -1;
      g_nuFileUnk0b00878[file - 0x2000].i4 = -1;
      g_nuFileUnk0b00878[file - 0x2000].i8 = -1;
      g_nuFileUnk0b00878[file - 0x2000].ic = -1;
    }
    return;
  }
  if (file >= 0x1000)
    return;
  if (file >= 0x400) {
    NuFileUnk006d9400(file);
    return;
  }
  file -= 1;
  while (NuPSFileClose(file) < 0)
    Unk006d24b0();
  info = &file_info[file];
  if (info->buf != 0)
    info->buf->file_info = 0;
  memset(info, 0, sizeof(FILEINFO));
}

// FUNCTION: LEGOBATMAN 0x006d9400
void NuFileUnk006d9400(int id) {
  if (id >= 0x800) {
    NuDatFileClose(id);
    return;
  }
  ((NuFileUnk0afa0a8 *)memfiles)[id - 0x400].i10 = 0;
}

// FUNCTION: LEGOBATMAN 0x006d9450
__int64 NuMemFilePos(int id) {
  if (id >= 0x800)
    return NuDatFilePos(id);
  id -= 0x400;
  return ((NuFileUnk0afa0a8 *)memfiles)[id].i8 -
         ((NuFileUnk0afa0a8 *)memfiles)[id].start;
}

// FUNCTION: LEGOBATMAN 0x006d94a0
__int64 NuMemFileSeek(int file, __int64 offset, int whence) {
  if (file >= 0x800)
    return NuDatFileSeek(file, offset, whence);
  file -= 0x400;
  switch (whence) {
  default:
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 =
        ((NuFileUnk0afa0a8 *)memfiles)[file].start + (int)offset;
    break;
  case 1:
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 =
        ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + (int)offset;
    break;
  case 2:
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 =
        ((NuFileUnk0afa0a8 *)memfiles)[file].end - (int)offset;
    break;
  }
  return ((NuFileUnk0afa0a8 *)memfiles)[file].i8 -
         ((NuFileUnk0afa0a8 *)memfiles)[file].start;
}

// FUNCTION: LEGOBATMAN 0x006d9540
__int64 NuFilePos(int file) {
  __int64 pos;

  if (file >= 0x2000)
    return Unk006d2fe0(file, 0, 1);
  if (file >= 0x1000)
    return 0;
  if (file >= 0x400)
    return NuMemFilePos(file);
  file -= 1;
  FILEINFO *info = &file_info[file];
  if (info->use_buf != 0)
    return info->pos;
  pos = NuPSFileLSeek(file, 0, 1);
  while (pos < 0)
    pos = NuPSFileLSeek(file, 0, 1);
  return pos;
}

// FUNCTION: LEGOBATMAN 0x006d95e0
int NuFileEOF(int file) {
  __int64 position = NuFilePos(file);
  __int64 size = NuFileOpenSize(file);
  return position >= size;
}

// FUNCTION: LEGOBATMAN 0x006dcbb0
i32 Unk_006dcbb0(void) {
  if (0) {
    // Its place says it calls a later function; which one isn't known.
    NuFileSeek(0, 0, 0);
  }
  return 0;
}

// Opens a file held in the small-file pak (g_nuFileUnk0b038a4) as id 0x2000.
// FUNCTION: LEGOBATMAN 0x006dd740
int NuFileSmallFileOpen(char *path) {
  int item;

  if (g_nuFileUnk0b038a4 != 0) {
    item = NuFilePakGetItem((void *)g_nuFileUnk0b038a4, path);
    if (item != 0) {
      while (g_nuFileUnk0b00878[0].i0 != -1) {
      }
      g_nuFileUnk0b00878[0].i0 = item;
      g_nuFileUnk0b00878[0].i4 = 0;
      NuFilePakGetItemInfo((void *)g_nuFileUnk0b038a4, item,
                           (void **)&g_nuFileUnk0b00878[0].i8,
                           &g_nuFileUnk0b00878[0].ic);
      return 0x2000;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006dd7a0
int NuFileOpenDF(char *filepath, int mode, NUDATHDR *header, int quiet) {
  char buf[256];
  __int64 len;
  NUFILEDEVICE *device;
  int file_index;
  int file_handle;

  if (NuFileIsTxt(filepath)) {
    file_handle = NuFileSmallFileOpen(filepath);
    if (file_handle != 0)
      return file_handle;
  }

  device = NuFileGetDeviceFromPath(filepath);
  if (device == NULL) {
    if (header != NULL && mode != 1 && mode != 2) {
      file_handle = NuDatFileOpen(header, filepath, mode);
      if (file_handle != 0)
        return file_handle;
    }
    device = (*(NUFILEDEVICE **)&g_unk0099f288);
  }

  device->format_name_fn(device, buf, filepath, 0x100);

  if (device->id == 1)
    return 0x1000;

  file_index = NuPSFileOpen(buf, mode);
  if (file_index < 0)
    return 0;

  memset(&file_info[file_index], 0, sizeof(FILEINFO));
  file_info[file_index].handle = file_index;
  file_info[file_index].mode = mode;

  if (mode != 1) {
    if (file_index <= 16) {
      do {
        len = NuFileSeek(file_index + 1, 0, 2);
        if (len < 0 && !quiet)
          Unk_006d24d0();
      } while (len < 0);
      file_info[file_index].file_len = len;
      if (mode == 3) {
        while (NuFileStatus(file_index + 1) != 0) {
        }
      }
      do {
        len = NuFileSeek(file_index + 1, 0, 0);
        if (len < 0 && !quiet)
          Unk_006d24d0();
      } while (len < 0);
      if (mode == 3) {
        while (NuFileStatus(file_index + 1) != 0) {
        }
      }
    }
  } else {
    file_info[file_index].file_len = 0;
  }

  if (mode == 0)
    file_info[file_index].use_buf = nufile_buffering_enabled;
  file_info[file_index].unused = 0;
  return file_index + 1;
}

// Opens through the current data file system (the global swapped by
// NuWin32SetDFS).
// FUNCTION: LEGOBATMAN 0x006dd970
int NuFileOpen(char *path, int mode) {
  return NuFileOpenDF(path, mode, curr_dat, 0);
}

// FUNCTION: LEGOBATMAN 0x006dd990
int NuFileExistQuiet(char *filepath) {
  int file;
  int buffering;
  NUDATHDR *dat;

  if (filepath == 0 || *filepath == '\0')
    return 0;
  buffering = nufile_buffering_enabled;
  dat = curr_dat;
  nufile_buffering_enabled = 0;
  if (dat != 0) {
    int index = NuDatFileFindTree(dat, filepath);
    if (index >= 0) {
      nufile_buffering_enabled = buffering;
      return dat->file_info[index].len;
    }
  }
  file = NuFileOpenDF(filepath, 0, dat, 1);
  if (file != 0)
    NuFileClose(file);
  nufile_buffering_enabled = buffering;
  return file != 0;
}

// FUNCTION: LEGOBATMAN 0x006dda10
// The base/index order of the file_info load comes from curr_dat being a
// file static (Mac: local bss), as in saga; an extern swaps it.
__int64 NuFileSize(char *filepath) {
  int file;
  __int64 pos;
  int buffering;
  NUDATHDR *dat;

  buffering = nufile_buffering_enabled;
  dat = curr_dat;
  nufile_buffering_enabled = 0;
  if (dat != 0) {
    file = NuDatFileFindTree(dat, filepath);
    if (file >= 0)
      return dat->file_info[file].len;
  }
  pos = -1;
  if (filepath != 0 && *filepath != '\0') {
    file = NuFileOpenDF(filepath, 0, dat, 0);
    if (file != 0) {
      do {
        pos = NuFileSeek(file, 0, 2);
      } while (pos < 0);
      pos = NuFilePos(file);
      NuFileClose(file);
    }
  }
  nufile_buffering_enabled = buffering;
  return pos;
}

// FUNCTION: LEGOBATMAN 0x006ddac0
int NuDatGetFileInfo(NUDATHDR *header, char *name, union _LARGE_INTEGER *offset,
                     int *length) {
  __int64 *position = (__int64 *)offset;
  if (header == NULL)
    return -1;

  const int index = NuDatFileFindTree(header, name);
  if (index >= 0) {
    const __int64 file_position =
        NuDatCalcPos(header, header->file_info[index].i0);
    if (nufile_lsn_allowed != 0 && header->unknown2 != 0) {
      if (position != NULL)
        *position = header->unknown2 + (int)(file_position / 0x800);
      if (length != NULL)
        *length = header->file_info[index].i4;
      return index;
    }
    if (position != NULL)
      *position = file_position;
    if (length != NULL)
      *length = header->file_info[index].i4;
    return index;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006dcbc0
int NuDatFileFindTree(NUDATHDR *header, char *name) {
  char buf[256];
  char *backslash;
  int node_idx;

  if (*name == '@')
    name = name + 4;
  NuStrCpy(buf, name);
  NuFileUpCase(0, buf);
  name = buf;
  if (header->file_tree == 0)
    return NuDatFileFindHash(header, name);
  node_idx = header->file_tree->child_idx;
  backslash = NuStrStr(name, "\\");
  if (backslash != 0)
    *backslash = '\0';
  do {
    if (NuStrICmp(header->file_tree[node_idx].name, name) == 0) {
      if (backslash == 0) {
        if (header->file_tree[node_idx].child_idx <= 0)
          return -header->file_tree[node_idx].child_idx;
        return -1;
      }
      node_idx = header->file_tree[node_idx].child_idx;
      name = backslash + 1;
      backslash = NuStrStr(name, "\\");
      if (backslash != 0)
        *backslash = '\0';
    } else {
      node_idx = header->file_tree[node_idx].sibling_idx;
    }
  } while (node_idx != 0);
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006dccf0
int NuDatFileOpen(NUDATHDR *hdr, char *filepath, int mode) {
  int node_idx;
  int info_idx;
  int file_idx;
  NUDATOPENFILEINFO *open_info;
  __int64 seek_pos;

  if (mode == 0) {
    node_idx = NuDatFileFindTree(hdr, filepath);
    if (node_idx >= 0 && hdr->file_info[node_idx].i4 != 0) {
      info_idx = NuDatFileGetFreeInfo();
      if (info_idx != -1) {
        file_idx = NuDatFileGetFreeHandleIX(hdr, info_idx);
        if (file_idx != -1) {
          open_info = &hdr->open_files[file_idx];
          OpenDatFileBase(hdr, file_idx);

          g_nuFileUnk0ae3f80[info_idx].p0 = (int *)hdr;
          g_nuFileUnk0ae3f80[info_idx].i8 =
              NuDatCalcPos(hdr, hdr->file_info[node_idx].i0);
          g_nuFileUnk0ae3f80[info_idx].i10 = g_nuFileUnk0ae3f80[info_idx].i8;

          g_nuFileUnk0ae3f80[info_idx].i18 = hdr->file_info[node_idx].i4;
          g_nuFileUnk0ae3f80[info_idx].i1c = hdr->file_info[node_idx].len;
          g_nuFileUnk0ae3f80[info_idx].i28 = hdr->file_info[node_idx].ic;
          g_nuFileUnk0ae3f80[info_idx].i20 = file_idx;

          open_info->pos = g_nuFileUnk0ae3f80[info_idx].i10;

          do {
            seek_pos = NuFileSeek(open_info->dat_file,
                                  g_nuFileUnk0ae3f80[info_idx].i8, 0);
            if (seek_pos < 0) {
              Unk_006d24d0();
            }
          } while (seek_pos < 0);

          Unk_006d24d0(filepath);

          if (g_nuFileUnk0ae3f80[info_idx].i28 == 2) {
            NuDatFileDecodeNewFile(&g_nuFileUnk0ae3f80[info_idx], open_info);
          }

          return info_idx + 0x800;
        }

        g_nuFileUnk0ae3f80[info_idx].i24 = 0;
      } else {
        Unk_006d24d0();
      }
    } else {
      Unk_006d24d0(filepath);
    }
  }

  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d9620
__int64 NuFileSeek(int file, __int64 offset, int whence) {
  FILEINFO *info;

  if (file >= 0x2000)
    return Unk006d2fe0(file, (int)offset, whence);
  if (file >= 0x1000)
    return 0;
  if (file >= 0x400)
    return NuMemFileSeek(file, (int)offset, whence);
  file -= 1;
  info = &file_info[file];
  if (info->use_buf) {
    switch (whence) {
    default:
      info->pos = offset;
      break;
    case 1:
      info->pos += offset;
      break;
    case 2:
      info->pos = info->file_len - offset;
      break;
    }
  } else {
    return NuPSFileLSeek(file, offset, whence);
  }
  return info->pos;
}

// FUNCTION: LEGOBATMAN 0x006d2fe0
int Unk006d2fe0(int file, int offset, int whence) {
  int idx;

  if (g_nuFileUnk0b038a4 == 0)
    return 0;
  idx = file - 0x2000;
  switch (whence) {
  case 0:
    if (offset > g_nuFileUnk0b00878[idx].ic + 1)
      Unk006d24b0();
    g_nuFileUnk0b00878[idx].i4 = offset;
    break;
  case 1:
    g_nuFileUnk0b00878[idx].i4 += offset;
    break;
  case 2:
    g_nuFileUnk0b00878[idx].i4 = g_nuFileUnk0b00878[idx].ic + offset;
    break;
  }
  return g_nuFileUnk0b00878[idx].i4;
}

// FUNCTION: LEGOBATMAN 0x006d3060
int Unk006d3060(int file) {
  if (g_nuFileUnk0b038a4 == 0)
    return 0;
  return g_nuFileUnk0b00878[file - 0x2000].ic;
}

// FUNCTION: LEGOBATMAN 0x006d3080
int NuFileStatus(int file) {
  int _unused = 0;

  if (file >= 0x400)
    return 0;
  if (file >= 0x800) {
    file -= 0x800;
    NuFileUnk0ae3f80 *info = g_nuFileUnk0ae3f80 + file;
    NUDATOPENFILEINFO *open_info =
        &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
    return NuFileStatus(open_info->dat_file);
  }
  file -= 1;
  return _unused;
}

// FUNCTION: LEGOBATMAN 0x006d30c0
static void AquireFileBuffer(FILEINFO *info) {
  int i;
  int buf_idx;
  int time;
  FILEBUFINFO *buf;

  buf_idx = 0;
  time = file_time_count;
  for (i = 0; i < 4; i++) {
    if (file_buff[i].time < time) {
      time = file_buff[i].time;
      buf_idx = i;
    }
  }
  buf = &file_buff[buf_idx];
  if (buf->file_info != 0)
    buf->file_info->buf = 0;
  buf->file_info = info;
  buf->time = file_time_count++;
  info->buf = buf;
  if (info->buf_len != 0) {
    NuPSFileLSeek(info->handle, -info->buf_len, 1);
    NuPSFileRead(info->handle, buf->data, info->buf_len);
  }
}

// FUNCTION: LEGOBATMAN 0x006d3160
int NuMemFileOpen(void *buf, int buf_size, int mode) {
  int i;

  if (buf_size > 0 && (mode == 0 || mode == 1)) {
    for (i = 0; i < 20; i++) {
      if (!((NuFileUnk0afa0a8 *)memfiles)[i].i10) {
        ((NuFileUnk0afa0a8 *)memfiles)[i].start = (int)buf;
        ((NuFileUnk0afa0a8 *)memfiles)[i].end = (int)buf + buf_size - 1;
        ((NuFileUnk0afa0a8 *)memfiles)[i].i8 =
            ((NuFileUnk0afa0a8 *)memfiles)[i].start;
        ((NuFileUnk0afa0a8 *)memfiles)[i].ic = mode;
        ((NuFileUnk0afa0a8 *)memfiles)[i].i10 = 1;
        return i + 0x400;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d31e0
void Unk_006d31e0(void) {}

// FUNCTION: LEGOBATMAN 0x006d31f0
void *NuMemFileAddr(int file) {
  return (void *)((NuFileUnk0afa0a8 *)memfiles)[file - 0x400].i8;
}

// FUNCTION: LEGOBATMAN 0x006d3210
int NuMemFileWrite(int file, void *data, int size) {
  file -= 0x400;
  size = ((NuFileUnk0afa0a8 *)memfiles)[file].end -
                     ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + 1 <
                 size
             ? ((NuFileUnk0afa0a8 *)memfiles)[file].end -
                   ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + 1
             : size;
  if (size != 0) {
    memcpy((void *)((NuFileUnk0afa0a8 *)memfiles)[file].i8, data, size);
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 += size;
  }
  return size;
}

// FUNCTION: LEGOBATMAN 0x006d96f0
void NuFileEndBlkRead(int file) {
  int index = --blkcnt;
  __int64 position = NuFilePos(file);
  if (position != nufile_blkinfo[index].position + nufile_blkinfo[index].size)
    NuFileSeek(file,
               nufile_blkinfo[index].position + nufile_blkinfo[index].size, 0);
}

// FUNCTION: LEGOBATMAN 0x006d9750
void NuFileBeginBlkWrite(int file, int tag, int negative_size) {
  int index = wblkcnt++;
  nufile_wblkinfo[index].position = NuFilePos(file);
  nufile_wblkinfo[index].tag = tag;
  nufile_wblkinfo[index].size_sign = negative_size == 1 ? -1 : 1;
  NuFileWriteInt(file, tag);
  NuFileWriteInt(file, tag);
}

// FUNCTION: LEGOBATMAN 0x006d97b0
void NuFileEndBlkWrite(int file) {
  __int64 position;
  int index;
  int padding;
  int size;
  int zero = 0;

  index = --wblkcnt;
  position = NuFilePos(file);
  size = position - nufile_wblkinfo[index].position;
  padding = iff_padsize - size % iff_padsize;
  if (padding != iff_padsize) {
    position += padding;
    size = size + padding;
    NuFileWrite(file, &zero, padding);
  }
  if (nufile_wblkinfo[index].size_sign < 0)
    size = -size;
  NuFileSeek(file, nufile_wblkinfo[index].position + 4, 0);
  NuFileWrite(file, &size, 4);
  NuFileSeek(file, position, 0);
}

// FUNCTION: LEGOBATMAN 0x006d98d0
int NuFileAppendPath(char *dest, char *path, char *name) {
  NuStrCpy(dest, path);
  int length = strlen(dest);
  char *end = dest + length;
  // The original reads past the terminator before writing the separator.
  if (*end++ != '\\' && *end++ != '/')
    *end++ = '\\';
  NuStrCpy(end, name);
  return NuStrLen(dest);
}

// FUNCTION: LEGOBATMAN 0x006d9970
int NuFileExtractFilename(char *dest, char *path) {
  char *start = (char *)strrchr((const char *)path, '\\');
  char *slash = (char *)strrchr((const char *)path, '/');
  if (slash > start)
    start = slash;
  if (start != NULL)
    ++start;
  else
    start = path;
  NuStrCpy(dest, start);
  return NuStrLen(dest);
}

// FUNCTION: LEGOBATMAN 0x006d99e0
int NuFileExtractExt(char *dest, char *path) {
  char *start = (char *)strrchr((const char *)path, '.');
  if (start != NULL)
    ++start;
  else
    start = path;
  NuStrCpy(dest, start);
  return NuStrLen(dest);
}

// FUNCTION: LEGOBATMAN 0x006d9a40
void NuFileWriteAddress(int file, void *address) {
  // GLOBAL: LEGOBATMAN 0x00b03934
  static int pad;
  if (address != NULL) {
    addr_ref[ref_count].address = address;
    addr_ref[ref_count].position = NuFilePos(file);
    ++ref_count;
  }
  NuFileWrite(file, &pad, 4);
}

// FUNCTION: LEGOBATMAN 0x006d9ac0
void NuFileSetAddress(int file, void *address) {
  int index;
  if (address != NULL) {
    for (index = 0; index < pos_count; ++index) {
      if (addr_pos[index].address == address)
        break;
    }
    if (index == pos_count)
      ++pos_count;
    addr_pos[index].address = address;
    addr_pos[index].position = NuFilePos(file);
  }
}

// FUNCTION: LEGOBATMAN 0x006d9b30
void NuFilePatchAddress(int file) {
  int ref;
  int pos;
  __int64 offset;
  for (ref = 0; ref < ref_count; ++ref) {
    for (pos = 0; pos < pos_count; ++pos) {
      if (addr_ref[ref].address == addr_pos[pos].address) {
        offset = addr_pos[pos].position - addr_ref[ref].position;
        NuFileSeek(file, addr_ref[ref].position, 0);
        NuFileWrite(file, &offset, 4);
      }
    }
  }
  NuFileSeek(file, 0, 2);
}

// FUNCTION: LEGOBATMAN 0x006d9e20
int NuFileAlign(int file, int mask) {
  char pad = (char)0xfe;
  int count = 0;
  __int64 pos = NuFilePos(file);
  __int64 m = mask;
  while ((pos & m) != 0) {
    pos++;
    count++;
    NuFileWrite(file, &pad, 1);
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006d3260
int NuFileWrite(int file, void *data, int size) {
  if (file >= 0x1000)
    return 0;
  if (file >= 0x400)
    return NuMemFileWrite(file, data, size);
  file -= 1;
  return NuPSFileWrite(file, data, size);
}

// FUNCTION: LEGOBATMAN 0x006d3290
int NuFileWriteFloat(int file, float value) {
  float tmp = value;
  if (NuFile_SwapEndianOnWrite != 0)
    NuFileEndianSwap32(&tmp);
  return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOBATMAN 0x006d3300
int NuFileWriteInt(int file, int value) {
  int tmp;

  tmp = value;
  if (NuFile_SwapEndianOnWrite != 0)
    NuFileEndianSwap32(&tmp);
  return NuFileWrite(file, &tmp, sizeof(int));
}

// FUNCTION: LEGOBATMAN 0x006d3370
unsigned int NuFileWriteUnsignedInt(int file, unsigned int value) {
  unsigned int tmp;

  tmp = value;
  if (NuFile_SwapEndianOnWrite != 0)
    NuFileEndianSwap32(&tmp);
  return NuFileWrite(file, &tmp, sizeof(unsigned int));
}

// FUNCTION: LEGOBATMAN 0x006d33e0
int NuFileWriteShort(int file, short value) {
  short tmp = value;
  if (NuFile_SwapEndianOnWrite != 0)
    NuFileEndianSwap16(&tmp);
  return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOBATMAN 0x006d3440
int NuFileWriteUnsignedShort(int file, unsigned short value) {
  unsigned short tmp = value;
  if (NuFile_SwapEndianOnWrite != 0)
    NuFileEndianSwap16(&tmp);
  return NuFileWrite(file, &tmp, sizeof(tmp));
}

// FUNCTION: LEGOBATMAN 0x006d34a0
int NuFileWriteChar(int file, char value) {
  return NuFileWrite(file, &value, sizeof(value));
}

// FUNCTION: LEGOBATMAN 0x006d34e0
int NuFileWriteUnsignedChar(int file, unsigned char value) {
  return NuFileWrite(file, &value, sizeof(value));
}

// FUNCTION: LEGOBATMAN 0x006d3520
int NuFileWriteString(int file, char *str) {
  return NuFileWrite(file, str, strlen(str));
}

// FUNCTION: LEGOBATMAN 0x006d3570
int NuFileWriteStringV(int file, const char *format, ...) {
  int length;
  va_list args;
  char text[1024];

  va_start(args, format);
  vsprintf(text, format, args);
  va_end(args);
  length = strlen(text);
  return NuFileWrite(file, text, length);
}

// FUNCTION: LEGOBATMAN 0x006d3630
int NuFileGetBlkSize(void) { return nufile_blkinfo[blkcnt - 1].size; }

// Copies the directory part of path (up to the last '\\' or '/', inclusive)
// into dest; returns its length.
// FUNCTION: LEGOBATMAN 0x006d3640
int NuFileExtractPath(char *dest, char *path) {
  char *p;
  char *q;
  int len;

  p = (char *)strrchr((const char *)path, '\\');
  q = (char *)strrchr((const char *)path, '/');
  if (q > p)
    p = q;
  if (p != NULL)
    p++;
  else
    p = path;
  len = p - path;
  strncpy(dest, path, len);
  dest[len] = '\0';
  return len;
}

// Copies the file name of path without its extension into dest; returns its
// length.
// FUNCTION: LEGOBATMAN 0x006d3690
int NuFileExtractFile(char *dest, char *path) {
  char *start;
  char *q;
  char *end;
  int len;

  start = (char *)strrchr((const char *)path, '\\');
  q = (char *)strrchr((const char *)path, '/');
  if (q > start)
    start = q;
  if (start != NULL)
    start++;
  else
    start = path;
  end = (char *)strrchr((const char *)path, '.');
  if (end == NULL)
    end = path + strlen(path);
  len = end - start;
  strncpy(dest, start, len);
  dest[len] = '\0';
  return len;
}

// FUNCTION: LEGOBATMAN 0x006d3700
void NuFileInitAddress(int count) {
  if (count != MAX_FILE_ADDRESS) {
    if (addr_ref != NULL)
      NuMemFreeFn(addr_ref, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp",
                  0xc5e);
    if (addr_pos != NULL)
      NuMemFreeFn(addr_pos, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp",
                  0xc5f);
    MAX_FILE_ADDRESS = count;
    addr_ref = (NuFileAddress *)NuMemAllocFn(
        count * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc63);
    addr_pos = (NuFileAddress *)NuMemAllocFn(
        MAX_FILE_ADDRESS * 16, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp",
        0xc64);
  }
  ref_count = 0;
  pos_count = 0;
}

// FUNCTION: LEGOBATMAN 0x006d37a0
void NuFileTidyAddress(void) {
  if (addr_ref != NULL) {
    NuMemFreeFn(addr_ref, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc6e);
    addr_ref = NULL;
  }
  if (addr_pos != NULL) {
    NuMemFreeFn(addr_pos, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xc73);
    addr_pos = NULL;
  }
  MAX_FILE_ADDRESS = 0;
}

// FUNCTION: LEGOBATMAN 0x006d37f0
int NuFileIsNewer(nufile_info_s *first, nufile_info_s *second) {
  if (second->year > first->year)
    return 1;
  if (second->year < first->year)
    return 0;
  if (second->month > first->month)
    return 1;
  if (second->month < first->month)
    return 0;
  if (second->day > first->day)
    return 1;
  if (second->day < first->day)
    return 0;
  if (second->hour > first->hour)
    return 1;
  if (second->hour < first->hour)
    return 0;
  if (second->minute > first->minute)
    return 1;
  if (second->minute < first->minute)
    return 0;
  if (second->second > first->second)
    return 1;
  if (second->second < first->second)
    return 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d3850
__int64 NuDatCalcPos(NUDATHDR *header, int index) {
  __int64 pos = index;

  if (header->version <= -2)
    pos <<= 8;
  pos += datsys_offset;
  return pos;
}

// FUNCTION: LEGOBATMAN 0x006d3880
__int64 NuDatFilePos(int file) {
  NuFileUnk0ae3f80 *info;

  file -= 0x800;
  info = g_nuFileUnk0ae3f80 + file;
  return info->i10 - info->i8;
}

// FUNCTION: LEGOBATMAN 0x006d38b0
__int64 NuDatFileSeek(int file, __int64 offset, int whence) {
  NuFileUnk0ae3f80 *info;
  NUDATOPENFILEINFO *open_info;
  __int64 offset_in_dat;

  file -= 0x800;
  info = &g_nuFileUnk0ae3f80[file];
  open_info = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];
  switch (whence) {
  default:
    offset_in_dat = offset + info->i8;
    break;
  case 1:
    offset_in_dat = offset + info->i10;
    break;
  case 2:
    offset_in_dat = info->i8 + info->i18 - offset;
    break;
  }
  info->i10 = NuFileSeek(open_info->dat_file, offset_in_dat, 0);
  open_info->pos = info->i10;
  return info->i10;
}

// FUNCTION: LEGOBATMAN 0x006d3940
static unsigned int NameToHash(char *name) {
  unsigned int hash = 0x811c9dc5;
  while (*name != '\0') {
    hash = (*name ^ hash) * 0x199933;
    name++;
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x006d3970
void NuDatFileClose(int file) {
  NuFileUnk0ae3f80 *info;

  file -= 0x800;
  info = g_nuFileUnk0ae3f80 + file;
  if (info->i20 >= 0)
    info->p0[info->i20 * 4 + 0xd] = -1;
  info->i24 = 0;
}

// FUNCTION: LEGOBATMAN 0x006d39a0
int NuDatFileGetFreeInfo(void) {
  int found;
  int i;

  found = -1;
  NuThreadCriticalSectionBegin(file_criticalsection);
  for (i = 0; i < 20; i++) {
    if (!g_nuFileUnk0ae3f80[i].i24) {
      g_nuFileUnk0ae3f80[i].i24 = 1;
      found = i;
      break;
    }
  }
  NuThreadCriticalSectionEnd(file_criticalsection);
  return found;
}

// FUNCTION: LEGOBATMAN 0x006d3a10
int NuDatFileGetFreeHandleIX(NUDATHDR *hdr, int info_idx) {
  int file_idx;
  int i;

  file_idx = -1;
  NuThreadCriticalSectionBegin(file_criticalsection);
  for (i = 0; i < 8; i++) {
    if (hdr->open_files[i].info_idx == -1) {
      hdr->open_files[i].info_idx = info_idx;
      file_idx = i;
      break;
    }
  }
  NuThreadCriticalSectionEnd(file_criticalsection);
  return file_idx;
}

// FUNCTION: LEGOBATMAN 0x006d3a80
static int OpenDatFileBase(NUDATHDR *hdr, int file_idx) {
  NUDATOPENFILEINFO *open_file;

  open_file = hdr->open_files + file_idx;
  if (open_file->dat_file == 0) {
    open_file->dat_file = NuFileOpenDF(hdr->name, hdr->mode, NULL, 0);
    open_file->pos = 0;
  }
  return open_file->dat_file;
}

// FUNCTION: LEGOBATMAN 0x006d3ad0
int NuDatFileOpenSize(int file) {
  NuFileUnk0ae3f80 *info;

  file -= 0x800;
  info = &g_nuFileUnk0ae3f80[file];
  if (info->i28 != 0)
    return info->i1c;
  return info->i18;
}

// FUNCTION: LEGOBATMAN 0x006d3b00
void Unk_006d3b00(void) {}

// FUNCTION: LEGOBATMAN 0x006d3b10
extern "C" NUDATHDR *NuDatSet(NUDATHDR *header) {
  NUDATHDR *dat = curr_dat;
  curr_dat = header;
  return dat;
}

// FUNCTION: LEGOBATMAN 0x006d3b20
extern "C" NUDATHDR *NuDatGet(void) { return curr_dat; }

// FUNCTION: LEGOBATMAN 0x006d3b30
int NuFileExtGetExt(char *dst, int dst_size, int type) {
  FILEEXTINFO *info;
  char *src;
  int i;

  for (info = extensions; info != 0; info++) {
    if (info->platform == 4 && info->type == type) {
      if (dst_size < info->len)
        return 0;
      src = info->extension + info->len;
      for (i = 0; i < info->len; i++)
        dst[i] = *--src;
      dst[i] = 0;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d3b90
static NUFILEPAKITEM *GetItems(NUFILEPAKHDR *hdr) {
  switch (hdr->type) {
  case 0x12345678:
    return (NUFILEPAKITEM *)((char *)hdr + 0xc);
  default:
    return (NUFILEPAKITEM *)((char *)hdr + 0x14);
  case 0x1234567a:
    return (NUFILEPAKITEM *)(hdr + 1);
  }
}

// FUNCTION: LEGOBATMAN 0x006d3bb0
static u32 CalcChecksum(void *data, i32 len) {
  unsigned char *bytes;
  u32 sum;

  sum = 0x12345678;
  bytes = (unsigned char *)data;
  while (len != 0) {
    len--;
    sum += *(bytes++);
  }
  return sum;
}

// FUNCTION: LEGOBATMAN 0x006d3be0
static void DecryptData(NUFILEPAKHDR *hdr, u32 data_len, unsigned char *key,
                        i32 key_len) {
  unsigned char *bytes;
  i32 i;

  data_len -= sizeof(NUFILEPAKHDR);
  i = 0;
  bytes = (unsigned char *)(hdr + 1);
  while (data_len != 0) {
    data_len--;
    *bytes = *bytes - key[i++];
    if (i >= key_len)
      i = 0;
    bytes++;
  }
  hdr->flags &= ~1;
}

// FUNCTION: LEGOBATMAN 0x006d3c20
i32 NuFilePakGetLastError(void) { return fpk_err; }

// FUNCTION: LEGOBATMAN 0x006d9f00
int NuDatFileFindHash(NUDATHDR *header, char *name) {
  unsigned int hash = NameToHash(name);
  int i;

  for (i = 0; i < header->file_count; i++) {
    if (header->hash_idxs[i] == hash)
      return i;
  }
  if (header->hash_count != 0) {
    VARIPTR ptr;
    ptr.char_ptr = header->hashes;
    for (i = 0; i < header->hash_count; i++) {
      if (NuStrCmp(ptr.char_ptr, name) == 0) {
        ptr.addr += NuStrLen(ptr.char_ptr) + 1;
        if ((ptr.addr & 1) != 0)
          ptr.addr++;
        return *ptr.i16_ptr;
      }
      ptr.addr += NuStrLen(ptr.char_ptr) + 3;
      if ((ptr.addr & 1) != 0)
        ptr.addr++;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006d9fe0
static int MatchExtension(char *extension, char *path_end, int path_len) {
  while (*extension != '\0') {
    --path_end;
    if (path_len == 0)
      return 0;
    if (*extension != (char)NuToLower(*path_end))
      return 0;
    ++extension;
    --path_len;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006da040
static void AddExtension(char *extension, int type, int platform) {
  FILEEXTINFO *next = &extensions[num_extensions];
  int len = NuStrLen(extension);
  next->len = len;
  char *ext = next->extension;
  while (len != 0) {
    len--;
    *ext = extension[len];
    ext++;
  }
  *ext = '\0';
  next->type = type;
  next->platform = platform;
  num_extensions++;
}

// FUNCTION: LEGOBATMAN 0x006da090
extern "C" void NuFileExtInitEx(int flags) {
  memset(extensions, 0, sizeof(extensions));
  num_extensions = 0;
  if (flags != 0)
    flags = g_unk0099f270;
  AddExtension("_360.an3", 0, 6);
  AddExtension(".cbs", 1, 6);
  AddExtension("_360.ghg", 2, 6);
  AddExtension("_360.gsc", 3, 6);
  AddExtension("_360.tex", 4, 6);
  AddExtension("_360.cu2", 5, 6);
  AddExtension(".wavx", 6, 6);
  AddExtension(".wavm", 7, 6);
  AddExtension(".wmv", 8, 6);
  AddExtension("_ps3.an3", 0, 5);
  AddExtension(".cbs", 1, 5);
  AddExtension("_ps3.ghg", 2, 5);
  AddExtension("_ps3.gsc", 3, 5);
  AddExtension("_ps3.tex", 4, 5);
  AddExtension("_ps3.cu2", 5, 5);
  AddExtension(".msf", 6, 5);
  AddExtension(".mib", 7, 5);
  AddExtension(".pam", 8, 5);
  if (flags & 1)
    AddExtension("_lr_pc.an3", 0, 4);
  else
    AddExtension("_pc.an3", 0, 4);
  if (flags & 2)
    AddExtension("_lr_pc.cu2", 5, 4);
  else
    AddExtension("_pc.cu2", 5, 4);
  if (flags & 4)
    AddExtension("_lr_pc.gsc", 3, 4);
  else
    AddExtension("_pc.gsc", 3, 4);
  if (flags & 8)
    AddExtension("_lr_pc.ghg", 2, 4);
  else
    AddExtension("_pc.ghg", 2, 4);
  AddExtension(".bsa", 1, 4);
  AddExtension("_pc.dds", 4, 4);
  AddExtension(".wav", 6, 4);
  AddExtension(".mib", 7, 4);
  AddExtension(".bik", 8, 4);
  AddExtension("_ngc.an3", 0, 7);
  AddExtension(".cbs", 1, 7);
  AddExtension("_wii.ghg", 2, 7);
  AddExtension("_wii.gsc", 3, 7);
  AddExtension("_wii.tex", 4, 7);
  AddExtension("_ngc.cu2", 5, 7);
  AddExtension(".dsp", 6, 7);
  AddExtension(".gcm", 7, 7);
  AddExtension(".h4m", 8, 7);
  AddExtension("_xbx.an3", 0, 1);
  AddExtension(".bsa", 1, 1);
  AddExtension(".hx2", 2, 1);
  AddExtension(".nx2", 3, 1);
  AddExtension(".dds", 4, 1);
  AddExtension(".cu2", 5, 1);
  AddExtension(".wavx", 6, 1);
  AddExtension(".wavm", 7, 1);
  AddExtension(".wmv", 8, 1);
  AddExtension("_psp.an3", 0, 3);
  AddExtension(".bsa", 1, 3);
  AddExtension("_psp.ghg", 2, 3);
  AddExtension("_psp.gsc", 3, 3);
  AddExtension("_psp.tex", 4, 3);
  AddExtension("_psp.cu2", 5, 3);
  AddExtension(".vag", 6, 3);
  AddExtension(".at3", 7, 3);
  AddExtension(".pss", 8, 3);
  AddExtension("_ps2.an3", 0, 0);
  AddExtension(".bsa", 1, 0);
  AddExtension(".ghg", 2, 0);
  AddExtension(".gsc", 3, 0);
  AddExtension(".pnt", 4, 0);
  AddExtension("_ps2.cu2", 5, 0);
  AddExtension(".vag", 6, 0);
  AddExtension(".mib", 7, 0);
  AddExtension(".pss", 8, 0);
  AddExtension(".an3", 0, -1);
  AddExtension(".ca3", 0, -1);
  AddExtension(".cu2", 5, -1);
  AddExtension(".cc2", 5, -1);
  AddExtension(".hgo", 2, -1);
  AddExtension(".nus", 3, -1);
  AddExtension(".rcu", 5, -1);
  AddExtension(".ran", 0, -1);
}

// FUNCTION: LEGOBATMAN 0x006da500
extern "C" void NuFileExtInit(void) {
  NuFileExtInitEx(((int (*)())IsUnk0094c0bbSet)() == 0);
}

// FUNCTION: LEGOBATMAN 0x006da520
static FILEEXTINFO *NuFileExtGetInfo(char *path, int path_len) {
  if (path_len == 0)
    path_len = NuStrLen(path);
  char *path_end = path + path_len;
  FILEEXTINFO *info = extensions;
  while (info->extension[0] != '\0') {
    if (MatchExtension(info->extension, path_end, path_len) != 0)
      return info;
    ++info;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006da580
extern "C" int NuFileExtGetType(char *path, int path_len) {
  FILEEXTINFO *info = NuFileExtGetInfo(path, path_len);
  if (info != 0)
    return info->type;
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006da5a0
extern "C" int NuFileExtConvert(char *dest, char *path) {
  int path_len = NuStrCpy(dest, path);
  FILEEXTINFO *source = NuFileExtGetInfo(path, path_len);
  if (source != 0) {
    int source_type = source->type;
    if (source->platform == 4)
      return 1;
    FILEEXTINFO *target;
    for (target = extensions; target != 0; target++) {
      if (target->platform == 4 && target->type == source_type) {
        char *out = &dest[path_len - source->len];
        char *ext = &target->extension[target->len - 1];
        int i;
        for (i = 0; i < target->len; i++)
          *out++ = *ext--;
        *out = '\0';
        return 1;
      }
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006da650
extern "C" int NuFileExtRemove(char *dest, char *path) {
  int length = NuStrCpy(dest, path);
  FILEEXTINFO *info = NuFileExtGetInfo(path, length);
  if (info != 0) {
    dest[length - info->len] = '\0';
    return info->type;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006da6b0
i32 NuFilePakCondense(void *hdr_ptr) {
  NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
  VARIPTR buf;
  i32 size;
  i32 removed;

  if (hdr->item_count == 0)
    return 0;
  buf.addr = (u32)hdr + GetItems(hdr)->data_offset;
  NuFilePakCondenseTo(hdr, &buf);
  size = buf.addr - (u32)hdr;
  removed = hdr->file_size - size;
  hdr->file_size = size;
  return removed;
}

// FUNCTION: LEGOBATMAN 0x006d3c30
i32 NuFilePakCondenseTo(void *hdr_ptr, VARIPTR *buf) {
  NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
  NUFILEPAKITEM *items;
  u32 i;

  if (hdr->item_count == 0)
    return 0;
  items = GetItems(hdr);
  fpk_err = 0;
  for (i = 0; i < hdr->item_count; i++) {
    if (!items[i].attr.removed) {
      if (items[i].attr.required) {
        if (items[i].alignment != 0)
          buf->addr =
              (buf->addr + items[i].alignment - 1) & ~(items[i].alignment - 1);
        if (buf->addr != (u32)items[i].data_offset) {
          NuMemCpy(buf->u8_ptr, (unsigned char *)hdr + items[i].data_offset,
                   items[i].size);
          items[i].data_offset = buf->addr - (u32)hdr;
        }
        buf->addr += items[i].size;
      } else {
        items[i].attr.removed = 1;
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006d3ce0
void NuFilePakRelocate(void *hdr_ptr, void *dest) {
  fpk_err = 0;
  NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
  NuMemCpy((unsigned char *)dest, (unsigned char *)hdr_ptr, hdr->file_size);
}

// FUNCTION: LEGOBATMAN 0x006d3d10
i32 NuFilePakGetItemInfo(void *hdr_ptr, i32 item_handle, void **addr,
                         i32 *size) {
  NUFILEPAKHDR *hdr;
  NUFILEPAKITEM *item;

  fpk_err = 0;
  hdr = (NUFILEPAKHDR *)hdr_ptr;
  item_handle -= 1;
  if (item_handle >= 0 && item_handle < hdr->item_count) {
    item = GetItems(hdr);
    item = &item[item_handle];
    if (!item->attr.removed) {
      if (addr != NULL)
        *addr = (void *)((char *)hdr_ptr + item->data_offset);
      if (size != NULL)
        *size = item->size;
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d3d90
i32 NuFilePakSetItemRequired(void *hdr_ptr, i32 item_handle, i32 required) {
  fpk_err = 0;
  NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
  --item_handle;
  if (item_handle >= 0 && item_handle < hdr->item_count) {
    NUFILEPAKITEM *items = GetItems(hdr);
    items = &items[item_handle];
    if (!items->attr.removed)
      items->attr.required = required;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006d3e00
u32 NuFilePakGetSize(void *hdr_ptr) {
  fpk_err = 0;
  NUFILEPAKHDR *hdr = (NUFILEPAKHDR *)hdr_ptr;
  return hdr->file_size;
}

// FUNCTION: LEGOBATMAN 0x006dceb0
void NuDatClose(NUDATHDR *header) {
  for (int index = 0; index < 8; ++index) {
    if (header->open_files[index].dat_file != 0)
      NuFileClose(header->open_files[index].dat_file);
    if (header->open_files[index].info_idx >= 0)
      g_nuFileUnk0ae3f80[header->open_files[index].info_idx].i24 = 0;
  }
  if (header->unknown != 0)
    NuMemFreeFn(header, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp", 0xf4c);
}

// FUNCTION: LEGOBATMAN 0x006dcf10
i32 NuFilePakGetItem(void *hdr_ptr, char *item_name) {
  char buf[256];
  NUFILEPAKITEM *items;
  NUFILEPAKHDR *hdr;
  i32 j;
  u32 i;

  hdr = (NUFILEPAKHDR *)hdr_ptr;
  NuStrCpy(buf, item_name);
  for (j = 0; j < NuStrLen(item_name); j++) {
    if (buf[j] == '/')
      buf[j] = '\\';
    else if (buf[j] == '\\')
      buf[j] = '/';
  }
  fpk_err = 0;
  items = GetItems(hdr);
  for (i = 0; i < hdr->item_count; i++) {
    if (NuStrICmp((char *)hdr + items[i].name_offset, item_name) == 0) {
      if (items[i].attr.removed)
        return 0;
      return i + 1;
    }
    if (NuStrICmp((char *)hdr + items[i].name_offset, buf) == 0) {
      if (items[i].attr.removed)
        return 0;
      return i + 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006de800
int NuMemFileRead(int file, void *buf, int size) {
  if (file >= 0x800)
    return NuDatFileRead(file, buf, size);
  file -= 0x400;
  size = ((NuFileUnk0afa0a8 *)memfiles)[file].end -
                     ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + 1 <
                 size
             ? ((NuFileUnk0afa0a8 *)memfiles)[file].end -
                   ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + 1
             : size;
  if (size != 0) {
    memcpy(buf, (void *)((NuFileUnk0afa0a8 *)memfiles)[file].i8, size);
    ((NuFileUnk0afa0a8 *)memfiles)[file].i8 =
        ((NuFileUnk0afa0a8 *)memfiles)[file].i8 + size;
  }
  return size;
}

// FUNCTION: LEGOBATMAN 0x006e0830
void *NuFileLoad(char *filepath) {
  int buffering;
  int file;
  int size;
  void *buf;

  buffering = nufile_buffering_enabled;
  buf = NULL;
  nufile_buffering_enabled = 0;
  file = NuFileOpen(filepath, 0);
  if (file != 0) {
    size = (int)NuFileOpenSize(file);
    if (size > 0) {
      buf = NuMemAllocFn(size, SOURCE_DIR "\\nu2api\\nucore\\nufile_gen.cpp",
                         0x82a);
      if (buf != NULL)
        NuFileRead(file, buf, size);
    }
    NuFileClose(file);
  }
  nufile_buffering_enabled = buffering;
  return buf;
}

// FUNCTION: LEGOBATMAN 0x006e08b0
extern "C" int NuFileLoadBuffer(char *filepath, void *buf, int buf_size) {
  int file;
  int loaded;

  nufile_lasterror = 0;
  loaded = 0;
  if (curr_dat != 0) {
    loaded = NuDatFileLoadBuffer(curr_dat, filepath, buf, buf_size);
    if (nufile_lasterror == -1)
      return 0;
  }
  if (loaded == 0) {
    if (NuFileExists(filepath)) {
      file = NuFileOpen(filepath, 0);
      if (file != 0) {
        if (nufile_try_packed) {
          loaded = NuPPLoadBuffer(file, buf, buf_size);
        } else {
          loaded = (int)NuFileOpenSize(file);
          if (loaded <= buf_size && loaded != 0) {
            while (NuFileRead(file, buf, loaded) < 0) {
              Unk_006d24d0();
              while (NuFileSeek(file, 0, 0) < 0)
                Unk_006d24d0();
            }
          } else {
            nufile_lasterror = -1;
            loaded = 0;
          }
        }
        NuFileClose(file);
      } else {
        nufile_lasterror = -3;
      }
    } else {
      nufile_lasterror = -2;
    }
  }
  return loaded;
}

// FUNCTION: LEGOBATMAN 0x006e0a10
int NuFileLoadBufferVP(char *filepath, VARIPTR *buf, VARIPTR *buf_end) {
  int len;

  len = NuFileLoadBuffer(filepath, buf->void_ptr, buf_end->addr - buf->addr);
  buf->addr += len;
  return len;
}

// FUNCTION: LEGOBATMAN 0x006e0a40
int NuFileCopyEx(char *dst, char *src, void *buf, int buf_size) {
  int in;
  int out;
  int size;
  int n;
  int total;

  total = 0;
  in = NuFileOpen(src, 0);
  out = NuFileOpen(dst, 1);
  if (in != 0) {
    if (out != 0) {
      size = (int)NuFileOpenSize(in);
      if (size != 0) {
        do {
          n = NuFileRead(in, buf, size < buf_size ? size : buf_size);
          NuFileWrite(out, buf, n);
          total += n;
          size -= n;
        } while (size != 0);
      }
    }
    NuFileClose(in);
  }
  if (out != 0)
    NuFileClose(out);
  return total;
}

// FUNCTION: LEGOBATMAN 0x006de860
int NuFileRead(int file, void *buf, int size) {
  FILEINFO *info;
  int bytes_read;
  char *char_buf;
  int available;

  if (file >= 0x2000)
    return Unk006d2f80(file, buf, size);
  if (file >= 0x1000)
    return 0;
  if (file >= 0x400)
    return NuMemFileRead(file, buf, size);
  file -= 1;
  info = &file_info[file];
  if (info->use_buf) {
    if (info->buf == 0)
      AquireFileBuffer(info);
    bytes_read = 0;
    char_buf = (char *)buf;
    while (size > 0) {
      if (info->pos >= info->file_len)
        return bytes_read;
      if (info->pos < info->buf_start ||
          info->pos >= info->buf_start + info->buf_len) {
        if (info->pos != info->file_pos) {
          NuPSFileLSeek(info->handle, info->pos, 0);
          info->file_pos = info->pos;
        }
        info->buf_len = NuPSFileRead(info->handle, info->buf->data, 0x400);
        info->buf_start = info->file_pos;
        info->file_pos += info->buf_len;
      }
      available = info->buf_len + (int)(info->buf_start - info->pos) < size
                      ? info->buf_len + (int)(info->buf_start - info->pos)
                      : size;

      if (available != 0)
        memcpy(char_buf,
               (char *)info->buf + (int)(info->pos - info->buf_start) + 8,
               available);
      char_buf += available;
      bytes_read += available;
      size -= available;
      info->pos += available;
    }
    return bytes_read;
  }
  return NuPSFileRead(file, buf, size);
}

// Reads size bytes at offset; returns 0 without reading for an LSN-mode file
// when both are sector (0x800) aligned.
// FUNCTION: LEGOBATMAN 0x006de9e0
int Unk006de9e0(int file, void *buf, int size, int offset) {
  int read = 0;
  if (nufile_lsn_allowed && file_info[file - 1].unused && !(size & 0x7ff) &&
      !(offset & 0x7ff)) {
    // sector-aligned LSN read: compiled out on PC
  } else {
    NuFileSeek(file, offset, 0);
    read = NuFileRead(file, buf, size);
  }
  return read;
}

// FUNCTION: LEGOBATMAN 0x006dea40
f32 NuFileReadFloat(int file) {
  f32 value;
  NuFileRead(file, &value, sizeof(f32));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006dea60
i32 NuFileReadInt(int file) {
  i32 value;
  NuFileRead(file, &value, sizeof(i32));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006dea80
u32 NuFileReadUnsignedInt(int file) {
  u32 value;
  NuFileRead(file, &value, sizeof(u32));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deaa0
i16 NuFileReadShort(int file) {
  i16 value;
  NuFileRead(file, &value, sizeof(i16));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deac0
u16 NuFileReadUnsignedShort(int file) {
  u16 value;
  NuFileRead(file, &value, sizeof(u16));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deae0
i8 NuFileReadChar(int file) {
  i8 value = 0;
  NuFileRead(file, &value, sizeof(i8));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deb00
u8 NuFileReadUnsignedChar(int file) {
  u8 value = 0;
  NuFileRead(file, &value, sizeof(u8));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deb20
u16 NuFileReadWChar(int file) {
  i16 value = 0;
  NuFileRead(file, &value, sizeof(u16));
  return value;
}

// FUNCTION: LEGOBATMAN 0x006deb50
char NuFilePeekCharUnk006deb50(int file) {
  char c = 0;

  if (NuFileRead(file, &c, 1) <= 0)
    return -1;
  NuFileSeek(file, -1, 1);
  return c;
}

// FUNCTION: LEGOBATMAN 0x006deb90
int NuFileBeginBlkRead(int file, int expected_tag) {
  int index = blkcnt++;
  __int64 position = NuFilePos(file);
  if (index > 1 && position >= nufile_blkinfo[index - 1].position +
                                   nufile_blkinfo[index - 1].size) {
    --blkcnt;
    return 0;
  }
  nufile_blkinfo[index].position = NuFilePos(file);
  NuFileRead(file, &nufile_blkinfo[index], 8);
  if (nufile_blkinfo[index].size < 0)
    nufile_blkinfo[index].size = -nufile_blkinfo[index].size;
  if (expected_tag != 0 && expected_tag != nufile_blkinfo[index].tag)
    Unk006d24b0();
  return nufile_blkinfo[index].tag;
}

// FUNCTION: LEGOBATMAN 0x006dec40
int NuFileAlignRead(int file, int mask) {
  int count = 0;
  __int64 position = NuFilePos(file);
  while ((position & mask) != 0) {
    ++position;
    ++count;
    char value = 0;
    NuFileRead(file, &value, 1);
  }
  return count;
}

// FUNCTION: LEGOBATMAN 0x006decb0
int NuDatFileLoadBuffer(NUDATHDR *dat, char *name, void *dest, int buf_size) {
  int file;
  int size;

  nufile_lasterror = 0;
  file = NuDatFileOpen(dat, name, 0);
  if (file != 0) {
    if (dat->mode == 3) {
      while (NuFileStatus(file) != 0) {
      }
    }
    if (g_nuFileUnk0ae3f80[file - 0x800].i28 != 0)
      size = g_nuFileUnk0ae3f80[file - 0x800].i1c;
    else
      size = g_nuFileUnk0ae3f80[file - 0x800].i18;
    if (size <= buf_size && size != 0) {
      while (NuDatFileRead(file, dest, size) < 0) {
        Unk_006d24d0();
        while (NuDatFileSeek(file, 0, 0) < 0)
          Unk_006d24d0();
      }
      if (dat->mode == 3) {
        while (NuFileStatus(file) != 0) {
        }
      }
      NuFileClose(file);
      return size;
    }
    if (size != 0)
      nufile_lasterror = -1;
    NuFileClose(file);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006de270
int NuDatFileRead(int file, void *buf, int size) {
  NuFileUnk0ae3f80 *info;
  NUDATOPENFILEINFO *open_file;
  int total_read;
  int bytes_read;

  file -= 0x800;
  info = &g_nuFileUnk0ae3f80[file];
  open_file = &((NUDATOPENFILEINFO *)info->p0)[info->i20 + 3];

  if (info->i28 == 2) {
    total_read = 0;
    while (size != 0) {
      if (decode_buffer_left == 0) {
        NuDatFileDecodeNext();
        if (read_buffer_size == read_buffer_decoded_size)
          memcpy(decode_buffer, read_buffer, read_buffer_size);
        else
          ExplodeBufferNoHeader(read_buffer, decode_buffer, read_buffer_size,
                                read_buffer_decoded_size);
        decode_buffer_pos = 0;
        decode_buffer_left = read_buffer_decoded_size;
      }
      bytes_read = size < decode_buffer_left ? size : decode_buffer_left;
      memcpy(buf, decode_buffer + decode_buffer_pos, bytes_read);
      buf = (void *)((char *)buf + bytes_read);
      decode_buffer_pos += bytes_read;
      decode_buffer_left -= bytes_read;
      size -= bytes_read;
      total_read += bytes_read;
    }
    return total_read;
  }

  if (info->i10 != open_file->pos) {
    NuFileSeek(open_file->dat_file, info->i10, 0);
    open_file->pos = info->i10;
  }
  bytes_read = size < (0 > info->i18 + info->i8 - info->i10
                           ? 0
                           : info->i18 + info->i8 - info->i10)
                   ? size
                   : (0 > info->i18 + info->i8 - info->i10
                          ? 0
                          : info->i18 + info->i8 - info->i10);
  if (bytes_read != 0) {
    total_read = NuFileRead(open_file->dat_file, buf, bytes_read);
    if (total_read >= 0) {
      info->i10 += total_read;
      open_file->pos = info->i10;
      return total_read;
    }
    return total_read;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006deec0
NUDATHDR *NuDatOpenEx(char *filepath, VARIPTR *buf, int *size_out, short mode) {
  char name[256];
  int file;
  int read_buf[2];
  __int64 offset;
  int size;
  int len;
  int i;
  NUDATHDR *hdr;
  VARIPTR p;
  int buffering;

  buffering = nufile_buffering_enabled;
  file = NuFileOpenDF(filepath, mode, NULL, 0);
  if (file != 0) {
    if (mode == 3) {
      while (NuFileStatus(file) != 0) {
      }
    }
    if (datsys_offset != 0)
      NuFileSeek(file, datsys_offset, 0);
    while (NuFileRead(file, read_buf, 8) < 0) {
      Unk_006d24d0();
      while (NuFileSeek(file, datsys_offset, 0) < 0)
        Unk_006d24d0();
    }
    if (mode == 3) {
      while (NuFileStatus(file) != 0) {
      }
    }
    offset = read_buf[0];
    if (offset < 0)
      offset *= -0x100;
    offset += datsys_offset;
    while (NuFileSeek(file, offset, 0) < 0)
      Unk_006d24d0();
    if (mode == 3) {
      while (NuFileStatus(file) != 0) {
      }
    }
    (*(NUFILEDEVICE **)&g_unk0099f288)
        ->format_name_fn((*(NUFILEDEVICE **)&g_unk0099f288), name, filepath,
                         0x100);
    len = (NuStrLen(name) + 0x10) & ~0xf;
    size = read_buf[1] + len + sizeof(NUDATHDR);
    if (buf != NULL) {
      hdr = (NUDATHDR *)((buf->addr + 0xf) & ~0xf);
      buf->addr += size;
      if (size_out != NULL)
        *size_out = size;
      hdr->unknown = 0;
    } else {
      hdr = NULL;
    }
    if (hdr == NULL) {
      Unk006d24b0();
      NuFileClose(file);
    } else {
      p.addr = (unsigned int)hdr + sizeof(NUDATHDR) + len;
      hdr->name = (char *)(hdr + 1);
      NuStrCpy(hdr->name, name);
      while (NuFileRead(file, p.void_ptr, read_buf[1]) < 0) {
        Unk_006d24d0();
        while (NuFileSeek(file, offset, 0) < 0)
          Unk_006d24d0();
      }
      if (mode == 3) {
        while (NuFileStatus(file) != 0) {
        }
      }
      hdr->version = p.u32_ptr[0];
      hdr->file_count = p.u32_ptr[1];
      p.addr += 8;
      hdr->file_info = (NUDATFILEINFO *)p.void_ptr;
      p.addr += hdr->file_count * sizeof(NUDATFILEINFO);
      hdr->tree_node_count = *p.u32_ptr;
      p.addr += 4;
      hdr->file_tree = (NUDFNODE *)p.void_ptr;
      p.addr += hdr->tree_node_count * sizeof(NUDFNODE);
      hdr->leaf_names_len = *p.u32_ptr;
      p.addr += 4;
      hdr->leaf_names = p.char_ptr;
      for (i = 0; i < hdr->tree_node_count; i++)
        hdr->file_tree[i].name += (unsigned int)p.addr;
      hdr->file_tree[0].name = NULL;
      p.addr += hdr->leaf_names_len;
      hdr->hash_idxs = NULL;
      hdr->hash_count = 0;
      hdr->hashes_len = 0;
      hdr->hashes = NULL;
      if (hdr->version <= -2) {
        hdr->hash_idxs = p.u32_ptr;
        p.addr += hdr->file_count * 4;
        hdr->hash_count = *p.u32_ptr;
        p.addr += 4;
        hdr->hashes_len = *p.u32_ptr;
        p.addr += 4;
        hdr->hashes = p.char_ptr;
        for (i = 0; i < hdr->hash_count; i++) {
          p.addr += NuStrLen(p.char_ptr) + 1;
          if (p.addr & 1)
            p.addr++;
          p.addr += 2;
        }
        p.void_ptr = hdr->file_tree;
        NuMemCpy(p.u8_ptr, (unsigned char *)hdr->hash_idxs,
                 hdr->file_count * 4);
        hdr->hash_idxs = p.u32_ptr;
        p.addr += hdr->file_count * 4;
        if (hdr->hashes_len != 0) {
          hdr->hashes = p.char_ptr;
          NuMemCpy(p.u8_ptr, (unsigned char *)hdr->hashes, hdr->hashes_len);
          p.addr += hdr->hashes_len;
        }
        buf->addr = p.addr;
        hdr->file_tree = NULL;
        hdr->tree_node_count = 0;
        hdr->leaf_names_len = 0;
        hdr->leaf_names = NULL;
      }
      for (i = 0; i < 8; i++) {
        hdr->open_files[i].info_idx = -1;
        hdr->open_files[i].dat_file = 0;
        hdr->open_files[i].pos = 0;
      }
      hdr->open_files[0].dat_file = file;
      hdr->open_files[0].pos = 0;
      hdr->mode = mode;
      hdr->unknown2 = 0;
      nufile_buffering_enabled = buffering;
      return hdr;
    }
  } else {
    hdr = NULL;
  }
  nufile_buffering_enabled = buffering;
  return hdr;
}

// FUNCTION: LEGOBATMAN 0x006df610
nudathdr_s *NuDatOpen(char *filepath, variptr_u *buf, i32 *unused) {
  return (nudathdr_s *)NuDatOpenEx(filepath, buf, unused, 0);
}

// FUNCTION: LEGOBATMAN 0x006e0b10
int NuFileCopy(char *dst, char *src) {
  char buf[0x400];

  return NuFileCopyEx(dst, src, buf, 0x400);
}

// Mac NuFileSmallFileManager::Init(char const *, variptr_u *, variptr_u).
// FUNCTION: LEGOBATMAN 0x006e1b40
void NuFileSmallFileManagerInit(char *filepath, VARIPTR *buf, VARIPTR buf_end) {
  int i;

  g_nuFileUnk0b038a4 =
      (int)NuFilePakLoadKeyPrePad(filepath, buf, buf_end, 1, 0, 0, 0);
  for (i = 0; i < 256; i++) {
    int *p = &g_nuFileUnk0b00878[i].i0;
    p[0] = -1;
    p[1] = -1;
    p[2] = -1;
    p[3] = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x006e0b60
void *NuFilePakLoadKeyPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                             i32 alignment, unsigned char *key, u32 key_len,
                             i32 pre_pad) {
  NUFILEPAKHDR *hdr;
  i32 len;
  u32 stored_sum;

  fpk_err = 0;
  if (alignment > 0x2000) {
    Unk_006d24d0();
    fpk_err = 5;
    return NULL;
  }
  alignment = alignment > 4 ? alignment : 4;
  buf->addr = (buf->addr + alignment - 1) & ~(alignment - 1);
  hdr = (NUFILEPAKHDR *)buf->void_ptr;
  len = NuFileLoadBuffer(filepath, hdr, buf_end.addr - buf->addr);
  buf->addr += len;
  if (len == 0) {
    fpk_err = 1;
    return NULL;
  }
  if (len != hdr->file_size) {
    Unk_006d24d0();
    fpk_err = 5;
    return NULL;
  }

  switch (hdr->type) {
  case 0x12345678:
    break;
  case 0x12345679:
    stored_sum = hdr->checksum;
    hdr->checksum = 0;
    if (stored_sum != CalcChecksum(hdr, len)) {
      Unk_006d24d0();
      fpk_err = 3;
      return NULL;
    }
    break;
  case 0x1234567a:
    stored_sum = hdr->checksum;
    hdr->checksum = 0;
    if (stored_sum != CalcChecksum(hdr, len)) {
      Unk_006d24d0();
      fpk_err = 3;
      return NULL;
    }
    if ((hdr->flags & 1) != 0) {
      if (key != NULL) {
        DecryptData(hdr, len, key, key_len);
        stored_sum = hdr->decrypted_checksum;
        hdr->decrypted_checksum = 0;
        if (stored_sum == CalcChecksum(hdr, len))
          break;
      }
      Unk_006d24d0();
      fpk_err = 6;
      return NULL;
    }
    break;
  default:
    Unk_006d24d0(hdr->type);
    fpk_err = 4;
    return NULL;
  }

  if (pre_pad != 0) {
    NUFILEPAKITEM *items = GetItems(hdr);
    u32 end;
    u32 i;

    end =
        (((u32)hdr + items[0].data_offset + pre_pad + items[0].alignment - 1) &
         ~(items[0].alignment - 1)) +
        items[0].size;
    for (i = 1; i < hdr->item_count; i++) {
      end = ((end + pre_pad + items[i].alignment - 1) &
             ~(items[i].alignment - 1)) +
            items[i].size;
    }
    if (end >= buf_end.addr) {
      fpk_err = 7;
      return NULL;
    }
    buf->addr = end;
    for (i = hdr->item_count; i != 0;) {
      unsigned char *src;
      unsigned char *dst;

      i--;
      src = (unsigned char *)hdr + items[i].data_offset;
      dst =
          (unsigned char *)((end - items[i].size) & ~(items[i].alignment - 1));
      NuMemCpy(dst, src, items[i].size);
      items[i].data_offset += dst - src;
      end = (u32)dst - pre_pad;
    }
  }
  return hdr;
}

// FUNCTION: LEGOBATMAN 0x006e0d90
void *NuFilePakLoadKey(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                       i32 alignment, unsigned char *key, u32 key_len) {
  return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, key, key_len,
                                0);
}

// FUNCTION: LEGOBATMAN 0x006e0dc0
void *NuFilePakLoad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                    i32 alignment) {
  return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x006e0df0
void *NuFilePakLoadPrePad(char *filepath, VARIPTR *buf, VARIPTR buf_end,
                          i32 alignment, i32 pre_pad) {
  return NuFilePakLoadKeyPrePad(filepath, buf, buf_end, alignment, 0, 0,
                                pre_pad);
}
