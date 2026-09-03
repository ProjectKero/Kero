#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029A40
 * @note Size: 0x28
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read; instead re-derives its own target pointer from
 * `list[-4]` (an argSlots-array value used as a raw pointer, not a
 * number), re-reading it fresh before each of the 3 stores rather than
 * caching it once (matches this project's established "retail often
 * re-reads a nested pointer field fresh each use" pattern). Writes 3
 * consecutive f32 fields (+0x38/+0x3C/+0x40, likely a Vec3) from
 * list[-3]/list[-2]/list[-1]. Batch-mined from g_actorInitValueHandlers.
 */
void MaybeSetVec3FieldViaIndirectPtr0x38(ActorEventRecord *dest, s32 *list) {
    *(f32 *) ((u8 *) list[-4] + 0x38) = *(f32 *) &list[-3];
    *(f32 *) ((u8 *) list[-4] + 0x3C) = *(f32 *) &list[-2];
    *(f32 *) ((u8 *) list[-4] + 0x40) = *(f32 *) &list[-1];
}
