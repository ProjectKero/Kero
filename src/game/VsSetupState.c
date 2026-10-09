#include <dolphin/types.h>
#include "main.h"
#include "game/InitVsSetupState.h"
#include "game/VsSetupWizard.h"
#include "game/DrawVsSetupWizard.h"
#include "game/UpdateVsSetupWizard.h"
#include "game/VsSetupState.h"



/**
 * @note Address: 0x8007D6CC
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Per-frame update for GAME_STATE_VS_SETUP (state 13, loads vsset.db) - real
 * state index CONFIRMED (see GameState.h's own comment for the full trace:
 * RequestVsSetupTransition, the ActorEvent-op-369 handler fired when "VS
 * Mode" is confirmed on the SELECT MODE screen, sets g_nextGameStateIndex to
 * this same state). Same shape as UpdatePicwickState/UpdateBottleCapState -
 * see game/PicwickState_2.c's own comment. The matching exit handler for this
 * state hasn't been found/landed yet, so unlike its 2 siblings this file has
 * no existing counterpart (though a InitVsSetupState is referenced by
 * game/AmbientSoundChannel.c's own comment - not yet cross-checked against
 * this file).
 *
 * UpdateVsSetupWizard (see its own header for the real per-frame state
 * machine this drives) is the real "VS SETTINGS" ruleset-picker screen's
 * update code, plus everything after it in the same VS setup flow (Assign
 * Players / Character+Frog select / Get Ready item shop) - all one continuous
 * wizard keyed off a single state byte at +0x30.
 *
 * DrawVsSetupWizard (was fn_8007D718, size 0x1234, see its own file
 * game/DrawVsSetupWizard.c) is called right after with the same wizard
 * record - CONFIRMED to be this wizard's drawing half (same "per-mode
 * function called only while frame update isn't suspended" shape as
 * UpdatePicwickState's own 2nd call). Every one of its ~8 screen panels is
 * independently gated by its own fade-in/transition timer float read off the
 * SAME wizard record, so multiple panels can be mid-crossfade at once during
 * a state transition.
 */
void UpdateVsSetupState(s32 arg) {
    VsSetupWizard *w = g_vsSetupState;

    UpdateVsSetupWizard(g_vsSetupState, arg);
    if (g_frameUpdateSuspended == 0) {
        DrawVsSetupWizard(w);
    }
}
