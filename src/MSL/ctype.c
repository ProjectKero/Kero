#include <ctype.h>

extern unsigned char __upper_map[256]; /* real MSL uppercase-conversion table, distinct from
                                         * __ctype_map's own bitmask classification table
                                         * (see include/ctype.h) - confirmed via pikmin2's own
                                         * commented-out "UNUSED FUNCTION" toupper source,
                                         * identical shape/size (0x24) to this real, actually-
                                         * linked-in copy. */

/**
 * @note Address: 0x800F91D8
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Real MSL runtime toupper. Pikmin2's build dead-strips the same
 * function (kept there as a commented-out "UNUSED FUNCTION"), but
 * Kero genuinely links it in.
 */
int toupper(int __c) {
    if (__c == -1) {
        return -1;
    }
    return (int) __upper_map[__c & 0xFF];
}
