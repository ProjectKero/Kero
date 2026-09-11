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
 * NonMatching, 18/40 real word diffs, the SAME root cause already
 * documented on game/MaybeExitGashaponState.c and 2 other sibling
 * state-exit handlers this session: retail spills `state` into a
 * callee-saved register (r31) and keeps it live across every call,
 * while this compile reloads the global fresh at each use site. Not
 * re-tried by hand (declaration-order and the `register` keyword both
 * already confirmed zero effect on this exact residual class) - a
 * permuter run across the whole small state-teardown-function cluster
 * is the real next step, not further one-off attempts per file.
 */
void MaybeExitLoadingScreenState(void) {
    void *state = lbl_8029C098;

    ClearPadSlotFlags(1);
    MaybeSetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) state + 0xa4) != NULL) {
        fn_800BC618(*(void **) ((u8 *) state + 0xa4));
    }
    if (*(void **) ((u8 *) state + 0x9c) != NULL) {
        GameHeapFree(*(void **) ((u8 *) state + 0x9c));
        *(void **) ((u8 *) state + 0x9c) = NULL;
    }
    if (*(void **) ((u8 *) state + 0xa0) != NULL) {
        GameHeapFree(*(void **) ((u8 *) state + 0xa0));
        *(void **) ((u8 *) state + 0xa0) = NULL;
    }
    GameHeapFree(state);
    lbl_8029C098 = NULL;
}
