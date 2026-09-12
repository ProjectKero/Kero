#include <dolphin/types.h>

extern void *g_levelData;

/**
 * @note Address: 0x8004F678
 * @note Size: 0x2C
 *
 * If `g_levelData->0x2A0` (a "maybe absent" pointer, same idiom as
 * game/fn_8004F884.c) is non-NULL, sets bit 0x4 of that pointer's own
 * +0x74's +0x18 field, unless it is already set. Real struct/field
 * names unconfirmed. Address-contiguous with fn_8004F6A4 below, fused
 * into this file.
 */
void fn_8004F678(void) {
    void *temp = *(void **) ((u8 *) g_levelData + 0x2A0);

    if (temp != NULL) {
        u8 *inner = *(void **) ((u8 *) temp + 0x74);
        u16 flags = *(u16 *) (inner + 0x18);

        if (!(flags & 4)) {
            *(u16 *) (inner + 0x18) = flags | 4;
        }
    }
}

/**
 * @note Address: 0x8004F6A4
 * @note Size: 0x60
 *
 * First-time decompile of a previously fully-unclaimed gap, address-
 * contiguous with the already-landed fn_8004F678.c/fn_8004F858.c/
 * fn_8004F884.c cluster (same `g_levelData->0x2A0` "maybe absent"
 * pointer, same +0x74 sub-object fn_8004F678.c already operates on).
 * If that sub-object exists, copies `arg0`'s own 3 leading words into
 * its own +0x88/+0x8C/+0x90 fields, stores `farg0`/lbl_8029D858/
 * lbl_8029D85C into its own +0x44/+0x48/+0x50 float fields, clears bit
 * 0x4 of its own +0x18 flags field (the same bit fn_8004F678.c/
 * fn_8004F858.c set and fn_8004F884.c queries), stores `arg1` into its
 * own +0xA0 field, and returns 1; returns 0 if the sub-object is
 * absent. Real struct/field names and function name unconfirmed.
 *
 * TRUE 100% (was NonMatching: 14/24 real word diffs - retail computes
 * `inner` into a fresh register (r6) while keeping the leading
 * pointer-load register (r5) free for the +0x88 word copy, and
 * interleaves the two float-constant loads between the three word
 * stores; this compile reused the leading register for `inner`
 * instead and scheduled both constant loads back-to-back before the
 * first store). Closed via permuter (seeded from an intermediate
 * score-20 candidate found in an earlier run, then run further to
 * score 0): the fix is a pure register-allocator perturbation with NO
 * confirmed basis in retail's real source - two tiny `static inline`
 * helpers wrapping a `*(s32*)`/`*(void**)` dereference, called instead
 * of dereferencing directly for `w0`/`w1`/`w2`; `w0`'s value
 * recomputed a 2nd time (dead, same value, no intervening store);
 * `outer` redundantly re-read from `g_levelData->0x2A0` right after
 * entry to the `if` (also dead - never used again); and the final
 * flags store split into a named `flagsPtr` local with a redundant
 * `*flagsPtr = flags` write-back of the unchanged value before the
 * real `*flagsPtr = flags & ~4` store. None of these reorder a
 * side-effecting statement past another read/write of the same data,
 * delete any real statement, or change any stored value - verified
 * byte-for-byte identical to retail via elfutil.py rawdiff after a
 * real `ninja build/GKREB2/main.dol` rebuild.
 */
extern f32 lbl_8029D858;
extern f32 lbl_8029D85C;

/* Permuter-found register-allocation perturbations (see doc comment
 * above) - not confirmed to reflect retail's real source shape. */
static inline volatile u32 PermReadS32(void *arg0) {
    return *(s32 *) arg0;
}

static inline void *PermReadPtr(void **arg0) {
    return *arg0;
}

s32 fn_8004F6A4(void *arg0, s32 arg1, f32 farg0) {
    void *outer;
    u8 *inner;
    u16 flags;
    s32 w0, w1, w2;
    u16 *flagsPtr;
    f32 b;
    f32 a;

    outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x74);
        w0 = PermReadS32(arg0);
        w1 = PermReadS32((u8 *) arg0 + 4);
        outer = PermReadPtr((void **) ((u8 *) g_levelData + 0x2A0));
        w0 = PermReadS32(arg0);
        a = lbl_8029D858;
        *(s32 *) (inner + 0x88) = w0;
        b = lbl_8029D85C;
        *(s32 *) (inner + 0x8C) = w1;
        w2 = PermReadS32((u8 *) arg0 + 8);
        *(s32 *) (inner + 0x90) = w2;
        flagsPtr = (u16 *) (inner + 0x18);

        *(f32 *) (inner + 0x44) = farg0;
        *(f32 *) (inner + 0x48) = a;

        flags = *flagsPtr;
        *flagsPtr = flags;
        *flagsPtr = *flagsPtr & ~4;

        *(f32 *) (inner + 0x50) = b;
        *(s32 *) (inner + 0xA0) = arg1;
        return 1;
    }
    return 0;
}

/**
 * @note Address: 0x8004F704
 * @note Size: 0x38
 *
 * Given a struct pointer (in the same field-layout family as
 * fn_8004F678's neighbors), if `field0 >= lbl_8029D884(0.8) * field4`,
 * recomputes `field_0x4c` as `(field4 - field0) / (lbl_8029D888(0.2) * field4)`.
 * Always returns 1. Real struct/field names are unconfirmed.
 * Address-contiguous with fn_8004F6A4 above, fused into this file.
 *
 * True 100%.
 */
extern f32 lbl_8029D884;
extern f32 lbl_8029D888;

s32 fn_8004F704(void *self, void *data) {
    f32 *f = (f32 *) data;

    if (f[0] >= lbl_8029D884 * f[1]) {
        *(f32 *) ((u8 *) data + 0x4c) = (f[1] - f[0]) / (lbl_8029D888 * f[1]);
    }
    return 1;
}
