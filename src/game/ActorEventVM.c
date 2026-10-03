#include <dolphin/types.h>
#include "game/WriteS16RecordFields.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/EventMessageWidget.h"
#include "game/AllocWidgetRecord.h"
#include "game/ActorEventRecord.h"
#include "doom/z_zone.h"
#include "game/LoadActorEventScripts.h"
#include "game/BindActorEventRecord.h"
#include "game/StartActorEvent.h"
#include <game/ActorEventRecord.h>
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
#include "game/ResolveRelOffsetEntry.h"
#include <string.h>
#include "game/OpClearBitFlagInRecordArray1.h"
#include "game/OpEmpty261.h"
#include "game/OpEmpty260.h"
#include "game/MTRandom.h"
#include "game/WidgetRecord.h"
#include "game/OpSetBitFlagInRecordArray1.h"
#include "game/SetResultToSmallRandom.h"
#include "game/OpInitOwnerHandleAndForwardResolvedOffset.h"
#include "game/OpTestBitFlagInRecordArray1.h"
#include "game/UpdateActorEventRecords.h"

/**
 * @note Address: 0x80134AC8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Writes 4 s16 values into a stride-8 record at `base + index*8 + 0x4EC`.
 * `unused7` is confirmed dead (never read - the real 7th argument this
 * project's sole real call site, game/LevelStateStrokePlay.c, was previously
 * found missing before being added back for signature completeness).
 */
void WriteS16RecordFields(void *base, s32 index, s16 a, s16 b, s16 c, s16 d, s32 unused7) {
    u8 *record = (u8 *) base + index * 8 + 0x4ec;

    *(s16 *) (record + 0) = a;
    *(s16 *) (record + 2) = b;
    *(s16 *) (record + 4) = c;
    *(s16 *) (record + 6) = d;
}

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Closes the event records' message widget in `slot`, if one is open.
 */
void CloseEventMessageWidget(ActorEventRecordManager *owner, s32 slot) {
    WidgetRecord *widget = owner->widgets[slot];

    if (widget != NULL) {
        ToggleRecordFlagAndTeardown(widget);
        owner->widgets[slot] = NULL;
    }
}


/**
 * @note Address: 0x80134B2C
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * Opens the event records' message widget in `slot` if it isn't open
 * (in the current widgetRect, telling onWidgetOpen), marks a widget
 * active, and returns it. The two message ops below get it inlined.
 */
WidgetRecord *OpenEventMessageWidget(ActorEventRecordManager *owner, s32 slot) {
    if (owner->widgets[slot] == NULL) {
        EventWidgetRect *rect = &owner->widgetRects[owner->widgetRectIndex];
        WidgetRecord *widget = AllocWidgetRecord(rect->x, rect->y, rect->cols, rect->rows);

        owner->widgets[slot] = widget;
        if (widget != NULL && owner->onWidgetOpen != NULL) {
            owner->onWidgetOpen(owner->widgets[slot]);
        }
    }

    owner->widgetActive = 1;
    return owner->widgets[slot];
}

/**
 * @note Address: 0x80134BC4
 * @note Size: 0xB0
 *
 * Installs a course's actor-event script blob (freeing the previous one):
 * `u32 entryCount; u32 entryOffsets[entryCount]; u32 codeCount;
 * s16 codes[codeCount]` padded to 4 bytes, then a u32 and the string table. The
 * manager keeps pointers to each section, and every record is unbound so
 * it rebinds to the new code stream on its next use.
 */
void LoadActorEventScripts(ActorEventRecordManager *manager, u32 *scripts) {
    s32 i;

    if (manager->scripts != NULL) {
        Z_Free(manager->scripts);
    }
    manager->scripts = scripts;
    manager->entryOffsets = scripts + 1;
    manager->entryCount = scripts[0];
    scripts = (u32 *) ((u8 *) scripts + scripts[0] * 4 + 4);
    manager->codes = (s16 *) (scripts + 1);
    scripts = (u32 *) ((u8 *) scripts + ((scripts[0] + 1) >> 1 << 2));
    manager->stringTable = scripts + 2;

    for (i = 0; i < manager->recordCount; i++) {
        manager->records[i].codes = NULL;
    }
}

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

/**
 * @note Address: 0x80135074
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Resolves entry `index` of `owner`'s relative-offset table (the
 * pointer at `owner` +0x8, a list of signed 4-byte offsets from the
 * table's own base) into an address. Records such as spawn templates
 * and curve channels start with a 4-byte header, so their callers take
 * `+ 4` to reach the payload; message text is used from the entry itself.
 */
void *ResolveRelOffsetEntry(void *owner, s32 index) {
    u8 *table = *(u8 **) ((u8 *) owner + 8);
    return table + *(s32 *) (table + index * 4);
}

/**
 * @note Address: 0x80135088
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * Frees the record set's heap block, drops its handles, clears every
 * record's code list and restores the header's defaults.
 *
 * NonMatching: addressing only - retail reaches the second handle pair
 * through manager + 8 with the 0x4D8 displacement, ours through one
 * pointer to it (indexing handles[i] folds both pairs to constants).
 */
void ResetActorEventRecords(ActorEventRecordManager *manager) {
    s32 i;

    if (manager->scripts != NULL) {
        Z_Free(manager->scripts);
    }
    manager->widgetActive = 0;
    manager->scripts = NULL;
    manager->codes = NULL;
    manager->stringTable = NULL;
    manager->entryOffsets = NULL;
    manager->entryCount = 0;

    {
        for (i = 0; i < 4; i++) {
            if (manager->widgets[i] != NULL) {
                manager->widgets[i] = NULL;
            }
        }
    }

    for (i = 0; i < manager->recordCount; i++) {
        manager->records[i].codes = NULL;
    }

    memset(manager->widgetRects, 0, sizeof(manager->widgetRects));
    manager->widgetRectIndex = 0;
    manager->widgetRects[0].x = 0x40;
    manager->widgetRects[0].y = 0x140;
    manager->widgetRects[0].cols = 0x1A;
    manager->widgetRects[0].rows = 4;
    manager->onWidgetOpen = NULL;
}

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a zeroed event record set with room for `count` records.
 */
static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

ActorEventRecordManager *AllocActorEventRecords(s32 count) {
    s32 size = count * 0x42C + 0x530;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        ActorEventRecordManager *manager = buf;

        memset(buf, 0, size);
        manager->recordCount = count;
    }
    return buf;
}

/**
 * @note Address: 0x801351E8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Clears bit `stack[-1] & 7` of byte `stack[-1] >> 3` in dest->bitFieldArray
 * (a real, newly confirmed ActorEventRecord field - see
 * include/game/ActorEventRecord.h), then stores the resulting byte value into
 * dest->result. Uses indexed lbzx/stbx naturally (a plain runtime array
 * index, not combined with any compile-time offset, so this doesn't hit the
 * indexed_load_store_plateau class).
 */
void OpClearBitFlagInRecordArray1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *bits = (u8 *) dest->bitFieldArray;
    s32 idx = stack[-1];
    u8 cleared = bits[idx >> 3] & ~(1 << (idx & 7));

    bits[idx >> 3] = cleared;
    dest->result = cleared;
}

/**
 * @note Address: 0x80135218
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void OpEmpty261(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x8013521C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpEmpty261 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void OpEmpty260(ActorEventRecord *record, void *stack) {
}

/**
 * @note Address: 0x80135220
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets bit `stack[-1] & 7` of byte `stack[-1] >> 3` in
 * dest->bitFieldArray, storing the updated byte into dest->result.
 * Reached only through g_actorEventOpcodeTable, entry 3 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpSetBitFlagInRecordArray1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *bits = (u8 *) dest->bitFieldArray;
    s32 idx = stack[-1];
    u8 old = bits[idx >> 3];
    u8 set = old | (1 << (idx & 7));

    bits[idx >> 3] = set;
    dest->result = set;
}

/**
 * @note Address: 0x80135250
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Tests bit `stack[-1] & 7` of byte `stack[-1] >> 3` in
 * record->bitFieldArray, storing the raw masked byte (0 or the tested
 * bit's value) into record->result. Read-only - unlike
 * game/ActorEventVM.c's OpClearBitFlagInRecordArray1,
 * this sibling never writes back to bitFieldArray.
 */
void OpTestBitFlagInRecordArray1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *bits = (u8 *) record->bitFieldArray;
    s32 idx = argStack[-1];

    record->result = bits[idx >> 3] & (1 << (idx & 7));
}

/**
 * @note Address: 0x80135278
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * ForwardValueToDestField0x10_N cluster, storing
 * MTRandomSmall()'s return directly into dest->result. Reached only
 * through g_actorEventOpcodeTable.
 */
void SetResultToSmallRandom(ActorEventRecord *dest, void *stack) {
    dest->result = MTRandomSmall();
}

/**
 * @note Address: 0x801352A8
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Lazily allocates/registers something on record->ownerPtr (owner):
 * if owner's own +0x4D8 field is 0, looks up a 4x-u16 entry at
 * owner+0x4EC+owner's own u16 +0x52C * 8, forwards its 4 fields to
 * AllocWidgetRecord, and stores the result at owner+0x4D8; if that result is
 * non-zero and owner's own function pointer at +0x4E8 is non-NULL,
 * calls it with the new value. Owner's own +0x4D4 is then always set
 * to 1. Finally, if owner+0x4D8 is non-zero: sets record->flags1's
 * 0x10 bit and record->flags2's 0xC0 bits, sets that object's own
 * +0x20 field's 0x8000 bit, resolves owner's own relative-offset table
 * (owner+8 base, indexed by stack[-1] - same math as the already-named
 * ResolveRelOffsetEntry, but NOT calling it since it's inlined here in
 * retail's own compile, presumably because both were originally in the
 * same translation unit and hence get to skip the +4 that every
 * cross-TU caller of ResolveRelOffsetEntry itself applies), and
 * calls SetWidgetRecordFormattedText(*slot, resolved, NULL) - `*slot` (the same owner+0x4D8
 * object AllocWidgetRecord registered), NOT the resolved offset pointer, is
 * the real arg0; `resolved` is arg1 (cast u32); arg2 is a literal 0.
 * Reached only through g_actorEventOpcodeTable, entry 0 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpInitOwnerHandleAndForwardResolvedOffset(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    ActorEventRecordManager *owner = record->ownerPtr;

    OpenEventMessageWidget(owner, 0);

    if (owner->widgets[0] != NULL) {
        ActorEventRecordManager *owner2 = record->ownerPtr;
        u8 *table = owner2->stringTable;
        void *resolved = table + *(s32 *) (table + argStack[-1] * 4);
        WidgetRecord *widget = owner->widgets[0];

        record->flags1 |= 0x10;
        record->flags2 |= 0xC0;
        widget->flags |= 0x8000;
        SetWidgetRecordFormattedText(widget, resolved, NULL);
    }
}

/**
 * @note Address: 0x80135394
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate 56-entry code<0x100 dispatch table at
 * 0x8025EDD8 (not g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h). Pops the shift amount and shifts
 * the new top right by it (arithmetic).
 */
void OpShiftRightArithmetic(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] >>= rhs;
}

/**
 * @note Address: 0x801353C8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the shift amount and shifts the new top left by it.
 */
void OpShiftLeft(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] <<= rhs;
}

/**
 * @note Address: 0x801353FC
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Unary stack-VM opcode: complements the current top of argSlots in
 * place (`nor r0,r0,r0` = bitwise NOT). No push/pop - argSlotIndex is
 * unchanged, confirming argSlots[argSlotIndex] (not argSlotIndex-1) is
 * this table's own "current top" slot.
 */
void OpBitwiseNot(ActorEventRecord *dest) {
    dest->argSlots[dest->argSlotIndex] = ~dest->argSlots[dest->argSlotIndex];
}

/**
 * @note Address: 0x80135418
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand from the code stream (codes[codeIndex+1])
 * and uses it as `field0xC + operand` to fetch a value from argSlots. If that
 * fetched value is < 0x1000, treats it as a second argSlots index and
 * re-fetches (local-variable dereference); otherwise treats it as `0x1000 +`
 * an index into the owner-relative `field0x1C` table (global/constant
 * dereference, same value-minus-0x1000 split point OpPushGlobal below uses
 * unconditionally). Pushes whichever value that resolves to, then advances
 * codeIndex past the inline operand.
 */
void OpPushIndirect(ActorEventRecord *dest) {
    s32 operand = dest->codes[dest->codeIndex + 1];
    s32 value = dest->argSlots[dest->field0xC + operand];
    s32 result;

    if (value >= 0x1000) {
        result = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[value];
    } else {
        result = dest->argSlots[value];
    }

    dest->argSlotIndex += 1;
    dest->argSlots[dest->argSlotIndex] = result;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135494
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand and pushes argSlots[field0xC +
 * operand] directly (a "load local" opcode - the direct,
 * statically-known-local sibling of OpPushIndirect's runtime-resolved
 * fetch).
 */
void OpPushLocal(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = dest->argSlots[dest->field0xC + operand];
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x801354E8
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand and pushes
 * `((s32*)field0x1C)[operand - 0x1000]` directly (a "load global/
 * constant" opcode - the direct, statically-known-global sibling of
 * OpPushIndirect's runtime-resolved fetch; same `-0x1000` index-space
 * split OpPushIndirect uses for its own large-value branch). True
 * 100% - same shifted-base-pointer addressing technique as
 * OpPushIndirect's own global branch.
 */
void OpPushGlobal(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[operand];
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135538
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Pushes the 32-bit immediate held in the next two code words (low half
 * first) and skips them.
 */
void OpPushImmediate32(ActorEventRecord *dest) {
    u16 lo = dest->codes[dest->codeIndex + 1];
    s32 hi = dest->codes[dest->codeIndex + 2];
    s32 combined;

    dest->argSlotIndex += 1;
    combined = lo;
    combined |= hi << 16;
    dest->argSlots[dest->argSlotIndex] = combined;
    dest->codeIndex += 2;
}

/**
 * @note Address: 0x80135588
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * The low table's own sibling of game/ActorInitValueHandlers.c's
 * OpInitOwnerHandleAndForwardResolvedOffset (identical lazy
 * owner-handle-allocation block: owner+0x4D8 slot, owner+0x52C-indexed
 * owner+0x4EC lookup forwarded to AllocWidgetRecord, owner+0x4E8 callback),
 * but sourcing its resolved-offset index from this record's OWN stack top
 * (argSlots[argSlotIndex], popped at the end) instead of an external
 * `list[-1]`, and CLEARING slotObj's own +0x20 0x8000 bit (`clrlwi`) instead
 * of setting it - the inverse polarity of the high-table sibling.
 */
void OpInitOwnerHandleClearFlagAndForwardResolvedOffset(ActorEventRecord *dest) {
    ActorEventRecordManager *owner = dest->ownerPtr;

    OpenEventMessageWidget(owner, 0);

    if (owner->widgets[0] != NULL) {
        u8 *table = owner->stringTable;
        void *resolved = table + *(s32 *) (table + dest->argSlots[dest->argSlotIndex] * 4);
        WidgetRecord *widget = owner->widgets[0];

        dest->flags1 |= 0x10;
        dest->flags2 |= 0xC0;
        widget->flags &= ~0x8000;
        SetWidgetRecordFormattedText(widget, resolved, NULL);
    }

    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x8013567C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * ORs the 0x80 bit into dest->flags1. Confirmed via the separate, smaller
 * 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 46, NOT
 * g_actorEventOpcodeTable - see include/game/ActorEventRecord.h's top
 * comment): this address is one of that table's handler pointers, and
 * dest+0x14 (flags1, u16) matches game/ActorEventRecord.h. Only 1 arg used
 * (dest), no `list` access - same shape as
 * game/ForwardSetActorFlagsAndField0x18.c's flags1 OR.
 */
void OpSetActorEventFlag0x80(ActorEventRecord *dest) {
    dest->flags1 |= 0x80;
}

/**
 * @note Address: 0x8013568C
 * @note Size: 0xA0
 * @note Match: 99.70% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Binary stack-VM
 * opcode: pops the top 2 argSlots values (top = a string-table index,
 * one below = another string-table index), resolves each through
 * owner+8's own relative-offset table (`table + *(s32*)(table +
 * idx*4)` - same formula as the already-landed ResolveRelOffsetEntry/
 * OpInitOwnerHandleAndForwardResolvedOffset), strcmp()s them, and
 * pushes 1/0 for equal/not-equal - a real "compare two strings by
 * table index" opcode. Real logic 100% confirmed (control flow -
 * including the real per-branch duplicated decrement+store, not a
 * shared merge - matches instruction-for-instruction; writing the
 * push as an explicit if/else over strcmp()'s raw result, not a
 * `cmp == 0` boolean expression, was needed to stop MWCC from folding
 * it into a branchless cntlzw/srwi idiom retail doesn't use).
 * NonMatching: 4 raw bytes differ, a pure load-scheduling tie between
 * the two resolved-index reads (retail loads argSlots[argSlotIndex]
 * before argSlots[argSlotIndex-1]; several equivalent orderings/
 * pointer-arithmetic forms tried, all either reproduced this exact
 * tie or diverged further) - not chased further.
 */
void OpStringEquals(ActorEventRecord *dest) {
    u8 *owner = (u8 *) dest->ownerPtr;
    u8 *table = *(u8 **) (owner + 8);
    s32 idxTop = dest->argSlots[dest->argSlotIndex];
    s32 idxBelow = dest->argSlots[dest->argSlotIndex - 1];
    char *strBelow = (char *) (table + *(s32 *) (table + idxBelow * 4));
    char *strTop = (char *) (table + *(s32 *) (table + idxTop * 4));
    s32 cmp = strcmp(strBelow, strTop);

    dest->argSlotIndex -= 1;
    if (cmp == 0) {
        dest->argSlots[dest->argSlotIndex] = 1;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0;
    }
}

/**
 * @note Address: 0x8013572C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unary stack-VM opcode: pushes dest->result onto argSlots. No inline
 * operand, no codeIndex advance - a plain "push the shared scratch
 * result" opcode, likely used right after a preceding opcode (from
 * either table) wrote a value into `result`.
 */
void OpPushResult(ActorEventRecord *dest) {
    dest->argSlotIndex += 1;
    dest->argSlots[dest->argSlotIndex] = dest->result;
}

/**
 * @note Address: 0x80135750
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Struct/field names unconfirmed. Reads an index from self+8, uses it
 * as a raw 4-byte offset from self (not self+8), and copies that
 * element's field at +0x2C into self+0x10 - expressed as a struct-array
 * subscript (index' = idx+11, remainder 0) per kero_indexed_load_store_plateau
 * to get retail's real immediate-offset (not lwzx) addressing.
 */
void CopyIndexedField0x2C(ActorEventRecord *self) {
    s32 idx = self->argSlotIndex;
    s32 *elems = (s32 *) self;
    self->result = elems[idx + 11];
}

/**
 * @note Address: 0x80135768
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Binary stack-VM
 * arithmetic opcode: pops the top argSlots value, adds it into the
 * new top in place (`argSlots[idx-1] += argSlots[idx]`), then
 * decrements argSlotIndex - the plain-add sibling of
 * OpShiftRightArithmetic/OpShiftLeft in
 * game/ActorEventVM.c.
 */
void OpAdd(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] + dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135794
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * A "compound-assign through reference" stack-VM opcode: pops 2 argSlots
 * values - `target` (one below top) and `rhs` (top). `target` is itself a
 * reference (same local-vs-global split as OpPushIndirect in
 * game/ActorEventVM.c: < 0x1000 selects a local argSlots
 * index, >= 0x1000 selects an index into owner-relative `field0x1C`), and
 * this opcode XORs `rhs` INTO whatever `target` refers to, in place - no
 * result is pushed, argSlotIndex drops by 2 (both operands consumed).
 */
void OpXorAssignIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] ^= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] ^= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801357F4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `or`
 * instead of `xor`.
 */
void OpOrAssignIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] |= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] |= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135854
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `and`
 * instead of `xor`.
 */
void OpAndAssignIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] &= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] &= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801358B4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but
 * subtracts `rhs` from the referenced target (`*target -= rhs`) instead
 * of XOR-ing it in.
 */
void OpSubAssignIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] -= dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] -= dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135914
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but adds
 * `rhs` into the referenced target (`*target += rhs`).
 */
void OpAddAssignIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] += dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] += dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135974
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The plain-assignment sibling of the *AssignIndirect opcodes above:
 * stores `rhs` (top) directly into whatever `target` (one below top)
 * refers to, with no combine. Same local-vs-global reference split,
 * same argSlotIndex -= 2 (no result pushed).
 */
void OpStoreTopToIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex - 1];

    if (target < 0x1000) {
        dest->argSlots[target] = dest->argSlots[dest->argSlotIndex];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] = dest->argSlots[dest->argSlotIndex];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x801359C4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Unary "dereference" stack-VM opcode: replaces the current top of
 * argSlots (a reference - same local-vs-global split as the other
 * opcodes in this file) with the value it refers to, in place.
 * argSlotIndex is unchanged (1 operand in, 1 result out).
 */
void OpDereferenceTop(ActorEventRecord *dest) {
    s32 ref = dest->argSlots[dest->argSlotIndex];
    s32 value;

    if (ref >= 0x1000) {
        value = ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[ref];
    } else {
        value = dest->argSlots[ref];
    }

    dest->argSlots[dest->argSlotIndex] = value;
}

/**
 * @note Address: 0x80135A04
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The reversed-operand-order sibling of OpStoreTopToIndirect: TOP is
 * the reference this time (not one-below), and the value stored
 * through it comes from one-below-top. Same local-vs-global split,
 * same argSlotIndex -= 2.
 */
void OpStoreBelowToIndirect(ActorEventRecord *dest) {
    s32 target = dest->argSlots[dest->argSlotIndex];

    if (target < 0x1000) {
        dest->argSlots[target] = dest->argSlots[dest->argSlotIndex - 1];
    } else {
        ((s32 *) ((u8 *) dest->field0x1C - 0x4000))[target] = dest->argSlots[dest->argSlotIndex - 1];
    }

    dest->argSlotIndex -= 2;
}

/**
 * @note Address: 0x80135A54
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * "Restore frame" stack-VM opcode, the counterpart to OpEnterFrame
 * below: resets argSlotIndex to the saved frame-base value in
 * field0xC, decrements it by 1, then overwrites field0xC with
 * whatever value sat at that just-restored base slot (the caller's
 * own previously-saved frame link, popped off in turn) - unwinding
 * one level of the field0xC-linked frame chain OpEnterFrame builds.
 */
void OpRestoreFrame(ActorEventRecord *dest) {
    s32 old;

    dest->argSlotIndex = dest->field0xC;
    old = dest->argSlotIndex;
    dest->argSlotIndex = old - 1;
    dest->field0xC = dest->argSlots[old];
}

/**
 * @note Address: 0x80135A7C
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * "Enter frame" stack-VM opcode, the counterpart to OpRestoreFrame
 * above: pushes the CURRENT field0xC (the caller's frame base) onto
 * argSlots, sets field0xC to that just-pushed slot's own index
 * (establishing a new frame base linked back to the old one), then
 * reads one inline 16-bit operand from the code stream and adds it to
 * argSlotIndex - reserving that many additional local slots for the
 * new frame.
 */
void OpEnterFrame(ActorEventRecord *dest) {
    s32 savedFrame = dest->field0xC;
    s16 *codes;
    s32 newIndex = dest->argSlotIndex + 1;
    s32 topIndex;
    s32 newCodeIndex;

    dest->argSlotIndex = newIndex;
    dest->argSlots[newIndex] = savedFrame;
    dest->field0xC = dest->argSlotIndex;
    topIndex = dest->argSlotIndex;
    codes = dest->codes;
    newCodeIndex = dest->codeIndex;
    newCodeIndex = newCodeIndex + 1;
    dest->codeIndex = newCodeIndex;
    dest->argSlotIndex = topIndex + codes[newCodeIndex];
}

/**
 * @note Address: 0x80135AC8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Swaps the top 2 argSlots values in place (argSlots[argSlotIndex] <->
 * argSlots[argSlotIndex-1]). argSlotIndex unchanged.
 */
void OpSwapTop2(ActorEventRecord *dest) {
    s32 top = dest->argSlots[dest->argSlotIndex];
    s32 below = dest->argSlots[dest->argSlotIndex - 1];

    dest->argSlots[dest->argSlotIndex] = below;
    dest->argSlots[dest->argSlotIndex - 1] = top;
}

/**
 * @note Address: 0x80135AF4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand from the code stream and subtracts
 * it from argSlotIndex directly - deallocating that many argSlots
 * without touching field0xC (unlike OpRestoreFrame's frame-aware
 * unwind above, this is a plain stack-pointer adjustment).
 */
void OpDeallocateArgSlots(ActorEventRecord *dest) {
    s16 *codes = dest->codes;
    s32 newIndex = dest->codeIndex + 1;

    dest->codeIndex = newIndex;
    dest->argSlotIndex -= codes[newIndex];
}

/**
 * @note Address: 0x80135B1C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Decrements dest->argSlotIndex by 1. Confirmed via the separate, smaller
 * 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 28, NOT
 * g_actorEventOpcodeTable - see include/game/ActorEventRecord.h's top
 * comment): this address is one of that table's handler pointers, and
 * dest+0x8 (argSlotIndex, s32) matches game/ActorEventRecord.h. Only 1 arg
 * used (dest), no `list` access. Real purpose of a handler backing up its own
 * dispatcher cursor is unconfirmed.
 */
void OpDecrementActorEventArgSlotIndex(ActorEventRecord *dest) {
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135B2C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_actorEventOpcodeTable - see
 * include/game/ActorEventRecord.h's top comment). Reads one inline
 * 16-bit operand and pushes `field0xC + operand` itself (a local-
 * variable REFERENCE/index, not its dereferenced value).
 */
void OpPushLocalRef(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = dest->field0xC + operand;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135B74
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The same as OpPushImmediate32 (game/ActorEventVM.c):
 * pushes the 32-bit immediate in the next two code words.
 */
void OpPushImmediateWord(ActorEventRecord *dest) {
    u16 lo = dest->codes[dest->codeIndex + 1];
    s32 hi = dest->codes[dest->codeIndex + 2];
    s32 combined;

    dest->argSlotIndex += 1;
    combined = lo;
    combined |= hi << 16;
    dest->argSlots[dest->argSlotIndex] = combined;
    dest->codeIndex += 2;
}

/**
 * @note Address: 0x80135BC4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline sign-extended 16-bit code word and pushes it
 * directly as a literal - the 1-word-immediate sibling of
 * OpPushImmediateWord above.
 */
void OpPushImmediate16(ActorEventRecord *dest) {
    s32 operand;

    dest->argSlotIndex += 1;
    operand = dest->codes[dest->codeIndex + 1];
    dest->argSlots[dest->argSlotIndex] = operand;
    dest->codeIndex += 1;
}

/**
 * @note Address: 0x80135C04
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * A real control-flow opcode. If argSlotIndex > 3 (i.e. there is at
 * least one call frame active below the initial 3-word "0x2a" seed
 * pushed by the dispatcher's lazy-bind step - see
 * include/game/ActorEventRecord.h's top comment), pops the top
 * argSlots value and jumps to it (`codeIndex = value - 1`, the `-1`
 * cancelling the dispatcher's own unconditional post-handler
 * `codeIndex += 1`) - a real "return"/unconditional-jump-to-popped-
 * address opcode. Otherwise (at the outermost frame, nothing left to
 * return to), sets flags1's 0x80 bit instead, ending this record's
 * opcode stream for the frame.
 */
void OpJumpOrTerminate(ActorEventRecord *dest) {
    if (dest->argSlotIndex > 3) {
        s32 old = dest->argSlotIndex;
        s32 target;

        dest->argSlotIndex = old - 1;
        target = dest->argSlots[old];
        dest->codeIndex = target - 1;
    } else {
        dest->flags1 |= 0x80;
    }
}

/**
 * @note Address: 0x80135C40
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * A real "call" opcode: pushes `codeIndex + 3` (the return address -
 * this opcode's own codeIndex plus its 2 inline operand words plus 1,
 * matching the dispatcher's own post-handler `codeIndex += 1`), then
 * reads a 32-bit absolute jump target from those same 2 inline code
 * words and jumps to it (`codeIndex = target - 1`, again cancelling
 * the dispatcher's own trailing increment). Counterpart to
 * OpJumpOrTerminate's "return" above.
 */
void OpCall(ActorEventRecord *dest) {
    s32 returnAddr;
    s32 lo;
    s32 hi;
    s32 target;

    dest->argSlotIndex += 1;
    returnAddr = dest->codeIndex + 3;
    dest->argSlots[dest->argSlotIndex] = returnAddr;
    lo = dest->codes[dest->codeIndex + 1];
    hi = dest->codes[dest->codeIndex + 2];
    target = (u16) lo | (hi << 16);
    dest->codeIndex = target - 1;
}

/**
 * @note Address: 0x80135C90
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump: reads one inline sign-extended 16-bit
 * offset and adds it directly to codeIndex (no push/pop).
 */
void OpJumpRelative(ActorEventRecord *dest) {
    s32 offset = dest->codes[dest->codeIndex + 1];

    dest->codeIndex += offset;
}

/**
 * @note Address: 0x80135CB0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Conditional relative jump: pops the top argSlots value; if nonzero,
 * reads one inline sign-extended 16-bit offset and adds it to
 * codeIndex (same formula as OpJumpRelative); if zero, just advances
 * codeIndex past the inline operand without jumping.
 */
void OpJumpRelativeIfNonZero(ActorEventRecord *dest) {
    s32 old = dest->argSlotIndex;
    s32 cond;

    dest->argSlotIndex = old - 1;
    cond = dest->argSlots[old];

    if (cond != 0) {
        s32 offset = dest->codes[dest->codeIndex + 1];

        dest->codeIndex += offset;
    } else {
        dest->codeIndex += 1;
    }
}

/**
 * @note Address: 0x80135D00
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The inverse-condition sibling of OpJumpRelativeIfNonZero above: jumps
 * when the popped value is ZERO instead of nonzero.
 */
void OpJumpRelativeIfZero(ActorEventRecord *dest) {
    s32 old = dest->argSlotIndex;
    s32 cond;

    dest->argSlotIndex = old - 1;
    cond = dest->argSlots[old];

    if (cond == 0) {
        s32 offset = dest->codes[dest->codeIndex + 1];

        dest->codeIndex += offset;
    } else {
        dest->codeIndex += 1;
    }
}

/**
 * @note Address: 0x80135D50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump like OpJumpRelative, but to
 * `codeIndex + offset - 1`: after the dispatcher's trailing
 * `codeIndex += 1` this lands exactly on `codeIndex + offset`, one
 * before OpJumpRelative's target, so the two opcodes count `offset`
 * from different bases.
 */
void OpJumpRelative2(ActorEventRecord *dest) {
    s32 idx = dest->codeIndex;
    s32 offset = dest->codes[idx + 1];

    idx = offset + idx;
    dest->codeIndex = idx - 1;
}

/**
 * @note Address: 0x80135D74
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a != b`.
 */
void OpNotEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a != b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135DAC
 * @note Size: 0x34
 *
 * Pops `b` and replaces `a` below it with `a == b`.
 */
void OpEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a == b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135DE0
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a <= b` (signed).
 */
void OpLessOrEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a <= b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E18
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a < b` (signed).
 */
void OpLessThan(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a < b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E54
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a >= b` (signed).
 */
void OpGreaterOrEqual(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a >= b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135E8C
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a > b` (signed).
 */
void OpGreaterThan(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;
    s32 a = dest->argSlots[idx - 1];
    s32 b = dest->argSlots[idx];

    dest->argSlots[idx - 1] = a > b;
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135EC8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise XOR: pops 2 argSlots values, XORs them, stores in
 * place of the new top - the plain (non-indirect-reference) sibling of
 * OpXorAssignIndirect in game/ActorEventVM.c.
 */
void OpXor(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] ^ dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135EF4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical AND (not bitwise): pops 2 argSlots
 * values, pushes 1 if BOTH are nonzero, else 0.
 */
void OpLogicalAnd(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] && dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135F34
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical OR (not bitwise): pops 2 argSlots values, pushes 1 if EITHER
 * is nonzero, else 0.
 */
void OpLogicalOr(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] || dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135F74
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Unary in-place opcode: sets bit 31 of the current top of argSlots.
 * argSlotIndex unchanged.
 */
void OpSetHighBit(ActorEventRecord *dest) {
    dest->argSlots[dest->argSlotIndex] |= (s32) 0x80000000u;
}

/**
 * @note Address: 0x80135F90
 * @note Size: 0x20
 *
 * Replaces the top of the stack with its logical not.
 */
void OpLogicalNot(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx] = !dest->argSlots[idx];
}

/**
 * @note Address: 0x80135FB0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise AND: pops 2 argSlots values, ANDs them, stores in
 * place of the new top - the plain sibling of OpAndAssignIndirect.
 */
void OpBitwiseAnd(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] & dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80135FDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise OR: pops 2 argSlots values, ORs them, stores in place
 * of the new top - the plain sibling of OpOrAssignIndirect.
 */
void OpBitwiseOr(ActorEventRecord *dest) {
    s32 idx = dest->argSlotIndex;

    dest->argSlots[idx - 1] = dest->argSlots[idx - 1] | dest->argSlots[idx];
    dest->argSlotIndex -= 1;
}

/**
 * @note Address: 0x80136008
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Pops the divisor and replaces the new top with the remainder; a zero
 * divisor gives INT_MAX instead.
 */
void OpModulo(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    if (rhs != 0) {
        dest->argSlots[dest->argSlotIndex] %= rhs;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0x7FFFFFFF;
    }
}

/**
 * @note Address: 0x80136068
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Pops the divisor and divides the new top by it; a zero divisor gives
 * INT_MAX instead.
 */
void OpDivide(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    if (rhs != 0) {
        dest->argSlots[dest->argSlotIndex] /= rhs;
    } else {
        dest->argSlots[dest->argSlotIndex] = 0x7FFFFFFF;
    }
}

/**
 * @note Address: 0x801360C0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and subtracts it from the new top.
 */
void OpSubtract(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] -= rhs;
}

/**
 * @note Address: 0x801360F4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and multiplies the new top by it.
 */
void OpMultiply(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] *= rhs;
}

/**
 * @note Address: 0x80136128
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and adds it to the new top: a second ADD opcode,
 * written as a pop rather than as OpAdd (game/ActorEventVM.c)
 * is, so it compiles differently.
 */
void OpAddAlt(ActorEventRecord *dest) {
    s32 rhs = dest->argSlots[dest->argSlotIndex--];

    dest->argSlots[dest->argSlotIndex] += rhs;
}

/**
 * @note Address: 0x8013615C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void OpNop(ActorEventRecord *record, void *stack) {
}
