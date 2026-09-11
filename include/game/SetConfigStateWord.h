#ifndef _GAME_SETCONFIGSTATEWORD
#define _GAME_SETCONFIGSTATEWORD

#include <dolphin/types.h>

/* Real body (src/game/SetConfigStateWord.c) never reads its argument, but
 * the real caller (game/ActorEventHandlerCluster_8002AD5C.c's
 * MaybeForwardValueToDestField0x10_8, part of the batch-mined
 * MaybeForwardValueToDestField0x10_N cluster's own documented "1-arg
 * getter" shape) is disasm-confirmed to set up a real r3 argument before
 * the `bl` - same "dead-but-real parameter" pattern as
 * MaybeResetConfigStateByte just below. */
s32 MaybeGetConfigStateWord(s32 arg);

/* Real body (src/game/SetConfigStateWord.c) never reads its argument -
 * confirmed via disasm ("No argument used"). Declared with a real s32
 * parameter anyway, not void(void): both real callers (game/
 * ActorEventHandlerCluster_8002AD5C.c, game/
 * MaybeResetActorExtraDataGroup0x38.c) are disasm-confirmed to set up a
 * real r3 argument before the `bl` - the same "dead-but-real parameter"
 * pattern as Nop_80087868/MaybeReleasePoolNode/MaybeSpawnMarkerDecalSlot elsewhere in
 * this project. A trivial callee body gives zero evidence about its own
 * real arg count - only the caller's confirmed register setup does. */
void MaybeResetConfigStateByte(s32 value);

void MaybeSetConfigStateWord(s32 unused, s32 value);

#endif
