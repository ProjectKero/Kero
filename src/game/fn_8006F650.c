#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/ConfigureSoundSource.h"

/**
 * @note Address: 0x8006F650
 * @note Size: 0x40
 * @note Match: 88%
 *
 * NonMatching, accepted - a 2-instruction r0-vs-r3 register tie-break
 * (raw_bytes_match: 2/16 words differ, both in the initial load+compare
 * of lbl_8029C0D8+0xC - retail picks r3, this compile picks r0 for a
 * value that's otherwise dead after the branch). Tried a separate local
 * variable, differently-typed comparisons, and inlining the field
 * access directly in the `if` - none changed MWCC's register choice.
 * Same plateau shared by the address-contiguous fn_8006F690 (game/
 * fn_8006F690.c)'s own opening block. If lbl_8029C0D8+0xC holds a
 * record pointer, releases its heap-owned resources via
 * FreeRecordHeapBuffers (game/FreeRecordHeapBuffers.c, formerly
 * fn_800BB074, confirmed true 100% - this is its only known caller)
 * and clears that field to NULL. Real struct/field names unconfirmed.
 */

void fn_8006F650(void) {
    void *temp_r31;

    temp_r31 = lbl_8029C0D8;
    if ((u32) M2C_FIELD(temp_r31, u32 *, 0xC) != 0U) {
        FreeRecordHeapBuffers(M2C_FIELD(temp_r31, void **, 0xC));
        M2C_FIELD(temp_r31, s32 *, 0xC) = 0;
    }
}
