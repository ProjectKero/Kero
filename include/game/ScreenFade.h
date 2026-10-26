#ifndef GAME_SCREENFADE_H
#define GAME_SCREENFADE_H

#include <dolphin/types.h>
#include "game/Color4f.h"
#include "game/ScreenFadeOverlay.h"

/* Draws the shared screen-fade overlay. FrontEnd and LevelStateUpdate
 * call it with g_screenFadeOverlay when its dirty byte at +0 is set. */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay);

/* Grows overlay->elapsed toward overlay->duration by delta while
 * overlay->kind is 1 or 2 - see ScreenFadeOverlay's own doc
 * comment. Every caller passes &g_screenFadeOverlay. */
void AdvanceScreenFadeOverlay(ScreenFadeOverlay *overlay, f32 delta);

/* Always called with the shared g_screenFadeOverlay global. */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType);

/* Arms `overlay` to lerp from `colorStart` to `colorEnd` over `duration`,
 * drawn at depth `z` (see SetScreenFadeOverlayThresholds). Callers
 * copy their .rodata color constants into stack-local Color4fs and pass
 * those locals' addresses. */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, Color4f *colorStart, Color4f *colorEnd, f32 duration, f32 z);

#endif
