#include "game/BitArray.h"
#include <dolphin/types.h>
#include "game/WriteS16RecordFields.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/EventMessageWidget.h"
#include "game/AllocWidgetRecord.h"
#include "game/KeroVM.h"
#include "doom/z_zone.h"
#include "game/LoadKeroScripts.h"
#include "game/StartKeroFiberAt.h"
#include "game/StartKeroEvent.h"
#include <game/KeroVM.h>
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
#include "game/OpPop.h"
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
#include "game/OpEnd.h"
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
#include "game/GetKeroResource.h"
#include <string.h>
#include "game/OpClearEventFlag.h"
#include "game/OpEmpty261.h"
#include "game/OpEmpty260.h"
#include "game/MTRandom.h"
#include "game/WidgetRecord.h"
#include "game/OpSetEventFlag.h"
#include "game/OpRandom.h"
#include "game/OpInitOwnerHandleAndForwardResolvedOffset.h"
#include "game/OpTestEventFlag.h"
#include "game/RunKeroVM.h"

/**
 * @note Address: 0x80134AC8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Writes 4 s16 values into a stride-8 record at `base + index*8 + 0x4EC`.
 * `unused7` is never read, but it is a real parameter: retail's only
 * caller (InitLevelStateStrokePlay) loads it explicitly (`li r9, 0`), and
 * dropping it changes that caller's code.
 */
void WriteS16RecordFields(void *base, s32 index, s16 a, s16 b, s16 c, s16 d, s32 unused7) {
    EventWidgetRect *record = &((KeroVM *) base)->widgetRects[index];

    record->x = a;
    record->y = b;
    record->cols = c;
    record->rows = d;
}

/**
 * @note Address: 0x80134AE8
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Closes the event records' message widget in `slot`, if one is open.
 */
void CloseEventMessageWidget(KeroVM *owner, s32 slot) {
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
WidgetRecord *OpenEventMessageWidget(KeroVM *owner, s32 slot) {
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
void LoadKeroScripts(KeroVM *manager, u32 *scripts) {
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
    manager->resources = scripts + 2;

    for (i = 0; i < manager->fiberCount; i++) {
        manager->fibers[i].code = NULL;
    }
}

/**
 * @note Address: 0x80134C74
 * @note Size: 0xFC
 * @note Match: 100.00% (fuzzy)
 *
 * Binds the first free KeroFiber in `owner`'s record array
 * (count at +0x52E, records at +0x530) to `owner`'s shared code stream
 * (+0x4), starting at `pc`. The code there must be a stream
 * marker (0x2A, or 0x1F); otherwise the record is released again and
 * -1 is returned. On success the record gets its owner-relative
 * pointers, `arg0`, `arg1` and 2 are pushed onto its argument stack, and
 * the record's index is returned. Returns -1 if no record is free.
 */
s32 StartKeroFiberAt(void *owner, s32 pc, void *arg0, void *arg1) {
    KeroVM *mgr = (KeroVM *) owner;
    KeroFiber *record = mgr->fibers;
    s32 i;

    for (i = 0; i < mgr->fiberCount; i++, record++) {
        if (record->code == NULL) {
            record->result = 0;
            record->fp = 0;
            record->sp = 0;
            record->blockFlags = 0;
            record->waitFlags = 0;
            record->pc = pc;
            record->code = mgr->codes;

            if (record->code[record->pc] != 0x2A && record->code[record->pc] != 0x1F) {
                record->code = NULL;
                return -1;
            }

            record->globals = mgr->globals;
            record->eventFlags = mgr->eventFlags;
            record->vm = owner;
            record->sp++;
            record->stack[record->sp] = (s32) arg0;
            record->sp++;
            record->stack[record->sp] = (s32) arg1;
            record->sp++;
            record->stack[record->sp] = 2;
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
 * Event-index variant of StartKeroFiberAt: binds the first free
 * KeroFiber in `owner`'s record array to the code stream at the
 * offset `owner`'s event table (+0xC) gives for `eventIndex`, consuming
 * the first code, which must be the 0x2A stream marker (0x1F is not
 * accepted here). On success pushes `arg0`, `arg1` and 2 and returns
 * the bound record; returns 0 if the marker doesn't match or no record
 * is free.
 */
KeroFiber *StartKeroEvent(KeroVM *owner, s32 eventIndex, void *arg0, s32 arg1) {
    KeroFiber *record = owner->fibers;
    s32 i;

    for (i = 0; i < owner->fiberCount; i++, record++) {
        if (record->code == NULL) {
            record->result = 0;
            record->fp = 0;
            record->sp = 0;
            record->blockFlags = 0;
            record->waitFlags = 0;
            record->pc = owner->entryOffsets[eventIndex];
            record->code = owner->codes;

            if (record->code[record->pc++] != 0x2A) {
                record->code = NULL;
                return NULL;
            }

            record->globals = owner->globals;
            record->eventFlags = (u8 *) owner + 0x414;
            record->vm = owner;
            record->sp++;
            record->stack[record->sp] = (s32) arg0;
            record->sp++;
            record->stack[record->sp] = arg1;
            record->sp++;
            record->stack[record->sp] = 2;
            return record;
        }
    }

    return NULL;
}

KeroOp g_keroOps[56] = {
    (KeroOp) OpNop,                    /* 0 */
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
    OpPop,                /* 28 */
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
    (KeroOp) OpNop,                    /* 42 */
    CopyIndexedField0x2C,                        /* 43 */
    OpPushResult,                                     /* 44 */
    OpStringEquals,                                   /* 45 */
    OpEnd,                          /* 46 */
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
 * @note Match: 100.00% (fuzzy)
 *
 * The real dispatcher for both g_keroNatives tables (see
 * include/game/KeroVM.h's mechanism writeup - this is the
 * function that writeup was reverse-engineered from). Runs once per call
 * (per-frame) over owner's array of activeCount ActorEventRecords at
 * owner+0x530: for each active record (codes != NULL), services a couple
 * of housekeeping conditions gated by waitFlags bits, then drains its
 * opcode stream (dispatching through the small 56-entry table for
 * code<0x100, the real 508-entry g_keroNatives table
 * otherwise) until a handler sets any waitFlags bit - a real bytecode-VM
 * run-to-completion-or-yield loop. If a record's stream just finished
 * (waitFlags bit 0x80) and flags2 signals an interaction result (bits
 * 0xC0), releases owner's pending message handle and notes it for the
 * post-loop scan. Returns the number of active records processed.
 *
 * owner is the KeroVM: its records, widgets[0] (the
 * open message widget, whose text a 0x10-waiting record polls) and
 * widgetActive (cleared once every active record's flags2 0xC0 bits are
 * all clear).
 *
 * A code below KERO_NATIVE_BASE is a VM instruction, called with the record
 * alone; a higher one is a native call, also given a pointer to its
 * arguments on the record's stack.
 *
 * NonMatching: register numbering only.
 */
s32 RunKeroVM(void *owner) {
    KeroVM *mgr;
    KeroFiber *record;
    s32 i;
    s32 activeCount = 0;
    BOOL anyFinished;

    anyFinished = FALSE;
    i = 0;
    mgr = (KeroVM *) owner;
    record = mgr->fibers;
    for (; i < (s32) mgr->fiberCount; i++, record++) {
        if (record->code == NULL) {
            continue;
        }

        if (record->waitFlags & 0x40) {
            record->waitFrames -= 1;
            if (record->waitFrames <= 0) {
                record->waitFlags &= ~0x40;
            }
        }
        if (record->waitFlags & 0xC) {
            s32 result;
            if (GetPadTriggerPopupResult(record->popup, &result)) {
                record->result = result;
                ReleasePadTriggerPopupRecord(record->popup);
                record->waitFlags &= ~0xC;
            }
        }
        if ((record->waitFlags & 0x10) &&
            (mgr->widgets[0] == NULL ||
             mgr->widgets[0]->text == NULL)) {
            record->waitFlags &= ~0x10;
        }

        while (record->waitFlags == 0) {
            s16 code = record->code[record->pc];

            if (code < KERO_NATIVE_BASE) {
                g_keroOps[code](record);
            } else {
                g_keroNatives[code - KERO_NATIVE_BASE](record, &record->stack[record->sp]);
            }
            record->pc += 1;
        }

        if (record->waitFlags & 0x80) {
            record->code = NULL;
            if (record->blockFlags & 0xC0) {
                if (mgr->widgets[0] != NULL) {
                    WidgetRecord **pendingMessage = &mgr->widgets[0];
                    ToggleRecordFlagAndTeardown(*pendingMessage);
                    *pendingMessage = NULL;
                }
                anyFinished = TRUE;
            }
        }
        activeCount += 1;
    }

    if (anyFinished) {
        record = mgr->fibers;
        for (i = 0; i < (s32) mgr->fiberCount; i++, record++) {
            if (record->code != NULL && (record->blockFlags & 0xC0)) {
                return activeCount;
            }
        }
        mgr->widgetActive = 0;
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
void *GetKeroResource(void *owner, s32 index) {
    u8 *table = ((KeroVM *) owner)->resources;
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
void ResetKeroVM(KeroVM *manager) {
    s32 i;

    if (manager->scripts != NULL) {
        Z_Free(manager->scripts);
    }
    manager->widgetActive = 0;
    manager->scripts = NULL;
    manager->codes = NULL;
    manager->resources = NULL;
    manager->entryOffsets = NULL;
    manager->entryCount = 0;

    {
        for (i = 0; i < 4; i++) {
            if (manager->widgets[i] != NULL) {
                manager->widgets[i] = NULL;
            }
        }
    }

    for (i = 0; i < manager->fiberCount; i++) {
        manager->fibers[i].code = NULL;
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

KeroVM *AllocKeroVM(s32 count) {
    s32 size = count * 0x42C + 0x530;
    void *buf = AllocFromGameHeap(size);

    if (buf != NULL) {
        KeroVM *manager = buf;

        memset(buf, 0, size);
        manager->fiberCount = count;
    }
    return buf;
}

/**
 * @note Address: 0x801351E8
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Clears bit `stack[-1] & 7` of byte `stack[-1] >> 3` in dest->eventFlags
 * (a real, newly confirmed KeroFiber field - see
 * include/game/KeroVM.h), then stores the resulting byte value into
 * dest->result. Uses indexed lbzx/stbx naturally (a plain runtime array
 * index, not combined with any compile-time offset, so this doesn't hit the
 * indexed_load_store_plateau class).
 */
void OpClearEventFlag(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *bits = (u8 *) dest->eventFlags;
    s32 idx = stack[-1];
    u8 cleared = bits[idx >> 3] & ~BIT_ARRAY_MASK(idx);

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
void OpEmpty261(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8013521C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Sibling of OpEmpty261 above (retail-contiguous, immediately
 * following it): another real no-op stub.
 */
void OpEmpty260(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x80135220
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets bit `stack[-1] & 7` of byte `stack[-1] >> 3` in
 * dest->eventFlags, storing the updated byte into dest->result.
 * Reached only through g_keroNatives, entry 3 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpSetEventFlag(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *bits = (u8 *) dest->eventFlags;
    s32 idx = stack[-1];
    u8 old = bits[idx >> 3];
    u8 set = old | BIT_ARRAY_MASK(idx);

    bits[idx >> 3] = set;
    dest->result = set;
}

/**
 * @note Address: 0x80135250
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Tests bit `stack[-1] & 7` of byte `stack[-1] >> 3` in
 * record->eventFlags, storing the raw masked byte (0 or the tested
 * bit's value) into record->result. Read-only - unlike
 * game/KeroVM.c's OpClearEventFlag,
 * this sibling never writes back to eventFlags.
 */
void OpTestEventFlag(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *bits = (u8 *) record->eventFlags;
    s32 idx = argStack[-1];

    record->result = BIT_ARRAY_TEST(bits, idx);
}

/**
 * @note Address: 0x80135278
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * ForwardValueToDestField0x10_N cluster, storing
 * MTRandomSmall()'s return directly into dest->result. Reached only
 * through g_keroNatives.
 */
void OpRandom(KeroFiber *dest, void *stack) {
    dest->result = MTRandomSmall();
}

/**
 * @note Address: 0x801352A8
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Lazily allocates/registers something on record->owner (owner):
 * if owner's own +0x4D8 field is 0, looks up a 4x-u16 entry at
 * owner+0x4EC+owner's own u16 +0x52C * 8, forwards its 4 fields to
 * AllocWidgetRecord, and stores the result at owner+0x4D8; if that result is
 * non-zero and owner's own function pointer at +0x4E8 is non-NULL,
 * calls it with the new value. Owner's own +0x4D4 is then always set
 * to 1. Finally, if owner+0x4D8 is non-zero: sets record->waitFlags's
 * 0x10 bit and record->flags2's 0xC0 bits, sets that object's own
 * +0x20 field's 0x8000 bit, resolves owner's own relative-offset table
 * (owner+8 base, indexed by stack[-1] - same math as the already-named
 * GetKeroResource, but NOT calling it since it's inlined here in
 * retail's own compile, presumably because both were originally in the
 * same translation unit and hence get to skip the +4 that every
 * cross-TU caller of GetKeroResource itself applies), and
 * calls SetWidgetRecordFormattedText(*slot, resolved, NULL) - `*slot` (the same owner+0x4D8
 * object AllocWidgetRecord registered), NOT the resolved offset pointer, is
 * the real arg0; `resolved` is arg1 (cast u32); arg2 is a literal 0.
 * Reached only through g_keroNatives, entry 0 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpInitOwnerHandleAndForwardResolvedOffset(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    KeroVM *owner = record->vm;

    OpenEventMessageWidget(owner, 0);

    if (owner->widgets[0] != NULL) {
        KeroVM *owner2 = record->vm;
        u8 *table = owner2->resources;
        void *resolved = table + *(s32 *) (table + argStack[-1] * 4);
        WidgetRecord *widget = owner->widgets[0];

        record->waitFlags |= 0x10;
        record->blockFlags |= 0xC0;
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
 * 0x8025EDD8 (not g_keroNatives - see
 * include/game/KeroVM.h). Pops the shift amount and shifts
 * the new top right by it (arithmetic).
 */
void OpShiftRightArithmetic(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    dest->stack[dest->sp] >>= rhs;
}

/**
 * @note Address: 0x801353C8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the shift amount and shifts the new top left by it.
 */
void OpShiftLeft(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    dest->stack[dest->sp] <<= rhs;
}

/**
 * @note Address: 0x801353FC
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Unary stack-VM opcode: complements the current top of stack in
 * place (`nor r0,r0,r0` = bitwise NOT). No push/pop - sp is
 * unchanged, confirming stack[sp] (not sp-1) is
 * this table's own "current top" slot.
 */
void OpBitwiseNot(KeroFiber *dest) {
    dest->stack[dest->sp] = ~dest->stack[dest->sp];
}

/**
 * @note Address: 0x80135418
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand from the code stream (codes[pc+1])
 * and uses it as `fp + operand` to fetch a ref (SCRIPT_REF_IS_LOCAL) from
 * stack, a local passed by reference. Pushes the local or global the
 * ref names, then advances pc past the inline operand.
 */
void OpPushIndirect(KeroFiber *dest) {
    s32 operand = dest->code[dest->pc + 1];
    s32 value = dest->stack[dest->fp + operand];
    s32 result;

    if (SCRIPT_REF_IS_GLOBAL(value)) {
        result = SCRIPT_GLOBAL(dest, value);
    } else {
        result = dest->stack[value];
    }

    dest->sp += 1;
    dest->stack[dest->sp] = result;
    dest->pc += 1;
}

/**
 * @note Address: 0x80135494
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand and pushes stack[fp +
 * operand] directly (a "load local" opcode - the direct,
 * statically-known-local sibling of OpPushIndirect's runtime-resolved
 * fetch).
 */
void OpPushLocal(KeroFiber *dest) {
    s32 operand;

    dest->sp += 1;
    operand = dest->code[dest->pc + 1];
    dest->stack[dest->sp] = dest->stack[dest->fp + operand];
    dest->pc += 1;
}

/**
 * @note Address: 0x801354E8
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand, a global's ref, and pushes the global
 * it names (SCRIPT_GLOBAL): the statically known sibling of
 * OpPushIndirect.
 */
void OpPushGlobal(KeroFiber *dest) {
    s32 operand;

    dest->sp += 1;
    operand = dest->code[dest->pc + 1];
    dest->stack[dest->sp] = SCRIPT_GLOBAL(dest, operand);
    dest->pc += 1;
}

/**
 * @note Address: 0x80135538
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Pushes the 32-bit immediate held in the next two code words (low half
 * first) and skips them.
 */
void OpPushImmediate32(KeroFiber *dest) {
    u16 lo = dest->code[dest->pc + 1];
    s32 hi = dest->code[dest->pc + 2];
    s32 combined;

    dest->sp += 1;
    combined = lo;
    combined |= hi << 16;
    dest->stack[dest->sp] = combined;
    dest->pc += 2;
}

/**
 * @note Address: 0x80135588
 * @note Size: 0xF4
 * @note Match: 100% (fuzzy)
 *
 * The low table's own sibling of game/KeroNativeTable.c's
 * OpInitOwnerHandleAndForwardResolvedOffset (identical lazy
 * owner-handle-allocation block: owner+0x4D8 slot, owner+0x52C-indexed
 * owner+0x4EC lookup forwarded to AllocWidgetRecord, owner+0x4E8 callback),
 * but sourcing its resolved-offset index from this record's OWN stack top
 * (stack[sp], popped at the end) instead of an external
 * `list[-1]`, and CLEARING slotObj's own +0x20 0x8000 bit (`clrlwi`) instead
 * of setting it - the inverse polarity of the high-table sibling.
 */
void OpInitOwnerHandleClearFlagAndForwardResolvedOffset(KeroFiber *dest) {
    KeroVM *owner = dest->vm;

    OpenEventMessageWidget(owner, 0);

    if (owner->widgets[0] != NULL) {
        u8 *table = owner->resources;
        void *resolved = table + *(s32 *) (table + dest->stack[dest->sp] * 4);
        WidgetRecord *widget = owner->widgets[0];

        dest->waitFlags |= 0x10;
        dest->blockFlags |= 0xC0;
        widget->flags &= ~0x8000;
        SetWidgetRecordFormattedText(widget, resolved, NULL);
    }

    dest->sp -= 1;
}

/**
 * @note Address: 0x8013567C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * ORs the 0x80 bit into dest->waitFlags. Confirmed via the separate, smaller
 * 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 46, NOT
 * g_keroNatives - see include/game/KeroVM.h's top
 * comment): this address is one of that table's handler pointers, and
 * dest+0x14 (waitFlags, u16) matches game/KeroVM.h. Only 1 arg used
 * (dest), no `list` access - same shape as
 * game/ForwardSetActorFlagsAndField0x18.c's waitFlags OR.
 */
void OpEnd(KeroFiber *dest) {
    dest->waitFlags |= 0x80;
}

/**
 * @note Address: 0x8013568C
 * @note Size: 0xA0
 * @note Match: 99.70% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_keroNatives - see
 * include/game/KeroVM.h's top comment). Binary stack-VM
 * opcode: pops the top 2 stack values (top = a string-table index,
 * one below = another string-table index), resolves each through
 * owner+8's own relative-offset table (`table + *(s32*)(table +
 * idx*4)` - same formula as the already-landed GetKeroResource/
 * OpInitOwnerHandleAndForwardResolvedOffset), strcmp()s them, and
 * pushes 1/0 for equal/not-equal - a real "compare two strings by
 * table index" opcode. Real logic 100% confirmed (control flow -
 * including the real per-branch duplicated decrement+store, not a
 * shared merge - matches instruction-for-instruction; writing the
 * push as an explicit if/else over strcmp()'s raw result, not a
 * `cmp == 0` boolean expression, was needed to stop MWCC from folding
 * it into a branchless cntlzw/srwi idiom retail doesn't use).
 * NonMatching: 4 raw bytes differ, a pure load-scheduling tie between
 * the two resolved-index reads (retail loads stack[sp]
 * before stack[sp-1]; several equivalent orderings/
 * pointer-arithmetic forms tried, all either reproduced this exact
 * tie or diverged further) - not chased further.
 */
void OpStringEquals(KeroFiber *dest) {
    KeroVM *owner = dest->vm;
    u8 *table = owner->resources;
    s32 idxTop = dest->stack[dest->sp];
    s32 idxBelow = dest->stack[dest->sp - 1];
    char *strBelow = (char *) (table + *(s32 *) (table + idxBelow * 4));
    char *strTop = (char *) (table + *(s32 *) (table + idxTop * 4));
    s32 cmp = strcmp(strBelow, strTop);

    dest->sp -= 1;
    if (cmp == 0) {
        dest->stack[dest->sp] = 1;
    } else {
        dest->stack[dest->sp] = 0;
    }
}

/**
 * @note Address: 0x8013572C
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unary stack-VM opcode: pushes dest->result onto stack. No inline
 * operand, no pc advance - a plain "push the shared scratch
 * result" opcode, likely used right after a preceding opcode (from
 * either table) wrote a value into `result`.
 */
void OpPushResult(KeroFiber *dest) {
    dest->sp += 1;
    dest->stack[dest->sp] = dest->result;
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
void CopyIndexedField0x2C(KeroFiber *self) {
    s32 idx = self->sp;
    s32 *elems = (s32 *) self;
    self->result = elems[idx + 11];
}

/**
 * @note Address: 0x80135768
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_keroNatives - see
 * include/game/KeroVM.h's top comment). Binary stack-VM
 * arithmetic opcode: pops the top stack value, adds it into the
 * new top in place (`stack[idx-1] += stack[idx]`), then
 * decrements sp - the plain-add sibling of
 * OpShiftRightArithmetic/OpShiftLeft in
 * game/KeroVM.c.
 */
void OpAdd(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] + dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135794
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * A "compound-assign through reference" stack-VM opcode: pops 2 stack
 * values - `target` (one below top) and `rhs` (top). `target` is itself a
 * ref (SCRIPT_REF_IS_LOCAL: a local's stack index or a global), and
 * this opcode XORs `rhs` INTO whatever `target` refers to, in place - no
 * result is pushed, sp drops by 2 (both operands consumed).
 */
void OpXorAssignIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] ^= dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) ^= dest->stack[dest->sp];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x801357F4
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `or`
 * instead of `xor`.
 */
void OpOrAssignIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] |= dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) |= dest->stack[dest->sp];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x80135854
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but `and`
 * instead of `xor`.
 */
void OpAndAssignIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] &= dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) &= dest->stack[dest->sp];
    }

    dest->sp -= 2;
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
void OpSubAssignIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] -= dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) -= dest->stack[dest->sp];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x80135914
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to OpXorAssignIndirect above, but adds
 * `rhs` into the referenced target (`*target += rhs`).
 */
void OpAddAssignIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] += dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) += dest->stack[dest->sp];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x80135974
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The plain-assignment sibling of the *AssignIndirect opcodes above:
 * stores `rhs` (top) directly into whatever `target` (one below top)
 * refers to, with no combine. Same local/global ref split,
 * same sp -= 2 (no result pushed).
 */
void OpStoreTopToIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp - 1];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] = dest->stack[dest->sp];
    } else {
        SCRIPT_GLOBAL(dest, target) = dest->stack[dest->sp];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x801359C4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Unary "dereference" stack-VM opcode: replaces the current top of
 * stack (a ref - local or global, as for the other
 * opcodes in this file) with the value it refers to, in place.
 * sp is unchanged (1 operand in, 1 result out).
 */
void OpDereferenceTop(KeroFiber *dest) {
    s32 ref = dest->stack[dest->sp];
    s32 value;

    if (SCRIPT_REF_IS_GLOBAL(ref)) {
        value = SCRIPT_GLOBAL(dest, ref);
    } else {
        value = dest->stack[ref];
    }

    dest->stack[dest->sp] = value;
}

/**
 * @note Address: 0x80135A04
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The reversed-operand-order sibling of OpStoreTopToIndirect: TOP is
 * the reference this time (not one-below), and the value stored
 * through it comes from one-below-top. Same local/global ref split,
 * same sp -= 2.
 */
void OpStoreBelowToIndirect(KeroFiber *dest) {
    s32 target = dest->stack[dest->sp];

    if (SCRIPT_REF_IS_LOCAL(target)) {
        dest->stack[target] = dest->stack[dest->sp - 1];
    } else {
        SCRIPT_GLOBAL(dest, target) = dest->stack[dest->sp - 1];
    }

    dest->sp -= 2;
}

/**
 * @note Address: 0x80135A54
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * "Restore frame" stack-VM opcode, the counterpart to OpEnterFrame
 * below: resets sp to the saved frame-base value in
 * fp, decrements it by 1, then overwrites fp with
 * whatever value sat at that just-restored base slot (the caller's
 * own previously-saved frame link, popped off in turn) - unwinding
 * one level of the fp-linked frame chain OpEnterFrame builds.
 */
void OpRestoreFrame(KeroFiber *dest) {
    s32 old;

    dest->sp = dest->fp;
    old = dest->sp;
    dest->sp = old - 1;
    dest->fp = dest->stack[old];
}

/**
 * @note Address: 0x80135A7C
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * "Enter frame" stack-VM opcode, the counterpart to OpRestoreFrame
 * above: pushes the CURRENT fp (the caller's frame base) onto
 * stack, sets fp to that just-pushed slot's own index
 * (establishing a new frame base linked back to the old one), then
 * reads one inline 16-bit operand from the code stream and adds it to
 * sp - reserving that many additional local slots for the
 * new frame.
 */
void OpEnterFrame(KeroFiber *dest) {
    s32 savedFrame = dest->fp;
    s16 *codes;
    s32 newIndex = dest->sp + 1;
    s32 topIndex;
    s32 newCodeIndex;

    dest->sp = newIndex;
    dest->stack[newIndex] = savedFrame;
    dest->fp = dest->sp;
    topIndex = dest->sp;
    codes = dest->code;
    newCodeIndex = dest->pc;
    newCodeIndex = newCodeIndex + 1;
    dest->pc = newCodeIndex;
    dest->sp = topIndex + codes[newCodeIndex];
}

/**
 * @note Address: 0x80135AC8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Swaps the top 2 stack values in place (stack[sp] <->
 * stack[sp-1]). sp unchanged.
 */
void OpSwapTop2(KeroFiber *dest) {
    s32 top = dest->stack[dest->sp];
    s32 below = dest->stack[dest->sp - 1];

    dest->stack[dest->sp] = below;
    dest->stack[dest->sp - 1] = top;
}

/**
 * @note Address: 0x80135AF4
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Reads one inline 16-bit operand from the code stream and subtracts
 * it from sp directly - deallocating that many stack
 * without touching fp (unlike OpRestoreFrame's frame-aware
 * unwind above, this is a plain stack-pointer adjustment).
 */
void OpDeallocateArgSlots(KeroFiber *dest) {
    s16 *codes = dest->code;
    s32 newIndex = dest->pc + 1;

    dest->pc = newIndex;
    dest->sp -= codes[newIndex];
}

/**
 * @note Address: 0x80135B1C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Decrements dest->sp by 1. Confirmed via the separate, smaller
 * 56-entry code<0x100 dispatch table at 0x8025EDD8 (index 28, NOT
 * g_keroNatives - see include/game/KeroVM.h's top
 * comment): this address is one of that table's handler pointers, and
 * dest+0x8 (sp, s32) matches game/KeroVM.h. Only 1 arg
 * used (dest), no `list` access. Real purpose of a handler backing up its own
 * dispatcher cursor is unconfirmed.
 */
void OpPop(KeroFiber *dest) {
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135B2C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * A handler of the separate, smaller 56-entry code<0x100 dispatch
 * table at 0x8025EDD8 (NOT g_keroNatives - see
 * include/game/KeroVM.h's top comment). Reads one inline
 * 16-bit operand and pushes `fp + operand` itself (a local-
 * variable REFERENCE/index, not its dereferenced value).
 */
void OpPushLocalRef(KeroFiber *dest) {
    s32 operand;

    dest->sp += 1;
    operand = dest->code[dest->pc + 1];
    dest->stack[dest->sp] = dest->fp + operand;
    dest->pc += 1;
}

/**
 * @note Address: 0x80135B74
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * The same as OpPushImmediate32 (game/KeroVM.c):
 * pushes the 32-bit immediate in the next two code words.
 */
void OpPushImmediateWord(KeroFiber *dest) {
    u16 lo = dest->code[dest->pc + 1];
    s32 hi = dest->code[dest->pc + 2];
    s32 combined;

    dest->sp += 1;
    combined = lo;
    combined |= hi << 16;
    dest->stack[dest->sp] = combined;
    dest->pc += 2;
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
void OpPushImmediate16(KeroFiber *dest) {
    s32 operand;

    dest->sp += 1;
    operand = dest->code[dest->pc + 1];
    dest->stack[dest->sp] = operand;
    dest->pc += 1;
}

/**
 * @note Address: 0x80135C04
 * @note Size: 0x3C
 * @note Match: 100% (fuzzy)
 *
 * A real control-flow opcode. If sp > 3 (i.e. there is at
 * least one call frame active below the initial 3-word "0x2a" seed
 * pushed by the dispatcher's lazy-bind step - see
 * include/game/KeroVM.h's top comment), pops the top
 * stack value and jumps to it (`pc = value - 1`, the `-1`
 * cancelling the dispatcher's own unconditional post-handler
 * `pc += 1`) - a real "return"/unconditional-jump-to-popped-
 * address opcode. Otherwise (at the outermost frame, nothing left to
 * return to), sets waitFlags's 0x80 bit instead, ending this record's
 * opcode stream for the frame.
 */
void OpJumpOrTerminate(KeroFiber *dest) {
    if (dest->sp > 3) {
        s32 old = dest->sp;
        s32 target;

        dest->sp = old - 1;
        target = dest->stack[old];
        dest->pc = target - 1;
    } else {
        dest->waitFlags |= 0x80;
    }
}

/**
 * @note Address: 0x80135C40
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * A real "call" opcode: pushes `pc + 3` (the return address -
 * this opcode's own pc plus its 2 inline operand words plus 1,
 * matching the dispatcher's own post-handler `pc += 1`), then
 * reads a 32-bit absolute jump target from those same 2 inline code
 * words and jumps to it (`pc = target - 1`, again cancelling
 * the dispatcher's own trailing increment). Counterpart to
 * OpJumpOrTerminate's "return" above.
 */
void OpCall(KeroFiber *dest) {
    s32 returnAddr;
    s32 lo;
    s32 hi;
    s32 target;

    dest->sp += 1;
    returnAddr = dest->pc + 3;
    dest->stack[dest->sp] = returnAddr;
    lo = dest->code[dest->pc + 1];
    hi = dest->code[dest->pc + 2];
    target = (u16) lo | (hi << 16);
    dest->pc = target - 1;
}

/**
 * @note Address: 0x80135C90
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump: reads one inline sign-extended 16-bit
 * offset and adds it directly to pc (no push/pop).
 */
void OpJumpRelative(KeroFiber *dest) {
    s32 offset = dest->code[dest->pc + 1];

    dest->pc += offset;
}

/**
 * @note Address: 0x80135CB0
 * @note Size: 0x50
 * @note Match: 100% (fuzzy)
 *
 * Conditional relative jump: pops the top stack value; if nonzero,
 * reads one inline sign-extended 16-bit offset and adds it to
 * pc (same formula as OpJumpRelative); if zero, just advances
 * pc past the inline operand without jumping.
 */
void OpJumpRelativeIfNonZero(KeroFiber *dest) {
    s32 old = dest->sp;
    s32 cond;

    dest->sp = old - 1;
    cond = dest->stack[old];

    if (cond != 0) {
        s32 offset = dest->code[dest->pc + 1];

        dest->pc += offset;
    } else {
        dest->pc += 1;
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
void OpJumpRelativeIfZero(KeroFiber *dest) {
    s32 old = dest->sp;
    s32 cond;

    dest->sp = old - 1;
    cond = dest->stack[old];

    if (cond == 0) {
        s32 offset = dest->code[dest->pc + 1];

        dest->pc += offset;
    } else {
        dest->pc += 1;
    }
}

/**
 * @note Address: 0x80135D50
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Unconditional relative jump like OpJumpRelative, but to
 * `pc + offset - 1`: after the dispatcher's trailing
 * `pc += 1` this lands exactly on `pc + offset`, one
 * before OpJumpRelative's target, so the two opcodes count `offset`
 * from different bases.
 */
void OpJumpRelative2(KeroFiber *dest) {
    s32 idx = dest->pc;
    s32 offset = dest->code[idx + 1];

    idx = offset + idx;
    dest->pc = idx - 1;
}

/**
 * @note Address: 0x80135D74
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a != b`.
 */
void OpNotEqual(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a != b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135DAC
 * @note Size: 0x34
 *
 * Pops `b` and replaces `a` below it with `a == b`.
 */
void OpEqual(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a == b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135DE0
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a <= b` (signed).
 */
void OpLessOrEqual(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a <= b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135E18
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a < b` (signed).
 */
void OpLessThan(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a < b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135E54
 * @note Size: 0x38
 *
 * Pops `b` and replaces `a` below it with `a >= b` (signed).
 */
void OpGreaterOrEqual(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a >= b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135E8C
 * @note Size: 0x3C
 *
 * Pops `b` and replaces `a` below it with `a > b` (signed).
 */
void OpGreaterThan(KeroFiber *dest) {
    s32 idx = dest->sp;
    s32 a = dest->stack[idx - 1];
    s32 b = dest->stack[idx];

    dest->stack[idx - 1] = a > b;
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135EC8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise XOR: pops 2 stack values, XORs them, stores in
 * place of the new top - the plain (non-indirect-reference) sibling of
 * OpXorAssignIndirect in game/KeroVM.c.
 */
void OpXor(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] ^ dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135EF4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical AND (not bitwise): pops 2 stack
 * values, pushes 1 if BOTH are nonzero, else 0.
 */
void OpLogicalAnd(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] && dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135F34
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Logical OR (not bitwise): pops 2 stack values, pushes 1 if EITHER
 * is nonzero, else 0.
 */
void OpLogicalOr(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] || dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135F74
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * Unary in-place opcode: sets bit 31 of the current top of stack.
 * sp unchanged.
 */
void OpSetHighBit(KeroFiber *dest) {
    dest->stack[dest->sp] |= (s32) 0x80000000u;
}

/**
 * @note Address: 0x80135F90
 * @note Size: 0x20
 *
 * Replaces the top of the stack with its logical not.
 */
void OpLogicalNot(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx] = !dest->stack[idx];
}

/**
 * @note Address: 0x80135FB0
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise AND: pops 2 stack values, ANDs them, stores in
 * place of the new top - the plain sibling of OpAndAssignIndirect.
 */
void OpBitwiseAnd(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] & dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135FDC
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Binary bitwise OR: pops 2 stack values, ORs them, stores in place
 * of the new top - the plain sibling of OpOrAssignIndirect.
 */
void OpBitwiseOr(KeroFiber *dest) {
    s32 idx = dest->sp;

    dest->stack[idx - 1] = dest->stack[idx - 1] | dest->stack[idx];
    dest->sp -= 1;
}

/**
 * @note Address: 0x80136008
 * @note Size: 0x60
 * @note Match: 100% (fuzzy)
 *
 * Pops the divisor and replaces the new top with the remainder; a zero
 * divisor gives INT_MAX instead.
 */
void OpModulo(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    if (rhs != 0) {
        dest->stack[dest->sp] %= rhs;
    } else {
        dest->stack[dest->sp] = 0x7FFFFFFF;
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
void OpDivide(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    if (rhs != 0) {
        dest->stack[dest->sp] /= rhs;
    } else {
        dest->stack[dest->sp] = 0x7FFFFFFF;
    }
}

/**
 * @note Address: 0x801360C0
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and subtracts it from the new top.
 */
void OpSubtract(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    dest->stack[dest->sp] -= rhs;
}

/**
 * @note Address: 0x801360F4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and multiplies the new top by it.
 */
void OpMultiply(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    dest->stack[dest->sp] *= rhs;
}

/**
 * @note Address: 0x80136128
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the top and adds it to the new top: a second ADD opcode,
 * written as a pop rather than as OpAdd (game/KeroVM.c)
 * is, so it compiles differently.
 */
void OpAddAlt(KeroFiber *dest) {
    s32 rhs = dest->stack[dest->sp--];

    dest->stack[dest->sp] += rhs;
}

/**
 * @note Address: 0x8013615C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Real no-op stub, not an unclaimed function.
 */
void OpNop(KeroFiber *record, void *stack) {
}
