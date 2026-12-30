// Online stubs: sign-in, presence and achievements do nothing on PC.

#include "common.h"

void NuOnlineInitPS(void);
int NuOnlineHasPlayerSignedInPS(int player);
int NuOnlineHasPlayerDownloadedPS(int player);
int NuOnlineAchievementAchievedPS(int achievement, void *callback);

int NuOnlineAchievementAchievedExPS(int player, int achievement,
                                    void *callback);

void NuOnlineInit(void) { NuOnlineInitPS(); }

void NuOnlineSignInPlayer(int player) {}

int NuOnlineHasPlayerSignedIn(int player) {
  return NuOnlineHasPlayerSignedInPS(player);
}

int NuOnlineHasPlayerSignedInEx(int player) { return 0; }

int NuOnlineHasPlayerDownloaded(int player) {
  return NuOnlineHasPlayerDownloadedPS(player);
}

int NuOnlineAchievementAchieved(int achievement, void *callback) {
  return NuOnlineAchievementAchievedPS(achievement, callback);
}

int NuOnlineAchievementAchievedEx(int player, int achievement, void *callback) {
  return NuOnlineAchievementAchievedExPS(player, achievement, callback);
}

void NuOnlineSetPresenceMode(int mode) {}

void NuOnlineSetPresenceModeEx(int player, int mode) {}

void NuOnlineSetDefaultPresenceMode(int mode) {}

void NuOnlineSetContext(int context, int value) {}

void NuOnlineSetContextEx(int player, int context, int value) {}

void NuOnlineSetDefaultContext(int context, int value) {}

void NuOnlineSetProperty(int property, void *value) {}

void NuOnlineSetPropertyEx(int player, int property, void *value) {}
