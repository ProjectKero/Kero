#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/SetPoolNodeListHead.h"

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 *
 * Sets the global g_poolNodeListHead to arg0 (see game/PoolNodeList.h
 * for its real type/address/confirmed identity - the root-Actor list
 * head). Sole caller is game/InitActorManager.c, passing
 * `g_actorManager+0x10`. True 100%. Graduated out of the sweep pile.
 */
void MaybeSetPoolNodeListHead(s32 arg0) {
    g_poolNodeListHead = (void **) arg0;
}
