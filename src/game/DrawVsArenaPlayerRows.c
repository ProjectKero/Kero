#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawVsArenaPlayerRows.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/VsArenaIcon.h"
#include "game/DrawVsArenaPromptBar.h"

/* The VS arena screens' UI data (game/sweep_data/sweep_data_8024B138.c): this
 * tab reaches its rect tables as byte offsets from lbl_802502B0, the first of
 * them at +0x438 (lbl_802506E8) and the second at +0x718 (lbl_802509C8), whose
 * last four words are the y of each player row. */
extern u8 lbl_802502B0[];

#define ENTRY_RECTS ((TexturedRect *) (lbl_802502B0 + 0x438))
#define SHOP_RECTS ((TexturedRect *) (lbl_802502B0 + 0x718))

/**
 * @note Address: 0x800C3314
 * @note Size: 0x354
 * @note Match: 79.15% (fuzzy)
 *
 * Draws the player rows of the VS arena setup (tab 1), faded by that
 * tab's glow: the header, then for each of the four rows its label and a
 * bar whose height follows the row's widget, and then for each row the
 * cells of the players up to it (a rect picked by the controller port the
 * player was given, the highlighted one while port 1 is taken in the
 * alternate state). While the menu is locked DrawVsArenaPromptBar draws over it.
 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaPlayerRows(VsArenaSetupState *state) {
    s32 color = (u8) (s32) (lbl_8029EF18 * state->tabGlow[1].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 *rowY;
    s32 row;
    s32 col;
    s32 y;

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadAtCorners(&ENTRY_RECTS[10], 1, color, 0x41, 0x25, 0xD7, 0x4E);
    DrawColoredQuadOffset(&ENTRY_RECTS[12], 1, color, 0xE7, 0x1D);

    rowY = (s32 *) &SHOP_RECTS[0x3A];
    for (row = 0; row < 4; row++) {
        s32 rowCenter = rowY[row];
        s32 half = (s32) (lbl_8029EF1C * state->widgets[row].current);

        DrawColoredQuadOffset(&ENTRY_RECTS[row + 0xD], 1, color, 0x40, rowCenter - 0x10);
        DrawColoredQuadAtCorners(&ENTRY_RECTS[row + 0x11], 1, color, 0xB4, rowCenter - half, 0xDC, rowCenter + half);
    }

    for (row = 0, y = 0x93; row < 4; row++, y += 0x50) {
        s32 top = y - 0x24;
        s32 bottom = y + 0x24;
        s32 cellColor = (u8) (s32) (lbl_8029EF18 * (state->tabGlow[1].value * (lbl_8029EEE4 * (state->widgets[row].current - lbl_8029EEB0) + lbl_8029EEE0))) | 0xFFFF0000 | 0xFF00;
        s32 x = 0x113;

        for (col = 0; col <= row; col++, x += 0x60) {
            s8 port = state->playerPadSlot[col];

            switch (port) {
            case 1: {
                s32 cell = 0x16;

                if (state->unk40 != 0) {
                    cell = 0x1B;
                }
                DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
            case 0:
            case 2:
            case 3:
            case 4:
                DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x15], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            default:
                DrawColoredQuadAtCorners(&ENTRY_RECTS[0x1A], 1, cellColor, x - 0x2C, top, x + 0x2C, bottom);
                break;
            }
        }
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[1].active);
    }
}
