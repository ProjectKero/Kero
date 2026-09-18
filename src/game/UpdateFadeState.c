#include <dolphin/types.h>

/**
 * @note Address: 0x8013F618
 * @note Size: 0x6C
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm, TRUE 100%. Matches m2c's
 * translation with 2 fixes: the early-return chain is modeled directly
 * (retail uses `bgelr`/`bltlr`/`blelr` rather than a nested if, and the
 * elapsed-vs-duration clamp needs `>` not `<=` to get the plain `blelr`
 * form instead of the longer unordered-safe `cror`+`beqlr` idiom), and
 * `phase` is read into its own `s32` local rather than compared
 * in-place as a `u8` (retail's `cmpwi` is signed but never sign-
 * extends - materializing the value this way is what gets MWCC to
 * drop the extra `extsb`). Only runs while phase (+0) is 1 or
 * 2: advances a position accumulator (+0x14 += rate(+0x18) * dt), then
 * advances an elapsed timer (+4) toward a duration (+8), clamping it
 * once it reaches/exceeds the duration - and if a flag bit (+3 & 1) is
 * set at that same moment, resets phase back to 0. 10 direct `bl`
 * callers found, none yet identified. Real struct/field names
 * unconfirmed - classic fade-in/fade-out state machine shape.
 */
void MaybeUpdateFadeState(void *ctx, f32 dt) {
    u8 *state = (u8 *) ctx;

    s32 phase = state[0];

    if (phase >= 3) {
        return;
    }
    if (phase < 1) {
        return;
    }

    *(f32 *) (state + 0x14) = *(f32 *) (state + 0x18) * dt + *(f32 *) (state + 0x14);

    if (*(f32 *) (state + 4) < *(f32 *) (state + 8)) {
        *(f32 *) (state + 4) = *(f32 *) (state + 4) + dt;
        if (*(f32 *) (state + 4) > *(f32 *) (state + 8)) {
            *(f32 *) (state + 4) = *(f32 *) (state + 8);
        }
        return;
    }

    if (state[3] & 1) {
        state[0] = 0;
    }
}
