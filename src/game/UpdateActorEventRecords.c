#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/PadTriggerPopup.h"
#include "game/OpAdd.h"
#include "game/OpAddAlt.h"
#include "game/OpAddAssignIndirect.h"
#include "game/OpAndAssignIndirect.h"
#include "game/OpBitwiseAnd.h"
#include "game/OpBitwiseNot.h"
#include "game/OpBitwiseOr.h"
#include "game/OpCall.h"
#include "game/OpDeallocateArgSlots.h"
#include "game/OpDecrementActorEventArgSlotIndex.h"
#include "game/OpDereferenceTop.h"
#include "game/OpDivide.h"
#include "game/OpEnterFrame.h"
#include "game/OpEqual.h"
#include "game/OpGreaterOrEqual.h"
#include "game/OpGreaterThan.h"
#include "game/OpInitOwnerHandleClearFlagAndForwardResolvedOffset.h"
#include "game/OpJumpOrTerminate.h"
#include "game/OpJumpRelative.h"
#include "game/OpJumpRelative2.h"
#include "game/OpJumpRelativeIfNonZero.h"
#include "game/OpJumpRelativeIfZero.h"
#include "game/OpLessOrEqual.h"
#include "game/OpLessThan.h"
#include "game/OpLogicalAnd.h"
#include "game/OpLogicalNot.h"
#include "game/OpLogicalOr.h"
#include "game/OpModulo.h"
#include "game/OpMultiply.h"
#include "game/OpNop.h"
#include "game/OpNotEqual.h"
#include "game/OpOrAssignIndirect.h"
#include "game/OpPushGlobal.h"
#include "game/OpPushImmediate16.h"
#include "game/OpPushImmediate32.h"
#include "game/OpPushImmediateWord.h"
#include "game/OpPushIndirect.h"
#include "game/OpPushLocal.h"
#include "game/OpPushLocalRef.h"
#include "game/OpPushResult.h"
#include "game/OpRestoreFrame.h"
#include "game/OpSetActorEventFlag0x80.h"
#include "game/OpSetHighBit.h"
#include "game/OpShiftLeft.h"
#include "game/OpShiftRightArithmetic.h"
#include "game/OpStoreBelowToIndirect.h"
#include "game/OpStoreTopToIndirect.h"
#include "game/OpStringEquals.h"
#include "game/OpSubAssignIndirect.h"
#include "game/OpSubtract.h"
#include "game/OpSwapTop2.h"
#include "game/OpXor.h"
#include "game/OpXorAssignIndirect.h"
#include "game/CopyIndexedField0x2C.h"



ActorEventInstruction g_actorEventLowOpcodeTable[56] = {
    (ActorEventInstruction) OpNop,                    /* 0 */
    OpAddAlt,                                         /* 1 */
    OpMultiply,                                       /* 2 */
    OpSubtract,                                       /* 3 */
    OpDivide,                                         /* 4 */
    OpModulo,                                         /* 5 */
    OpBitwiseOr,                                      /* 6 */
    OpBitwiseAnd,                                     /* 7 */
    OpLogicalNot,                                     /* 8 */
    OpSetHighBit,                                     /* 9 */
    OpLogicalOr,                                      /* 10 */
    OpLogicalAnd,                                     /* 11 */
    OpXor,                                            /* 12 */
    OpGreaterThan,                                    /* 13 */
    OpGreaterOrEqual,                                  /* 14 */
    OpLessThan,                                       /* 15 */
    OpLessOrEqual,                                  /* 16 */
    OpEqual,                                          /* 17 */
    OpNotEqual,                                       /* 18 */
    OpJumpRelative2,                                  /* 19 */
    OpJumpRelativeIfZero,                             /* 20 */
    OpJumpRelativeIfNonZero,                          /* 21 */
    OpJumpRelative,                                   /* 22 */
    OpCall,                                           /* 23 */
    OpJumpOrTerminate,                                /* 24 */
    OpPushImmediate16,                                /* 25 */
    OpPushImmediateWord,                               /* 26 */
    OpPushLocalRef,                                   /* 27 */
    OpDecrementActorEventArgSlotIndex,                /* 28 */
    OpDeallocateArgSlots,                              /* 29 */
    OpSwapTop2,                                       /* 30 */
    OpEnterFrame,                                     /* 31 */
    OpRestoreFrame,                                   /* 32 */
    OpStoreBelowToIndirect,                           /* 33 */
    OpDereferenceTop,                                 /* 34 */
    OpStoreTopToIndirect,                             /* 35 */
    OpAddAssignIndirect,                              /* 36 */
    OpSubAssignIndirect,                              /* 37 */
    OpAndAssignIndirect,                              /* 38 */
    OpOrAssignIndirect,                               /* 39 */
    OpXorAssignIndirect,                              /* 40 */
    OpAdd,                                            /* 41 */
    (ActorEventInstruction) OpNop,                    /* 42 */
    CopyIndexedField0x2C,                        /* 43 */
    OpPushResult,                                     /* 44 */
    OpStringEquals,                                   /* 45 */
    OpSetActorEventFlag0x80,                          /* 46 */
    OpInitOwnerHandleClearFlagAndForwardResolvedOffset, /* 47 */
    OpPushImmediate32,                                /* 48 */
    OpPushGlobal,                                     /* 49 */
    OpPushLocal,                                      /* 50 */
    OpPushIndirect,                                   /* 51 */
    OpBitwiseNot,                                     /* 52 */
    OpShiftLeft,                                      /* 53 */
    OpShiftRightArithmetic,                           /* 54 */
    NULL,                                              /* 55 */
};

/**
 * @note Address: 0x80134E70
 * @note Size: 0x204
 * @note Match: 99.88% (fuzzy)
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
    s32 i;
    s32 activeCount;
    BOOL anyFinished;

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
