#include <dolphin/types.h>
#include "game/fn_8008F928.h"

/**
 * @note Address: 0x8008F928
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Byte-identical twin of game/fn_80050F5C.c's own function (same
 * instruction sequence, confirmed via disasm) - accumulates a 2D delta
 * from `a`'s own +0x38/+0x40 (an x/z-style position pair) against `b`'s
 * own +0x0/+0x8 fields into `out`'s own +0x0/+0x8 fields: `out->0 +=
 * b->8 - a->0x40`, `out->8 -= b->0 - a->0x38`. Was previously
 * unclaimed; 4 real call sites confirmed (0x800885f0 and 3 siblings),
 * all themselves still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F928(void *a, void *b, void *out) {
    u8 *aB = (u8 *) a;
    u8 *bB = (u8 *) b;
    u8 *outB = (u8 *) out;
    f32 dz = *(f32 *) (bB + 0) - *(f32 *) (aB + 0x38);

    *(f32 *) (outB + 0) += *(f32 *) (bB + 8) - *(f32 *) (aB + 0x40);
    *(f32 *) (outB + 8) -= dz;
}

#include "game/fn_8008F95C.h"

extern const f32 lbl_8029E884; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern const f32 lbl_8029E878; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern const f32 lbl_8029E888; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern const f32 lbl_8029E88C; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern const f32 lbl_8029E87C; /* real .sdata2 float constant, real value/purpose unconfirmed. */

/**
 * @note Address: 0x8008F95C
 * @note Size: 0x38
 * @note Match: 100.00% (fuzzy)
 *
 * Fills `dst`'s own +0x40/+0x44/+0x48/+0x4c fields with 4 distinct
 * pooled float constants, and its own +0x50/+0x54/+0x58/+0x5c fields
 * with the SAME pooled float constant repeated 4 times. Callers also pass
 * the object they just gave fn_8008F928 and a scale (1.0f); neither is
 * read. Was previously
 * unclaimed, address-contiguous right after this file's own
 * fn_8008F928; 4 real call sites confirmed (0x80088600 and 3 siblings,
 * each immediately following one of fn_8008F928's own 4 call sites),
 * all themselves still fully unclaimed. Real struct/field names
 * unconfirmed - kept as raw offsets.
 */
void fn_8008F95C(void *owner, void *dst, f32 scale) {
    u8 *aB = (u8 *) dst;

    *(f32 *) (aB + 0x40) = lbl_8029E884;
    *(f32 *) (aB + 0x50) = lbl_8029E878;
    *(f32 *) (aB + 0x44) = lbl_8029E888;
    *(f32 *) (aB + 0x54) = lbl_8029E878;
    *(f32 *) (aB + 0x48) = lbl_8029E88C;
    *(f32 *) (aB + 0x58) = lbl_8029E878;
    *(f32 *) (aB + 0x4c) = lbl_8029E87C;
    *(f32 *) (aB + 0x5c) = lbl_8029E878;
}
