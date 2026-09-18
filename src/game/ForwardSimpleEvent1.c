#include <dolphin/types.h>
#include "game/fn_800A5F68.h"
#include "game/ForwardSimpleEvent1.h"


/**
 * @note Address: 0x800A5F44
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Forwards to fn_800A5F68 (real 8-arg signature - see game/fn_800A5F68.h),
 * passing `eventId` twice: once in its normal position and again as the 8th
 * argument.
 */
void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color) {
    fn_800A5F68(eventId, x, y, z, flag, data, color, eventId);
}
