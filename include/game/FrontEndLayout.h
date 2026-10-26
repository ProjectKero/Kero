#ifndef _GAME_FRONTENDLAYOUT
#define _GAME_FRONTENDLAYOUT

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/FrontEndState.h"
#include "game/FrontEndPhase.h"

/* A front-end phase, called each frame with the front-end state, the pad
 * and the frame time; returns the phase to switch to, or -1 to stay. */
typedef s32 (*FrontEndPhaseHandler)(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

extern FrontEndPhaseHandler g_frontEndPhaseHandlers[10]; /* FrontEndPhase order */

#endif
