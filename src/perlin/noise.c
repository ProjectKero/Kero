#include <dolphin/types.h>
#include "perlin/noise.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/NormalizeVec2InPlace.h"
#include "game/PsVec.h"
#include "game/Vec3NormalizeH.h"
#include "game/SeedRandomState.h"

typedef struct NoiseGradient2 {
    f32 x;
    f32 y;
} NoiseGradient2;

/* A 3D unit gradient, plus noise1's gradient in `w`. */
typedef struct NoiseGradient3 {
    Vec dir;
    f32 w;
} NoiseGradient3;

/* Entry B of each table repeats entry 0 so lookups can wrap. */
#pragma explicit_zero_data on
u16 g_noisePermutation[0x108] = {0};
NoiseGradient3 g_noiseGradient3[0x101] = {0};
NoiseGradient2 g_noiseGradient2[0x101] = {0};
#pragma explicit_zero_data reset


/* Perlin's reference names; the game keeps N, 3, 2 and 1 in a shared
 * .sdata2 pool rather than as literals. */
#define B 0x100
#define BM 0xFF

/* The game multiplies Perlin's t * t * (3 - 2t) as (3 - 2t) * (t * t). */
#define s_curve(t) ((3.0f - 2.0f * (t)) * ((t) * (t)))
#define lerp(t, a, b) ((a) + (t) * ((b) - (a)))
#define at2(q, rx, ry) ((rx) * (q)->x + (ry) * (q)->y)

/**
 * @note Address: 0x801370B8
 * @note Size: 0x30C
 * @note Match: 75.78% (fuzzy)
 *
 * Perlin gradient noise at (`x`, `y`, `z`): Ken Perlin's noise3 over the
 * game's permutation and gradient tables, each corner's at3 done as a
 * paired-single dot of a stack offset Vec with the gradient. Perlin's own
 * order: for each z and y row, the two x corners, then the lerps.
 *
 * NonMatching: instruction scheduling and the register numbering that
 * follows it. MWCC schedules before it allocates, so the statement
 * positions here (sy before the first corner, ry1/rz1 and sz between
 * corners, separate declarations, both Vecs stored before a row's dots)
 * are the ones that bring the schedule closest to retail: 84 of 195
 * instructions sit in their exact retail slot.
 */
f32 noise3(f32 x, f32 y, f32 z) {
    s32 ix, iy, iz, bx0, i, j, by0, by1, b00, b10, b01, b11;
    f32 tx, ty, tz, rx0, rx1, ry0, ry1, rz0, rz1, sx, sy, sz, a, b, c, d, u, v;
    u16 *p;
    Vec A, V;

    tx = 4096.0f + x;
    ty = 4096.0f + y;
    tz = 4096.0f + z;
    ix = (s32) tx;
    iy = (s32) ty;
    iz = (s32) tz;
    rx0 = tx - (f32) ix;
    ry0 = ty - (f32) iy;
    rz0 = tz - (f32) iz;
    p = g_noisePermutation;
    bx0 = ix & BM;
    i = p[bx0];
    j = p[bx0 + 1];
    by0 = (iy + i) & BM;
    by1 = (iy + j) & BM;
    b00 = (iz + p[by0]) & BM;
    b10 = (iz + p[by1]) & BM;
    b01 = (iz + p[by0 + 1]) & BM;
    b11 = (iz + p[by1 + 1]) & BM;
    rx1 = rx0 - 1.0f;
    sy = s_curve(ry0);
    sx = s_curve(rx0);

    A.x = rx0; A.y = ry0; A.z = rz0; V.x = rx1; V.y = ry0; V.z = rz0;
    u = DotVec(&A, &g_noiseGradient3[b00].dir);
    v = DotVec(&V, &g_noiseGradient3[b10].dir);
    a = lerp(sx, u, v);

    rz1 = rz0 - 1.0f;
    ry1 = ry0 - 1.0f;
    A.y = ry1; V.y = ry1;
    u = DotVec(&A, &g_noiseGradient3[b01].dir);
    v = DotVec(&V, &g_noiseGradient3[b11].dir);
    b = lerp(sx, u, v);

    sz = s_curve(rz0);
    c = lerp(sy, a, b);

    A.y = ry0; A.z = rz1; V.y = ry0; V.z = rz1;
    u = DotVec(&A, &g_noiseGradient3[b00 + 1].dir);
    v = DotVec(&V, &g_noiseGradient3[b10 + 1].dir);
    a = lerp(sx, u, v);

    A.y = ry1; V.y = ry1;
    u = DotVec(&A, &g_noiseGradient3[b01 + 1].dir);
    v = DotVec(&V, &g_noiseGradient3[b11 + 1].dir);
    b = lerp(sx, u, v);

    d = lerp(sy, a, b);
    return lerp(sz, c, d);
}
/**
 * @note Address: 0x801373C4
 * @note Size: 0x15C
 *
 * Perlin gradient noise at (`x`, `y`): Ken Perlin's noise2 over the game's
 * permutation and gradient tables.
 *
 * NonMatching: register numbering only (rx0/rx1 and the 2.0/3.0 constants
 * swap registers).
 */
f32 noise2(f32 x, f32 y) {
    f32 tx = 4096.0f + x;
    f32 ty = 4096.0f + y;
    s32 ix = (s32) tx;
    s32 iy = (s32) ty;
    u16 *p = g_noisePermutation;
    s32 bx0 = ix & BM;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    s32 b0 = (iy + i) & BM;
    s32 b1 = (iy + j) & BM;
    f32 rx0 = tx - (f32) ix;
    f32 rx1 = rx0 - 1.0f;
    f32 ry0 = ty - (f32) iy;
    f32 ry1 = ry0 - 1.0f;
    NoiseGradient2 *q;
    f32 sx, sy, a, b, u, v;

    sx = s_curve(rx0);
    sy = s_curve(ry0);

    q = &g_noiseGradient2[p[b0]]; u = at2(q, rx0, ry0);
    q = &g_noiseGradient2[p[b1]]; v = at2(q, rx1, ry0);
    a = lerp(sx, u, v);

    q = &g_noiseGradient2[p[b0 + 1]]; u = at2(q, rx0, ry1);
    q = &g_noiseGradient2[p[b1 + 1]]; v = at2(q, rx1, ry1);
    b = lerp(sx, u, v);

    return lerp(sy, a, b);
}

/**
 * @note Address: 0x80137520
 * @note Size: 0xA0
 *
 * 1D sibling of noise2 above: Ken Perlin noise1 over the same
 * permutation table, but its own separate per-lattice-point gradient
 * table (g_noiseGradient3, only the 4th of its 4 float columns read here).
 *
 * @note Match: 99.75% (fuzzy) - byte-identical but for one relocation
 * (retail's own @92 vs this compile's own anonymous local
 * copy of the same int-to-float bias-double constant); same pre-
 * existing, not-yet-claimable gap noise2 above already has (the pool
 * still has other undecompiled auto_ blob siblings - see
 * tools/pool_tus.py's own DECOMPILE bucket for @8029FE40).
 */
f32 noise1(f32 x) {
    f32 tx = x + 4096.0f;
    s32 ix = (s32) tx;
    u16 *p = g_noisePermutation;
    s32 bx0 = ix & BM;
    s32 i = p[bx0];
    s32 j = p[bx0 + 1];
    f32 rx0 = tx - (f32) ix;
    f32 rx1 = rx0 - 1.0f;
    f32 gi = g_noiseGradient3[i].w;
    f32 gj = g_noiseGradient3[j].w;
    f32 curveLinear = 3.0f - 2.0f * rx0;
    f32 a = rx0 * gi;
    f32 b = rx1 * gj;
    f32 sx = rx0 * rx0 * curveLinear;

    return lerp(sx, a, b);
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

    for (i = 0; i < B; i++) {
        *perm++ = i;
        g2->x = 2.0f * MTRandomFloat() - 1.0f;
        g2->y = 2.0f * MTRandomFloat() - 1.0f;
        NormalizeVec2InPlace(&g2->x);
        g2++;
        g3->dir.x = 2.0f * MTRandomFloat() - 1.0f;
        g3->dir.y = 2.0f * MTRandomFloat() - 1.0f;
        g3->dir.z = 2.0f * MTRandomFloat() - 1.0f;
        NormalizeVec3(&g3->dir);
        g3->w = 2.0f * MTRandomFloat() - 1.0f;
        g3++;
    }

    perm = g_noisePermutation;
    for (i = 0; i < B; i++) {
        s32 j = MTRandomSmall() & BM;
        u16 swap = perm[i];

        perm[i] = perm[j];
        perm[j] = swap;
    }

    g_noisePermutation[B] = g_noisePermutation[0];
    g_noiseGradient2[B] = g_noiseGradient2[0];
    g_noiseGradient3[B] = g_noiseGradient3[0];
}
