#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"
#include "game/ReadSearchTableWord.h"

/**
 * @note Address: 0x8009888C
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Reads word `word` of record `record` of the level's search table (each
 * record searchStride words, after the table's size word), or returns -1
 * when `record` is past the last one.
 */
s32 ReadSearchTableWord(LevelData *level, s32 record, s32 word) {
    if (record < (s32) level->searchCount) {
        return level->searchTable[word + record * level->searchStride + 1];
    }
    return -1;
}
