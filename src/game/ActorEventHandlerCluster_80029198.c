#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include <dolphin/mtx.h>
#include "game/PoolNodeList.h"
#include "game/AxisAngleToMtx44.h"
#include "game/RotateVectors.h"
#include "game/fn_80142CB4.h"
#include "game/fn_80143340.h"

extern const f32 kActorEventFloatZero; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */
typedef struct {
    s32 a, b;
} Pair8;
 /* was fn_8014048C, now landed - see game/RotateVectors.c */
extern const f32 kPi; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern const f32 kHalfCircleDegrees;
typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];
extern void *g_actorManager;

/**
 * @note Address: 0x80029198
 * @note Size: 0x24
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Writes 3 consecutive f32 fields
 * (`+0x18/+0x1C/+0x20`, likely a Vec3) into `list[-4]`'s own `+0x74`
 * extra-data buffer (same buffer game/AllocExtraBuffer.c manages, no
 * NULL check here) from `list[-3]/list[-2]/list[-1]`. TRUE 100%,
 * confirmed via raw_bytes_match.
 */
void OpSetActorExtraDataVec3Field0x18(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 4) + 0x74);

    *(f32 *) ((u8 *) extraData + 0x18) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x1C) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x20) = list[-1];
}

/**
 * @note Address: 0x800291BC
 * @note Size: 0x14
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Reads
 * `list[-1]`'s own extra-data buffer (+0x74) and forwards its first word
 * into dest->result, unconditionally (no NULL fallback, unlike the
 * sibling game/GetActorExtraDataField.c which is the same +0x0 read but
 * with a NULL check). Graduated out of the sweep pile.
 */
void MaybeForwardExtraDataField0x0(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) list[-1];
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    dest->result = *(s32 *) extraData;
}

/**
 * @note Address: 0x800291D0
 * @note Size: 0x24
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. Sibling of
 * game/SetActorExtraDataVec3Field0x18.c (same shape, u16 fields
 * instead of f32): writes `list[-3]/list[-2]/list[-1]` (truncated)
 * into `list[-4]`'s own `+0x74` extra-data buffer at
 * `+0x10/+0x12/+0x14`. TRUE 100%, confirmed via raw_bytes_match.
 */
void OpSetActorExtraDataShortTriple0x10(ActorEventRecord *dest, s32 *list) {
    void *extraData = *(void **) ((u8 *) ARG(s32, 4) + 0x74);

    *(u16 *) ((u8 *) extraData + 0x10) = (u16) list[-3];
    *(u16 *) ((u8 *) extraData + 0x12) = (u16) list[-2];
    *(u16 *) ((u8 *) extraData + 0x14) = (u16) list[-1];
}

/**
 * @note Address: 0x800291F4
 * @note Size: 0xB4
 *
 * Entry 36 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-6]`, `hdr =
 * base->unk0`, `inner = base->unk74`. If `hdr` is non-NULL: calls
 * `fn_80142CB4(inner+0x30, hdr+0x44)`, copies `inner+0x30..0x3c` to
 * `inner+0x60..0x6c`, forwards `{list[-4],list[-3],list[-2]}` as a Vec3
 * to `fn_80143340(inner+0x40, vec)`, then writes `list[-5]` into
 * `inner->unkc` and zeroes `inner->unk8`.
 *
 * NonMatching, extremely close (2 instructions / 8 bytes out of 0xB4):
 * the final 2 `stfs` stores land in the opposite ORDER from retail
 * (retail: `inner+0xc`=v5 first, then `inner+0x8`=zero; ours: zero
 * first, then v5) even though both loads (`lfs f1`=v5, `lfs f0`=zero)
 * already land in the same order/registers as retail. Investigated
 * with every declaration-order x store-order x named-local-vs-inline
 * combination (8 variants): swapping ONLY the store statement order
 * (keeping both values named) makes MWCC also reorder the two loads
 * to match, producing a WORSE 4-word diff, not a clean fix - so this
 * isn't a simple statement-order tie-break. Also ran decomp-permuter
 * for ~7900 iterations (2 bounded sessions, real GC/2.7 flags incl.
 * `-use_lmw_stmw on -lang=c`) without finding anything below the
 * current score. Not chased further.
 */
void MaybeSetActorExtraDataOrientationVectorFields(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *base = (void *) args[-6];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        f32 vec[3] __attribute__((aligned(16)));

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        vec[0] = *(f32 *) &args[-4];
        vec[1] = *(f32 *) &args[-3];
        vec[2] = *(f32 *) &args[-2];
        fn_80143340(inner + 0x40, vec);

        {
            f32 v5 = *(f32 *) &args[-5];
            f32 zero = kActorEventFloatZero;

            *(f32 *) (inner + 0x8) = zero;
            *(f32 *) (inner + 0xc) = v5;
        }
    }
}

/**
 * @note Address: 0x800292A8
 * @note Size: 0xE8
 *
 * Entry 35 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-4]`, `hdr =
 * base->unk0`, `inner = base->unk74`. If `hdr` is non-NULL: calls
 * `fn_80142CB4(inner+0x30, hdr+0x44)`, copies `inner+0x30/0x38` pairs
 * to `inner+0x60/0x68`, builds a rotation matrix via AxisAngleToMtx44
 * (axis table `lbl_80166450[list[-2]]`, angle `(kPi *
 * list[-1]) / kHalfCircleDegrees`), passes that matrix plus `hdr+0x44` and a
 * constant `3` into `RotateVectors` (writing a second Mtx44-sized
 * buffer), forwards that buffer to `fn_80142CB4(inner+0x40, buf)`, then
 * writes `list[-3]` into `inner->unkc` and zeroes `inner->unk8`.
 *
 * NonMatching: logic/field layout confirmed correct via disasm (every
 * instruction has a corresponding real-source counterpart - relocation
 * diffs only, no raw opcode divergence at the semantic level). Retail
 * recomputes `hdr+0x44` fresh for each of its 2 uses (2 separate
 * `addi`s, no shared register), while our compile hoists the
 * (textually identical) expression into one cached register across
 * the intervening calls - a real CSE difference this specific
 * source shape doesn't reproduce; not chased further.
 */
void MaybeRotateAndSetActorExtraDataOrientationFields(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *base = (void *) args[-4];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        Mtx44 buf2 __attribute__((aligned(16)));
        Mtx44 mtx __attribute__((aligned(16)));
        f32 angle;

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        angle = (kPi * *(f32 *) &args[-1]) / kHalfCircleDegrees;
        AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[args[-2]], angle);

        RotateVectors(mtx, buf2, (u8 *) hdr + 0x44, 3);
        fn_80142CB4(inner + 0x40, buf2);

        {
            f32 v3 = *(f32 *) &args[-3];
            f32 zero = kActorEventFloatZero;

            *(f32 *) (inner + 0x8) = zero;
            *(f32 *) (inner + 0xc) = v3;
        }
    }
}

/**
 * @note Address: 0x80029390
 * @note Size: 0x70
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-5]`'s own `+0x0` pointer ("source")
 * supplies a position: its own `+0x38/+0x3C/+0x40` fields are copied
 * both raw (as s32) and reinterpreted as floats into `list[-5]`'s own
 * `+0x74` extra-data buffer (same buffer game/AllocExtraBuffer.c
 * manages). `list[-3..-1]` (likely a Vec3) go to `+0x20/+0x24/+0x28`,
 * `list[-4]` to `+0xC`, and `+8` is reset to 0.0f. No-op if `source`
 * is NULL.
 */
void OpInitActorExtraDataPositionFields(ActorEventRecord *dest, s32 *list) {
    void *actor = (void *) ARG(s32, 5);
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
    *(f32 *) ((u8 *) extraData + 0x20) = list[-3];
    *(f32 *) ((u8 *) extraData + 0x24) = list[-2];
    *(f32 *) ((u8 *) extraData + 0x28) = list[-1];
    *(f32 *) ((u8 *) extraData + 0xC) = list[-4];
    *(f32 *) ((u8 *) extraData + 8) = zero;
}

/**
 * @note Address: 0x80029400
 * @note Size: 0x54
 *
 * Event-forwarder shape: `list[-2]` is the pool node (actor), `list[-1]`
 * is the new owner. If the node is already linked (its own first word
 * non-NULL), unlinks it first via MaybeUnlinkPoolNode, then relinks it
 * under the new owner via LinkPoolNode - same two-call pattern as
 * game/AllocActor.c's own re-link path. TRUE 100% match, confirmed via
 * ground-truth disasm (build/GKREB2/asm/auto_01_80029400_text.s).
 */
void OpRelinkActorPoolNode(void *owner, void *list) {
    void *node = ARG(void *, 2);

    if (*(void **) node != NULL) {
        MaybeUnlinkPoolNode(node);
    }
    LinkPoolNode(ARG(void *, 1), node);
}

/**
 * @note Address: 0x80029454
 * @note Size: 0x4C
 *
 * Entry 32 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `scale = g_actorManager->
 * unkc->unk160`; `inner = ((void*)list[-5])->unk74`. Stores `list[-4]`
 * verbatim into `inner->unk10`, `scale * list[-3]` into `inner->unk14`,
 * `list[-2]` verbatim into `inner->unk18`, `scale * list[-1]` into
 * `inner->unk1c` (scale re-read fresh both times), and zeroes
 * `inner->unk8`.
 *
 * NonMatching, close (11/0x4C bytes, register assignment only -
 * f0/f1/f2 rotate differently than retail for the same values/order):
 * a scheduling tie-break not resolved by the constant-load-position
 * variants tried, not chased further.
 */
void MaybeSetActorExtraDataScaledPositionFields0x10(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *renderState = *(u8 **) ((u8 *) g_actorManager + 0xc);
    u8 *inner = (u8 *) *(void **) ((u8 *) (void *) args[-5] + 0x74);

    {
        f32 zero = kActorEventFloatZero;

        *(s32 *) (inner + 0x10) = args[-4];
        *(f32 *) (inner + 0x14) = *(f32 *) (renderState + 0x160) * *(f32 *) &args[-3];
        *(s32 *) (inner + 0x18) = args[-2];
        *(f32 *) (inner + 0x1c) = *(f32 *) (renderState + 0x160) * *(f32 *) &args[-1];
        *(f32 *) (inner + 0x8) = zero;
    }
}
