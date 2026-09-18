#include <dolphin/types.h>
#include "game/fn_801087D0.h"
#include "game/InvokeListEntryKinds0And1.h"

/**
 * @note Address: 0x80108984
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Transparent forwarding wrapper: `a` passes straight through unchanged
 * to fn_801087D0(a, 0, 0) then fn_801087D0(a, 1, 0), linking `a` into 2
 * of the 4 embedded doubly-linked-list entries that function dispatches
 * on by "kind" - same mechanism as game/InvokeListEntryKind2.c's own
 * single-kind counterpart.
 */
void InvokeListEntryKinds0And1(void *a) {
    fn_801087D0(a, 0, 0);
    fn_801087D0(a, 1, 0);
}
