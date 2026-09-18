#include <dolphin/types.h>
#include "game/SetSharedBlobFieldTriple.h"

/* Same shared blob as game/SetSharedFloatField0x8.c's own +4/+8 f32
 * setters - this function copies 3 more raw words from `a` into its
 * +0xc/+0x10/+0x14 fields. Real struct/field names/types still
 * unconfirmed (a plain word copy, no float instructions involved, so
 * this doesn't independently confirm the target fields are floats). */
extern u8 lbl_8016D8C8[0x18];

/**
 * @note Address: 0x800830A8
 * @note Size: 0x24
 * @note Match: 94.78% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. Copies
 * `a`'s own +0x38/+0x3c/+0x40 fields into the shared lbl_8016D8C8 blob's
 * own +0xc/+0x10/+0x14 fields - see this file's own top comment.
 *
 * NonMatching, real logic 100% confirmed - 94.8% fuzzy. Retail loads
 * +0x38 then +0x3c into 2 registers before computing the destination
 * base address, then stores both once it's ready; hoisting both reads
 * into locals here reproduces that shape exactly EXCEPT retail's own
 * register choice for the 2 loads is swapped from what -O4 picks here
 * (tried both declaration orders, byte-identical either way - a genuine
 * register-allocation tie, not source-controllable). Not chased further.
 */
void SetSharedBlobFieldTriple(s32 a) {
    s32 v1 = *(s32 *) ((u8 *) a + 0x38);
    s32 v2 = *(s32 *) ((u8 *) a + 0x3c);

    *(s32 *) (lbl_8016D8C8 + 0xc) = v1;
    *(s32 *) (lbl_8016D8C8 + 0x10) = v2;
    *(s32 *) (lbl_8016D8C8 + 0x14) = *(s32 *) ((u8 *) a + 0x40);
}
