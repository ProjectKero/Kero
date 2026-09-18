#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/sweep_80060BAC.h"

extern const f32 kGapEpsilon;
extern const f32 kMinGapValue;
extern u8 lbl_80263C74[0xDC];

/**
 * @note Address: 0x80060B64
 * @note Size: 0x30
 * @note Match: 100%
 *
 * Initializes `a->0x74`'s own +0x2c/+0x2e u16 fields to `c`/`d` and
 * +0x34 to `x`. Computes +0x30 as `y`, unless `y - x` is below a
 * threshold (kGapEpsilon), in which case +0x30 becomes
 * `kMinGapValue + x` instead - a minimum-gap clamp between the two
 * float values. Real struct/field names unconfirmed; sole confirmed
 * caller OpForwardThreeValuesTwoFloats1 (game/ActorEventHandlerCluster_8002DC24.c, was fn_8002E054).
 *
 * TRUE 100% (raw_bytes_match 12/12), but with an honest caveat: the
 * f0/f3 register tie-break between `gap`/`threshold` was NOT closed by
 * any declaration/statement-order variant (many tried, all reproduced
 * the same swap). It was closed by a decomp-permuter randomization hit
 * (found at iteration ~1800 of an unattended run, after an earlier
 * ~2000-iteration/60s attempt found nothing - don't trust a short
 * permuter run as proof of a genuine dead end) whose winning diff
 * included a semantically-empty `if ((!x) && (!x) && (!x)) { }` guard
 * with no body and no side effect. That branch is kept below because
 * removing it regresses the match. This is NOT a claim that retail's
 * source literally contained this exact triple-redundant condition -
 * plausible real explanations for something that touches `x` without
 * changing behavior include a stripped debug/assert macro (e.g. a
 * `NULL_CHECK`/range-assert that no-ops in a release build) or a
 * parameter-unused-warning suppression idiom, either of which would
 * produce exactly this kind of "touches the value, does nothing"
 * codegen footprint. Kept as the closest known-working stand-in;
 * treat this file's byte-exact match as accurate for section bytes,
 * not as a verified claim about retail's real source text.
 */
void SetSubFieldsAndClampGap(void *a, u16 c, u16 d, f32 x, f32 y) {
    u8 *sub = *(u8 **) ((u8 *) a + 0x74);
    f32 threshold = kGapEpsilon;
    f32 gap = y - x;
    f32 *xDest = (f32 *) (sub + 0x34);

    *(u16 *) (sub + 0x2c) = c;
    *(u16 *) (sub + 0x2e) = d;
    *xDest = x;
    if ((!x) && (!x) && (!x)) {
    }
    if (gap < threshold) {
        y = kMinGapValue + x;
    }
    *(f32 *) (sub + 0x30) = y;
}

/**
 * @note Address: 0x80060B94
 * @note Size: 0x18
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm; struct/field name
 * unconfirmed - lbl_80263C74 is treated as an opaque byte blob elsewhere
 * (game/DolphinRuntimeState.c). Stores a 3-float vector into it at
 * offset 0xCC. Only known caller (OpForwardThreeFloats1) reads its 3 floats from
 * 0xC bytes before another pointer, consistent with caching the tail
 * Vec3 of some other struct. Address-contiguous with
 * SetSubFieldsAndClampGap above, fused into this file.
 */
void MaybeSetVec3State0xCC(f32 x, f32 y, f32 z) {
    *(f32 *) (lbl_80263C74 + 0xCC) = x;
    *(f32 *) (lbl_80263C74 + 0xD0) = y;
    *(f32 *) (lbl_80263C74 + 0xD4) = z;
}

/**
 * @note Address: 0x80060BAC
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL. Names/types/locals are m2c's raw
 * guesses, not verified. Address-contiguous with MaybeSetVec3State0xCC
 * above, fused into this file.
 */
void fn_80060BAC(void *arg0, s32 arg1) {
    struct _struct_lbl_8016B398_0x8 {
        /* 0x0 */ s16 unk0;                             /* inferred */
        /* 0x2 */ char pad2[6];                         /* maybe part of unk0[4]? */
    };                                                  /* size = 0x8 */

    M2C_UNK MaybeSetActorExtraDataShortField0x1C(s32, s16, struct _struct_lbl_8016B398_0x8 (*)[], void *); /* extern */

    static struct _struct_lbl_8016B398_0x8 lbl_8016B398[2]; /* unable to generate initializer: non-zero padding */

    void *temp_r6;

    temp_r6 = M2C_FIELD(arg0, void **, 0x74);

    M2C_FIELD(temp_r6, u8 *, 0x28) = arg1;

    MaybeSetActorExtraDataShortField0x1C(M2C_FIELD(temp_r6, s32 *, 0x40), lbl_8016B398[M2C_FIELD(temp_r6, u8 *, 0x28)].unk0, (struct _struct_lbl_8016B398_0x8 (*)[]) lbl_8016B398, temp_r6);
}
