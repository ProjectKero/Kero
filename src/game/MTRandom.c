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
 * real boot-time seed).
 *
 * Retail genuinely duplicates BOTH the whole "regenerate mt[]" twist
 * algorithm AND the final tempering step inline in each of MTRandomSmall/
 * MTRandom - confirmed directly via disasm of both real functions (no `bl`
 * anywhere in either; each has its own pair of twist loops and its own
 * pair of temper+return sites, one per exit path). There is no shared
 * `MTNext`/`MTTemper` helper in retail at all; an earlier version of this
 * file factored the regen+temper logic into static helpers for DRY-ness,
 * which is logically equivalent but never byte-matches retail's real
 * (duplicated) layout.
 *
 * The twist loops use retail's real loop idiom - `for (count = N;
 * --count;)` with the trip count pre-loaded to the iteration count PLUS
 * ONE, not a plain `for (i = 0; i < N; i++)`. This isn't a stylistic
 * choice: at this project's real `-O4,p` (speed) optimizer setting, MWCC
 * auto-unrolls (and reassociates the LCG loops via precomputed powers of
 * the multiplier) any plain ascending/descending counted `for`/`while`
 * loop of this shape, producing retail-incorrect unrolled code no matter
 * how the loop body itself is phrased. The `--count`-in-condition idiom
 * is the one loop shape confirmed (via direct compiler experimentation,
 * matching retail's exact byte sequence) to make MWCC's optimizer skip
 * both the unroll and the reassociation while still emitting the real
 * `addic./bf` decrement-and-branch retail uses (not an `mtctr`/`bdnz`
 * count-register loop) - an empirically-confirmed compiler quirk, not a
 * guess. All 4 twist loops (2 per output function) and both LCG reseed
 * loops (MTSeed's own, and the identical fallback copy inlined in each
 * output function) use this same idiom.
 *
 * Also fixed here: the previous DRY version's twist-loop `hi` computation
 * had the UPPER_MASK/LOWER_MASK operands SWAPPED relative to both the
 * real disasm and the standard MT19937 reference algorithm (which is
 * `y = (mt[kk]&UPPER_MASK)|(mt[kk+1]&LOWER_MASK)` - UPPER from the word
 * being consumed this step, LOWER from the next word). That was a genuine
 * logic bug beyond the structural duplication issue, not just a
 * register/codegen difference - it went unnoticed because the earlier
 * "confirmed correct" check only verified N/M/the matrix constant/the 4
 * tempering shifts, never the actual mask assignment. Fixed in all 3
 * `hi` sites below (both loops' bodies plus the final wraparound step).
 *
 * Verified via `raw_bytes_match` (not just fuzzy_match_percent) against
 * the real retail object: MTSeed is now a byte-for-byte IDENTICAL match
 * (68/68 bytes) - the loop-idiom fix alone was sufficient there. Both
 * output functions land the same structural shape (2 separately-inlined
 * twist loops using pointer induction variables into `mt[]`, matching
 * retail's real register roles, plus a duplicated temper+return at each
 * of the 2 exit points) and are close in size (MTRandomSmall: 480/488
 * bytes real, 72.4% fuzzy; MTRandom: 476/480 bytes real, 65.8% fuzzy) but
 * are NOT byte-identical - a residual instruction-scheduling/register-
 * allocation gap remains in the twist-loop bodies (same operations, same
 * dependency graph, different order/register choices than retail's
 * `-O4,p` scheduler picked). Several statement-order and declaration-
 * order variants were tried by hand (see git history) without closing
 * this gap; a real decomp-permuter run is the next thing to try, not
 * hand-guessing further reorderings. This is a massive real improvement
 * over the pre-restructure baseline (4.8% fuzzy, hundreds of bytes of
 * spurious 8-way-unrolled LCG multiply code from the MWCC auto-unroller
 * bug described above) even though it isn't a full 100%. */
typedef struct MTState {
    u32 *next;
    s32 left;
    u32 mt[MT_N];
} MTState;

extern MTState g_mtState;

/* Real 32-bit Mersenne Twister output (was fn_80141454, ~97 call sites
 * project-wide). 476/480 bytes real (99.2% size, 65.8% fuzzy) - see the
 * file's top comment for the verified-vs-residual breakdown. */
u32 MTRandom(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        u32 *mt = g_mtState.mt;
        u32 *dst;
        u32 *src;
        u32 *srcM;
        u32 next;
        s32 count;

        if (g_mtState.left < -1) {
            u32 seed = 0x1105;
            u32 *p = &mt[1];

            mt[0] = seed;
            for (count = MT_N; --count;) {
                seed *= 0x10DCD;
                *p = seed;
                p++;
            }
        }

        g_mtState.left = MT_N - 1;
        y = mt[0];
        g_mtState.next = &mt[1];
        next = mt[1];
        dst = mt;
        src = &mt[2];
        srcM = &mt[MT_M];
        for (count = MT_N - MT_M + 1; --count;) {
            u32 hi = (y & MT_UPPER_MASK) | (next & MT_LOWER_MASK);
            u32 bit = next & 1;
            y = next;
            next = *src;
            src++;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);
            dst++;
            srcM++;
        }
        srcM = mt;
        for (count = MT_M; --count;) {
            u32 hi = (y & MT_UPPER_MASK) | (next & MT_LOWER_MASK);
            u32 bit = next & 1;
            y = next;
            next = *src;
            src++;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);
            dst++;
            srcM++;
        }
        {
            u32 last = mt[0];
            u32 hi = (y & MT_UPPER_MASK) | (last & MT_LOWER_MASK);
            u32 bit = last & 1;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);

            y = last;
            y ^= y >> 11;
            y ^= (y << 7) & 0x9D2C5680U;
            y ^= (y << 15) & 0xEFC60000U;
            y ^= y >> 18;
            return y;
        }
    }

    y = *g_mtState.next++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    y ^= y >> 18;
    return y;
}

/* Same generator, output masked to [0, 0x7FFF] - matching the classic
 * RAND_MAX=0x7FFF convention (was fn_8014126C, ~71 call sites
 * project-wide). Shares the exact same state as MTRandom - calling either
 * one advances the same underlying sequence. Genuinely its own full copy
 * of the twist+temper logic in retail (see the file's top comment) - not
 * a call to MTRandom followed by a mask. 480/488 bytes real (98.4% size,
 * 72.4% fuzzy). */
u32 MTRandomSmall(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        u32 *mt = g_mtState.mt;
        u32 *dst;
        u32 *src;
        u32 *srcM;
        u32 next;
        s32 count;

        if (g_mtState.left < -1) {
            u32 seed = 0x1105;
            u32 *p = &mt[1];

            mt[0] = seed;
            for (count = MT_N; --count;) {
                seed *= 0x10DCD;
                *p = seed;
                p++;
            }
        }

        g_mtState.left = MT_N - 1;
        y = mt[0];
        g_mtState.next = &mt[1];
        next = mt[1];
        dst = mt;
        src = &mt[2];
        srcM = &mt[MT_M];
        for (count = MT_N - MT_M + 1; --count;) {
            u32 hi = (y & MT_UPPER_MASK) | (next & MT_LOWER_MASK);
            u32 bit = next & 1;
            y = next;
            next = *src;
            src++;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);
            dst++;
            srcM++;
        }
        srcM = mt;
        for (count = MT_M; --count;) {
            u32 hi = (y & MT_UPPER_MASK) | (next & MT_LOWER_MASK);
            u32 bit = next & 1;
            y = next;
            next = *src;
            src++;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);
            dst++;
            srcM++;
        }
        {
            u32 last = mt[0];
            u32 hi = (y & MT_UPPER_MASK) | (last & MT_LOWER_MASK);
            u32 bit = last & 1;
            *dst = *srcM ^ (hi >> 1) ^ (MT_MATRIX_A & -(s32) bit);

            y = last;
            y ^= y >> 11;
            y ^= (y << 7) & 0x9D2C5680U;
            y ^= (y << 15) & 0xEFC60000U;
            y ^= y >> 18;
            return y & 0x7FFF;
        }
    }

    y = *g_mtState.next++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    y ^= y >> 18;
    return y & 0x7FFF;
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
 * (see MaybeSeedNewGameRandomOrder, game/NewGameSetup.c). TRUE 100%:
 * byte-for-byte identical to retail (68/68 bytes), confirmed via
 * `raw_bytes_match`. */
void MTSeed(u32 seed) {
    u32 value = seed | 1;
    u32 *p = &g_mtState.mt[1];
    s32 count;

    g_mtState.left = 0;
    g_mtState.mt[0] = value;
    for (count = MT_N; --count;) {
        value *= 0x10DCD;
        *p = value;
        p++;
    }
}
