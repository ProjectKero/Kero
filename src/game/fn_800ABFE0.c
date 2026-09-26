#include <dolphin/types.h>
#include "game/AllocRenderSlotFromKey.h"
#include "game/SwitchAnimChannel.h"

/**
 * @note Address: 0x800ABFE0
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Forwards its own 2nd/3rd arguments (`b`, `c`) to AllocRenderSlotFromKey(b,
 * c) (game/AllocRenderSlotFromKey.c, part of the separate
 * 0x800B1E40-0x800B7B3C cluster), and on a non-NULL result calls
 * SwitchAnimChannel(result, 0) - the same finishing call used by
 * game/InitRenderSlotFromTemplate.c/SetTargetIdAndFlag.c. Own 1st argument is
 * dead (never read). Real struct/field names unconfirmed.
 */
void *fn_800ABFE0(void *unused, char **msfPath, char *name) {
    void *result = AllocRenderSlotFromKey(msfPath, name);

    if (result != NULL) {
        SwitchAnimChannel(result, 0);
    }
    return result;
}
