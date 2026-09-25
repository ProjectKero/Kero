#include <dolphin/types.h>
#include "game/fn_8004F678.h"
#include "game/SharedConstants.h"

extern void *g_levelData;

/**
 * @note Address: 0x8004F678
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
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
 * @note Match: 100% (fuzzy)
 *
 * Address-contiguous with the already-landed fn_8004F678.c/
 * fn_8004F858.c/fn_8004F884.c cluster (same `g_levelData->0x2A0`
 * "maybe absent" pointer, same +0x74 sub-object fn_8004F678.c already
 * operates on). If that sub-object exists, copies `arg0`'s own 3
 * leading words into its own +0x88/+0x8C/+0x90 fields, stores
 * `farg0`/lbl_8029D858/lbl_8029D85C into its own +0x44/+0x48/+0x50
 * float fields, clears bit 0x4 of its own +0x18 flags field, stores
 * `arg1` into its own +0xA0 field, and returns 1; returns 0 if the
 * sub-object is absent. Real struct/field names and function name
 * unconfirmed.
 */
extern f32 lbl_8029D85C;

/* Permuter-found register-allocation perturbations, needed to keep the
 * function above byte-exact - not confirmed to reflect retail's real
 * source shape. */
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
 * @note Match: 100% (fuzzy)
 *
 * If `field0 >= kPointEight * field4`, recomputes `field_0x4c`
 * as `(field4 - field0) / (kPointTwo * field4)`. Always
 * returns 1. Real struct/field names are unconfirmed.
 */
extern f32 kPointEight;
extern f32 kPointTwo;

s32 fn_8004F704(void *self, void *data) {
    f32 *f = (f32 *) data;

    if (f[0] >= kPointEight * f[1]) {
        *(f32 *) ((u8 *) data + 0x4c) = (f[1] - f[0]) / (kPointTwo * f[1]);
    }
    return 1;
}
