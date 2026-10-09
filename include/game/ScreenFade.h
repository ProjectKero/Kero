#ifndef GAME_SCREENFADE_H
#define GAME_SCREENFADE_H

#include <dolphin/types.h>
#include "game/Color4f.h"
#include "game/ScreenFadeOverlay.h"

/* Both defined in game/ScreenFadeOverlay.c (address-contiguous:
 * DrawScreenFadeOverlay 0x8013FD1C-0x8014003C, AdvanceScreenFadeOverlay
 * 0x8014003C-0x80140098 - fused into one file/header for that reason). */
/* Real 1-arg signature - flushes the shared screen-fade overlay
 * (game/FrontEnd.c/game/LevelStateUpdate.c both call it with
 * their own g_screenFadeOverlay global when its dirty byte at +0 is
 * set - the ONLY confirmed argument at every call site, safe to type as
 * ScreenFadeOverlay*). */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay);

/* Grows overlay->elapsed toward overlay->duration by delta while
 * overlay->kind is 1 or 2 - see game/ScreenFadeOverlay.c's own doc
 * comment. Every real call site project-wide passes &g_screenFadeOverlay. */
void AdvanceScreenFadeOverlay(ScreenFadeOverlay *overlay, f32 delta);

/* Always called with the shared g_screenFadeOverlay global - safe to type
 * `overlay` as ScreenFadeOverlay*. */
void SetScreenFadeOverlayEasingType(ScreenFadeOverlay *overlay, s32 easingType);

/* Arms `overlay` to lerp from `colorStart` to `colorEnd` over `duration`,
 * drawn at depth `z` (see game/SetScreenFadeOverlayThresholds.c). Callers
 * copy their .rodata color constants into stack-local Color4fs and pass
 * those locals' addresses. */
void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 kind, Color4f *colorStart, Color4f *colorEnd, f32 duration, f32 z);

#endif
