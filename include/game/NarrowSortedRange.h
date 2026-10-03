#ifndef GAME_NARROWSORTEDRANGE_H
#define GAME_NARROWSORTEDRANGE_H

#include <dolphin/types.h>

/* One element of the sorted arrays NarrowSortedRange narrows (0xC bytes); only the
 * key at +4 is read. */
typedef struct KeyedElement {
    f32 unk0;
    f32 key;
    f32 unk8;
} KeyedElement;

/* Narrows the index range [*lo, *hi] of `elements` (sorted by key) to the
 * elements whose keys lie between `a` and `b`, given that the range may start
 * or end outside them. Returns whether any range is left. */
BOOL NarrowSortedRange(KeyedElement *elements, s32 *lo, s32 *hi, f32 a, f32 b);

#endif
