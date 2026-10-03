#include <dolphin/types.h>
#include "game/DrawEngineFlush.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawResultsPromptPopup.h"
#include "game/Message.h"
#include "game/PadTriggerPopup.h"
#include "game/RenderPipelineState.h"
#include "game/ResultsScreenContext.h"
#include "game/sweep_data/sweep_data_8016A5F8.h"

TexturedRect g_resultsRects[16] = {
    { 70, 40, 570, 80, 0, 9557, 16000, 11264 },
    { 409, 382, 601, 438, 4096, 11264, 10240, 13653 },
    { 494, 401, 510, 421, 10240, 11264, 10752, 12117 },
    { 53, 352, 157, 400, 0, 11264, 3328, 13312 },
    { 53, 352, 157, 400, 0, 13312, 3328, 15360 },
    { 0, 0, 192, 80, 10240, 12288, 16384, 15701 },
    { 152, 403, 184, 443, 0, 0, 1024, 1706 },
    { 31, 403, 63, 443, 0, 0, 1024, 1706 },
    { 433, 403, 465, 443, 0, 0, 1024, 1706 },
    { 0, 403, 32, 443, 0, 0, 1024, 1706 },
    { 248, 403, 280, 443, 0, 0, 1024, 1706 },
    { 476, 403, 508, 443, 0, 0, 1024, 1706 },
    { 7, 403, 39, 443, 0, 0, 1024, 1706 },
    { 149, 403, 181, 443, 0, 0, 1024, 1706 },
    { 339, 403, 371, 443, 0, 0, 1024, 1706 },
    { 505, 403, 537, 443, 0, 0, 1024, 1706 },
};

/**
 * @note Address: 0x8006EF64
 * @note Size: 0x170
 * @note Match: 89.18% (fuzzy)
 *
 * The owner hook of the results screen's prompt popup (see
 * UpdateResultsPopupPhase), which takes over the popup's drawing (op 3): one
 * backdrop row per item, the highlighted item's row drawn from the lit
 * rectangle, then the first two items' texts at fixed spots in the lit or plain
 * colour. Ops 1 and 2 (and anything else) do nothing and let the popup carry
 * on; drawing reports itself handled.
 */
s32 DrawResultsPromptPopup(PadTriggerPopupRecord *record, s32 op, s32 arg) {
    switch (op) {
    case 3: {
        s32 i;
        s32 y;
        PadTriggerPopupItem *item;

        BindTextTexture(g_resultsScreenContext->texCache[0].boundIndex);
        SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
        ClearVtxDesc(0);
        SetVtxAttr(0, 9, 1, 1, 3, 0);
        SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
        FlushChannelState();
        for (i = 0, y = 0, item = record->items; i < record->itemCount; i++, y += 0x28, item++) {
            if (item->flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) {
                DrawQuadOffsetY(&g_resultsRects[3], 3, y);
            } else {
                DrawQuadOffsetY(&g_resultsRects[4], 3, y);
            }
        }
        SetFontAtlas(0);
        BindTextTexture(-1);
        DrawTextLineById(0x4C, 0x16C, record->items[0].text, (record->items[0].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        DrawTextLineById(0x51, 0x194, record->items[1].text, (record->items[1].flags & PAD_TRIGGER_POPUP_ITEM_HIGHLIGHTED) ? 0x78FF : 0x49FF);
        return 1;
    }
    case 2:
        return 0;
    default:
        return 0;
    }
}
