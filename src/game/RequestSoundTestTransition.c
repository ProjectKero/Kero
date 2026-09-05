#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x8002AD44
 * @note Size: 0x18
 *
 * true 100% - see game/RequestBottleCapTransition.c for why the flags-OR
 * must come before the index store (a register-allocation tie-break,
 * not a logic difference).
 * Requests a transition to game state 6 (Sound Test debug menu, per
 * [[kero_mainloop_exoskeleton]] memory). Byte-identical shape to
 * MaybeRequestBottleCapTransition (game/RequestBottleCapTransition.c).
 */
void MaybeRequestSoundTestTransition(void) {
    g_gameStateFlags |= 0x1000;
    g_nextGameStateIndex = GAME_STATE_SOUND_TEST;
}
