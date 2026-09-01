#include <dolphin/types.h>
#include "game/game.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"

typedef struct TexturedRect {
    s16 x0, y0, x1, y1;
    s16 u0, v0, u1, v1;
} TexturedRect;
extern void DrawQuad(TexturedRect *rect, s16 depth);

extern void MaybeResetTevStage(s32 a);
extern void MaybeSetTevStageParam(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void MaybeFlushChannelState(void);
extern void MaybeDrawFullscreenGradientQuad(s32 colorTop, s32 colorBottom);

/* Real size 0x3CC (symbols.txt) - much bigger than one TexturedRect (16
 * bytes), so this is only the first entry of a larger table; the rest is
 * unconfirmed/unused by this function. */
extern TexturedRect lbl_80166828;

/**
 * @note Address: 0x800237E8
 * @note Size: 0xE4
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_800237E8_text.s).
 * Boot-splash-screen counterpart of MaybeDrawLanguageSelectMenu (game/
 * LanguageSelectMenuDraw.c) - called from game/GameBoot.c's own stage-0
 * draw branch with the same renderCtx-shaped scratch buffer (texture ID at
 * +8, confirmed identical convention). Same render-state reset sequence
 * (gradient quad, texture bind, render options, channel params, Tev setup,
 * flush) but draws exactly one quad (from lbl_80166828) instead of the
 * language-menu's animated set - the static boot-splash background image.
 * Not independently byte-diffed against retail yet.
 */
void MaybeDrawBootSplashBackground(void *renderCtx) {
    MaybeDrawFullscreenGradientQuad(0xFF, 0xFF);
    BindTextTexture(*(s32 *) ((u8 *) renderCtx + 8));
    MaybeSetRenderOption(0x1B, 0);
    MaybeSetRenderOption(0x13, 4);
    MaybeSetRenderOption(0x14, 5);
    MaybeSetChannelParams(0, 9, 0, 1);
    MaybeSetChannelParams(2, 9, 0, 1);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad(&lbl_80166828, 0x64);
}
