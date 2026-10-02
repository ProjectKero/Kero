#include <dolphin/types.h>
#include "game/AdvanceEnding.h"
#include "game/EndingState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/TickChampionSceneFrame.h"
#include "game/DolphinRuntimeState.h"
#include "game/FadeState.h"

/**
 * @note Address: 0x8009FC0C
 * @note Size: 0x3F8
 * @note Match: 98.19% (fuzzy)
 *
 * Steps the ending (credits) sequence by `frames` frames of 1/30 s: the time
 * advances; every banner whose start time has passed scrolls up by one
 * frame's distance; the banner overlay and the full-screen overlay fade in and
 * out on fixed ramps of the time; the sequence is finished once the last
 * ramp is over. The scene and the screen fade overlay are stepped with it.
 */
void AdvanceEnding(EndingState *state, s32 frames) {
    f32 frameTime = lbl_8029EB78;
    f32 *startTimes;
    s32 frame;
    s32 i;

    for (frame = 0; frame < frames; frame++) {
        state->time = state->time + frameTime;
        if (state->variant != 0) {
            startTimes = (f32 *) lbl_80172D58;
            for (i = 0; i < 17; i++) {
                if (state->time > startTimes[i]) {
                    state->itemY[i] = state->itemY[i] - lbl_8029EB7C;
                }
            }
            if (state->time < lbl_8029EB80) {
                state->bannerAlpha = lbl_8029EB84;
            } else if (state->time < lbl_8029EB88) {
                state->bannerAlpha = (state->time - lbl_8029EB80) / lbl_8029EB8C;
            } else if (state->time < lbl_8029EB90) {
                state->bannerAlpha = lbl_8029EB94;
            } else if (state->time < lbl_8029EB98) {
                state->bannerAlpha = (state->time - lbl_8029EB98) / lbl_8029EB9C;
            } else {
                state->bannerAlpha = lbl_8029EB84;
            }
            if (state->time < lbl_8029EBA0) {
                state->overlayAlpha = lbl_8029EB84;
            } else if (state->time < lbl_8029EBA4) {
                state->overlayAlpha = (state->time - lbl_8029EBA0) / lbl_8029EB8C;
            } else if (state->time < lbl_8029EBA8) {
                state->overlayAlpha = lbl_8029EB94;
            } else if (state->time < lbl_8029EBAC) {
                state->overlayAlpha = (state->time - lbl_8029EBAC) / lbl_8029EBB0;
            } else {
                state->overlayAlpha = lbl_8029EB84;
            }
            if (state->time > lbl_8029EBB4) {
                state->finished = 1;
            }
        } else {
            startTimes = lbl_80172D20;
            for (i = 0; i < 14; i++) {
                if (state->time > startTimes[i]) {
                    state->itemY[i] = state->itemY[i] - lbl_8029EBB8;
                }
            }
            if (state->time < lbl_8029EBBC) {
                state->bannerAlpha = lbl_8029EB84;
            } else if (state->time < lbl_8029EBC0) {
                state->bannerAlpha = (state->time - lbl_8029EBBC) / lbl_8029EBC4;
            } else if (state->time < lbl_8029EBC8) {
                state->bannerAlpha = lbl_8029EB94;
            } else if (state->time < lbl_8029EBCC) {
                state->bannerAlpha = (state->time - lbl_8029EBCC) / lbl_8029EBD0;
            } else {
                state->bannerAlpha = lbl_8029EB84;
            }
            if (state->time < lbl_8029EBD4) {
                state->overlayAlpha = lbl_8029EB84;
            } else if (state->time < lbl_8029EBD8) {
                state->overlayAlpha = (state->time - lbl_8029EBD4) / lbl_8029EBDC;
            } else if (state->time < lbl_8029EBE0) {
                state->overlayAlpha = lbl_8029EB94;
            } else if (state->time < lbl_8029EBE4) {
                state->overlayAlpha = (state->time - lbl_8029EBE4) / lbl_8029EBE8;
            } else {
                state->overlayAlpha = lbl_8029EB84;
            }
            if (state->time > lbl_8029EBEC) {
                state->finished = 1;
            }
        }
        TickChampionSceneFrame(g_scene, frameTime);
        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, frameTime);
    }
}
