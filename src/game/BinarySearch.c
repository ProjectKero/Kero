#include <dolphin/types.h>

/**
 * @note Address: 0x8011D228
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * A generic, project-wide binary search: standard 1-based `lo`/`hi`
 * bounds (`lo=1, hi=count`), `mid=(lo+hi)/2`, element address computed
 * as `table + (mid-1)*stride`, `compare(key, elem)` decides which half
 * to keep (0 = found, return the element pointer; <0 = search the low
 * half; >0 = search the high half), returns NULL if never found.
 */
void *BinarySearch(void *key, void *table, s32 count, s32 stride, s32 (*compare)(void *, void *)) {
    if (count != 0) {
        s32 lo = 1;
        s32 hi = count;

        do {
            s32 mid = (lo + hi) >> 1;
            u8 *elem = (u8 *) table + stride * (mid - 1);
            s32 cmp = compare(key, elem);

            if (cmp == 0) {
                return elem;
            }
            if (cmp < 0) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        } while (lo <= hi);
    }

    return NULL;
}
