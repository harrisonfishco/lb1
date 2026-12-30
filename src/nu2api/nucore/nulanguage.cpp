// Language and region.

#include "common.h"
#include "nuapi_unk.h"

void NuLanguageSetPS(void);
void NuRegionSetPS(void);
void NuLanguageInitPS(void);
int NuLanguageConsoleSelectable(int *available);

void NuLanguageInit(void) {
  nuapi.language = 2;
  nuapi.unk04 = 0;
  NuLanguageInitPS();
}

int NuLanguageGet(void) { return nuapi.language; }

void NuLanguageSet(int value) {
  nuapi.language = value;
  NuLanguageSetPS();
}

int NuRegionGet(void) { return nuapi.unk04; }

void NuRegionSet(int value) {
  nuapi.unk04 = value;
  NuRegionSetPS();
}

void NuLanguageInitFromConsole(int *available) {
  int i;

  nuapi.language = 2;
  nuapi.unk04 = 0;
  NuLanguageInitPS();
  if (nuapi.language == 2) {
    if (!available[2] && available[3]) {
      nuapi.language = 3;
      NuLanguageSetPS();
    }
  } else if (nuapi.language == 3) {
    if (!available[3] && available[2]) {
      nuapi.language = 2;
      NuLanguageSetPS();
    }
  }
  if (!available[nuapi.language]) {
    for (i = 0; i < 20; i++) {
      if (available[i]) {
        nuapi.language = i;
        NuLanguageSetPS();
        break;
      }
    }
  }
  NuLanguageConsoleSelectable(available);
}
