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

/**
 * @note Address: 0x8008AF9C
 * @note Size: 0x2AC
 * @note Match: 99.65% (fuzzy)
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
    f32 frameTime = kBottleCapFrameTime;
    s32 frame;

    gallery->spin = gallery->spin + kBottleCapSpinStep;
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
            gallery->titleX += kBottleCapEaseRate * (kBottleCapEaseTarget - gallery->titleX);
            gallery->titleY += kBottleCapEaseRate * -gallery->titleY;
        } else {
            s32 flash = gallery->flashAlpha;

            if (flash != 0) {
                gallery->flashAlpha = flash - 0xF;
            }
            gallery->titleX += kBottleCapEaseRateSlow * (kBottleCapStateFieldA - gallery->titleX);
            gallery->titleY += kBottleCapEaseRate * (kBottleCapEntryOffsetY - gallery->titleY);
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
                slot->x = kBottleCapEntryOffsetX;
                slot->y = kBottleCapEntryOffsetY;
                break;
            case BOTTLE_CAP_SLOT_INSPECTED:
                slot->x += kBottleCapEaseRate * -slot->x;
                slot->y += kBottleCapEaseRate * -slot->y;
                break;
            case BOTTLE_CAP_SLOT_LEAVING_NEXT:
                slot->x += kBottleCapSlotEaseRate * (kBottleCapSlotTargetX - slot->x);
                slot->y += kBottleCapSlotEaseRate * (kBottleCapSlotTargetY - slot->y);
                break;
            case BOTTLE_CAP_SLOT_LEAVING_PREV:
                slot->x += kBottleCapSlotEaseRate * (kBottleCapEntryOffsetX - slot->x);
                slot->y += kBottleCapSlotEaseRate * (kBottleCapEntryOffsetY - slot->y);
                break;
            }
        }

        TickChampionSceneFrame(g_scene, kBottleCapFrameTime);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, kBottleCapFrameTime);
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, kBottleCapFrameTime);
        }
    }
}

/**
 * @note Address: 0x8008B248
 * @note Size: 0x7E8
 * @note Match: 95.39% (fuzzy)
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
 * cap, and the left stick's Y zooms it between kBottleCapScaleMin and
 * kBottleCapScaleMax. BOTTLE_CAP_GALLERY_LEAVE waits for the fade to end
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
                if (gallery->age > kBottleCapActorHalf) {
                    AlignedColor4f from;
                    AlignedColor4f to;

                    from.c = kBottleCapFadeOutStart;
                    to.c = kBottleCapFadeOutEnd;
                    SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &from.c, &to.c, kBottleCapActorOne, kBottleCapActorHalf);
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
                                slot->x = kBottleCapActorZero;
                                slot->y = kBottleCapActorZero;
                                slot->scale = kBottleCapEntryScale;
                                Mtx44Identity(slot->spin);
                            } else {
                                slot->mode = BOTTLE_CAP_SLOT_GRID;
                                slot->x = kBottleCapEntryOffsetX;
                                slot->y = kBottleCapEntryOffsetY;
                                slot->scale = kBottleCapEntryScale;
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
            gallery->age = kBottleCapActorZero;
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
                    shown->x = kBottleCapSlideInX;
                    shown->y = kBottleCapEntryOffsetY;
                } else {
                    gallery->slots[gallery->selected].mode = BOTTLE_CAP_SLOT_LEAVING_PREV;
                    shown->x = kBottleCapSlideOutX;
                    shown->y = kBottleCapSlotTargetY;
                }
                shown->scale = kBottleCapEntryScale;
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

            SinCosPoly(&sinA, &cosA, kBottleCapStickToAngle * pad->prevSubstickX);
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

            SinCosPoly(&sinA, &cosA, kBottleCapStickToAngle * pad->prevSubstickY);
            for (row = 0; row < 3; row++) {
                a = slot->spin[row][1];
                b = slot->spin[row][2];
                slot->spin[row][1] = a * cosA - b * sinA;
                slot->spin[row][2] = b * cosA + a * sinA;
            }
        }
        if (pad->prevStickY != 0) {
            BottleCapSlot *slot = &gallery->slots[gallery->selected];

            slot->scale += kBottleCapZoomPerStick * pad->prevStickY;
            if (slot->scale > kBottleCapScaleMax) {
                slot->scale = kBottleCapScaleMax;
                return;
            }
            if (slot->scale < kBottleCapScaleMin) {
                slot->scale = kBottleCapScaleMin;
            }
        }
        break;
    }
}
