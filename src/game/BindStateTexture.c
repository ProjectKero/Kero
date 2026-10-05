#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorType58ExtraData.h"
#include "game/Message.h"
#include "game/BindStateTexture.h"

/**
 * @note Address: 0x8008EBAC
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Binds texture0 or texture1 of the actor's ActorType58ExtraData depending
 * on its unk28 byte, via BindTextTexture. Always returns 1.
 */
BOOL BindStateTexture(Actor *ctx, void *item) {
    ActorType58ExtraData *slot = ctx->extraData;

    if (slot->unk28 == 0) {
        BindTextTexture(slot->texture0);
    } else {
        BindTextTexture(slot->texture1);
    }
    return 1;
}
