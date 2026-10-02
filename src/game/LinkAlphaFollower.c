#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/ApplyOwnerAlphaToDrawList.h"
#include "game/LinkAlphaFollower.h"
#include "game/RenderSlotFlags.h"

/**
 * @note Address: 0x80077EBC
 * @note Size: 0xB0
 * @note Match: 100% (fuzzy)
 *
 * Makes `follower` a follower of `owner`: gives it extra data if it has
 * none (code 0x3F), stores it at +0xC0 of the owner's extra data, moves it
 * to the owner's position, clears its 0x20000000 flag, sets 0x40 and makes
 * ApplyOwnerAlphaToDrawList its callback, keeping the owner at +0x1C of its
 * extra data. Does nothing if either is NULL.
 */
void LinkAlphaFollower(Actor *owner, Actor *follower) {
    if (owner != NULL && follower != NULL) {
        if (follower->extraData == NULL) {
            InitCtxSubtypeAndAllocExtraData(follower, ACTOR_CODE_3F);
        }
        if (follower->extraData != NULL) {
            *(Actor **) ((u8 *) owner->extraData + 0xC0) = follower;
            follower->pos = owner->pos;
            follower->flags &= ~0x20000000;
            follower->flags |= 0x40;
            ((Actor *) follower)->callback = (void *) ApplyOwnerAlphaToDrawList;
            *(Actor **) ((u8 *) follower->extraData + 0x1C) = owner;
        }
    }
}
