#ifndef GAME_FN_80040644
#define GAME_FN_80040644

#include <dolphin/types.h>
#include "game/MotionSweep.h"

/* Sets up the query frame (g_sweepQuery's box and axes) for the sweep along
 * the `count` points at `path`. */
void fn_80040644(MotionSweep *sweep, u8 *path, s32 arg2, u16 count);

#endif
