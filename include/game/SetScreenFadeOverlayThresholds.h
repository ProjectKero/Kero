#ifndef _GAME_SETSCREENFADEOVERLAYTHRESHOLDS
#define _GAME_SETSCREENFADEOVERLAYTHRESHOLDS

#include <dolphin/types.h>
#include "game/ScreenFadeOverlay.h"

/* Arms `overlay` to lerp from `colorStart` to `colorEnd` over `duration`,
 * drawn at depth `z` (see game/SetScreenFadeOverlayThresholds.c). Callers
 * copy their .rodata color constants into stack-local Color4fs and pass
 * those locals' addresses. */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, Color4f *colorStart, Color4f *colorEnd, f32 duration, f32 z);

#endif
