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
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler - see game/GameStates.c's
 * own dispatch-table entry. Mutes the ambient sound channel, clears pad
 * slot 1's own flags, releases the state's own +0x14 pool-node child (if
 * any) via MaybeReleasePoolNode, releases the state's own +0x400 object-
 * pool chain via MaybeReleaseObjectPoolNodes, resets the actor manager,
 * frees the whole state blob via GameHeapFree, and clears the state
 * pointer - the standard "GameHeapFree(ptr); ptr = 0;" idiom.
 *
 * NonMatching, 17/37 real word diffs, all one root cause: retail spills
 * `state`/`child` into 2 real callee-saved registers (r31/r30, a real
 * 2-word-bigger stack frame with matching save/restore) and keeps them
 * live across every call in the function, while this compile re-reads
 * `lbl_8029C0E0`/re-derives `child` fresh from the .sbss global at each
 * use site instead of spilling. Both are logically identical, real
 * values match throughout - a pure MWCC register-allocation cost-model
 * choice, not a logic/structure bug. Tried: reversing the 2 locals'
 * declaration order (zero effect on the output, confirmed byte-for-
 * byte identical either way) - this is NOT a declaration-order-lever
 * case. A permuter run is the honest next step to actually close this,
 * not further hand-guessing at C-level restructuring.
 */
void MaybeExitGashaponState(void) {
    void *state = lbl_8029C0E0;
    void *child = *(void **) ((u8 *) state + 0x14);

    MaybeSetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    if (child != NULL) {
        MaybeReleasePoolNode(*(s32 *) ((u8 *) g_actorManager + 0x48), child);
    }
    MaybeReleaseObjectPoolNodes((s32) g_actorManager, (u8 *) state + 0x400);
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(state);
    lbl_8029C0E0 = NULL;
}
