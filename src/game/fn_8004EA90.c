#include <dolphin/types.h>
#include "game/fn_8004EA90.h"

extern f32 lbl_80263AF0[]; /* real .bss float-typed struct, size 0x38 -
                             * real record shape confirmed via symbols.txt
                             * but real field types past this function's
                             * own u32 stores unconfirmed - kept as raw
                             * float-array offsets. */
extern f32 lbl_8029D5B0; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern f32 lbl_8029D5B4; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern f32 lbl_8029D5B8; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern f32 lbl_8029D5BC; /* real .sdata2 float constant, real value/purpose unconfirmed. */
extern f32 lbl_8029D5C0; /* real .sdata2 float constant, real value/purpose unconfirmed. */

/**
 * @note Address: 0x8004EA90
 * @note Size: 0x58
 * @note Match: 100.00% (fuzzy)
 *
 * Initializes the fixed global record `lbl_80263AF0` (not a passed
 * pointer): fills its own +0x0/+0x4/+0x8 float fields with the same
 * pooled constant (lbl_8029D5C0), +0xc/+0x10/+0x14/+0x18 with 4
 * distinct pooled constants, stores `a`/`b`/`c`/`d`/`e` (raw s32) into
 * its own +0x1c/+0x20/+0x24/+0x28/+0x2c fields, and `g`/`f` into its
 * own +0x30/+0x34 float fields. Was previously unclaimed; no real
 * caller independently confirmed. Real struct/field names beyond the
 * confirmed lbl_80263AF0 symbol unconfirmed - kept as raw offsets.
 */
void fn_8004EA90(s32 a, s32 b, s32 c, s32 d, s32 e, f32 f, f32 g) {
    u8 *rec = (u8 *) lbl_80263AF0;

    *(f32 *) (rec + 0xc) = lbl_8029D5B0;
    *(f32 *) (rec + 0x10) = lbl_8029D5B4;
    *(f32 *) (rec + 0x14) = lbl_8029D5B8;
    *(f32 *) (rec + 0x18) = lbl_8029D5BC;
    *(f32 *) (rec + 0x0) = lbl_8029D5C0;
    *(f32 *) (rec + 0x4) = lbl_8029D5C0;
    *(f32 *) (rec + 0x8) = lbl_8029D5C0;
    *(s32 *) (rec + 0x1c) = a;
    *(s32 *) (rec + 0x20) = b;
    *(s32 *) (rec + 0x24) = c;
    *(s32 *) (rec + 0x28) = d;
    *(s32 *) (rec + 0x2c) = e;
    *(f32 *) (rec + 0x34) = f;
    *(f32 *) (rec + 0x30) = g;
}
