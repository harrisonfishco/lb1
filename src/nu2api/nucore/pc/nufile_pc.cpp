// nu2api/nucore/pc/nufile_pc.cpp: the PC device, file, thread and time layers,
// 0x006e3050..0x006e40c0, one object in the original. __FILE__ anchor at
// 0x006e3430 (see docs/linkmap.md).

#include "../../../batman/pcsettings_unk.h"
#include "../../nufile/nupsfile.h"
#include "../common.h"
#include "../nustring.h"
#include "../nustub.h"
#include "../nuthread.h"
#include <math.h>
#include <string.h>
#include <windows.h>

// --- NuFile directory API over NuSysDir
// ---------------------------------------

// The fields of nufile_gen.cpp's NUFILEDEVICE these use.
struct NUFILEDEVICE {
  i32 id; // 0x0, 1 = no directories (NuFileOpenDir returns 0x1000), 2 = ";1"
  u8 pad4[0x22c - 4];
  i32 (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                        i32 size); // 0x22c
};
extern NUFILEDEVICE g_unk0099f4a0;

// GLOBAL: LEGOBATMAN 0x0099f6d4
NUFILEDEVICE *nudir_default_device = &g_unk0099f4a0;
// GLOBAL: LEGOBATMAN 0x0099f6f0
HANDLE g_nuPSFileHandles[33] = {
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
    INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE, INVALID_HANDLE_VALUE,
};
// LockCount of a freshly initialised section.
// GLOBAL: LEGOBATMAN 0x0099f774
LONG g_nuCritSecUnlocked = -1;
// GLOBAL: LEGOBATMAN 0x0099f820
volatile i32 g_nuPSFileCritSec = -1; // -1 until the first open
// --- NuThread ---------------------------------------------------------------

// --- NuSysDir ---------------------------------------------------------------

extern "C" void *NuMemAllocFn(int size, const char *file, int line);
extern "C" void NuMemFreeFn(void *ptr, const char *file, int line);

// One NuSysDirRead result. Times are local, one byte per field.
struct NUSYSDIRTIME_s {
  u8 second; // 0x0
  u8 minute; // 0x1
  u8 hour;   // 0x2
  u8 day;    // 0x3
  u8 month;  // 0x4
  u8 year;   // 0x5, low byte of the full year
  u8 zero;   // 0x6
};

struct NUSYSDIRENTRY_s {
  u32 mode; // 0x00, 0x100 read, 0x180 read-only (sic), +0x2000 directory
  u8 pad4[8 - 4];
  u32 size; // 0x08
  u8 pad0c;
  NUSYSDIRTIME_s created; // 0x0d
  u8 pad14;
  NUSYSDIRTIME_s accessed; // 0x15
  u8 pad1c;
  NUSYSDIRTIME_s written; // 0x1d
  u32 u24;                // 0x24
  u8 pad28[0x40 - 0x28];
  char name[MAX_PATH]; // 0x40
};
// GLOBAL: LEGOBATMAN 0x00b03970
HANDLE nusysdir_handles[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b039b0
LARGE_INTEGER g_nuTimeFrequency = {0};
// GLOBAL: LEGOBATMAN 0x00b039b8
volatile CRITICAL_SECTION g_nuCritSecs[12] = {0};
// GLOBAL: LEGOBATMAN 0x00b03c70
extern WIN32_FIND_DATAA nusysdir_finddata[16];

// GLOBAL: LEGOBATMAN 0x00b058d4
static int g_nuFileEarlyInit = 0;
// GLOBAL: LEGOBATMAN 0x00b058d8
i32 nusysdir_count = 0;
// GLOBAL: LEGOBATMAN 0x00b058dc
volatile i32 g_nuCritSecCount = 0;
// GLOBAL: LEGOBATMAN 0x00b058e0
char *nusysdir_names[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b05920
u8 g_nuThreadUsed[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b05930
int bgProcInitialised = 0;

// GLOBAL: LEGOBATMAN 0x00b05478
extern CRITICAL_SECTION g_nuFileCritSec;

// FUNCTION: LEGOBATMAN 0x006e3050
void NuFileInitEarly(void) {
  if (!g_nuFileEarlyInit) {
    InitializeCriticalSection(&g_nuFileCritSec);
    g_nuFileEarlyInit = 1;
  }
}

int NuFileExistQuiet(char *name);

// FUNCTION: LEGOBATMAN 0x006e3070
int NuFileExists(char *name) { return NuFileExistQuiet(name); }

// saga NUFILE_DEVICE
struct nudev_s {
  u8 pad00[0xc];
  i32 present;       // 0x0c
  u8 pad10[0x24];    // 0x10
  char name[16];     // 0x34
  u8 pad44[8];       // 0x44
  char root[32];     // 0x4c
  char desc[64];     // 0x6c
  char cur_dir[128]; // 0xac
};

char *NuStrStr(char *haystack, const char *needle);
int NuStrNICmp(const char *a, const char *b, int n);
void NuFileUpCase(struct NUFILEDEVICE *device, char *filepath);
void NuFileReldirFix(struct NUFILEDEVICE *device, char *path);

// FUNCTION: LEGOBATMAN 0x006e3080
i32 DEV_FormatName(nudev_s *device, char *formatted_name, char *path,
                   i32 buf_size) {
  char buf[512];
  i32 device_name_len;
  char *subpath;

  device_name_len = NuStrLen(device->name);
  if (NuStrStr(path, ":")) {
    NuStrCpy(buf, path);
  } else if (NuStrNICmp(path, device->name, device_name_len) == 0) {
    subpath = &path[NuStrLen(device->name)];
    if (*subpath == '\\' || *subpath == '/') {
      NuStrCpy(buf, path);
    } else {
      NuStrCpy(buf, device->root);
      NuStrCat(buf, device->cur_dir);
      NuStrCat(buf, subpath);
    }
  } else {
    NuStrCpy(buf, device->root);
    NuStrCat(buf, device->cur_dir);
    NuStrCat(buf, path);
  }
  NuFileUpCase((struct NUFILEDEVICE *)device, buf + NuStrLen(device->root));
  NuFileReldirFix((struct NUFILEDEVICE *)device, buf);
  if (NuStrLen(buf) < buf_size) {
    NuStrCpy(formatted_name, buf);
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e31d0
i32 DEVCDDVDROM_Interrogate(nudev_s *dev) {
  dev->present = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e31e0
i32 DEVHOST_Interrogate(nudev_s *dev) {
  dev->present = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e31f0
i32 DEVMEMORYCARD_Interrogate(nudev_s *dev) {
  dev->present = 1;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e3200
void NuFileSetBadGameDisc(void) {}

// FUNCTION: LEGOBATMAN 0x006e3210
i32 NuFileCheckBadGameDiscStatus(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x006e3220
i32 getpointer(void) {
  i32 i;
  for (i = 0; i < 64; i++) {
    if (g_nuPSFileHandles[i] == INVALID_HANDLE_VALUE)
      return i;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x006e3240
i32 NuPSFileClose(i32 fh) {
  BOOL ok = CloseHandle(g_nuPSFileHandles[fh]);
  g_nuPSFileHandles[fh] = INVALID_HANDLE_VALUE;
  return ok == FALSE;
}

// FUNCTION: LEGOBATMAN 0x006e3270
i32 NuPSFileRead(i32 fh, void *buf, i32 size) {
  DWORD read = 0;
  ReadFile(g_nuPSFileHandles[fh], buf, size, &read, NULL);
  return read;
}

// FUNCTION: LEGOBATMAN 0x006e32b0
i32 NuPSFileWrite(i32 fh, void *buf, i32 size) {
  DWORD written = 0;
  if (WriteFile(g_nuPSFileHandles[fh], buf, size, &written, NULL))
    return written;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e32f0
__int64 NuPSFileLSeek(i32 fh, __int64 offset, i32 whence) {
  LARGE_INTEGER dist;
  LARGE_INTEGER pos;
  DWORD method;

  switch (whence) {
  case 0:
    method = FILE_BEGIN;
    break;
  case 1:
    method = FILE_CURRENT;
    break;
  default:
    method = FILE_END;
    break;
  }
  pos.QuadPart = 0;
  dist.QuadPart = offset;
  if (SetFilePointerEx(g_nuPSFileHandles[fh], dist, &pos, method))
    return pos.QuadPart;
  return -1;
}

// Mac order after NuPSFileLSeek: NuPSFileInitDevices, NuFileSetAppDirectory,
// NuFileGetAppDirectory, NuFileRename.

// FUNCTION: LEGOBATMAN 0x006e3360
void NuPSFileInitDevices(i32 unused0, i32 unused1, i32 unused2) {}

// GLOBAL: LEGOBATMAN 0x00b03ad8
extern "C" char g_nuFileAppDirectory[256];

extern "C" char *strcpy(char *dst, const char *src);
#pragma intrinsic(strcpy)

// FUNCTION: LEGOBATMAN 0x006e3370
void NuFileSetAppDirectory(char *dir) { strcpy(g_nuFileAppDirectory, dir); }

// FUNCTION: LEGOBATMAN 0x006e3390
void NuFileGetAppDirectory(char *dir) { strcpy(dir, g_nuFileAppDirectory); }

// Expands a file name through the device layer (dst, src, size).
i32 NuFileFormatName(char *dst, char *src, i32 size);

// FUNCTION: LEGOBATMAN 0x006e33b0
void NuFileRename(char *to, char *from) {
  char new_name[256];
  char old_name[256];

  NuFileFormatName(old_name, from, 0x100);
  NuFileFormatName(new_name, to, 0x100);
  DeleteFileA(new_name);
  MoveFileA(old_name, new_name);
}

// FUNCTION: LEGOBATMAN 0x006e3430
i32 NuSysDirOpen(char *path) {
  char buf[200];
  i32 i;
  if (nusysdir_count == 16)
    return 0;
  for (i = 0; i < 16; i++) {
    if (nusysdir_names[i] == NULL)
      break;
  }
  if (i == 16)
    return 0;
  strcpy(buf, path);
  if (buf[strlen(buf) - 1] != '\\')
    strcat(buf, "\\");
  strcat(buf, "*.*");
  nusysdir_names[i] = (char *)NuMemAllocFn(
      strlen(buf) + 4, SOURCE_DIR "\\nu2api\\nucore\\pc\\nufile_pc.cpp", 0x22a);
  strcpy(nusysdir_names[i], buf);
  nusysdir_count++;
  nusysdir_handles[i] =
      FindFirstFileA(nusysdir_names[i], &nusysdir_finddata[i]);
  if (nusysdir_handles[i] == INVALID_HANDLE_VALUE) {
    NuMemFreeFn(nusysdir_names[i],
                SOURCE_DIR "\\nu2api\\nucore\\pc\\nufile_pc.cpp", 0x232);
    nusysdir_count--;
    nusysdir_names[i - 1] = NULL; // sic (Mac too)
    return -1;
  }
  return i;
}

// FUNCTION: LEGOBATMAN 0x006e3610
i32 NuSysDirClose(i32 dir) {
  NuMemFreeFn(nusysdir_names[dir],
              SOURCE_DIR "\\nu2api\\nucore\\pc\\nufile_pc.cpp", 0x23e);
  nusysdir_names[dir - 1] = NULL; // sic
  FindClose(nusysdir_handles[dir]);
  nusysdir_count--;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e3660
i32 NuSysDirRead(i32 dir, NUSYSDIRENTRY_s *entry) {
  FILETIME local;
  SYSTEMTIME st;
  WIN32_FIND_DATAA *data = &nusysdir_finddata[dir];
  u32 mode = 0x100;
  if (data->dwFileAttributes & FILE_ATTRIBUTE_READONLY)
    mode = 0x180;
  if (data->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
    mode += 0x2000;
  entry->mode = mode;
  entry->size = nusysdir_finddata[dir].nFileSizeLow;
  entry->u24 = 0;
  strcpy(entry->name, nusysdir_finddata[dir].cFileName);
  FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftCreationTime, &local);
  FileTimeToSystemTime(&local, &st);
  entry->created.second = (u8)st.wSecond;
  entry->created.minute = (u8)st.wMinute;
  entry->created.hour = (u8)st.wHour;
  entry->created.day = (u8)st.wDay;
  entry->created.month = (u8)st.wMonth;
  entry->created.year = (u8)st.wYear;
  entry->created.zero = 0;
  FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastWriteTime, &local);
  FileTimeToSystemTime(&local, &st);
  entry->written.second = (u8)st.wSecond;
  entry->written.minute = (u8)st.wMinute;
  entry->written.hour = (u8)st.wHour;
  entry->written.day = (u8)st.wDay;
  entry->written.month = (u8)st.wMonth;
  entry->written.year = (u8)st.wYear;
  entry->written.zero = 0;
  FileTimeToLocalFileTime(&nusysdir_finddata[dir].ftLastAccessTime, &local);
  FileTimeToSystemTime(&local, &st);
  entry->accessed.second = (u8)st.wSecond;
  entry->accessed.minute = (u8)st.wMinute;
  entry->accessed.hour = (u8)st.wHour;
  entry->accessed.day = (u8)st.wDay;
  entry->accessed.month = (u8)st.wMonth;
  entry->accessed.year = (u8)st.wYear;
  entry->accessed.zero = 0;
  if (data->dwFileAttributes == 0xffffffff)
    return 0;
  if (FindNextFileA(nusysdir_handles[dir], data) != 1)
    data->dwFileAttributes = 0xffffffff;
  return strlen(entry->name);
}

NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);
void Unk_006e25b0(i32 error); // empty in the release build

// What NuFileReadDir returns (saga saveload reads it as raw bytes).
struct NUFILEDIRTIME_s {
  u8 second; // 0x0
  u8 minute; // 0x1
  u8 hour;   // 0x2
  u8 day;    // 0x3
  u8 month;  // 0x4
  u8 pad5;
  u16 year; // 0x6
};

struct NUFILEDIRENTRY_s {
  u32 attrib;              // 0x00, 1 read, 2 write, 4 exec, 8 directory
  u32 size;                // 0x04
  NUFILEDIRTIME_s created; // 0x08
  NUFILEDIRTIME_s written; // 0x10
  char name[MAX_PATH];     // 0x18
};

// FUNCTION: LEGOBATMAN 0x006e3820
i32 NuFileCreateDir(char *path) {
  SECURITY_ATTRIBUTES sa;

  sa.bInheritHandle = TRUE;
  sa.nLength = sizeof(sa);
  sa.lpSecurityDescriptor = NULL;
  return CreateDirectoryA(path, &sa);
}

// FUNCTION: LEGOBATMAN 0x006e3850
i32 NuFileCreatePath(char *path) { return 0; }

struct NuFileInfo {
  u32 flags;
  u32 size;
  u8 created_second;
  u8 created_minute;
  u8 created_hour;
  u8 created_day;
  u8 created_month;
  i16 created_year;
  u8 second;
  u8 minute;
  u8 hour;
  u8 day;
  u8 month;
  i16 year;
  char name[1];
};

// FUNCTION: LEGOBATMAN 0x006e3860
i32 NuFileGetInfo(char *path, NuFileInfo *info) {
  WIN32_FILE_ATTRIBUTE_DATA attributes;
  SYSTEMTIME time;
  u32 flags;

  GetFileAttributesExA(path, GetFileExInfoStandard, &attributes);
  flags = (attributes.dwFileAttributes & FILE_ATTRIBUTE_ENCRYPTED) | 0x400;
  flags >>= 9;
  flags |= attributes.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY;
  flags >>= 1;
  flags |= ~(attributes.dwFileAttributes << 1) & 2;
  info->flags = flags;
  info->name[0] = 0;
  info->size = attributes.nFileSizeLow;
  FileTimeToSystemTime(&attributes.ftCreationTime, &time);
  info->created_year = (i16)time.wYear;
  info->created_month = (u8)time.wMonth;
  info->created_day = (u8)time.wDay;
  info->created_hour = (u8)time.wHour;
  info->created_minute = (u8)time.wMinute;
  info->created_second = (u8)time.wSecond;
  FileTimeToSystemTime(&attributes.ftLastWriteTime, &time);
  info->year = (i16)time.wYear;
  info->month = (u8)time.wMonth;
  info->day = (u8)time.wDay;
  info->hour = (u8)time.wHour;
  info->minute = (u8)time.wMinute;
  info->second = (u8)time.wSecond;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x006e3940
i32 NuFileDelete(char *path) { return DeleteFileA(path); }
// volatile like the count: other threads change LockCount between two reads.
// Section ids start at 1: the code's base, 0x00b039a0, is one element before
// the array and inside nusysdir_handles. NuThreadCreateCriticalSection allows a
// 13th section, which lands on g_nuFileAppDirectory.

// FUNCTION: LEGOBATMAN 0x006e3950
i32 NuThreadCreateCriticalSection(void) {
  if (g_nuCritSecCount <= 12) {
    g_nuCritSecCount++;
    InitializeCriticalSection(
        (CRITICAL_SECTION *)&g_nuCritSecs[g_nuCritSecCount - 1]);
    g_nuCritSecUnlocked = g_nuCritSecs[g_nuCritSecCount - 1].LockCount;
    return g_nuCritSecCount;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x006e39a0
void NuThreadDestroyCriticalSection(i32 cs) {}

// FUNCTION: LEGOBATMAN 0x006e39b0
void NuThreadCriticalSectionBegin(i32 cs) {
  if (cs >= 1 && cs <= 12)
    EnterCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs - 1]);
}

// FUNCTION: LEGOBATMAN 0x006e39d0
void NuThreadCriticalSectionEnd(i32 cs) {
  if (cs >= 1 && cs <= 12)
    LeaveCriticalSection((CRITICAL_SECTION *)&g_nuCritSecs[cs - 1]);
}

// FUNCTION: LEGOBATMAN 0x006e39f0
bool NuIsCriticalSectionLocked(i32 cs) {
  if (cs >= 1 && cs <= 12) {
    return g_nuCritSecs[cs - 1].LockCount != g_nuCritSecUnlocked;
  }
  return true;
}

struct nuthread_s {
  HANDLE thread;
  HANDLE signal;
};

// GLOBAL: LEGOBATMAN 0x00b03be0
nuthread_s g_nuThreads[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b03c70
WIN32_FIND_DATAA nusysdir_finddata[16] = {0};
// GLOBAL: LEGOBATMAN 0x00b05478
CRITICAL_SECTION g_nuFileCritSec = {0};
// GLOBAL: LEGOBATMAN 0x00b05498
LARGE_INTEGER g_nuTimeStart = {0};

// FUNCTION: LEGOBATMAN 0x006e3a20
i32 NuThreadCreate(LPTHREAD_START_ROUTINE func, void *param, i32 priority) {
  i32 i = -1;
  for (i32 j = 0; j < 16; j++) {
    if (g_nuThreadUsed[j] == 0) {
      i = j;
      break;
    }
  }
  if (i == -1)
    return -1;
  g_nuThreads[i].signal = CreateSemaphoreA(NULL, 0, 8, NULL);
  g_nuThreads[i].thread = CreateThread(NULL, 4, func, param, 0, NULL);
  HANDLE h = g_nuThreads[i].thread;
  switch (priority) {
  case -2:
    SetThreadPriority(h, THREAD_PRIORITY_LOWEST);
    break;
  case -1:
    SetThreadPriority(h, THREAD_PRIORITY_BELOW_NORMAL);
    break;
  case 0:
    SetThreadPriority(h, THREAD_PRIORITY_NORMAL);
    break;
  case 1:
    SetThreadPriority(h, THREAD_PRIORITY_ABOVE_NORMAL);
    break;
  case 2:
    SetThreadPriority(h, THREAD_PRIORITY_HIGHEST);
    break;
  }
  ResumeThread(g_nuThreads[i].thread);
  g_nuThreadUsed[i] = 1;
  return i;
}

// FUNCTION: LEGOBATMAN 0x006e3ad0
void NuThreadSignalSend(i32 thread) {
  ReleaseSemaphore(g_nuThreads[thread].signal, 1, NULL);
}

// FUNCTION: LEGOBATMAN 0x006e3af0
void NuThreadSignalRecieve(i32 thread) {
  WaitForSingleObject(g_nuThreads[thread].signal, INFINITE);
}

// FUNCTION: LEGOBATMAN 0x006e3b10
void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout) {
  WaitForSingleObject(g_nuThreads[thread].signal, timeout);
}

typedef struct nutime_s {
  u32 low;
  i32 high;
} NUTIME;

void NuTimeGet(NUTIME *t);
float NuTimeSeconds(NUTIME *t);

// FUNCTION: LEGOBATMAN 0x006e3b30
extern "C" unsigned int NuTimeGetTime(void) {
  NUTIME t;
  NuTimeGet(&t);
  return (unsigned int)(NuTimeSeconds(&t) * 1000.0f);
}

// Ticks since NuTimeInitPS, wrapping past the 63-bit limit.
// FUNCTION: LEGOBATMAN 0x006e3b80
void NuTimeGetTicksPS(u32 *low, u32 *high) {
  LARGE_INTEGER counter;
  QueryPerformanceCounter(&counter);
  if (counter.QuadPart > g_nuTimeStart.QuadPart) {
    counter.QuadPart -= g_nuTimeStart.QuadPart;
  } else {
    counter.QuadPart += 0x7fffffffffffffffLL - g_nuTimeStart.QuadPart;
  }
  *low = (u32)counter.QuadPart;
  *high = (u32)(counter.QuadPart >> 32);
}

// FUNCTION: LEGOBATMAN 0x006e3bf0
void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high) {
  *low = (u32)g_nuTimeFrequency.QuadPart;
  *high = (u32)(g_nuTimeFrequency.QuadPart >> 32);
}

// Samples the counter pinned to CPU 0, then restores the affinity.
// FUNCTION: LEGOBATMAN 0x006e3c10
void NuTimeInitPS(void) {
  DWORD_PTR process_mask = 1;
  DWORD_PTR system_mask = 1;
  if (!GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask))
    process_mask = 1;
  SetProcessAffinityMask(GetCurrentProcess(), 1);
  QueryPerformanceCounter(&g_nuTimeStart);
  QueryPerformanceFrequency(&g_nuTimeFrequency);
  SetProcessAffinityMask(GetCurrentProcess(), process_mask);
}

// Mac order after NuTimeInitPS: NuLanguageInitPS, NuLanguageSetPS,
// NuRegionSetPS, NuLanguageConsoleSelectable.

i32 NuPCDetermineLanguage(i32 language);

// FUNCTION: LEGOBATMAN 0x006e3c80
void NuLanguageInitPS(void) { NuPCDetermineLanguage((i32)g_PCSettings.p404); }

// FUNCTION: LEGOBATMAN 0x006e3c90
void NuLanguageSetPS(void) {}

// FUNCTION: LEGOBATMAN 0x006e3ca0
void NuRegionSetPS(void) {}

// FUNCTION: LEGOBATMAN 0x006e3cb0
i32 NuLanguageConsoleSelectable(i32 *unused) { return 1; }

// FUNCTION: LEGOBATMAN 0x006e3cc0
i32 NuFileOpenDir(char *path) {
  char buf[256];
  NUFILEDEVICE *device = NuFileGetDeviceFromPath(path);
  if (device == NULL)
    device = nudir_default_device;
  device->format_name_fn(device, buf, path, 0x100);
  if (device->id == 2)
    strcat(buf, ";1");
  if (device->id == 1)
    return 0x1000;
  i32 dir = NuSysDirOpen(buf);
  if (dir < 0)
    return 0;
  return dir + 1;
}

// FUNCTION: LEGOBATMAN 0x006e3da0
void NuFileCloseDir(i32 file) {
  if (file < 0x1000)
    NuSysDirClose(file - 1);
}

// FUNCTION: LEGOBATMAN 0x006e3df0
i32 NuFileReadDir(i32 file, NUFILEDIRENTRY_s *out) {
  NUSYSDIRENTRY_s entry;
  i32 len = 0;
  if (file >= 0x1000)
    return 0;
  i32 result = NuSysDirRead(file - 1, &entry);
  if (result > 0) {
    out->attrib = ((((((entry.mode >> 2) & 0x800) | (entry.mode & 0x100)) >> 2 |
                     (entry.mode & 0x80)) >>
                        2 |
                    (entry.mode & 0x40)) >>
                   4);
    out->size = entry.size;
    out->created.second = entry.created.second;
    out->created.minute = entry.created.minute;
    out->created.hour = entry.created.hour;
    out->created.day = entry.created.day;
    out->created.month = entry.created.month;
    out->created.year = entry.created.year + (entry.created.zero << 8);
    out->written.second = entry.written.second;
    out->written.minute = entry.written.minute;
    out->written.hour = entry.written.hour;
    out->written.day = entry.written.day;
    out->written.month = entry.written.month;
    out->written.year = entry.written.year + (entry.written.zero << 8);
    strcpy(out->name, entry.name);
    len = strlen(out->name);
  } else if (result < 0) {
    Unk_006e25b0(result);
  }
  return len;
}

// FUNCTION: LEGOBATMAN 0x006e3f60
extern "C" i32 NuPSFileOpen(char *path, i32 mode) {
  DWORD access = 0;
  DWORD disposition = 0;
  i32 fh;
  switch (mode) {
  case 0:
    access = GENERIC_READ;
    disposition = OPEN_EXISTING;
    break;
  case 1:
    access = GENERIC_WRITE;
    disposition = CREATE_ALWAYS;
    break;
  case 2:
    access = GENERIC_WRITE;
    disposition = OPEN_ALWAYS;
    break;
  }
  if (g_nuPSFileCritSec == -1)
    g_nuPSFileCritSec = NuThreadCreateCriticalSection();
  NuThreadCriticalSectionBegin(g_nuPSFileCritSec);
  fh = getpointer();
  g_nuPSFileHandles[fh] =
      CreateFileA(path, access, FILE_SHARE_READ, NULL, disposition, 0, NULL);
  NuThreadCriticalSectionEnd(g_nuPSFileCritSec);
  if (g_nuPSFileHandles[fh] == INVALID_HANDLE_VALUE)
    return -1;
  return fh;
}

// FUNCTION: LEGOBATMAN 0x006e4040
f32 Unk_006e4040(f32 x) { return (f32)tan((f64)x); }

// FUNCTION: LEGOBATMAN 0x006e4060
f32 Unk_006e4060(f32 x) { return (f32)cos((f64)x); }

// FUNCTION: LEGOBATMAN 0x006e4080
f32 Unk_006e4080(f32 x) { return (f32)sin((f64)x); }

// TCS layout, from saga-pc gamelib/util/gamelib_util_types.h
struct NetStatCounters { // size 0x10
  u32 values[4];         // 0x0
  NetStatCounters();
  void Clear();
  NetStatCounters &KeepMax(const NetStatCounters &other);
  NetStatCounters &operator+=(const NetStatCounters &other);
  NetStatCounters &operator-=(const NetStatCounters &other);
};

struct Unk_006e40a0_s {
  Unk_006e40a0_s *Get();
};

// FUNCTION: LEGOBATMAN 0x006e40a0
Unk_006e40a0_s *Unk_006e40a0_s::Get() { return this; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gamelib/net/NetStats.cpp
// FUNCTION: LEGOBATMAN 0x006e40b0
void NetStatCounters::Clear() {
  values[0] = 0;
  values[1] = 0;
  values[2] = 0;
  values[3] = 0;
}

// FUNCTION: LEGOBATMAN 0x006e40c0
void Unk_006e40c0(void *unused) {}
