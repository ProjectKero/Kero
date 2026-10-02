#include <dolphin/types.h>
#include "game/NarrowSortedRange.h"

/**
 * @note Address: 0x800401F4
 * @note Size: 0x1C8
 * @note Match: 100% (fuzzy)
 *
 * Narrows the range [*lo, *hi] of `elements` (sorted by key) to the part
 * whose keys reach between `a` and `b` (a <= b). When the first key is below
 * `a`, the range is cut down to start at the last element not above `a`
 * and end at the first one above `b`; when it is entirely below `a` it is
 * cut from the far end instead. When the first key is above `b` the same is
 * done downwards. Returns whether the range is still non-empty; with the
 * first key between `a` and `b` nothing changes and it returns 1.
 */
BOOL NarrowSortedRange(KeyedElement *elements, s32 *lo, s32 *hi, f32 a, f32 b) {
    s32 first = *lo;
    s32 last = *hi;
    f32 key = elements[first].key;
    s32 i;
    s32 j;

    if (key < a) {
        if (elements[last].key > a) {
            for (i = first + 1; i < last; i++) {
                if (elements[i].key > a) {
                    break;
                }
            }
            first = i - 1;
            for (j = i; j < last; j++) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j < last) {
                last = j;
            }
        } else {
            for (i = last - 1; i > first; i--) {
                if (elements[i].key > a) {
                    break;
                }
            }
            last = i + 1;
            for (j = i; j > first; j--) {
                if (elements[j].key > b) {
                    break;
                }
            }
            if (j > first) {
                first = j;
            }
        }
    } else if (key > b) {
        for (i = first + 1; i < last; i++) {
            if (elements[i].key < b) {
                break;
            }
        }
        first = i - 1;
        for (j = i; j < last; j++) {
            if (elements[j].key < a) {
                break;
            }
        }
        if (j < last) {
            last = j;
        }
    } else {
        return TRUE;
    }
    *lo = first;
    *hi = last;
    return first < last;
}
