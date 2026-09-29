#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/InitActorExtraDataForCode1F.h"
#include "game/MTRandom.h"
#include "game/fn_80062300.h"

/**
 * @note Address: 0x80062804
 * @note Size: 0xA8
 * @note Match: 100% (fuzzy)
 *
 * Fills the extra data InitCtxSubtypeAndAllocExtraData has just allocated
 * for codes 0x1F and 0x42: a random phase (0 to 70 in tens) at +0x1C, the
 * node's position at +0x20 and scale at +0x30 to remember, +0x1E cleared;
 * then gives the node draw kind 9, flags 0x10200020 and the callback
 * fn_80062300.
 */
void InitActorExtraDataForCode1F(CollisionNode *node) {
    u8 *extra = (u8 *) node->extraData;

    *(s16 *) (extra + 0x1C) = (MTRandomSmall() & 7) * 10;
    *(Vec *) (extra + 0x20) = node->pos;
    *(Vec *) (extra + 0x30) = node->scale;
    extra[0x1E] = 0;
    node->drawKind = 9;
    node->flags |= 0x10200020;
    ((Actor *) node)->callback = (void *) fn_80062300;
}
