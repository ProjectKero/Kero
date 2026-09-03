#include <dolphin/types.h>

/**
 * @note Address: 0x8010CD9C
 * @note Size: 0x10
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x4 of both elements. Confirmed real caller:
 * fn_8010CDAC (still undecompiled, immediately follows this function in
 * retail). See game/CompareU16Field4A.c's own comment for the full
 * sibling list.
 */
s32 CompareU16Field4C(u16 *a, u16 *b) {
    return a[2] - b[2];
}
