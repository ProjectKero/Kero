#include <dolphin/types.h>
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/RenderPipelineState.h"

/* Shared render/message-channel state blob, see game/RenderPipelineState.c's own
 * comment on g_renderState (the same object under a different alias) and
 * game/RenderEngine.c/game/MessageChannelParams.c for other sub-regions.
 * This function's own +0x1168 field is RenderState.messageTexCacheBase
 * (include/game/RenderPipelineState.h), accessed via a RenderState* cast -
 * re-verified byte-for-byte identical via raw_bytes_match after the
 * retype (a prior pass declined this exact conversion as "regression
 * risk, no new understanding"; empirically it doesn't regress). */
extern u8 lbl_8029A810[0x1420];

/* Real global "active font atlas" pointer - see include/game/Message.h's
 * FontAtlasContext for the full field-by-field derivation (this file's
 * own +0x1C read is the confirmed textureId field). Same global the
 * language-select and message-box text paths (game/LayoutTextLine.c,
 * game/Message.c) share. */
extern FontAtlasContext *g_activeFontAtlas;

/**
 * @note Address: 0x8009A8D8
 * @note Size: 0xD0
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8009A59C_text.s).
 * The text-specific render-state prep called right before DrawText in
 * MaybeDrawLanguageSelectMenu: looks up a cache slot via GetMessageTexCacheSlot (given
 * the render-state's +0x1168 field and the active text context's texture
 * ID) and invalidates it (-1), then configures 3 Tev stages and re-binds
 * the active text texture. The Tev values here match game/Message.c's own
 * text-setup block exactly - MaybeDrawLanguageSelectMenu's own inline Tev
 * setup (for its background quads) legitimately differs, since it's a
 * separate draw pass, not the same setup with a bug (see that file's own
 * comment on MaybeDrawFullscreenGradientQuad/this function). Not independently byte-diffed
 * against retail yet.
 */
void MaybeBindTextRenderState(void) {
    FontAtlasContext *ctx = g_activeFontAtlas;
    s32 *slot = (s32 *) GetMessageTexCacheSlot(((RenderState *) lbl_8029A810)->messageTexCacheBase, (s32) ctx->textureId);

    *slot = -1;

    MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeSetTevStageParam(0, 0xB, 1, 0, 1, 0);

    BindTextTexture((s32) ctx->textureId);

    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
}
