#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Vec3Math.h"
#include "game/TrigPoly.h"
#include "game/PsVec.h"
#include "game/StartTableSearch.h"
#include "game/GameState.h"
#include "game/NextTableSearchHit.h"
#include "game/ReadSearchTableWord.h"

/**
 * @note Address: 0x800988F8
 * @note Size: 0x164
 * @note Match: 100%
 *
 * Starts a search of a table of `stride`-word records (the first word of the
 * table is its size in words; each record has a position at +4, +8, +0xC)
 * for the ones ahead of the level's actor: within `range` of it on the
 * ground plane and within `angle` of the direction it faces (from aimFrom
 * toward aimTarget). Records the table, its record count and `stride` in
 * the level data and the record numbers found (1-based, at most 64, in
 * searchHits) and then pops the first one like NextTableSearchHit does,
 * returning it, or 0 when none matched.
 */
s32 StartTableSearch(LevelData *level, u32 *table, s32 stride, f32 angle, f32 range) {
    f32 cosine = CosPoly(angle);
    s32 i;
    s32 found;
    f32 *entry;
    Vec facing;
    Vec offset;

    level->searchTable = table;
    level->searchCount = *table / stride;
    level->searchStride = stride;
    ComputeNormalizedXZDelta(&facing, &level->aimFrom, &level->aimTarget);
    found = 0;
    entry = (f32 *) table;
    for (i = 0; i < level->searchCount; i++) {
        offset.x = entry[1];
        offset.y = entry[2];
        offset.z = entry[3];
        if (ComputeNormalizedXZDelta(&offset, &level->aimFrom, &offset) <= range && DotVec(&facing, &offset) >= cosine) {
            level->searchHits[found++] = i + 1;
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
    return level->searchHits[level->searchCursor++];
}

/**
 * @note Address: 0x800988C4
 * @note Size: 0x34
 * @note Match: 100%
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

/**
 * @note Address: 0x8009888C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Reads word `word` of record `record` of the level's search table (each
 * record searchStride words, after the table's size word), or returns -1
 * when `record` is past the last one.
 */
s32 ReadSearchTableWord(LevelData *level, s32 record, s32 word) {
    if (record < level->searchCount) {
        return level->searchTable[word + record * level->searchStride + 1];
    }
    return -1;
}
