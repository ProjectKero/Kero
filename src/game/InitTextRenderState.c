#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/Message.h"
#include "game/LayoutTextLine.h"
#include "game/RenderPipelineState.h"
#include "game/MessageChannelParams.h"
#include "game/DrawEngineFlush.h"
#include "game/TevStageSetters.h"
#include "game/game.h"
#include "game/SetSlotOption.h"
#include "game/TextWindow.h"
#include "game/InitTextRenderState.h"
#include "game/UpdateTextScrollTimer.h"

extern FontAtlasContext *g_activeFontAtlas;

/* Pooled after this unit's subtitle strings, so it can't be a literal
 * until those strings live here too. */
const f32 lbl_8029F744 = 10.0f;

/**
 * @note Address: 0x800CE8A0
 * @note Size: 0x1CC
 * @note Match: 100% (fuzzy)
 *
 * Draws `window`'s laid-out subtitle lines at depth 10 with its font,
 * which also becomes the active font atlas.
 */
void InitTextRenderState(TextWindowState *window) {
    BindTextTexture(-1);
    g_activeFontAtlas = window->atlas;
    BindTextTexture(window->atlas->textureId);

    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 1);
    SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 8);

    SetSlotOption(0, SLOT_OPTION_REMAP_COLOR_CPREV_APREV, 2);
    SetChannelParams(0, 8, 1);
    SetChannelParams(2, 8, 1);
    SetTevOrder(0, 0, 0, 4);
    ClearVtxDesc(0);
    SetVtxAttr(0, GX_VA_POS, GX_DIRECT, GX_POS_XYZ, GX_F32, 0);
    SetVtxAttr(0, GX_VA_TEX0, GX_DIRECT, GX_TEX_ST, GX_S16, 14);
    SetVtxAttr(0, GX_VA_CLR0, GX_DIRECT, GX_CLR_RGBA, GX_RGBA8, 0);

    if (window->line1GlyphCount > 0) {
        DrawGlyphQuads(window->line1GlyphCount, window->line1Glyphs, &window->line1Params, -1, window->line1X,
                       window->line1Y, lbl_8029F744);
    }
    if (window->line2GlyphCount > 0) {
        DrawGlyphQuads(window->line2GlyphCount, window->line2Glyphs, &window->line2Params, -1, window->line2X,
                       window->line2Y, lbl_8029F744);
    }
}

/**
 * @note Address: 0x800CEA6C
 * @note Size: 0x188
 * @note Match: 100% (fuzzy)
 *
 * Advances `window`'s subtitle script to the video's tick count
 * (`frameCopyPending[2]`): before the current entry's start (or at the
 * end marker) nothing is shown; past its end the script moves to the
 * next entry; in between, the entry's lines are laid out once, each
 * centered in its line width.
 */
void UpdateTextScrollTimer(TextWindowState *window, s32 *frameCopyPending) {
    s32 lineWidth;
    TextScrollEntry *entry = window->script;
    s32 width1;
    s32 width2;

    if (entry == NULL) {
        return;
    }

    window->elapsedTicks = frameCopyPending[2];

    if (entry->startTick == 9999) {
        window->line2GlyphCount = 0;
        window->line1GlyphCount = 0;
        return;
    }

    if ((f32) window->elapsedTicks < (f32) entry->startTick) {
        window->line2GlyphCount = 0;
        window->line1GlyphCount = 0;
        return;
    }

    if ((f32) window->elapsedTicks < (f32) entry->endTick) {
        if (window->line1GlyphCount == 0 && window->line2GlyphCount == 0) {
            g_activeFontAtlas = window->atlas;

            lineWidth = window->line1Width;
            window->line1GlyphCount = LayoutTextLine(entry->line1, window->line1Glyphs, &window->line1Params, &width1);
            window->line1X = (lineWidth - width1) / 2;

            if (entry->line2 != NULL) {
                lineWidth = window->line2Width;
                window->line2GlyphCount =
                    LayoutTextLine(entry->line2, window->line2Glyphs, &window->line2Params, &width2);
                window->line2X = (lineWidth - width2) / 2;
            }
        }
    } else {
        window->script = entry + 1;
        window->line2GlyphCount = 0;
        window->line1GlyphCount = 0;
    }
}
