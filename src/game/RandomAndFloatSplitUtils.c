#include <dolphin/types.h>
#include "game/RandomAndFloatSplitUtils.h"
#include "game/MTRandom.h"
#include "game/FloatSplitUtil.h"
#include "game/HsvConversion.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

#define MT_N 624
#define MT_M 397
#define MT_K 0x9908B0DFU

#define hiBit(u) ((u) & 0x80000000U)
#define loBit(u) ((u) & 0x00000001U)
#define loBits(u) ((u) & 0x7FFFFFFFU)
#define mixBits(u, v) (hiBit(u) | loBits(v))

/* Mersenne Twister MT19937 in Shawn Cokus's version: `left` counts the
 * words still unused in `mt`, and the state reloads (seeding itself with
 * 4357 if it never was) when they run out. Unlike the game's other
 * library code it stays in this file: retail compiled it into this
 * translation unit, sharing one .sdata2 pool with the float helpers. */
typedef struct MTState {
    u32 *next;
    s32 left;
    u32 mt[MT_N + 1]; /* one extra word, as in Cokus's original */
} MTState;

/* `left` starts at -1, so the first draw seeds the state. */
MTState g_mtState = {NULL, -1};

static inline void SeedMT(u32 seed) {
    u32 x = seed | 1U;
    u32 *s = g_mtState.mt;
    s32 j;

    for (g_mtState.left = 0, *s++ = x, j = MT_N; --j; *s++ = (x *= 69069U)) {
    }
}

/* Regenerates the whole state and returns its first tempered word. */
static inline u32 ReloadMT(void) {
    u32 *p0 = g_mtState.mt;
    u32 *p2 = g_mtState.mt + 2;
    u32 *pM = g_mtState.mt + MT_M;
    u32 s0;
    u32 s1;
    s32 j;

    if (g_mtState.left < -1) {
        SeedMT(4357U);
    }

    g_mtState.left = MT_N - 1;
    g_mtState.next = g_mtState.mt + 1;

    for (s0 = g_mtState.mt[0], s1 = g_mtState.mt[1], j = MT_N - MT_M + 1; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (mixBits(s0, s1) >> 1) ^ (loBit(s1) ? MT_K : 0U);
    }

    for (pM = g_mtState.mt, j = MT_M; --j; s0 = s1, s1 = *p2++) {
        *p0++ = *pM++ ^ (mixBits(s0, s1) >> 1) ^ (loBit(s1) ? MT_K : 0U);
    }

    s1 = g_mtState.mt[0];
    *p0 = *pM ^ (mixBits(s0, s1) >> 1) ^ (loBit(s1) ? MT_K : 0U);
    s1 ^= (s1 >> 11);
    s1 ^= (s1 << 7) & 0x9D2C5680U;
    s1 ^= (s1 << 15) & 0xEFC60000U;
    return s1 ^ (s1 >> 18);
}

/**
 * @note Address: 0x80141700
 * @note Size: 0x40
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * This is fmodf: `q - trunc(q)` is frac(x/y), so `y * (q - trunc(q))` is
 * exactly `x - y*trunc(x/y)`, the standard fmod identity - not a guess, the
 * algebra pins the behavior down exactly regardless of retail's own symbol
 * name for it. Same shared pooled-constant residual as SplitFloatToInt
 * above - see that function's own comment.
 */
f32 Fmodf(f32 x, f32 y) {
    f32 q = x / y;
    return y * (q - (f32) (s32) q);
}

/* 99.67% - the only diff is the `4330...` int-to-float conversion-helper
 * magic constant MWCC auto-generates for `(f32)(s32)x` resolving to this
 * TU's own pooled label (@7) instead of retail's real global
 * (@170, .sdata2:0x802A0068). All 3 functions in this file share
 * the identical diff since they all do the same conversion.
 *
 * NOT a partial-TU-reconstruction artifact (an earlier version of this
 * comment wrongly assumed that) - @170's address comes directly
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
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Same as SplitFloatToInt but stores the truncated integer part back as
 * a float (through `intPart`) rather than an int. Same shared pooled-constant
 * residual as SplitFloatToInt above - see that function's own comment.
 */
f32 SplitFloatToFloat(f32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = (f32) whole;
    return x - (f32) whole;
}

/**
 * @note Address: 0x80141678
 * @note Size: 0x3C
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 1 (rawdiff)
 *
 * Splits `x` into its truncated-toward-zero integer part (stored through
 * `intPart`) and returns the signed fractional remainder - modf's split, not
 * GLSL-style fract() (which uses floor and only returns a non-negative
 * fraction, with no integer-part output at all); the 2 differ for negative
 * `x`.
 */
f32 SplitFloatToInt(s32 *intPart, f32 x) {
    s32 whole = (s32) x;
    *intPart = whole;
    return x - (f32) whole;
}

/**
 * @note Address: 0x80141634
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Cokus's MTSeed: seeds the generator from `seed` (MainLoop passes
 * 0x12B9B0A1 at boot). Retail compiles it as its own copy rather than a
 * call to SeedMT, which reload inlines.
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
 * @note Address: 0x80141454
 * @note Size: 0x1E0
 *
 * A random 32-bit word.
 * @note Match: 100%
 */
u32 MTRandom(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        return ReloadMT();
    }

    y = *g_mtState.next++;
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    return y ^ (y >> 18);
}

/**
 * @note Address: 0x8014126C
 * @note Size: 0x1F0
 *
 * A random number in [0, 0x7FFF].
 * @note Match: 100%
 */
s32 MTRandomSmall(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        return ReloadMT() & 0x7FFF;
    }

    y = *g_mtState.next++;
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    return (y ^ (y >> 18)) & 0x7FFF;
}

/**
 * @note Address: 0x80141044
 * @note Size: 0x228
 *
 * A random float in [0, 1).
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 4 (rawdiff)
 */
f32 MTRandomFloat(void) {
    u32 y;

    if (--g_mtState.left < 0) {
        return (f32) ReloadMT() * 2.3283064e-10f;
    }

    y = *g_mtState.next++;
    y ^= (y >> 11);
    y ^= (y << 7) & 0x9D2C5680U;
    y ^= (y << 15) & 0xEFC60000U;
    return (f32) (y ^ (y >> 18)) * 2.3283064e-10f;
}

/**
 * @note Address: 0x80141024
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Scales a 4-float vector `src` by scalar `scale`, storing the result
 * into `dest` (`dest[i] = src[i] * scale` for i in 0..3) - a real
 * Gekko paired-single `ps_muls0` scale, hand-transcribed as an asm
 * island to guarantee exact codegen. Was previously unclaimed, address-
 * contiguous right before this file's own MTRandomFloat; sole real
 * caller (fn_80052168, itself still fully unclaimed) not yet
 * independently landed.
 *
 * Asm: MWCC has no C form for paired-single instructions (it has no
 * paired-single intrinsics and never emits them from C).
 */
void ScaleVec4(register f32 *dest, register f32 *src, register f32 scale) {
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
