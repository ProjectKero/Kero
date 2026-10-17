#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/SetPoolNodeListHead.h"

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 * @note Match: 100%
 *
 * Sets the global g_actorPool to `pool` (see game/PoolNodeList.h
 * for its real type/address/confirmed identity - the root-Actor list
 * head). Sole caller is InitScene, passing
 * `g_scene+0x10`.
 */
void SetActorPool(Actor **pool) {
    g_actorPool = pool;
}
