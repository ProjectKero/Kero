/**
 * @note Address: 0x800A20D8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Bounds-checked, order-preserving "append a pointer" primitive for the
 * 44-byte curve/range record family (SweepCurveSample/SweepPairKeyEntry -
 * see game/sweep_data/sweep_data_8021B318.c). If dest's count (+0x1A) has
 * reached its capacity (+0x18), returns FALSE without touching dest;
 * otherwise stores the raw src pointer (not a copy of the record it
 * points at) into dest's pointer array at +0x20 + count*4, increments
 * count, and returns TRUE. dest is a bounded reference list (up to 25
 * entries) built one pointer at a time by fn_800A2114 (its only caller,
 * 687 call sites, always discarding the return value since none of its
 * lists reach the cap) and later consumed by game/IsScaleRecordFinished.c, which
 * reads 5 signed 16-bit fields per referenced record as a timed-schedule/
 * milestone gate.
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
