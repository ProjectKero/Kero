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
extern void fn_8009FC0C(void *blob, s32 elapsedFrames); /* still-undecompiled, real 0x3F8-byte "advance ending sub-state" body */
extern u8 lbl_80172D20[0x338]; /* the ending screen's two variants: banner uv rects, banner sizes, and the two overlay rects */
extern const f32 lbl_8029EB68; /* alpha below which an overlay is skipped */
extern const f32 lbl_8029EB6C; /* alpha scale to a 0-255 colour byte */

/* The ending screen's state; the blob's fields are the ones this handler reads. */
typedef struct EndingState {
    u8 variant;        /* 0x00: which of the two banner sets is on show */
    u8 pad01[7];
    f32 bannerAlpha;   /* 0x08 */
    f32 overlayAlpha;  /* 0x0C */
    f32 itemY[17];     /* 0x10: the current screen Y of each banner */
} EndingState;

/**
 * @note Address: 0x8009F950
 * @note Size: 0x2BC
 * @note Match: 72.86% (fuzzy)
 *
 * Update handler for game state 18 (ending). Forwards the elapsed frames to
 * fn_8009FC0C (the ending sub-state's own advance logic, not yet
 * decompiled), then, unless frame updates are suspended, resets the render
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

    fn_8009FC0C(blob, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();

        {
            u8 *entry = *(u8 **) &g_renderSlotHandleTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;
            TexturedRect *rect;
            s16 *size;
            s32 count;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            rect = (TexturedRect *) ((blob->variant == 0) ? (lbl_80172D20 + 0x8c) : (lbl_80172D20 + 0x1b8));
            size = (s16 *) ((blob->variant == 0) ? (lbl_80172D20 + 0x17c) : (lbl_80172D20 + 0x2d8));
            count = (blob->variant == 0) ? 0xe : 0x11;

            for (i = 0; i < count; i++) {
                f32 y = blob->itemY[i];
                s32 half = size[i * 2] >> 1;

                DrawQuadAtCorners(&rect[i], 1, 0x140 - half, (s32) y, half + 0x140, (s32) (y + (f32) size[i * 2 + 1]));
            }
        }

        if (!(blob->bannerAlpha < lbl_8029EB68)) {
            u8 *entry = *(u8 **) &g_renderSlotHandleTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;
            s16 *size = (s16 *) ((blob->variant == 0) ? (lbl_80172D20 + 0x17c + 0x38) : (lbl_80172D20 + 0x2d8 + 0x44));
            s32 half = size[1] >> 1;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) ((blob->variant == 0) ? (lbl_80172D20 + 0x8c + 0xe0) : (lbl_80172D20 + 0x1b8 + 0x110)), 1,
                                     (u8) (s32) (lbl_8029EB6C * blob->bannerAlpha) | 0xFFFFFF00, 0x40, 0xf0 - half, 0x240, half + 0xf0);
        }

        if (!(blob->overlayAlpha < lbl_8029EB68)) {
            u8 *entry = *(u8 **) &g_renderSlotHandleTable[5];
            ShapeRecord *shape = g_scene->shapeTable->entries[*(u16 *) (entry + 0x14)].shape;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            DrawColoredQuadAtCorners((TexturedRect *) (lbl_80172D20 + 0x7c), 1,
                                     (u8) (s32) (lbl_8029EB6C * blob->overlayAlpha) | 0xFFFFFF00, 0, 0, 0x280, 0x1e0);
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
