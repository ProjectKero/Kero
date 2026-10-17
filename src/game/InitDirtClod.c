#include <dolphin/types.h>
#include <stddef.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/DirtClodExtraData.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/GetSceneTextureId.h"
#include "game/InitDirtClod.h"
#include "game/RenderPipeline.h"


/**
 * @note Address: 0x8008FDF4
 * @note Size: 0x70
 * @note Match: 100%
 *
 * Makes `ctx` a Dirt Clod (code 0x3C), waiting for the player. Its dust is
 * picked by the texture of `dustSource`, or the plain preset with none.
 * Returns `ctx`.
 */
void *InitDirtClod(void *ctx, void *dustSource) {
    DirtClodExtraData *sub;
    s32 result;

    InitCtxSubtypeAndAllocExtraData(ctx, ACTOR_CODE_DIRT_CLOD);
    sub = ((Actor *) ctx)->extraData;
    sub->state = 0;
    if (dustSource != NULL) {
        result = GetSceneTextureId(((Actor *) dustSource)->shapeIndex);
    } else {
        result = NO_TEXTURE;
    }
    sub->dustTexture = result;
    return ctx;
}
