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
 *
 * Real MSL runtime toupper, first-time decompile of a previously
 * fully-unclaimed gap. Same shape as pikmin2's own (there dead-stripped/
 * commented out as "UNUSED FUNCTION" - this binary genuinely links it in).
 *
 * TRUE 100%.
 */
int toupper(int __c) {
    if (__c == -1) {
        return -1;
    }
    return (int) __upper_map[__c & 0xFF];
}
