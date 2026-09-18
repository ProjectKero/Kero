#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8007D69C.h"

extern u8 lbl_80263F10[0x238]; /* real 0x38-byte-stride record array, see game/DolphinRuntimeState.c's own extern */

/**
 * @note Address: 0x8007D69C
 * @note Size: 0x30
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap. Clears
 * the first 0x232 bytes of the shared lbl_80263F10 record array. Real
 * signature already confirmed via
 * game/ActorEventHandlerCluster_8002D488.c's own ForwardToFn8007D69C
 * (a transparent forward to this function).
 */
void fn_8007D69C(void) {
    memset(lbl_80263F10, 0, 0x232);
}
