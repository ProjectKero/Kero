#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/MTRandom.h"
#include "game/fn_800BB0F4.h"

/* fn_800BA7E8's real, objdiff-confirmed signature is (void *arg0, u32
 * arg1, s32 arg2) (game/sweep/sweep_800BA7E8.c) and its body genuinely
 * reads/stores arg1 and arg2 - unlike this project's many "harmless
 * dead extra arg" precedents, this is the OPPOSITE, dangerous direction
 * (callee reads more than this 1-arg call site supplies). fn_801352A8
 * below is itself NOT byte-matched yet (17/28 words) - this missing
 * arg1/arg2 is a real candidate for (part of) that gap, flagged here
 * for a future pass rather than guessed at. Kept local (1-arg) to match
 * this file's own current call site without regressing its build. */
extern void fn_800BA7E8(void *a);


/**
 * @note Address: 0x80135220
 * @note Size: 0x30
 *
 * True 100%. Byte-for-byte identical shape to
 * game/ClearBitFlagInRecordArray1.c, but SETS (retail uses `or`, not
 * `andc`) bit `list[-1] & 7` of byte `list[-1] >> 3` in
 * dest->bitFieldArray instead of clearing it. Needed the old byte
 * value named as its own local (`old`) rather than inlined directly
 * into the `|` expression to get retail's register allocation - a
 * pure register-tie between the OR and ANDC forms, Clear's `~`
 * expression didn't need this but Set's plain `|` did.
 */
void MaybeSetBitFlagInRecordArray1(ActorEventRecord *dest, s32 *list) {
    u8 *bits = (u8 *) dest->bitFieldArray;
    s32 idx = list[-1];
    u8 old = bits[idx >> 3];
    u8 set = old | (1 << (idx & 7));

    bits[idx >> 3] = set;
    dest->result = set;
}

/**
 * @note Address: 0x80135250
 * @note Size: 0x28
 *
 * True 100%. Tests bit `list[-1] & 7` of byte `list[-1] >> 3` in
 * record->bitFieldArray, storing the raw masked byte (0 or the tested
 * bit's value) into record->result. Read-only - unlike
 * game/OpClearBitFlagInRecordArray1.c's OpClearBitFlagInRecordArray1,
 * this sibling never writes back to bitFieldArray.
 */
void fn_80135250(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *bits = (u8 *) record->bitFieldArray;
    s32 idx = args[-1];

    record->result = bits[idx >> 3] & (1 << (idx & 7));
}

/**
 * @note Address: 0x80135278
 * @note Size: 0x30
 *
 * Event-forwarder: same "dest+0x10" result-buffer convention as the
 * MaybeForwardValueToDestField0x10_N cluster, storing MTRandomSmall()'s
 * return directly into dest->result. Reached only through
 * g_actorInitValueHandlers. True 100%. Graduated out of the sweep pile.
 */
void MaybeForwardRandomToDestField0x10(ActorEventRecord *dest) {
    dest->result = MTRandomSmall();
}

/**
 * @note Address: 0x801352A8
 * @note Size: 0xEC
 *
 * Lazily allocates/registers something on record->ownerPtr (owner):
 * if owner's own +0x4D8 field is 0, looks up a 4x-u16 entry at
 * owner+0x4EC+owner's own u16 +0x52C * 8, forwards its 4 fields to
 * fn_800BB0F4, and stores the result at owner+0x4D8; if that result is
 * non-zero and owner's own function pointer at +0x4E8 is non-NULL,
 * calls it with the new value. Owner's own +0x4D4 is then always set
 * to 1. Finally, if owner+0x4D8 is non-zero: sets record->flags1's
 * 0x10 bit and record->flags2's 0xC0 bits, sets that object's own
 * +0x20 field's 0x8000 bit, resolves owner's own relative-offset table
 * (owner+8 base, indexed by list[-1] - same math as the already-named
 * ResolveRelOffsetEntry, but NOT calling it since it's inlined here in
 * retail's own compile, presumably because both were originally in the
 * same translation unit and hence get to skip the +4 that every
 * cross-TU caller of ResolveRelOffsetEntry itself applies), and
 * forwards the resolved pointer to fn_800BA7E8.
 *
 * NOT byte-matched (17 words, down from 28 - fixed the u32 vs s32
 * `!= 0` compare polarity (cmplwi vs cmpwi) and re-reading
 * record->ownerPtr fresh in the 2nd block instead of reusing the
 * cached `owner`, both real bugs): retail additionally caches the 2nd
 * block's `*slot` read into one register reused for both the `!=0`
 * test and the final +0x20 write, while this compile's -O4 allocator
 * puts the test in r0 and re-reads for the write - a register-
 * allocation residual, same class as game/ActorEventHandlerCluster_8002D488.c.
 */
void fn_801352A8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *owner = (u8 *) record->ownerPtr;
    u32 *slot = (u32 *) (owner + 0x4D8);

    if (*slot == 0) {
        u16 idx = *(u16 *) (owner + 0x52C);
        u16 *entry = (u16 *) (owner + 0x4EC + idx * 8);
        u32 result = (u32) fn_800BB0F4(entry[0], entry[1], entry[2], entry[3]);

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
        u8 *owner2 = (u8 *) record->ownerPtr;
        u8 *table = *(u8 **) (owner2 + 8);
        void *resolved = table + *(s32 *) (table + args[-1] * 4);

        record->flags1 |= 0x10;
        record->flags2 |= 0xC0;
        *(u16 *) ((u8 *) *slot + 0x20) |= 0x8000;
        fn_800BA7E8(resolved);
    }
}
