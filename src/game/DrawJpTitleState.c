#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawGradientQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawTiledScrollBackground.h"
#include "game/DrawJpTitleState.h"
#include "game/JpTitleState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"

extern TexturedRect lbl_8016D6A4[0xB];
extern TexturedRect lbl_8016D754[0x17];
extern const f32 lbl_8029E4E8;
extern const f32 lbl_8029E4EC;

/**
 * @note Address: 0x80081D94
 * @note Size: 0x41C
 * @note Match: 86.66% (fuzzy)
 *
 * Draws the JP title screen over the gradient backdrop with the scrolling
 * tiled background. Phases other than 5 show the main menu: the title banner
 * and three rows, the highlighted row drawn pulsed (its rectangle scaled about
 * its centre by lbl_8029E4EC) instead of from the plain row rectangles, then
 * the footer strip. Phase 5 shows the options menu: for each of the three
 * options the label and the on/off pair (the lit one chosen by the toggle),
 * the cursor bar at the highlighted option, and the three toggle markers.
 */
void DrawJpTitleState(JpTitleState *ctx) {
    TexturedRect *row;
    s32 i;

    DrawFullscreenGradientQuad(0xA7D7FFFF, 0x12F2D2FF);
    BindTextTexture(*(s32 *) ((u8 *) ctx + 0x24 + (ctx->phase == 5) * 0xC));
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

    if ((s32) ctx->phase != 5) {
        TexturedRect banner;

        DrawTiledScrollBackground(&lbl_8016D6A4[0], 1, ctx->wrapCounter, 0x80, 0x40);
        DrawQuad(&lbl_8016D6A4[1], 1);

        for (i = 0, row = &lbl_8016D6A4[0]; i < 3; i++, row++) {
            if (i == ctx->menuIndex) {
                TexturedRect *lit = &row[5];
                TexturedRect pulsed;
                f32 centerX = lbl_8029E4E8 * (f32) (lit->x0 + lit->x1);
                f32 centerY = lbl_8029E4E8 * (f32) (lit->y0 + lit->y1);

                pulsed.x0 = (s16) (lbl_8029E4EC * ((f32) lit->x0 - centerX) + centerX);
                pulsed.x1 = (s16) (lbl_8029E4EC * ((f32) lit->x1 - centerX) + centerX);
                pulsed.y0 = (s16) (lbl_8029E4EC * ((f32) lit->y0 - centerY) + centerY);
                pulsed.y1 = (s16) (lbl_8029E4EC * ((f32) lit->y1 - centerY) + centerY);
                pulsed.u0 = lit->u0;
                pulsed.v0 = lit->v0;
                pulsed.u1 = lit->u1;
                pulsed.v1 = lit->v1;
                DrawQuad(&pulsed, 1);
            } else {
                DrawQuad(&row[2], 1);
            }
        }

        DrawQuad(&lbl_8016D6A4[8], 1);
        banner = lbl_8016D6A4[9];
        banner.x1 = banner.x0 + 0x180;
        DrawQuad(&banner, 1);
        DrawQuad(&lbl_8016D6A4[10], 1);
        return;
    }

    DrawTiledScrollBackground(&lbl_8016D754[0], 1, ctx->wrapCounter, 0x70, 0x38);
    DrawQuad(&lbl_8016D754[1], 1);

    for (i = 0; i < 3; i++) {
        s32 lit = ctx->option[i] != 0;

        DrawQuad(&lbl_8016D754[2 + i], 1);
        DrawQuad(&lbl_8016D754[5 + i * 4 + lit], 1);
        DrawQuad(&lbl_8016D754[7 + i * 4 + (lit == 0)], 1);
    }

    DrawQuadOffsetY(&lbl_8016D754[20], 1, ctx->optionIndex * 0x28);
    DrawQuadOffsetXY(&lbl_8016D754[21], 1, ctx->option[0] != 0 ? 0x11E : 0x1B2, 0xA8);
    DrawQuadOffsetXY(&lbl_8016D754[21], 1, ctx->option[1] != 0 ? 0x11E : 0x1B2, 0xD0);
    DrawQuadOffsetXY(&lbl_8016D754[21], 1, ctx->option[2] != 0 ? 0x11E : 0x1B2, 0xF8);
    DrawQuad(&lbl_8016D754[22], 1);
}
