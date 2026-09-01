#include <dolphin/types.h>
#include "game/MTRandom.h"

#define MT_N 624
#define MT_M 397
#define MT_MATRIX_A 0x9908B0DFU
#define MT_UPPER_MASK 0x80000000U
#define MT_LOWER_MASK 0x7FFFFFFFU

/* Real Mersenne Twister (MT19937) state, confirmed via disasm against the
 * well-known algorithm (exact match on N=624, M=397, the matrix constant,
 * and all 4 tempering shifts/masks) - NOT MSL's real `rand()`/`srand()`
 * (checked against pikmin2's real MSL_C/MSL_Common/rand.c, a trivial LCG:
 * `next = next*1103515245+12345`). This is the standard MT19937 algorithm
 * (verified exact match on N/M/matrix constant/all 4 tempering shifts),
 * bundled directly into the game's own code rather than using the shared
 * library's `rand()`.
 * `next` caches a pointer into `mt[]` for the batch-output optimization;
 * `left` counts down remaining pre-generated words before the whole array
 * needs regenerating again. Seeded once, lazily, on first use with the
 * ORIGINAL (pre-1999) MT reference implementation's simple seeding form
 * (`mt[0]=seed; mt[i]=mt[i-1]*69069`) and a fixed seed value (0x1105) -
 * only used as an internal safety-net default (see MTSeed below for the
 * real boot-time seed). */
typedef struct MTState {
    u32 *next;
    s32 left;
    u32 mt[MT_N];
} MTState;

extern MTState g_mtState;

static u32 MTTemper(u32 y) {
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    y ^= y >> 18;
    return y;
}

static u32 MTNext(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        u32 *mt = g_mtState.mt;
        s32 kk;

        if (g_mtState.left < -1) {
            u32 seed = 0x1105;
            mt[0] = seed;
            for (kk = 1; kk < MT_N; kk++) {
                seed *= 0x10DCD;
                mt[kk] = seed;
            }
        }

        g_mtState.left = MT_N - 1;
        y = mt[0];
        for (kk = 0; kk < MT_N - MT_M; kk++) {
            u32 hi = (mt[kk + 1] & MT_UPPER_MASK) | (y & MT_LOWER_MASK);
            y = mt[kk + 1];
            mt[kk] = mt[kk + MT_M] ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) (y & 1));
        }
        for (; kk < MT_N - 1; kk++) {
            u32 hi = (mt[kk + 1] & MT_UPPER_MASK) | (y & MT_LOWER_MASK);
            y = mt[kk + 1];
            mt[kk] = mt[kk + (MT_M - MT_N)] ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) (y & 1));
        }
        {
            u32 hi = (mt[0] & MT_UPPER_MASK) | (y & MT_LOWER_MASK);
            mt[MT_N - 1] = mt[MT_M - 1] ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) (y & 1));
        }

        g_mtState.next = mt;
    }

    y = *g_mtState.next++;
    return MTTemper(y);
}

/* Same generator, output masked to [0, 0x7FFF] - matching the classic
 * RAND_MAX=0x7FFF convention (was fn_8014126C, ~71 call sites
 * project-wide). Shares the exact same state as MTRandom - calling either
 * one advances the same underlying sequence. Retail duplicates the whole
 * regen algorithm inline in both functions rather than sharing it via a
 * call - this DRY version shares it through a static helper instead, so
 * it won't byte-match retail even though the logic and output sequence
 * are identical. */
u32 MTRandomSmall(void) {
    return MTNext() & 0x7FFF;
}

/* Real 32-bit Mersenne Twister output (was fn_80141454, ~97 call sites
 * project-wide). */
u32 MTRandom(void) {
    return MTNext();
}

/* Real explicit seed-setter (was fn_80141634) - the actual `srand()`-alike
 * for this generator, confirmed via disasm to use the exact same simple
 * LCG reseed loop MTRandom's own lazy-init fallback does, just with the
 * caller's real seed (OR'd with 1) instead of the hardcoded 0x1105
 * fallback value. Sets `left = 0` so the very next MTRandom()/
 * MTRandomSmall() call naturally triggers one real twist over the
 * freshly-seeded array (not the hardcoded-reseed path, which only fires
 * when `left < -1`, i.e. genuinely never-seeded state). Called exactly
 * once, from MainLoop.c (see game/sweep/sweep_801375C0.c's own
 * MaybeSeedRandomState), with a hardcoded literal seed (0x12B9B0A1) - so
 * this RNG's sequence is fully deterministic from a fresh boot, not
 * time-randomized, unless something else reseeds or spins it forward
 * (see MaybeSeedNewGameRandomOrder, game/NewGameSetup.c). */
void MTSeed(u32 seed) {
    u32 value = seed | 1;
    s32 i;

    g_mtState.left = 0;
    g_mtState.mt[0] = value;
    for (i = 1; i < MT_N; i++) {
        value *= 0x10DCD;
        g_mtState.mt[i] = value;
    }
}
