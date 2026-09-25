#ifndef _GAME_INVOKEMARKERCALLBACKA
#define _GAME_INVOKEMARKERCALLBACKA

#include <dolphin/types.h>

/* 4th param confirmed genuinely dead at at least 1 real caller
 * (game/ActorEventHandlerCluster_8002AE94.c) which deliberately loads a
 * real (non-garbage) value into it - the widest available evidence for
 * this function's true historical signature. */
void PlaySfxAtPositionA(s32 flags16, void *pos, s32 unused, f32 extraFloat);
void PlaySfxAtPositionB(s32 flags16, void *pos, f32 extraFloat);

#endif
