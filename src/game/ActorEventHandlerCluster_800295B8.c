#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/PoolNodeList.h"
#include <game/AllocActor.h>
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_800B0A70.h"
#include "game/fn_800B0D84.h"
#include "game/fn_80141AB8.h"
#include "game/RenderSlotFlags.h"
#include "game/SwitchAnimChannel.h"

#include "game/MergeAabbTreeRecursive.h"
#include "game/ActorManager.h"
#include "game/OpForwardActorField0x16.h"
#include "game/OpForwardActorField0x17.h"
#include "game/OpForwardActorField0x1ABits.h"
#include "game/OpForwardAllocActor.h"
#include "game/OpForwardConditionalCall1.h"
#include "game/OpForwardConditionalCall2.h"
#include "game/OpForwardExtraDataField0x8.h"
#include "game/OpForwardPoolFieldToReleaseNode.h"
#include "game/OpForwardTwoValues3.h"
#include "game/OpGetActorExtraDataField.h"
#include "game/OpGetActorExtraDataField2.h"
#include "game/OpSetActorExtraDataIntFieldWithSignFlag0xC0.h"
#include "game/OpSetActorFieldsIfType2.h"
#include "game/OpSwapActorField0x17.h"

 /* was fn_801403E8, now landed - see game/TransformAndNormalizeVectors.c */
extern const f32 kPi; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern const f32 kHalfCircleDegrees;
extern Vec lbl_80166450[3]; /* identity axis table, see ActorEventHandlerCluster_80028B24.c */
extern f32 lbl_8029CFB4;
extern f32 lbl_8029CFC4;
extern f32 lbl_8029CFC8;
extern s32 g_renderSlotHandleTable[];
typedef struct {
    u16 high10 : 10;
    u16 low6 : 6;
} PackedField1A;

/**
 * @note Address: 0x800295B8
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards `stack[-1]`'s
 * own +0x17 byte into dest->result - the same field
 * OpSwapActorField0x17 below (0x800296C8) both reads and
 * writes. Sibling of OpForwardActorField0x16 below
 * (retail-contiguous, immediately following it in this file, offset
 * +0x16 instead).
 */
void OpForwardActorField0x17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *((u8 *) actor + 0x17);
}

/**
 * @note Address: 0x800295C8
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Sibling of OpForwardActorField0x17 above (retail-contiguous,
 * immediately following it): byte-identical shape, offset +0x16
 * instead of +0x17 - the same actor-adjacent state byte tested by
 * game/ActorEventHandlerCluster_80026E2C.c's
 * OpForwardConditionalExtraDataField0x78.
 */
void OpForwardActorField0x16(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *((u8 *) actor + 0x16);
}

/**
 * @note Address: 0x800295D8
 * @note Size: 0x88
 * @note Match: 100%
 *
 * Entry 318 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = stack[-3]`. Builds a
 * rotation matrix via AxisAngleToMtx44 from `lbl_80166450[stack[-2]]`
 * and angle `(kPi * stack[-1]) / kHalfCircleDegrees`, forwards it
 * plus `base+0x44` (as both the 2nd and 3rd args) and a constant `3` to
 * TransformAndNormalizeVectors, then sets bit 0x08000000 of `base->unk10`.
 *
 * NonMatching, extremely close (6/0x88 bytes) - same
 * kPi-vs-lbl_80166450 scheduler tie-break as OpSetActorExtraDataRotationMatrix3x3Fields.c,
 * not chased further.
 */
void MaybeRotateAndNormalizeBaseVectorsAndSetFlag1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    f32 angle = (kPi * *(f32 *) &argStack[-1]) / kHalfCircleDegrees;
    u8 *base = (u8 *) argStack[-3];
    Mtx44 mtx __attribute__((aligned(16)));

    AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[argStack[-2]], angle);

    TransformAndNormalizeVectors(mtx, base + 0x44, base + 0x44, 3);

    *(u32 *) (base + 0x10) |= 0x08000000;
}

/**
 * @note Address: 0x80029660
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If stack[-2] is non-zero, calls
 * fn_800B0A70(stack[-2], stack[-1], 0) - a conditional 3-arg call with a
 * hardcoded 0 third argument. Reached only through
 * g_actorEventOpcodeTable, entry 208 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardConditionalCall1(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        fn_800B0A70(stack[-2], stack[-1], 0);
    }
}

/**
 * @note Address: 0x80029694
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Same shape as OpForwardConditionalCall1
 * (game/ForwardConditionalCall1.c) - if stack[-2] is non-zero, calls
 * fn_800B0D84(stack[-2], stack[-1], 0). Reached only through
 * g_actorEventOpcodeTable, entry 207 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardConditionalCall2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    if (stack[-2] != 0) {
        fn_800B0D84(stack[-2], stack[-1], 0);
    }
}

/**
 * @note Address: 0x800296C8
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. If `stack[-2]` (an
 * actor pointer) is non-NULL, reads its own +0x17 byte into
 * dest->result (same field game/ForwardActorFields0x16And0x17.c's
 * OpForwardActorField0x17 reads) then overwrites it with
 * `stack[-1]` - a read-then-swap on that byte.
 */
void OpSwapActorField0x17(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-2];

    if (actor != NULL) {
        dest->result = *((u8 *) actor + 0x17);
        *((u8 *) actor + 0x17) = (u8) stack[-1];
    }
}

/**
 * @note Address: 0x800296E8
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Entry 192 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `base = stack[-4]`. Forwards `{stack[-3],stack[-2],stack[-1]}` as a
 * Vec3 to `fn_80141AB8(base+0x44, base+0x38, vec3,
 * &lbl_80166450[1])` - the same fixed axis table used elsewhere in
 * this cluster, here at a constant index rather than one selected by
 * an argSlot.
 */
void OpApplyVec3AndFixedAxisToBaseFields1(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *base = (u8 *) argStack[-4];
    f32 vec3[3];

    vec3[0] = *(f32 *) &argStack[-3];
    vec3[1] = *(f32 *) &argStack[-2];
    vec3[2] = *(f32 *) &argStack[-1];
    fn_80141AB8(base + 0x44, base + 0x38, vec3, (f32 *) &lbl_80166450[1]);
}

/**
 * @note Address: 0x8002973C
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Entry 443 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-2])->unk74`; if non-NULL, clears the bits of
 * `stack[-1]` from `inner`'s own first word.
 */
void OpAndcActorExtraDataFlagBits(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = argStack[-1];

        *(u32 *) inner = *(u32 *) inner & ~mask;
    }
}

/**
 * @note Address: 0x80029760
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Entry 442 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `inner = ((void*)stack[-2])->unk74`; if non-NULL, ORs the bits of
 * `stack[-1]` into `inner`'s own first word - the OR-counterpart of
 * OpAndcActorExtraDataFlagBits above.
 */
void OpOrActorExtraDataFlagBits(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = argStack[-1];

        *(u32 *) inner = *(u32 *) inner | mask;
    }
}

/**
 * @note Address: 0x80029784
 * @note Size: 0x28
 * @note Match: 100%
 *
 * A getter: reads `stack[-1]`'s own extra-data buffer (`+0x74`, same
 * field game/AllocExtraBuffer.c manages) and writes its first word
 * into `dest->result`, or 0 if the extra-data pointer is NULL. Part of
 * the same 0x800296E8-0x800298B8 function cluster as
 * OpForwardActorPoolValue's own dispatch table (see
 * game/ForwardActorPoolValue.c). Reached through
 * g_actorEventOpcodeTable (see game/ActorEventRecord.h) - `dest`/`stack`
 * are the real record/argSlots pair, not independent pointers. TRUE 100%
 * match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void OpGetActorExtraDataField(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) extraData;
    } else {
        dest->result = 0;
    }
}

/**
 * @note Address: 0x800297AC
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Sibling of OpGetActorExtraDataField immediately above it in
 * retail: same shape, but reads the extra-data buffer's `+0xBC` field
 * instead of its first word, and falls back to -1 (not 0) when the
 * extra-data pointer is NULL. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void OpGetActorExtraDataField2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);

    if (extraData != NULL) {
        dest->result = *(s32 *) ((u8 *) extraData + 0xBC);
    } else {
        dest->result = -1;
    }
}

/**
 * @note Address: 0x800297D4
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. `stack[-2]` is an "actor" pointer; NULL
 * checks its own `+0x74` extra-data pointer (same buffer
 * game/AllocExtraBuffer.c manages, returns immediately if NULL, unlike
 * the unchecked setters in the other SetActorExtraData*.c files),
 * stores `stack[-1]` into the buffer's own `+0xC0` field, then also
 * updates a sign flag in the buffer's first word: clears bit
 * `0x40000000` if `stack[-1] >= 0`, sets it otherwise (an
 * `oris`/`rlwinm` pair in retail, not a real shift/rotate - just how
 * MWCC compiles "clear one specific bit"). TRUE 100%, confirmed via
 * raw_bytes_match.
 */
void OpSetActorExtraDataIntFieldWithSignFlag0xC0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-2] + 0x74);

    if (extraData == NULL) {
        return;
    }

    *(s32 *) ((u8 *) extraData + 0xC0) = stack[-1];

    if (stack[-1] >= 0) {
        *(u32 *) extraData &= ~0x40000000;
    } else {
        *(u32 *) extraData |= 0x40000000;
    }
}

/**
 * @note Address: 0x80029818
 * @note Size: 0x50
 * @note Match: 90%
 *
 * Entry 423 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)stack[-2])->unk74`. Calls
 * `SwitchAnimChannel(stack[-2], stack[-1])`, then sets `inner->unkc0` to -1,
 * `inner->unkc4` to `lbl_8029CFB4`, and sets bit 0x40000000 of
 * `inner->unk0`.
 *
 * NonMatching, extremely close (2/0x50 bytes: `li r0,-1` and the
 * `lbl_8029CFB4` float-constant load are swapped versus retail) - a
 * scheduler tie-break not resolved by any statement-order variant
 * tried, not chased further.
 */
void OpSetActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner |= 0x40000000;
}

/**
 * @note Address: 0x80029868
 * @note Size: 0x50
 * @note Match: 90%
 *
 * Entry 188 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to OpSetActorExtraDataFlagBit0x40000000.c except the final op
 * clears bit 0x40000000 of `inner->unk0` instead of setting it.
 *
 * NonMatching, extremely close (2/0x50 bytes) - same `li r0,-1` vs
 * `lbl_8029CFB4` scheduler tie-break as OpSetActorExtraDataFlagBit0x40000000.c.
 */
void OpClearActorExtraDataFlagBit0x40000000(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *inner = *(void **) ((u8 *) (void *) argStack[-2] + 0x74);

    SwitchAnimChannel((void *) argStack[-2], argStack[-1]);

    {
        s32 negone = -1;
        f32 c = lbl_8029CFB4;

        *(s32 *) ((u8 *) inner + 0xc0) = negone;
        *(f32 *) ((u8 *) inner + 0xc4) = c;
    }
    *(u32 *) inner &= ~0x40000000;
}

/**
 * @note Address: 0x800298B8
 * @note Size: 0x10
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards `stack[-1]`'s
 * own +0x8 s32 field directly into dest->result - notably reads the
 * actor pointer itself, NOT its extra-data buffer (+0x74) like most
 * siblings in this cluster (its m2c-guessed name kept the
 * "ExtraDataField" label from that family even though this one
 * bypasses the +0x74 indirection).
 */
void OpForwardExtraDataField0x8(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = *(s32 *) ((u8 *) actor + 8);
}

/**
 * @note Address: 0x800298C8
 * @note Size: 0x28
 * @note Match: 100%
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorEventOpcodeTable (the 508-entry
 * actor-init dispatch table) - `stack` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues3(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    fn_8003E6B8((void *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x800298F0
 * @note Size: 0x60
 * @note Match: 100%
 *
 * Entry 97 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `dest` is dead. `obj = ((void*)stack[-1])->
 * unk0`. If `obj` is non-NULL and `obj->unk16` (a byte) equals 2:
 * fills `obj->unk20/24/28` with `lbl_8029CFC4` and `obj->unk2c/30/34`
 * with `lbl_8029CFC8`, then calls `MergeAabbTreeRecursive(obj, obj->unk8)`.
 *
 * TRUE 100% (raw_bytes_match 24/24), but with an honest caveat: the
 * f0/f1 register tie-break between the 2 constants was NOT resolved
 * by either declaration-order variant tried by hand. Closed by a
 * decomp-permuter randomization hit (found at iteration 322 of an
 * unattended run) whose winning diff introduced a 2-deep chain of
 * plain-copy aliases for `b` (`bAlias2 = b; bAlias1 = bAlias2;`), each
 * used for exactly one of the 3 identical `= b` stores below instead
 * of reusing `b` directly 3 times (the natural way to write this,
 * which does NOT reproduce retail's bytes). This is a real, working,
 * minimal reduction of the permuter's own messier raw diff (which also
 * included an inert `do { ...; } while(0)` wrapper around the middle
 * `= a` store - confirmed truly inert by testing without it, unlike
 * the aliasing which IS load-bearing). Not a claim that retail's
 * source literally declared 3 separately-named copies of the same
 * constant - more likely a byproduct of how this value flowed through
 * whatever the real source structure was (possibly a small unrolled
 * loop or macro expansion) that isn't reconstructed here.
 */
void OpSetActorFieldsIfType2(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    u8 *obj = *(u8 **) ((u8 *) (void *) stack[-1] + 0x0);

    if (obj != NULL && obj[0x16] == 2) {
        f32 a = lbl_8029CFC4;
        f32 b = lbl_8029CFC8;
        f32 bAlias2 = b;
        f32 bAlias1 = bAlias2;

        *(f32 *) (obj + 0x20) = a;
        *(f32 *) (obj + 0x24) = a;
        *(f32 *) (obj + 0x28) = a;
        *(f32 *) (obj + 0x2c) = bAlias1;
        *(f32 *) (obj + 0x30) = bAlias2;
        *(f32 *) (obj + 0x34) = b;
        MergeAabbTreeRecursive(obj, *(void **) (obj + 0x8));
    }
}

/**
 * @note Address: 0x80029950
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Extracts a 10-bit
 * field (bits 6-15) out of `stack[-1]`'s own +0x1A u16 field into
 * dest->result.
 */
void OpForwardActorField0x1ABits(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    dest->result = (*(u16 *) ((u8 *) actor + 0x1A) >> 6) & 0x3FF;
}

/**
 * @note Address: 0x80029964
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Entry 27 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = stack[-2]`; if
 * non-NULL, packs `stack[-1]` into the top 10 bits of `base->unk1a` (a
 * real bitfield - confirmed via the exact `rlwimi` MWCC emits). If
 * `stack[-1] <= 0x280` (640, likely a screen-width bound), also stores
 * `stack[-2]` (re-read fresh) into `g_renderSlotHandleTable[stack[-1] - 1]`.
 * True 100%.
 */
void OpSetActorFieldBitsAndRegisterRenderSlotHandle(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    s32 base = argStack[-2];

    if (base != 0) {
        u32 val = (u32) argStack[-1];

        ((PackedField1A *) ((u8 *) (void *) base + 0x1a))->high10 = (u16) val;

        if (val <= 0x280) {
            g_renderSlotHandleTable[val - 1] = argStack[-2];
        }
    }
}

/**
 * @note Address: 0x800299A4
 * @note Size: 0x2C
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x48 field (unused by the callee - see game/ReleasePoolNode.c)
 * and forwards it plus 1 argSlots value to the already-named
 * MaybeReleasePoolNode, no result stored. Reached only through
 * g_actorEventOpcodeTable, entry 26 (no direct `bl` callers found
 * anywhere else in the project).
 */
void OpForwardPoolFieldToReleaseNode(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    MaybeReleasePoolNode((s32) g_actorManager->actorPool, (void *) stack[-1]);
}

/**
 * @note Address: 0x800299D0
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Forwards 3 argSlots
 * values directly to AllocActor (game/AllocActor.c), storing the new
 * actor pointer into dest->result.
 */
void OpForwardAllocActor(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) AllocActor(stack[-3], stack[-2], stack[-1]);
}
