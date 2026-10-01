#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/DolphinRuntimeState.h"
#include "game/DrawMultilineText.h"
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuad.h"
#include "game/DrawColoredQuadAtCorners.h"
#include "game/LanguageStringTables.h"
#include "game/Message.h"
#include "game/PicwickScreenData.h"
#include "game/RenderPipelineState.h"
#include "game/SaveSlotState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/DrawPicwickOptionsTab.h"


/**
 * @note Address: 0x8005EA24
 * @note Size: 0x46C
 * @note Match: 68.70% (fuzzy)
 *
 * Draws the Picwick screen's OPTIONS tab, faded by its accumulator at
 * state + 0x2C: the tab's header quads (the tab strip sheet), three framed
 * rows with their end caps, the title and the bars; with the cursor row at 4
 * (state + 0x7E5) the controller diagram, its six button icons taken from
 * the controller layout table in front of the grid positions (six bytes per
 * controller type, the save slot's); each of the fifteen volume ticks fades
 * with its own accumulator at state + 0x54; and, while the highlighted row
 * is one of the first four with the state byte at +0x7DF at 6, the row's
 * description.
 */
void DrawPicwickOptionsTab(void *state_) {
    u8 *state = (u8 *) state_;
    PicwickScreenData *data = &g_picwickScreenData;
    SaveSlotData *saveSlot = g_currentSaveSlot;
    u32 color;
    s32 i;
    TexturedRect *quad;
    TexturedRect *capLeft;
    TexturedRect *capRight;

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[5];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;
        u8 alpha = (u8) (s32) (kFrogGlowAlphaScale255 * *(f32 *) (state + 0x2C));

        color = alpha | 0xFFFF0000;
        color |= 0xFF00;
        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    DrawColoredQuad(&data->tabs[6], 1, color);
    DrawColoredQuad(&data->tabs[9], 1, color);
    DrawColoredQuad(&data->tabs[42], 1, color);
    DrawColoredQuad(&data->tabs[43], 1, color);

    {
        u8 *slot = (u8 *) g_renderSlotHandleTable[4];
        ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (slot + 0x14)].shape;

        EnableBlendingB();
        BindTextTexture(shape->firstPrimitive.textureId);
        SetTevPresetA(1);
    }
    capLeft = &data->frame[0x30];
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xBD, 0x22E, 0xDD);
    capRight = &data->frame[0x31];
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xBD);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0xFC, 0x22E, 0x11C);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0xFC);
    DrawColoredQuadAtCorners(capLeft, 1, color, 0x12E, 0x13E, 0x22E, 0x15E);
    DrawColoredQuadOffset(capRight, 1, color, 0x22E, 0x13E);
    DrawColoredQuad(&data->frame[0x32], 1, color);
    DrawColoredQuad(&data->frame[0x34], 1, color);
    for (i = 0x36, quad = &data->frame[0x36]; i < 0x46; i++, quad++) {
        DrawColoredQuad(quad, 1, color);
    }

    if (state[0x7E5] == 4) {
        u8 *layout;
        u8 icon;

        for (i = 0x58, quad = &data->frame[0x58]; i < 0x5B; i++, quad++) {
            DrawColoredQuad(quad, 1, color);
        }
        layout = (u8 *) data->gridPos + 0xB0 + saveSlot->controllerType * 6;
        icon = layout[0];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0x40, 0x16F);
        icon = layout[1];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0x40, 0x185);
        icon = layout[2];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0xFC, 0x16F);
        icon = layout[3];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0xFC, 0x185);
        icon = layout[4];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0x1B8, 0x16F);
        icon = layout[5];
        DrawColoredQuadOffset(&data->frame[icon + 0x5B], 1, color, 0x1B8, 0x185);
    }

    {
        f32 scale = kFrogGlowAlphaScale255;
        u8 *tick = state;

        for (i = 0; i < 0xF; i++, tick += 8) {
            f32 fade = *(f32 *) (state + 0x2C);

            DrawColoredQuad(&data->frame[0x49 + i], 1, ((u8) (s32) (scale * (fade * *(f32 *) (tick + 0x54))) | 0xFFFF0000) | 0xFF00);
        }
    }

    if (state[0x7DF] == 6 && state[0x7E5] < 4) {
        SetFontAtlas(0);
        DrawMultilineText(0x41, 0x174, 0x12, 0x14, 1, ((const char **) g_activeVsSetupStringTable)[1 + state[0x7E5]], *(u32 *) (state + 0x30) | 0x7D0000 | 0xFC00);
    }
}
