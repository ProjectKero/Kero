#include <dolphin/types.h>
#include "game/StartActorEvent.h"
#include "game/ActorEventRecord.h"

/**
 * @note Address: 0x80134D70
 * @note Size: 0x100
 * @note Match: 100.00% (fuzzy)
 *
 * Event-index variant of fn_80134C74: binds the first free
 * ActorEventRecord in `owner`'s record array to the code stream at the
 * offset `owner`'s event table (+0xC) gives for `eventIndex`, consuming
 * the first code, which must be the 0x2A stream marker (0x1F is not
 * accepted here). On success pushes `arg0`, `arg1` and 2 and returns
 * the bound record; returns 0 if the marker doesn't match or no record
 * is free.
 */
s32 StartActorEvent(s32 owner_, s32 eventIndex, void *arg0, s32 arg1) {
    u8 *ownerBytes = (u8 *) owner_;
    ActorEventRecord *record = (ActorEventRecord *) (ownerBytes + 0x530);
    s32 i;

    for (i = 0; i < *(u16 *) (ownerBytes + 0x52E); i++, record++) {
        if (record->codes == NULL) {
            record->result = 0;
            record->field0xC = 0;
            record->argSlotIndex = 0;
            record->flags2 = 0;
            record->flags1 = 0;
            record->codeIndex = (*(s32 **) (ownerBytes + 0xC))[eventIndex];
            record->codes = *(s16 **) (ownerBytes + 4);

            if (record->codes[record->codeIndex++] != 0x2A) {
                record->codes = NULL;
                return 0;
            }

            record->field0x1C = ownerBytes + 0x14;
            record->bitFieldArray = ownerBytes + 0x414;
            record->ownerPtr = ownerBytes;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = (s32) arg0;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = arg1;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = 2;
            return (s32) record;
        }
    }

    return 0;
}
