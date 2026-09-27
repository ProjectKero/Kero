#include <dolphin/types.h>
#include "game/InitGashaponState.h"
#include "game/Scene.h"
#include "game/GameSystem.h"
#include "game/ExitGashaponState.h"
#include "game/PoolNodeList.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ResetScene.h"
#include "game/GameHeap.h"
#include "game/AmbientSoundChannel.h"
#include "game/game.h"

/**
 * @note Address: 0x80072D08
 * @note Size: 0x74
 * @note Match: 100.00% (fuzzy)
 *
 * GAME_STATE_GASHAPON (8)'s real exit handler: mutes the ambient sound
 * channel, clears pad slot 1's own flags, releases the state's own
 * +0x14 pool-node child (if any) via ReleasePoolNode, releases
 * the state's own +0x400 object-pool chain via
 * ReleaseObjectPoolNodes, resets the scene, frees the
 * whole state blob via GameHeapFree, and clears the state pointer.
 */
void ExitGashaponState(void) {
    void *child;

    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1);
    child = *(void **) ((u8 *) g_gashaponState + 0x14);
    if (child != NULL) {
        ReleasePoolNode(g_scene->actorPool, child);
    }
    ReleaseObjectPoolNodes(g_scene, (u8 *) g_gashaponState + 0x400);
    ResetScene(g_scene);
    GameHeapFree(g_gashaponState);
    g_gashaponState = NULL;
}
