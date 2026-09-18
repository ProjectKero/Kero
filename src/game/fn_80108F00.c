#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80108F00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Returns fn_8010CE38's +0x4 byte field if the call returns non-NULL, else 0.
 * This file sits in the "dolphin/si_samplingrate" lib block (GC/1.2.5n) for
 * address-contiguous link-order reasons only, sharing it with real SDK files
 * (SIBios.c/SISamplingRate.c) that genuinely need that version - but this
 * game/ function's own real compile unit used GC/2.7, set via a per-Object
 * `mw_version="GC/2.7"` override in configure.py. Real struct/field names
 * unconfirmed.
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
