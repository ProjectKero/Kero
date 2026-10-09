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

#endif
