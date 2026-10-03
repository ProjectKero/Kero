#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SetResultsWidgetText.h"
#include "game/WidgetRecord.h"
#include "game/sweep_data/sweep_data_8016A5F8.h"
#include "game/ResultsScreenContext.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x8006F550
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * If the results screen has a widget, moves its typewriter cursor to
 * (`col`, `row`), clears flags bit 0x200 and gives it `text`. Called from
 * OpForwardActorInitValueWithResolvedOffset
 * (game/ActorEventHandlers_80025B9C.c). Retail re-reads `context->widget`
 * for every access.
 */
void SetResultsWidgetText(s32 col, s32 row, char *text) {
    ResultsScreenContext *context = g_resultsScreenContext;

    if (context->widget != NULL) {
        context->widget->col = col;
        context->widget->row = row;
        context->widget->flags &= ~0x200;
        SetWidgetRecordText(context->widget, text);
    }
}

/**
 * @note Address: 0x8006F5A4
 * @note Size: 0xAC
 * @note Match: 100.00% (fuzzy)
 *
 * A results screen widget's tick (WidgetRecord::tickFn): in mode 3 (draw)
 * sets the record's 0x800 flag and draws the results screen's quad 5 with
 * the first cached text texture.
 *
 * Phase 2 has an explicit empty case: retail's compare tree
 * (`beq case; bge end; b end`) has the leftover `bge` of a lower case
 * label whose body was empty. Which phase it was is inferred, not seen.
 */
s32 TickResultsQuadWidget(void *self, s32 mode, u32 dtBits) {
    WidgetRecord *record = self;

    switch (mode) {
    case 2:
        break;
    case 3:
        record->flags |= 0x800;
        BindTextTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(0x18, 1);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 3, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        FlushChannelState();
        DrawQuad(&g_resultsRects[5], 1);
        break;
    }
    return 0;
}
