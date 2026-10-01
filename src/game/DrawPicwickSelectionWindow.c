#include <dolphin/types.h>
#include "game/PicwickScreenData.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/DrawPicwickSelectionWindow.h"


/**
 * @note Address: 0x8005EE90
 * @note Size: 0x310
 * @note Match: 100.00% (fuzzy)
 *
 * Draws the Picwick screen's small selection window (render slot 6's
 * sheet): the nine-piece frame at (150, 150) to (482, 294), the title bar and
 * its two arrow pairs, then the entries (two of them when the byte at
 * state + 0x7DD is 2, three otherwise, the last one in a different spot) and
 * the prompt line under them (changeReturnPrompt for the two-entry window,
 * shopPrompt otherwise).
 */
void DrawPicwickSelectionWindow(void *state) {
    u8 *slot = (u8 *) g_renderSlotHandleTable[6];
    ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;

    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
    SetTevPresetB(1);

    DrawQuadOffsetXY(&g_picwickBadgeRects[0], 1, 0x96, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[1], 1, 0x96, 0xCE, 0xB6, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[2], 1, 0x96, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[3], 1, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawQuadAtCorners(&g_picwickBadgeRects[4], 1, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawQuadAtCorners(&g_picwickBadgeRects[5], 1, 0xB6, 0x106, 0x1C2, 0x126);
    DrawQuadOffsetXY(&g_picwickBadgeRects[6], 1, 0x1C2, 0x96);
    DrawQuadAtCorners(&g_picwickBadgeRects[7], 1, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[8], 1, 0x1C2, 0x106);
    DrawQuadOffsetXY(&g_picwickBadgeRects[9], 1, 0x11E, 0x9C);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0xF7, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[10], 1, 0x164, 0x9A);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0xE0, 0xA1);
    DrawQuadOffsetXY(&g_picwickBadgeRects[11], 1, 0x181, 0xA1);

    if (*(u8 *) ((u8 *) state + 0x7DD) == 2) {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xE1);
    } else {
        DrawQuadOffsetXY(&g_picwickBadgeRects[12], 1, 0xB9, 0xC9);
        DrawQuadOffsetXY(&g_picwickBadgeRects[13], 1, 0xB9, 0xE1);
        DrawQuadOffsetXY(&g_picwickBadgeRects[14], 1, 0xB9, 0xF9);
    }

    SetFontAtlas(0);
    if (*(u8 *) ((u8 *) state + 0x7DD) == 2) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->changeReturnPrompt, 0x1E6173FF);
        return;
    }
    DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->shopPrompt, 0x1E6173FF);
}
