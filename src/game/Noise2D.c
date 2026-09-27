#include <dolphin/types.h>
#include "game/Noise2D.h"

extern u16 lbl_8025EED0[0x108];    /* Perlin permutation, repeated past 0xFF */
extern f32 lbl_802600F0[0x101][2]; /* Perlin gradients */
extern f32 lbl_8025F0E0[0x101][4]; /* Perlin 1D-noise table - only column [3]
                                     * is read below; other 3 columns' role
                                     * unconfirmed (unused by this function). */

extern const f32 lbl_8029FE40; /* 4096.0f: keeps the lattice coordinates positive */
extern const f32 lbl_8029FE44; /* 3.0f */
extern const f32 lbl_8029FE48; /* 2.0f */
extern const f32 lbl_8029FE4C; /* 1.0f */

#define NOISE_CURVE(t) ((t) * (t) * (lbl_8029FE44 - lbl_8029FE48 * (t)))
#define NOISE_LERP(t, a, b) ((a) + (t) * ((b) - (a)))
#define NOISE_AT(q, rx, ry) ((rx) * (q)[0] + (ry) * (q)[1])

/**
 * @note Address: 0x801373C4
 * @note Size: 0x15C
 *
 * Perlin gradient noise at (`x`, `y`): Ken Perlin's noise2 over the game's
 * permutation and gradient tables.
 *
 * NonMatching: same instructions, scheduled differently (the lattice
 * conversions and the fade-curve constants come out in another order).
 */
f32 Noise2D(f32 x, f32 y) {
    f32 tx = lbl_8029FE40 + x;
    f32 ty = lbl_8029FE40 + y;
    s32 ix = (s32) tx;
    s32 iy = (s32) ty;
    u16 *p = lbl_8025EED0;
    s32 bx0 = ix & 0xFF;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    s32 b0 = (iy + i) & 0xFF;
    s32 b1 = (iy + j) & 0xFF;
    f32 ry0 = ty - (f32) iy;
    f32 rx0 = tx - (f32) ix;
    f32 *q00 = lbl_802600F0[p[b0]];
    f32 *q10 = lbl_802600F0[p[b1]];
    f32 *q01 = lbl_802600F0[p[b0 + 1]];
    f32 *q11 = lbl_802600F0[p[b1 + 1]];
    f32 ry1 = ry0 - lbl_8029FE4C;
    f32 rx1 = rx0 - lbl_8029FE4C;
    f32 sx = NOISE_CURVE(rx0);
    f32 sy = NOISE_CURVE(ry0);
    f32 a = NOISE_LERP(sx, NOISE_AT(q00, rx0, ry0), NOISE_AT(q10, rx1, ry0));
    f32 b = NOISE_LERP(sx, NOISE_AT(q01, rx0, ry1), NOISE_AT(q11, rx1, ry1));

    return NOISE_LERP(sy, a, b);
}

/**
 * @note Address: 0x80137520
 * @note Size: 0xA0
 *
 * 1D sibling of Noise2D above: Ken Perlin noise1 over the same
 * permutation table, but its own separate per-lattice-point gradient
 * table (lbl_8025F0E0, only the 4th of its 4 float columns read here).
 *
 * @note Match: 100% (fuzzy) - byte-identical but for one relocation
 * (retail's own lbl_8029FE50 vs this compile's own anonymous local
 * copy of the same int-to-float bias-double constant); same pre-
 * existing, not-yet-claimable gap Noise2D above already has (the pool
 * still has other undecompiled auto_ blob siblings - see
 * tools/pool_tus.py's own DECOMPILE bucket for @8029FE40).
 */
f32 Noise1D(f32 x) {
    f32 tx = x + lbl_8029FE40;
    s32 ix = (s32) tx;
    u16 *p = lbl_8025EED0;
    s32 bx0 = ix & 0xFF;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    f32 rx0 = tx - (f32) ix;
    f32 rx1 = rx0 - lbl_8029FE4C;
    f32 gi = lbl_8025F0E0[i][3];
    f32 gj = lbl_8025F0E0[j][3];
    f32 curveLinear = lbl_8029FE44 - lbl_8029FE48 * rx0;
    f32 a = rx0 * gi;
    f32 b = rx1 * gj;
    f32 sx = rx0 * rx0 * curveLinear;

    return NOISE_LERP(sx, a, b);
}
