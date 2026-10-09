#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Vec3Math.h"
#include "game/SinCosPoly.h"
#include "game/PsVec.h"
#include "game/StartTableSearch.h"
#include "game/GameState.h"
#include "game/GameStates.h"
#include "game/NowLoadingState.h"

/**
 * @note Address: 0x800988F8
 * @note Size: 0x164
 * @note Match: 90.20% (fuzzy)
 *
 * Starts a search of a table of `stride`-word records (the first word of the
 * table is its size in words; each record has a position at +4, +8, +0xC)
 * for the ones ahead of the level's actor: within `range` of it on the
 * ground plane and within `angle` of the direction it faces (from aimFrom
 * toward aimTarget). Records the table, its record count and `stride` in
 * the level data and the record numbers found (1-based, at most 64, in
 * searchHits) and then pops the first one like NextTableSearchHit does,
 * returning it, or 0 when none matched.
 *
 * NonMatching: same size and instruction sequence; register allocation only
 * (retail keeps `stride` in its argument register and the record scan's
 * counters in different registers).
 */
s32 StartTableSearch(LevelData *level, u32 *table, s32 stride, f32 angle, f32 range) {
    f32 cosine = CosPoly(angle);
    s32 i;
    s32 found = 0;
    f32 *entry;
    Vec facing;
    Vec offset;
    u16 cursor;

    level->searchTable = table;
    level->searchCount = *table / stride;
    level->searchStride = stride;
    ComputeNormalizedXZDelta(&facing, &level->aimFrom, &level->aimTarget);
    entry = (f32 *) table;
    for (i = 0; i < level->searchCount; i++) {
        offset.x = entry[1];
        offset.y = entry[2];
        offset.z = entry[3];
        if (ComputeNormalizedXZDelta(&offset, &level->aimFrom, &offset) <= range && DotVec(&facing, &offset) >= cosine) {
            level->searchHits[found] = i + 1;
            found++;
            if (found >= 0x40) {
                break;
            }
        }
        entry += stride;
    }
    level->searchCursor = 0;
    level->searchHitCount = found;
    if (found == 0) {
        return 0;
    }
    cursor = level->searchCursor;
    level->searchCursor = cursor + 1;
    return level->searchHits[cursor];
}
