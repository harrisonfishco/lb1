// The PC layer under nuonline.cpp.

#include "../common.h"

int NuOnlineAchievementAchievedPS(int achievement, void *callback) { return 1; }

int NuOnlineAchievementAchievedExPS(int player, int achievement,
                                    void *callback) {
  return 1;
}

void NuOnlineInitPS(void) {}

int NuOnlineSignInPlayerPS(int player) { return 0; }

int NuOnlineHasPlayerSignedInPS(int player) { return 0; }

int NuOnlineHasPlayerDownloadedPS(int player) { return 0; }
