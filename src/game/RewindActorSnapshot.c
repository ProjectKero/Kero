#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/RewindSnapshotRing.h"
#include "game/AllocSnapshotRingSlot.h"
#include "game/ActorSnapshot.h"
#include "game/RewindActorSnapshot.h"

/**
 * @note Address: 0x800114F4
 * @note Size: 0xA4
 *
 * Clamps `rank` to at most `anim`'s own extraData->0x110 sub-object's
 * own +0x7E u16 field divided by 8, minus 1 (floored at 0), then calls
 * SaveActorSnapshot(g_levelData+0x7C0, anim, extraData), RewindSnapshotRing(clamped
 * rank + 1), and AllocSnapshotRingSlot() to pop a ring-buffer slot - if a slot
 * was available, forwards it to RestoreActorSnapshot(slot, anim, extraData) and
 * ORs flag bit 0x80 into extraData's own +0x0 flags word.
 *
 * Confirmed callers: game/AttractMode.c and
 * game/UpdateChampionSwingPhase.c (both `RewindActorSnapshot(anim, rank)`).
 *
 * @note Match: 100% (TRUE) - widening the +0x7E field's local from u16
 * to u32 at load time (keeping the `>>3` fully in the unsigned domain)
 * was needed to get retail's own `srwi` instead of a sign-extending
 * `srawi` for that shift.
 */
void RewindActorSnapshot(void *anim, s32 rank) {
    u8 *extraData = *(u8 **) ((u8 *) anim + 0x74);
    u8 *sub = *(u8 **) (extraData + 0x110);
    u32 raw = *(u16 *) (sub + 0x7E);
    s32 maxRank = (s32) (raw >> 3) - 1;
    void *slot;

    if (maxRank < 0) {
        maxRank = 0;
    }
    if (maxRank < rank) {
        rank = maxRank;
    }

    SaveActorSnapshot((ActorSnapshot *) ((u8 *) g_levelData + 0x7C0), (Actor *) anim, (RenderSlotExtraData *) extraData);
    RewindSnapshotRing(rank + 1);

    slot = AllocSnapshotRingSlot();
    if (slot != NULL) {
        RestoreActorSnapshot((ActorSnapshot *) slot, (Actor *) anim, (RenderSlotExtraData *) extraData);
        *(u32 *) extraData |= 0x80;
    }
}
