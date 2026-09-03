#include <dolphin/types.h>
#include "game/game.h"

/**
 * @note Address: 0x8005AE28
 * @note Size: 0x34
 *
 * Sets RenderOptionCode RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C, "direct
 * shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0]",
 * see include/game/UIMessageUpdate.h) from the actor's own extra-data
 * (*(void**)((u8*)actor+0x74)) +0x21 byte. Always returns 1. No
 * decompiled `bl` caller found yet. True 100%. Graduated out of the
 * sweep pile.
 */
s32 MaybeSetActorExtraDataByteAsTevColor0(void *actor) {
    void *extraData = *(void **) ((u8 *) actor + 0x74);
    MaybeSetRenderOption(RENDER_OPTION_TEV_COLOR0_ALIAS, *(u8 *) ((u8 *) extraData + 0x21));
    return 1;
}
