#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CornerShot.h"
#include "game/SetCornerShotBase.h"

/**
 * @note Address: 0x800830A8
 * @note Size: 0x24
 * @note Match: 100.00% (fuzzy)
 *
 * Sets the corner shot's base to `actor`'s position.
 */
void SetCornerShotBase(Actor *actor) {
    g_cornerShot.base = actor->pos;
}
