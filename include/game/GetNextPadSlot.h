#ifndef GAME_GETNEXTPADSLOT
#define GAME_GETNEXTPADSLOT

#include <dolphin/types.h>
#include "game/UpdateVsArenaSetupState.h"

/*
 * VS Arena ENTRY screen's "cycle to next controller/COM assignment"
 * helper (state 0/1's L/R or D-pad input, VsArenaStateCluster.c). Given
 * the current per-player `padSlot` cursor value (0-3 = a real physical
 * controller port index into `state->pads[]`, 5 = "COM"), returns the
 * next value in the cycle 0->1->2->3->5->0->..., skipping any physical
 * port that isn't actually connected this frame (state->pads[i] is
 * NULL, or its PADStatus.err reads PAD_ERR_NO_CONTROLLER) - see game/
 * GetConnectedPadSlot.h's own comment for that connectivity check.
 */
s32 GetNextPadSlot(VsArenaSetupState *state, s32 padSlot);

#endif
