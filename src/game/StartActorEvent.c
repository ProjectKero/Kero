#include <dolphin/types.h>
#include "game/StartActorEvent.h"
#include "game/ActorEventRecord.h"

/**
 * @note Address: 0x80134D70
 * @note Size: 0x100
 * @note Match: 100.00% (fuzzy)
 *
 * Event-index variant of BindActorEventRecord: binds the first free
 * ActorEventRecord in `owner`'s record array to the code stream at the
 * offset `owner`'s event table (+0xC) gives for `eventIndex`, consuming
 * the first code, which must be the 0x2A stream marker (0x1F is not
 * accepted here). On success pushes `arg0`, `arg1` and 2 and returns
 * the bound record; returns 0 if the marker doesn't match or no record
 * is free.
 */
ActorEventRecord *StartActorEvent(ActorEventRecordManager *owner, s32 eventIndex, void *arg0, s32 arg1) {
    ActorEventRecord *record = owner->records;
    s32 i;

    for (i = 0; i < owner->recordCount; i++, record++) {
        if (record->codes == NULL) {
            record->result = 0;
            record->field0xC = 0;
            record->argSlotIndex = 0;
            record->flags2 = 0;
            record->flags1 = 0;
            record->codeIndex = owner->entryOffsets[eventIndex];
            record->codes = owner->codes;

            if (record->codes[record->codeIndex++] != 0x2A) {
                record->codes = NULL;
                return NULL;
            }

            record->field0x1C = &owner->dialogStep;
            record->bitFieldArray = (u8 *) owner + 0x414;
            record->ownerPtr = owner;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = (s32) arg0;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = arg1;
            record->argSlotIndex++;
            record->argSlots[record->argSlotIndex] = 2;
            return record;
        }
    }

    return NULL;
}
