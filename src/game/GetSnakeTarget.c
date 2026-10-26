#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GetSnakeTarget.h"
#include "game/SnakeState.h"

/**
 * @note Address: 0x8004A698
 * @note Size: 0xC
 * @note Match: 100%
 *
 * Returns the snake's target actor, as a script value. Called only from
 * the script native OpGetSnakeTarget.
 */
s32 GetSnakeTarget(Actor *actor) {
    return (s32) ((SnakeExtraData *) actor->extraData)->state.target;
}
