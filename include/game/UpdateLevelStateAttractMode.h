#ifndef GAME_UPDATELEVELSTATEATTRACTMODE
#define GAME_UPDATELEVELSTATEATTRACTMODE

#include <dolphin/types.h>

/* Attract mode's running time in seconds; the menu sway takes its sine. */
extern f32 g_attractModeTime;

void UpdateLevelStateAttractMode(s32 elapsedFrames);

#endif
