#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/CourseSelectState.h"
#include "game/GameSystem.h"
#include "game/MTRandom.h"
#include "game/fn_80134D70.h"
#include "game/fn_80141044.h"
#include "game/fn_800482D4.h"
#include "game/fn_800478EC.h"
#include "game/fn_80010F90.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
extern s32 g_gameStateFlags;
extern void *lbl_8029C0A8; /* the real CourseSelectState blob pointer - shared slot with CharacterSelectState's own lbl_8029C0A8 */

/* All 9 pooled float constants below are confirmed via a direct read of
 * their real .sdata2 bytes (build/GKREB2/asm/auto_09_8029C8A0_sdata2.s). */
extern f32 lbl_8029D380; /* 1.5 - max normalized "distance" (see fn_80140E6C's own homogeneous +1 quirk) a candidate planet may be from the reference actor before its facing dot product is even tested */
extern f32 lbl_8029D384; /* 1.0 */
extern f32 lbl_8029D390; /* 0.0 */
extern f32 lbl_8029D398; /* 0.8660254 (cos 30 degrees) - minimum facing-dot-product to count as "pointed at" */
extern f32 lbl_8029D3B4; /* 15.0 */
extern f32 lbl_8029D3B8; /* 5.0 */
extern f32 lbl_8029D3E0; /* 2.5 */
extern f32 lbl_8029D3E4; /* 20.0 */
extern f32 lbl_8029D3E8; /* 10.0 */
extern f32 lbl_8029D3EC; /* 7.5 */

/* Still-unclaimed neighbor - real 4-arg call shape confirmed here AND in
 * this cluster's 3 sibling substeps (game/MaybeUpdateCourseSelectHintMenu.c/
 * HintSubmenu.c/HintCategoryBrowser.c). Unlike those 3 (which call it
 * unconditionally every frame), THIS substep only calls it on its own
 * "actor manager is busy" early-return path and from its own
 * UpdateCourseSelectPickerHighlight helper below - the HintMenu.c cluster
 * comment's blanket "runs across substeps 0-3 unconditionally" claim was a
 * pre-decompile assumption that doesn't quite hold for substep 0's real
 * body; not corrected there to avoid re-touching that already-landed
 * file's own verified text over a comment-only nit. */


/* fn_80140E6C's real, canonical body (game/Vec3NormalizeH.c) is declared
 * void there (a real Gekko paired-single in-place vector normalizer) but
 * every known caller (game/ResolveSweepVsCapsuleNode.c, game/OpSpawnActorFromDirectionVector.c)
 * actually consumes its real leftover-in-f1 magnitude - the SAME project-
 * wide "coincidentally-live float return" convention reused here. */
extern f32 fn_80140E6C(void *dir);

/**
 * @note Address: 0x800467F4
 * @note Size: 0x298
 * @note Match: 80.52% (fuzzy)
 *
 * Static helper for MaybeUpdateCourseSelectIdle below - was fn_800467F4,
 * called once per frame on `state`'s own pickerPhase/pickerTimer/
 * pickerThreshold/field0x1CC "pulse animation" record (see include/game/
 * CourseSelectState.h's own writeup). Its own first parameter (the
 * substep's own `state`) is a genuine but entirely UNUSED argument in the
 * real disasm (loaded into r3 at the real call site but never referenced
 * by this function's own body) - kept here purely so this helper's own
 * call site matches retail's real register-load shape; same
 * "coincidentally-live/formally-passed-but-dead" argument class as
 * game/CharacterSelectState.c's own documented `heldOr`.
 *
 * Reads the pad's own real PREVIOUS analog-stick position
 * (`pad->prevStickX`/`pad->prevStickY`, PadSlot's own +0xE/+0xF bytes),
 * subtracts a fixed deadzone of 4 from each axis's magnitude (clamped to
 * 0), then re-applies the original sign - a classic "deadzone-adjusted
 * stick delta" pair (`deltaX`/`deltaY`).
 *
 * If the stick is deflected past the deadzone on either axis, OR the pad
 * has ANY button held, drives `pickerPhase` through cases 0/4/5 (case 1
 * and everything else is a real no-op): case 0 latches `pickerPhase = 1`
 * the first frame input appears and sets the highlight-ring actor's own
 * `+0xC4` float to 1.0; case 4 waits for that actor's own `+0x7A` busy
 * flag to clear before calling `fn_800482D4(pickerActor, 0)` and setting
 * `+0xC4` to 2.5; case 5 just re-applies that same 2.5. Every sub-case
 * then resets `pickerTimer` to 0.
 *
 * If the stick is centered AND no button is held, instead drives the SAME
 * `pickerPhase` through cases 0/4/(1 or 5 shared): case 0 counts
 * `pickerTimer` up to `pickerThreshold`, then calls
 * `fn_800482D4(pickerActor, 1)`, resets the timer, and re-arms
 * `pickerThreshold` to `10*rand()+5`; case 4 counts up the same way, and
 * once it reaches threshold calls `fn_800482D4(pickerActor, 0)` and moves
 * to case 5 - but if NOT yet at threshold, falls through into the shared
 * case-1/5 body instead of returning; that shared body waits for the
 * highlight actor's own `+0x7A` busy flag AND `+0xBC` field to both read 0,
 * then resets the timer, re-arms `pickerThreshold` to `15*rand()+7.5`,
 * moves back to case 0, and sets `+0xC4` back to 1.0.
 *
 * Every path ends by forwarding the picker actor, the clamped stick
 * deltas, and the caller's own `g_actorManager->0xC` value to
 * `fn_80010F90` (see this file's own extern comment) - keeping the
 * picker-highlight actor ticking every frame regardless of which branch
 * fired.
 *
 * NonMatching: every field offset, sub-state value, and branch confirmed
 * via full ground-truth disasm cross-check (including all `cror eq, gt,
 * eq` idioms, each a plain C `>=` comparison); not byte-tuned against
 * retail (honest first-cut landing, same bar as
 * game/UpdateVsArenaSetupState.c).
 */
static void UpdateCourseSelectPickerHighlight(CourseSelectState *state, void *localBase, s32 actorMgrField0xC, PadSlot *pad, f32 dt) {
    s32 stickX = pad->prevStickX;
    s32 stickY = pad->prevStickY;
    s32 deltaX = (stickX < 0 ? -stickX : stickX) - 4;
    s32 deltaY = (stickY < 0 ? -stickY : stickY) - 4;
    void *pickerActor = state->field0x1CC;
    void *pickerAnim = *(void **) ((u8 *) pickerActor + 0x74);

    if (deltaX < 0) {
        deltaX = 0;
    }
    if (deltaY < 0) {
        deltaY = 0;
    }
    if (deltaX > 0 || deltaY > 0) {
        if (stickX < 0) {
            deltaX = -deltaX;
        }
        if (stickY < 0) {
            deltaY = -deltaY;
        }
    } else {
        deltaX = 0;
        deltaY = 0;
    }

    if (deltaX > 0 || deltaY > 0 || pad->held != 0) {
        switch (state->pickerPhase) {
        case 0:
            if (deltaX > 0 || deltaY > 0) {
                state->pickerPhase = 1;
            }
            *(f32 *) ((u8 *) pickerAnim + 0xC4) = lbl_8029D384;
            break;
        case 4:
            if (*(u8 *) ((u8 *) pickerAnim + 0x7A) == 0) {
                state->pickerPhase = 0;
            } else {
                fn_800482D4(pickerActor, 0);
                *(f32 *) ((u8 *) pickerAnim + 0xC4) = lbl_8029D3E0;
            }
            deltaX = 0;
            deltaY = 0;
            break;
        case 5:
            deltaX = 0;
            deltaY = 0;
            *(f32 *) ((u8 *) pickerAnim + 0xC4) = lbl_8029D3E0;
            break;
        }
        state->pickerTimer = lbl_8029D390;
    } else {
        switch (state->pickerPhase) {
        case 0:
            state->pickerTimer += dt;
            if (state->pickerTimer >= state->pickerThreshold) {
                state->pickerPhase = 4;
                fn_800482D4(pickerActor, 1);
                state->pickerTimer = lbl_8029D390;
                state->pickerThreshold = (lbl_8029D3E8 * fn_80141044()) + lbl_8029D3B8;
            }
            break;
        case 4:
            state->pickerTimer += dt;
            if (state->pickerTimer >= state->pickerThreshold) {
                fn_800482D4(pickerActor, 0);
                state->pickerPhase = 5;
                break;
            }
            /* fallthrough to the shared case-1/5 idle-check below */
        case 5:
        case 1:
            if (*(u8 *) ((u8 *) pickerAnim + 0x7A) == 0 && *(s32 *) ((u8 *) pickerAnim + 0xBC) == 0) {
                state->pickerTimer = lbl_8029D390;
                state->pickerThreshold = (lbl_8029D3B4 * fn_80141044()) + lbl_8029D3EC;
                state->pickerPhase = 0;
                *(f32 *) ((u8 *) pickerAnim + 0xC4) = lbl_8029D384;
            }
            break;
        }
    }

    fn_80010F90(pickerActor, deltaX, deltaY, actorMgrField0xC);
}

/**
 * @note Address: 0x800466E8 (inside MaybeUpdateCourseSelectIdle, see below)
 * @note Match: N/A - retail inlined this logic directly into
 * MaybeUpdateCourseSelectIdle with no separate symbol of its own, so
 * there is no independent retail byte range to diff this `static`
 * helper against; see MaybeUpdateCourseSelectIdle's own @note Match
 * line for the real, only-meaningful match status covering this code.
 *
 * Real Gekko paired-single hit test extracted from the middle of
 * MaybeUpdateCourseSelectIdle's own planet-picking loop below: builds a
 * (dx, 0, dz) vector from `center`'s own +0x38/+0x40 position floats to
 * `candidate`'s own (same offsets), normalizes it via `fn_80140E6C`
 * (rejecting the candidate outright if the resulting homogeneous
 * "distance" exceeds `lbl_8029D380`), then dot-products the normalized
 * (dx, dz) against `center`'s own +0x5c/+0x64 float pair (inferred, from
 * this exact shape, to be `center`'s current facing/aim direction x/z -
 * not independently confirmed against any actor-struct documentation,
 * since no canonical Actor struct exists in this project yet). A
 * candidate counts as "pointed at" when that dot product exceeds
 * `lbl_8029D398` (cos 30 degrees) - i.e. within a 30-degree cone of
 * `center`'s own aim direction.
 *
 * Hand-transcribed directly from disasm (real Gekko `psq_l`/`ps_sub`/
 * `ps_mul`/`ps_madd`/`ps_sum0`, m2c can't decode any of it - see
 * kero_ps_math_asm_blocks memory) after first confirming plain C can't
 * reproduce it: a straightforward scalar C rewrite of this same vector-
 * diff + normalize + dot-product sequence compiles to plain scalar
 * `lfs`/`fsubs`/`fmuls`/`fmadds` under this project's real -O4 flags (no
 * `psq_l`/`ps_*` at all) - verified via a real `mwcceppc.exe` compile
 * test, not assumed. `register f32 ps_N` locals let MWCC's own allocator
 * pick the physical f-regs, and the 2 sda21-relative constants are
 * referenced via `register const f32 *` C locals, matching this project's
 * established asm-block idiom (game/Vec3NormalizeH.c).
 */
static s32 TestPlanetPickerHit(register void *candidate, register void *center) {
    register f32 ps_0, ps_1, ps_2, ps_3;
    f32 vec[3];
    register f32 *pVec = vec;
    register const f32 *pMaxDist = &lbl_8029D380;
    register const f32 *pDotMin = &lbl_8029D398;

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_3, 0x38(candidate), 1, 0
        psq_l    ps_1, 0x38(center), 1, 0
        psq_l    ps_2, 0x40(candidate), 1, 0
        psq_l    ps_0, 0x40(center), 1, 0
        ps_sub   ps_3, ps_3, ps_1
        ps_sub   ps_2, ps_2, ps_0
        psq_st   ps_3, 0(pVec), 0, 0
        psq_st   ps_2, 8(pVec), 1, 0
    }
#endif // clang-format on

    if (fn_80140E6C(vec) > *pMaxDist) {
        return 0;
    }

#ifdef __MWERKS__ // clang-format off
    ASM {
        psq_l    ps_3, 0(pVec), 0, 0
        lfs      ps_0, 0x5c(center)
        psq_l    ps_2, 8(pVec), 1, 0
        ps_mul   ps_3, ps_3, ps_0
        psq_l    ps_1, 0x64(center), 1, 0
        lfs      ps_0, 0(pDotMin)
        ps_madd  ps_2, ps_2, ps_1, ps_3
        ps_sum0  ps_3, ps_2, ps_3, ps_3
    }
#endif // clang-format on

    return ps_3 > *pDotMin;
}

/**
 * @note Address: 0x800464E8
 * @note Size: 0x30C
 * @note Match: 82.01% (fuzzy)
 *
 * GAME_STATE_COURSE_SELECT (3)'s substep-0 handler (lbl_8016850C[3]) - was
 * fn_800464E8. Confirmed real "idle/browse" phase (see game/
 * MaybeUpdateCourseSelectHintMenu.c's own extern comment, which already
 * names substep 0 this way from the hint-menu family's own return-to-idle
 * dispatch) - the state the carousel sits in whenever the player isn't
 * actively inside the pad-driven cursor nav (substep 7), a hint submenu
 * (substeps 1-3), a transition-out (substep 4), or a confirm/cancel tilt
 * (substeps 5/6).
 *
 * ONE-TIME PHASE-ENTRY SETUP (`phaseEntered == 0`): zeroes pickerTimer/
 * field0x1D4/blinkTimer and pickerPhase/field0x1D0/blinkPhase, seeds
 * pickerThreshold/blinkThreshold/field0x1D8 to 20.0/15.0/10.0
 * respectively, latches `field0x1CC = field0x1C` and
 * `field0x1DC = planetActors[0]`/`field0x1EC = planetActors[1]` (all 3
 * newly-CONFIRMED via this disasm - see include/game/CourseSelectState.h's
 * own writeup), then increments `phaseEntered` (NOT reset to a fixed
 * nonzero sentinel - a real, deliberate difference from substep 7's own
 * phase-entry gate).
 *
 * EVERY FRAME: if `g_actorManager`'s own `+0x44` sub-struct's `+0x4D4`
 * field is nonzero (a real "actor manager busy" flag, checked project-wide
 * as a plain `M2C_FIELD`/raw offset, no dedicated struct yet), ticks
 * `field0x1C`'s actor once via `fn_80010F90` and bails with -1 for this
 * frame - this substep's ONLY other real caller of that shared helper
 * (see this file's own extern comment). Otherwise, unless
 * `g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING` is set, checks 3 `g_currentSaveSlot` bytes
 * (`+0x6E`/`+0x6F`/`+0xF0` - `+0x6E` is a confirmed "profile needs saving"
 * dirty flag per include/game/SaveSlotState.h, `+0xF0` is the confirmed
 * start of a separate Bottle-Cap-milestone flag array, `+0x6F` is a new,
 * still-unconfirmed sibling byte) and, if ANY of the 3 is set, returns
 * phase 11 immediately (the CONFIRMED `return 0xb` path
 * include/game/CourseSelectState.h's own `phase` comment already flagged
 * before this substep was decompiled - phase 11 itself is still
 * unclaimed).
 *
 * Otherwise, calls `UpdateCourseSelectPickerHighlight` (see that helper's
 * own writeup) to advance the stick-driven picker-highlight animation,
 * then runs a SEPARATE `blinkPhase`/`blinkTimer`/`blinkThreshold` pulse on
 * `field0x1EC`'s own actor: case 0 counts `blinkTimer` up to
 * `blinkThreshold`, then moves to case 2 and calls
 * `fn_800478EC(field0x1EC, (MTRandomSmall() & 3) + 6)` (a random bob/blink
 * clip index 6-9); case 2 waits for that actor's own `+0x7A busy flag ==
 * 0` AND `+0xC0 == -1` sentinel, then resets `blinkTimer`, re-arms
 * `blinkThreshold` to `10*rand()+10`, returns to case 0, and clears
 * `+0xC0` to 0.
 *
 * Finally, if `pad->trg & PAD_BUTTON_A` (the A button was just pressed),
 * runs the REAL "which planet is the player pointing the stick at" hit
 * test: walks `planetActorCount` consecutive pointer-sized slots starting
 * at `&state->field0x1C` itself (i.e. `{field0x1C, planetActors[0], ...,
 * planetActors[planetActorCount-2]}` - a genuine, confirmed off-by-one
 * against `planetActors[]` proper, not a bug in this transcription: real
 * retail's own loop base is `state + 0x1C`, one slot before
 * `planetActors[0]` at `+0x20`), skipping any NULL slot, the reference
 * actor itself (`field0x1CC`), or a candidate with bit `0x20000000` set in
 * its own `+0x10` flags word, and testing each remaining candidate via
 * `TestPlanetPickerHit` (see that helper's own writeup) against the
 * reference actor `field0x1CC`. The FIRST candidate to pass wins (real
 * retail stops at the first hit, doesn't pick the closest/best); if it
 * also has bit `0x800000` set in its own `+0x10` flags word, calls
 * `fn_80134D70(g_actorManager->0x44, candidate->0x18, NULL, 0)` (see
 * game/fn_80134D70.h) - `candidate->0x18` is read as a signed halfword,
 * matching every other `fn_80134D70` call site project-wide. Regardless of
 * whether a candidate was found, pressing A also snaps `pickerPhase`'s and
 * `blinkPhase`'s own animations back to their "at rest" clip (0) and zeros
 * their timers if either was mid-cycle - a real, deliberate "cancel any
 * in-progress idle fidget the moment the player commits to a pick" reset.
 *
 * NonMatching: every field offset, sub-state value, pooled constant, and
 * branch confirmed via full ground-truth disasm cross-check (including
 * every `cror eq, gt, eq`/`cror eq, lt, eq` idiom, each a plain C
 * `>=`/`<=` comparison); the hit-test's own paired-single math is
 * hand-transcribed asm (see TestPlanetPickerHit's own comment for why);
 * not byte-tuned against retail otherwise (honest first-cut landing, same
 * bar as game/UpdateVsArenaSetupState.c).
 */
s32 MaybeUpdateCourseSelectIdle(CourseSelectState *state, PadSlot *pad, f32 dt) {
    s32 actorMgrField0xC = (s32) g_actorManager->primaryWidget;
    void *blinkAnim;

    if (state->phaseEntered == 0) {
        state->blinkTimer = lbl_8029D390;
        state->field0x1D4 = lbl_8029D390;
        state->pickerTimer = lbl_8029D390;
        state->blinkPhase = 0;
        state->field0x1D0 = 0;
        state->pickerPhase = 0;
        state->pickerThreshold = lbl_8029D3E4;
        state->blinkThreshold = lbl_8029D3B4;
        state->field0x1D8 = lbl_8029D3E8;
        state->field0x1CC = state->field0x1C;
        state->field0x1DC = state->planetActors[0];
        state->field0x1EC = state->planetActors[1];
        state->phaseEntered += 1;
    }

    if (*(s32 *) ((u8 *) g_actorManager->eventRecords + 0x4D4) != 0) {
        fn_80010F90(state->field0x1C, 0, 0, actorMgrField0xC);
        return -1;
    }

    if (!(g_gameStateFlags & GAME_STATE_FLAG_TRANSITION_PENDING) &&
        (*(u8 *) ((u8 *) g_currentSaveSlot + 0x6E) != 0 ||
         *(u8 *) ((u8 *) g_currentSaveSlot + 0x6F) != 0 ||
         *(u8 *) ((u8 *) g_currentSaveSlot + 0xF0) != 0)) {
        return 0xB;
    }

    UpdateCourseSelectPickerHighlight(state, &state->pickerPhase, actorMgrField0xC, pad, dt);

    blinkAnim = *(void **) ((u8 *) state->field0x1EC + 0x74);
    switch (state->blinkPhase) {
    case 0:
        state->blinkTimer += dt;
        if (state->blinkTimer >= state->blinkThreshold) {
            state->blinkPhase = 2;
            fn_800478EC(state->field0x1EC, (MTRandomSmall() & 3) + 6);
        }
        break;
    case 2:
        if (*(u8 *) ((u8 *) blinkAnim + 0x7A) == 0 && *(s32 *) ((u8 *) blinkAnim + 0xC0) == -1) {
            state->blinkTimer = lbl_8029D390;
            state->blinkThreshold = (lbl_8029D3E8 * fn_80141044()) + lbl_8029D3E8;
            state->blinkPhase = 0;
            *(s32 *) ((u8 *) blinkAnim + 0xC0) = 0;
        }
        break;
    }

    if (pad->trg & PAD_BUTTON_A) {
        s32 i;
        void *hit = NULL;

        for (i = 0; i < state->planetActorCount; i++) {
            void *candidate = *(void **) ((u8 *) state + 0x1C + i * 4);

            if (candidate == NULL || candidate == state->field0x1CC ||
                (*(s32 *) ((u8 *) candidate + 0x10) & 0x20000000)) {
                continue;
            }
            if (TestPlanetPickerHit(candidate, state->field0x1CC)) {
                hit = candidate;
                break;
            }
        }

        if (hit != NULL && (*(s32 *) ((u8 *) hit + 0x10) & 0x800000)) {
            fn_80134D70((s32) g_actorManager->eventRecords, *(s16 *) ((u8 *) hit + 0x18), NULL, 0);
        }
        if (state->pickerPhase != 0) {
            fn_800482D4(state->field0x1CC, 0);
            state->pickerTimer = lbl_8029D390;
        }
        if (state->blinkPhase != 0) {
            fn_800478EC(state->field0x1EC, 0);
            state->blinkTimer = lbl_8029D390;
        }
    }

    return -1;
}
