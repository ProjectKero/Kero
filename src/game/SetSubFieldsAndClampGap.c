#include <dolphin/types.h>

extern const f32 kGapEpsilon;
extern const f32 kMinGapValue;

/**
 * @note Address: 0x80060B64
 * @note Size: 0x30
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
