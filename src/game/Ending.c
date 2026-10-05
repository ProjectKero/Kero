#include <dolphin/types.h>
#include "main.h"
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
#include "game/SharedConstants.h"
#include "game/TickChampionSceneFrame.h"
#include "game/StateAssetTable.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "doom/z_zone.h"
#include "game/AmbientSoundChannel.h"
#include "game/ResetScene.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/LoadStateScene.h"
#include "game/InitEndingState.h"
#include "game/SetVec3.h"
#include "game/game.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/Color4f.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/UpdateEndingState.h"
#include "game/ExitEndingState.h"

/* This unit's .sbss, defined last-first: MWCC emits uninitialized small data in reverse order. */
u8 g_endingVariant;
void *g_endingState;

/* When each banner of the first variant starts to scroll (seconds). */
f32 g_endingStartTimes0[14] = {
    0.0f, 3.3666668f, 5.3333335f, 7.4666667f,
    10.283334f, 16.166666f, 18.433332f, 23.2f,
    29.333334f, 34.183334f, 37.183334f, 39.4f,
    45.0f, 49.066666f,
};

/* When each banner of the second variant starts to scroll (seconds). */
f32 g_endingStartTimes1[17] = {
        0.0f, 5.1666665f, 8.25f, 12.083333f,
        16.0f, 24.416666f, 29.083334f, 36.083332f,
        48.166668f, 55.25f, 62.333332f, 66.25f,
        79.25f, 85.416664f, 93.416664f, 100.166664f,
        105.25f,
    };

/* The full-screen overlay. */
TexturedRect g_endingOverlayRect = { 0, 0, 1024, 768, 0, 0, 16384, 16384 };

/* The first variant's 14 banner uv rects, then its strip. */
TexturedRect g_endingRects0[15] = {
        { 0, 0, 512, 117, 0, 0, 8192, 1248 },
        { 0, 0, 512, 69, 0, 1269, 8192, 2005 },
        { 0, 0, 512, 154, 0, 2016, 8192, 3658 },
        { 0, 0, 512, 114, 0, 3658, 8192, 4874 },
        { 0, 0, 512, 324, 0, 4874, 8192, 8330 },
        { 0, 0, 512, 68, 0, 8330, 8192, 9056 },
        { 0, 0, 512, 286, 8192, 0, 16384, 3050 },
        { 0, 0, 512, 417, 8192, 3050, 16384, 7498 },
        { 0, 0, 512, 255, 8192, 7498, 16384, 10218 },
        { 0, 0, 512, 187, 0, 9088, 8192, 11082 },
        { 0, 0, 512, 69, 8192, 10208, 16384, 10944 },
        { 0, 0, 512, 258, 8192, 10965, 16384, 13717 },
        { 0, 0, 512, 153, 0, 11072, 8192, 12704 },
        { 0, 0, 512, 199, 0, 12704, 8192, 14826 },
        { 0, 0, 512, 40, 8192, 13770, 16384, 14197 },
    };

/* Their width and height. */
u16 g_endingSizes0[15][2] = {
        { 512, 117 },
        { 512, 69 },
        { 512, 154 },
        { 512, 114 },
        { 512, 324 },
        { 512, 68 },
        { 512, 286 },
        { 512, 417 },
        { 512, 255 },
        { 512, 187 },
        { 512, 69 },
        { 512, 258 },
        { 512, 153 },
        { 512, 199 },
        { 512, 40 },
    };

/* The second variant's 17 banner uv rects, then its strip. */
TexturedRect g_endingRects1[18] = {
        { 0, 0, 512, 125, 0, 0, 8192, 1000 },
        { 0, 0, 512, 70, 8192, 0, 16384, 560 },
        { 0, 0, 512, 154, 0, 1000, 8192, 2232 },
        { 0, 0, 512, 119, 0, 2232, 8192, 3184 },
        { 0, 0, 512, 329, 0, 3184, 8192, 5816 },
        { 0, 0, 512, 94, 0, 5816, 8192, 6568 },
        { 0, 0, 512, 289, 0, 6568, 8192, 8880 },
        { 0, 0, 512, 504, 0, 8880, 8192, 12912 },
        { 0, 0, 512, 259, 0, 12912, 8192, 14984 },
        { 0, 0, 512, 300, 8192, 560, 16384, 2960 },
        { 0, 0, 512, 74, 8192, 2960, 16384, 3552 },
        { 0, 0, 512, 404, 8192, 3552, 16384, 6784 },
        { 0, 0, 512, 159, 8192, 6784, 16384, 8056 },
        { 0, 0, 512, 199, 8192, 8056, 16384, 9648 },
        { 0, 0, 512, 236, 8192, 9648, 16384, 11536 },
        { 0, 0, 256, 115, 8192, 11536, 12288, 12456 },
        { 0, 0, 256, 115, 12288, 11536, 16384, 12456 },
        { 0, 0, 512, 305, 8192, 12456, 16384, 14896 },
    };

/* Their width and height. */
u16 g_endingSizes1[18][2] = {
        { 512, 125 },
        { 512, 70 },
        { 512, 154 },
        { 512, 119 },
        { 512, 329 },
        { 512, 94 },
        { 512, 289 },
        { 512, 504 },
        { 512, 259 },
        { 512, 300 },
        { 512, 74 },
        { 512, 404 },
        { 512, 159 },
        { 512, 199 },
        { 512, 236 },
        { 256, 115 },
        { 256, 115 },
        { 512, 305 },
    };

/**
 * @note Address: 0x8009F950
 * @note Size: 0x2BC
 * @note Match: 93.83% (fuzzy)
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
    EndingState *blob = (EndingState *) g_endingState;
    s32 i;

    AdvanceEnding(blob, elapsedFrames);

    if (!g_frameUpdateSuspended) {
        ResetRenderState();
        SetTextRenderState();

        {
            Actor *entry = g_actorTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[entry->param2].shape;
            TexturedRect *rect;
            u16 (*size)[2];
            s32 count;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetB(1);

            rect = (blob->variant != 0) ? g_endingRects1 : g_endingRects0;
            size = (blob->variant != 0) ? g_endingSizes1 : g_endingSizes0;
            count = (blob->variant != 0) ? 0x11 : 0xe;

            for (i = 0; i < count; i++) {
                s32 half = size[i][0] >> 1;
                f32 y = blob->itemY[i];

                DrawQuadAtCorners(&rect[i], 1, 0x140 - half, (s32) y, half + 0x140, (s32) (y + (f32) size[i][1]));
            }
        }

        if (!(blob->bannerAlpha < 0.003921569f)) {
            Actor *entry = g_actorTable[4];
            ShapeRecord *shape = g_scene->shapeTable->entries[entry->param2].shape;
            u16 *size;
            s32 half;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            size = (blob->variant != 0) ? g_endingSizes1[17] : g_endingSizes0[14];
            half = size[1] >> 1;
            DrawColoredQuadAtCorners((blob->variant != 0) ? &g_endingRects1[17] : &g_endingRects0[14], 1,
                                     (u8) (s32) (255.0f * blob->bannerAlpha) | 0xFFFFFF00, 0x40, 0xf0 - half, 0x240, half + 0xf0);
        }

        if (!(blob->overlayAlpha < 0.003921569f)) {
            Actor *entry = g_actorTable[5];
            ShapeRecord *shape = g_scene->shapeTable->entries[entry->param2].shape;

            EnableBlendingB();
            BindTextTexture(shape->firstPrimitive.textureId);
            SetTevPresetA(1);
            DrawColoredQuadAtCorners(&g_endingOverlayRect, 1,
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

/**
 * @note Address: 0x8009FC0C
 * @note Size: 0x3F8
 * @note Match: 100.00% (fuzzy)
 *
 * Steps the ending (credits) sequence by `frames` frames of 1/30 s: the time
 * advances; every banner whose start time has passed scrolls up by one
 * frame's distance; the banner overlay and the full-screen overlay fade in and
 * out on fixed ramps of the time; the sequence is finished once the last
 * ramp is over. The scene and the screen fade overlay are stepped with it.
 */
void AdvanceEnding(EndingState *state, s32 frames) {
    f32 frameTime = 0.033333335f;
    f32 *startTimes;
    s32 frame;
    s32 i;

    for (frame = 0; frame < frames; frame++) {
        state->time = state->time + frameTime;
        if (state->variant != 0) {
            startTimes = g_endingStartTimes1;
            for (i = 0; i < 17; i++) {
                if (state->time > startTimes[i]) {
                    state->itemY[i] = state->itemY[i] - 1.7335243f;
                }
            }
            if (state->time < 127.333336f) {
                state->bannerAlpha = 0.0f;
            } else if (state->time < 128.16667f) {
                state->bannerAlpha = (state->time - 127.333336f) / 0.8333359f;
            } else if (state->time < 133.41667f) {
                state->bannerAlpha = 1.0f;
            } else if (state->time < 134.16667f) {
                state->bannerAlpha = (state->time - 134.16667f) / -0.75f;
            } else {
                state->bannerAlpha = 0.0f;
            }
            if (state->time < 116.166664f) {
                state->overlayAlpha = 0.0f;
            } else if (state->time < 117.0f) {
                state->overlayAlpha = (state->time - 116.166664f) / 0.8333359f;
            } else if (state->time < 126.75f) {
                state->overlayAlpha = 1.0f;
            } else if (state->time < 127.0f) {
                state->overlayAlpha = (state->time - 127.0f) / -0.25f;
            } else {
                state->overlayAlpha = 0.0f;
            }
            if (state->time > 135.0f) {
                state->finished = 1;
            }
        } else {
            startTimes = g_endingStartTimes0;
            for (i = 0; i < 14; i++) {
                if (state->time > startTimes[i]) {
                    state->itemY[i] = state->itemY[i] - 2.6618497f;
                }
            }
            if (state->time < 68.333336f) {
                state->bannerAlpha = 0.0f;
            } else if (state->time < 68.416664f) {
                state->bannerAlpha = (state->time - 68.333336f) / 0.08332825f;
            } else if (state->time < 73.333336f) {
                state->bannerAlpha = 1.0f;
            } else if (state->time < 73.416664f) {
                state->bannerAlpha = (state->time - 73.416664f) / -0.08332825f;
            } else {
                state->bannerAlpha = 0.0f;
            }
            if (state->time < 57.416668f) {
                state->overlayAlpha = 0.0f;
            } else if (state->time < 58.0f) {
                state->overlayAlpha = (state->time - 57.416668f) / 0.58333206f;
            } else if (state->time < 67.833336f) {
                state->overlayAlpha = 1.0f;
            } else if (state->time < 68.0f) {
                state->overlayAlpha = (state->time - 68.0f) / -0.16666412f;
            } else {
                state->overlayAlpha = 0.0f;
            }
            if (state->time > 74.0f) {
                state->finished = 1;
            }
        }
        TickChampionSceneFrame(g_scene, frameTime);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, frameTime);
    }
}

/**
 * @note Address: 0x800A0004
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Exit handler for game state 18 (ending): resets the ambient sound
 * channel and scene, then frees and clears the state blob
 * InitEndingState below allocated (g_endingState).
 */
void ExitEndingState(void) {

    SetAmbientSoundChannel(0, 0);

    ResetScene(g_scene);

    Z_Free(g_endingState);

    g_endingState = 0;

}

/**
 * @note Address: 0x800A0044
 * @note Size: 0x23C
 * @note Match: 96.25% (fuzzy)
 *
 * Init handler for game state 18 (ending) - allocates+zeroes a 0x70-byte
 * context (Z_Malloc, stored to g_endingState, freed by
 * ExitEndingState below), fills most of it with a fixed 480.0f
 * default value (offsets 0x10-0x6c) plus 2 exceptions (offset 4 = -2.0f,
 * offsets 8/0xc = 0.0f) and a variant-selector byte (from g_endingVariant)
 * at offset 0, resets scene/font atlases, forces synchronous DVD
 * reads while loading a per-variant g_stateAssetTable entry (index
 * `(blob[0]+0x26)*4`), sets up a g_scene+0xc substructure (same
 * hand-inlined SetVec3 (now a real, landed Vec3 setter - see
 * game/SetVec3.c) call and hand-inlined 3x3-identity-matrix
 * float fill this project's newly-landed InitSoundTestState/
 * InitHolePreviewState already establish, plus one extra field at
 * +0x164 and a call to still-undecompiled UpdateSceneViewProjection), sets up the
 * shared g_screenFadeOverlay fade-in (same SetScreenFadeOverlayThresholds
 * kind=1 {0,0,0,1}->{0,0,0,0} pattern, e=1.0/f=0.5), and resets the
 * ambient sound channel (channel 2 if the blob's own variant byte is
 * nonzero, else 0xd).
 *
 * NonMatching: every confirmed-named callee/global matches disasm
 * exactly; UpdateSceneViewProjection's own real role is unconfirmed (kept opaque,
 * same class of gap this project already accepts for the sibling
 * Init*State functions) - not chased further.
 */
void InitEndingState(void) {
    Scene *scene = g_scene;
    EndingState *blob = Z_Malloc(0x70);
    SceneView *view;

    g_endingState = blob;
    memset(blob, 0, 0x70);

    blob->variant = g_endingVariant;
    blob->finished = 0;
    blob->time = -2.0f;
    blob->bannerAlpha = 0.0f;
    blob->overlayAlpha = 0.0f;
    blob->itemY[0] = 480.0f;
    blob->itemY[1] = 480.0f;
    blob->itemY[2] = 480.0f;
    blob->itemY[3] = 480.0f;
    blob->itemY[4] = 480.0f;
    blob->itemY[5] = 480.0f;
    blob->itemY[6] = 480.0f;
    blob->itemY[7] = 480.0f;
    blob->itemY[8] = 480.0f;
    blob->itemY[9] = 480.0f;
    blob->itemY[10] = 480.0f;
    blob->itemY[11] = 480.0f;
    blob->itemY[12] = 480.0f;
    blob->itemY[13] = 480.0f;
    blob->itemY[14] = 480.0f;
    blob->itemY[15] = 480.0f;
    blob->itemY[16] = 480.0f;
    blob->unk54[0] = 480.0f;
    blob->unk54[1] = 480.0f;
    blob->unk54[2] = 480.0f;
    blob->unk54[3] = 480.0f;
    blob->unk54[4] = 480.0f;
    blob->unk54[5] = 480.0f;
    blob->unk54[6] = 480.0f;

    ResetScene(scene);
    ResetFontAtlases();

    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[blob->variant + 0x26], FALSE, NULL);
    SetSyncDvdRead();

    view = scene->activeView;
    view->status = 0;
    SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
    view->fovY = 0.9599310755729675f;
    UpdateSceneViewProjection(view);

    view->camera.right.x = 1.0f;
    view->camera.right.y = 0.0f;
    view->camera.right.z = 0.0f;
    view->camera.up.x = 0.0f;
    view->camera.up.y = 1.0f;
    view->camera.up.z = 0.0f;
    view->camera.forward.x = 0.0f;
    view->camera.forward.y = 0.0f;
    view->camera.forward.z = 1.0f;

    {
        AlignedColor4f colorStart = {{0.0f, 0.0f, 0.0f, 1.0f}};
        AlignedColor4f colorEnd = {{0.0f, 0.0f, 0.0f, 0.0f}};
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    }

    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;

    SetAmbientSoundChannel(0, *(u8 *) blob != 0 ? 2 : 0xd);
}
