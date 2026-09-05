#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002A718
 * @note Size: 0x18
 *
 * true 100% - the two statements must be written in this exact order
 * (flags OR before index store) for MWCC to keep g_gameStateFlags in
 * r3 and the index constant in r0, matching retail's register roles;
 * the "natural" index-then-flags order flips the two, a recurring
 * register tie-break across all 6 RequestXxxTransition siblings.
 * Requests a transition to game state 15 ("bocap" feature, per
 * [[kero_mainloop_exoskeleton]] memory) by setting g_nextGameStateIndex
 * and MainLoop's own pending-transition bit (g_gameStateFlags |=
 * 0x1000). Byte-identical shape to the other RequestXxxTransition
 * siblings at different target indices (see game/RequestVsSetupTransition.c
 * and friends).
 */
void MaybeRequestBottleCapTransition(void) {
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_BOTTLE_CAP;
}
