#ifndef GAME_NARROWSORTEDRANGE_H
#define GAME_NARROWSORTEDRANGE_H

#include <dolphin/types.h>

/* One element of the sorted arrays NarrowSortedRange narrows (0xC bytes); only the
 * key at +4 is read. */
typedef struct KeyedElement {
    f32 pad00; /* the path point's x */
    f32 key;
    f32 pad08; /* the path point's z */
} KeyedElement;

#endif
