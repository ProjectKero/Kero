#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameState.h"
#include "game/GameStates_3.h"
#include "game/Message.h"
#include "game/MessageChannelParams.h"
#include "game/RenderPipelineState.h"
#include "game/SetSlotOption.h"
#include "game/SharedConstants.h"
#include "game/DrawChampionTurnIntro.h"

/* Binds `texture` for the next UI quad: alpha blended, the texture's color
 * and alpha taken as they are. */
static inline void BindBlendedUiTexture(s32 texture) {
    BindTextTexture(texture);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    FlushChannelState();
}

/* Texture coordinates of the digit atlas cell `c` columns along, in the
 * fixed-point units of FloatUvUvCorners (the cell is 4096 wide), written the
 * long way round as retail does. */
#define DIGIT_CELL_U0(c) ((s16) ((s32) ((c) << 0x14) / 256))
#define DIGIT_CELL_U1(c) ((s16) ((s32) ((((c) << 6) + 0x40) << 0xE) / 256))

/* Sets the corners of the atlas cell for digit `d`: the digits 1-4 and 5-8
 * are two rows of four cells, 9 and 0 start a third. */
static inline void SetDigitUv(FloatUvUvCorners *uv, s32 d) {
    if (d > 0 && d < 5) {
        s32 column = d - 1;

        uv->v0 = 0;
        uv->v1 = 0x1492;
        uv->u0 = DIGIT_CELL_U0(column);
        uv->u1 = DIGIT_CELL_U1(column);
    } else if (d > 0 && d < 9) {
        s32 column = d - 5;

        uv->v0 = 0x1492;
        uv->v1 = 0x2924;
        uv->u0 = DIGIT_CELL_U0(column);
        uv->u1 = DIGIT_CELL_U1(column);
    } else {
        s32 column = 0x40 & -((d == 0) & 1);

        uv->v0 = 0x2924;
        uv->v1 = 0x3DB6;
        uv->u0 = (s16) ((s32) (column << 0xE) / 256);
        uv->u1 = (s16) ((s32) ((column + 0x40) << 0xE) / 256);
    }
}

/**
 * @note Address: 0x8000DB20
 * @note Size: 0x66C
 *
 * The champion overlay's draw for state 6, the start of a turn (the state
 * SetupLevelStateTurn enters): a banner with the active player's portrait,
 * faded in and out by `ctx->0x8604` (up to 1 over its first second, back
 * down over the last one after 4), a number row that is the player's
 * `rec->0` turn count for turns below 8 (drawn as an atlas cell), and the
 * decimal digits of `ctx->0x2CC` (the bonus that counts down by 100 each
 * turn), least significant first, right to left.
 *
 * NonMatching: the base pointer and the rect copies are scheduled differently (retail keeps the layout blob base in one saved register and edits the stack copy in place).
 */
void DrawChampionTurnIntro(void *ctx_, void *rec_) {
    u8 *ctx = (u8 *) ctx_;
    u8 *rec = (u8 *) rec_;
    u8 *widgetBase = (u8 *) lbl_80164988;
    f32 fade = lbl_8029C9AC;
    f32 phase = *(f32 *) (ctx + 0x8604);
    u32 color;
    FloatUvRect rect;
    FloatUvRect *src;
    u16 bonus;
    u8 *digitRect;

    if (phase < fade) {
        fade = phase;
    } else if (phase > lbl_8029C9C4) {
        fade = lbl_8029C9F4 - phase;
    }
    color = (u8) (s32) (lbl_8029C9C0 * fade) | 0xFFFFFF00;

    BindTextTexture(*(s32 *) (ctx + 0x4A8));
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5);
    SetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
    SetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 1);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 4, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    SetVtxAttr(0, 0xB, 1, 1, 5, 0);
    FlushChannelState();
    src = (FloatUvRect *) (widgetBase + 0x390 + *(u16 *) (*(u8 **) (*(u8 **) (rec + 4) + 0x74) + 0x78) * 0x18);
    rect = *src;
    rect.x0 = lbl_8029C9F8;
    rect.y0 = lbl_8029C9FC;
    rect.x1 = lbl_8029CA00;
    rect.y1 = lbl_8029CA04;
    DrawColoredFloatUvRectQuad(&rect, color, lbl_8029C9AC);

    BindBlendedUiTexture(*(s32 *) (ctx + 0x49C));
    src = (FloatUvRect *) (widgetBase + 0x60 + 0x138);
    rect = *src;
    rect.x0 = lbl_8029CA08;
    rect.y0 = lbl_8029CA0C;
    rect.x1 = lbl_8029CA10;
    rect.y1 = lbl_8029CA14;
    DrawColoredFloatUvRectQuad(&rect, color, lbl_8029C9AC);

    if (rec[0] < 8) {
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4CC));
        DrawColoredFloatUvRectQuad((FloatUvRect *) (widgetBase + 0x18E0), color, lbl_8029C9AC);
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4B4));
        rect = *(FloatUvRect *) (widgetBase + 0x18E0 + 0x18);
        {
            u8 turn = rec[0];

            if (turn < 4) {
                rect.uv.corners.v0 = 0;
                rect.uv.corners.v1 = 0x1492;
                rect.uv.corners.u0 = DIGIT_CELL_U0(turn);
                rect.uv.corners.u1 = DIGIT_CELL_U1(turn);
            } else {
                s32 column = turn - 4;

                rect.uv.corners.v0 = 0x1492;
                rect.uv.corners.v1 = 0x2924;
                rect.uv.corners.u0 = DIGIT_CELL_U0(column);
                rect.uv.corners.u1 = DIGIT_CELL_U1(column);
            }
        }
        DrawColoredFloatUvRectQuad(&rect, color, lbl_8029C9AC);
    } else {
        BindBlendedUiTexture(*(s32 *) (ctx + 0x4B4));
    }

    bonus = *(u16 *) (ctx + 0x2CC);
    digitRect = widgetBase + 0x18E0 + 0x90;
    do {
        digitRect -= 0x18;
        rect = *(FloatUvRect *) digitRect;
        SetDigitUv(&rect.uv.corners, bonus % 10);
        DrawColoredFloatUvRectQuad(&rect, color, lbl_8029C9AC);
        bonus /= 10;
    } while (bonus > 0);
}
