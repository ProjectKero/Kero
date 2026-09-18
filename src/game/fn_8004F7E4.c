#include <dolphin/types.h>

extern void *g_levelData;
extern const f32 lbl_8029D858;
extern const f32 lbl_8029D85C;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D87C;

/**
 * @note Address: 0x8004F7E4
 * @note Size: 0x74
 * @note Match: 95.62% (fuzzy); NonMatching - every field offset/global/
 *   branch confirmed correct against build/GKREB2/asm/game/fn_8004F7E4.s;
 *   the remaining 19-word raw diff is a pure register-allocation tie
 *   (retail assigns the +0x70 sub-object pointer to r5 and reuses r4 for
 *   the 3 copied words, this port's compile swaps that assignment) - not
 *   closed by declaration-order tries or an unfinished decomp-permuter
 *   pass (best found: 90/390 instruction-diff score, no exact match).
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
    f32 a, b, c, d;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        w0 = *(s32 *) ((u8 *) actor + 0x38);
        w1 = *(s32 *) ((u8 *) actor + 0x3C);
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
