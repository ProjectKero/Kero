#include <dolphin/types.h>
#include "game/BottleCapGallery.h"
#include "game/Color4f.h"
#include "game/FadeColors.h"
#include "game/FadeState.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/Mtx44Identity.h"
#include "game/PlayUISound.h"
#include "game/Scene.h"
#include "game/ScreenFadeOverlay.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/SharedConstants.h"
#include "game/SinCosPoly.h"
#include "game/TickChampionSceneFrame.h"
#include "m2c_macros.h"
#include "game/UpdateBottleCapGallery.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Mtx44ToMtx33.h"
#include "game/MtxRowConcat.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/SetVec3.h"
#include "game/DrawModelNodes.h"
#include "game/DrawMultilineText.h"
#include "game/DrawBottleCapGalleryPanel.h"
#include "game/LanguageStringTables.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include "game/DrawOffsetQuad.h"
#include "game/DrawQuadAtCorners.h"
#include "game/Message.h"
#include "game/SinPoly.h"
#include "game/DolphinRuntimeState.h"
#include "game/Actor.h"
#include "game/SaveSlotState.h"
#include "game/FrontEndState.h"
#include "game/ExitBottleCapState.h"
#include "doom/z_zone.h"
#include "game/ResetScene.h"
#include "game/AmbientSoundChannel.h"
#include "game/BottleCapState.h"
#include "game/StateAssetTable.h"
#include "game/DvdReadMode.h"
#include <string.h>
#include "game/InitBottleCapState.h"
#include "game/LoadStateScene.h"
#include "game/ConfigurePadRepeatState.h"
#include "game/ActivateSceneView.h"
#include "game/UpdateSceneViewProjection.h"
#include "game/Mtx33ToMtx44Alt.h"

/* The Bottle Cap gallery screen's own private 0x7C0-byte TexturedRect
 * layout table - see game/DrawBottleCapGalleryPanel.c's own comment (confirmed size,
 * confirmed private to these 2 files). */

/* Pointer to the currently-selected-language Bottle Cap gallery table -
 * see game/DrawBottleCapGalleryPanel.c's own comment for the full identification. */

/* game/DrawBottleCapGalleryPanel.c, the gallery's background/chrome draw pass */

#include "game/ScaleMtx44ByAxisVec.h"
#include "game/DolphinRuntimeState.h"
#include "game/SceneCamera.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"

void ClearStreamBuffer(void *buffer); /* game/ClearStreamBuffer.c */


void fn_8012DD0C(void *arg0, u32 *arg1); /* game/fn_8012DD0C.c */

/* Real values confirmed via direct retail .sdata2 byte reads (see this
 * file's own landing notes) - left as anonymous pooled constants, same
 * convention as every other undedicated float literal in this project. */

/* The Bottle Cap gallery screen's own private 0x7C0-byte (0x7C-entry)
 * TexturedRect layout table - confirmed size via symbols.txt, confirmed
 * private to this screen (no reference anywhere outside UpdateBottleCapGallery.c/
 * DrawBottleCapGalleryPanel.c). Indices used here are exact byte-offset/0x10 (all real
 * byte immediates in the disasm are multiples of sizeof(TexturedRect)). */

/* Pointer to the currently-selected-language Bottle Cap gallery table
 * (one of g_bottleCapTableEnglish/Spanish/French/German/Italian, picked by
 * SetLanguageStringTables) - see game/sweep_data/sweep_data_8024B138.c's
 * own top comment for the full 50-entry identification writeup. Only
 * the first 2 fields (name/tagline) are read here. */

/* real shape CONFIRMED 2026-09-11 via direct string-content reads, see
 * include/game/LanguageStringTables.h's own top comment - `itemGalleryHeaderPrompt`
 * ([12], "Select/OK/Return") is read here. Same table
 * game/ScorecardStateUpdate.c reads its own `modeDescription[2]` field from. */


/* -5.0f threshold shared with UpdateBottleCapGallery */

/* TexturedRect[0x7C]: disasm at 0x8008BA50-0x8008BAC8 and 0x8008BF10-
 * 0x8008BF80 confirms entries 0 and 1 (offset 0, 0x10) passed directly to
 * DrawQuad/DrawColoredQuad; the object's total size is an exact 0x10-byte
 * multiple, and the surrounding function's other callees (BindTextTexture,
 * SetTevPresetA/B, SetRenderOption) are the same texture/render-state
 * setup this game always pairs with drawing a TexturedRect-driven panel.
 */
TexturedRect lbl_8016DA20[0x7c] = {
    { 0, 0, 512, 480, 0, 0, 16384, 15360 },
    { 0, 0, 640, 480, 0, 0, 20480, 15360 },
    { 512, 0, 640, 480, 0, 0, 4096, 15360 },
    { 43, 32, 82, 96, 4128, 0, 5376, 2048 },
    { 99, 31, 131, 95, 5376, 0, 6400, 2048 },
    { 150, 26, 198, 90, 6400, 0, 7936, 2048 },
    { 212, 26, 252, 90, 7936, 0, 9216, 2048 },
    { 278, 30, 309, 102, 4128, 2048, 5120, 4352 },
    { 327, 25, 366, 105, 4128, 4352, 5376, 6912 },
    { 386, 28, 426, 100, 5120, 2048, 6400, 4352 },
    { 446, 26, 478, 98, 6400, 2048, 7424, 4352 },
    { 500, 28, 540, 108, 5376, 4352, 6656, 6912 },
    { 554, 28, 594, 108, 6656, 4352, 7936, 6912 },
    { 41, 104, 81, 168, 9216, 0, 10496, 2048 },
    { 99, 99, 139, 171, 7424, 2048, 8704, 4352 },
    { 148, 91, 211, 187, 4128, 6912, 6144, 9984 },
    { 215, 97, 279, 169, 8704, 2048, 10752, 4352 },
    { 297, 108, 329, 156, 11264, 6912, 12288, 8448 },
    { 346, 108, 378, 188, 7936, 4352, 8960, 6912 },
    { 394, 104, 434, 176, 10752, 2048, 12032, 4352 },
    { 452, 106, 492, 170, 10496, 0, 11776, 2048 },
    { 507, 113, 539, 161, 12288, 6912, 13312, 8448 },
    { 552, 114, 600, 178, 11776, 0, 13312, 2048 },
    { 44, 169, 76, 241, 12032, 2048, 13056, 4352 },
    { 84, 178, 148, 234, 7168, 8704, 9216, 10496 },
    { 162, 187, 194, 227, 8192, 10496, 9216, 11776 },
    { 215, 171, 263, 227, 11264, 8448, 12800, 10240 },
    { 272, 162, 336, 242, 8960, 4352, 11008, 6912 },
    { 344, 193, 376, 233, 7168, 10496, 8192, 11776 },
    { 392, 181, 432, 237, 12800, 8448, 14080, 10240 },
    { 447, 173, 495, 245, 13056, 2048, 14592, 4352 },
    { 503, 162, 551, 242, 11008, 4352, 12544, 6912 },
    { 566, 180, 598, 244, 13312, 0, 14336, 2048 },
    { 43, 244, 75, 300, 14080, 8448, 15104, 10240 },
    { 92, 238, 140, 310, 14592, 2048, 16128, 4352 },
    { 157, 226, 189, 314, 9216, 6912, 10240, 9728 },
    { 209, 230, 256, 302, 4128, 9984, 5632, 12288 },
    { 268, 250, 324, 314, 14336, 0, 16128, 2048 },
    { 338, 237, 370, 325, 10240, 6912, 11264, 9728 },
    { 388, 238, 436, 318, 12544, 4352, 14080, 6912 },
    { 440, 247, 504, 303, 7168, 6912, 9216, 8704 },
    { 507, 240, 539, 296, 6144, 8192, 7168, 9984 },
    { 554, 246, 601, 310, 4128, 12288, 5632, 14336 },
    { 38, 301, 86, 381, 14080, 4352, 15616, 6912 },
    { 91, 310, 139, 382, 5632, 9984, 7168, 12288 },
    { 150, 316, 198, 380, 5632, 12288, 7168, 14336 },
    { 209, 303, 257, 383, 9216, 9728, 10752, 12288 },
    { 263, 320, 343, 384, 7168, 12288, 9728, 14336 },
    { 348, 340, 380, 380, 6144, 6912, 7168, 8192 },
    { 394, 319, 442, 383, 9728, 12288, 11264, 14336 },
    { 451, 308, 491, 380, 11264, 10240, 12544, 12544 },
    { 497, 294, 553, 382, 14080, 10240, 15872, 13056 },
    { 555, 312, 603, 384, 12544, 10240, 14080, 12544 },
    { 38, 28, 86, 100, 0, 0, 1536, 2304 },
    { 95, 27, 135, 99, 1536, 0, 2816, 2304 },
    { 146, 22, 202, 94, 2816, 0, 4608, 2304 },
    { 208, 22, 256, 94, 4608, 0, 6144, 2304 },
    { 273, 26, 313, 106, 0, 2304, 1280, 4864 },
    { 322, 21, 370, 109, 0, 13568, 1536, 16384 },
    { 382, 24, 430, 104, 1280, 2304, 2816, 4864 },
    { 442, 22, 482, 102, 2816, 2304, 4096, 4864 },
    { 496, 24, 544, 112, 1536, 13568, 3072, 16384 },
    { 550, 24, 598, 112, 3072, 13568, 4608, 16384 },
    { 37, 100, 85, 172, 6144, 0, 7680, 2304 },
    { 95, 95, 143, 175, 4096, 2304, 5632, 4864 },
    { 143, 87, 215, 191, 0, 4864, 2304, 8192 },
    { 211, 93, 283, 173, 5632, 2304, 7936, 4864 },
    { 293, 104, 333, 160, 8448, 4864, 9728, 6656 },
    { 342, 104, 382, 192, 4608, 13568, 5888, 16384 },
    { 390, 100, 438, 180, 7936, 2304, 9472, 4864 },
    { 448, 102, 496, 174, 7680, 0, 9216, 2304 },
    { 503, 109, 543, 165, 9728, 4864, 11008, 6656 },
    { 548, 110, 604, 182, 9216, 0, 11008, 2304 },
    { 40, 165, 80, 245, 9472, 2304, 10752, 4864 },
    { 80, 174, 152, 238, 3584, 6912, 5888, 8960 },
    { 158, 183, 198, 231, 4864, 8960, 6144, 10496 },
    { 211, 167, 267, 231, 8448, 6656, 10240, 8704 },
    { 268, 158, 340, 246, 5888, 13568, 8192, 16384 },
    { 340, 189, 380, 237, 3584, 8960, 4864, 10496 },
    { 388, 177, 436, 241, 10240, 6656, 11776, 8704 },
    { 443, 169, 499, 249, 10752, 2304, 12544, 4864 },
    { 499, 158, 555, 246, 8192, 13568, 9984, 16384 },
    { 562, 176, 602, 248, 11008, 0, 12288, 2304 },
    { 39, 240, 79, 304, 11776, 6656, 13056, 8704 },
    { 88, 234, 144, 314, 12544, 2304, 14336, 4864 },
    { 153, 222, 193, 318, 5888, 4864, 7168, 7936 },
    { 204, 226, 260, 306, 0, 8448, 1792, 11008 },
    { 264, 246, 328, 318, 12288, 0, 14336, 2304 },
    { 334, 233, 374, 329, 7168, 4864, 8448, 7936 },
    { 384, 234, 440, 322, 9984, 13568, 11776, 16384 },
    { 436, 243, 508, 307, 3584, 4864, 5888, 6912 },
    { 503, 236, 543, 300, 2304, 6400, 3584, 8448 },
    { 549, 242, 605, 314, 0, 11008, 1792, 13312 },
    { 34, 297, 90, 385, 11776, 13568, 13568, 16384 },
    { 87, 306, 143, 386, 1792, 8448, 3584, 11008 },
    { 146, 312, 202, 384, 1792, 11008, 3584, 13312 },
    { 205, 299, 261, 387, 6144, 7936, 7936, 10752 },
    { 259, 316, 347, 388, 3584, 11008, 6400, 13312 },
    { 344, 336, 384, 384, 2304, 4864, 3584, 6400 },
    { 390, 315, 446, 387, 6400, 11008, 8192, 13312 },
    { 447, 304, 495, 384, 10240, 8704, 11776, 11264 },
    { 493, 290, 557, 386, 11776, 8704, 13824, 11776 },
    { 551, 308, 607, 388, 8448, 8704, 10240, 11264 },
    { 0, 0, 128, 128, 0, 0, 16384, 16384 },
    { 0, 0, 64, 64, 0, 0, 8192, 16384 },
    { 0, 0, 64, 64, 8192, 0, 16384, 16384 },
    { 0, 0, 32, 56, 0, 0, 4096, 7168 },
    { 0, 0, 32, 8, 0, 7168, 4096, 8192 },
    { 0, 0, 32, 32, 0, 8192, 4096, 12288 },
    { 0, 0, 8, 56, 4096, 0, 5120, 7168 },
    { 0, 0, 8, 8, 4096, 7168, 5120, 8192 },
    { 0, 0, 8, 32, 4096, 8192, 5120, 12288 },
    { 0, 0, 32, 56, 5120, 0, 9216, 7168 },
    { 0, 0, 32, 8, 5120, 7168, 9216, 8192 },
    { 0, 0, 32, 32, 5120, 8192, 9216, 12288 },
    { 0, 0, 64, 32, 4096, 12288, 12288, 16384 },
    { 0, 0, 32, 32, 12288, 3072, 16384, 7168 },
    { 0, 0, 32, 32, 12288, 7168, 16384, 11264 },
    { 0, 0, 24, 24, 9216, 0, 12288, 3072 },
    { 0, 0, 24, 24, 9216, 3072, 12288, 6144 },
    { 0, 0, 24, 24, 9216, 6144, 12288, 9216 },
    { 0, 0, 24, 24, 9216, 9216, 12288, 12288 },
    { 0, 0, 32, 24, 12288, 0, 16384, 3072 },
    { 0, 0, 96, 32, 0, 12288, 12288, 16384 },
};

/**
 * @note Address: 0x8008AF9C
 * @note Size: 0x2AC
 * @note Match: 98.95% (fuzzy)
 *
 * Steps the Bottle Cap gallery `frames` times. The spin counter moves on once
 * per call and the selection is remembered. Each frame it reads the four
 * pads (the first frame of a call reuses the status the main loop already
 * read), ages the screen, runs the input state machine on the first pad and
 * then eases things toward where they belong: the flash and the title
 * toward their shown or hidden values while a cap is being inspected, the
 * info text's alpha while it is shown, and every cap toward the place its
 * mode names. The scene and both fades are advanced last.
 */
void StepBottleCapGallery(BottleCapGallery *gallery, s32 frames) {
    f32 frameTime = 0.016666668f;
    s32 frame;

    gallery->spin = gallery->spin + 0.116666675f;
    gallery->previousSelected = gallery->selected;
    for (frame = 0; frame < frames; frame++) {
        BottleCapSlot *slot;
        s32 i;

        if (frame > 0) {
            gallery->pads[0] = UpdatePadSystem(0);
        } else {
            gallery->pads[0] = g_padStatus;
        }
        gallery->pads[1] = UpdatePadSystem(1);
        gallery->pads[2] = UpdatePadSystem(2);
        gallery->pads[3] = UpdatePadSystem(3);
        gallery->age = gallery->age + frameTime;
        HandleBottleCapGalleryInput(gallery, gallery->pads[0]);

        if (gallery->inspecting) {
            if (gallery->flashAlpha < 0xFF) {
                gallery->flashAlpha = gallery->flashAlpha + 0xF;
            }
            gallery->titleX += 0.3f * (-0.3f - gallery->titleX);
            gallery->titleY += 0.3f * -gallery->titleY;
        } else {
            s32 flash = gallery->flashAlpha;

            if (flash != 0) {
                gallery->flashAlpha = flash - 0xF;
            }
            gallery->titleX += 0.2f * (-5.1f - gallery->titleX);
            gallery->titleY += 0.3f * (640.1f - gallery->titleY);
        }

        if (gallery->infoShown) {
            if (gallery->infoAlpha < 0xFF) {
                gallery->infoAlpha = gallery->infoAlpha + 0x33;
            }
        } else if (gallery->infoAlpha != 0) {
            gallery->infoAlpha = gallery->infoAlpha - 0x33;
        }

        slot = gallery->slots;
        for (i = 0; i < 50; i++, slot++) {
            switch (slot->mode) {
            case BOTTLE_CAP_SLOT_GRID:
                slot->x = 3.6f;
                slot->y = 640.1f;
                break;
            case BOTTLE_CAP_SLOT_INSPECTED:
                slot->x += 0.3f * -slot->x;
                slot->y += 0.3f * -slot->y;
                break;
            case BOTTLE_CAP_SLOT_LEAVING_NEXT:
                slot->x += 0.4f * (-4.85f - slot->x);
                slot->y += 0.4f * (-640.1f - slot->y);
                break;
            case BOTTLE_CAP_SLOT_LEAVING_PREV:
                slot->x += 0.4f * (3.6f - slot->x);
                slot->y += 0.4f * (640.1f - slot->y);
                break;
            }
        }

        TickChampionSceneFrame(g_scene, 0.016666668f);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 0.016666668f);
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, 0.016666668f);
        }
    }
}

/**
 * @note Address: 0x8008B248
 * @note Size: 0x7E8
 * @note Match: 95.55% (fuzzy)
 *
 * The gallery's input for one frame, from `pad`'s newly pressed buttons plus
 * a press made by tilting the left stick past 0x1E and holding it (the
 * tilt is counted up in stickRepeatX/Y, giving a left/right/up/down press
 * when it starts and again every time it passes 500).
 *
 * BOTTLE_CAP_GALLERY_BROWSE: while X is not held, B starts the fade back to
 * the hub (once the screen is half a second old), A inspects the cursor's
 * cap if the player has it (and sets every cap's slot: the chosen one
 * becomes BOTTLE_CAP_SLOT_INSPECTED, centered and with a fresh spin) and
 * the direction presses move the cursor, a cap at a time sideways and ten
 * at a time up and down, each with its sound (or the refusal sound at the
 * edge). BOTTLE_CAP_GALLERY_INSPECT: START toggles the info text; B goes
 * back; R and L step to the next or previous cap the player has (wrapping),
 * sliding the old one out and the new one in; the right stick turns the
 * cap, and the left stick's Y zooms it between 0.8f and
 * 2.8f. BOTTLE_CAP_GALLERY_LEAVE waits for the fade to end
 * and then asks for the hub.
 *
 * NonMatching: register numbering (the pressed-button mask is r30 in retail,
 * the stick bytes stay raw in r5) and where the held buttons are loaded.
 */
void HandleBottleCapGalleryInput(BottleCapGallery *gallery, PadSlot *pad) {
    u32 buttons = pad->trg;

    if (pad->prevStickX < -0x1E) {
        if (gallery->stickRepeatX == 0) {
            buttons |= PAD_BUTTON_LEFT;
        }
        gallery->stickRepeatX = pad->prevStickX + gallery->stickRepeatX + 0x1E;
    } else if (pad->prevStickX > 0x1E) {
        if (gallery->stickRepeatX == 0) {
            buttons |= PAD_BUTTON_RIGHT;
        }
        gallery->stickRepeatX = pad->prevStickX + gallery->stickRepeatX - 0x1E;
    } else {
        gallery->stickRepeatX = 0;
    }
    if (pad->prevStickY < -0x1E) {
        if (gallery->stickRepeatY == 0) {
            buttons |= PAD_BUTTON_DOWN;
        }
        gallery->stickRepeatY = pad->prevStickY + gallery->stickRepeatY + 0x1E;
    } else if (pad->prevStickY > 0x1E) {
        if (gallery->stickRepeatY == 0) {
            buttons |= PAD_BUTTON_UP;
        }
        gallery->stickRepeatY = pad->prevStickY + gallery->stickRepeatY - 0x1E;
    } else {
        gallery->stickRepeatY = 0;
    }
    if (gallery->stickRepeatX < -0x1F4) {
        buttons |= PAD_BUTTON_LEFT;
        gallery->stickRepeatX = gallery->stickRepeatX + 0xC8;
    } else if (gallery->stickRepeatX > 0x1F4) {
        buttons |= PAD_BUTTON_RIGHT;
        gallery->stickRepeatX = gallery->stickRepeatX - 0xC8;
    }
    if (gallery->stickRepeatY < -0x1F4) {
        buttons |= PAD_BUTTON_DOWN;
        gallery->stickRepeatY = gallery->stickRepeatY + 0xC8;
    } else if (gallery->stickRepeatY > 0x1F4) {
        buttons |= PAD_BUTTON_UP;
        gallery->stickRepeatY = gallery->stickRepeatY - 0xC8;
    }

    switch (gallery->mode) {
    case BOTTLE_CAP_GALLERY_LEAVE:
        if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
            g_nextGameStateIndex = GAME_STATE_WORLD_HUB;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return;
        }
        return;
    case BOTTLE_CAP_GALLERY_IDLE:
        return;
    case BOTTLE_CAP_GALLERY_BROWSE:
        gallery->hideUi = (pad->held >> 10) & 1;
        if (gallery->hideUi == 0) {
            if (buttons & PAD_BUTTON_B) {
                if (gallery->age > 0.5f) {
                    AlignedColor4f from;
                    AlignedColor4f to;

                    from.c = kBottleCapFadeOutStart;
                    to.c = kBottleCapFadeOutEnd;
                    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &from.c, &to.c, 1.0f, 0.5f);
                    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
                    gallery->mode = BOTTLE_CAP_GALLERY_LEAVE;
                    PlayUISound(0x17B);
                    return;
                }
            } else {
                if (buttons & PAD_BUTTON_A) {
                    if (gallery->slots[gallery->selected].unlocked != 0) {
                        BottleCapSlot *slot;
                        s32 i;

                        gallery->mode = BOTTLE_CAP_GALLERY_INSPECT;
                        gallery->infoShown = 1;
                        gallery->infoAlpha = 0;
                        gallery->inspecting = 1;
                        slot = gallery->slots;
                        for (i = 0; i < 50; i++, slot++) {
                            if (i == gallery->selected) {
                                slot->mode = BOTTLE_CAP_SLOT_INSPECTED;
                                slot->x = 0.0f;
                                slot->y = 0.0f;
                                slot->scale = 1.8f;
                                Mtx44Identity(slot->spin);
                            } else {
                                slot->mode = BOTTLE_CAP_SLOT_GRID;
                                slot->x = 3.6f;
                                slot->y = 640.1f;
                                slot->scale = 1.8f;
                            }
                        }
                        PlayUISound(0x178);
                        return;
                    }
                    PlayUISound(0x17C);
                    return;
                }
                if (buttons & PAD_BUTTON_DOWN) {
                    if (gallery->selected < 0x28) {
                        gallery->selected += 10;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (buttons & PAD_BUTTON_UP) {
                    if (gallery->selected > 9) {
                        gallery->selected -= 10;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (buttons & PAD_BUTTON_LEFT) {
                    if (gallery->selected != 0) {
                        gallery->selected -= 1;
                        PlayUISound(0x177);
                    } else {
                        PlayUISound(0x17C);
                    }
                }
                if (buttons & PAD_BUTTON_RIGHT) {
                    if (gallery->selected < 0x31) {
                        gallery->selected += 1;
                        PlayUISound(0x177);
                        return;
                    }
                    PlayUISound(0x17C);
                    return;
                }
            }
        }
        break;
    case BOTTLE_CAP_GALLERY_INSPECT:
        if (buttons & PAD_BUTTON_START) {
            gallery->infoShown = gallery->infoShown ^ 1;
        }
        if (buttons & PAD_BUTTON_B) {
            gallery->mode = BOTTLE_CAP_GALLERY_BROWSE;
            gallery->inspecting = 0;
            gallery->infoShown = 0;
            gallery->age = 0.0f;
            PlayUISound(0x17B);
        } else if (buttons & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
            s32 old = gallery->selected;
            s32 next = old;
            BottleCapSlot *shown;

            if (buttons & PAD_TRIGGER_R) {
                do {
                    next = (next + 1) % 50;
                } while (gallery->slots[next].unlocked == 0);
            }
            if (buttons & PAD_TRIGGER_L) {
                do {
                    next = (next + 49) % 50;
                } while (gallery->slots[next].unlocked == 0);
            }
            if (next != old) {
                shown = &gallery->slots[next];
                shown->mode = BOTTLE_CAP_SLOT_INSPECTED;
                if (buttons & PAD_TRIGGER_R) {
                    gallery->slots[gallery->selected].mode = BOTTLE_CAP_SLOT_LEAVING_NEXT;
                    shown->x = 3.5f;
                    shown->y = 640.1f;
                } else {
                    gallery->slots[gallery->selected].mode = BOTTLE_CAP_SLOT_LEAVING_PREV;
                    shown->x = -4.75f;
                    shown->y = -640.1f;
                }
                shown->scale = 1.8f;
                Mtx44Identity(shown->spin);
                gallery->selected = next;
                PlayUISound(0x184);
            }
        }
        if (pad->prevSubstickX != 0) {
            BottleCapSlot *slot = &gallery->slots[gallery->selected];
            f32 sinA;
            f32 cosA;
            f32 a;
            f32 b;
            s32 row;

            SinCosPoly(&sinA, &cosA, 0.003125f * pad->prevSubstickX);
            for (row = 0; row < 3; row++) {
                a = slot->spin[row][0];
                b = slot->spin[row][2];
                slot->spin[row][0] = a * cosA - b * sinA;
                slot->spin[row][2] = b * cosA + a * sinA;
            }
        }
        if (pad->prevSubstickY != 0) {
            BottleCapSlot *slot = &gallery->slots[gallery->selected];
            f32 sinA;
            f32 cosA;
            f32 a;
            f32 b;
            s32 row;

            SinCosPoly(&sinA, &cosA, 0.003125f * pad->prevSubstickY);
            for (row = 0; row < 3; row++) {
                a = slot->spin[row][1];
                b = slot->spin[row][2];
                slot->spin[row][1] = a * cosA - b * sinA;
                slot->spin[row][2] = b * cosA + a * sinA;
            }
        }
        if (pad->prevStickY != 0) {
            BottleCapSlot *slot = &gallery->slots[gallery->selected];

            slot->scale += 0.005f * pad->prevStickY;
            if (slot->scale > 2.8f) {
                slot->scale = 2.8f;
                return;
            }
            if (slot->scale < 0.8f) {
                slot->scale = 0.8f;
            }
        }
        break;
    }
}

/*
 * 3-iteration Newton-Raphson refined reciprocal square root - the same
 * classic Gekko paired-single idiom as game/Vec3NormalizeH.c's
 * NormalizeVec3 (y1 = y0 * 0.5*(3 - x*y0^2)), but chained 3 times instead
 * of once for extra precision. Hand-transcribed directly from disasm
 * (real `ps_rsqrte`/`ps_muls1` paired-single ops, m2c can't decode either
 * - see kero_ps_math_asm_blocks memory); `register f32` locals let
 * MWCC's own allocator pick the physical f-regs, matching this project's
 * established asm-block idiom.
 */
static f32 RsqrtNewtonRaphson3(register f32 x) {
    register f32 y0, y1, coef;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        ps_rsqrte y0, x
        psq_l     coef, 0(pNRCoef), 0, 0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y0, y1, y0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y0, y1, y0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y1, y1, y0
    }
#endif // clang-format on
    return y1;
}

/**
 * @note Address: 0x8008BA30
 * @note Size: 0x4CC
 * @note Match: 76.48% (fuzzy)
 *
 * The Bottle Cap gallery screen's (game state 15, see game/BottleCapState.c)
 * top-level per-frame update+draw routine - called from
 * UpdateBottleCapState (game/BottleCapState_2.c) whenever frame
 * updates aren't suspended. Ground-truth disasm confirmed
 * (build/GKREB2/asm/auto_01_8008AF9C_text.s):
 *
 *  1. Resets text-window/render state, then calls DrawBottleCapGalleryPanel (game/
 *     DrawBottleCapGalleryPanel.c) to draw the screen's background/chrome (backdrop,
 *     selection highlight, name/tagline label, optional detail panel).
 *  2. If `ctx->0x1E` (a byte-range value) is nonzero, flashes the whole
 *     screen with a translucent olive tint (`0x28780A00 | (u8)ctx->0x1E`)
 *     - a transition/reveal flash.
 *  3. If `ctx->0x38 > -5.0f`, loops all 50 grid slots (`ctx+0x50`, stride
 *     0xA0): for every slot whose own +0x8 field lands within
 *     (-3.5, 3.5) of the camera's own dolly position, computes a 2D
 *     offset between the focus actor (`g_scene->0xC`) and the
 *     slot, normalizes it with a 3x-refined reciprocal-sqrt (see
 *     `RsqrtNewtonRaphson3` above), builds a small orientation matrix
 *     from it (`Mtx44Identity`/ConcatMtx44/ScaleMtx44ByAxisVec/`Mtx44ToMtx33`),
 *     and applies it to both the slot's own actor (if spawned, `slot->0`)
 *     and a fixed "spotlight" actor (`g_actorTable[0x13]`) via
 *     DrawShapeNode - reads as "tilt the hovered/nearby icons and a
 *     spotlight to face the camera". Real semantic meaning of
 *     ConcatMtx44/ScaleMtx44ByAxisVec/DrawShapeNode themselves is NOT independently
 *     confirmed; only their call shape here is.
 *  4. Restores render state, then if `ctx->0x20` (a byte-range value) is
 *     nonzero, draws a cursor/selection-pulse highlight (3 quads tinted
 *     `0xFFFFFF | (u8)ctx->0x20` as alpha) around the message-channel-
 *     bound icon at render-slot indices 5/6/7.
 *  5. If `0 <= ctx->0x3c < 480.0f` and `ctx->0x20 != 0`, loops the 50
 *     grid slots again and, for every slot whose own +0xC "growth"
 *     field lands within (-640, 640), fires 2 `DrawMultilineText`
 *     "reveal sparkle" events at screen-space positions derived from
 *     that growth value plus fixed offsets - matches a 640x480 render
 *     target.
 *  6. Runs 2 independent one-shot widget-flush hooks
 *     (`DrawScreenFadeOverlay`/`DrawFadeState`) gated by their own flag bytes
 *     (`g_screenFadeOverlay`/`g_fadeState`), then finishes the frame.
 *
 * NonMatching (74.4% fuzzy, ninja build/GKREB2/report.json 2026-09-05):
 * control flow, field offsets and call arguments cross-checked directly
 * against ground-truth disasm (not just m2c's guess, which can't decode
 * the paired-single rsqrt at all). Remaining gap is register-allocation/
 * stack-frame-shape residual (retail uses a dynamic-stack-alignment
 * prologue for its larger frame; our smaller frame doesn't need one) plus
 * a swapped f1/f2 register pair through the whole rsqrt refinement -
 * logic-identical, not chased further. Real struct/field names for the
 * gallery's own `ctx` context and its 0xA0-byte grid slot record are
 * still largely unconfirmed beyond the offsets named above.
 */
void UpdateBottleCapGallery(BottleCapGallery *ctx) {
    TexturedRect *base = lbl_8016DA20; /* kept live the whole function - real disasm holds this in one register (r31) from entry to return, same convention as game/DrawBottleCapGalleryPanel.c */
    s32 i;

    ResetRenderState();
    SetTextRenderState();
    DrawBottleCapGalleryPanel(ctx);

    if (ctx->flashAlpha != 0) {
        u32 flashColor = 0x28780A00U | (u8) ctx->flashAlpha;

        SetTexturedBlendState();
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        SetTevPresetA(1);
        DrawColoredQuad(&base[1], 1, flashColor);
    }

    RestoreRenderState();
    DrawChampionSceneFrame(g_scene);
    SetRenderOption(RENDER_OPTION_0x8B, g_scene->field0x08);

    if (ctx->titleX > -5.0f) {
        SceneView *view = g_scene->activeView;
        Mtx44 identA; /* built once, never mutated - passed as every DrawShapeNode call's constant 4th arg below */

        SetVec3(&view->camera.eye.x, 0.0f, 0.5f, -1.4f);
        UpdateSceneViewPlanes(view);
        ClearStreamBuffer(g_scene->streamBuffer);
        Mtx44Identity(identA);

        for (i = 0; i < 0x32; i++) {
            BottleCapSlot *slot = &ctx->slots[i];
            f32 slotX = slot->x;

            if ((slotX > -3.5f) && (slotX < 3.5f)) {
                Mtx44 identB;
                Mtx44 rowMtx;
                f32 axisVec[3];
                f32 dx = view->camera.eye.x - slotX;
                f32 dy = view->camera.eye.z - 2.5f;
                f32 distSq = (dx * dx) + (dy * dy);
                Actor *targetActor;

                Mtx44Identity(identB);

                if (distSq != 0.0f) {
                    f32 rsqrt = RsqrtNewtonRaphson3(distSq);
                    dx *= rsqrt;
                    dy *= rsqrt;
                }

                /* Embed the normalized 2D (dx,dy) offset directly as the
                 * X/Z basis rows of a rotation matrix - no trig needed. */
                M2C_FIELD(identB, f32 *, 0x00) = -dy; /* row0.x */
                M2C_FIELD(identB, f32 *, 0x08) = dx;  /* row0.z */
                M2C_FIELD(identB, f32 *, 0x20) = -dx; /* row2.x */
                M2C_FIELD(identB, f32 *, 0x28) = -dy; /* row2.z */

                axisVec[0] = slot->scale;
                axisVec[1] = slot->scale;
                axisVec[2] = 1.0f;

                ConcatMtx44(rowMtx, slot->modelMtx, identB);
                ConcatMtx44(identB, rowMtx, slot->spin);
                ScaleMtx44ByAxisVec(identB, axisVec);

                targetActor = slot->model;
                if (targetActor != NULL) {
                    targetActor->pos.x = slotX;
                    targetActor->pos.z = 2.5f;
                    targetActor->pos.y = ctx->titleX;
                    Mtx44ToMtx33(identB, targetActor->rotMtx);
                    DrawShapeNode(view, targetActor, g_scene->shapeTable, identA);
                }

                {
                    Actor *spotlightActor = g_actorTable[19];

                    spotlightActor->pos.x = slotX;
                    spotlightActor->pos.z = 2.5f;
                    spotlightActor->pos.y = ctx->titleX;
                    Mtx44ToMtx33(identB, spotlightActor->rotMtx);
                    DrawShapeNode(g_scene->activeView, spotlightActor, g_scene->shapeTable, identA);
                }
            }
        }

        fn_8012DD0C(g_scene->activeView, (u32 *) g_scene->streamBuffer);
    }

    SetTextRenderState();

    if (ctx->infoAlpha != 0) {
        u32 cursorColor = 0xFFFFFF00U | (u8) ctx->infoAlpha;
        void *countHolder;
        u16 count;
        void *item;

        countHolder = g_actorTable[5];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) g_scene->shapeTable + count * 8;
        EnableBlendingB();
        BindTextTexture(M2C_FIELD(item, ShapeRecord **, 8)->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&base[0x67], 1, cursorColor, 0x1E0, 0x120);

        countHolder = g_actorTable[6];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) g_scene->shapeTable + count * 8;
        EnableBlendingB();
        BindTextTexture(M2C_FIELD(item, ShapeRecord **, 8)->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&base[0x68], 1, cursorColor, 0x20, 0x20);
        DrawColoredQuadOffset(&base[0x69], 1, cursorColor, 0x220, 0x20);
    }

    if ((ctx->titleY < 480.0f) &&
        (ctx->infoAlpha != 0) &&
        !(ctx->titleY > 480.0f)) {
        SetFontAtlas(0);

        for (i = 0; i < 0x32; i++) {
            BottleCapSlot *slot = &ctx->slots[i];
            f32 growth = slot->y;

            if ((growth > -640.0f) && (growth < 640.0f)) {
                BottleCapEntry *entry = &g_activeBottleCapTable[i];
                s32 x = (s32) (426.0f + ctx->titleY - 80.0f);

                DrawMultilineText((s32) (85.0f + growth), x, 0x12, 0x15, 2,
                                          entry->name, (u32) -1);

                x = (s32) (380.0f + ctx->titleY);
                DrawMultilineText((s32) (85.0f + growth), x, 0x12, 0x15, 2,
                                          entry->desc, (u32) -1);
            }
        }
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

/*
 * Binds the texture of the message-channel render-slot handle
 * `g_actorTable[slotIdx]` (a "count" index into `g_scene`'s own
 * +0x4C array of 8-byte records, whose own +0x8 field is the textured
 * object bound below) - the SAME `g_actorTable[N]->0x14`-count-indexed
 * `g_scene->0x4C` lookup game/ShopGridBadgeDraw.c's own
 * DrawShopGridBadges already confirmed real. Factored into a helper
 * purely for readability (this exact 6-instruction sequence repeats 5
 * times in the real function with only the slot index changing) - not
 * expected to be codegen-neutral with retail's inlined copies.
 */
static void BindMessageChannelTexture(s32 slotIdx) {
    ShapeRecord *shape = g_scene->shapeTable->entries[(g_actorTable[slotIdx])->param2].shape;

    EnableBlendingB();
    BindTextTexture(shape->firstPrimitive.textureId);
}

/**
 * @note Address: 0x8008BEFC
 * @note Size: 0x47C
 * @note Match: 76.74% (fuzzy)
 *
 * The Bottle Cap gallery screen's (game state 15, see game/BottleCapState.c)
 * background/chrome draw pass - called once per frame from UpdateBottleCapGallery
 * (game/UpdateBottleCapGallery.c, the gallery's own top-level per-frame update+draw
 * routine) before that function's own flash-overlay/hover-rotation/cursor-
 * pulse work. Ground-truth disasm confirmed (build/GKREB2/asm/
 * auto_01_8008AF9C_text.s):
 *
 *  1. Draws a slowly-rotating background panel quad (`lbl_8016DA20[0]`) at
 *     an angle eased from `ctx->0x34` (a free-running timer, incremented
 *     every frame by fn_8008AF9C) via SinPoly.
 *  2. Draws 2 more static message-channel-textured quads
 *     (`lbl_8016DA20[2]`, using render-slot index 5).
 *  3. Draws a pulsing highlight box behind the currently-focused grid
 *     slot (`lbl_8016DA20[0x35 + ctx->0x30]`) - color is R=G=(u8)(255*
 *     easedAngle), B=0, A=0xFF, i.e. a pulsing yellow underline whose
 *     brightness oscillates between roughly 0.65 and 1.0 of full (255 *
 *     (0.35*ease+0.65)).
 *  4. Re-binds render-slot index 5's texture (setup for the "new item"
 *     markers below).
 *  5. If `ctx->0x1B` is set, loops the 50 grid slots (`ctx+0x50`, stride
 *     0xA0) and draws a small marker quad (`lbl_8016DA20[i+3]`) for every
 *     slot whose own +0x5 byte is set - reads as a per-slot "newly
 *     unlocked" marker icon.
 *  6. Looks up the currently-focused slot id (`ctx->0x2C`) in the 50-bit
 *     unlock bitmask at `g_currentSaveSlot`'s own +0x32 byte offset (the
 *     SAME bit-test shape as game/ActorEventHandlerCluster_80026A30.c's
 *     OpTestBottleCapUnlocked) and forwards either the unlocked entry's
 *     real name (`table[id].field0`) or its locked tagline
 *     (`table[id].field1`, offset +4) to `DrawMultilineText` as
 *     the label text - confirms the previously-documented "unlocked name
 *     vs. locked tagline" display mechanism exactly.
 *  7. If `ctx->0x1A` is set (a "show detail panel" flag), draws a 9-slice
 *     description-panel background (`lbl_8016DA20[0x6A..0x78]`, a mix of
 *     plain quads and corner-stretched `DrawQuadAtCorners` panels) and
 *     forwards a fixed header/label string (`g_activeVsSetupStringTable`'s own +0x30
 *     field - a different, un-identified opaque table, NOT the per-item
 *     gallery table) as a second `DrawMultilineText` label.
 *
 * NonMatching (71.9% fuzzy, ninja build/GKREB2/report.json 2026-09-05):
 * control flow, field offsets and call arguments cross-checked directly
 * against ground-truth disasm (not just m2c's guess); the 3D look-at/
 * rotation math this function doesn't touch lives in
 * UpdateBottleCapGallery instead. Remaining gap is register-
 * allocation residuals, mostly in the 9-slice detail-panel block's own
 * argument-loading order - logic-identical, not chased further. Real
 * struct/field names for the 0xA0-byte grid slot record and the
 * gallery's own `ctx` context are still largely unconfirmed beyond the
 * offsets named above.
 */
void DrawBottleCapGalleryPanel(BottleCapGallery *ctx) {
    TexturedRect *base = lbl_8016DA20; /* kept live the whole function - real disasm holds this in one register (r30) from entry to return */
    f32 easedAngle;
    s32 focusedId;
    u32 highlightColor;
    u8 highlightByte;
    s32 i;

    easedAngle = 0.35f * SinPoly(ctx->spin) + 0.65f;

    BindMessageChannelTexture(4);
    SetTevPresetB(1);
    DrawQuad(&base[0], 1);

    BindMessageChannelTexture(5);
    SetTevPresetB(1);
    DrawQuad(&base[2], 1);

    BindMessageChannelTexture(7);
    SetTevPresetA(1);

    highlightByte = (u8) (s32) (255.0f * easedAngle);
    highlightColor = ((u32) highlightByte << 24) | ((u32) highlightByte << 16) | 0xFFU;
    DrawColoredQuad(&base[0x35 + ctx->previousSelected], 1, highlightColor);

    BindMessageChannelTexture(5);

    if (ctx->unlockedCount != 0) {
        SetTevPresetB(1);
        for (i = 0; i < 0x32; i++) {
            if (ctx->slots[i].unlocked != 0) {
                DrawQuad(&base[2 + i + 1], 1);
            }
        }
    }

    focusedId = ctx->selected;
    SetFontAtlas(0);
    {
        u8 *unlockBits = (u8 *) g_currentSaveSlot;
        BottleCapEntry *entry = &g_activeBottleCapTable[focusedId];
        const char *label;

        if (unlockBits[(focusedId >> 3) + 0x32] & (1 << (focusedId & 7))) {
            label = entry->name; /* unlocked: real name */
        } else {
            label = entry->tagline; /* locked: tagline */
        }
        DrawMultilineText(0x29, 0x18D, 0x12, 0x18, 1, label, 0x362F2DFFU);
    }

    if (ctx->hideUi != 0) {
        BindMessageChannelTexture(6);
        SetTevPresetB(1);
        DrawQuadOffsetXY(&base[0x6A], 1, 0xC8, 0x96);
        DrawQuadAtCorners(&base[0x6B], 1, 0xC8, 0xCE, 0xE8, 0x106);
        DrawQuadOffsetXY(&base[0x6C], 1, 0xC8, 0x106);
        DrawQuadAtCorners(&base[0x6D], 1, 0xE8, 0x96, 0x190, 0xCE);
        DrawQuadAtCorners(&base[0x6E], 1, 0xE8, 0xCE, 0x190, 0x106);
        DrawQuadAtCorners(&base[0x6F], 1, 0xE8, 0x106, 0x190, 0x126);
        DrawQuadOffsetXY(&base[0x70], 1, 0x190, 0x96);
        DrawQuadAtCorners(&base[0x71], 1, 0x190, 0xCE, 0x1B0, 0x106);
        DrawQuadOffsetXY(&base[0x72], 1, 0x190, 0x106);
        DrawQuadOffsetXY(&base[0x73], 1, 0x11E, 0x9C);
        DrawQuadOffsetXY(&base[0x74], 1, 0xF7, 0x9A);
        DrawQuadOffsetXY(&base[0x74], 1, 0x164, 0x9A);
        DrawQuadOffsetXY(&base[0x75], 1, 0xE0, 0xA1);
        DrawQuadOffsetXY(&base[0x75], 1, 0x181, 0xA1);
        DrawQuadOffsetXY(&base[0x76], 1, 0xEB, 0xC9);
        DrawQuadOffsetXY(&base[0x77], 1, 0xEB, 0xE1);
        DrawQuadOffsetXY(&base[0x78], 1, 0xEB, 0xF9);
        SetFontAtlas(0);
        DrawMultilineText(0x117, 0xCB, 0x12, 0x18, 1, g_activeVsSetupStringTable->itemGalleryHeaderPrompt, 0x1E6173FFU);
    }
}

/**
 * @note Address: 0x8008C378
 * @note Size: 0x48
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_BOCAP (15)'s real exit handler - see game/GameStates.c's
 * own dispatch table. Mutes the ambient sound channel, clears pad
 * slot 1's flags, resets the scene, then unconditionally frees
 * the state blob and clears the pointer.
 */
void ExitBottleCapState(void) {
    SetAmbientSoundChannel(0, 0);
    ClearPadSlotFlags(1U);
    ResetScene(g_scene);
    Z_Free(g_bottleCapState);
    g_bottleCapState = NULL;
}

/* Real pooled .sdata2 float constants (each a real named symbol retail
 * references directly, not an anonymous literal-pool slot - required
 * for the relocation to match, see kero_register_tiebreak_playbook's
 * "anonymous-vs-named pooled constant" rule). Real per-constant purpose
 * unconfirmed beyond their one use site each below. */

/**
 * @note Address: 0x8008C3C0
 * @note Size: 0x294
 * @note Match: 94.17% (fuzzy)
 *
 * GAME_STATE_BOCAP (15)'s real init handler - see game/GameStates.c's
 * own dispatch table. Allocates+zeros a 0x1F90-byte state blob into
 * g_bottleCapState, resets the scene/font atlases, and runs the
 * same SetDvdReadMode(1)/LoadStateScene/SetSyncDvdRead sequence game/
 * InitVsArenaState.c's own comment already documents (here with
 * `g_stateAssetTable+0x18`, a different sub-field of that shared config
 * table than VS Arena's own `+0xCC`).
 *
 * Builds the state's own 50-entry, 0xA0-byte-stride gallery slot array
 * (state+0x50 - the SAME real "0xA0-byte grid slot record" game/
 * DrawBottleCapGalleryPanel.c/game/UpdateBottleCapGallery.c's
 * own comments already document reading via `ctx+0x50+i*0xA0`, not yet
 * given real per-field names in either file - kept as raw offset casts
 * here too for consistency): for each of the 50 real Bottle Cap ids,
 * tests bit `id&7` of `g_currentSaveSlot`'s own `+(id>>3)+0x32` byte
 * (the CONFIRMED 50-bit unlock bitmask, see include/game/
 * SaveSlotState.h's own extensive writeup) and marks the slot's own
 * +5 byte + counts it in a running "how many unlocked" total (stored
 * to the state's own +0x1B byte after the loop) if set. Unconditionally
 * (whether unlocked or not) for every slot: copies a per-cap render-
 * model handle from `g_actorTable[199+i]` into the slot's own +0, sets
 * 3 fixed per-slot floats (+8/+0xC/+0x10), expands that render model's
 * own +0x44 Mtx33 into the slot's own +0x60 Mtx44 (Mtx33ToMtx44Alt),
 * and (if the render model handle is non-NULL) ORs 2 fixed bits into
 * its own +0x10 field.
 *
 * Tail: ConfigurePadRepeatState(1, 0xF, 8, 4) (same shared sound-channel-setup
 * call other Init*State siblings use, different literal args),
 * ActivateSceneView(g_scene, 0) to get a real actor pointer, several
 * fixed-constant field writes on it (+0x2F0 clear, SetVec3 3-float
 * setup, +0x164, UpdateSceneViewProjection, then a literal 3x4 identity-ish matrix
 * written to +0xC..+0x2C), a fade from opaque to transparent black on
 * g_screenFadeOverlay (kBottleCapFadeInStart -> kBottleCapFadeInEnd), and
 * SetAmbientSoundChannel(0, 7).
 *
 * Remaining gap: register allocation inside the 50-entry loop and the
 * register holding the identity-matrix constant; the tail from the fade
 * setup through the epilogue matches.
 */
void InitBottleCapState(void) {
    Scene *scene = g_scene;
    void *saveSlot = g_currentSaveSlot;
    BottleCapGallery *state;
    u8 unlockedCount;
    s32 i;
    AlignedColor4f colorStart;
    AlignedColor4f colorEnd;

    state = Z_Malloc(sizeof(BottleCapGallery));
    g_bottleCapState = state;
    memset(state, 0, sizeof(BottleCapGallery));
    state->mode = BOTTLE_CAP_GALLERY_BROWSE;
    state->infoAlpha = 0xFF;

    ResetScene(scene);
    ResetFontAtlases();
    SetDvdReadMode(1);
    LoadStateScene(scene, &g_stateAssetTable[6], FALSE, NULL);
    SetSyncDvdRead();

    unlockedCount = 0;
    {
        BottleCapSlot *slot = state->slots;

        for (i = 0; i < 0x32; i++, slot++) {
            Actor *model;

            if (*(u8 *) ((u8 *) saveSlot + (i >> 3) + 0x32) & (1 << (i & 7))) {
                slot->unlocked = 1;
                unlockedCount += 1;
            }

            model = g_actorTable[199 + i];
            slot->model = model;
            slot->x = 3.6f;
            slot->y = 640.1f;
            slot->scale = 1.8f;
            Mtx33ToMtx44Alt(slot->modelMtx, model->rotMtx);
            if (model != NULL) {
                model->flags |= 0x60100040;
            }
        }
    }
    state->unlockedCount = unlockedCount;
    state->titleX = -5.1f;
    state->titleY = 480.1f;

    ConfigurePadRepeatState(1, 0xF, 8, 4);

    ActivateSceneView(scene, 0);

    {
        void *actor = scene->activeView;

        *(u8 *) ((u8 *) actor + 0x2F0) = 0;
        SetVec3(actor, 0.0f, 0.5f, -1.4f);
        *(f32 *) ((u8 *) actor + 0x164) = 0.9599311f;
        UpdateSceneViewProjection(actor);
        *(f32 *) ((u8 *) actor + 0xC) = 1.0f;
        *(f32 *) ((u8 *) actor + 0x10) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x14) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x18) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x1C) = 1.0f;
        *(f32 *) ((u8 *) actor + 0x20) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x24) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x28) = 0.0f;
        *(f32 *) ((u8 *) actor + 0x2C) = 1.0f;
    }

    colorStart.c = kBottleCapFadeInStart;
    colorEnd.c = kBottleCapFadeInEnd;

    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, 1.0f, 0.5f);
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 7);
}
