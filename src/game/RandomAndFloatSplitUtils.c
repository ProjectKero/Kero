#include <dolphin/types.h>
#include "game/fn_80141024.h"
#include "game/MTRandom.h"
#include "game/MTRandomFloat.h"
#include "game/FloatSplitUtil.h"
#include "game/Fmodf.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x80141024
 * @note Size: 0x20
 * @note Match: 100.00% (fuzzy)
 *
 * Scales a 4-float vector `src` by scalar `scale`, storing the result
 * into `dest` (`dest[i] = src[i] * scale` for i in 0..3) - a real
 * Gekko paired-single `ps_muls0` scale, hand-transcribed as an asm
 * island to guarantee exact codegen. Was previously unclaimed, address-
 * contiguous right before this file's own MTRandomFloat; sole real
 * caller (fn_80052168, itself still fully unclaimed) not yet
 * independently landed.
 */
void fn_80141024(register f32 *dest, register f32 *src, register f32 scale) {
#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l  f0, 0(src), 0, 0
        psq_l  f1, 8(src), 0, 0
        ps_muls0 f0, f0, scale
        ps_muls0 f1, f1, scale
        psq_st f0, 0(dest), 0, 0
        psq_st f1, 8(dest), 0, 0
    }
#endif // clang-format on
}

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

extern f32 lbl_802A0058; /* 1/2^32 (real .sdata2 float, confirmed by reading it back from the DOL) - the classic MT19937 [0,1) scale */
extern f64 lbl_802A0060; /* 2^52 (real .sdata2 double, confirmed by reading it back from the DOL) - the classic int-to-double bit-trick bias */

/* Shared helper (not a real retail function - retail duplicates this
 * bit-trick inline at both of MTRandomFloat's own exit points, same as
 * its 2 siblings do for their own temper+return tails; factored out
 * here purely for readability since this file is already NonMatching). */
static f32 MTTemperToFloat(u32 tempered) {
    union {
        u32 words[2];
        f64 d;
    } u;
    u.words[0] = 0x43300000;
    u.words[1] = tempered;
    return (f32) (u.d - lbl_802A0060) * lbl_802A0058;
}

/**
 * @note Address: 0x80141044
 * @note Size: 0x228
 * @note Match: 68.57% (fuzzy)
 *
 * Same Mersenne Twister generator/state as MTRandom/MTRandomSmall (see
 * the file's top comment) - was previously unclaimed, ~43 call sites
 * project-wide. Instead of returning the tempered u32 directly, converts
 * it to a float in [0, 1) via the classic "combine with a 2^52-biased
 * double, subtract the bias" trick (avoids a slow int-to-float
 * conversion instruction) then scales by 1/2^32 - confirmed via
 * ground-truth disasm (the real .sdata2 constants read back exactly as
 * 4503599627370496.0 and 2.3283064365386963e-10). Genuinely its own full
 * copy of the twist+temper logic in retail, same as its 2 siblings.
 */
f32 MTRandomFloat(void) {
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
            return MTTemperToFloat(y);
        }
    }

    y = *g_mtState.next++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    y ^= y >> 18;
    return MTTemperToFloat(y);
}

/**
 * @note Address: 0x80141454
 * @note Size: 0x1E0
 * @note Match: 65.82% (fuzzy)
 *
 * Real 32-bit Mersenne Twister output (~97 call sites project-wide).
 * 476/480 bytes real (99.2% size) - see the file's top comment for the
 * verified-vs-residual breakdown.
 */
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

/**
 * @note Address: 0x8014126C
 * @note Size: 0x1E8
 * @note Match: 72.40% (fuzzy)
 *
 * Same generator, output masked to [0, 0x7FFF] - matching the classic
 * RAND_MAX=0x7FFF convention (~71 call sites project-wide). Shares the
 * exact same state as MTRandom - calling either one advances the same
 * underlying sequence. Genuinely its own full copy of the twist+temper
 * logic in retail (see the file's top comment) - not a call to MTRandom
 * followed by a mask. 480/488 bytes real (98.4% size).
 */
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

/**
 * @note Address: 0x80141634
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Real explicit seed-setter - the actual `srand()`-alike for this
 * generator, using the exact same simple LCG reseed loop MTRandom's own
 * lazy-init fallback does, just with the caller's real seed (OR'd with 1)
 * instead of the hardcoded 0x1105 fallback value. Sets `left = 0` so the
 * very next MTRandom()/MTRandomSmall() call naturally triggers one real
 * twist over the freshly-seeded array (not the hardcoded-reseed path,
 * which only fires when `left < -1`, i.e. genuinely never-seeded state).
 * Called exactly once, from MainLoop.c, with a hardcoded literal seed
 * (0x12B9B0A1) - so this RNG's sequence is fully deterministic from a
 * fresh boot, not time-randomized, unless something else reseeds or spins
 * it forward (see SeedNewGameRandomOrder, game/NewGameSetup.c).
 */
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

/**
 * @note Address: 0x80141678
 * @note Size: 0x3C
 * @note Match: 99.67%
 *
 * Splits `x` into its truncated-toward-zero integer part (stored through
 * `intPart`) and returns the signed fractional remainder - modf's split, not
 * GLSL-style fract() (which uses floor and only returns a non-negative
 * fraction, with no integer-part output at all); the 2 differ for negative
 * `x`.
 */
f32 MaybeSplitFloatToInt(s32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = whole;
    return x - (f32) whole;
}

/* 99.67% - the only diff is the `4330...` int-to-float conversion-helper
 * magic constant MWCC auto-generates for `(f32)(s32)x` resolving to this
 * TU's own pooled label (@7) instead of retail's real global
 * (lbl_802A0068, .sdata2:0x802A0068). All 3 functions in this file share
 * the identical diff since they all do the same conversion.
 *
 * NOT a partial-TU-reconstruction artifact (an earlier version of this
 * comment wrongly assumed that) - lbl_802A0068's address comes directly
 * from dtk parsing retail's own orig_main.dol bytes (confirmed: read the
 * real 8 bytes there, they're the exact 0x4330000080000000 bias pattern),
 * so it's independent of how complete our own reconstruction is. Tried
 * explicitly referencing it via retail's own manual bit-trick (a
 * union-based `hi=0x43300000; lo=whole^0x80000000; result=u.d-bias`,
 * which DOES match retail's high-level approach - confirmed retail uses
 * the identical manual construction, not a plain cast, visible in its own
 * disasm) instead of relying on the plain `(f32)whole` cast's own
 * implicit conversion. This got the STRUCTURE right (same instructions,
 * same operands) but regressed the match to 71-76% because MWCC's
 * fp_contract fusion of the double-subtract-then-narrow into a single
 * `fsubs` (retail has ONE `fsubs f0,f0,f2`; every hand-written variant
 * tried here produced a separate `fsub`+`frsp` pair instead) is sensitive
 * to source shape in a way not reverse-engineered here. Reverted to the
 * simple cast (99.67%, clean) rather than keep a worse "structurally
 * correct" version - a real, closer-but-still-open lead for later, not a
 * dead end. */

/**
 * @note Address: 0x801416B4
 * @note Size: 0x4C
 * @note Match: 99.67%
 *
 * Same as MaybeSplitFloatToInt but stores the truncated integer part back as
 * a float (through `intPart`) rather than an int. Same shared pooled-constant
 * residual as MaybeSplitFloatToInt above - see that function's own comment.
 */
f32 MaybeSplitFloatToFloat(f32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = (f32) whole;
    return x - (f32) whole;
}

/**
 * @note Address: 0x80141700
 * @note Size: 0x40
 * @note Match: 99.67%
 *
 * This is fmodf: `q - trunc(q)` is frac(x/y), so `y * (q - trunc(q))` is
 * exactly `x - y*trunc(x/y)`, the standard fmod identity - not a guess, the
 * algebra pins the behavior down exactly regardless of retail's own symbol
 * name for it. Same shared pooled-constant residual as MaybeSplitFloatToInt
 * above - see that function's own comment.
 */
f32 Fmodf(f32 x, f32 y) {
    f32 q = x / y;
    return y * (q - (f32) (s32) q);
}
