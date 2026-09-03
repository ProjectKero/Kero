#include <dolphin/types.h>

/**
 * @note Address: 0x8010CE28
 * @note Size: 0x10
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x0 of both elements. Confirmed real caller:
 * fn_8010CE38 (still undecompiled, immediately follows this function in
 * retail). See game/CompareU16Field4A.c's own comment for the full
 * sibling list.
 */
s32 CompareU16Field0B(u16 *a, u16 *b) {
    return *a - *b;
}
