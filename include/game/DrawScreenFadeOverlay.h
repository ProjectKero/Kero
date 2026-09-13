#ifndef _GAME_FN_8013FD1C
#define _GAME_FN_8013FD1C

#include <dolphin/types.h>
#include "game/ScreenFadeOverlay.h"

/* Real 1-arg signature - flushes the shared screen-fade overlay
 * (game/HubTransitionUpdate.c/game/LevelStateUpdate.c both call it with
 * their own g_screenFadeOverlay global when its dirty byte at +0 is
 * set - the ONLY confirmed argument at every call site, safe to type as
 * ScreenFadeOverlay*). game/GameBoot.c's own call site is missing this
 * argument entirely - see its own comment, a real bug tied to its own
 * lbzu-vs-lbz addressing-mode residual (the real compile's `lbzu
 * r0, g_screenFadeOverlay@l(r3)` load leaves r3 holding &g_screenFadeOverlay as a
 * side effect, which IS the real arg0). */
void DrawScreenFadeOverlay(ScreenFadeOverlay *overlay);

#endif
