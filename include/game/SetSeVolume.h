#ifndef _GAME_SETSEVOLUME
#define _GAME_SETSEVOLUME

#include <dolphin/types.h>

/* Master volume for each Options-menu volume setting. */
extern s8 g_volumeLevels[4];

void SetSeVolume(s32 level);

#endif
