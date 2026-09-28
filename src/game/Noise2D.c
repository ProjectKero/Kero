#include <dolphin/types.h>
#include "game/Noise2D.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"

typedef struct NoiseGradient2 {
    f32 x;
    f32 y;
} NoiseGradient2;

/* A 3D unit gradient, plus Noise1D's gradient in `w`. */
typedef struct NoiseGradient3 {
    Vec dir;
    f32 w;
} NoiseGradient3;

/* Entry 0x100 of each table repeats entry 0 so lookups can wrap. */
#pragma explicit_zero_data on
u16 g_noisePermutation[0x108] = {0};
NoiseGradient3 g_noiseGradient3[0x101] = {0};
NoiseGradient2 g_noiseGradient2[0x101] = {0};
#pragma explicit_zero_data reset

extern const f32 lbl_8029FE40; /* 4096.0f: keeps the lattice coordinates positive */
extern const f32 lbl_8029FE44; /* 3.0f */
extern const f32 lbl_8029FE48; /* 2.0f */
extern const f32 lbl_8029FE4C; /* 1.0f */

#define NOISE_CURVE(t) ((t) * (t) * (lbl_8029FE44 - lbl_8029FE48 * (t)))
#define NOISE_LERP(t, a, b) ((a) + (t) * ((b) - (a)))
#define NOISE_AT(q, rx, ry) ((rx) * (q)->x + (ry) * (q)->y)

/**
 * @note Address: 0x801370B8
 * @note Size: 0x30C
 * @note Match: 32.65% (fuzzy)
 *
 * Perlin gradient noise at (`x`, `y`, `z`): Ken Perlin's noise3 over the
 * game's permutation and gradient tables.
 */
f32 Noise3D(f32 x, f32 y, f32 z) {
    f32 tx = lbl_8029FE40 + x;
    f32 ty = lbl_8029FE40 + y;
    f32 tz = lbl_8029FE40 + z;
    s32 ix = (s32) tx;
    s32 iy = (s32) ty;
    s32 iz = (s32) tz;
    u16 *p = g_noisePermutation;
    s32 bx0 = ix & 0xFF;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    s32 by0 = (iy + i) & 0xFF;
    s32 by1 = (iy + j) & 0xFF;
    s32 b00 = (iz + p[by0]) & 0xFF;
    s32 b10 = (iz + p[by1]) & 0xFF;
    s32 b01 = (iz + p[by0 + 1]) & 0xFF;
    s32 b11 = (iz + p[by1 + 1]) & 0xFF;
    f32 rx0 = tx - (f32) ix;
    f32 ry0 = ty - (f32) iy;
    f32 rz0 = tz - (f32) iz;
    f32 rx1 = rx0 - lbl_8029FE4C;
    f32 ry1 = ry0 - lbl_8029FE4C;
    f32 rz1 = rz0 - lbl_8029FE4C;
    f32 sx = NOISE_CURVE(rx0);
    f32 sy = NOISE_CURVE(ry0);
    f32 sz = NOISE_CURVE(rz0);
    f32 a, b, c, d;
    Vec r0;
    Vec r1;

    /* r0/r1: offsets from the x0/x1 corners of the current cell edge */
    r0.x = rx0;
    r0.y = ry0;
    r0.z = rz0;
    r1.x = rx1;
    r1.y = ry0;
    r1.z = rz0;
    a = NOISE_LERP(sx, DotVec(&g_noiseGradient3[b00].dir, &r0), DotVec(&g_noiseGradient3[b10].dir, &r1));
    r0.y = ry1;
    r1.y = ry1;
    b = NOISE_LERP(sx, DotVec(&g_noiseGradient3[b01].dir, &r0), DotVec(&g_noiseGradient3[b11].dir, &r1));
    c = NOISE_LERP(sy, a, b);
    r0.y = ry0;
    r1.y = ry0;
    r0.z = rz1;
    r1.z = rz1;
    a = NOISE_LERP(sx, DotVec(&g_noiseGradient3[b00 + 1].dir, &r0), DotVec(&g_noiseGradient3[b10 + 1].dir, &r1));
    r0.y = ry1;
    r1.y = ry1;
    b = NOISE_LERP(sx, DotVec(&g_noiseGradient3[b01 + 1].dir, &r0), DotVec(&g_noiseGradient3[b11 + 1].dir, &r1));
    d = NOISE_LERP(sy, a, b);
    return NOISE_LERP(sz, c, d);
}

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
    u16 *p = g_noisePermutation;
    s32 bx0 = ix & 0xFF;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    s32 b0 = (iy + i) & 0xFF;
    s32 b1 = (iy + j) & 0xFF;
    f32 ry0 = ty - (f32) iy;
    f32 rx0 = tx - (f32) ix;
    NoiseGradient2 *q00 = &g_noiseGradient2[p[b0]];
    NoiseGradient2 *q10 = &g_noiseGradient2[p[b1]];
    NoiseGradient2 *q01 = &g_noiseGradient2[p[b0 + 1]];
    NoiseGradient2 *q11 = &g_noiseGradient2[p[b1 + 1]];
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
 * table (g_noiseGradient3, only the 4th of its 4 float columns read here).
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
    u16 *p = g_noisePermutation;
    s32 bx0 = ix & 0xFF;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    f32 rx0 = tx - (f32) ix;
    f32 rx1 = rx0 - lbl_8029FE4C;
    f32 gi = g_noiseGradient3[i].w;
    f32 gj = g_noiseGradient3[j].w;
    f32 curveLinear = lbl_8029FE44 - lbl_8029FE48 * rx0;
    f32 a = rx0 * gi;
    f32 b = rx1 * gj;
    f32 sx = rx0 * rx0 * curveLinear;

    return NOISE_LERP(sx, a, b);
}

/**
 * @note Address: 0x801375C0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Real signature fix (was a K&R-style `void fn_801375C0(void)` that silently
 * dropped its own real argument, papered over only because MWCC's register
 * liveness happened to carry `seed` through in r3 untouched to the first call
 * - the exact class of bug this project's standing no-K&R rule exists to
 * catch). Called once from MainLoop.c with a hardcoded literal seed
 * (0x12B9B0A1) to seed the game's real MT19937 PRNG (see game/MTRandom.c) -
 * `InitNoiseTables` is a separate, unrelated subsystem init not yet investigated.
 */
void SeedRandomState(u32 seed) {

    MTSeed(seed);

    InitNoiseTables();
}

/**
 * @note Address: 0x801375E4
 * @note Size: 0x150
 * @note Match: 100% (fuzzy)
 *
 * Fills the noise tables: a shuffled permutation of 0-255 and random unit
 * gradients, with entry 256 repeating entry 0 so lookups can wrap.
 */
void InitNoiseTables(void) {
    s32 i;
    u16 *perm = g_noisePermutation;
    NoiseGradient2 *g2 = g_noiseGradient2;
    NoiseGradient3 *g3 = g_noiseGradient3;

    for (i = 0; i < 0x100; i++) {
        *perm++ = i;
        g2->x = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        g2->y = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        NormalizeVec2InPlace(&g2->x);
        g2++;
        g3->dir.x = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        g3->dir.y = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        g3->dir.z = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        NormalizeVec3(&g3->dir);
        g3->w = lbl_8029FE48 * MTRandomFloat() - lbl_8029FE4C;
        g3++;
    }

    perm = g_noisePermutation;
    for (i = 0; i < 0x100; i++) {
        s32 j = MTRandomSmall() & 0xFF;
        u16 swap = perm[i];

        perm[i] = perm[j];
        perm[j] = swap;
    }

    g_noisePermutation[0x100] = g_noisePermutation[0];
    g_noiseGradient2[0x100] = g_noiseGradient2[0];
    g_noiseGradient3[0x100] = g_noiseGradient3[0];
}
