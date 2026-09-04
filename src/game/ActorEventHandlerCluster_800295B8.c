#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/PoolNodeList.h"
#include <game/AllocActor.h>
#include "game/AxisAngleToMtx44.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_800B0A70.h"
#include "game/fn_800B0D84.h"
#include "game/fn_80141AB8.h"
#include "game/fn_8012C2B0.h"

/* fn_800B21B4's real signature is (void *a, void *b) - this file's own
 * 2nd param is s32 (a permuter-found, load-bearing aliasing shape per
 * this file's own comment below); kept local rather than the shared
 * header since matching its real type changes this already-matched
 * function's generated code. */
extern void fn_800B21B4(void *a, s32 b);

 /* was fn_801403E8, now landed - see game/TransformAndNormalizeVectors.c */
extern f32 lbl_8029CFAC; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern f32 lbl_8029CFB0;
typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];
extern f32 lbl_8029CFB4;
extern void fn_8003E6B8(s32 a, s32 b);
extern f32 lbl_8029CFC4;
extern f32 lbl_8029CFC8;
extern s32 lbl_80262AD8[];
typedef struct {
    u16 high10 : 10;
    u16 low6 : 6;
} PackedField1A;
extern void *g_actorManager;

/**
 * @note Address: 0x800295B8
 * @note Size: 0x10
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * `list[-1]`'s own +0x17 byte into dest->result - the same field
 * game/sweep's MaybeForwardSwapActorField0x17 (0x800296C8) both reads and
 * writes. Sibling of MaybeForwardActorField0x16 below (retail-contiguous,
 * immediately following it in this file, offset +0x16 instead).
 * Graduated out of the sweep pile as one unit.
 */
void MaybeForwardActorField0x17(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *((u8 *) actor + 0x17);
}

/**
 * @note Address: 0x800295C8
 * @note Size: 0x10
 *
 * Sibling of MaybeForwardActorField0x17 above (retail-contiguous,
 * immediately following it): byte-identical shape, offset +0x16 instead
 * of +0x17 - the same actor-adjacent state byte tested by
 * game/ActorEventHandlerCluster_80026E2C.c's MaybeForwardConditionalExtraDataField0x78. True 100%.
 */
void MaybeForwardActorField0x16(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *((u8 *) actor + 0x16);
}

/**
 * @note Address: 0x800295D8
 * @note Size: 0x88
 *
 * Entry 318 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-3]`. Builds a
 * rotation matrix via AxisAngleToMtx44 from `lbl_80166450[list[-2]]`
 * and angle `(lbl_8029CFAC * list[-1]) / lbl_8029CFB0`, forwards it
 * plus `base+0x44` (as both the 2nd and 3rd args) and a constant `3` to
 * TransformAndNormalizeVectors, then sets bit 0x08000000 of `base->unk10`.
 *
 * NonMatching, extremely close (6/0x88 bytes) - same
 * lbl_8029CFAC-vs-lbl_80166450 scheduler tie-break as fn_80028EE0.c,
 * not chased further.
 */
void fn_800295D8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    f32 angle = (lbl_8029CFAC * *(f32 *) &args[-1]) / lbl_8029CFB0;
    u8 *base = (u8 *) args[-3];
    Mtx44 mtx __attribute__((aligned(16)));

    AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[args[-2]], angle);

    TransformAndNormalizeVectors(mtx, base + 0x44, base + 0x44, 3);

    *(u32 *) (base + 0x10) |= 0x08000000;
}

/**
 * @note Address: 0x80029660
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If list[-2] is non-zero, calls
 * fn_800B0A70(list[-2], list[-1], 0) - a conditional 3-arg call with a
 * hardcoded 0 third argument.
 */
void MaybeForwardConditionalCall1(ActorEventRecord *dest, s32 *list) {
    if (list[-2] != 0) {
        fn_800B0A70(list[-2], list[-1], 0);
    }
}

/**
 * @note Address: 0x80029694
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Same shape as MaybeForwardConditionalCall1
 * (game/ForwardConditionalCall1.c) - if list[-2] is non-zero, calls
 * fn_800B0D84(list[-2], list[-1], 0).
 */
void MaybeForwardConditionalCall2(ActorEventRecord *dest, s32 *list) {
    if (list[-2] != 0) {
        fn_800B0D84(list[-2], list[-1], 0);
    }
}

/**
 * @note Address: 0x800296C8
 * @note Size: 0x20
 *
 * True 100%. Reached only through g_actorInitValueHandlers. If
 * `list[-2]` (an actor pointer) is non-NULL, reads its own +0x17 byte
 * into dest->result (same field game/ForwardActorFields0x16And0x17.c's
 * MaybeForwardActorField0x17 reads) then overwrites it with `list[-1]` -
 * a read-then-swap on that byte. Graduated out of the sweep pile.
 */
void MaybeForwardSwapActorField0x17(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-2];

    if (actor != NULL) {
        dest->result = *((u8 *) actor + 0x17);
        *((u8 *) actor + 0x17) = (u8) list[-1];
    }
}

/**
 * @note Address: 0x800296E8
 * @note Size: 0x54
 *
 * Entry 192 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-4]`. Forwards
 * `{list[-3],list[-2],list[-1]}` as a Vec3 to `fn_80141AB8(base+0x44,
 * base+0x38, vec3, &lbl_80166450[1])` - the same fixed axis table used
 * elsewhere in this cluster, here at a constant index rather than one
 * selected by an argSlot. True 100%.
 */
void fn_800296E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *base = (u8 *) args[-4];
    f32 vec3[3];

    vec3[0] = *(f32 *) &args[-3];
    vec3[1] = *(f32 *) &args[-2];
    vec3[2] = *(f32 *) &args[-1];
    fn_80141AB8(base + 0x44, base + 0x38, vec3, (f32 *) &lbl_80166450[1]);
}

/**
 * @note Address: 0x8002973C
 * @note Size: 0x24
 *
 * Entry 443 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-2])->
 * unk74`; if non-NULL, clears the bits of `list[-1]` from `inner`'s own
 * first word. True 100%.
 */
void fn_8002973C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = args[-1];

        *(u32 *) inner = *(u32 *) inner & ~mask;
    }
}

/**
 * @note Address: 0x80029760
 * @note Size: 0x24
 *
 * Entry 442 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-2])->
 * unk74`; if non-NULL, ORs the bits of `list[-1]` into `inner`'s own
 * first word - the OR-counterpart of fn_8002973C.c's ANDC. True 100%.
 */
void fn_80029760(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = args[-1];

        *(u32 *) inner = *(u32 *) inner | mask;
    }
}

/**
 * @note Address: 0x80029784
 * @note Size: 0x28
 *
 * A getter: reads `list[-1]`'s own extra-data buffer (`+0x74`, same
 * field game/AllocExtraBuffer.c manages) and writes its first word
 * into `dest->result`, or 0 if the extra-data pointer is NULL. Part of
 * the same 0x800296E8-0x800298B8 function cluster as
 * MaybeForwardActorPoolValue's own dispatch table (see
 * game/ForwardActorPoolValue.c). Reached through
 * g_actorInitValueHandlers (see game/ActorEventRecord.h) - `dest`/`list`
 * are the real record/argSlots pair, not independent pointers. TRUE 100%
 * match, confirmed via ground-truth disasm
 * (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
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
 *
 * Sibling of MaybeGetActorExtraDataField immediately above it in
 * retail: same shape, but reads the extra-data buffer's `+0xBC` field
 * instead of its first word, and falls back to -1 (not 0) when the
 * extra-data pointer is NULL. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_800296E8_text.s).
 */
void MaybeGetActorExtraDataField2(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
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
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-2]` is an "actor" pointer; NULL
 * checks its own `+0x74` extra-data pointer (same buffer
 * game/AllocExtraBuffer.c manages, returns immediately if NULL, unlike
 * the unchecked setters in the other SetActorExtraData*.c files),
 * stores `list[-1]` into the buffer's own `+0xC0` field, then also
 * updates a sign flag in the buffer's first word: clears bit
 * `0x40000000` if `list[-1] >= 0`, sets it otherwise (an
 * `oris`/`rlwinm` pair in retail, not a real shift/rotate - just how
 * MWCC compiles "clear one specific bit"). TRUE 100%, confirmed via
 * raw_bytes_match.
 */
void OpSetActorExtraDataIntFieldWithSignFlag0xC0(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 2) + 0x74);

    if (extraData == NULL) {
        return;
    }

    *(s32 *) ((u8 *) extraData + 0xC0) = list[-1];

    if (ARG(s32, 1) >= 0) {
        *(u32 *) extraData &= ~0x40000000;
    } else {
        *(u32 *) extraData |= 0x40000000;
    }
}

/**
 * @note Address: 0x80029818
 * @note Size: 0x50
 *
 * Entry 423 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `inner = ((void*)list[-2])->unk74`. Calls
 * `fn_8012C2B0(list[-2], list[-1])`, then sets `inner->unkc0` to -1,
 * `inner->unkc4` to `lbl_8029CFB4`, and sets bit 0x40000000 of
 * `inner->unk0`.
 *
 * NonMatching, extremely close (2/0x50 bytes: `li r0,-1` and the
 * `lbl_8029CFB4` float-constant load are swapped versus retail) - a
 * scheduler tie-break not resolved by any statement-order variant
 * tried, not chased further.
 */
void fn_80029818(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    fn_8012C2B0((void *) args[-2], args[-1]);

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
 *
 * Entry 188 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. Identical to fn_80029818.c except the final op
 * clears bit 0x40000000 of `inner->unk0` instead of setting it.
 *
 * NonMatching, extremely close (2/0x50 bytes) - same `li r0,-1` vs
 * `lbl_8029CFB4` scheduler tie-break as fn_80029818.c.
 */
void fn_80029868(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    fn_8012C2B0((void *) args[-2], args[-1]);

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
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * `list[-1]`'s own +0x8 s32 field directly into dest->result - notably
 * reads the actor pointer itself, NOT its extra-data buffer (+0x74) like
 * most siblings in this cluster (its m2c-guessed name kept the
 * "ExtraDataField" label from that family even though this one bypasses
 * the +0x74 indirection). Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x8(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = *(s32 *) ((u8 *) actor + 8);
}

/**
 * @note Address: 0x800298C8
 * @note Size: 0x28
 *
 * Part of a large batch-mined cluster (37 instances found this pass)
 * sharing an identical shape: forwards 2 argSlots values to a 2-arg
 * target. Reached only through g_actorInitValueHandlers (the 508-entry
 * actor-init dispatch table) - `list` is confirmed (via fn_80134E70's
 * own disasm, see game/ActorEventRecord.h) to be a pointer into the
 * dispatching ActorEventRecord's own argSlots[] array, not an
 * independent pointer. Target function not independently landed/verified.
 */
void OpForwardTwoValues3(ActorEventRecord *dest, s32 *list) {
    fn_8003E6B8(ARG(s32, 2), ARG(s32, 1));
}

/**
 * @note Address: 0x800298F0
 * @note Size: 0x60
 *
 * Entry 97 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `dest` is dead. `obj = ((void*)ARG(s32,1))->
 * unk0`. If `obj` is non-NULL and `obj->unk16` (a byte) equals 2:
 * fills `obj->unk20/24/28` with `lbl_8029CFC4` and `obj->unk2c/30/34`
 * with `lbl_8029CFC8`, then calls `fn_800B21B4(obj, obj->unk8)`.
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
void OpSetActorFieldsIfType2(ActorEventRecord *dest, s32 *list) {
    u8 *obj = *(u8 **) ((u8 *) (void *) ARG(s32, 1) + 0x0);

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
        fn_800B21B4(obj, *(s32 *) (obj + 0x8));
    }
}

/**
 * @note Address: 0x80029950
 * @note Size: 0x14
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Extracts a
 * 10-bit field (bits 6-15) out of `list[-1]`'s own +0x1A u16 field into
 * dest->result. Graduated out of the sweep pile - real meaning of the
 * 10-bit sub-field unconfirmed.
 */
void MaybeForwardActorField0x1ABits(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    dest->result = (*(u16 *) ((u8 *) actor + 0x1A) >> 6) & 0x3FF;
}

/**
 * @note Address: 0x80029964
 * @note Size: 0x40
 *
 * Entry 27 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-2]`; if
 * non-NULL, packs `list[-1]` into the top 10 bits of `base->unk1a` (a
 * real bitfield - confirmed via the exact `rlwimi` MWCC emits). If
 * `list[-1] <= 0x280` (640, likely a screen-width bound), also stores
 * `list[-2]` (re-read fresh) into `lbl_80262AD8[list[-1] - 1]`.
 * True 100%.
 */
void fn_80029964(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 base = args[-2];

    if (base != 0) {
        u32 val = (u32) args[-1];

        ((PackedField1A *) ((u8 *) (void *) base + 0x1a))->high10 = (u16) val;

        if (val <= 0x280) {
            lbl_80262AD8[val - 1] = args[-2];
        }
    }
}

/**
 * @note Address: 0x800299A4
 * @note Size: 0x2C
 *
 * Real logic confirmed via ground-truth disasm. Reads g_actorManager's
 * own +0x48 field (unused by the callee - see game/ReleasePoolNode.c)
 * and forwards it plus 1 argSlots value to the already-named
 * MaybeReleasePoolNode, no result stored.
 */
void MaybeForwardPoolFieldToReleaseNode(ActorEventRecord *dest, s32 *list) {
    MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), (void *) list[-1]);
}

/**
 * @note Address: 0x800299D0
 * @note Size: 0x40
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards 3
 * argSlots values directly to the already-named AllocActor (see
 * game/AllocActor.c), storing the new actor pointer into dest->result.
 * Graduated out of the sweep pile.
 */
void MaybeForwardAllocActor(ActorEventRecord *dest, s32 *list) {
    dest->result = (s32) AllocActor(list[-3], list[-2], list[-1]);
}
