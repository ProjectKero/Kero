#ifndef _GAME_FN_800CC850
#define _GAME_FN_800CC850

#include <dolphin/types.h>

/* Still raw asm (0x594 bytes) - real 1-arg signature confirmed via direct
 * disasm of its sole caller, StopAmbientTrack (game/StopAmbientTrack.c): r3 at the
 * call site still holds the just-loaded `chanState->loadedTrackId` value
 * (an `AmbientSoundChannelState` slot's track id), never overwritten
 * between the load and the `bl` - likely stops/tears down playback of
 * that track. */
void fn_800CC850(s32 trackId);

#endif
