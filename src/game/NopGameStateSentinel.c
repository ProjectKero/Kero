#include <dolphin/types.h>

/**
 * @note Address: 0x80006238
 * @note Size: 0x4
 *
 * Real no-op stub, not an unclaimed function. Confirmed as the
 * init/update/exit target for g_gameStates' own sentinel/terminator
 * entry (GAME_STATE_COUNT, see include/game/GameState.h) - shared by
 * all 3 of that entry's function-pointer slots. True 100%. Graduated
 * out of the sweep pile.
 */
void Nop_80006238(void) {
}
