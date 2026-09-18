#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80108F00
 * @note Size: 0x34
 * @note Match: 100%
 *
 * TRUE 100% (2026-09-04, raw_bytes_match against the retail passthrough
 * object - a prior "TRUE 100%" claim on this function had been false,
 * caught and re-flagged NonMatching earlier the same day at 6/15 words
 * differ). Real logic/control-flow/relocations were already correct -
 * returns fn_8010CE38()'s +0x4 byte field if the call returns non-NULL,
 * else 0. The apparent gap (retail's 0x10-byte stack frame vs this
 * compile's ABI-minimum 0x8-byte frame) was never a source bug: this
 * file sits in the "dolphin/si_samplingrate" lib block (GC/1.2.5n) for
 * address-contiguous link-order reasons only, sharing it with real SDK
 * files (SIBios.c/SISamplingRate.c) that genuinely need that version -
 * but this game/ function's own real compile unit used GC/2.7. Fixed
 * via a per-Object `mw_version="GC/2.7"` override in configure.py
 * (confirmed by direct A/B compile of this identical source under both
 * versions). Real struct/field names unconfirmed, no caller found yet.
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
