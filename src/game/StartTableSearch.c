#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/ComputeNormalizedXZDelta.h"
#include "game/CosPoly.h"
#include "game/PsVec.h"
#include "game/StartTableSearch.h"

/**
 * @note Address: 0x800988F8
 * @note Size: 0x164
 * @note Match: 80.65% (fuzzy)
 *
 * Starts a search of a table of `stride`-word records (the first word of the
 * table is its size in words; each record has a position at +4, +8, +0xC)
 * for the ones ahead of the level's actor: within `range` of it on the
 * ground plane and within `angle` of the direction it faces. Records the
 * table in the level data (+0x861C, its record count +0x8620, `stride`
 * +0x8624) and the record numbers found (1-based, at most 0x40, from
 * +0x8628, their count +0x8622) and then pops the first one like
 * fn_800988C4 does, returning it, or 0 when none matched. Real struct
 * names are unconfirmed - kept as raw offsets like fn_800988C4.
 *
 * NonMatching: same size and instruction sequence; register allocation only
 * (retail keeps `stride` in its argument register and the record scan's
 * counters in different registers).
 */
s32 StartTableSearch(void *level, u32 *table, s32 stride, f32 angle, f32 range) {
    u8 *base = (u8 *) level;
    f32 cosine = CosPoly(angle);
    f32 *entry = (f32 *) table;
    s32 found = 0;
    s32 i = 0;
    Vec facing;
    Vec offset;
    u16 cursor;

    *(u32 **) (base + 0x861C) = table;
    *(u16 *) (base + 0x8620) = *table / stride;
    *(u16 *) (base + 0x8624) = stride;
    ComputeNormalizedXZDelta(&facing, (Vec *) (base + 0x318), (Vec *) (base + 0x2DC));
    for (; i < *(u16 *) (base + 0x8620); i++) {
        offset.x = entry[1];
        offset.y = entry[2];
        offset.z = entry[3];
        if (ComputeNormalizedXZDelta(&offset, (Vec *) (base + 0x318), &offset) <= range && DotVec(&facing, &offset) >= cosine) {
            ((u16 *) (base + 0x8628))[found] = i + 1;
            found++;
            if (found >= 0x40) {
                break;
            }
        }
        entry += stride;
    }
    *(u16 *) (base + 0x8626) = 0;
    *(u16 *) (base + 0x8622) = found;
    if (found == 0) {
        return 0;
    }
    cursor = *(u16 *) (base + 0x8626);
    *(u16 *) (base + 0x8626) = cursor + 1;
    return ((u16 *) (base + 0x8628))[cursor];
}
