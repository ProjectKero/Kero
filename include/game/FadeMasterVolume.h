#ifndef _GAME_FADEMASTERVOLUME
#define _GAME_FADEMASTERVOLUME

#include <dolphin/types.h>

/* Master volume for each Options-menu volume setting. */
extern s8 g_volumeLevels[8];

void FadeSeMasterVolume(s32 volume, s32 fadeMs);
void FadeBgmMasterVolume(s32 volume, s32 fadeMs);

#endif
