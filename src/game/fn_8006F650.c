#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8006F650
 * @note Size: 0x40
 *
 * NonMatching, accepted - a 2-instruction r0-vs-r3 register tie-break
 * (raw_bytes_match: 2/16 words differ, both in the initial load+compare
 * of lbl_8029C0D8+0xC - retail picks r3, this compile picks r0 for a
 * value that's otherwise dead after the branch). Tried a separate local
 * variable, differently-typed comparisons, and inlining the field
 * access directly in the `if` - none changed MWCC's register choice.
 * Same plateau shared by the address-contiguous fn_8006F690 (game/
 * fn_8006F690.c)'s own opening block. If fn_800BB074() is destroying
 * the object at lbl_8029C0D8+0xC, clears that field to NULL. Real
 * struct/field names unconfirmed, no caller found yet.
 */
M2C_UNK fn_800BB074();                              /* extern */
extern void *lbl_8029C0D8;

void fn_8006F650(void) {
    void *temp_r31;

    temp_r31 = lbl_8029C0D8;
    if ((u32) M2C_FIELD(temp_r31, u32 *, 0xC) != 0U) {
        fn_800BB074();
        M2C_FIELD(temp_r31, s32 *, 0xC) = 0;
    }
}
