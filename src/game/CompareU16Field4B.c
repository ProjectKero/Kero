#include <dolphin/types.h>

/**
 * @note Address: 0x8010CCD4
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x4 of both elements. Confirmed real
 * callers: fn_8010CCE4 AND fn_8010CD40 (both still undecompiled) each
 * load their own table base and call BinarySearch with this SAME
 * comparator - i.e. this one is reused across (at least) 2 different
 * search sites, unlike its siblings. See game/CompareU16Field4A.c's own
 * comment for the full sibling list.
 */
s32 CompareU16Field4B(u16 *a, u16 *b) {
    return a[2] - b[2];
}
