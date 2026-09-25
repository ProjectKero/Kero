#include <dolphin/types.h>
#include "game/fn_80032148.h"
#include "game/CollisionNode.h"
#include "game/ActorManager.h"

/**
 * @note Address: 0x80032148
 * @note Size: 0x68
 * @note Match: 93.27% (fuzzy)
 *
 * No-op if `a->0` (a CollisionNode*) is NULL. Otherwise stores `b`/`c`
 * into `a`'s own +0x74 extraData substruct's own +0x10/+0x14 float
 * fields, clears its own +0x18/+0x1a/+0x1c/+0x1e u16 fields, then
 * looks up `g_actorManager->shapeTable[node->shapeIndex + 1]`'s own +8
 * pointer field (the same "+1" shape-table indexing idiom already
 * confirmed in game/fn_800AFFB4.c) - if that entry's own +0xd byte is
 * 0 or 1, stores the entry pointer into extraData->0x20, otherwise
 * clears extraData->0x20 to 0. Was previously unclaimed; confirmed 1
 * real caller (game/ActorEventHandlerCluster_80028B24.c's
 * OpForwardIntTwoFloats4). Real struct/field names beyond the
 * confirmed CollisionNode/shapeTable offsets unconfirmed - kept as raw
 * offsets.
 */
void fn_80032148(s32 a, f32 b, f32 c) {
    u8 *ctx = (u8 *) a;
    CollisionNode *node = *(CollisionNode **) ctx;

    if (node != NULL) {
        u8 *extraData = *(void **) (ctx + 0x74);
        u8 *entry;

        *(f32 *) (extraData + 0x10) = b;
        *(f32 *) (extraData + 0x14) = c;
        *(u16 *) (extraData + 0x1c) = 0;
        *(u16 *) (extraData + 0x1e) = 0;
        *(u16 *) (extraData + 0x18) = 0;
        *(u16 *) (extraData + 0x1a) = 0;

        entry = *(u8 **) ((u8 *) g_actorManager->shapeTable + node->shapeIndex * 8 + 8);

        if (entry[0xd] == 0 || entry[0xd] == 1) {
            *(void **) (extraData + 0x20) = entry;
        } else {
            *(void **) (extraData + 0x20) = NULL;
        }
    }
}
