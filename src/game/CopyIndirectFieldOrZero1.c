#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80029AA8
 * @note Size: 0x24
 *
 * Real logic confirmed via ground-truth disasm. `list[-1]` is a pointer;
 * if non-NULL, copies that pointer's own +0x10 field into dest->result
 * (+0x10), otherwise writes 0. Batch-mined from g_actorInitValueHandlers.
 */
void MaybeCopyIndirectFieldOrZero1(ActorEventRecord *dest, s32 *list) {
    s32 raw = list[-1];

    if (raw != 0) {
        dest->result = *(s32 *) ((u8 *) raw + 0x10);
        return;
    }
    dest->result = 0;
}
