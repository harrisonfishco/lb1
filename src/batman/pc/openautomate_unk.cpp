// batman/pc/, file unknown: NVIDIA's OpenAutomate client glue (oa*),
// linked between d3dCalls.cpp and nusound.cpp, in the Mac's order. Every
// entry point checks the init flag and forwards through the function table
// the OA runtime filled in. C++ (the Mac's static Cleanup is mangled), with
// the oa* API extern "C". Its own TU without common.h: ParseInitString
// takes an argument in ebx, which <xmmintrin.h> rules out. The globals are
// the Mac's file statics (local bss names; Opt paired by elimination).

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef int oaBool;
typedef double oaFloat;
typedef char oaChar;
typedef int oaOptionDataType;
typedef int oaSignalType;
union oaValue;
struct oaCommand;
struct oaNamedOption {
  int pad0[8];
  int comparison_op; // 0x20, OA_COMP_OP_INVALID (-1) after init
  int pad24[5];
};
struct oaMessage {
  int w0;
  int w4;
};
// Table order as the Mac source lists the entry points; SendSignal last.
struct oaiFunctionTable {
  int table_size;                                        // 0x00
  int (*GetNextCommand)(struct oaCommand *command);      // 0x04
  const struct oaNamedOption *(*GetNextOption)();        // 0x08
  void (*AddOption)(const struct oaNamedOption *option); // 0x0c
  void (*AddOptionValue)(const oaChar *name, oaOptionDataType type,
                         const union oaValue *value); // 0x10
  void (*AddBenchmark)(const oaChar *name);           // 0x14
  void (*AddResultValue)(const oaChar *name, oaOptionDataType type,
                         const union oaValue *value); // 0x18
  void (*StartBenchmark)();                           // 0x1c
  void (*DisplayFrame)(oaFloat t);                    // 0x20
  void (*EndBenchmark)();                             // 0x24
  void (*AddFrameValue)(const oaChar *name, oaOptionDataType type,
                        const union oaValue *value); // 0x28
  oaBool (*SendSignal)(oaSignalType signal, struct oaMessage *message,
                       void *params); // 0x2c
};
struct oaVersion {
  int major;
  int minor;
  int custom;
  int build;
};

static oaiFunctionTable FuncTable = {0};
static oaVersion PluginVersion = {0};
static oaVersion HarnessVersion = {0};
static oaiFunctionTable *(*PluginInitFunc)(const oaChar *init_str,
                                           oaVersion *plugin_version,
                                           oaVersion version) = 0;
static int InitFlag = 0;
static char *PluginPath = 0;
static char *Opt = 0;
static HMODULE PluginHandle = {0};

#define OaError(msg) (fprintf(stderr, "ERROR: %s\n", (msg)))

extern "C" const struct oaNamedOption *oaGetNextOption() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  if (FuncTable.GetNextOption)
    return FuncTable.GetNextOption();
  return 0;
}

extern "C" void oaInitOption(struct oaNamedOption *option) {
  memset(option, 0, sizeof(*option));
  option->comparison_op = -1;
}

extern "C" void oaAddOption(const struct oaNamedOption *option) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddOption)
    FuncTable.AddOption(option);
}

extern "C" void oaAddOptionValue(const oaChar *name, oaOptionDataType type,
                                 const union oaValue *value) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddOptionValue)
    FuncTable.AddOptionValue(name, type, value);
}

extern "C" void oaAddBenchmark(const oaChar *name) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddBenchmark)
    FuncTable.AddBenchmark(name);
}

extern "C" void oaAddResultValue(const oaChar *name, oaOptionDataType type,
                                 const union oaValue *value) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddResultValue)
    FuncTable.AddResultValue(name, type, value);
}

extern "C" oaBool oaSendSignal(oaSignalType signal, struct oaMessage *message,
                               void *params) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  if (FuncTable.SendSignal)
    return FuncTable.SendSignal(signal, message, params);
  return 0;
}

extern "C" void oaInitMessage(struct oaMessage *message) {
  memset(message, 0, sizeof(*message));
}

extern "C" void oaStartBenchmark() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.StartBenchmark)
    FuncTable.StartBenchmark();
}

extern "C" void oaDisplayFrame(oaFloat t) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.DisplayFrame)
    FuncTable.DisplayFrame(t);
}

extern "C" void oaEndBenchmark() {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.EndBenchmark)
    FuncTable.EndBenchmark();
}

static void Cleanup() {
  if (PluginPath) {
    free(PluginPath);
    PluginPath = NULL;
  }
  if (Opt) {
    free(Opt);
    Opt = NULL;
  }
  InitFlag = 0;
  PluginInitFunc = 0;
  memset(&FuncTable, 0, sizeof(FuncTable));
  if (PluginHandle) {
    FreeLibrary(PluginHandle);
    PluginHandle = NULL;
  }
}

// Replaces every find in str with repl, into a new malloc'd string. The
// search restarts repl's length past each hit, and strcpy_s gets the whole
// buffer size: both as shipped.
static char *ReplaceAllUnk005336f0(const char *find, const char *repl,
                                   const char *str) {
  size_t str_len = strlen(str);
  size_t find_len = strlen(find);
  size_t repl_len = strlen(repl);
  int count = 0;
  const char *p;
  for (p = strstr(str, find); p != NULL; p = strstr(p + repl_len, find))
    count++;
  size_t size = (repl_len - find_len) * count + str_len;
  char *buf = (char *)malloc(size + 1);
  char *out = buf;
  const char *cur = str;
  for (p = strstr(cur, find); p != NULL; p = strstr(cur, find)) {
    size_t n = p - cur;
    memcpy(out, cur, n);
    cur = p + find_len;
    out += n;
    memcpy(out, repl, repl_len);
    out += repl_len;
  }
  strcpy_s(out, size + 1, cur);
  return buf;
}

static int LoadPluginUnk005337f0() {
  wchar_t path[0x800];
  if (!MultiByteToWideChar(CP_UTF8, 0, PluginPath, strlen(PluginPath) + 1, path,
                           0x800)) {
    DWORD error = GetLastError();
    if (error == ERROR_INSUFFICIENT_BUFFER)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INSUFFICIENT_BUFFER\n");
    else if (error == ERROR_INVALID_FLAGS)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INVALID_FLAGS\n");
    else if (error == ERROR_INVALID_PARAMETER)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_INVALID_PARAMETER\n");
    else if (error == ERROR_NO_UNICODE_TRANSLATION)
      fprintf(stderr, "OpenAutomate MultiByteToWideChar returned error: "
                      "ERROR_NO_UNICODE_TRANSLATION\n");
    if (strlen(PluginPath) == 0)
      fprintf(stderr, "OpenAutomate PluginPath was undefined\n");
    return 0;
  }
  PluginHandle = LoadLibraryW(path);
  if (!PluginHandle) {
    fprintf(stderr, "OpenAutomate Failed loading: '%s'\n", PluginPath);
    return 0;
  }
  PluginInitFunc =
      (oaiFunctionTable * (*)(const oaChar *, oaVersion *, oaVersion))
          GetProcAddress(PluginHandle, "oaPluginInit");
  if (!PluginInitFunc) {
    OaError("Plugin does not have the correct entry point.");
    return 0;
  }
  return 1;
}

extern "C" void oaAddFrameValue(const oaChar *name, oaOptionDataType type,
                                const union oaValue *value) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return;
  }
  if (FuncTable.AddFrameValue)
    FuncTable.AddFrameValue(name, type, value);
}

extern "C" int oaGetNextCommand(struct oaCommand *command) {
  if (!InitFlag) {
    OaError("OA not initialized.");
    return 0;
  }
  int type = FuncTable.GetNextCommand(command);
  if (type == 0)
    Cleanup();
  *(int *)command = type;
  return type;
}

// Splits "path;init" (with %20 decoded) into the two buffers. The decoded
// copy leaks.
static int ParseInitStringUnk005339e0(const char *init_str, char *path,
                                      char *rest) {
  char *s = ReplaceAllUnk005336f0("%20", " ", init_str);
  size_t i;
  for (i = 0; s[i] != 0 && s[i] != ';'; i++)
    ;
  strncpy(path, s, i);
  path[i] = 0;
  if (s[i] == ';') {
    strcpy(rest, s + i + 1);
    return 1;
  }
  rest[0] = 0;
  return 1;
}

// InitFlag is stored before the copy-out: the other order shares one
// `mov eax, 1` between the store and the return.
extern "C" oaBool oaInit(const oaChar *init_str, oaVersion *version) {
  if (InitFlag) {
    OaError("oaInit() called more than once.");
    Cleanup();
    return 0;
  }
  size_t len = strlen(init_str) + 1;
  PluginPath = (char *)malloc(len);
  Opt = (char *)malloc(len);
  if (!ParseInitStringUnk005339e0(init_str, PluginPath, Opt)) {
    OaError("Couldn't parse initialization string.");
    Cleanup();
    return 0;
  }
  PluginInitFunc = NULL;
  memset(&FuncTable, 0, sizeof(FuncTable));
  if (!LoadPluginUnk005337f0()) {
    OaError("Couldn't load the plugin.");
    Cleanup();
    return 0;
  }
  HarnessVersion.major = 0;
  HarnessVersion.minor = 5;
  HarnessVersion.custom = 0;
  HarnessVersion.build = 7;
  oaiFunctionTable *table = PluginInitFunc(Opt, &PluginVersion, HarnessVersion);
  if (PluginVersion.major != 0) {
    OaError("Plugin version mismatch.");
    Cleanup();
    return 0;
  }
  if (!table || !table->GetNextCommand) {
    OaError("Plugin is misconfigured.");
    Cleanup();
    return 0;
  }
  memcpy(&FuncTable, table,
         table->table_size > sizeof(FuncTable) ? sizeof(FuncTable)
                                               : table->table_size);
  InitFlag = 1;
  *version = HarnessVersion;
  return 1;
}

float Unk_00533bd0(float value) { return log10f(value); }

int NuSoundAbs(int value) { return abs(value); }

float Unk_00533c00(float value) { return log10f(value); }

void Unk_00533c20(void) {}

void Unk_00533c30(void) {}

void Unk_00533c40(void) {}
