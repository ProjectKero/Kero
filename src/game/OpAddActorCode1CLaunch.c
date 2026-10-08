#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/AddActorCode1CLaunch.h"
#include "game/OpAddActorCode1CLaunch.h"


/**
 * @note Address: 0x8002BD50
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Real first arg (r3) is dead - unpacks 5 trailing fields from a
 * stack-relative request block ending at `end` (r4; an s32 at -0x14, then 4
 * f32s at -0x10/-0xC/-8/-4) and forwards them to AddActorCode1CLaunch - same shape as
 * OpSetSlimyLaunchParams (game/OpSetSlimyLaunchParams.c) and
 * OpAssignResultsPlaceScaleRecords's cluster. AddActorCode1CLaunch not yet identified.
 */
void OpAddActorCode1CLaunch(ActorEventRecord *unused, void *endRaw) {
    u8 *end = (u8 *) endRaw;
    AddActorCode1CLaunch(*(Actor **) (end - 0x14), *(f32 *) (end - 0x10), *(f32 *) (end - 0xC), *(f32 *) (end - 8), *(f32 *) (end - 4));
}
