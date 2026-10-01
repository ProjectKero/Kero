#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawVsArenaPromptBar.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/VsArenaIcon.h"

/* The VS arena screens' UI data (game/sweep_data/sweep_data_8024B138.c). */
extern TexturedRect lbl_80250358[0x39];

/**
 * @note Address: 0x800C4910
 * @note Size: 0x394
 * @note Match: 100% (fuzzy)
 *
 * Draws the button prompt bar the VS arena screens show while their menu is
 * locked: a nine-part frame, the two button icons on it and the prompt text,
 * "Select/OK/Return" or, with `itemShop`, "Select/Add-Remove/Done!" (the
 * frame's left icon column then sits a little further left and its last icon
 * is another). Every quad is drawn in `*color`; `textAlpha` is the text's
 * alpha, over a fixed color. The first argument is not read.
 */
void DrawVsArenaPromptBar(void *unused, s32 itemShop, s32 *color, u8 textAlpha) {
    ShapeRecord *icon;

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[8]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_80250358[0], 1, *color, 0x96, 0x96);
    DrawColoredQuadAtCorners(&lbl_80250358[1], 1, *color, 0x96, 0xCE, 0xB6, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[2], 1, *color, 0x96, 0x106);
    DrawColoredQuadAtCorners(&lbl_80250358[3], 1, *color, 0xB6, 0x96, 0x1C2, 0xCE);
    DrawColoredQuadAtCorners(&lbl_80250358[4], 1, *color, 0xB6, 0xCE, 0x1C2, 0x106);
    DrawColoredQuadAtCorners(&lbl_80250358[5], 1, *color, 0xB6, 0x106, 0x1C2, 0x126);
    DrawColoredQuadOffset(&lbl_80250358[6], 1, *color, 0x1C2, 0x96);
    DrawColoredQuadAtCorners(&lbl_80250358[7], 1, *color, 0x1C2, 0xCE, 0x1E2, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[8], 1, *color, 0x1C2, 0x106);
    DrawColoredQuadOffset(&lbl_80250358[9], 1, *color, 0x11E, 0x9C);
    DrawColoredQuadOffset(&lbl_80250358[10], 1, *color, 0xF7, 0x9A);
    DrawColoredQuadOffset(&lbl_80250358[10], 1, *color, 0x164, 0x9A);
    DrawColoredQuadOffset(&lbl_80250358[11], 1, *color, 0xE0, 0xA1);
    DrawColoredQuadOffset(&lbl_80250358[11], 1, *color, 0x181, 0xA1);
    if (itemShop != 0) {
        DrawColoredQuadOffset(&lbl_80250358[12], 1, *color, 0xB9, 0xC9);
        DrawColoredQuadOffset(&lbl_80250358[13], 1, *color, 0xB9, 0xE1);
        DrawColoredQuadOffset(&lbl_80250358[16], 1, *color, 0xB5, 0xF9);
    } else {
        DrawColoredQuadOffset(&lbl_80250358[12], 1, *color, 0xCB, 0xC9);
        DrawColoredQuadOffset(&lbl_80250358[13], 1, *color, 0xCB, 0xE1);
        DrawColoredQuadOffset(&lbl_80250358[14], 1, *color, 0xCB, 0xF9);
    }
    SetFontAtlas(0);
    if (itemShop != 0) {
        DrawMultilineText(0xE5, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectAddRemoveDonePrompt, textAlpha | 0x1E610000 | 0x7300);
        return;
    }
    DrawMultilineText(0xF7, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->selectOkReturnPrompt, textAlpha | 0x1E610000 | 0x7300);
}
