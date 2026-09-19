#ifndef GAME_GETCONNECTEDPADSLOT
#define GAME_GETCONNECTEDPADSLOT

#include <dolphin/types.h>
#include "game/UpdateVsArenaSetupState.h"

/*
 * VS Arena's "get this pad-slot index's PadSlot pointer, only if it's a
 * real connected controller" helper. `padIndex` must be in [0,3] (any
 * other value, including the header's own documented "5 = none/COM"
 * sentinel, returns NULL directly) and `state->pads[padIndex]` must be
 * non-NULL with PADStatus.err != PAD_ERR_NO_CONTROLLER (dolphin/pad.h) -
 * that err byte survives into PadSlot::rawAnalogPair's own raw copy of
 * PADStatus (analogA/analogB/err/pad, see game/GameSystem_2.c's own
 * UpdatePadSlot), landing at PadSlot+0x22.
 */
PadSlot *GetConnectedPadSlot(VsArenaSetupState *state, s32 padIndex);

#endif
