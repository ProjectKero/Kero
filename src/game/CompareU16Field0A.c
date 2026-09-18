#include <dolphin/types.h>

/**
 * @note Address: 0x8010CB9C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x0 of both elements. Confirmed real caller:
 * fn_8010CBAC (still undecompiled, immediately follows this function in
 * retail). See game/CompareU16Field4A.c's own comment for the full
 * sibling list.
 */
s32 CompareU16Field0A(u16 *a, u16 *b) {
    return *a - *b;
}
