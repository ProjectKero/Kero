#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawResultsScreen.h"
#include "game/GetScaleRecordType.h"
#include "game/LevelTransitionParams.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/ResultsScreenContext.h"
#include "game/SaveSlotState.h"
#include "game/SharedConstants.h"
#include "game/TevStageSetters.h"
#include "game/fn_800A1BE0.h"
#include "game/sweep/IsScaleRecordActive.h"
#include "game/sweep_data/sweep_data_8016A5F8.h"

/**
 * @note Address: 0x8006F0D4
 * @note Size: 0x47C
 *
 * Draws the results screen's own pieces, each by its phase and the context's
 * `flags` (bit 2: the banner; bit 8: the money counter and the award; bits 1
 * and 2: the score tally):
 *  - the banner rectangle;
 *  - the money counter, in phases 2, 6 (from its third frame, once there is a
 *    winner) and 7: the save slot's money plus the tally's, at most 999999,
 *    as up to six digits drawn right to left from x 60 in steps of 12;
 *  - in the other phases the score tally, one row per player (the rectangle
 *    row picked by the player count), six digit columns each. A settled digit
 *    is drawn whole; a rolling one is two quads, the digit going out and the
 *    next one coming in, each cut by the roll and slid vertically;
 *  - the award icons of the players' scale records, then (phase 6, flag 8)
 *    the award picture from the second texture.
 *
 * NonMatching: retail reaches all the results rectangles and award
 * rectangles through one base address (lbl_8016C3C0, kept in a stack slot)
 * and holds the address of every field of the tally rectangle in its own
 * callee-saved register (18 of them), which this compile does not.
 */
void DrawResultsScreen(ResultsScreenContext *ctx) {
    s32 player;
    s32 i;

    BindTextTexture(ctx->texCache[0].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    ClearVtxDesc(GX_VTXFMT0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_S16, 0);
    SetVtxAttr(GX_VTXFMT0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    FlushChannelState();
    if (ctx->flags & 4) {
        DrawQuad(&g_resultsRects[0], 1);
    }

    switch (ctx->phase) {
    case 6:
        if (!(ctx->phaseEntered > 2 && ctx->unk13D4Hi >= 0)) {
            break;
        }
    case 7:
    case 2:
        if (ctx->flags & 8) {
            s32 money;
            s32 x;

            DrawQuad(&g_resultsRects[1], 1);
            money = g_currentSaveSlot->money + ctx->moneyCounter;
            if (money > 999999) {
                money = 999999;
            }
            x = 60;
            do {
                DrawQuadOffsetXU(&g_resultsRects[2], 1, x, (s16) ((money % 10 << 18) / 512));
                x -= 12;
                money /= 10;
            } while (money > 0);
        }
        break;
    default:
        if (ctx->flags & 3) {
            s32 rowBase;

            for (player = 0; player < g_levelTransitionParams.playerCount; player++) {
                TexturedRect *rect;
                s32 column;

                switch (g_levelTransitionParams.playerCount) {
                case 1:
                    rowBase = 6;
                    break;
                case 2:
                    rowBase = 7;
                    break;
                case 3:
                    rowBase = 9;
                    break;
                case 4:
                    rowBase = 12;
                    break;
                }
                rect = &g_resultsRects[rowBase + player];
                for (column = 0; column < 6; column++) {
                    ScoreDigit *digit = &ctx->tally[player][column];

                    if (digit->cur != 0xFF || digit->next != 0xFF) {
                        f32 roll = digit->roll;

                        if (kFloatZero == roll && digit->cur != 0xFF) {
                            DrawQuadOffsetXU(rect, 1, (4 - column) * 24, (s16) ((digit->cur << 19) / 512));
                        } else {
                            s32 dx = (4 - column) * 24;
                            TexturedRect quad;
                            s32 half;
                            s32 slide;
                            s32 shift;

                            quad.x0 = rect->x0 + dx;
                            slide = (s32) (-40.0f * roll);
                            quad.x1 = rect->x1 + dx;
                            shift = slide << 14;
                            for (half = 0; half < 2; half++) {
                                u8 value = (&digit->cur)[half];

                                if (value != 0xFF) {
                                    s32 du = (value << 19) / 512;

                                    quad.u0 = rect->u0 + (s16) du;
                                    quad.u1 = rect->u1 + (s16) du;
                                    if (slide <= 0) {
                                        quad.y1 = rect->y1 + slide;
                                        quad.v1 = rect->v1;
                                        quad.y0 = rect->y0;
                                        quad.v0 = rect->v0 - shift / 384;
                                    } else {
                                        quad.y1 = rect->y1;
                                        quad.y0 = rect->y0 + slide;
                                        quad.v0 = rect->v0;
                                        quad.v1 = rect->v1 - shift / 384;
                                    }
                                    if (quad.v0 < quad.v1) {
                                        DrawQuad(&quad, 1);
                                    }
                                }
                                shift += 0xA0000;
                                slide += 40;
                            }
                        }
                    }
                }
            }
        }
        break;
    }

    for (i = 0; i < 4; i++) {
        if (IsScaleRecordActive(ctx->scaleRecords[i]) != 0) {
            fn_800A1BE0(ctx->scaleRecords[i], &ctx->texCache[0], &g_resultsAwardUvs[GetScaleRecordType(ctx->scaleRecords[i]) - 0xF], 1, 1.0f);
        }
    }
    if (ctx->phase == 6 && (ctx->flags & 8)) {
        BindTextTexture(ctx->texCache[1].boundIndex);
        FlushChannelState();
        DrawQuad(&g_resultsAwardRect, 1);
    }
}
