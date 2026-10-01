#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/PicwickScreenData.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/DrawPicwickItemsTab.h"


/**
 * @note Address: 0x8005E240
 * @note Size: 0x4FC
 * @note Match: 92.95% (fuzzy)
 *
 * Draws the Picwick screen's ITEMS tab, faded by its accumulator at
 * state + 0x24: the tab's two header quads, then one icon per stocked item
 * the save slot holds (18 of them, the held item skipped and drawn after the
 * rest so it sits on top), each scaled about its animated centre and, for
 * the first 17, followed by its two-digit count placed from the grid
 * positions; then the up-to-five pending item markers that are moving; and
 * finally the name and description of the item under the cursor (the
 * stocked one in mode 2, the one in the held slot in mode 3).
 */
void DrawPicwickItemsTab(void *state_) {
    u8 *state = (u8 *) state_;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u32 color;
    s32 i;
    u8 *rec;
    u16 *pos;

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;
        u8 alpha = (u8) (s32) (kFrogGlowAlphaScale255 * *(f32 *) (state + 0x24));

        color = alpha | 0xFFFF0000;
        color |= 0xFF00;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    DrawColoredQuad(&g_picwickTabRects[5], 1, color);
    DrawColoredQuad(&g_picwickTabRects[0x28], 1, color);

    for (i = 0, rec = state, pos = g_picwickScreenData.gridPos; i < 0x12; i++, rec += 0x10, pos += 2) {
        u8 count = *((u8 *) saveSlot + 0x1E + i);

        if (count != 0 && i != state[0x7E1]) {
            u32 tens = count / 10;
            u32 ones = count % 10;
            s32 cx = (s32) (kFrogGlowHalfHeight24 + *(f32 *) (rec + 0x10C));
            s32 cy = (s32) (kFrogGlowHalfHeight24 + *(f32 *) (rec + 0x37C));
            s32 half = (s32) (kFrogGlowHalfHeight24 * *(f32 *) (rec + 0x5EC));

            DrawColoredQuadAtCorners(&g_picwickTabRects[i + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if (i < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, pos[0] + 0x37, pos[1] + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, pos[0] + 0x47, pos[1] + 0x14);
            }
        }
    }

    {
        u8 held = state[0x7E1];
        u8 count = *((u8 *) saveSlot + 0x1E + held);

        if (count != 0) {
            u8 *heldRec = state + held * 0x10;
            s32 cx = (s32) (kFrogGlowHalfHeight24 + *(f32 *) (heldRec + 0x10C));
            s32 cy = (s32) (kFrogGlowHalfHeight24 + *(f32 *) (heldRec + 0x37C));
            s32 half = (s32) (kFrogGlowHalfHeight24 * *(f32 *) (heldRec + 0x5EC));
            u32 tens = count / 10;
            u32 ones = count % 10;

            DrawColoredQuadAtCorners(&g_picwickTabRects[held + 0xB], 1, color, cx - half, cy - half, cx + half, cy + half);
            if ((s32) held < 0x11) {
                if ((s32) tens != 0) {
                    DrawColoredQuadOffset(&g_picwickTabRects[tens + 0x1D], 1, color, g_picwickScreenData.gridPos[held * 2] + 0x37, g_picwickScreenData.gridPos[held * 2 + 1] + 0x14);
                }
                DrawColoredQuadOffset(&g_picwickTabRects[ones + 0x1D], 1, color, g_picwickScreenData.gridPos[held * 2] + 0x47, g_picwickScreenData.gridPos[held * 2 + 1] + 0x14);
            }
        }
    }

    for (i = state[0x7E6], rec = state + i * 0x10; i < 5; i++, rec += 0x10) {
        u8 marker = state[0x7E8 + i];

        if (marker != 0 && (*(f32 *) (rec + 0x22C) != *(f32 *) (rec + 0x230) || *(f32 *) (rec + 0x49C) != *(f32 *) (rec + 0x4A0))) {
            DrawColoredQuadOffset(&g_picwickTabRects[marker + 0xA], 1, color, (s32) *(f32 *) (rec + 0x22C), (s32) *(f32 *) (rec + 0x49C));
        }
    }

    SetFontAtlas(0);
    if (state[0x7DF] == 2) {
        u8 item = *((u8 *) saveSlot + 0x19 + state[0x7E0]);

        if (item != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x15, 0, g_activeStockedItemTable[item - 1].name, *(u32 *) (state + 0x28) | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x15, 0, g_activeStockedItemTable[*((u8 *) saveSlot + 0x19 + state[0x7E0]) - 1].desc, *(u32 *) (state + 0x28) | 0x7D0000 | 0xFC00);
        }
    }
    if (state[0x7DF] == 3) {
        u8 held = state[0x7E1];

        if (*((u8 *) saveSlot + 0x1E + held) != 0) {
            DrawMultilineText(0x41, 0x174, 0x12, 0x17, 0, g_activeStockedItemTable[held].name, *(u32 *) (state + 0x28) | 0xFA420000 | 0x9500);
            DrawMultilineText(0x41, 0x189, 0x12, 0x17, 0, g_activeStockedItemTable[state[0x7E1]].desc, *(u32 *) (state + 0x28) | 0x7D0000 | 0xFC00);
        }
    }
}
