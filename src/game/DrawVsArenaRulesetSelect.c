#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawVsArenaRulesetSelect.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/VsArenaIcon.h"
#include "game/DrawVsArenaPromptBar.h"


/* The rect tables of the VS arena screens (game/sweep_data/sweep_data_8024B138.c). */
extern TexturedRect lbl_802506E8[0x2E];
extern TexturedRect lbl_802509C8[0x3B];

/**
 * @note Address: 0x800C2FC0
 * @note Size: 0x354
 * @note Match: 100% (fuzzy)
 *
 * Draws the ruleset page of the VS arena setup (tab 0), faded by that tab's
 * glow: the frame of the panel from the first icon sheet, then, from the
 * second, the highlight over the ruleset the player has picked (total score
 * or most holes won) with that ruleset's blurb below it. While the menu is
 * locked, DrawVsArenaPromptBar draws what is over the frame.
 */
void DrawVsArenaRulesetSelect(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (lbl_8029EF18 * state->tabGlow[0].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&lbl_802506E8[0], 1, color);
    DrawColoredQuadAtCorners(&lbl_802506E8[1], 1, color, 0x80, 0x140, 0x200, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[2], 1, color, 0x80, 0x120, 0x200, 0x140);
    DrawColoredQuadOffset(&lbl_802506E8[3], 1, color, 0x200, 0x120);
    DrawColoredQuadAtCorners(&lbl_802506E8[4], 1, color, 0x200, 0x140, 0x220, 0x180);
    DrawColoredQuadOffset(&lbl_802506E8[5], 1, color, 0x200, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[6], 1, color, 0x80, 0x180, 0x200, 0x1A0);
    DrawColoredQuadOffset(&lbl_802506E8[7], 1, color, 0x60, 0x180);
    DrawColoredQuadAtCorners(&lbl_802506E8[8], 1, color, 0x60, 0x140, 0x80, 0x180);
    DrawColoredQuadOffset(&lbl_802506E8[9], 1, color, 0x60, 0x120);
    if (state->ruleset != 0) {
        DrawColoredQuadOffset(&lbl_802506E8[10], 1, color, 0xE8, 0x98);
    } else {
        DrawColoredQuadOffset(&lbl_802506E8[11], 1, color, 0xD0, 0xDA);
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&lbl_802509C8[1], 1, color, 0x113, 0x1A4);
    if (state->ruleset != 0) {
        DrawColoredQuadAtCorners(&lbl_802509C8[3], 1, color, 0xBA, 0xD5, 0x1C6, 0x10F);
    } else {
        DrawColoredQuadAtCorners(&lbl_802509C8[2], 1, color, 0xD7, 0x93, 0x1A9, 0xCD);
    }

    SetFontAtlas(0);
    DrawMultilineText(0x6E, 0x131, 0x12, 0x1A, 1, (&g_activeVsSetupStringTable->vsRuleTotalScoreDesc)[state->ruleset], state->tabGlow[0].active | 0xFFFF0000 | 0xFF00);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[0].active);
    }
}
