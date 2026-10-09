#ifndef _GAME_FRONTENDLAYOUT
#define _GAME_FRONTENDLAYOUT

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/FrontEndState.h"
#include "game/FrontEndPhase.h"

/* The front end's .data, in address order. They are separate objects, not
 * one struct: game/FrontEnd.c addresses them all off one pooled base
 * register, and a constant index into an array is added to that array's
 * own address (`addi rX, base, array; addi rX, rX, 0x10`) where a struct
 * field's offset would fold into one addi. */
/* A front-end phase, called each frame with the front-end state, the pad
 * and the frame time; returns the phase to switch to, or -1 to stay. */
typedef s32 (*FrontEndPhaseHandler)(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

extern FrontEndPhaseHandler g_frontEndPhaseHandlers[10]; /* FrontEndPhase order */

#endif
