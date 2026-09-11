#include <dolphin/types.h>
#include "game/MaybeExitSaveScreenState.h"
#include "game/MaybeConditionalHeapFree.h"
#include "game/MaybeResetActorManager.h"
#include "game/GameHeap.h"

extern void *lbl_8029C168; /* the Movie state's own private blob pointer, size 0x8 per symbols.txt (sibling of game/MaybeExitGashaponState.c's own lbl_8029C0E0 and similar) */
extern void *g_actorManager;

/* Real 2-arg signature confirmed via this call site (called with (0,
 * 0)); not yet independently landed. */
extern void MaybeSetAmbientSoundChannel(s32 a, s32 b);
/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x10 field); real name via symbols.txt, not yet
 * independently landed. */
extern void FreeRecordHeapBuffers(void *arg);
/* Real 1-arg signature confirmed via this call site (called with the
 * state's own +0x54 field); not yet independently landed. */
extern void fn_800BEF70(void *arg);
/* Real call-site argument NOT confirmed - no explicit register load
 * precedes either of these 2 calls in retail's own disasm (see this
 * file's own top comment), so whatever value r3 happens to hold at each
 * site (MaybeConditionalHeapFree's own return, unconfirmed) may just be
 * leftover, not a deliberate argument. Declared 0-arg here rather than
 * guessing a signature from a coincidental register value - same
 * functions game/MaybeExitSlideshowState.c calls, whose own comment
 * previously (wrongly) asserted a confirmed 1-arg `state` signature for
 * the identical reason; that file needs the same correction. */
extern void fn_800BB260(void);
extern void fn_800BC7EC(void);

/**
 * @note Address: 0x8009F5CC
 * @note Size: 0x9C
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real exit handler - see game/GameStates.c's
 * own dispatch table. Mutes the ambient sound channel; conditionally
 * releases the state's own +0x10 field via FreeRecordHeapBuffers and
 * its +0x54 field via fn_800BEF70; conditionally frees the state's own
 * +0x50 field via GameHeapFree (clearing it); calls
 * MaybeConditionalHeapFree(state->0x1c) then fn_800BB260()/fn_800BC7EC()
 * (both apparently 0-arg here - see the externs' own comment); resets
 * the actor manager; frees the whole state blob via GameHeapFree;
 * clears the state pointer.
 *
 * TRUE 100% match. One real bug caught and fixed via elfutil.py
 * diff_symbol's own relocation-name check: FreeRecordHeapBuffers was
 * initially mis-declared as `fn_800BB074` despite symbols.txt already
 * naming it. The remaining gap (an earlier pass's doc comment here had
 * it backwards) was not a register-allocation tie-break either: retail
 * never spills `state` into a callee-saved register at all - it
 * re-reads `lbl_8029C168` fresh via `@sda21` at each of its 6 real use
 * sites, including deferring the very first read until AFTER the
 * MaybeSetAmbientSoundChannel call (this file's old top-of-function
 * `void *state = lbl_8029C168;` local forced an eager load before that
 * call plus the r31 spill/wider stack frame that didn't match). Same
 * fix as game/MaybeExitGashaponState.c/game/MaybeExitSlideshowState.c.
 */
void MaybeExitSaveScreenState(void) {
    MaybeSetAmbientSoundChannel(0, 0);
    if (*(void **) ((u8 *) lbl_8029C168 + 0x10) != NULL) {
        FreeRecordHeapBuffers(*(void **) ((u8 *) lbl_8029C168 + 0x10));
    }
    if (*(void **) ((u8 *) lbl_8029C168 + 0x54) != NULL) {
        fn_800BEF70(*(void **) ((u8 *) lbl_8029C168 + 0x54));
    }
    if (*(void **) ((u8 *) lbl_8029C168 + 0x50) != NULL) {
        GameHeapFree(*(void **) ((u8 *) lbl_8029C168 + 0x50));
        *(void **) ((u8 *) lbl_8029C168 + 0x50) = NULL;
    }
    MaybeConditionalHeapFree(*(void **) ((u8 *) lbl_8029C168 + 0x1c));
    fn_800BB260();
    fn_800BC7EC();
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(lbl_8029C168);
    lbl_8029C168 = NULL;
}
