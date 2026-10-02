#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/RenderSlotExtraData.h"

/**
 * @note Address: 0x8004AD78
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Returns 0 if g_levelData's own +0x294 sub-struct pointer is NULL, or if
 * that sub-struct's own +0x74 sub-struct has a state byte (+0x7A) other than
 * 6; otherwise sets ctx's own +0x74 sub-struct's byte at +0x1F to 1 and
 * returns it (always 1). Takes DispatchActorHit's handler shape (target, mover,
 * moverPos) and reads only the target.
 */
s32 CheckAndMarkSlotFlag(Actor *target, Actor *mover, Vec *moverPos) {
    Actor *level = g_levelData->player;

    if (level == NULL) {
        return 0;
    }
    if (((RenderSlotExtraData *) level->extraData)->pose != 6) {
        return 0;
    }

    {
        u8 *slot = target->extraData;
        slot[0x1F] = 1;
        return slot[0x1F];
    }
}
