#ifndef GAME_GETPREVPADSLOT
#define GAME_GETPREVPADSLOT

#include <dolphin/types.h>
#include "game/UpdateVsArenaSetupState.h"

/*
 * VS Arena ENTRY screen's "cycle to previous controller/COM assignment"
 * helper - the mirror-image decrement counterpart of game/GetNextPadSlot.h's
 * own next-cycle helper (same cycle 0<-1<-2<-3<-5<-0<-..., same
 * connectivity check).
 */
s32 GetPrevPadSlot(VsArenaSetupState *state, s32 padSlot);

#endif
