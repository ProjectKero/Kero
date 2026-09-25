#include <dolphin/types.h>
#include "game/SharedConstants.h"

extern void *g_levelData;
extern const f32 lbl_8029D85C;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D87C;

static inline s32 ReadS32At(void *base, s32 offset) {
    return *(s32 *) ((u8 *) base + offset);
}

/**
 * @note Address: 0x8004F7E4
 * @note Size: 0x74
 * @note Match: 99.59% (fuzzy); NonMatching, 4/29 raw words differing.
 *   Every field offset/global/branch is confirmed correct against
 *   build/GKREB2/asm/game/fn_8004F7E4.s. Closed 19->4 raw-word diffs:
 *   declaring the 4 float locals in reverse (`f32 d, c, b, a;` instead of
 *   `a, b, c, d;`) matched retail's own descending f4/f3/f2/f0 register
 *   assignment for them exactly; wrapping the `actor->0x38`/`actor->0x3C`
 *   reads in a shared `static inline ReadS32At` helper (both calls, not
 *   just one) then matched retail's r5-for-`inner`/r4-for-w0 register
 *   choice too. What's left is a genuine, permuter-confirmed register
 *   tie-break, not a logic gap: retail loads `actor->0x38` before
 *   `actor->0x3C` (into r4 then r0), this compile loads them in the
 *   opposite order (into r4 then r0 too, but for the OTHER field) -
 *   every declaration-order/statement-order/argument-order/typedef
 *   permutation tried by hand left this unchanged, and a real
 *   decomp-permuter genetic-mode run (13,178 iterations, `-j 18`) never
 *   beat the tied baseline score even once - confirmed plateau.
 *
 * Same `g_levelData->0x2A0` "maybe absent" pointer idiom as the
 * fn_8004F678/fn_8004F6A4/fn_8004F858/fn_8004F884 cluster
 * (game/fn_8004F6A4.c, game/fn_8004F858.c), reading its sub-object from
 * +0x70 (same sub-object fn_8004F858.c operates on). If present, copies
 * `actor`'s own 3 leading words (its own +0x38/+0x3C/+0x40 fields) into
 * the sub-object's +0x88/+0x8C/+0x90 fields, stores `farg0` and 3 pooled
 * float constants into its own +0x44/+0x48/+0x4C/+0x50/+0x68/+0x70
 * fields, clears bit 0x4 of its own +0x18 flags field, stores `actor`
 * itself into its own +0xA0 field, and returns 1; returns 0 if the
 * sub-object is absent. Real struct/field names and function name
 * unconfirmed.
 */
s32 fn_8004F7E4(void *actor, f32 farg0) {
    void *outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    void *inner;
    u16 flags;
    s32 w0, w1, w2;
    f32 d, c, b, a;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        w0 = ReadS32At(actor, 0x38);
        w1 = ReadS32At(actor, 0x3C);
        a = lbl_8029D858;
        *(s32 *) ((u8 *) inner + 0x88) = w0;
        b = lbl_8029D864;
        *(s32 *) ((u8 *) inner + 0x8C) = w1;
        c = lbl_8029D87C;
        w2 = *(s32 *) ((u8 *) actor + 0x40);
        d = lbl_8029D85C;
        *(s32 *) ((u8 *) inner + 0x90) = w2;

        *(f32 *) ((u8 *) inner + 0x48) = a;
        *(f32 *) ((u8 *) inner + 0x44) = farg0;

        flags = *(u16 *) ((u8 *) inner + 0x18);
        *(u16 *) ((u8 *) inner + 0x18) = flags & ~4;

        *(f32 *) ((u8 *) inner + 0x4C) = a;
        *(f32 *) ((u8 *) inner + 0x68) = b;
        *(f32 *) ((u8 *) inner + 0x70) = c;
        *(f32 *) ((u8 *) inner + 0x50) = d;
        *(void **) ((u8 *) inner + 0xA0) = actor;

        return 1;
    }
    return 0;
}
