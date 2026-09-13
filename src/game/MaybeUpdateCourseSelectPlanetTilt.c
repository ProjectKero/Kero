#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/QuatSlerp.h"
#include "game/HermiteBasis.h"
#include "game/Thunk_800CC5BC.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/MTRandom.h"
#include "game/PlayUISound.h"
#include "game/fn_80142CB4.h"
#include "game/fn_80143340.h"
#include "game/fn_800482D4.h"
#include "game/fn_80140B1C.h"
#include "game/fn_80143168.h"

extern ActorManager *g_actorManager;
extern s32 lbl_80262AD8[]; /* see game/MaybeUpdateCourseSelectSelection.c's own extern comment - only element [2] is used here */
extern u8 lbl_8029A810[0x1420]; /* MessageChannelParams - see game/CourseSelectStateInit.c's own extern comment; own +0x1168 field is a message-texture-cache base */
extern u32 lbl_80168500[3]; /* see game/CourseSelectStateUpdate.c's own extern comment - passed here only as a base pointer to fn_80140B1C, byte contents not otherwise used in this file */
extern void *lbl_8016850C[15]; /* see game/CourseSelectStateUpdate.c's own extern comment (real backing storage/typedef there) - passed here only as a base pointer to fn_80140B1C */
extern f32 lbl_8029D384; /* the real "orientationBlend reached its target" duration constant - SAME pooled value used as a target/limit in several sibling fields across this cluster */
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D39C;
extern f32 lbl_8029D3AC;
extern f32 lbl_8029D3C8;
extern f32 lbl_8029D3D8;
extern f32 lbl_8029D3DC;

/* Still-unclaimed neighbors - real arities confirmed via this file's own
 * call sites only; none independently decompiled yet. */
/* applies a slerped quaternion to a render-slot/actor rotation field - called here on the SAME +0x44 3x3-submatrix range game/BuildRotationMatrices.c's fn_801420F8 and game/MaybeUpdateCourseSelectSelection.c's own hand-rebuilt cos/sin matrix both already touch, strongly suggesting a real "QuatToMtx44-and-store" helper */
/* called every frame with (g_actorManager+0x70, &lbl_80168500, &lbl_8016850C) - real purpose unconfirmed */
extern void fn_800478EC(void *handle, s32 index); /* real 2-arg shape confirmed via 3 call sites here (indices 0/0xA/0xB) plus game/CourseSelectStateInit.c's own already-decompiled sibling calls */

/**
 * @note Address: 0x800459BC
 * @note Size: 0x3E0
 * @note Match: 71.48%
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep 5 AND 6 handler (lbl_8016850C[3+5]
 * AND [3+6] both point here) - was fn_800459BC. Distinguishes its own 2
 * roles by reading `state->phase` directly (not `state->phaseEntered`,
 * which instead drives a LOCAL 0/1/2 sub-state machine within the
 * phase-5 role): phase 5 is the "confirm" tilt-in, phase 6 is the
 * "cancel" tilt-out - both blend `state->orientationBlend` (a real,
 * newly-confirmed field at +0x5C, distinct from `worldTransitionBlend`)
 * via `GetHermiteWeight01` into a `QuatSlerp` between 2 quaternion pairs
 * (real 0x10-byte scratch buffers at +0x60/+0x70 and +0x80/+0x90 -
 * confirmed via `fn_80142CB4`/`fn_80143340`'s own call shapes, not yet
 * promoted to named struct fields since only this one function touches
 * them) and applies the result to 2 real transform targets via
 * `fn_80143168`: `g_actorManager+0x70+0xC` (an ambient/camera-adjacent
 * quat, tilted every frame regardless of phase) and, phase-5-only,
 * `lbl_80262AD8[2]+0x44` (the SAME planet render-slot rotation range
 * game/MaybeUpdateCourseSelectSelection.c's own carousel rotation and
 * game/BuildRotationMatrices.c's `fn_801420F8` both write).
 *
 * Phase 5's own sub-state 0 (one-time setup) captures the CURRENT
 * orientation of both transform targets into the scratch quat pairs,
 * builds each pair's own TARGET quat from axis/angle pooled constants via
 * `fn_80143340`, resets `state->targetWorldIndex`/`currentWorldIndex` to 0
 * and `state->cursorCourseIndex` to 0 (the world/course navigation is
 * finished by this point - real, deliberate cleanup, not a bug), plays UI
 * sound 0x4D, and calls `fn_800478EC`/`fn_800482D4` on `state`'s own
 * +0x1EC/+0x1CC fields (field0x1EC/field0x1CC - see game/
 * MaybeUpdateCourseSelectIdle.c, phase 0, for their real one-time setup:
 * `field0x1CC = field0x1C`, `field0x1EC = planetActors[1]`). Sub-state 1
 * advances `orientationBlend` toward `lbl_8029D384` each frame, fading
 * `worldSlots[currentWorldIndex]+8`'s own highlight float (the SAME field
 * game/MaybeUpdateCourseSelectSelection.c uses during a world-switch) up
 * to match; once the blend completes, kicks off a "flash" cadence
 * (`state->field0x224`, already named via that field's own Update-side
 * consumer) and calls `Thunk_800CC5BC(0x4F, 0x32)`, advancing
 * to sub-state 2. Sub-state 2 just keeps re-arming that same flash
 * cadence; once `state->pulsePhase` (REUSED here as a local flash timer -
 * see that field's own header comment) exceeds `lbl_8029D3C8`, ORs bit
 * 0x40 into `state->field0x1EC`'s own +0x10 flags word and returns the
 * next real phase: 7 normally, 8 if `state->field0x150` is set (both
 * already-named fields).
 *
 * Phase 6 (`state->phase != 5`) is the mirror "cancel" path: one-time
 * setup clears that same 0x40 flag bit, plays UI sound 0x4E, calls
 * `fn_800478EC(state->field0x1EC, 0xB)`. Every frame subtracts `dt` from
 * `orientationBlend` (fading the highlight back down); once it reaches 0,
 * returns phase 0 (back to idle) and resets the highlight float to 0.
 *
 * After either branch, if `state->field0x4C >= 0` (an index into the
 * shared message-texture-cache base `lbl_8029A810+0x1168`, same
 * `GetMessageTexCacheSlot` pattern game/CourseSelectStateInit.c already
 * uses) AND `orientationBlend` has reached `lbl_8029D3C8`, computes a
 * fade-in alpha/color-scale pair for that texture slot's own +0x14/+3/+0xF
 * fields via a second, independent `GetHermiteWeight01` ease - a
 * "planet-name label fades in once the tilt settles" effect.
 *
 * NonMatching: every field offset, quat-scratch pair, flag bit, and
 * phase-5-vs-6 branch confirmed via full ground-truth disasm cross-check
 * (the function's own `psq_l`/`psq_st` prologue/epilogue instructions are
 * a plain f31 GQR0 register-pair spill, NOT real paired-single math - no
 * inline asm needed here, unlike this project's other `ps_*` clusters);
 * not byte-tuned against retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c).
 *
 * FIXED 2026-09-13: the call into fn_80140B1C (now landed, a real
 * paired-single Vec3 lerp) was missing its own real 4th argument - the
 * immediately preceding `GetHermiteWeight01(state->orientationBlend)`
 * call was a separate, orphaned statement discarding its own result,
 * an m2c-era dropped-argument bug. Now plumbed through as the real 4th
 * arg, matching fn_80140B1C's own confirmed real signature.
 */
s32 MaybeUpdateCourseSelectPlanetTilt(CourseSelectState *state, PadSlot *pad, f32 dt) {
    void *actorAmbient = (void *) &g_actorManager->widgets[0];
    void *renderSlot2 = (void *) lbl_80262AD8[2];
    s32 newPhase = -1;
    f32 quat[4];
    f32 *highlight;

    if (state->phase == 5) {
        switch (state->phaseEntered) {
        case 0:
            fn_80142CB4((u8 *) state + 0x60, (u8 *) actorAmbient + 0xC);
            {
                f32 axis[4];
                axis[0] = lbl_8029D390;
                axis[1] = lbl_8029D384;
                axis[2] = lbl_8029D390;
                axis[3] = lbl_8029D39C;
                fn_80143340((u8 *) state + 0x70, axis);
            }
            *(s8 *) ((u8 *) actorAmbient + 0x2F0) = 0;
            fn_80142CB4((u8 *) state + 0x80, (u8 *) renderSlot2 + 0x44);
            {
                f32 axis[4];
                axis[0] = lbl_8029D390;
                axis[1] = lbl_8029D384;
                axis[2] = lbl_8029D390;
                axis[3] = lbl_8029D3AC;
                fn_80143340((u8 *) state + 0x90, axis);
            }
            state->currentWorldIndex = 0;
            state->targetWorldIndex = 0;
            state->cursorCourseIndex = 0;
            MaybePlayUISound(0x4D);
            fn_800478EC(state->field0x1EC, 0xA);
            fn_800482D4((void *) state->field0x1CC, 0);
            state->phaseEntered += 1;
            /* fallthrough */
        case 1:
            highlight = (f32 *) (state->worldSlots[(u32) state->currentWorldIndex] + 8);
            state->orientationBlend += dt;
            if (state->orientationBlend >= lbl_8029D384) {
                state->orientationBlend = lbl_8029D384;
                *(f32 *) ((u8 *) state + 0xA0) = lbl_8029D390;
                *highlight = lbl_8029D384;
                state->pulsePhase = lbl_8029D390;
                state->field0x224 = (MTRandomSmall() & 7) + 2;
                Thunk_800CC5BC(0x4F, 0x32);
                state->phaseEntered += 1;
            } else {
                *highlight += dt;
            }
            QuatSlerp(quat, (f32 *) ((u8 *) state + 0x80), (f32 *) ((u8 *) state + 0x90),
                GetHermiteWeight01(state->orientationBlend));
            fn_80143168((u8 *) renderSlot2 + 0x44, quat);
            break;

        case 2:
            state->pulsePhase += dt;
            if (state->pulsePhase > lbl_8029D3C8) {
                *(u32 *) ((u8 *) state->field0x1EC + 0x10) |= 0x40;
                newPhase = (state->field0x150 != 0) + 7;
            }
            if (state->field0x224 == 0) {
                state->field0x224 = (MTRandomSmall() & 7) + 2;
            } else {
                state->field0x224 -= 1;
            }
            break;
        }
    } else {
        highlight = (f32 *) (state->worldSlots[(u32) state->currentWorldIndex] + 8);

        if (state->phaseEntered == 0) {
            *(u32 *) ((u8 *) state->field0x1EC + 0x10) &= ~0x40;
            MaybePlayUISound(0x4E);
            fn_800478EC(state->field0x1EC, 0xB);
            state->phaseEntered = 1;
        }
        state->orientationBlend -= dt;
        if (state->orientationBlend <= lbl_8029D390) {
            state->orientationBlend = lbl_8029D390;
            newPhase = 0;
            *(s8 *) ((u8 *) actorAmbient + 0x2F0) = 5;
            *highlight = lbl_8029D390;
        } else {
            *highlight -= dt;
        }
    }

    QuatSlerp(quat, (f32 *) ((u8 *) state + 0x60), (f32 *) ((u8 *) state + 0x70),
        GetHermiteWeight01(state->orientationBlend));
    fn_80143168((u8 *) actorAmbient + 0xC, quat);
    fn_80140B1C(actorAmbient, (void *) lbl_80168500, (void *) lbl_8016850C,
        GetHermiteWeight01(state->orientationBlend));

    if (state->field0x4C >= 0 && state->orientationBlend >= lbl_8029D3C8) {
        void *slot = GetMessageTexCacheSlot(*(void **) (lbl_8029A810 + 0x1168), state->field0x4C);
        f32 alpha = lbl_8029D3C8 * GetHermiteWeight01(lbl_8029D3D8 * (state->orientationBlend - lbl_8029D3C8)) + lbl_8029D3C8;
        s8 colorScale = (s8) (lbl_8029D3DC * (lbl_8029D384 - alpha));

        *(f32 *) ((u8 *) slot + 0x14) = alpha;
        *(s8 *) ((u8 *) slot + 3) = colorScale;
        *(s8 *) ((u8 *) slot + 0xF) = colorScale;
    }

    return newPhase;
}
