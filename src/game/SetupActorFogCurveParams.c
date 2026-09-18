#include <dolphin/types.h>
#include <string.h>
#include "m2c_macros.h"
#include "game/SinCosPoly.h"
#include "game/fn_80140A30.h"
#include "game/RenderPipelineState.h"
#include "game/fn_80140790.h"
#include "game/fn_8014083C.h"

/**
 * @note Address: 0x8012D2B4
 * @note Size: 0x1D8
 * @note Match: 78.15% (fuzzy)
 *
 * Confirmed caller: MaybeInitPicwickState (game/PicwickState.c), which
 * passes its own actor manager's `+0xC` sub-object (`player`) as `actor`
 * right after setting several of that object's own fields (+0xC..+0x2C)
 * itself - so this is very likely a per-actor fog/curve-parameter setup
 * routine that runs once at init, given the SetRenderOption(FOG_NEAR_Z/
 * FOG_FAR_Z) calls at the end (both driven straight from `actor`'s own
 * +0x168/+0x16C fields). Derives a sin/cos pair twice via SinCosPoly
 * (once from `actor+0x164` scaled by a shared constant, once from an
 * angle re-derived from the first pair and `actor+0x160`) to fan out
 * into 2 runs of "far"/"near" float quads at +0x190../+0x1D8 (probably a
 * camera/fog cone's basis vectors, exact meaning unconfirmed), zeroes a
 * 0x40-byte block at +0x270, then fills 5 more floats at +0x270/+0x284/
 * +0x298/+0x29C/+0x2A8 from `actor`'s own +0x160/+0x168/+0x16C fields
 * via fn_8014083C (unconfirmed helper, likely another trig/curve
 * function given the surrounding shape) and the already-landed
 * fn_80140A30 (real 2-arg signature, game/fn_80140A30.h - its return
 * value is computed but discarded here, same as at its own confirmed
 * caller game/InterpolateEasedValue.c). Real struct/field names beyond
 * "fog near/far Z" are unconfirmed.
 *
 * Confirmed via m2c + ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8012D284_text.s): 2 real m2c argument-count
 * bugs fixed by hand, both the same "value already live in a register
 * from an earlier computation, so retail never reloads it right before
 * the call" pattern documented elsewhere in this project (see
 * game/PicwickState.c's own top comment) -
 *   1) the 2nd SinCosPoly call's real 3rd argument (`angle`, r/f1) is
 *      the SAME value just computed for fn_80140790's own 1st argument,
 *      never explicitly reloaded - m2c had silently dropped it to a
 *      2-arg call.
 *   2) fn_80140A30's call here is genuinely only 2 real arguments
 *      (matching its own confirmed 2-arg header, game/fn_80140A30.h) -
 *      m2c had over-guessed 4, picking up 2 unrelated float register
 *      values (`spC`/lbl_8029FD90) that were simply still live from
 *      earlier stores, not real arguments to this call.
 *
 * NonMatching (raw_bytes_match: 108 real word differences, our compile
 * 532 bytes vs retail's 472): logic/every field offset/argument
 * confirmed correct via full instruction diff - fixing the
 * SetRenderOption calls' real raw-word (not float-to-int-converted)
 * 2nd argument and caching the shared `lbl_8029FD90` constant into a
 * local closed most of an initially much larger gap. The remaining
 * difference is retail's own register-allocation shape: it keeps the
 * `angle` value (passed to both fn_80140790 and the following
 * SinCosPoly call) live in the SAME volatile float register (f1)
 * across the fn_80140790 call without ever reloading it - relying on
 * that specific callee not clobbering f1 in practice - while every
 * variant tried here (a named local, an inlined expression, reordered
 * declarations) instead preserves it via a real callee-saved register
 * (needing a bigger stack frame + an extra saved FPR/GPR pair than
 * retail uses). Not chased further - a compiler-internals-level tie,
 * not a logic gap.
 */
void SetupActorFogCurveParams(void *actor) {
/* real return type/usage unconfirmed - this call's own result is unused */
/* still auto-blob passthrough, not independently landed */

    extern f32 lbl_8029FD80;
    extern f32 lbl_8029FD88;
    extern f32 lbl_8029FD8C;
    extern f32 lbl_8029FD90;

    f32 sinVal;
    f32 cosVal;
    f32 angle;
    f32 negNearZ;
    f32 freq;
    f32 farZ;
    f32 nearZ;
    f32 scale;
    f32 invFreq;
    f32 t;
    f32 k90;

    k90 = lbl_8029FD90;

    SinCosPoly(&sinVal, &cosVal, M2C_FIELD(actor, f32 *, 0x164) * lbl_8029FD88);
    M2C_FIELD(actor, f32 *, 0x190) = k90;
    M2C_FIELD(actor, f32 *, 0x194) = -cosVal;
    M2C_FIELD(actor, f32 *, 0x198) = sinVal;
    M2C_FIELD(actor, f32 *, 0x19C) = k90;
    M2C_FIELD(actor, f32 *, 0x1B0) = k90;
    M2C_FIELD(actor, f32 *, 0x1B4) = cosVal;
    M2C_FIELD(actor, f32 *, 0x1B8) = sinVal;
    M2C_FIELD(actor, f32 *, 0x1BC) = k90;

    angle = sinVal / (M2C_FIELD(actor, f32 *, 0x160) * cosVal);
    fn_80140790(angle, sinVal);

    SinCosPoly(&sinVal, &cosVal, angle);
    M2C_FIELD(actor, f32 *, 0x180) = -cosVal;
    M2C_FIELD(actor, f32 *, 0x184) = k90;
    M2C_FIELD(actor, f32 *, 0x188) = sinVal;
    M2C_FIELD(actor, f32 *, 0x18C) = k90;
    M2C_FIELD(actor, f32 *, 0x1A0) = cosVal;
    M2C_FIELD(actor, f32 *, 0x1A4) = k90;
    M2C_FIELD(actor, f32 *, 0x1A8) = sinVal;
    M2C_FIELD(actor, f32 *, 0x1AC) = k90;
    M2C_FIELD(actor, f32 *, 0x1C0) = k90;
    M2C_FIELD(actor, f32 *, 0x1C4) = k90;
    M2C_FIELD(actor, f32 *, 0x1C8) = lbl_8029FD80;

    negNearZ = -M2C_FIELD(actor, f32 *, 0x168);
    M2C_FIELD(actor, f32 *, 0x1CC) = negNearZ;
    M2C_FIELD(actor, f32 *, 0x1D0) = k90;
    M2C_FIELD(actor, f32 *, 0x1D4) = k90;
    M2C_FIELD(actor, f32 *, 0x1D8) = lbl_8029FD8C;
    M2C_FIELD(actor, f32 *, 0x1DC) = M2C_FIELD(actor, f32 *, 0x16C);

    freq = M2C_FIELD(actor, f32 *, 0x164) * lbl_8029FD88;
    nearZ = M2C_FIELD(actor, f32 *, 0x168);
    farZ = M2C_FIELD(actor, f32 *, 0x16C);
    scale = M2C_FIELD(actor, f32 *, 0x160);

    fn_80140A30(freq, negNearZ);
    memset((u8 *) actor + 0x270, 0, 0x40);

    invFreq = lbl_8029FD80 / fn_8014083C(freq);
    t = nearZ / (nearZ - farZ);
    M2C_FIELD(actor, f32 *, 0x270) = scale * invFreq;
    M2C_FIELD(actor, f32 *, 0x284) = invFreq;
    M2C_FIELD(actor, f32 *, 0x298) = t;
    M2C_FIELD(actor, f32 *, 0x29C) = t * farZ;
    M2C_FIELD(actor, f32 *, 0x2A8) = lbl_8029FD8C;

    SetRenderOption(RENDER_OPTION_FOG_NEAR_Z, M2C_FIELD(actor, u32 *, 0x168));
    SetRenderOption(RENDER_OPTION_FOG_FAR_Z, M2C_FIELD(actor, u32 *, 0x16C));
}
