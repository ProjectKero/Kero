#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/MTRandom.h"
#include "game/AllocWidgetRecord.h"
#include "game/sweep_800BA7E8.h"
#include "game/OpSetBitFlagInRecordArray1.h"
#include "game/SetResultToSmallRandom.h"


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
 * game/OpClearBitFlagInRecordArray1.c's OpClearBitFlagInRecordArray1,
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
 * calls fn_800BA7E8(*slot, resolved, 0) - `*slot` (the same owner+0x4D8
 * object AllocWidgetRecord registered), NOT the resolved offset pointer, is
 * the real arg0; `resolved` is arg1 (cast u32); arg2 is a literal 0.
 * Reached only through g_actorEventOpcodeTable, entry 0 (no direct
 * `bl` callers found anywhere else in the project).
 */
void OpInitOwnerHandleAndForwardResolvedOffset(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    ActorEventRecordManager *owner = record->ownerPtr;

    if (owner->widgets[0] == NULL) {
        EventWidgetRect *rect = &owner->widgetRects[owner->widgetRectIndex];
        WidgetRecord *widget = AllocWidgetRecord(rect->x, rect->y, rect->cols, rect->rows);

        owner->widgets[0] = widget;
        if (widget != NULL && owner->onWidgetOpen != NULL) {
            owner->onWidgetOpen(owner->widgets[0]);
        }
    }

    owner->widgetActive = 1;

    if (owner->widgets[0] != NULL) {
        ActorEventRecordManager *owner2 = record->ownerPtr;
        u8 *table = owner2->stringTable;
        void *resolved = table + *(s32 *) (table + argStack[-1] * 4);
        WidgetRecord *widget = owner->widgets[0];

        record->flags1 |= 0x10;
        record->flags2 |= 0xC0;
        widget->flags |= 0x8000;
        fn_800BA7E8(widget, (u32) resolved, 0);
    }
}
