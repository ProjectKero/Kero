#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x8002AE74
 * @note Size: 0x20
 *
 * Requests a transition of the top-level game-state machine (see
 * include/game/GameState.h) to state 4, a 3-tab FROGS/ITEMS/OPTIONS
 * management screen shown by the hub-world companion character
 * "Basket-kun" (English localization: Picwick) - confirmed by this
 * function's own real body (byte-exact
 * m2c-sweep match): sets the 0x1000 "transition pending" bit and the
 * next-state index MainLoop reads. True 100%. Graduated out of the sweep
 * pile.
 *
 * NOTE: this function has ZERO callers anywhere in the retail .text
 * section (confirmed via find_bl_callers/find_address_taken_refs over
 * the whole ~1.3MB .text range) - the real entry point into state 4 is a
 * direct inline store of GAME_STATE_PICWICK into g_nextGameStateIndex
 * inside a large, still-undecompiled function at 0x80063F84 (contains
 * real 2D cursor-grid navigation logic, consistent with browsing the
 * inventory grid), not through this wrapper. This sibling-style
 * "MaybeRequestXxxTransition" wrapper may simply be an alternate/unused
 * entry point (its Shop sibling shows the same zero-caller pattern).
 */
void MaybeRequestPicwickTransition(ActorEventRecord *record, void *stack) {
    extern s8 lbl_8029C0C4;

    lbl_8029C0C4 = 0;
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_PICWICK;
}
