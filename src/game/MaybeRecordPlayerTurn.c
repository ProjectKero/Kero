#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x80007564
 * @note Size: 0x38
 *
 * Records the current player index (g_levelData+0xE) into a byte log at
 * g_levelData+0x10, indexed by a running counter at g_levelData+0xD
 * (which is then incremented). Also sets the current player's own
 * PlayerRecord+0x16 flag byte to 1 (PlayerRecord array base is
 * g_levelData+0 itself, stride 0xA0 - see include/game/GameState.h).
 * Reads as "log this player's turn / mark them as having played". Real
 * field names beyond the confirmed offsets are unconfirmed. True 100%.
 */
void MaybeRecordPlayerTurn(void) {
    u8 *level = (u8 *) g_levelData;

    level[level[0xD] + 0x10] = level[0xE];
    level[level[0xE] * 0xA0 + 0x16] = 1;
    level[0xD] = level[0xD] + 1;
}
