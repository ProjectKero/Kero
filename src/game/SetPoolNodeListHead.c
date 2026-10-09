#include <dolphin/types.h>
#include "game/PoolNodeList.h"
#include "game/ReleasePoolNode.h"
#include "game/SetPoolNodeListHead.h"

/**
 * @note Address: 0x8012A4AC
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Sets the global g_poolNodeListHead to arg0 (see game/PoolNodeList.h
 * for its real type/address/confirmed identity - the root-Actor list
 * head). Sole caller is game/InitScene.c, passing
 * `g_scene+0x10`.
 */
void SetPoolNodeListHead(s32 arg0) {
    g_poolNodeListHead = (void **) arg0;
}
