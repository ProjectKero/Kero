#include <dolphin/types.h>
#include "main.h"
#include "game/UpdateEndingState.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/DrawQuadAtCorners.h"
#include "game/DrawColoredQuadAtCorners.h"

#include "game/FadeState.h"
#include "game/Scene.h"
#include "game/SetTevPresetA.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetEndingStateByte.h"
#include "game/AdvanceEnding.h"
#include "game/EndingState.h"
f32 lbl_80172D20[14] = {
    0.0f, 3.3666668f, 5.3333335f, 7.4666667f,
    10.283334f, 16.166666f, 18.433332f, 23.2f,
    29.333334f, 34.183334f, 37.183334f, 39.4f,
    45.0f, 49.066666f,
};

/**
 * @note Address: 0x8009F950
 * @note Size: 0x2BC
 * @note Match: 72.86% (fuzzy)
 *
 * Update handler for game state 18 (ending). Forwards the elapsed frames to
 * AdvanceEnding, then, unless frame updates are suspended, resets the render
 * state and draws: the scrolling name banners (14 or 17 quads depending on
 * the variant, each centred at X 320 with its width and height from a
 * per-variant size table and its Y from `itemY`), then two translucent
 * overlays whose alpha comes from the state (a centred strip and a full
 * screen quad), then the shared screen fade overlay and fade state, and
 * restores the render state.
 */
void UpdateEndingState(s32 elapsedFrames) {
    EndingState *blob = (EndingState *) lbl_8029C170;
    s32 i;

    AdvanceEnding(blob, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();

        {
            u8 *entry = *(u8 **) &g_actorTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;
            TexturedRect *rect;
            s16 *size;
            s32 count;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            rect = (TexturedRect *) ((blob->variant == 0) ? (lbl_80172D58 + 0x54) : (lbl_80172D58 + 0x180));
            size = (s16 *) ((blob->variant == 0) ? (lbl_80172D58 + 0x144) : (lbl_80172D58 + 0x2a0));
            count = (blob->variant == 0) ? 0xe : 0x11;

            for (i = 0; i < count; i++) {
                f32 y = blob->itemY[i];
                s32 half = size[i * 2] >> 1;

                DrawQuadAtCorners(&rect[i], 1, 0x140 - half, (s32) y, half + 0x140, (s32) (y + (f32) size[i * 2 + 1]));
            }
        }

        if (!(blob->bannerAlpha < 0.003921569f)) {
            u8 *entry = *(u8 **) &g_actorTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;
            s16 *size = (s16 *) ((blob->variant == 0) ? (lbl_80172D58 + 0x144 + 0x38) : (lbl_80172D58 + 0x2a0 + 0x44));
            s32 half = size[1] >> 1;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) ((blob->variant == 0) ? (lbl_80172D58 + 0x54 + 0xe0) : (lbl_80172D58 + 0x180 + 0x110)), 1,
                                     (u8) (s32) (255.0f * blob->bannerAlpha) | 0xFFFFFF00, 0x40, 0xf0 - half, 0x240, half + 0xf0);
        }

        if (!(blob->overlayAlpha < 0.003921569f)) {
            u8 *entry = *(u8 **) &g_actorTable[5];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) (lbl_80172D58 + 0x44), 1,
                                     (u8) (s32) (255.0f * blob->overlayAlpha) | 0xFFFFFF00, 0, 0, 0x280, 0x1e0);
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }

        RestoreRenderState();
        FinishFrameCopy();
    }
}
