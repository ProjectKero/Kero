#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/PadTriggerPopup.h"



/**
 * @note Address: 0x80134E70
 * @note Size: 0x204
 *
 * The real dispatcher for both g_actorEventOpcodeTable tables (see
 * include/game/ActorEventRecord.h's mechanism writeup - this is the
 * function that writeup was reverse-engineered from). Runs once per call
 * (per-frame) over owner's array of activeCount ActorEventRecords at
 * owner+0x530: for each active record (codes != NULL), services a couple
 * of housekeeping conditions gated by flags1 bits, then drains its
 * opcode stream (dispatching through the small 56-entry table for
 * code<0x100, the real 508-entry g_actorEventOpcodeTable table
 * otherwise) until a handler sets any flags1 bit - a real bytecode-VM
 * run-to-completion-or-yield loop. If a record's stream just finished
 * (flags1 bit 0x80) and flags2 signals an interaction result (bits
 * 0xC0), releases owner's pending message handle and notes it for the
 * post-loop scan. Returns the number of active records processed.
 *
 * owner's real struct/field names are unconfirmed beyond what this
 * function itself proves: +0x52E (u16 recordCount), +0x530 (record
 * array, stride sizeof(ActorEventRecord)), +0x4D8 (a pending message/UI
 * handle, dereferenced for its own +0x30 field), +0x4D4 (cleared once
 * every active record's flags2 0xC0 bits are all clear).
 *
 * A code below ACTOR_OP_BASE is a VM instruction, called with the record
 * alone; a higher one is a native call, also given a pointer to its
 * arguments on the record's stack.
 *
 * NonMatching: register numbering only.
 */
s32 UpdateActorEventRecords(void *owner) {
    u8 *ownerBytes;
    ActorEventRecord *record;
    s32 activeCount;
    BOOL anyFinished;
    s32 i;

    anyFinished = FALSE;
    i = 0;
    ownerBytes = (u8 *) owner;
    record = (ActorEventRecord *)(ownerBytes + 0x530);
    activeCount = 0;
    for (; i < (s32) *(u16 *)(ownerBytes + 0x52E); i++, record = (ActorEventRecord *)((u8 *) record + 0x42C)) {
        if (record->codes == NULL) {
            continue;
        }

        if (record->flags1 & 0x40) {
            record->field0x18 -= 1;
            if (record->field0x18 <= 0) {
                record->flags1 &= ~0x40;
            }
        }
        if (record->flags1 & 0xC) {
            s32 result;
            if (GetPadTriggerPopupResult(record->popup, &result)) {
                record->result = result;
                ReleasePadTriggerPopupRecord(record->popup);
                record->flags1 &= ~0xC;
            }
        }
        if ((record->flags1 & 0x10) &&
            (*(void **)(ownerBytes + 0x4D8) == NULL ||
             *(u32 *)((u8 *) *(void **)(ownerBytes + 0x4D8) + 0x30) == 0)) {
            record->flags1 &= ~0x10;
        }

        while (record->flags1 == 0) {
            s16 code = record->codes[record->codeIndex];

            if (code < ACTOR_OP_BASE) {
                g_actorEventLowOpcodeTable[code](record);
            } else {
                g_actorEventOpcodeTable[code - ACTOR_OP_BASE](record, &record->argSlots[record->argSlotIndex]);
            }
            record->codeIndex += 1;
        }

        if (record->flags1 & 0x80) {
            record->codes = NULL;
            if (record->flags2 & 0xC0) {
                if (*(void **)(ownerBytes + 0x4D8) != NULL) {
                    void **pendingMessage = (void **)(ownerBytes + 0x4D8);
                    ToggleRecordFlagAndTeardown(*pendingMessage);
                    *pendingMessage = NULL;
                }
                anyFinished = TRUE;
            }
        }
        activeCount += 1;
    }

    if (anyFinished) {
        record = (ActorEventRecord *)(ownerBytes + 0x530);
        for (i = 0; i < (s32) *(u16 *)(ownerBytes + 0x52E); i++, record = (ActorEventRecord *)((u8 *) record + 0x42C)) {
            if (record->codes != NULL && (record->flags2 & 0xC0)) {
                return activeCount;
            }
        }
        *(s32 *)(ownerBytes + 0x4D4) = 0;
    }
    return activeCount;
}
