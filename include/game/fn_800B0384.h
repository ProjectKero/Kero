#ifndef _GAME_FN_800B0384
#define _GAME_FN_800B0384

#include <dolphin/types.h>

/**
 * Ground/ceiling classification search over both of g_actorManager's own
 * secondary CollisionNode lists (field0x18/field0x14) - see
 * src/game/fn_800B0384.c's own doc comment for the real behavior and a
 * real struct-layout note about `outBuf`.
 */
s32 fn_800B0384(void *outBuf);

#endif
