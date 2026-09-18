#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/HolePreviewState.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/ScreenFadeOverlay.h"
#include "game/fn_80141044.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/SaveSlotState.h"
#include "m2c_macros.h"

/* decrement-and-floor-clamp a fade counter, mirrors game/FadeUpPicwickOverlay.c (its increment-and-ceiling-clamp sibling) - see game/UpdateVsArenaSetupState.c's own comment */

extern PadSlot *g_padStatus;

/* confirmed real .sdata2 float constants, see build/GKREB2/asm/auto_09_8029C8A0_sdata2.s */
extern f32 lbl_8029EF70; /* 0.033333335, 1/30: fixed per-catch-up-frame delta */
extern f32 lbl_8029EF74; /* 0.16666667, 1/6: fadeA/fadeB "fade in" rate */
extern f32 lbl_8029EF78; /* 0.1: fadeA/fadeB "fade out" rate */
extern f32 lbl_8029EF7C; /* 0.0: timer re-arm threshold */
extern f32 lbl_8029EF80; /* 15.0 */
extern f32 lbl_8029EF84; /* 10.0 - deterministic re-arm: 10*rnd+15 */
extern f32 lbl_8029EF88; /* 2.0 */
extern f32 lbl_8029EF8C; /* 4.0 - random re-arm: 4*rnd+2 */

/**
 * @note Address: 0x800C6080
 * @note Size: 0x438
 * @note Match: 91.05%
 *
 * See game/HolePreviewState.h for the full writeup of this function's real
 * mode-dispatch/timer/fade mechanism (was fn_800C6080).
 */
void MaybeUpdateHolePreviewLogic(HolePreviewState *state, s32 catchUpFrames) {
    s32 tick;
    PadSlot *pad0;
    s8 stickX;
    s8 stickY;
    u32 input;
    u8 worldCleared;

    for (tick = 0; tick < catchUpFrames; tick++) {
        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        pad0 = state->pads[0];
        input = pad0->trg;

        /* Same "accumulate stick tilt into a synthetic phantom-d-pad trg
         * bit" idiom as VsArenaSetupState.stickXAccum/stickYAccum. */
        stickX = pad0->prevStickX;
        if (stickX < -0x1E) {
            if (state->stickXAccum == 0) {
                input |= 1; /* phantom LEFT */
            }
            state->stickXAccum = stickX + state->stickXAccum + 0x1E;
        } else if (stickX > 0x1E) {
            if (state->stickXAccum == 0) {
                input |= 2; /* phantom RIGHT */
            }
            state->stickXAccum = (stickX + state->stickXAccum) - 0x1E;
        } else {
            state->stickXAccum = 0;
        }

        stickY = pad0->prevStickY;
        if (stickY < -0x1E) {
            if (state->stickYAccum == 0) {
                input |= 4; /* phantom DOWN */
            }
            state->stickYAccum = stickY + state->stickYAccum + 0x1E;
        } else if (stickY > 0x1E) {
            if (state->stickYAccum == 0) {
                input |= 8; /* phantom UP */
            }
            state->stickYAccum = (stickY + state->stickYAccum) - 0x1E;
        } else {
            state->stickYAccum = 0;
        }

        if (state->stickXAccum < -500) {
            input |= 1;
            state->stickXAccum += 200;
        } else if (state->stickXAccum > 500) {
            input |= 2;
            state->stickXAccum -= 200;
        }

        if (state->stickYAccum < -500) {
            input |= 4;
            state->stickYAccum += 200;
        } else if (state->stickYAccum > 500) {
            input |= 8;
            state->stickYAccum -= 200;
        }

        state->xHeld = (u8) ((pad0->held & PAD_BUTTON_X) != 0);
        if (state->xHeld == 0) {
            if (input & PAD_BUTTON_B) {
                g_nextGameStateIndex = GAME_STATE_SAVE_SLOT_SELECT;
                g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            } else if (input & PAD_BUTTON_A) {
                MaybePlayUISound(0x178);
                switch (state->mode) {
                case 0: /* Course Select choice */
                    worldCleared = *((u8 *) g_currentSaveSlot + 0x42);
                    if (worldCleared == 0) {
                        state->pendingAction = 1;
                    } else if (*((u8 *) g_currentSaveSlot + 0x3A) == 0xF
                               && !(worldCleared & 0x40)) {
                        state->pendingAction = 2;
                    } else {
                        g_nextGameStateIndex = GAME_STATE_COURSE_SELECT;
                        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    }
                    break;
                case 1: /* VS Arena choice - the confirmed 19->20 edge */
                    g_nextGameStateIndex = GAME_STATE_VS_ARENA;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    break;
                case 2: /* internal-only pending sentinel */
                    g_nextGameStateIndex = GAME_STATE_LOADING;
                    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
                    break;
                }
            } else if (input & 8) { /* down: move cursor toward mode 0 */
                if (state->mode != 0) {
                    state->mode -= 1;
                    MaybePlayUISound(0x177);
                } else {
                    MaybePlayUISound(0x17C);
                }
            } else if (input & 4) { /* up: move cursor toward mode 1 */
                if (state->mode < 1) {
                    state->mode += 1;
                    MaybePlayUISound(0x177);
                } else {
                    MaybePlayUISound(0x17C);
                }
            }
        }

        if (state->mode != 0) {
            FadeUpPicwickOverlay(state->fadeB, lbl_8029EF74);
            FadeDownPicwickOverlay(state->fadeA, lbl_8029EF78);
        } else {
            FadeUpPicwickOverlay(state->fadeA, lbl_8029EF74);
            FadeDownPicwickOverlay(state->fadeB, lbl_8029EF78);
        }

        state->frameCounter += 1;
        state->timer -= lbl_8029EF70;
        if (state->timer < lbl_8029EF7C) {
            if (state->useRandomRetarget != 0) {
                state->useRandomRetarget = 0;
                state->timer = (lbl_8029EF84 * fn_80141044()) + lbl_8029EF80;
            } else {
                state->useRandomRetarget = (u8) ((MTRandomSmall() & 1) + 1);
                state->timer = (lbl_8029EF8C * fn_80141044()) + lbl_8029EF88;
            }
        }

        TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029EF70);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029EF70);
    }
}
