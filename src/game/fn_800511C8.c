#include <dolphin/types.h>
#include "game/fn_80069974.h"

#include "game/GetActorManagerTextureId.h"

extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */

/**
 * @note Address: 0x800511C8
 * @note Size: 0x98
 * @note Match: 100.00% (fuzzy)
 *
 * A 4-target variant of the already-landed game/InitTargetLockState.c's own
 * single-target `GetActorManagerTextureId(target->0x14)` pattern: for each of
 * 4 render-slot indices in `renderSlotIndices[]` (1-based indices into
 * `g_renderSlotHandleTable`), computes
 * `GetActorManagerTextureId(target->0x14)` and stores the result into
 * `ctx->0x74`'s own +0x2C/+0x2E/+0x30/+0x32 s16 fields. Then sets that same
 * sub-object's own +0x24 field to `arg1` (a real pointer, not a scalar - it's
 * also `fn_80069974`'s own first argument, i.e. `arg1`'s own +0x8 field is a
 * linked list `fn_80069974` searches), and calls `fn_80069974(arg1, 0x15)` -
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
        void *target = (void *) g_renderSlotHandleTable[*idx - 1];
        *(s16 *) (base + 0x10 + i * 2) = GetActorManagerTextureId(*(u16 *) ((u8 *) target + 0x14));
    }

    *(void **) (base + 8) = arg1;
    found = fn_80069974(arg1, 0x15);
    if (found != NULL) {
        *(void **) ((u8 *) *(void **) ((u8 *) found + 0x74) + 0x10) = base + 0x10;
    }
}
