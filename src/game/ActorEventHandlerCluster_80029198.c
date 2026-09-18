#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/PoolNodeList.h"
#include "game/BuildRotationMatrices.h"
#include "game/RotateVectors.h"
#include "game/fn_80142CB4.h"
#include "game/fn_80143340.h"
#include "game/ActorManager.h"
#include "game/OpForwardExtraDataField0x0.h"
#include "game/OpInitActorExtraDataPositionFields.h"
#include "game/OpRelinkActorPoolNode.h"
#include "game/OpSetActorExtraDataShortTriple0x10.h"
#include "game/OpSetActorExtraDataVec3Field0x18.h"

extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
typedef struct {
    s32 a, b;
} Pair8;
 /* was fn_8014048C, now landed - see game/RotateVectors.c */
extern const f32 kPi; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern const f32 kHalfCircleDegrees;
extern Vec lbl_80166450[3]; /* identity axis table, see ActorEventHandlerCluster_80028B24.c */

/**
 * @note Address: 0x80029198
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `dest` (K&R dead first param) is never touched. Writes 3
 * consecutive f32 fields (`+0x18/+0x1C/+0x20`, likely a Vec3) into
 * `stack[-4]`'s own `+0x74` extra-data buffer (same buffer
 * game/AllocExtraBuffer.c manages, no NULL check here) from
 * `stack[-3]/stack[-2]/stack[-1]` (reinterpreted as float bit patterns,
 * not numerically converted).
 */
void OpSetActorExtraDataVec3Field0x18(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-4] + 0x74);

    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x1C) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &stack[-1];
}

/**
 * @note Address: 0x800291BC
 * @note Size: 0x14
 * @note Match: 100%
 *
 * Reached only through g_actorEventOpcodeTable. Reads `stack[-1]`'s
 * own extra-data buffer (+0x74) and forwards its first word into
 * dest->result, unconditionally (no NULL fallback, unlike the sibling
 * game/GetActorExtraDataField.c which is the same +0x0 read but with
 * a NULL check).
 */
void OpForwardExtraDataField0x0(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *(s32 *) extraData;
}

/**
 * @note Address: 0x800291D0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `dest` (K&R dead first param) is never touched. Sibling of
 * game/SetActorExtraDataVec3Field0x18.c (same shape, u16 fields
 * instead of f32): writes `stack[-3]/stack[-2]/stack[-1]` (truncated)
 * into `stack[-4]`'s own `+0x74` extra-data buffer at
 * `+0x10/+0x12/+0x14`.
 */
void OpSetActorExtraDataShortTriple0x10(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *extraData = *(void **) ((u8 *) stack[-4] + 0x74);

    *(u16 *) ((u8 *) extraData + 0x10) = (u16) stack[-3];
    *(u16 *) ((u8 *) extraData + 0x12) = (u16) stack[-2];
    *(u16 *) ((u8 *) extraData + 0x14) = (u16) stack[-1];
}

/**
 * @note Address: 0x800291F4
 * @note Size: 0xB4
 * @note Match: 100%
 *
 * Entry 36 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = stack[-6]`, `hdr =
 * base->unk0`, `inner = base->unk74`. If `hdr` is non-NULL: calls
 * `fn_80142CB4(inner+0x30, hdr+0x44)`, copies `inner+0x30..0x3c` to
 * `inner+0x60..0x6c`, forwards `{stack[-4],stack[-3],stack[-2]}` as a Vec3
 * to `fn_80143340(inner+0x40, vec)`, then writes `stack[-5]` into
 * `inner->unkc` and zeroes `inner->unk8`.
 *
 * TRUE 100%. Previously an 8/0xB4-byte residual (the final 2 `stfs`
 * stores landing in the opposite order from retail even though both
 * loads already matched). A plain statement-order swap doesn't fix it
 * (MWCC also reorders the 2 loads to match, producing a worse 4-word
 * diff instead). Closed via decomp-permuter: reordering the stores
 * (`inner+0xc`=v5 first, then `inner+0x8`=zero) *and* inlining the
 * zero constant directly at its store instead of routing it through a
 * named local. Confirmed raw_bytes_match-identical to retail.
 */
void OpSetActorExtraDataOrientationVectorFields(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-6];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        f32 vec[3] __attribute__((aligned(16)));

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        vec[0] = *(f32 *) &argStack[-4];
        vec[1] = *(f32 *) &argStack[-3];
        vec[2] = *(f32 *) &argStack[-2];
        fn_80143340(inner + 0x40, vec);

        {
            f32 v5 = *(f32 *) &argStack[-5];

            *(f32 *) (inner + 0xc) = v5;
            *(f32 *) (inner + 0x8) = kActorEventFloatZero;
        }
    }
}

/**
 * @note Address: 0x800292A8
 * @note Size: 0xE8
 * @note Match: 100%
 *
 * Entry 35 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `base = stack[-4]`, `hdr = base->unk0`, `inner = base->unk74`. If
 * `hdr` is non-NULL: calls `fn_80142CB4(inner+0x30, hdr+0x44)`, copies
 * `inner+0x30/0x38` pairs to `inner+0x60/0x68`, builds a rotation matrix
 * via AxisAngleToMtx44 (axis table `lbl_80166450[stack[-2]]`, angle
 * `(kPi * stack[-1]) / kHalfCircleDegrees`), passes that matrix plus
 * `hdr+0x44` and a constant `3` into `RotateVectors` (writing a 3-Vec3
 * buffer - `RotateVectors`' own `count` contract, not a full Mtx44),
 * forwards that buffer to `fn_80142CB4(inner+0x40, buf)`, then writes
 * `stack[-3]` into `inner->unkc` and zeroes `inner->unk8`.
 */
void OpRotateAndSetActorExtraDataOrientationFields(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    void *base = (void *) argStack[-4];
    u8 *hdr = *(u8 **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        Vec buf2[3] __attribute__((aligned(16)));
        Mtx44 mtx __attribute__((aligned(16)));
        f32 angle;

        fn_80142CB4(inner + 0x30, hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        angle = (kPi * *(f32 *) &argStack[-1]) / kHalfCircleDegrees;
        AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[argStack[-2]], angle);

        RotateVectors(mtx, buf2, hdr + 0x44, 3);
        fn_80142CB4(inner + 0x40, buf2);

        {
            f32 v3 = *(f32 *) &argStack[-3];

            *(f32 *) (inner + 0xc) = v3;
            *(f32 *) (inner + 0x8) = kActorEventFloatZero;
        }
    }
}

/**
 * @note Address: 0x80029390
 * @note Size: 0x70
 * @note Match: 87.5% (25/0x70 bytes, register-allocation tie-break;
 * logic/size confirmed correct)
 *
 * Batch-mined from g_actorEventOpcodeTable. `dest` (K&R dead first
 * param) is never touched. `stack[-5]`'s own `+0x0` pointer ("source")
 * supplies a position: its own `+0x38/+0x3C/+0x40` fields are copied
 * both raw (as s32) and reinterpreted as floats into `stack[-5]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages). `stack[-3..-1]` (likely a Vec3) go to `+0x20/+0x24/+0x28`,
 * `stack[-4]` to `+0xC`, and `+8` is reset to 0.0f. No-op if `source`
 * is NULL.
 *
 * FIXED: `stack[-3..-1]`/`stack[-4]` were being numerically converted
 * (int-to-float) into their f32 destinations instead of reinterpreted
 * as raw bit patterns (same "argSlots are raw words, reinterpret don't
 * convert" idiom as this file's other handlers) - this bloated the
 * function to 208 real bytes (vs retail's real 112) via 4 redundant
 * int-to-float magic-constant sequences. Switching to `*(f32*)&stack[-N]`
 * reinterpret casts restored the correct 112-byte size. Residual 25-byte
 * gap is a register-allocation tie-break (`extraData` in r3 here vs
 * retail's r6) plus a load-scheduling difference (retail hoists the
 * `kActorEventFloatZero` load very early, right after `actor`; also
 * loads source+0x38 before +0x3C where ours does the reverse) -
 * declaration-order changes tried, no effect; not chased further.
 */
void OpInitActorExtraDataPositionFields(ActorEventRecord *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    void *actor = (void *) stack[-5];
    void *source = *(void **) actor;
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    f32 zero = kActorEventFloatZero;
    s32 rawX;
    s32 rawY;

    if (source == NULL) {
        return;
    }

    rawX = *(s32 *) ((u8 *) source + 0x38);
    rawY = *(s32 *) ((u8 *) source + 0x3C);
    *(s32 *) ((u8 *) extraData + 0x50) = rawX;
    *(s32 *) ((u8 *) extraData + 0x54) = rawY;
    *(s32 *) ((u8 *) extraData + 0x58) = *(s32 *) ((u8 *) source + 0x40);
    *(f32 *) ((u8 *) extraData + 0x10) = *(f32 *) ((u8 *) source + 0x38);
    *(f32 *) ((u8 *) extraData + 0x14) = *(f32 *) ((u8 *) source + 0x3C);
    *(f32 *) ((u8 *) extraData + 0x18) = *(f32 *) ((u8 *) source + 0x40);
    *(f32 *) ((u8 *) extraData + 0x20) = *(f32 *) &stack[-3];
    *(f32 *) ((u8 *) extraData + 0x24) = *(f32 *) &stack[-2];
    *(f32 *) ((u8 *) extraData + 0x28) = *(f32 *) &stack[-1];
    *(f32 *) ((u8 *) extraData + 0xC) = *(f32 *) &stack[-4];
    *(f32 *) ((u8 *) extraData + 8) = zero;
}

/**
 * @note Address: 0x80029400
 * @note Size: 0x54
 * @note Match: 100%
 *
 * Event-forwarder shape: `stack[-2]` is the pool node (actor), `stack[-1]`
 * is the new owner. If the node is already linked (its own first word
 * non-NULL), unlinks it first via UnlinkPoolNode, then relinks it
 * under the new owner via LinkPoolNode - same two-call pattern as
 * game/AllocActor.c's own re-link path. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_80029400_text.s).
 */
void OpRelinkActorPoolNode(ActorEventRecord *owner, void *stack) {
    void *node = ((void **) stack)[-2];

    if (*(void **) node != NULL) {
        UnlinkPoolNode(node);
    }
    LinkPoolNode(((void **) stack)[-1], node);
}

/**
 * @note Address: 0x80029454
 * @note Size: 0x4C
 * @note Match: 100%
 *
 * Entry 32 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` is dead.
 * `scale = g_actorManager->unkc->unk160`; `inner =
 * ((void*)stack[-5])->unk74`. Stores `stack[-4]` verbatim into
 * `inner->unk10`, `scale * stack[-3]` into `inner->unk14`, `stack[-2]`
 * verbatim into `inner->unk18`, `scale * stack[-1]` into `inner->unk1c`
 * (scale re-read fresh both times), and zeroes `inner->unk8`.
 */
void OpSetActorExtraDataScaledPositionFields0x10(ActorEventRecord *record, void *stack) {
    s32 *argStack = (s32 *) stack;
    u8 *renderState = (u8 *) g_actorManager->primaryWidget;
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) argStack[-5] + 0x74);

    *(s32 *) (inner + 0x10) = argStack[-4];
    *(f32 *) (inner + 0x14) = *(f32 *) (renderState + 0x160) * *(f32 *) &argStack[-3];
    *(s32 *) (inner + 0x18) = argStack[-2];
    *(f32 *) (inner + 0x1c) = *(f32 *) (renderState + 0x160) * *(f32 *) &argStack[-1];
    *(f32 *) (inner + 0x8) = kActorEventFloatZero;
}
