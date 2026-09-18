#include <dolphin/types.h>

extern void *g_levelData;
extern const f32 lbl_8029D858;
extern const f32 lbl_8029D85C;
extern const f32 lbl_8029D860;
extern const f32 lbl_8029D864;
extern const f32 lbl_8029D88C;
extern const f32 lbl_8029D894;

/**
 * @note Address: 0x8004F8B4
 * @note Size: 0x9C
 * @note Match: 95.59% (fuzzy); NonMatching - every field offset/global/
 *   branch confirmed correct against build/GKREB2/asm/game/fn_8004F8B4.s;
 *   the remaining 25-word raw diff is the same class of register/
 *   scheduling tie as game/fn_8004F7E4.c (the +0x70 sub-object pointer
 *   and the 2 copied position words land in different GPRs, and the
 *   null-actor branch's 2 pooled-float loads land in swapped FPRs) - not
 *   closed by declaration-order tries; not yet run through decomp-permuter.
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
    f32 a, b, c;

    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x70);

        w0 = *(s32 *) ((u8 *) pos + 0x0);
        w1 = *(s32 *) ((u8 *) pos + 0x4);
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
            f32 f = lbl_8029D864;
            f32 e = lbl_8029D894;
            *(f32 *) ((u8 *) inner + 0x50) = e;
            *(f32 *) ((u8 *) inner + 0xA0) = a;
            *(f32 *) ((u8 *) inner + 0x8C) = *(f32 *) ((u8 *) inner + 0x8C) - f;
        }

        return 1;
    }
    return 0;
}
