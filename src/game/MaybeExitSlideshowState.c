#include <dolphin/types.h>
#include "game/MaybeExitSlideshowState.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C108; /* the Slideshow state's own private blob pointer, size 0x8 per symbols.txt (sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 and game/MaybeExitVsSetupState.c's own lbl_8029C100) */
extern void *g_actorManager;

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); not yet independently landed. */
extern void fn_800BAFC4(void *arg);
/* Real argument count NOT actually confirmed, despite `state` happening
 * to sit in r3 at both call sites (2026-09-11 correction - the same 2
 * functions are ALSO called from game/MaybeExitMovieState.c, where NO
 * explicit register load precedes either call and r3 holds an unrelated
 * leftover value instead; either both call sites are genuinely 0-arg
 * and this file's own r3=state is pure coincidence from the preceding
 * `stw` reload, or both are genuinely 1-arg and MovieState's call sites
 * just don't need to set it up freshly - can't distinguish without
 * landing one of them). Declared 1-arg here since it reproduces the
 * real bytes at these 2 specific call sites either way (the argument
 * setup, or lack of it, is unaffected by which interpretation is true
 * when the value's already sitting in r3 from other work). */
extern void fn_800BB260(void *state);
extern void fn_800BC7EC(void *state);

/**
 * @note Address: 0x80082CAC
 * @note Size: 0x84
 *
 * GAME_STATE_SLIDESHOW (12)'s real exit handler - see game/GameStates.c's
 * own dispatch table. If the state's own +0x10 field is non-NULL,
 * releases it via fn_800BAFC4 and clears it; unconditionally calls
 * fn_800BB260(state) and fn_800BC7EC(state); resets the actor manager;
 * frees the state's own +0x34 field via GameHeapFree if non-NULL
 * (clearing it); frees the whole state blob via GameHeapFree if
 * non-NULL; clears the state pointer. Same overall teardown shape as
 * the sibling game/MaybeExitGashaponState.c/game/MaybeExitVsSetupState.c,
 * with 2 extra release steps (+0x10/+0x34 fields) specific to this state.
 *
 * NonMatching, 16/38 real word diffs, the SAME root cause already
 * documented in game/MaybeExitGashaponState.c's own comment: retail
 * spills `state` into a real callee-saved register (r31) and keeps it
 * live across every call in the function, while this compile re-reads
 * `lbl_8029C108` fresh from .sbss at each use site instead. Not
 * re-tried here (declaration-order reshuffling already confirmed zero
 * effect on the sibling function's identical shape) - a permuter run is
 * the real next step for this whole small state-teardown-function
 * class, not further one-off hand attempts per file.
 */
void MaybeExitSlideshowState(void) {
    void *state = lbl_8029C108;

    if (*(void **) ((u8 *) state + 0x10) != NULL) {
        fn_800BAFC4(*(void **) ((u8 *) state + 0x10));
        *(void **) ((u8 *) state + 0x10) = NULL;
    }
    fn_800BB260(state);
    fn_800BC7EC(state);
    MaybeResetActorManager(g_actorManager);
    if (*(void **) ((u8 *) state + 0x34) != NULL) {
        GameHeapFree(*(void **) ((u8 *) state + 0x34));
        *(void **) ((u8 *) state + 0x34) = NULL;
    }
    if (state != NULL) {
        GameHeapFree(state);
    }
    lbl_8029C108 = NULL;
}
