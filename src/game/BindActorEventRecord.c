#include <dolphin/types.h>
#include "game/BindActorEventRecord.h"
#include "game/ActorEventRecord.h"

/**
 * @note Address: 0x80134C74
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * Binds the first free ActorEventRecord in `owner`'s record array
 * (count at +0x52E, records at +0x530) to `owner`'s shared code stream
 * (+0x4), starting at `codeIndex`. The code there must be a stream
 * marker (0x2A, or 0x1F); otherwise the record is released again and
 * -1 is returned. On success the record gets its owner-relative
 * pointers, `arg0`, `arg1` and 2 are pushed onto its argument stack, and
 * the record's index is returned. Returns -1 if no record is free.
 */
s32 BindActorEventRecord(void *owner, s32 codeIndex, void *arg0, void *arg1) {
    u8 *ownerBytes = (u8 *) owner;
    ActorEventRecord *record = (ActorEventRecord *) (ownerBytes + 0x530);
    s32 i;

    for (i = 0; i < *(u16 *) (ownerBytes + 0x52E); i++, record++) {
        if (record->codes == NULL) {
            record->result = 0;
            record->field0xC = 0;
            record->argSlotIndex = 0;
            record->flags2 = 0;
            record->flags1 = 0;
            record->codeIndex = codeIndex;
            record->codes = *(s16 **) (ownerBytes + 4);

            if (record->codes[record->codeIndex] != 0x2A && record->codes[record->codeIndex] != 0x1F) {
                record->codes = NULL;
                return -1;
            }

            record->field0x1C = ownerBytes + 0x14;
            record->bitFieldArray = ownerBytes + 0x414;
            record->ownerPtr = owner;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = (s32) arg0;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = (s32) arg1;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = 2;
            return i;
        }
    }

    return -1;
}
