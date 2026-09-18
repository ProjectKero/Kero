#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/GetLanguage.h"
#include "game/StoreDualSlotValue.h"
#include "game/PlayUISound.h"
#include "game/HermiteBasis.h"
#include "game/SinCosPoly.h"
#include "game/AllocWidgetRecord.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/sweep/fn_800BA768.h"
#include "game/fn_800BAF34.h"

/* Real 3-arg signature (game/DrawableQuadSetters.c) - re-verified via
 * ground-truth disasm 2026-09-10: r4/r5 (0x12/0x18) are both genuinely
 * set up well before this call and never touched again, exactly
 * matching game/CharacterSelectState.c's own `fn_800BAF34(state->widget,
 * 0x12, 0x18)` call. The previous 1-arg comment here ("confirmed via
 * disasm") was wrong - fixed to match. */
/* real 1-arg "notify widget the underlying selection changed" call, confirmed via this file's own disasm */

extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment - only element [2] is used here */
extern f32 lbl_80168548[10]; /* real backing storage is game/sweep_data/sweep_data_80167448.c's own `u32 lbl_80168548[10]` (raw bit patterns - only the first 6 elements are real floats, the last 4 are packed byte pairs used elsewhere) - reinterpreted as f32 here to match this file's own real usage (indexed float loads only ever touch elements 0/4/5, per the wrap-remap logic below). Real values (decoded from the DOL): {pi, 1.885, 0.6283, -0.6283, -1.885, -pi} radians = {180, 108, 36, -36, -108, -180} degrees - 5 REAL carousel positions exactly 72 degrees apart (the +-180 entries are the same physical spot mod 2*pi), confirming a genuine 5-slot circular carousel layout. */

typedef void *PlanetNameRow[5]; /* matches game/sweep_data/sweep_data_801696EC.c's own typedef - 5 worlds/planets per language row */
extern PlanetNameRow lbl_8016977C[6]; /* 6 language rows, see that file's own writeup */

/**
 * @note Address: 0x800451D4
 * @note Size: 0x6B8
 * @note Match: 54.4% (fuzzy)
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-7 handler (lbl_8016850C[3+7], one
 * of the real 10-entry per-frame substep table MaybeUpdateCourseSelectState
 * dispatches through) - was fn_800451D4. Confirmed real 2 jobs:
 *
 * 1) ONE-TIME PHASE-ENTRY SETUP (state->phaseEntered == 0): opens a list-
 *    cursor widget (AllocWidgetRecord(0x40, 0x140, 0xe, 5)) and looks up +
 *    stores this world's own localized name/description via
 *    GetLanguage() -> lbl_8016977C[language][currentWorldIndex] ->
 *    MaybeStoreDualSlotValue(cursorWidget, name) - the exact "pick a
 *    planet" name/description lookup this session's earlier investigation
 *    had already traced to this function (see
 *    game/sweep_data/sweep_data_80143640.c's own "COURSE-SELECT" writeup).
 *    Re-run identically (with the NEW currentWorldIndex) once a world
 *    switch finishes committing, below.
 *
 * 2) PAD-DRIVEN CURSOR NAVIGATION + THE REAL 3D CAROUSEL ROTATION: while
 *    PAD_BUTTON_X is held, just latches state->helpOverlayWanted and bails
 *    (no navigation this frame). Otherwise: if a world switch is already
 *    in progress (targetWorldIndex != currentWorldIndex), advances
 *    worldTransitionBlend by +-dt (sign matches the ORIGINAL direction:
 *    the "increasing" and "decreasing" branches below are reached
 *    depending on whether worldTransitionBlend is currently positive or
 *    negative, not by re-reading pad input) and rebuilds the shared
 *    render slot's (`g_renderSlotHandleTable[2]`) own Y-axis rotation submatrix
 *    (offsets +0x44..+0x64, the SAME 9-float range game/BuildRotationMatrices.c's
 *    own `fn_801420F8` fills - see that file for the exact cos/0/-sin /
 *    0/1/0 / sin/0/cos cell shape) for the CURRENT eased angle: an angle
 *    blended between `lbl_80168548[kindA]` (currentWorldIndex's own
 *    carousel slot angle) and `lbl_80168548[kindB]` (targetWorldIndex's)
 *    via `GetHermiteWeight01(clamp(fabsf(worldTransitionBlend), 0, 1))`.
 *    kindA/kindB are normally just currentWorldIndex/targetWorldIndex,
 *    with one real special case: transitioning between slot 0 and slot 4
 *    (the 2 ends of the 5-slot circular list) substitutes index 5
 *    (lbl_80168548[5] == -pi, the SAME physical angle as index 0's +pi,
 *    just on the other side of the wrap) so the eased blend always turns
 *    the SHORT way around instead of spinning backward through the whole
 *    circle - this is real, deliberate carousel-wrap logic, not a bug.
 *    While a transition is in progress, the old world's `worldSlots[i]+8`
 *    highlight float fades toward 0 and the new one's fades toward 1 each
 *    frame (`+-dt`); once |worldTransitionBlend| reaches 1.0, the
 *    transition COMMITS: currentWorldIndex snaps to targetWorldIndex,
 *    worldTransitionBlend resets to 0, the 2 highlight floats snap to
 *    their final 0/1 values, and the new world's localized name is looked
 *    up/stored exactly like the one-time phase-entry setup above.
 *
 *    When NOT mid-transition (targetWorldIndex == currentWorldIndex),
 *    this instead reads pad input directly: PAD_BUTTON_A (when the
 *    current world has any courses, `worldSlots[cur]+0x10 != 0`) confirms
 *    the highlighted course (closes the cursor widget, plays sound 0x179,
 *    copies `worldSlots[cur][0x12/0x13 + cursorCourseIndex*2]` into
 *    state->field0x14D/field0x14E, clears field0x14F, and returns - the
 *    real retail return value here is whatever ForwardToInvokeSoundFnWithCriticalSection (both it and
 *    its caller MaybePlayUISound are already-confirmed TRUE 100% `void`
 *    functions) happens to leave in r3, a coincidentally-live register
 *    value not reproducible via a plain void call chain in portable C -
 *    same class as game/CharacterSelectState.c's own documented `heldOr`
 *    argument; returning 0 here is a flagged simplification, not a byte-
 *    exact transcription). PAD_BUTTON_UP/PAD_SYNTH_STICK_UP and
 *    PAD_BUTTON_DOWN/PAD_SYNTH_STICK_DOWN move `cursorCourseIndex` within
 *    the current world's own course list (wrapping at 0/courseCount).
 *    PAD_BUTTON_LEFT/PAD_SYNTH_STICK_LEFT and PAD_BUTTON_RIGHT/
 *    PAD_SYNTH_STICK_RIGHT (tested against `held`, not `trg` - held-to-
 *    repeat) begin a new world switch by nudging targetWorldIndex +-1
 *    (wrapping 0..4) and worldTransitionBlend by +-dt to kick off the
 *    transition above; if that changed targetWorldIndex away from
 *    currentWorldIndex, notifies the cursor widget (fn_800BA768) and
 *    queues UI sound 0x177 (also queued by a course-cursor move above -
 *    both share one `soundId` local; real retail instead leaves this as
 *    a genuinely uninitialized-looking leftover register across the
 *    whole block when NEITHER path fires, which plain C cannot express
 *    without introducing real undefined behavior - initializing it to -1
 *    "no sound" here is the honest, safe simplification, not a
 *    byte-exact transcription).
 *
 * The 3x3 rotation-submatrix rebuild itself is written here as plain
 * scalar field assignments matching fn_801420F8's own confirmed cos/sin
 * cell layout; real retail computes it with a hand/auto-vectorized
 * sequence of paired-single ps_merge/ps_neg instructions instead (visible
 * in build/GKREB2/asm/auto_01_800451D4_text.s) - logically identical, not
 * proven byte-identical, same documented simplification class as
 * game/ShopMenuGrid.c's own paired-single position-blend rewrite.
 *
 * NonMatching: real control flow, every field offset, every pad-bit mask
 * (PAD_BUTTON_A/UP/DOWN/LEFT/RIGHT plus their PAD_SYNTH_STICK_* siblings),
 * and the lbl_80168548 5-slot-carousel-angle table confirmed via full
 * ground-truth disasm cross-check; not byte-tuned against retail (honest
 * first-cut landing, same bar as game/UpdateVsArenaSetupState.c).
 *
 * REAL STRUCTURAL BUG found+fixed 2026-09-06 (50.5% -> 53.9% fuzzy, raw
 * size gap closed from 508 bytes to 136): the increasing/decreasing
 * transition-direction logic was NOT shared through one post-if/else block
 * as originally written - ground-truth disasm shows retail duplicates the
 * ENTIRE kindA/kindB-swap + GetHermiteWeight01/SinCosPoly + rotation-write
 * + commit-check sequence IN FULL, once per direction (2 separate
 * ~150-byte blocks), not one ~100-byte shared block reached via
 * `if (blend>0) blend+=dt; else blend-=dt;` before a single shared
 * continuation. Fixed by duplicating the C accordingly. The exact
 * per-branch completion-check formula could not be independently
 * re-derived byte-for-byte from the remaining disasm (both blocks reuse a
 * leftover FP register whose contents depend on prior paired-single
 * scheduling in a way that wasn't safely untangleable without live
 * compiler experimentation) - kept as the same honest `progress >= 1.0f`
 * check in both copies. Remaining ~136-byte gap is almost entirely the
 * already-documented paired-single vectorization difference above,
 * doubled (once per branch) now that the branches are properly split.
 */
s32 MaybeUpdateCourseSelectSelection(CourseSelectState *state, PadSlot *pad, f32 dt) {
    if (state->phaseEntered == 0) {
        void *widget = (void *) AllocWidgetRecord(0x40, 0x140, 0xe, 5);
        state->cursorWidget = widget;

        if (widget != NULL) {
            u16 *flags = (u16 *) ((u8 *) widget + 0x20);
            s32 lang;
            s32 world;

            *flags &= ~0x2000;
            *flags |= 0x8c20;
            *((u8 *) widget + 0x1c) = 8;
            *((u8 *) widget + 0x1d) = 8;
            *(s32 *) ((u8 *) widget + 0x38) = -1;
            fn_800BAF34(widget, 0x12, 0x18);

            lang = GetLanguage(0);
            world = state->currentWorldIndex;
            MaybeStoreDualSlotValue(widget, (u32) lbl_8016977C[lang][world]);
        }
        state->phaseEntered = 1;
    }

    if (pad->held & PAD_BUTTON_X) {
        state->helpOverlayWanted = 1;
        return -1;
    }
    state->helpOverlayWanted = 0;

    if (state->targetWorldIndex != state->currentWorldIndex) {
        u8 *renderSlot;

        if (state->worldTransitionBlend == 0.0f) {
            /* real retail: exactly-zero blend freezes here and does
             * nothing until nudged again by pad input below (this branch
             * is only reachable on the very first frame after a switch is
             * requested, since the pad-input path always adds/subtracts a
             * nonzero dt before setting targetWorldIndex). */
            return -1;
        }

        renderSlot = (u8 *) g_renderSlotHandleTable[2];

        /* BUG FIX: retail does NOT share this logic between the
         * increasing/decreasing directions via a single post-if/else
         * block - ground-truth disasm shows the ENTIRE kindA/kindB swap +
         * GetHermiteWeight01/SinCosPoly + rotation-submatrix-write +
         * commit-check sequence duplicated in full, once per direction
         * (2 near-identical ~150-byte blocks, not 1 shared ~100-byte
         * block) - a real, sizable structural difference, not a register
         * tie-break. Kept the completion check as the same honest
         * `progress >= 1.0f` formula in both copies (this project's own
         * documented simplification for this exact family of check - see
         * this file's own top comment about the `heldOr`-class leftover-
         * register cases elsewhere in this cluster). */
        if (state->worldTransitionBlend > 0.0f) {
            s32 kindA = state->currentWorldIndex;
            s32 kindB = state->targetWorldIndex;
            f32 progress;
            f32 ease;
            f32 angle;
            f32 outSin, outCos;

            if (kindA == 0 && kindB == 4) {
                kindA = 5;
            } else if (kindA == 4 && kindB == 0) {
                kindB = 5;
            }

            state->worldTransitionBlend += dt;

            progress = state->worldTransitionBlend;
            if (progress < 0.0f) {
                progress = -progress;
            }
            if (progress > 1.0f) {
                progress = 1.0f;
            }
            ease = GetHermiteWeight01(progress);
            angle = lbl_80168548[kindA] + (lbl_80168548[kindB] - lbl_80168548[kindA]) * ease;
            SinCosPoly(&outSin, &outCos, angle);

            /* real cos/0/-sin / 0/1/0 / sin/0/cos Y-axis rotation submatrix -
             * SAME cell layout as game/BuildRotationMatrices.c's own
             * fn_801420F8, hand-rebuilt here every frame during a
             * transition instead of calling it (see this file's own top
             * comment - retail actually computes this via a
             * paired-single ps_merge/ps_neg vector sequence instead of
             * plain scalar stores, kept as scalar here per that same
             * accepted simplification). */
            *(f32 *) (renderSlot + 0x44) = outCos;
            *(f32 *) (renderSlot + 0x48) = 0.0f;
            *(f32 *) (renderSlot + 0x4c) = -outSin;
            *(f32 *) (renderSlot + 0x50) = 0.0f;
            *(f32 *) (renderSlot + 0x54) = 1.0f;
            *(f32 *) (renderSlot + 0x58) = 0.0f;
            *(f32 *) (renderSlot + 0x5c) = outSin;
            *(f32 *) (renderSlot + 0x60) = 0.0f;
            *(f32 *) (renderSlot + 0x64) = outCos;

            if (progress >= 1.0f) {
                /* transition complete: snap currentWorldIndex to
                 * targetWorldIndex, reset the blend, snap both worlds' own
                 * highlight floats to their final 0/1 values, and re-run
                 * the name lookup for the newly-committed world. */
                s32 lang;
                *(f32 *) (state->worldSlots[state->currentWorldIndex] + 8) = 0.0f;
                *(f32 *) (state->worldSlots[state->targetWorldIndex] + 8) = 1.0f;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = 0.0f;

                lang = GetLanguage(0);
                MaybeStoreDualSlotValue(state->cursorWidget,
                    (u32) lbl_8016977C[lang][(u32) state->currentWorldIndex]);
            } else {
                f32 *oldHighlight = (f32 *) (state->worldSlots[state->currentWorldIndex] + 8);
                f32 *newHighlight = (f32 *) (state->worldSlots[state->targetWorldIndex] + 8);
                *oldHighlight -= dt;
                *newHighlight += dt;
            }
        } else {
            s32 kindA = state->currentWorldIndex;
            s32 kindB = state->targetWorldIndex;
            f32 progress;
            f32 ease;
            f32 angle;
            f32 outSin, outCos;

            if (kindA == 0 && kindB == 4) {
                kindA = 5;
            } else if (kindA == 4 && kindB == 0) {
                kindB = 5;
            }

            state->worldTransitionBlend -= dt;

            progress = state->worldTransitionBlend;
            if (progress < 0.0f) {
                progress = -progress;
            }
            if (progress > 1.0f) {
                progress = 1.0f;
            }
            ease = GetHermiteWeight01(progress);
            angle = lbl_80168548[kindA] + (lbl_80168548[kindB] - lbl_80168548[kindA]) * ease;
            SinCosPoly(&outSin, &outCos, angle);

            *(f32 *) (renderSlot + 0x44) = outCos;
            *(f32 *) (renderSlot + 0x48) = 0.0f;
            *(f32 *) (renderSlot + 0x4c) = -outSin;
            *(f32 *) (renderSlot + 0x50) = 0.0f;
            *(f32 *) (renderSlot + 0x54) = 1.0f;
            *(f32 *) (renderSlot + 0x58) = 0.0f;
            *(f32 *) (renderSlot + 0x5c) = outSin;
            *(f32 *) (renderSlot + 0x60) = 0.0f;
            *(f32 *) (renderSlot + 0x64) = outCos;

            if (progress >= 1.0f) {
                s32 lang;
                *(f32 *) (state->worldSlots[state->currentWorldIndex] + 8) = 0.0f;
                *(f32 *) (state->worldSlots[state->targetWorldIndex] + 8) = 1.0f;
                state->currentWorldIndex = state->targetWorldIndex;
                state->worldTransitionBlend = 0.0f;

                lang = GetLanguage(0);
                MaybeStoreDualSlotValue(state->cursorWidget,
                    (u32) lbl_8016977C[lang][(u32) state->currentWorldIndex]);
            } else {
                f32 *oldHighlight = (f32 *) (state->worldSlots[state->currentWorldIndex] + 8);
                f32 *newHighlight = (f32 *) (state->worldSlots[state->targetWorldIndex] + 8);
                *oldHighlight -= dt;
                *newHighlight += dt;
            }
        }
        return -1;
    }

    /* not mid-transition: read pad input for course/world navigation. */
    {
        u8 *world = state->worldSlots[(u32) state->currentWorldIndex];
        s32 soundId = -1;

        if (world[0x10] != 0) {
            if (pad->trg & PAD_BUTTON_A) {
                if (state->cursorWidget != NULL) {
                    ToggleRecordFlagAndTeardown(state->cursorWidget);
                    state->cursorWidget = NULL;
                }
                MaybePlayUISound(0x179);
                state->field0x14D = world[0x12 + state->cursorCourseIndex * 2];
                state->field0x14E = world[0x13 + state->cursorCourseIndex * 2];
                state->field0x14F = 0;
                return 0; /* see this file's own top comment about the real leftover-register return value here */
            }

            if (pad->trg & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
                state->cursorCourseIndex -= 1;
                if (state->cursorCourseIndex < 0) {
                    state->cursorCourseIndex = (s8) (world[0x10] - 1);
                }
                soundId = 0x177;
            }
            if (pad->trg & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
                state->cursorCourseIndex += 1;
                if (state->cursorCourseIndex >= world[0x10]) {
                    state->cursorCourseIndex = 0;
                }
                soundId = 0x177;
            }
        }

        if (pad->held & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            state->worldTransitionBlend += dt;
            state->targetWorldIndex += 1;
            if (state->targetWorldIndex >= 5) {
                state->targetWorldIndex = 0;
            }
        }
        if (pad->held & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            state->worldTransitionBlend -= dt;
            state->targetWorldIndex -= 1;
            if (state->targetWorldIndex < 0) {
                state->targetWorldIndex = 4;
            }
        }

        if (state->targetWorldIndex != state->currentWorldIndex) {
            fn_800BA768(state->cursorWidget);
            soundId = 0x177;
        }
        if (soundId >= 0) {
            MaybePlayUISound(soundId);
        }
        return -1;
    }
}
