#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawVsArenaCharacterAndFrogSelect.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/VsArenaIcon.h"
#include "game/DrawVsArenaPromptBar.h"

/* The VS arena screens' UI data (game/sweep_data/sweep_data_8024B138.c): this
 * tab reaches its tables as byte offsets from lbl_802502B0. */
extern u8 lbl_802502B0[];

#define PORTRAIT_RECTS ((TexturedRect *) (lbl_802502B0 + 0xA8))
#define ENTRY_RECTS ((TexturedRect *) (lbl_802502B0 + 0x438))
#define SHOP_RECTS ((TexturedRect *) (lbl_802502B0 + 0x718))

/**
 * @note Address: 0x800C3A08
 * @note Size: 0x474
 * @note Match: 78.28% (fuzzy)
 *
 * Draws the SELECT A CHARACTER AND FROG tab of the VS arena setup (tab 3),
 * faded by that tab's glow. The x of each slot comes from a row of the table
 * at lbl_802502B0 + 0x418 picked by how many players have joined. For each
 * slot up to the joined count it draws the frame, the name plate and the
 * cell of its controller port; then, up to the player now picking, that
 * player's character portrait (from the sheet the character falls on, nine
 * to a sheet) and, up to the one now picking a frog, the frog; the arrows
 * beside the slot being picked in the character (3) and frog (4) states; and
 * the footer. While the menu is locked DrawVsArenaPromptBar draws over it.

 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaCharacterAndFrogSelect(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s16 *slotX = (s16 *) (lbl_802502B0 + 0x418 + joined * 8);
    s32 color = (u8) (s32) (lbl_8029EF18 * state->tabGlow[3].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&ENTRY_RECTS[0x23], 1, color);
    for (i = 0; i < joined + 1; i++) {
        s8 port = state->playerPadSlot[i];

        DrawColoredQuadOffset(&ENTRY_RECTS[0x24], 1, color, slotX[i] - 0x4C, 0x92);
        DrawColoredQuadOffset(&ENTRY_RECTS[i + 0x1D], 1, color, slotX[i] - 0x3B, 0x61);
        switch (port) {
        case 1: {
            s32 cell = 0x26;

            if (state->unk40 != 0) {
                cell = 0x2B;
            }
            DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x25], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x2F, 0x87);
            break;
        default:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[0x2A], 1, color, slotX[i] - 4, 0x54, slotX[i] + 0x3C, 0x87);
            break;
        }
    }

    for (i = 0; i <= (s8) state->charPickTurn; i++) {
        u8 character = state->characterCursor[i];

        icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[character / 9 + 9]);
        EnableBlendingB();
        BindTextTexture(icon->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&PORTRAIT_RECTS[0x12 + character], 1, color, slotX[i] - 0x50, 0xA2);
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[11]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    for (i = 0; i <= (s8) state->frogPickTurn; i++) {
        DrawColoredQuadOffset(&PORTRAIT_RECTS[0x26 + state->frogCursor[i]], 1, color, slotX[i] - 0x20, 0x14A);
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    if (state->unk55 == 3) {
        s32 turn = (s8) state->charPickTurn;

        DrawColoredQuadOffset(&ENTRY_RECTS[0x2C], 1, color, slotX[turn] - 0x45, 0xDC);
        DrawColoredQuadOffset(&ENTRY_RECTS[0x2D], 1, color, slotX[turn] + 0x2D, 0xDC);
    }
    if (state->unk55 == 4) {
        s32 turn = (s8) state->frogPickTurn;

        DrawColoredQuadOffset(&ENTRY_RECTS[0x2C], 1, color, slotX[turn] - 0x45, 0x15E);
        DrawColoredQuadOffset(&ENTRY_RECTS[0x2D], 1, color, slotX[turn] + 0x2D, 0x15E);
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x113, 0x1A6);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[3].active);
    }
}
