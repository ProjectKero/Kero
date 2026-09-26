#include <dolphin/types.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/TextureCacheEntry.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/DrawGradientQuad.h"
#include "game/sweep_data/sweep_data_80166828.h"

/* Real size 0x3CC (symbols.txt) - much bigger than one TexturedRect (16
 * bytes), so this is only the first entry of a larger table; the rest is
 * unconfirmed/unused by this function. */

/**
 * @note Address: 0x800237E8
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * Boot-splash-screen counterpart of MaybeDrawLanguageSelectMenu
 * (game/LanguageSelectMenuDraw.c) - called from game/GameBoot.c's own stage-0
 * draw branch with the same renderCtx-shaped scratch buffer (texture ID at
 * +8, confirmed identical convention). Same render-state reset sequence
 * (gradient quad, texture bind, render options, channel params, Tev setup,
 * flush) but draws exactly one quad (from lbl_80166828) instead of the
 * language-menu's animated set - the static boot-splash background image.
 */
void MaybeDrawBootSplashBackground(TextureCacheEntry *cache) {
    MaybeDrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(cache->boundIndex);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetChannelParams(0, 9, 0, 1);
    SetChannelParams(2, 9, 0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad(&lbl_80166828[0], 0x64);
}
