#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawVsArenaPlayerSlots.h"
#include "game/Message.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/SharedConstants.h"
#include "game/UpdateVsArenaSetupState.h"
#include "game/VsArenaIcon.h"
#include "game/DrawVsArenaPromptBar.h"

/* The VS arena screens' UI data (game/sweep_data/sweep_data_8024B138.c): this
 * tab reaches its rect tables as byte offsets from lbl_802502B0, the first of
 * them at +0x438 (lbl_802506E8) and the second at +0x718 (lbl_802509C8). */
extern u8 lbl_802502B0[];

#define ENTRY_RECTS ((TexturedRect *) (lbl_802502B0 + 0x438))
#define SHOP_RECTS ((TexturedRect *) (lbl_802502B0 + 0x718))

/**
 * @note Address: 0x800C3668
 * @note Size: 0x3A0
 * @note Match: 76.73% (fuzzy)
 *
 * Draws the player slots of the VS arena setup (tab 2), faded by that tab's
 * glow. The x of each slot comes from a row of the table at lbl_802502B0 +
 * 0x3F8 picked by how many players have joined (four s16 per row). The
 * background and one frame per slot (one more than have joined) go first,
 * then two highlights over the slot of the active cursor whose size follows
 * that slot's widget, and then in each slot the cell of the controller port
 * its player was given (the same rects as the player rows). While the menu is
 * locked DrawVsArenaPromptBar draws over it.

 *
 * NonMatching: retail adds the rect table's offset to the data base afresh at
 * every use; MWCC folds it into one register here.
 */
void DrawVsArenaPlayerSlots(VsArenaSetupState *state) {
    u8 joined = state->joinedPlayerCount;
    s32 count = joined + 1;
    s16 *slotX = (s16 *) (lbl_802502B0 + 0x3F8 + joined * 8);
    s32 color = (u8) (s32) (lbl_8029EF18 * state->tabGlow[2].value) | 0xFFFF0000 | 0xFF00;
    ShapeRecord *icon;
    s32 i;
    s32 cursor;
    s32 left;
    s32 right;
    f32 grow;

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[4]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuad(&ENTRY_RECTS[0x1C], 1, color);
    for (i = 0; i < count; i++) {
        DrawColoredQuadOffset(&ENTRY_RECTS[i + 0x1D], 1, color, slotX[i] - 0x1C, 0xA1);
    }

    cursor = state->activePlayerCursor;
    grow = state->widgets[cursor + 8].current;
    left = slotX[cursor] - (s32) (lbl_8029EF20 * grow);
    right = slotX[cursor] + (s32) (lbl_8029EF20 * grow);
    DrawColoredQuadAtCorners(&ENTRY_RECTS[0x21], 1, color, left, (s32) (lbl_8029EF24 * grow) + 0x106, right, (s32) (lbl_8029EF28 * grow) + 0x106);
    grow = state->widgets[cursor + 8].current;
    DrawColoredQuadAtCorners(&ENTRY_RECTS[0x22], 1, color, left, (s32) (lbl_8029EF2C * grow) + 0x106, right, (s32) (lbl_8029EF30 * grow) + 0x106);

    for (i = 0; i < count; i++) {
        s8 port = state->playerPadSlot[i];
        s32 x = slotX[i];
        f32 widget = state->widgets[i + 8].current;
        s32 half = (s32) (lbl_8029EF34 * widget);
        s32 top = (s32) (lbl_8029EF38 * widget);
        s32 bottom = (s32) (lbl_8029EF3C * widget);

        switch (port) {
        case 1: {
            s32 cell = 0x16;

            if (state->unk40 != 0) {
                cell = 0x1B;
            }
            DrawColoredQuadAtCorners(&ENTRY_RECTS[cell], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
        case 0:
        case 2:
        case 3:
        case 4:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[port + 0x15], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        default:
            DrawColoredQuadAtCorners(&ENTRY_RECTS[0x1A], 1, color, x - half, top + 0x106, x + half, bottom + 0x106);
            break;
        }
    }

    icon = GetRenderSlotIcon((void *) g_renderSlotHandleTable[5]);
    EnableBlendingB();
    BindTextTexture(icon->firstPrimitive.textureId);
    SetTevPresetA(1);
    DrawColoredQuadOffset(&SHOP_RECTS[1], 1, color, 0x201, 0x28);
    if (state->menuInputLocked != 0) {
        DrawVsArenaPromptBar(state, 0, &color, state->tabGlow[2].active);
    }
}
