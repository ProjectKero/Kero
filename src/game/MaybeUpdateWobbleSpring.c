#include <dolphin/types.h>
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/SinCosPoly.h"

extern void fn_80134C74(s32 a, s32 b, void *c, s32 d);
extern ActorManager *g_actorManager;
extern void *g_levelData;
extern const f32 kWobblePhaseRateA;
extern const f32 kWobblePhaseRateB;
extern const f32 kWobbleResetZero;

/**
 * @note Address: 0x80058BFC
 * @note Size: 0x194
 *
 * True 100% except 1 accepted anonymous-vs-named pooled-float-constant
 * relocation gap (14.0f, same class as game/MaybeStartHitReaction.c).
 * Named the other 3 pooled float constants (kWobblePhaseRateA=11.0f,
 * kWobblePhaseRateB=15.5f, kWobbleResetZero=0.0f) instead of bare
 * literals, closing 3 of the original 4 anonymous-vs-named relocation
 * gaps. The 4th (14.0f, at lbl_8029DA94) was tried too: declaring
 * `extern const f32 kWobbleAngleScale` and referencing it directly (or
 * via a cached local) DOES correctly link to retail's real relocation
 * target, but flips one commutative fmuls's operand order (retail:
 * `fmuls f1, f1, f31`; ours: `fmuls f1, f31, f1`) - a net-zero trade
 * (1 diff for 1 diff, just a different diff class), so the literal is
 * kept, same accepted-gap precedent as MaybeStartHitReaction.c. Needed a
 * wobbleA/wobbleB variable-name swap around the SinCosPoly call to fix a
 * register-allocation tie-break (m2c's own naming didn't match which
 * physical register MWCC picked for which loaded value - swapping the
 * two local variables' names, with no change in program meaning, fixed
 * it byte-for-byte). Kept the M2C_FIELD-style raw offset math (rather
 * than named-field struct access) - an equivalent-looking hand-written
 * rewrite using local temporaries changed MWCC's register scheduling
 * enough to regress the match.
 *
 * Advances a decaying spring/wobble oscillator: arg2->0xBC/0xC0 are a
 * pair of linearly-growing phase accumulators (+11*speed and +15.5*speed
 * per call, where speed = arg0->4), arg2->0xAC is a countdown that's
 * decremented by speed*old-0xBC each call. While the countdown is still
 * positive, rotates the (0xA4,0xA8) wobble-offset vector by
 * SinCosPoly(speed * speed*old-0xC0) and adds the rotated, countdown-
 * scaled result onto arg1's own +0x38/+0x3C/+0x40 (a position/transform,
 * likely the disc's visual offset) via a level-global sub-struct
 * (g_levelData->0x294) - +0x3C additionally involves an arg2->0xB0/0xB4
 * coefficient pair. Once the countdown expires, resets the wobble state
 * (0xB8/0xAC/0xC8 to 0, mode bytes 0/3 to 2, 3 u16 counters to 0,
 * re-seeds 0xA4/0xA8 from 0x54/0x58) and dispatches
 * fn_80134C74(g_actorManager->0x44, arg2->0xF8, arg1, 2) - the same
 * g_actorManager->0x44 first-argument shape as fn_80134D70's dispatch
 * calls (see game/MaybeStartHitReaction.c), and exactly adjacent to it
 * in .text (0x80134C74..0x80134D70), suggesting a sibling dispatch
 * function - not independently identified. Real struct/field names and
 * arg0/arg1/arg2's true roles unconfirmed; game context (a disc-flinging
 * game) makes a disc "wobble" effect plausible but unverified. 1 caller
 * found (0x800584DC), still unclaimed.
 */
void MaybeUpdateWobbleSpring(void *arg0, void *arg1, void *arg2) {
    f32 spC;
    f32 sp8;
    f32 speed;
    f32 oldPhase1;
    f32 wobbleA;
    f32 oldPhase2;
    f32 wobbleB;
    f32 countdown;
    f32 decay;
    f32 angleMul;
    void *level294;

    speed = M2C_FIELD(arg0, f32 *, 4);
    oldPhase1 = M2C_FIELD(arg2, f32 *, 0xBC);
    decay = speed * oldPhase1;
    level294 = M2C_FIELD(g_levelData, void **, 0x294);
    angleMul = speed * M2C_FIELD(arg2, f32 *, 0xC0);
    M2C_FIELD(arg2, f32 *, 0xBC) = (f32) ((kWobblePhaseRateA * speed) + oldPhase1);
    M2C_FIELD(arg2, f32 *, 0xC0) = (f32) ((kWobblePhaseRateB * speed) + M2C_FIELD(arg2, f32 *, 0xC0));
    oldPhase2 = M2C_FIELD(arg2, f32 *, 0xAC);
    if (oldPhase2 > decay) {
        M2C_FIELD(arg2, f32 *, 0xAC) = (f32) (oldPhase2 - decay);
        countdown = M2C_FIELD(arg2, f32 *, 0xAC);
        wobbleA = M2C_FIELD(arg2, f32 *, 0xA4);
        wobbleB = M2C_FIELD(arg2, f32 *, 0xA8);
        SinCosPoly(&sp8, &spC, speed * angleMul);
        M2C_FIELD(arg2, f32 *, 0xA4) = (f32) ((wobbleA * spC) + (wobbleB * sp8));
        M2C_FIELD(arg2, f32 *, 0xA8) = (f32) ((wobbleB * spC) - (wobbleA * sp8));
        M2C_FIELD(level294, f32 *, 0x38) = (f32) ((M2C_FIELD(arg2, f32 *, 0xA4) * countdown) + M2C_FIELD(arg1, f32 *, 0x38));
        M2C_FIELD(level294, f32 *, 0x40) = (f32) ((M2C_FIELD(arg2, f32 *, 0xA8) * countdown) + M2C_FIELD(arg1, f32 *, 0x40));
        M2C_FIELD(level294, f32 *, 0x3C) = (f32) ((M2C_FIELD(arg2, f32 *, 0xB4) * (14.0f * M2C_FIELD(arg2, f32 *, 0xB0) * countdown)) + M2C_FIELD(arg1, f32 *, 0x3C));
        return;
    }
    M2C_FIELD(arg2, f32 *, 0xB8) = kWobbleResetZero;
    M2C_FIELD(arg2, f32 *, 0xAC) = kWobbleResetZero;
    M2C_FIELD(arg2, f32 *, 0xC8) = kWobbleResetZero;
    M2C_FIELD(arg2, s8 *, 0) = 2;
    M2C_FIELD(arg2, s8 *, 3) = 2;
    M2C_FIELD(arg2, s16 *, 0x7E) = 0;
    M2C_FIELD(arg2, s16 *, 0x8E) = 0;
    M2C_FIELD(arg2, s16 *, 0x9E) = 0;
    M2C_FIELD(arg2, f32 *, 0xA4) = (f32) M2C_FIELD(arg2, f32 *, 0x54);
    M2C_FIELD(arg2, f32 *, 0xA8) = (f32) M2C_FIELD(arg2, f32 *, 0x58);
    fn_80134C74((s32) g_actorManager->eventRecords, M2C_FIELD(arg2, s32 *, 0xF8), arg1, 2);
}
