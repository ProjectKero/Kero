#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002862C
 * @note Size: 0x20
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read; instead uses its own target pointer from
 * `list[-4]`, cached in one local (unlike sibling
 * MaybeSetVec3FieldViaIndirectPtr0x38, which re-reads list[-4] fresh
 * before each store - a real difference between these two "identical-
 * looking" siblings, not a copy-paste oversight). Sibling to
 * MaybeSetVec3FieldViaIndirectPtr0x1C/0x30/0x38 (same shape, different
 * target offset). Writes 3 consecutive f32 fields (+0x10/+0x14/+0x18,
 * likely a Vec3) from list[-3]/list[-2]/list[-1]. Batch-mined from
 * g_actorInitValueHandlers.
 */
void MaybeSetVec3FieldViaIndirectPtr0x10(ActorEventRecord *dest, s32 *list) {
    u8 *p = (u8 *) list[-4];

    *(f32 *) (p + 0x10) = *(f32 *) &list[-3];
    *(f32 *) (p + 0x14) = *(f32 *) &list[-2];
    *(f32 *) (p + 0x18) = *(f32 *) &list[-1];
}
