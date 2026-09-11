#include <dolphin/types.h>
#include "game/MaybeExitSlideshowState.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C108; /* the Slideshow state's own private blob pointer, size 0x8 per symbols.txt (sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 and game/MaybeExitVsSetupState.c's own lbl_8029C100) */
extern void *g_actorManager;

/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); not yet independently landed. */
extern void fn_800BAFC4(void *arg);
/* Real 0-arg signature CONFIRMED (2026-09-11 correction, superseding
 * this comment's own earlier "1-arg, r3=state" guess): ground-truth
 * disasm shows the branch target for the guarding `if` lands directly
 * on `bl fn_800BB260` with no register load anywhere before either
 * this call or the following `bl fn_800BC7EC` - genuinely 0-arg, not a
 * coincidental r3=state carryover from the preceding `stw`. Matches
 * game/MaybeExitSaveScreenState.c's own already-corrected declaration for
 * the same 2 functions. */
extern void fn_800BB260(void);
extern void fn_800BC7EC(void);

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
 * TRUE 100% match. 2 real bugs, not a register-allocation tie-break:
 * (1) an earlier pass's doc comment here had the residual backwards -
 * retail never spills `state` into a callee-saved register at all, it
 * re-reads `lbl_8029C108` fresh via `@sda21` at every single use site
 * (4 of them); this file's old `void *state = lbl_8029C108;` top-of-
 * function local is what forced the r31 spill and wider stack frame
 * that didn't match. (2) fn_800BB260/fn_800BC7EC are real 0-ARG calls,
 * not 1-arg `(state)` calls as previously declared - ground-truth
 * disasm shows the guarding `if`'s branch target lands directly on
 * `bl fn_800BB260` with no register load before either call; the old
 * "1-arg, r3=state" reading was a coincidental leftover-register
 * misread (see the externs' own corrected comment). Matches
 * game/MaybeExitSaveScreenState.c's already-correct declaration for the
 * same 2 functions.
 */
void MaybeExitSlideshowState(void) {
    if (*(void **) ((u8 *) lbl_8029C108 + 0x10) != NULL) {
        fn_800BAFC4(*(void **) ((u8 *) lbl_8029C108 + 0x10));
        *(void **) ((u8 *) lbl_8029C108 + 0x10) = NULL;
    }
    fn_800BB260();
    fn_800BC7EC();
    MaybeResetActorManager(g_actorManager);
    if (*(void **) ((u8 *) lbl_8029C108 + 0x34) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C108 + 0x34));
        *(void **) ((u8 *) lbl_8029C108 + 0x34) = NULL;
    }
    if (lbl_8029C108 != NULL) {
        GameHeapFree(lbl_8029C108);
    }
    lbl_8029C108 = NULL;
}
