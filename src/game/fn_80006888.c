#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/GameState.h"
#include "game/fn_80006888.h"

/**
 * @note Address: 0x80006888
 * @note Size: 0x16C
 * @note Match: 100% (fuzzy)
 *
 * A getter over the level data for the event scripts: `kind` picks the
 * value (0-19) and `player` is the player index some of them read. The
 * level data holds 0xA0-byte player records from offset 0, with the current
 * player's index at +0xE. Real struct names are unconfirmed - kept as raw
 * offsets. Returns 0 for a kind out of range.
 */
s32 fn_80006888(s32 kind, s32 player) {
    u8 *level = (u8 *) g_levelData;
    PlayerRecord *players = (PlayerRecord *) g_levelData;
    s32 result = 0;

    switch (kind) {
    case 0:
        result = *(u16 *) (level + 0x2CC);
        break;
    case 1:
        result = level[0];
        break;
    case 2:
        result = level[2];
        break;
    case 3:
        result = level[0xF] + 1;
        break;
    case 4:
        result = (s32) players[level[0xE]].field0x18[0];
        break;
    case 17:
        result = (s32) players[level[0xE]].field0x18[1];
        break;
    case 18:
        result = (s32) players[level[0xE]].field0x18[2];
        break;
    case 5:
        result = (s32) players[level[0xE]].field0x24;
        break;
    case 6:
        result = *(u16 *) ((u8 *) ((Actor *) players[player].field0x18[0])->extraData + 0x78);
        break;
    case 7:
        result = *(u16 *) ((u8 *) ((Actor *) players[level[0xE]].field0x24)->extraData + 0x78);
        break;
    case 8:
        result = level[0x85F1];
        break;
    case 9:
        result = level[0x2CE] + 1;
        break;
    case 10:
        result = level[0x2CF] + 1;
        break;
    case 11:
        result = players[level[0xE]].field0x14;
        break;
    case 12:
        result = players[player].field0x16;
        break;
    case 13:
        result = players[player].field0x7C;
        break;
    case 14:
        result = level[0xC];
        break;
    case 15:
        result = level[0xE];
        break;
    case 16:
        result = players[player].padSlotIndex == -1;
        break;
    case 19:
        result = players[player].controlScheme;
        break;
    }
    return result;
}
