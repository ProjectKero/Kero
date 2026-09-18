#include <dolphin/types.h>
#include "game/AllocRenderSlotFromKey.h"
#include "game/SwitchAnimChannel.h"

/**
 * @note Address: 0x800ABFE0
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Forwards its own 2nd/3rd arguments (`b`, `c`) to
 * AllocRenderSlotFromKey(b, c) (game/AllocRenderSlotFromKey.c, part of
 * the separate 0x800B1E40-0x800B7B3C cluster), and on a non-NULL result
 * calls SwitchAnimChannel(result, 0) - the same finishing call used by
 * game/InitRenderSlotFromTemplate.c/SetTargetIdAndFlag.c. Own 1st
 * argument is dead (never read). Real struct/field names unconfirmed;
 * no caller found yet.
 */
void *fn_800ABFE0(void *unused, void *b, void *c) {
    void *result = AllocRenderSlotFromKey(b, (s32) c);

    if (result != NULL) {
        SwitchAnimChannel(result, 0);
    }
    return result;
}
