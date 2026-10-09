#include <dolphin/types.h>
#include "game/NextTableSearchHit.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"

/**
 * @note Address: 0x800988C4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Pops the next record StartTableSearch found (searchHits at
 * searchCursor), or returns 0 once all searchHitCount of them are used.
 */
s32 NextTableSearchHit(LevelData *level) {
    u16 *limit = &level->searchHitCount;
    u16 *cursor = &level->searchCursor;

    if (*cursor < *limit) {
        u16 old = (*cursor)++;
        return level->searchHits[old];
    }
    return 0;
}
