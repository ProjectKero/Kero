#ifndef _GAME_LERPSCREENFADEOVERLAY
#define _GAME_LERPSCREENFADEOVERLAY

#include <dolphin/types.h>

/* Real paired-single RGBA lerp: out4 = in4 + (end4 - in4) * t. `t` is a
 * genuine 4th argument passed in f1 - every existing call site in this
 * project was dropping it entirely (a real bug, found and fixed
 * alongside this function's own landing; see game/DrawScreenFadeOverlay.c
 * and the 3 game/LevelStateUpdate*.c call sites for the fix). */
void LerpScreenFadeOverlay(f32 *out4, f32 *in4, f32 *end4, f32 t);

#endif
