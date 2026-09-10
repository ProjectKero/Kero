#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/AccumulateOptionalFloat.h"
#include "game/fn_800A1E9C.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/fn_800BC618.h"

extern s32 g_actorManager;
extern PadSlot *g_padStatus;
extern void *lbl_8029C0D8; /* results-screen context blob, see game/ResultsState.c's own MaybeInitResultsState */

/* The 8-entry per-substate dispatch table for GAME_STATE_RESULTS (see
 * game/sweep_data/sweep_data_8016A5F8.c's own `lbl_8016C46C` definition) -
 * same "claim a substate handler by a small state-index byte" family as
 * Champion/Attract Mode/Stroke Play's own per-mode dispatch tables
 * (`lbl_80164760+0x14`/`lbl_8016E4BC`/`lbl_8016E77C`), but scoped to the
 * results/ranking screen's own substates (title card, podium reveal,
 * "continue?" prompt, etc - not independently identified per-entry yet). */
typedef s32 (*ResultsSubStateFn)(void *ctx, PadSlot *pad, f32 dt);
extern void *lbl_8016C46C[8]; /* real definition is a struct of 8 void* in
                                  game/sweep_data/sweep_data_8016A5F8.c - same
                                  memory layout, declared here as an array so
                                  it can be indexed by ctx[0] */

extern u8 lbl_80262520[0xA0]; /* shared progress-bar widget, see game/LevelState.c's own use */
extern u8 lbl_802624E0[0x40]; /* shared fade widget, see game/DolphinRuntimeState.c's own definition */
extern f32 lbl_8029E010;      /* this state's own per-frame delta-time, same role as Champion's lbl_8029C9A0 */

extern void fn_8006F0D4(void *ctx);
extern s32 fn_8008A920(s32 soundSourceHandle);
extern s32 fn_8008ABF4(s32 soundSourceHandle, f32 dt);
extern s32 fn_800A1E6C(void *scaleRecord);
extern void fn_800BB32C(void);
extern void fn_800BC8B8(void);
extern void fn_800BB594(u32 trg, f32 dt);
extern void fn_800BC998(u32 trg, f32 dt);
extern void MaybeAdvanceGrowState(u8 *widget, f32 dt);
extern void MaybeUpdateFadeState(u8 *widget, f32 dt);
extern void MaybeResetTextWindows(void);
extern void MaybeSetTextRenderState(void);
extern void MaybeRestoreRenderState(void);
extern void MaybeFinishFrameCopy(void);
extern void fn_800ACD78(s32 actorManager);
extern void fn_8013FD1C(u8 *widget);
extern void fn_8013F0F0(void);

/**
 * @note Address: 0x800710A4
 * @note Size: 0x24C
 *
 * Game state 7 (GAME_STATE_RESULTS)'s `update`. `ctx` is the results
 * screen's own GameHeapAlloc'd 0x14D8-byte context blob (see
 * game/ResultsState.c's own `MaybeInitResultsState` for the allocation and
 * most of this struct's other confirmed fields) - held in the file-scope
 * global `lbl_8029C0D8` (already referenced by name, as a raw `void*`, by
 * 10+ other already-landed files in this project; e.g.
 * game/ForwardActorResultFromGameStateResults.c reads its own `+0x13CC`
 * sound-source-handle field).
 *
 * For each of `elapsedFrames` ticks: refreshes this frame's 4 `PadSlot*`
 * pointers at `ctx+0x70..0x7C` (port 0 reuses the already-current-frame
 * `g_padStatus` on the FIRST tick only, exactly the same idiom
 * `UpdateLevelState` uses for `g_levelData+0x2BC`), dispatches to
 * this screen's own current substate handler via `lbl_8016C46C[ctx[0]]`
 * (passing `ctx`, the port-0 pad, and this state's own delta-time) and, if
 * that handler returns a new state index different from `ctx[0]`, latches
 * `ctx[1]=oldState`/`ctx[0]=newState` and clears `ctx[2]`/`ctx+0x13E4`
 * (an "just changed substate" reset, same shape as every other per-mode
 * dispatch table in this project). Ticks a "focus overlay" widget in/out
 * via `SetupHubTransitionHintWidget`/`fn_800BC618` gated on `ctx+0x13E4`'s own flag byte,
 * accumulates elapsed time into each of the (up to 4) per-player
 * `ScaleRecord*` widgets at `ctx+0x13BC..0x13C8` (see
 * `game/ConditionalHeapFree2.c`'s own `AllocScaleRecord`) while
 * `fn_800A1E6C`/`fn_800A1E9C` say that widget is both active and not yet
 * finished, then ticks the results screen's own sound-source handle
 * (`ctx+0x13CC`) and its port-0 "newly pressed" input handlers
 * (`fn_800BB594`/`fn_800BC998`, passed 0 instead of the real `trg` bits
 * while `ctx+0x13E4` is set - i.e. input is swallowed while the substate
 * transition/overlay flag is active) plus the 2 shared progress-bar/fade
 * widgets (`lbl_80262520`/`lbl_802624E0`).
 *
 * After the tick loop: resets/re-applies the shared text-window and
 * render-state machinery (`MaybeResetTextWindows`/`fn_800ACD78`/
 * `MaybeSetTextRenderState`), a further pair of per-context/per-sound-
 * source ticks (`fn_8006F0D4`/`fn_8008A920`), 2 more generic UI ticks
 * (`fn_800BB32C`/`fn_800BC8B8`), and one-shot "finished" callbacks for the
 * 2 shared widgets (`fn_8013FD1C`/`fn_8013F0F0`) before restoring render
 * state and finishing the frame copy - the SAME closing sequence shape
 * every other top-level state's own `update` uses.
 *
 * No per-player score/hole-count field, no cross-player comparison, and no
 * win-condition check anywhere in this function - it is a pure results-
 * screen UI tick (pad input routed to a substate dispatch table, widget
 * animation, sound-source housekeeping). Whatever computed each player's
 * displayed rank/score already happened before this state was ever
 * entered (see `game/ResultsState.c`'s own `MaybeInitResultsState`, which
 * only ever READS the already-populated `g_levelTransitionParams` rank/
 * score fields, never computes them).
 *
 * NonMatching, not yet built/diffed against retail - real struct/field
 * names for `ctx` beyond the ones cited above are unconfirmed; the 8
 * `lbl_8016C46C` substate handlers themselves are still undecompiled.
 */
void MaybeUpdateResultsState(s32 elapsedFrames) {
    u8 *ctx = (u8 *) lbl_8029C0D8;
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        u8 oldState;
        s32 newState;
        void **scaleRecords;
        s32 j;
        u32 trg;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x70) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x70) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x74) = UpdatePadSystem(1);
        *(PadSlot **) (ctx + 0x78) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x7C) = UpdatePadSystem(3);

        newState = ((ResultsSubStateFn) lbl_8016C46C[ctx[0]])(ctx, *(PadSlot **) (ctx + 0x70), lbl_8029E010);
        if (newState >= 0) {
            oldState = ctx[0];
            if (newState != (s32) oldState) {
                ctx[1] = oldState;
                ctx[0] = (u8) newState;
                ctx[2] = 0;
                *(u32 *) (ctx + 0x13E4) = 0;
            }
        }

        if (ctx[0x13E4] != 0) {
            if (*(u32 *) (ctx + 0x14) == 0) {
                *(void **) (ctx + 0x14) = SetupHubTransitionHintWidget(5, -1, *(u32 *) (ctx + 0x8C));
            }
        } else if (*(u32 *) (ctx + 0x14) != 0) {
            fn_800BC618(*(void **) (ctx + 0x14));
            *(void **) (ctx + 0x14) = NULL;
        }

        scaleRecords = (void **) (ctx + 0x13BC);
        for (j = 0; j < 4; j++) {
            if (fn_800A1E6C(scaleRecords[j]) != 0 && fn_800A1E9C(scaleRecords[j]) == 0) {
                MaybeAccumulateOptionalFloat((f32 *) scaleRecords[j], lbl_8029E010);
            }
        }

        fn_8008ABF4(*(s32 *) (ctx + 0x13CC), lbl_8029E010);

        trg = (*(PadSlot **) (ctx + 0x70))->trg;
        fn_800BB594(trg, lbl_8029E010);
        fn_800BC998(ctx[0x13E4] != 0 ? 0U : trg, lbl_8029E010);

        if (lbl_80262520[0] != 0) {
            MaybeAdvanceGrowState(lbl_80262520, lbl_8029E010);
        }
        if (lbl_802624E0[0] != 0) {
            MaybeUpdateFadeState(lbl_802624E0, lbl_8029E010);
        }
    }

    MaybeResetTextWindows();
    fn_800ACD78(g_actorManager);
    MaybeSetTextRenderState();
    fn_8006F0D4(ctx);
    fn_8008A920(*(s32 *) (ctx + 0x13CC));
    fn_800BB32C();
    fn_800BC8B8();

    if (lbl_80262520[0] != 0) {
        fn_8013FD1C(lbl_80262520);
    }
    if (lbl_802624E0[0] != 0) {
        fn_8013F0F0();
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}
