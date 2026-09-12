#include <dolphin/types.h>
#include "game/MaybeExitGashaponState.h"
#include "game/PoolNodeList.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C0E0; /* real Gashapon-state blob pointer, first of the 2 words game/OSInternalStateGap1a.c's own placeholder reservation (u8[0x8]) covers - only this first pointer word is used here */
extern void *g_actorManager;

/* Real 2-arg signature confirmed via this call site (called with (0, 0));
 * not yet independently landed. */
extern void MaybeSetAmbientSoundChannel(s32 a, s32 b);
/* Real 1-arg signature confirmed via this call site (called with a
 * literal slot index of 1); not yet independently landed. */
extern void ClearPadSlotFlags(s32 slot);

/**
 * @note Address: 0x80072D08
 * @note Size: 0x74
 * @note Match: 100%
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler: mutes the ambient sound
 * channel, clears pad slot 1's own flags, releases the state's own
 * +0x14 pool-node child (if any) via MaybeReleasePoolNode, releases
 * the state's own +0x400 object-pool chain via
 * MaybeReleaseObjectPoolNodes, resets the actor manager, frees the
 * whole state blob via GameHeapFree, and clears the state pointer.
 */
void MaybeExitGashaponState(void) {
    void *child;

    MaybeSetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    child = *(void **) ((u8 *) lbl_8029C0E0 + 0x14);
    if (child != NULL) {
        MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), child);
    }
    MaybeReleaseObjectPoolNodes((s32) g_actorManager, (u8 *) lbl_8029C0E0 + 0x400);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C0E0);
    lbl_8029C0E0 = NULL;
}
