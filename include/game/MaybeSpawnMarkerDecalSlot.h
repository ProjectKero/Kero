#ifndef _GAME_MAYBESPAWNMARKERDECALSLOT
#define _GAME_MAYBESPAWNMARKERDECALSLOT

#include <dolphin/types.h>

/* Real canonical signature is 4-arg - the 3rd param is genuinely
 * unread inside the callee, but its widest real caller
 * (game/SetActorExtraDataByteField0x27.c's MaybeNotifyActorSoundEvent)
 * sets it up as a real, deliberately-loaded value. See
 * game/MaybeSpawnMarkerDecalSlot.c's own doc comment. */
s32 MaybeSpawnMarkerDecalSlot(void *arg0, void *arg1, void *unused, f32 farg0);

#endif
