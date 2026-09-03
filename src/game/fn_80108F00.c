#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80108F00
 * @note Size: 0x34
 *
 * TRUE 100% - confirmed via raw_bytes_match (objdiff-cli's side-by-side
 * display shows 2 branch-offset "mismatches" that are display artifacts
 * only, since this .o isn't linked yet). Returns fn_8010CE38()'s +0x4
 * byte field if the call returns non-NULL, else 0. Real struct/field
 * names unconfirmed, no caller found yet.
 */
void *fn_8010CE38(void);                            /* extern, still undecompiled */

u8 fn_80108F00(void) {
    void *temp_r3;

    temp_r3 = fn_8010CE38();
    if (temp_r3 != NULL) {
        return M2C_FIELD(temp_r3, u8 *, 4);
    }
    return 0U;
}
