#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x80135250
 * @note Size: 0x28
 *
 * Tests bit `list[-1] & 7` of byte `list[-1] >> 3` in
 * record->bitFieldArray, storing the raw masked byte (0 or the tested
 * bit's value) into record->result. Read-only - unlike
 * game/ClearBitFlagInRecordArray1.c's MaybeClearBitFlagInRecordArray1,
 * this sibling never writes back to bitFieldArray.
 */
void fn_80135250(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *bits = (u8 *) record->bitFieldArray;
    s32 idx = args[-1];

    record->result = bits[idx >> 3] & (1 << (idx & 7));
}
