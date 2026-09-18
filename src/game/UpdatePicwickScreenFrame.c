#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "m2c_macros.h"
#include "game/GameSystem.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/PicwickMenuGrid.h"
#include "game/UpdatePicwickScreenFrame.h"
#include "game/FadeUpPicwickOverlay.h"
#include "game/TickApproachIntegratorWidget.h"

extern PadSlot *g_padStatus;

/* Real 1-arg signature confirmed in game/UpdateVsArenaSetupState.c/
 * game/TickChannelApproachValues.c: `s32 TickApproachIntegratorWidget(f32 *approach)`
 * nudges approach[0] toward approach[1] by approach[2] each tick until
 * within approach[3] - the SAME {current, target, rate, threshold}
 * 4-float "approach-integrator" widget game/PicwickMenuGrid.c's own top
 * comment already documents for this exact state block (state+0xCC
 * onward), just not yet modeled as a named struct here (matching that
 * file's own established convention for this state block). */

/* Shared screen-fade overlay - see game/SetScreenFadeOverlayEasingType.c and
 * game/PicwickState.c's own comment (which declares this the same way).
 * Ground-truth disasm confirms this call site takes its ADDRESS (a
 * fixed lis/addi constant, no load) - the real g_screenFadeOverlay
 * global (include/game/ScreenFadeOverlay.h, pulled in via
 * game/ScreenFadeOverlay.h below), matching every other real
 * caller project-wide except game/PicwickState.c - see that file's own
 * comment for a confirmed, deliberate ground-truth exception (it
 * genuinely reads g_screenFadeOverlay's own stored value and uses it AS
 * a pointer, not its address - not reconciled there, kept as its own
 * local void*-shaped declaration for that one file only). */

/* Shared f32 constant pool - same "small pool of statics reused across
 * many widgets' rate/threshold fields" idiom game/PicwickMenuGrid.c's own
 * top comment already documents for this exact state block. */
extern f32 lbl_8029DB88; /* crossfade/highlight fade-IN rate (paired with FadeUpPicwickOverlay) */
extern f32 lbl_8029DB8C; /* crossfade/highlight fade-OUT rate (paired with FadeDownPicwickOverlay) */
extern f32 lbl_8029DB90; /* the state+0x4C "OPTIONS-hide" widget's own shared rate (both directions) */
extern f32 lbl_8029DB94; /* per-catch-up-frame delta/timestep - also AdvanceScreenFadeOverlay's own tick rate */
extern f32 lbl_8029DB98; /* row-change flash: state 1->2 threshold */
extern f32 lbl_8029DB9C; /* SAME shared constant as game/PicwickMenuGrid.c's own "highlight-move animation rate" - here reused as the row-change flash's state 2->0 threshold */

/**
 * @note Address: 0x8005B4A8
 * @note Size: 0x3F0
 * @note Match: 81.61% (fuzzy)
 *
 * The Picwick screen's (game state 4, see game/PicwickMenuGrid.c's own
 * top comment for the full screen writeup) real outer per-catch-up-frame
 * loop - NOT the "thin orchestrator" its own still-unclaimed placeholder
 * once suggested; this is the SAME real "refresh pad slots, update, tick
 * every crossfade/highlight widget" per-catch-up-frame shape
 * game/UpdateVsArenaSetupState.c's own MaybeUpdateVsArenaState already
 * establishes for a different screen (that file's own `state->pads[0] =
 * g_padStatus`-on-first-iteration idiom, confirmed identical across a
 * dozen sibling per-frame update functions project-wide - see e.g.
 * game/LevelStateUpdate.c/game/ResultsStateUpdate.c/game/
 * CourseSelectStateUpdate.c's own comments on the same convention).
 * Called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * as `UpdatePicwickScreenFrame(lbl_8029C0C0, arg)` - `state` is therefore
 * `lbl_8029C0C0` (that file's own state-ID global, despite its local
 * `s32` typing there - a pre-existing, out-of-scope mistyping elsewhere,
 * not fixed here) and `frames` is the incoming per-catch-up-frame count.
 *
 * Each of the `frames` iterations:
 *  1. Refreshes the 4 cached PadSlot pointers at state+0x0/+0x4/+0x8/+0xC
 *     (player 0-3) - player 0 reuses the already-once-per-real-frame-
 *     refreshed `g_padStatus` on the FIRST iteration only (matching every
 *     sibling file's own identical idiom cited above), else re-polls via
 *     `UpdatePadSystem(0)`; players 1-3 always re-poll.
 *  2. Calls MaybeUpdatePicwickMenuGrid(state, state's own pad0) - the
 *     screen's real per-frame input/state-machine body (game/
 *     PicwickMenuGrid.c).
 *  3. Ticks all 0x71 (113) `{current, target, rate, threshold}` widget
 *     records from state+0xCC through state+0x7DC via TickApproachIntegratorWidget - the
 *     SAME shared approach-integrator every highlight-move/reset call in
 *     game/PicwickMenuGrid.c targets.
 *  4. Ticks the 3 tab-panel crossfade records (state+0x1C/+0x24/+0x2C,
 *     each a {accumulator, derived byte} pair via FadeUpPicwickOverlay/
 *     FadeDownPicwickOverlay - see that file's own comment): whichever tab is
 *     committed (state+0x7DD, 0=FROGS/1=ITEMS/2=OPTIONS) fades UP toward
 *     `lbl_8029DB88`'s rate, the other two fade DOWN toward
 *     `lbl_8029DB8C`'s rate. The derived byte 4 bytes after each
 *     accumulator (+0x20/+0x28/+0x30) is exactly the gate byte game/
 *     DrawPicwickScreenFrame.c's own real draw dispatcher reads to decide whether to
 *     call MaybeDrawPicwickFrogsTab/its own still-unclaimed ITEMS/OPTIONS
 *     siblings that frame - confirmed cross-file via that function's own
 *     ground-truth disasm.
 *  5. Ticks a similar {accumulator, byte} pair at state+0x4C (fades DOWN
 *     while state+0x7DF's own mode byte is 6/OPTIONS, else fades UP) -
 *     exactly the same accumulator+byte pair game/DrawPicwickScreenFrame.c's own
 *     `state+0x50` gate reads for its own OPTIONS-tab-hide draw logic.
 *  6. While in mode 1 (the top-level tab bar): fades the tab-bar-icon
 *     highlight matching state+0x7DE's own 0-2 cursor UP (state+0x34/
 *     +0x3C/+0x44), the other two DOWN; in every other mode, fades all 3
 *     DOWN. These are the SAME 3 fields game/DrawPicwickScreenFrame.c's own draw
 *     dispatcher animates via a 3-iteration, +8-stride loop.
 *  7. Ticks the OPTIONS tab's own per-row highlight indicators the same
 *     way, keyed directly off the live save-slot settings rather than a
 *     cursor: `saveSlot+0x3E` bit 0 (Stereo/Mono) drives state+0x54/+0x5C;
 *     bit 2 (the 2nd on/off toggle, see include/game/GameSettings.h's own
 *     "likely Vibration" note) drives state+0xA4/+0xAC; BGM volume
 *     (`saveSlot+0xB6`, 0-3) and SE volume (`saveSlot+0xB7`, 0-3) each
 *     drive 4 per-level indicators at state+((level+9)*8+0x1C) and
 *     state+((level+0xD)*8+0x1C) respectively (fading up ONLY the segment
 *     exactly matching the current level); Controller Type
 *     (`saveSlot+0xC8`, 0-2) drives 3 more at state+((level+0x13)*8+0x1C)
 *     the same way - all independently cross-checked against game/
 *     OptionsMenu.c's own MaybeUpdateSoundOptionsMenu, which edits the
 *     SAME saveSlot fields in the SAME row order.
 *  8. Ticks the "row just changed" highlight-flash state machine at
 *     state+0x7E4/+0x7F0 (set to 1/`lbl_8029DBB0` by game/
 *     PicwickMenuGrid.c's own OPTIONS-row LEFT/RIGHT handlers): state 1
 *     counts +0x7F0 up by `lbl_8029DB94` until it exceeds `lbl_8029DB98`,
 *     then advances to state 2; state 2 keeps counting until it exceeds
 *     `lbl_8029DB9C`, then resets to state 0 (idle); any other value
 *     resets straight to 0.
 *  9. Unconditionally ticks the shared screen-fade overlay
 *     (`g_screenFadeOverlay`, see game/SetScreenFadeOverlayEasingType.c) via
 *     AdvanceScreenFadeOverlay, reusing the SAME `lbl_8029DB94` per-frame
 *     delta as every widget above.
 *
 * Found via ground-truth disasm (build/GKREB2/asm/auto_01_8005B4A8_text.s)
 * + m2c (`UpdatePadSystem`/`AdvanceScreenFadeOverlay` were both recognized
 * automatically from already-landed sibling headers). NonMatching, honest
 * first cut for a function this size: every call target/field
 * offset/branch condition cross-checked directly against disasm; the
 * exact on-screen meaning of most of these fields beyond "fades some
 * highlight/indicator" is not independently confirmed from a screenshot
 * this pass (same tolerance game/PicwickMenuGrid.c's own top comment
 * already documents for this state block) - left with generic
 * offset-based comments rather than guessed field names.
 */
void UpdatePicwickScreenFrame(void *state, s32 frames) {
    void *saveSlot = g_currentSaveSlot;
    s32 frame;
    s32 i;
    u8 tab;
    u8 mode;
    u8 cursor;
    u8 flashState;

    for (frame = 0; frame < frames; frame++) {
        if (frame > 0) {
            M2C_FIELD(state, PadSlot **, 0) = UpdatePadSystem(0);
        } else {
            M2C_FIELD(state, PadSlot **, 0) = g_padStatus;
        }
        M2C_FIELD(state, PadSlot **, 4) = UpdatePadSystem(1);
        M2C_FIELD(state, PadSlot **, 8) = UpdatePadSystem(2);
        M2C_FIELD(state, PadSlot **, 0xC) = UpdatePadSystem(3);

        MaybeUpdatePicwickMenuGrid(state, M2C_FIELD(state, PadSlot **, 0));

        for (i = 0; i < 0x71; i++) {
            TickApproachIntegratorWidget((f32 *) ((u8 *) state + 0xCC + i * 0x10));
        }

        tab = M2C_FIELD(state, u8 *, 0x7DD);
        if (tab == 0) {
            FadeUpPicwickOverlay((u8 *) state + 0x1C, lbl_8029DB88);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x1C, lbl_8029DB8C);
        }
        if (tab == 1) {
            FadeUpPicwickOverlay((u8 *) state + 0x24, lbl_8029DB88);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x24, lbl_8029DB8C);
        }
        if (tab == 2) {
            FadeUpPicwickOverlay((u8 *) state + 0x2C, lbl_8029DB88);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x2C, lbl_8029DB8C);
        }

        mode = M2C_FIELD(state, u8 *, 0x7DF);
        if (mode != 6) {
            FadeUpPicwickOverlay((u8 *) state + 0x4C, lbl_8029DB90);
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x4C, lbl_8029DB90);
        }

        if (mode == 1) {
            cursor = M2C_FIELD(state, u8 *, 0x7DE);
            if (cursor == 0) {
                FadeUpPicwickOverlay((u8 *) state + 0x34, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x34, lbl_8029DB8C);
            }
            if (cursor == 1) {
                FadeUpPicwickOverlay((u8 *) state + 0x3C, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x3C, lbl_8029DB8C);
            }
            if (cursor == 2) {
                FadeUpPicwickOverlay((u8 *) state + 0x44, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + 0x44, lbl_8029DB8C);
            }
        } else {
            FadeDownPicwickOverlay((u8 *) state + 0x34, lbl_8029DB8C);
            FadeDownPicwickOverlay((u8 *) state + 0x3C, lbl_8029DB8C);
            FadeDownPicwickOverlay((u8 *) state + 0x44, lbl_8029DB8C);
        }

        if (M2C_FIELD(saveSlot, u16 *, 0x3E) & 1) {
            FadeUpPicwickOverlay((u8 *) state + 0x54, lbl_8029DB90);
            FadeDownPicwickOverlay((u8 *) state + 0x5C, lbl_8029DB8C);
        } else {
            FadeUpPicwickOverlay((u8 *) state + 0x5C, lbl_8029DB90);
            FadeDownPicwickOverlay((u8 *) state + 0x54, lbl_8029DB8C);
        }

        for (i = 0; i < 4; i++) {
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xB6) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 9) * 8 + 0x1C, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 9) * 8 + 0x1C, lbl_8029DB8C);
            }
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xB7) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 0xD) * 8 + 0x1C, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 0xD) * 8 + 0x1C, lbl_8029DB8C);
            }
        }

        if (M2C_FIELD(saveSlot, u16 *, 0x3E) & 4) {
            FadeUpPicwickOverlay((u8 *) state + 0xA4, lbl_8029DB90);
            FadeDownPicwickOverlay((u8 *) state + 0xAC, lbl_8029DB8C);
        } else {
            FadeUpPicwickOverlay((u8 *) state + 0xAC, lbl_8029DB90);
            FadeDownPicwickOverlay((u8 *) state + 0xA4, lbl_8029DB8C);
        }

        for (i = 0; i < 3; i++) {
            if ((s32) M2C_FIELD(saveSlot, u8 *, 0xC8) == i) {
                FadeUpPicwickOverlay((u8 *) state + (i + 0x13) * 8 + 0x1C, lbl_8029DB88);
            } else {
                FadeDownPicwickOverlay((u8 *) state + (i + 0x13) * 8 + 0x1C, lbl_8029DB8C);
            }
        }

        flashState = M2C_FIELD(state, u8 *, 0x7E4);
        switch (flashState) {
        case 1:
            M2C_FIELD(state, f32 *, 0x7F0) = (f32) (M2C_FIELD(state, f32 *, 0x7F0) + lbl_8029DB94);
            if (M2C_FIELD(state, f32 *, 0x7F0) > lbl_8029DB98) {
                M2C_FIELD(state, u8 *, 0x7E4) = 2;
            }
            break;
        case 2:
            M2C_FIELD(state, f32 *, 0x7F0) = (f32) (M2C_FIELD(state, f32 *, 0x7F0) + lbl_8029DB94);
            if (M2C_FIELD(state, f32 *, 0x7F0) > lbl_8029DB9C) {
                M2C_FIELD(state, u8 *, 0x7E4) = 0;
            }
            break;
        default:
            M2C_FIELD(state, u8 *, 0x7E4) = 0;
            break;
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029DB94);
    }
}
