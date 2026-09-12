#include <dolphin/types.h>

extern void *g_levelData;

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
 * NonMatching: real logic/control-flow/offsets confirmed via disasm
 * cross-check (branch structure matches after flipping to the
 * `if (outer != NULL) { ...; return 1; } return 0;` shape). 14/24 real
 * word diffs: retail computes `inner` into a fresh register (r6) while
 * keeping the leading pointer-load register (r5) free for the +0x88
 * word copy, and interleaves the two float-constant loads between the
 * three word stores; this compile reuses the leading register for
 * `inner` instead and schedules both constant loads back-to-back
 * before the first store. Tried reordering the source statements
 * (both individually and in the reverse read order) - the compiled
 * output was byte-identical regardless, confirming a pure register-
 * allocation/scheduling tie, not a source-level ordering issue. Not
 * chased further.
 */
extern f32 lbl_8029D858;
extern f32 lbl_8029D85C;

s32 fn_8004F6A4(void *arg0, s32 arg1, f32 farg0) {
    void *outer;
    u8 *inner;
    u16 flags;
    s32 w0, w1, w2;
    f32 a, b;

    outer = *(void **) ((u8 *) g_levelData + 0x2A0);
    if (outer != NULL) {
        inner = *(void **) ((u8 *) outer + 0x74);
        w0 = *(s32 *) arg0;
        w1 = *(s32 *) ((u8 *) arg0 + 4);
        a = lbl_8029D858;
        *(s32 *) (inner + 0x88) = w0;
        b = lbl_8029D85C;
        *(s32 *) (inner + 0x8C) = w1;
        w2 = *(s32 *) ((u8 *) arg0 + 8);
        *(s32 *) (inner + 0x90) = w2;

        *(f32 *) (inner + 0x44) = farg0;
        *(f32 *) (inner + 0x48) = a;

        flags = *(u16 *) (inner + 0x18);
        *(u16 *) (inner + 0x18) = flags & ~4;

        *(f32 *) (inner + 0x50) = b;
        *(s32 *) (inner + 0xA0) = arg1;
        return 1;
    }
    return 0;
}
