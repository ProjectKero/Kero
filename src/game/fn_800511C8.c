#include <dolphin/types.h>
#include "game/FindChildActorByType.h"

#include "game/GetSceneTextureId.h"
#include "game/DolphinRuntimeState.h"


/**
 * @note Address: 0x800511C8
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * A 4-target variant of the already-landed game/InitTargetLockState.c's own
 * single-target `GetSceneTextureId(target->0x14)` pattern: for each of
 * 4 render-slot indices in `renderSlotIndices[]` (1-based indices into
 * `g_actorTable`), computes
 * `GetSceneTextureId(target->0x14)` and stores the result into
 * `ctx->0x74`'s own +0x2C/+0x2E/+0x30/+0x32 s16 fields. Then sets that same
 * sub-object's own +0x24 field to `arg1` (a real pointer, not a scalar - it's
 * also `FindChildActorByType`'s own first argument, i.e. `arg1`'s own +0x8 field is a
 * linked list `FindChildActorByType` searches), and calls `FindChildActorByType(arg1, 0x15)` -
 * if it returns non-NULL, links the result's own `+0x74` sub-object's own
 * +0x10 field to point at the 4-slot array just filled in (a "register
 * observer" pattern). Real struct/field names and function name unconfirmed.
 */
void fn_800511C8(void *ctx, void *arg1, s32 *renderSlotIndices) {
    void *sub = *(void **) ((u8 *) ctx + 0x74);
    u8 *base = (u8 *) sub + 0x1C;
    s32 i = 0;
    s32 *idx = renderSlotIndices;
    void *found;

    for (; i < 4; i++, idx++) {
        Actor *target = g_actorTable[*idx - 1];
        *(s16 *) (base + 0x10 + i * 2) = GetSceneTextureId(target->param2);
    }

    *(void **) (base + 8) = arg1;
    found = FindChildActorByType(arg1, 0x15);
    if (found != NULL) {
        *(void **) ((u8 *) *(void **) ((u8 *) found + 0x74) + 0x10) = base + 0x10;
    }
}
