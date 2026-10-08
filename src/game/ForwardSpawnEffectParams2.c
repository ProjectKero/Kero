#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/AimTinyTeeLaunch.h"
#include "game/OpAimTinyTeeLaunch.h"


/**
 * @note Address: 0x8002C00C
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to OpAddActorCode1CLaunch
 * (game/ForwardSpawnEffectParams.c) at a different target function,
 * including the dead first arg (r3 unused, real data is in r4).
 * Reached only through g_actorEventOpcodeTable, entry 264 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpAimTinyTeeLaunch(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    AimTinyTeeLaunch((void *) *(s32 *) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
