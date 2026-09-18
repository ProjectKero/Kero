#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include <game/GameState.h>
#include "m2c_macros.h"
#include "game/RequestPicwickTransition.h"

/**
 * @note Address: 0x8002AE74
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Requests a transition of the top-level game-state machine (see
 * include/game/GameState.h) to state 4, a 3-tab FROGS/ITEMS/OPTIONS
 * management screen shown by the hub-world companion character
 * "Basket-kun" (English localization: Picwick): sets the 0x1000
 * "transition pending" bit and the next-state index MainLoop reads.
 *
 * This function has ZERO callers anywhere in the retail .text section
 * (confirmed via find_bl_callers/find_address_taken_refs over the whole
 * ~1.3MB .text range) - the real entry point into state 4 is a direct
 * inline store of GAME_STATE_PICWICK into g_nextGameStateIndex inside a
 * large, still-undecompiled function at 0x80063F84 (contains real 2D
 * cursor-grid navigation logic, consistent with browsing the inventory
 * grid), not through this wrapper. This sibling-style
 * "RequestXxxTransition" wrapper may simply be an alternate/unused entry
 * point (its Shop sibling shows the same zero-caller pattern).
 */
void RequestPicwickTransition(ActorEventRecord *record, void *stack) {
    extern s8 lbl_8029C0C4;

    lbl_8029C0C4 = 0;
    g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    g_nextGameStateIndex = GAME_STATE_PICWICK;
}
