#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/WorldHubState.h"
#include "game/GameSystem.h"
#include "game/GetLanguage.h"
#include "game/LanguageStringTables.h"
#include "game/PlayUISound.h"
#include "game/HermiteBasis.h"
#include "game/SinCosPoly.h"
#include "game/AllocWidgetRecord.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/sweep/fn_800BA768.h"
#include "game/fn_800BAF34.h"
#include "game/DolphinRuntimeState.h"
#include "game/CollisionNode.h"
#include "game/PsVec.h"
#include "game/fabsf.h"

extern const f32 lbl_8029D384; /* 1.0f */
extern const f32 lbl_8029D390; /* 0.0f */
extern const f32 lbl_8029D394; /* -1.0f */

/* Retail generates this unit's code deferred: functions come out in
 * reverse definition order, which is how UpdateCourseSelectSelection
 * (the lower address) inlines RotateWorldCarousel. */
#pragma defer_codegen on
#pragma inline_depth(5)

/**
 * @note Address: 0x8004588C
 * @note Size: 0x130
 *
 * Turns the planet carousel (render slot 2's node) `blend` of the way
 * from world `from` to world `to`, eased: the node faces
 * (sin a, 0, cos a) for an angle between the two worlds'
 * g_worldHubCarouselAngles, taking the short way between the last world
 * (4) and the first (slot 5 repeats world 0 a full turn on).
 *
 * NonMatching: register numbering only (the clamped blend and 1.0 swap
 * f0/f2).
 */
void RotateWorldCarousel(s32 from, s32 to, f32 blend) {
    CollisionNode *planet = (CollisionNode *) g_renderSlotHandleTable[2];
    f32 fromAngle;
    f32 toAngle;
    f32 sinAngle;
    f32 cosAngle;

    if (from == 0 && to == 4) {
        from = 5;
    }
    if (from == 4 && to == 0) {
        to = 5;
    }
    blend = fabsf(blend);
    fromAngle = g_worldHubCarouselAngles[from];
    toAngle = g_worldHubCarouselAngles[to];
    if (blend > lbl_8029D384) {
        blend = lbl_8029D384;
    }
    SinCosPoly(&sinAngle, &cosAngle, (toAngle - fromAngle) * GetHermiteWeight01(blend) + fromAngle);
    planet->basisRow2.x = sinAngle;
    planet->basisRow2.y = lbl_8029D390;
    planet->basisRow2.z = cosAngle;
    CrossVec(&planet->basisRow1, &planet->basisRow2, &planet->basisRow0);
}

/* Shows the current world's name in the cursor widget. */
static inline void ShowWorldName(WorldHubState *state) {
    SetWidgetRecordText(state->cursorWidget, lbl_8016977C[GetLanguage()][state->currentWorldIndex]);
}

/**
 * @note Address: 0x800451D4
 * @note Size: 0x6B8
 *
 * World hub phase 7, picking a world and course. The first frame opens
 * the name widget. Holding X only raises the help overlay.
 *
 * While the carousel turns (target != current world) it advances
 * worldTransitionBlend by dt in the turn's direction; at +-1 the target
 * becomes current and its name is shown, otherwise the two worlds'
 * highlights cross-fade.
 *
 * Otherwise: B returns to phase 6 (sound 0x17B); on a world with
 * courses, A picks the cursor's course (sound 0x179, phase 10) and
 * up/down move the cursor, wrapping; left/right start turning to the
 * next/previous world (wrapping over five), which also refreshes the
 * widget. Moves play 0x177.
 *
 * NonMatching: register numbering only (inside the inlined
 * RotateWorldCarousel, as there).
 */
s32 UpdateCourseSelectSelection(WorldHubState *state, PadSlot *pad, f32 dt) {
    WorldHubWorld *world;
    s32 sound;

    if (state->phaseEntered == 0) {
        state->cursorWidget = AllocWidgetRecord(0x40, 0x140, 0xE, 5);
        if (state->cursorWidget != NULL) {
            state->cursorWidget->flags &= ~0x2000;
            state->cursorWidget->flags |= 0x8C20;
            SetWidgetTextOrigin(state->cursorWidget, 8, 8);
            state->cursorWidget->color = 0xFFFFFFFF;
            fn_800BAF34(state->cursorWidget, 0x12, 0x18);
            ShowWorldName(state);
        }
        state->phaseEntered = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        state->helpOverlayWanted = 1;
        return -1;
    }
    state->helpOverlayWanted = 0;

    if (state->currentWorldIndex != state->targetWorldIndex) {
        if (state->worldTransitionBlend > lbl_8029D390) {
            state->worldTransitionBlend += dt;
            RotateWorldCarousel(state->currentWorldIndex, state->targetWorldIndex, state->worldTransitionBlend);
            if (state->worldTransitionBlend >= lbl_8029D384) {
                state->worldSlots[state->currentWorldIndex].highlight = lbl_8029D390;
                state->worldSlots[state->targetWorldIndex].highlight = lbl_8029D384;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = lbl_8029D390;
                ShowWorldName(state);
            } else {
                state->worldSlots[state->currentWorldIndex].highlight -= dt;
                state->worldSlots[state->targetWorldIndex].highlight += dt;
            }
        } else if (state->worldTransitionBlend < lbl_8029D390) {
            state->worldTransitionBlend -= dt;
            RotateWorldCarousel(state->currentWorldIndex, state->targetWorldIndex, state->worldTransitionBlend);
            if (state->worldTransitionBlend <= lbl_8029D394) {
                state->worldSlots[state->currentWorldIndex].highlight = lbl_8029D390;
                state->worldSlots[state->targetWorldIndex].highlight = lbl_8029D384;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = lbl_8029D390;
                ShowWorldName(state);
            } else {
                state->worldSlots[state->currentWorldIndex].highlight -= dt;
                state->worldSlots[state->targetWorldIndex].highlight += dt;
            }
        }
    } else {
    world = &state->worldSlots[state->targetWorldIndex];
    sound = -1;
    if (pad->trg & PAD_BUTTON_B) {
        PlayUISound(0x17B);
        if (state->cursorWidget != NULL) {
            ToggleRecordFlagAndTeardown(state->cursorWidget);
            state->cursorWidget = NULL;
        }
        return 6;
    }
    if (world->courseCount != 0) {
        if (pad->trg & PAD_BUTTON_A) {
            if (state->cursorWidget != NULL) {
                ToggleRecordFlagAndTeardown(state->cursorWidget);
                state->cursorWidget = NULL;
            }
            PlayUISound(0x179);
            state->field0x14D = world->courses[state->cursorCourseIndex].characterId;
            state->field0x14E = world->courses[state->cursorCourseIndex].courseIndex;
            state->field0x14F = 0;
            return 10;
        }
        if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
            if (--state->cursorCourseIndex < 0) {
                state->cursorCourseIndex = world->courseCount - 1;
            }
            sound = 0x177;
        }
        if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
            if (++state->cursorCourseIndex >= world->courseCount) {
                state->cursorCourseIndex = 0;
            }
            sound = 0x177;
        }
    }
    if (pad->held & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
        state->worldTransitionBlend += dt;
        state->targetWorldIndex = state->currentWorldIndex + 1;
        if (state->targetWorldIndex >= 5) {
            state->targetWorldIndex = 0;
        }
    } else if (pad->held & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
        state->worldTransitionBlend -= dt;
        state->targetWorldIndex = state->currentWorldIndex - 1;
        if (state->targetWorldIndex < 0) {
            state->targetWorldIndex = 4;
        }
    }
    if (state->currentWorldIndex != state->targetWorldIndex) {
        fn_800BA768(state->cursorWidget);
        sound = 0x177;
    }
    if (sound >= 0) {
        PlayUISound(sound);
    }
    }
    return -1;
}
