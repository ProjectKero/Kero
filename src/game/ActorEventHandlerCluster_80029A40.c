#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"
#include "game/game.h"
#include "game/GameSystem.h"
#include "game/HistoryRingBuffer.h"
#include "game/fn_800BC450.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/fn_80134B2C.h"
#include "game/sweep_800BA7E8.h"
#include "game/sweep_800BC148.h"
#include "game/fn_800BC53C.h"
#include "game/OpCheckOwnerArrayElementFieldZero.h"
#include "game/OpClearBitFlagOnIndirectPtr1.h"
#include "game/OpCopyIndirectFieldOrZero1.h"
#include "game/OpForwardClearActorFlag0xC0Field0x16.h"
#include "game/OpForwardOwnerFieldConditionalCall1.h"
#include "game/OpForwardSetActorFlag0x40Field0x16.h"
#include "game/OpForwardThreeValuesWithSelf.h"
#include "game/OpSetBitFlagOnIndirectPtr1.h"
#include "game/OpSetVec3FieldViaIndirectPtr0x38.h"

extern s32 g_renderSlotHandleTable[];
extern s32 lbl_80262678[];
extern void *fn_800BC6D0(void *a);
extern PadSlot *g_padStatus;
extern u16 lbl_80167C78[12];

/**
 * @note Address: 0x80029A40
 * @note Size: 0x28
 * @note Match: 100%
 *
 * True 100%. `dest` (K&R dead first param) is never read; instead
 * re-derives its own target pointer from `stack[-4]` (an argSlots-array
 * value used as a raw pointer, not a number), re-reading it fresh before
 * each of the 3 stores rather than caching it once (matches this
 * project's established "retail often re-reads a nested pointer field
 * fresh each use" pattern). Writes 3 consecutive f32 fields (+0x38/+0x3C/
 * +0x40, likely a Vec3) from stack[-3]/stack[-2]/stack[-1]. Batch-mined from
 * g_actorEventOpcodeTable.
 *
 * The 3 argSlots values are raw IEEE-754 float bit patterns stored in the
 * s32 argSlots array, not integers - retail loads them with a plain `lfs`
 * (bit-for-bit), never converting. An earlier version of this function
 * assigned `stack[-N]` (s32) directly into the f32 destination, which is a
 * real numeric int-to-float *conversion* in C, not a bit-reinterpret;
 * that made MWCC emit its int-to-double magic-constant conversion
 * sequence (lis 0x4330/xoris 0x8000/fsubs) at every store, 3x the real
 * instruction count (0x74 vs retail's 0x28) with a spurious relocation to
 * the generated `@10` double constant. Fixed by reinterpreting `stack` as
 * `f32 *` for the reads (`flist[-N]`), which reads the same 4 bytes as a
 * float directly with no conversion, matching retail's `lfs`.
 */
void OpSetVec3FieldViaIndirectPtr0x38(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    f32 *flist = (f32 *) stack;

    *(f32 *) ((u8 *) stack[-4] + 0x38) = flist[-3];
    *(f32 *) ((u8 *) stack[-4] + 0x3C) = flist[-2];
    *(f32 *) ((u8 *) stack[-4] + 0x40) = flist[-1];
}

/**
 * @note Address: 0x80029A68
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read. `stack[-2]` is a pointer (NULL-checked, no-op if
 * NULL); clears the bits set in `stack[-1]` from that pointer's own +0x10
 * field. Sibling to OpSetBitFlagOnIndirectPtr1.c (same shape, `or`
 * instead of `andc`), immediately after this one in the table. Reached
 * only through g_actorEventOpcodeTable, entry 20 (no direct `bl`
 * callers found anywhere else in the project).
 */
void OpClearBitFlagOnIndirectPtr1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        *(u32 *) ((u8 *) raw + 0x10) &= ~stack[-1];
    }
}

/**
 * @note Address: 0x80029A88
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `dest` (K&R dead first
 * param) is never read. `stack[-2]` is a pointer (NULL-checked, no-op if
 * NULL); sets the bits in `stack[-1]` on that pointer's own +0x10 field.
 * Sibling to OpClearBitFlagOnIndirectPtr1.c (same shape, `or` instead
 * of `andc`), immediately before this one in the table. Reached only
 * through g_actorEventOpcodeTable, entry 19 (no direct `bl` callers
 * found anywhere else in the project).
 */
void OpSetBitFlagOnIndirectPtr1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-2];

    if (raw != 0) {
        *(u32 *) ((u8 *) raw + 0x10) |= stack[-1];
    }
}

/**
 * @note Address: 0x80029AA8
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. `stack[-1]` is a pointer;
 * if non-NULL, copies that pointer's own +0x10 field into dest->result
 * (+0x10), otherwise writes 0. Reached only through
 * g_actorEventOpcodeTable, entry 18 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpCopyIndirectFieldOrZero1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    s32 raw = stack[-1];

    if (raw != 0) {
        dest->result = *(s32 *) ((u8 *) raw + 0x10);
        return;
    }
    dest->result = 0;
}

/**
 * @note Address: 0x80029ACC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Entry 17 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). The
 * read-counterpart of
 * OpSetActorFieldBitsAndRegisterRenderSlotHandle.c's write:
 * `record->result = (stack[-1] <= 0x280) ? g_renderSlotHandleTable[stack[-1] - 1]
 * : 0`.
 */
void OpGetRenderSlotHandle(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if ((u32) argStack[-1] <= 0x280) {
        record->result = g_renderSlotHandleTable[argStack[-1] - 1];
    } else {
        record->result = 0;
    }
}

/**
 * @note Address: 0x80029B00
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Entry 141 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record->result =
 * ResolveRelOffsetEntry(record->ownerPtr, stack[-2])[stack[-1] + 1]` -
 * a struct-array-subscript read one slot past the resolved index,
 * same trick as GetArrayElementField0xC.c.
 */
void OpGetResolvedOffsetArrayElementPlusOne(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-2]);
    s32 *arr = (s32 *) resolved;

    record->result = arr[argStack[-1] + 1];
}

/**
 * @note Address: 0x80029B54
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Entry 129 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record`/`stack`
 * beyond `stack[-1]` are dead. If `stack[-1]` is non-zero, calls
 * `ConfigurePadRepeatState(1, 0xF0000F, 0xA, 5)`; otherwise calls
 * `ClearPadSlotFlags(1)`.
 */
void OpConfigurePadRepeatOrClear(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    if (argStack[-1] != 0) {
        ConfigurePadRepeatState(1, 0xf0000f, 0xa, 5);
    } else {
        ClearPadSlotFlags(1);
    }
}

/**
 * @note Address: 0x80029BA0
 * @note Size: 0x1CC
 * @note Match: 97.51%
 *
 * Entry 128 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `n = list[0]` (a count, stored FORWARD of the
 * dispatcher's own `stack` pointer - the source pushes its args then a
 * trailing count). A plain for-loop (MWCC auto-unrolls it 8-wide, per
 * the kero_unrolled_loop_ctr_plateau pattern) copies `list[i-n+1]` for
 * `i` in `[0,n)` into the fixed scratch table `lbl_80262678` (so the
 * table ends up holding `n-1` reversed pushed values followed by `n`
 * itself as the last slot). If `n >= 1`: calls
 * `fn_80134B2C(record->ownerPtr, 0)`; if that returns non-NULL, resolves
 * `ResolveRelOffsetEntry(record->ownerPtr, stack[-n])`, sets bit 0x10 of
 * `record->flags1`, bit 0xC0 of `record->flags2`, bit 0x8000 of the
 * returned object's own `+0x20` field, then calls `fn_800BA7E8(obj,
 * resolved, lbl_80262678)`.
 *
 * NonMatching: loop body logic confirmed correct (values/table layout
 * verified by hand from the raw disasm) but MWCC's auto-unroller
 * computes a slightly different trip-count threshold for the 8-wide
 * unrolled block and its scalar remainder loop than retail (an
 * `n` vs `n-1` off-by-one in the unroll-boundary comparison) - tried
 * ascending/descending/do-while loop-shape variants, none reproduced
 * retail's exact threshold; not chased further given batch size. Tail
 * (fn_80134B2C/ResolveRelOffsetEntry/fn_800BA7E8 calls) is otherwise
 * byte-identical once reached.
 */
void OpCopyArgsAndInvokeHandler(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 n = argStack[0];
    s32 i;

    if (n >= 1) {
        void *obj;

        for (i = 1; i <= n; i++) {
            lbl_80262678[i - 1] = argStack[i - n];
        }

        obj = fn_80134B2C(record->ownerPtr, 0);
        if (obj != NULL) {
            void *resolved = (void *) ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-n]);

            record->flags1 |= 0x10;
            record->flags2 |= 0xc0;
            *(u16 *) ((u8 *) obj + 0x20) |= 0x8000;
            fn_800BA7E8(obj, (u32) resolved, (s32) lbl_80262678);
        }
    }
}

/**
 * @note Address: 0x80029D6C
 * @note Size: 0xF0
 * @note Match: 91.75%
 *
 * Entry 130 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Resolves `res = ResolveRelOffsetEntry(
 * record->ownerPtr, stack[-1])`, then `obj = fn_800BC6D0(res)`. `res`'s
 * first word is a count; for each of `res`'s following words, resolves
 * it via `ResolveRelOffsetEntry(record->ownerPtr, res[i+1])` and calls
 * `fn_800BC53C(obj, i, resolvedElem, 0)`. Then `fn_800BC450(obj,
 * stack[-2], 8)`, stashes `obj` into `record->ptr0x24`, computes `half =
 * (0x1E0 - ptr0x24->unkd * ptr0x24->unk34) / 2` (byte * halfword,
 * signed division), calls `fn_800BC158(ptr0x24, 0xC0, half, 1)` then
 * `fn_800BC148(ptr0x24, 0xC0, half, 1)` (ptr0x24 re-read fresh for the
 * second call), zeroes `record->field0x18`, and sets bit 8 of
 * `record->flags1`.
 *
 * NonMatching: call sequence/field-offset logic confirmed correct via
 * disasm (every call target, argument, and field offset matches); the
 * `stmw`-saved r26-r31 register set gets a different variable-to-
 * register assignment than retail across the loop and the 2 post-loop
 * calls - a register-allocation difference not resolved by the pointer
 * vs array-index loop-shape variants tried, not chased further given
 * batch size.
 */
void OpBuildCenteredResolvedArrayDisplayObject(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 arg2 = argStack[-2];
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, argStack[-1]);
    void *obj = fn_800BC6D0((void *) res);
    s32 *resArr = (s32 *) res;
    s32 count = resArr[0];
    s32 *p = &resArr[1];
    s32 i;
    s32 half;

    for (i = 0; i < count; i++) {
        s32 val = *p;
        s32 elem;

        p++;
        elem = ResolveRelOffsetEntry((s32) record->ownerPtr, val);
        fn_800BC53C(obj, i, elem, 0);
    }

    fn_800BC450(obj, arg2, 8);
    record->ptr0x24 = obj;

    {
        u8 b = *(u8 *) ((u8 *) record->ptr0x24 + 0xd);
        u16 h = *(u16 *) ((u8 *) record->ptr0x24 + 0x34);

        half = (0x1e0 - b * h) / 2;
    }
    fn_800BC158((s16 *) record->ptr0x24, 0xc0, half, 1);
    fn_800BC148((s16 *) record->ptr0x24, 0xc0, half, 1);

    record->field0x18 = 0;
    record->flags1 |= 8;
}

/**
 * @note Address: 0x80029E5C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * base = dest->ownerPtr (+0x28), element = base +
 * stack[-1]*0x42C (the same 0x42C stride ActorEventRecord/
 * AllocCounted1068ByteArray's elements use elsewhere in this project -
 * real relationship, if any, between this array and either of those NOT
 * confirmed), and dest->result is set to 1 if element's own +0x530
 * field is zero, else 0 (a cntlzw/srwi "is-zero-as-1-or-0" idiom, not a
 * real shift value). Note the read offset (0x530) exceeds the element
 * stride (0x42C) - genuinely reads past one element's own bounds into
 * the next, not a bug in this reading; retail's own compiled code does
 * the exact same thing.
 *
 * Landed via the indexed-load-store plateau's documented recipe for
 * OFFSET(0x530) >= STRIDE(0x42C): re-derive index' = index+1,
 * remainder = 0x530 % 0x42C = 0x104, cast the base pointer ONCE to a
 * genuine 0x42C-sized struct type with the field pinned at offset
 * 0x104, and index with `elements[index+1].field0x104` - real
 * struct-array subscript syntax, not raw-pointer-arithmetic-then-cast.
 * MWCC then algebraically folds the `+1`'s extra `*0x42C` back into the
 * final load's immediate offset (0x104+0x42C=0x530) while computing the
 * base address with the ORIGINAL index, exactly matching retail. An
 * earlier attempt at this same `[index+1]` shape (documented as tried
 * and rejected before this fix landed) used a plain array cast rather
 * than a real struct type sized exactly to the stride - the struct
 * padding is what makes MWCC recognize the member access as legitimate
 * and fold the constant. Batch-mined from g_actorEventOpcodeTable.
 */
typedef struct {
    u8 pad0[0x104];
    s32 field0x104;
    u8 pad1[0x42C - 0x104 - 4];
} OwnerArrayElement;

void OpCheckOwnerArrayElementFieldZero(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    OwnerArrayElement *elements = (OwnerArrayElement *) dest->ownerPtr;
    dest->result = (elements[stack[-1] + 1].field0x104 == 0) ? 1 : 0;
}

/**
 * @note Address: 0x80029E80
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards
 * dest->ownerPtr plus 3 argSlots values to fn_80134C74, storing its
 * return into dest->result - same "self plus N values" shape as the
 * MaybeForwardPtrThreeFloatsN family, but passing ownerPtr (not a
 * dereferenced global) as the leading arg.
 */
void OpForwardThreeValuesWithSelf(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    extern s32 fn_80134C74(s32 a, s32 b, s32 c, s32 d);

    dest->result = fn_80134C74((s32) dest->ownerPtr, stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x80029EC4
 * @note Size: 0x50
 * @note Match: 93.75%
 *
 * Entry 14 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `stack` is unused. Walks the bits of
 * `g_padStatus->held` (up to 12), OR-ing in `lbl_80167C78[i]` for every
 * set bit, and stores the combined result into `record->result`.
 *
 * NonMatching, improved to 11/0x50 bytes (was 13/0x50) - logic/
 * instruction sequence matches exactly, a register-rotation residual
 * versus retail (retail: r4=result, r5=i, r6=held, r7=table pointer;
 * this compile lands `i` correctly in r5 with locals declared in
 * `result, i, held` order, but result/held/table still land one
 * register off). Ran an exhaustive decomp-permuter search over all 36
 * combinations of {declaration order} x {loop-body statement order}
 * (PERM_LINESWAP, --stop-on-zero) - best score matched this same
 * source, no exact zero found. The remaining rotation isn't reachable
 * from either axis alone; not chased further.
 */
void OpGetMappedHeldButtonValue(ActorEventRecord *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 held = (s32) g_padStatus->held;

    while (held != 0 && i < 12) {
        if (held & 1) {
            result |= lbl_80167C78[i];
        }
        held >>= 1;
        i++;
    }

    record->result = result;
}

/**
 * @note Address: 0x80029F14
 * @note Size: 0x50
 * @note Match: 93.75%
 *
 * Entry 13 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to OpGetMappedHeldButtonValue above
 * (formerly fn_80029EC4) but walks `g_padStatus->trg` (newly-pressed
 * bits) instead of `->held`.
 *
 * NonMatching, improved to 11/0x50 (was 13/0x50) via the same
 * `result, i, held`-style declaration-order fix as
 * OpGetMappedHeldButtonValue above (there confirmed exhaustively via
 * decomp-permuter that no further reordering closes the remaining
 * register-rotation residual).
 */
void OpGetMappedPressedButtonValue(ActorEventRecord *record, void *stack) {
    s32 result = 0;
    s32 i = 0;
    s32 trg = (s32) g_padStatus->trg;

    while (trg != 0 && i < 12) {
        if (trg & 1) {
            result |= lbl_80167C78[i];
        }
        trg >>= 1;
        i++;
    }

    record->result = result;
}

/**
 * @note Address: 0x80029F64
 * @note Size: 0x24
 * @note Match: 100%
 *
 * True 100%. Reached only through g_actorEventOpcodeTable, 0-arg (no
 * `stack` use). If dest->flags2 (record's own +0x16 field, see
 * game/ActorEventRecord.h) has bit 0xC0 set, clears it and zeroes
 * dest->ownerPtr's own +0x4D4 field. Sibling of
 * OpForwardSetActorFlag0x40Field0x16 below (retail-contiguous,
 * immediately following it) - together they look like a paired
 * set/clear toggle on the same owner +0x4D4 state. Graduated out of the
 * sweep pile as one unit.
 */
void OpForwardClearActorFlag0xC0Field0x16(ActorEventRecord *dest, void *stack) {
    if (dest->flags2 & 0xC0) {
        dest->flags2 &= ~0xC0;
        *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 0;
    }
}

/**
 * @note Address: 0x80029F88
 * @note Size: 0x1C
 * @note Match: 100%
 *
 * Sibling of OpForwardClearActorFlag0xC0Field0x16 above
 * (retail-contiguous, immediately preceding it): unconditionally sets
 * bit 0x40 of dest->flags2 and stores 1 into dest->ownerPtr's own
 * +0x4D4 field - the same field the sibling clears/zeroes.
 */
void OpForwardSetActorFlag0x40Field0x16(ActorEventRecord *dest, void *stack) {
    dest->flags2 |= 0x40;
    *(s32 *) ((u8 *) dest->ownerPtr + 0x4D4) = 1;
}

/**
 * @note Address: 0x80029FA4
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Uses `dest` directly
 * (not `stack`): if dest->ownerPtr's own +0x4D8 field is non-NULL,
 * calls the already-named AdvanceHistoryRing (game/HistoryRingBuffer.c)
 * with it. Same owner struct as ActorEventRecord.h's documented
 * +0x4D4 field, a different offset on it.
 */
void OpForwardOwnerFieldConditionalCall1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *field = *(void **) ((u8 *) dest->ownerPtr + 0x4D8);
    if (field != NULL) {
        AdvanceHistoryRing(field);
    }
}
