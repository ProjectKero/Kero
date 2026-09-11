#ifndef _GAME_FN_8013FD1C
#define _GAME_FN_8013FD1C

#include <dolphin/types.h>

/* Real 1-arg signature - flushes the shared progress-bar/growth widget
 * (game/HubTransitionUpdate.c/game/LevelStateUpdate.c both call it with
 * their own g_colorFadeWidget widget array when its dirty byte at +0 is
 * set). game/GameBoot.c's own call site is missing this argument
 * entirely - see its own comment, a real bug tied to its own
 * lbzu-vs-lbz addressing-mode residual (the real compile's `lbzu
 * r0, g_colorFadeWidget@l(r3)` load leaves r3 holding &g_colorFadeWidget as a
 * side effect, which IS the real arg0). */
void MaybeDrawColorFadeWidget(u8 *widget);

#endif
