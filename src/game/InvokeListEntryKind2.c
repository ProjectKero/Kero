#include <dolphin/types.h>
#include "game/fn_801087D0.h"
#include "game/InvokeListEntryKind2.h"


/**
 * @note Address: 0x801089C8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Transparent forwarding wrapper: `a` passes straight through
 * unchanged to fn_801087D0(a, 2, 0), which dispatches on a 0-3 "kind"
 * selector into one of 4 embedded doubly-linked-list entries at fixed
 * offsets of `a`. Compiled with `mw_version="GC/2.7"` (see
 * configure.py) even though this file link-sorts into a GC/1.2.5n SDK
 * lib block for address-contiguous reasons only - this function's own
 * real compile unit used a different compiler version than its
 * neighbors.
 */
void InvokeListEntryKind2(void *a) {
    fn_801087D0(a, 2, 0);
}
