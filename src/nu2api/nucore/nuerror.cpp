// Error, warning and debug messages (saga nu2api/nucore/nuerror.cpp).

#include "common.h"
#include "nustring.h"
#include <stdarg.h>
#include <stdio.h>

struct nulst_s;

void (*nudebug_handler)(char *) = 0;
void (*nusevere_warning_handler)(char *) = 0;
nulst_s *bgProcList = 0;
void (*nuwarning_handler)(char *) = 0;
static char txt[1024] = {0};
static char *nufile = 0;
static i32 nuline = 0;
void (*nuerror_handler)(char *) = 0;
static char captxt[1024] = {0};
i32 DisableDebugMsg = 0;

typedef void (*NuErrorFunctionPtr)(char *, ...);
typedef void (*NuDebugTTYFunctionPtr)(i32, char *, ...);

void NuSetErrorMsgHandler(void (*handler)(char *)) {
  nuerror_handler = handler;
}

void NuSetWarningMsgHandler(void (*handler)(char *)) {
  nuwarning_handler = handler;
}

void NuSetSevereWarningMsgHandler(void (*handler)(char *)) {
  nusevere_warning_handler = handler;
}

void NuSetDebugMsgHandler(void (*handler)(char *)) {
  nudebug_handler = handler;
}

static void NuErrorFunction(char *format, ...) {
  va_list args;

  sprintf(captxt, "NuError - %s(%d) : ", nufile, nuline);
  va_start(args, format);
  vsprintf(txt, format, args);
  va_end(args);
  NuStrCat(captxt, txt);
  NuStrCat(captxt, "\n");
  if (nuerror_handler != 0) {
    nuerror_handler(captxt);
  }
  NuErrorPrint(captxt);
}

NuErrorFunctionPtr NuErrorProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuErrorFunction;
}

static void NuSevereWarningFunction(char *format, ...) {
  va_list args;

  sprintf(captxt, "NuSevereWarning - %s(%d) : ", nufile, nuline);
  va_start(args, format);
  vsprintf(txt, format, args);
  va_end(args);
  NuStrCat(captxt, txt);
  NuStrCat(captxt, "\n");
  if (nusevere_warning_handler != 0) {
    nusevere_warning_handler(captxt);
  }
  NuSevereWarningPrint(captxt);
}

NuErrorFunctionPtr NuSevereWarningProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuSevereWarningFunction;
}

static void NuWarningFunction(char *format, ...) {
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(captxt, "NuWarning - %s(%d) : ", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(captxt, txt);
    NuStrCat(captxt, "\n");
    if (nuwarning_handler != 0) {
      nuwarning_handler(captxt);
    }
    NuWarningPrint(captxt);
  }
}

NuErrorFunctionPtr NuWarningProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuWarningFunction;
}

static void NuDebugMsgFunction(char *format, ...) {
  char buf[1024];
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(buf, "NuDebugMsg - %s(%d) :", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(buf, txt);
    NuStrCat(buf, "\n");
    if (nudebug_handler != 0) {
      nudebug_handler(buf);
    }
    NuDebugMsgPrint(buf);
  }
}

static void NuDebugMsgFunctionTTY(i32 channel, char *format, ...) {
  va_list args;

  if (!DisableDebugMsg) {
    sprintf(captxt, "NuDebugMsg - %s(%d) :", nufile, nuline);
    va_start(args, format);
    vsprintf(txt, format, args);
    va_end(args);
    NuStrCat(txt, "\n");
    NuDebugMsgPrint(captxt);
    NuDebugMsgPrint(txt);
  }
}

NuErrorFunctionPtr NuDebugMsgProlog(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuDebugMsgFunction;
}

NuDebugTTYFunctionPtr NuDebugMsgPrologTTY(char *file, i32 line) {
  nufile = file;
  nuline = line;
  return NuDebugMsgFunctionTTY;
}
