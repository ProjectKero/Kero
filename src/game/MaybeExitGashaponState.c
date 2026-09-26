#include <dolphin/types.h>
#include "game/MaybeInitGashaponState.h"
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/MaybeExitGashaponState.h"
#include "game/PoolNodeList.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/MaybeResetScene.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/game.h"

/**
 * @note Address: 0x80072D08
 * @note Size: 0x74
 * @note Match: 99.66% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler: mutes the ambient sound
 * channel, clears pad slot 1's own flags, releases the state's own
 * +0x14 pool-node child (if any) via MaybeReleasePoolNode, releases
 * the state's own +0x400 object-pool chain via
 * MaybeReleaseObjectPoolNodes, resets the scene, frees the
 * whole state blob via GameHeapFree, and clears the state pointer.
 *
 * NonMatching, 2/29 insns (raw_bytes_match): same confirmed
 * `g_scene->actorPool`-into-r3-vs-r5 call-argument register
 * tiebreak as game/FinishHitReaction.c's MaybeFinishHitReaction (see
 * that file's own doc comment) - not reachable via source reordering.
 */
void MaybeExitGashaponState(void) {
    void *child;

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    child = *(void **) ((u8 *) g_gashaponState + 0x14);
    if (child != NULL) {
        MaybeReleasePoolNode((s32) g_scene->actorPool, child, g_scene);
    }
    MaybeReleaseObjectPoolNodes(g_scene, (u8 *) g_gashaponState + 0x400);
    MaybeResetScene(g_scene);
    GameHeapFree(g_gashaponState);
    g_gashaponState = NULL;
}
