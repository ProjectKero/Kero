#include <dolphin/types.h>
#include "game/fn_801087D0.h"
#include "game/ResetTimestampsAndInvokeListEntryKinds0And1.h"

extern s64 lbl_8029C5E8; /* real 64-bit OSTime-shaped "current time" global - see dsp/fn_80107990.c's own extern comment */

/**
 * @note Address: 0x80108920
 * @note Size: 0x64
 * @note Match: 100.00% (fuzzy)
 *
 * Stamps the current time (lbl_8029C5E8, a real 64-bit OSTime-shaped
 * global) into 2 separate 8-byte fields of `a` (+0x24 and +0x2c - the
 * same "last update time" field dsp/fn_80107990.c's own per-voice record
 * documents at +0x24:+0x28), re-reading the global fresh for each store
 * rather than caching it (matches retail's own real instruction
 * sequence). Then links `a` into 2 of the 4 embedded doubly-linked-list
 * entries via fn_801087D0(a, 0, 0)/fn_801087D0(a, 1, 0) - same mechanism
 * as game/InvokeListEntryKinds0And1.c's own no-timestamp counterpart.
 */
void ResetTimestampsAndInvokeListEntryKinds0And1(void *a) {
    *(s64 *) ((u8 *) a + 0x24) = lbl_8029C5E8;
    *(s64 *) ((u8 *) a + 0x2c) = lbl_8029C5E8;

    fn_801087D0(a, 0, 0);
    fn_801087D0(a, 1, 0);
}
