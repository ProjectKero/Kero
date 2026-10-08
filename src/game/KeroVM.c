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
#include "game/OpDrop.h"
#include "game/OpPop.h"
#include "game/OpDereferenceTop.h"
#include "game/OpDivide.h"
#include "game/OpEnterFrame.h"
#include "game/OpEqual.h"
#include "game/OpGreaterOrEqual.h"
#include "game/OpGreaterThan.h"
#include "game/OpShowMessage.h"
#include "game/OpReturn.h"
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
#include "game/OpSetSignBit.h"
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
#include "game/OpSetResult.h"
#include "game/GetKeroResource.h"
#include <string.h>
#include "game/OpClearEventFlag.h"
#include "game/OpEmpty261.h"
#include "game/OpEmpty260.h"
#include "game/MTRandom.h"
#include "game/WidgetRecord.h"
#include "game/OpSetEventFlag.h"
#include "game/OpRandom.h"
#include "game/OpShowMessageNoWait.h"
#include "game/OpTestEventFlag.h"
#include "game/RunKeroVM.h"

/**
 * @note Address: 0x80134AC8
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Sets widget rect `index` of the KeroVM at `base` to {a, b, c, d}.
 * `unused7` is unread but kept: retail's caller passes it explicitly.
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
 * Closes and clears message widget `slot`, if one is open.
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
 * Opens message widget `slot` in the current widget rect if it is not open
 * (calling onWidgetOpen with it), sets widgetActive, and returns the widget.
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
 * Installs a script container, freeing the previous one. Layout: u32 entryCount,
 * u32 entryOffsets[entryCount], u32 codeCount, s16 codes[codeCount] padded to
 * 4 bytes, a u32, then the resource table. Stops every fiber.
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
 * Starts a fiber in the first free slot at code index `pc`, which must hold
 * KERO_SCRIPT_MAGIC (or 0x1F). Pushes `arg0`, `arg1` and the count 2.
 * Returns the fiber's index, or -1 if the code is wrong or no slot is free.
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
 * Starts event `eventIndex` in the first free fiber, skipping the leading
 * KERO_SCRIPT_MAGIC (0x1F is not accepted). Pushes `arg0`, `arg1` and the
 * count 2. Returns the fiber, or NULL if the code is wrong or none is free.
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
    (KeroOp) OpNop,                                     /* 0 */
    OpAddAlt,                                           /* 1 */
    OpMultiply,                                         /* 2 */
    OpSubtract,                                         /* 3 */
    OpDivide,                                           /* 4 */
    OpModulo,                                           /* 5 */
    OpBitwiseOr,                                        /* 6 */
    OpBitwiseAnd,                                       /* 7 */
    OpLogicalNot,                                       /* 8 */
    OpSetSignBit,                                       /* 9 */
    OpLogicalOr,                                        /* 10 */
    OpLogicalAnd,                                       /* 11 */
    OpXor,                                              /* 12 */
    OpGreaterThan,                                      /* 13 */
    OpGreaterOrEqual,                                   /* 14 */
    OpLessThan,                                         /* 15 */
    OpLessOrEqual,                                      /* 16 */
    OpEqual,                                            /* 17 */
    OpNotEqual,                                         /* 18 */
    OpJumpRelative2,                                    /* 19 */
    OpJumpRelativeIfZero,                               /* 20 */
    OpJumpRelativeIfNonZero,                            /* 21 */
    OpJumpRelative,                                     /* 22 */
    OpCall,                                             /* 23 */
    OpReturn,                                           /* 24 */
    OpPushImmediate16,                                  /* 25 */
    OpPushImmediateWord,                                /* 26 */
    OpPushLocalRef,                                     /* 27 */
    OpPop,                                              /* 28 */
    OpDrop,                                             /* 29 */
    OpSwapTop2,                                         /* 30 */
    OpEnterFrame,                                       /* 31 */
    OpRestoreFrame,                                     /* 32 */
    OpStoreBelowToIndirect,                             /* 33 */
    OpDereferenceTop,                                   /* 34 */
    OpStoreTopToIndirect,                               /* 35 */
    OpAddAssignIndirect,                                /* 36 */
    OpSubAssignIndirect,                                /* 37 */
    OpAndAssignIndirect,                                /* 38 */
    OpOrAssignIndirect,                                 /* 39 */
    OpXorAssignIndirect,                                /* 40 */
    OpAdd,                                              /* 41 */
    (KeroOp) OpNop,                                     /* 42 */
    OpSetResult,                                        /* 43 */
    OpPushResult,                                       /* 44 */
    OpStringEquals,                                     /* 45 */
    OpEnd,                                              /* 46 */
    OpShowMessage,                                      /* 47 */
    OpPushImmediate32,                                  /* 48 */
    OpPushGlobal,                                       /* 49 */
    OpPushLocal,                                        /* 50 */
    OpPushIndirect,                                     /* 51 */
    OpBitwiseNot,                                       /* 52 */
    OpShiftLeft,                                        /* 53 */
    OpShiftRightArithmetic,                             /* 54 */
    NULL,                                               /* 55 */
};

/**
 * @note Address: 0x80134E70
 * @note Size: 0x204
 * @note Match: 100.00% (fuzzy)
 *
 * Runs one frame of the VM. For each live fiber, counts down waitFrames,
 * collects a popup's answer into result, and notices the message box closing;
 * then runs instructions and natives until waitFlags is set. A fiber that ends
 * is freed, closing the message box if it held it; widgetActive is cleared once
 * no live fiber holds it. Returns the number of live fibers.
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
 * Returns resource `index`: the resource table holds s32 offsets from its own
 * start. Templates and curves begin with a 4-byte header that callers skip.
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
 * Frees the loaded scripts, clears the code/resource pointers and widget
 * slots, stops every fiber, and resets the widget rects (rect 0 to
 * {0x40, 0x140, 0x1A, 4}) and onWidgetOpen.
 *
 * NonMatching: addressing only; retail reaches widgets[] through vm + 8 with
 * a 0x4D8 displacement.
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

static inline void *AllocFromGameHeap(s32 size) {
    return Z_Malloc(size);
}

/**
 * @note Address: 0x80135184
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Allocates a zeroed KeroVM with `count` fibers.
 */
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
 * Native: clears event flag stack[-1] and sets result to the updated flag
 * byte.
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
 * Native: does nothing.
 */
void OpEmpty261(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x8013521C
 * @note Size: 0x4
 * @note Match: 100% (fuzzy)
 *
 * Native: does nothing.
 */
void OpEmpty260(KeroFiber *record, void *stack) {
}

/**
 * @note Address: 0x80135220
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Native: sets event flag stack[-1] and sets result to the updated flag
 * byte.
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
 * Native: sets result to event flag stack[-1]'s bit (nonzero if set).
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
 * Native: sets result to MTRandomSmall().
 */
void OpRandom(KeroFiber *dest, void *stack) {
    dest->result = MTRandomSmall();
}

/**
 * @note Address: 0x801352A8
 * @note Size: 0xEC
 * @note Match: 100% (fuzzy)
 *
 * Native: opens message widget 0 and shows resource stack[-1] in it, with
 * widget flag 0x8000 set. The fiber takes the message box (blockFlags 0xC0)
 * and waits for it (waitFlags 0x10). GetKeroResource is inlined.
 */
void OpShowMessageNoWait(KeroFiber *record, void *stack) {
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
 * Pops the shift amount and shifts the new top right by it (arithmetic).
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
 * Replaces the top with its bitwise complement.
 */
void OpBitwiseNot(KeroFiber *dest) {
    dest->stack[dest->sp] = ~dest->stack[dest->sp];
}

/**
 * @note Address: 0x80135418
 * @note Size: 0x7C
 * @note Match: 100% (fuzzy)
 *
 * Pushes the variable named by the ref in local `operand` (stack[fp + operand]),
 * a local or global passed by reference.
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
 * Pushes local `operand` (stack[fp + operand]).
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
 * Pushes the global named by the inline operand (a ref from 0x1000 up).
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
 * Pushes the 32-bit immediate in the next two code words (low half first).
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
 * Pops a resource index and shows that resource in message widget 0, with
 * widget flag 0x8000 clear. The fiber takes the message box (blockFlags 0xC0)
 * and waits for it (waitFlags 0x10).
 */
void OpShowMessage(KeroFiber *dest) {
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
 * Ends the fiber.
 */
void OpEnd(KeroFiber *dest) {
    dest->waitFlags |= 0x80;
}

/**
 * @note Address: 0x8013568C
 * @note Size: 0xA0
 * @note Match: 99.70% (fuzzy)
 *
 * Pops two resource indices and pushes 1 if the resource strings are equal,
 * else 0. The push is an explicit if/else so MWCC does not emit cntlzw.
 *
 * NonMatching: load order only; retail reads stack[sp] before stack[sp - 1].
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
 * Pushes result.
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
 * Sets result to the top of the stack, without popping. Indexed off the fiber
 * base so MWCC uses retail's immediate-offset addressing.
 */
void OpSetResult(KeroFiber *self) {
    s32 idx = self->sp;
    s32 *elems = (s32 *) self;
    self->result = elems[idx + 11];
}

/**
 * @note Address: 0x80135768
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Pops the top two values and pushes their sum.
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
 * Pops a value and a ref below it, and XORs the value into the referenced
 * variable.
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
 * Pops a value and a ref below it, and ORs the value into the referenced
 * variable.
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
 * Pops a value and a ref below it, and ANDs the value into the referenced
 * variable.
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
 * Pops a value and a ref below it, and subtracts the value from the
 * referenced variable.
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
 * Pops a value and a ref below it, and adds the value to the referenced
 * variable.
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
 * Pops a value and a ref below it, and stores the value in the referenced
 * variable.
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
 * Replaces the ref on top of the stack with the variable's value.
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
 * Pops a ref and a value below it, and stores the value in the referenced
 * variable.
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
 * Leaves the current frame: drops its locals and restores the caller's fp
 * from the slot OpEnterFrame saved it in.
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
 * Enters a frame: pushes fp, points fp at that slot, and reserves `operand`
 * slots for locals (stack[fp + k]).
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
 * Swaps the top two values.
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
 * Drops `operand` values from the stack.
 */
void OpDrop(KeroFiber *dest) {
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
 * Discards the top value.
 */
void OpPop(KeroFiber *dest) {
    dest->sp -= 1;
}

/**
 * @note Address: 0x80135B2C
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * Pushes a ref to local `operand` (fp + operand).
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
 * Pushes the 32-bit immediate in the next two code words, like
 * OpPushImmediate32.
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
 * Pushes the sign-extended 16-bit inline operand.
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
 * Pops the return address and continues there. At top level (only the
 * start arguments on the stack) it ends the fiber instead.
 */
void OpReturn(KeroFiber *dest) {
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
 * Pushes the return address (the code after the 32-bit operand) and jumps
 * to the code index in the operand. Jumps set pc one short because RunKeroVM
 * advances pc after each instruction.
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
 * Jumps by the inline offset, counted from the operand word.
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
 * Pops a value and, if nonzero, jumps by the inline offset (counted from the
 * operand word); otherwise skips the operand.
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
 * Pops a value and, if zero, jumps by the inline offset (counted from the
 * operand word); otherwise skips the operand.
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
 * Jumps by the inline offset, counted from the instruction itself (one
 * earlier than OpJumpRelative).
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
 * Pops the top two values and pushes their XOR.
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
 * Pops the top two values and pushes 1 if both are nonzero, else 0.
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
 * Pops the top two values and pushes 1 if either is nonzero, else 0.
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
 * Sets bit 31 of the top value.
 */
void OpSetSignBit(KeroFiber *dest) {
    dest->stack[dest->sp] |= (s32) 0x80000000u;
}

/**
 * @note Address: 0x80135F90
 * @note Size: 0x20
 *
 * Replaces the top with its logical not.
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
 * Pops the top two values and pushes their bitwise AND.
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
 * Pops the top two values and pushes their bitwise OR.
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
 * Pops the top and adds it to the new top. Same operation as OpAdd, written
 * as a pop so it compiles like retail.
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
 * Does nothing (codes 0 and KERO_SCRIPT_MAGIC).
 */
void OpNop(KeroFiber *record, void *stack) {
}
