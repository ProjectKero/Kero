#ifndef _GAME_FORWARDSIMPLEEVENT1
#define _GAME_FORWARDSIMPLEEVENT1

#include <dolphin/types.h>

/* Real 7-arg signature, confirmed via game/ForwardSimpleEvent1.c's own
 * plain-C reconstruction (True 100%, no asm needed) - see that file's
 * top comment for the full evidence trail. */
void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color);

#endif
