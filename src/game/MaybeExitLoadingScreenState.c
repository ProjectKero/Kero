#include <dolphin/types.h>
#include "game/MaybeExitLoadingScreenState.h"
#include "game/GameHeap.h"

extern void *lbl_8029C098; /* the Loading-screen state's own private blob pointer, size 0x8 per symbols.txt (sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 and similar) */

extern void ClearPadSlotFlags(s32 slot);
extern void MaybeSetAmbientSoundChannel(s32 a, s32 b);
/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0xa4 field). Possibly the same function
 * include/game/GameState.h's own HubTransitionUpdate writeup calls
 * "SetupHubTransitionHintWidget" at this identical address (a lazily-
 * allocated help-overlay handle, gated on a flag) - that identification
 * was made in a different investigation context and not independently
 * re-confirmed here, so kept as fn_800BC618 rather than asserting the
 * name. Not yet independently landed. */
extern void fn_800BC618(void *arg);

/**
 * @note Address: 0x8002599C
 * @note Size: 0x94
 *
 * GAME_STATE_LOADING (0)'s real exit handler - see game/GameStates.c's
 * own dispatch table. Clears pad slot 1's flags, mutes the ambient
 * sound channel, conditionally releases the state's own +0xa4 field via
 * fn_800BC618 (see its own extern comment), conditionally frees the
 * state's own +0x9c and +0xa0 fields via GameHeapFree (clearing each),
 * then unconditionally frees the whole state blob via GameHeapFree
 * (NO null check on `state` itself here, unlike the sibling
 * game/MaybeExitGashaponState.c/game/MaybeExitVsSetupState.c - confirmed
 * via disasm, not an oversight) and clears the state pointer.
 *
 * TRUE 100% match. Same fix as the other sibling state-exit handlers
 * this session: an earlier pass's doc comment here had the residual
 * backwards - retail never spills `state` into a callee-saved register
 * at all, it re-reads `lbl_8029C098` fresh via `@sda21` at each of its
 * 6 real use sites; this file's old top-of-function `void *state =
 * lbl_8029C098;` local is what forced the r31 spill and wider stack
 * frame that didn't match.
 */
void MaybeExitLoadingScreenState(void) {
    ClearPadSlotFlags(1);
    MaybeSetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) lbl_8029C098 + 0xa4) != NULL) {
        fn_800BC618(*(void **) ((u8 *) lbl_8029C098 + 0xa4));
    }
    if (*(void **) ((u8 *) lbl_8029C098 + 0x9c) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C098 + 0x9c));
        *(void **) ((u8 *) lbl_8029C098 + 0x9c) = NULL;
    }
    if (*(void **) ((u8 *) lbl_8029C098 + 0xa0) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C098 + 0xa0));
        *(void **) ((u8 *) lbl_8029C098 + 0xa0) = NULL;
    }
    GameHeapFree(lbl_8029C098);
    lbl_8029C098 = NULL;
}
