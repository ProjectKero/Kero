/**
 * @note Address: 0x800A20D8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Appends a channel set (5 CurveChannels) to a ScaleRecord's list: returns
 * FALSE if the list is full (count == capacity), otherwise stores the
 * pointer, increments count and returns TRUE. fn_800A2114 is the only
 * caller and ignores the result.
 */
#include <dolphin/types.h>
#include "game/ScaleRecord.h"
#include "game/fn_800A20D8.h"

BOOL MaybeAppendCurveSampleRef(ScaleRecord *dest, void *src) {
    u16 count = dest->count;
    u16 capacity = dest->capacity;

    if (count < capacity) {
        dest->count = count + 1;
        dest->records[count] = src;
        return TRUE;
    }
    return FALSE;
}
