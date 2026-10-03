#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/AllocWidgetRecord.h"
#include "game/sweep_800BA7E8.h"
#include "game/OpBitwiseNot.h"
#include "game/OpInitOwnerHandleClearFlagAndForwardResolvedOffset.h"
#include "game/OpPushGlobal.h"
#include "game/OpPushImmediate32.h"
#include "game/OpPushIndirect.h"
#include "game/OpPushLocal.h"
#include "game/OpShiftLeft.h"
#include "game/OpShiftRightArithmetic.h"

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
    u8 *owner = (u8 *) dest->ownerPtr;
    u32 *slot = (u32 *) (owner + 0x4D8);

    if (*slot == 0) {
        u16 idx = *(u16 *) (owner + 0x52C);
        u16 *entry = (u16 *) (owner + 0x4EC + idx * 8);
        u32 result = (u32) AllocWidgetRecord(entry[0], entry[1], entry[2], entry[3]);

        *slot = result;
        if (result != 0) {
            void (*cb)(s32) = *(void (**)(s32)) (owner + 0x4E8);

            if (cb != NULL) {
                cb(*slot);
            }
        }
    }

    *(s32 *) (owner + 0x4D4) = 1;

    if (*slot != 0) {
        u8 *table = *(u8 **) (owner + 8);
        void *resolved = table + *(s32 *) (table + dest->argSlots[dest->argSlotIndex] * 4);
        void *slotObj = (void *) *slot;

        dest->flags1 |= 0x10;
        dest->flags2 |= 0xC0;
        *(u16 *) ((u8 *) slotObj + 0x20) &= ~0x8000;
        fn_800BA7E8(slotObj, (u32) resolved, 0);
    }

    dest->argSlotIndex -= 1;
}
