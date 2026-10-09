#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ElevatorExtraData.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/BindElevatorFace.h"

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Draw callback of an Elevator: binds its waiting face (texture0) in state
 * 0 and its busy face (texture1) otherwise. Always returns 1.
 */
BOOL BindElevatorFace(Actor *ctx, void *item) {
    ElevatorExtraData *slot = ctx->extraData;

    if (slot->state == 0) {
        BindTextTexture(slot->texture0);
    } else {
        BindTextTexture(slot->texture1);
    }
    return 1;
}
