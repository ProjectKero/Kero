#include <dolphin/types.h>
#include "game/MaybeDrawVsSetupWizard.h"
#include "game/MaybeUpdateVsSetupWizard.h"


extern s32 g_frameUpdateSuspended;
extern s32 lbl_8029C100;

/**
 * @note Address: 0x8007D6CC
 * @note Size: 0x4C
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_8007D644_text.s).
 * Per-frame update for GAME_STATE_VS_SETUP (state 13, loads vsset.db) -
 * real state index now CONFIRMED (see GameState.h's own comment for the
 * full trace: MaybeRequestVsSetupTransition, the ActorEvent-op-369
 * handler fired when "VS Mode" is confirmed on the SELECT MODE screen,
 * sets g_nextGameStateIndex to this same state). Same shape as
 * MaybeUpdatePicwickState/MaybeUpdateBottleCapState - see
 * game/PicwickState_2.c's own comment. The matching exit handler for
 * this state hasn't been found/landed yet, so unlike its 2 siblings
 * this file has no existing counterpart (though a MaybeInitVsSetupState
 * is referenced by game/AmbientSoundChannel.c's own comment - not yet
 * cross-checked against this file). True 100%.
 *
 * MaybeUpdateVsSetupWizard (see its own header for the real per-frame
 * state machine this drives) is the real "VS SETTINGS" ruleset-picker
 * screen's update code, plus everything after it in the same VS setup
 * flow (Assign Players / Character+Frog select / Get Ready item shop) -
 * all one continuous wizard keyed off a single state byte at +0x30.
 *
 * MaybeDrawVsSetupWizard (was fn_8007D718, size 0x1234, see its own file
 * game/MaybeDrawVsSetupWizard.c) is called right after with the
 * PRE-update state id - CONFIRMED to be this wizard's drawing half (same
 * "per-mode function called only while frame update isn't suspended"
 * shape as MaybeUpdatePicwickState's own 2nd call). Its own body doesn't
 * actually switch on the passed-in state id though - every one of its
 * ~8 screen panels is independently gated by its own fade-in/transition
 * timer float read off the SAME wizard record, so multiple panels can be
 * mid-crossfade at once during a state transition.
 */
void MaybeUpdateVsSetupState(s32 arg) {
    s32 stateId = lbl_8029C100;

    MaybeUpdateVsSetupWizard(lbl_8029C100, arg);
    if (g_frameUpdateSuspended == 0) {
        MaybeDrawVsSetupWizard(stateId);
    }
}
