#include <dolphin/types.h>
#include "game/fn_8004F950.h"
#include "game/fn_80140B1C.h"
#include "game/SharedConstants.h"

extern void *g_levelData;
extern const f32 lbl_8029D85C;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D894;

static inline s32 ReadS32At(void *base, s32 offset) {
    return *(s32 *) ((u8 *) base + offset);
}

/**
 * @note Address: 0x8004F8B4
 * @note Size: 0x9C
 * @note Match: 98.92% (fuzzy); NonMatching, 9/39 instructions differing.
 *   Improved from 95.59% (25/39 differing) by applying the same 2 levers
 *   that closed game/fn_8004F7E4.c's analogous residual: wrapping the
 *   first 2 of the 3 `pos` word reads in the same shared `static inline
 *   ReadS32At` helper (leaving the 3rd raw, matching fn_8004F7E4's own
 *   pattern - wrapping all 3 was also tried and made no further
 *   difference) and declaring the 3 leading float locals in REVERSE order
 *   (`f32 c, b, a;` instead of `a, b, c;`) - this alone got `inner` onto
 *   retail's real r6 (previously wrongly reusing `outer`'s r5) and closed
 *   16/25 raw-word diffs. What remains is 2 swapped-register-pair ties,
 *   the same class of residual fn_8004F7E4 already has a confirmed
 *   permuter plateau on: (1) `w0`/`w1` (the 2 leading `pos` words) land
 *   in r5/r0 with the offsets swapped relative to retail (retail: r5=
 *   pos+0x0, r0=pos+0x4; ours: r5=pos+0x4, r0=pos+0x0) despite matching
 *   source statement/declaration order - tried swapping both; (2) the
 *   null-actor branch's `e`/`f` pooled-float loads land in swapped FPRs
 *   (f0/f1) despite already matching retail's real e-then-f load order.
 *   Ran decomp-permuter (genetic, `-j 18`, ~20 min / plateaued at score
 *   20 within the first minute and never improved across 29 explored
 *   candidates) - consistent with fn_8004F7E4's own confirmed-plateau
 *   story on the identical residual shape; not chased further.
 *
 * Same `g_levelData->0x2A0` "maybe absent" pointer idiom and same +0x70
 * sub-object as game/fn_8004F7E4.c. If present, copies `pos`'s own 3
 * leading words into the sub-object's +0x88/+0x8C/+0x90 fields, stores
 * `farg0` and 2 pooled float constants into its own
 * +0x44/+0x48/+0x4C/+0x68/+0x70 fields, and clears bit 0x4 of its own
 * +0x18 flags field - same as fn_8004F7E4 so far. Then branches on
 * `actor`: if non-NULL, stores a 3rd pooled float constant into +0x50
 * and `actor` itself into +0xA0 (same tail as fn_8004F7E4, but `actor`
 * is optional here); if NULL, instead stores a different pooled float
 * constant into +0x50, stores a 4th pooled float constant (as a raw
 * float, not a pointer) into +0xA0, and subtracts a 5th pooled float
 * constant from the sub-object's own +0x8C field in place. Always
 * returns 1 once the sub-object is found, 0 otherwise. Real struct/
 * field names and function name unconfirmed.
 */
s32 fn_8004F8B4(void *pos, void *actor, f32 farg0) {
    void *outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    void *inner;
    u16 flags;
    s32 w0, w1, w2;
    f32 c, b, a;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        w0 = ReadS32At(pos, 0x0);
        w1 = ReadS32At(pos, 0x4);
        a = lbl_8029D858;
        *(s32 *) ((u8 *) inner + 0x88) = w0;
        b = lbl_8029D860;
        *(s32 *) ((u8 *) inner + 0x8C) = w1;
        c = lbl_8029D88C;
        w2 = *(s32 *) ((u8 *) pos + 0x8);
        *(s32 *) ((u8 *) inner + 0x90) = w2;

        *(f32 *) ((u8 *) inner + 0x48) = a;
        *(f32 *) ((u8 *) inner + 0x44) = farg0;

        flags = *(u16 *) ((u8 *) inner + 0x18);
        *(u16 *) ((u8 *) inner + 0x18) = flags & ~4;

        *(f32 *) ((u8 *) inner + 0x4C) = b;
        *(f32 *) ((u8 *) inner + 0x68) = b;
        *(f32 *) ((u8 *) inner + 0x70) = c;

        if (actor != NULL) {
            f32 d = lbl_8029D85C;
            *(f32 *) ((u8 *) inner + 0x50) = d;
            *(void **) ((u8 *) inner + 0xA0) = actor;
        } else {
            f32 e = lbl_8029D894;
            f32 f = lbl_8029D864;
            *(f32 *) ((u8 *) inner + 0x50) = e;
            *(f32 *) ((u8 *) inner + 0xA0) = a;
            *(f32 *) ((u8 *) inner + 0x8C) = *(f32 *) ((u8 *) inner + 0x8C) - f;
        }

        return 1;
    }
    return 0;
}

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

/**
 * @note Address: 0x8004F950
 * @note Size: 0x4C
 * @note Match: 98.16% (fuzzy)
 *
 * NonMatching: pure register-naming tiebreak on the 3 paired-single
 * asm-block registers (scale/pair-value roles land on different
 * physical FPRs than retail) - 5/19-instruction residual, accepted as
 * an honest tiebreak.
 *
 * Scales `a`'s own +0x28 Vec3 by the pooled constant lbl_8029D864 into
 * a local buffer, then calls fn_80140B1C to lerp `a`'s own +0x28 Vec3
 * TOWARD that scaled buffer by `t`, in place. Always returns 1.
 * `unused` (the real first param) is dead - retail's own body
 * overwrites r3 before ever reading it. Was previously unclaimed; no
 * real caller (direct `bl` or function-pointer table) found via static
 * analysis - may be reached via a still-unidentified indirect call.
 */
s32 fn_8004F950(void *unused, void *a, f32 t) {
    register void *src = (u8 *) a + 0x28;
    register f32 scale = lbl_8029D864;
    f32 scaled[3];

#ifdef __MWERKS__ // clang-format off
    {
        register void *dst = scaled;
        register f32 pA, pB;
        ASM {
            psq_l  pA, 0(src), 0, 0
            psq_l  pB, 8(src), 1, 0
            ps_muls0 pA, pA, scale
            ps_muls0 pB, pB, scale
            psq_st pA, 0(dst), 0, 0
            psq_st pB, 8(dst), 1, 0
        }
    }
#endif // clang-format on

    fn_80140B1C(src, src, scaled, t);

    return 1;
}

#include "game/fn_8004F99C.h"

/**
 * @note Address: 0x8004F99C
 * @note Size: 0x6C
 * @note Match: 86.85% (fuzzy)
 *
 * NonMatching: same MWCC independent-scalar-load scheduling tiebreak
 * (a->0x44 vs the pooled threshold constant) documented in game/
 * fn_8004FE78.c, plus a minor register/load-grouping tie in the +0xA0
 * copy - 9/28-instruction residual, accepted as an honest tiebreak.
 *
 * If `a`'s own +0x44 float field is > `lbl_8029D858` (same sub-object
 * family/constant as game/fn_8004FE78.c's own function), subtracts
 * `b`; if the result is then <= that constant, sets bit 0x4 of `a`'s
 * own +0x18 flags word. If `a`'s own +0xA0 pointer is non-NULL, copies
 * its own +0x38/+0x3C/+0x40 words into `a`'s own +0x88/+0x8C/+0x90
 * (raw word copies). Always negates `a`'s own +0x78 float. Always
 * returns 1. Was previously unclaimed, address-contiguous right after
 * this file's own fn_8004F950; no real caller found via static
 * analysis.
 */
s32 fn_8004F99C(void *a, f32 b) {
    u8 *aB = (u8 *) a;
    f32 current = *(f32 *) (aB + 0x44);
    f32 threshold = lbl_8029D858;
    u8 *other;

    if (current > threshold) {
        *(f32 *) (aB + 0x44) -= b;

        if (*(f32 *) (aB + 0x44) <= threshold) {
            *(u16 *) (aB + 0x18) |= 4;
        }
    }

    other = *(void **) (aB + 0xa0);
    if (other != NULL) {
        *(s32 *) (aB + 0x88) = *(s32 *) (other + 0x38);
        *(s32 *) (aB + 0x8c) = *(s32 *) (other + 0x3c);
        *(s32 *) (aB + 0x90) = *(s32 *) (other + 0x40);
    }

    *(f32 *) (aB + 0x78) = -*(f32 *) (aB + 0x78);

    return 1;
}
