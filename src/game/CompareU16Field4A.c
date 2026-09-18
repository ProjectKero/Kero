#include <dolphin/types.h>
#include "game/CompareU16Field4A.h"

/**
 * @note Address: 0x8010CB00
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * A `BinarySearch` (game/BinarySearch.c) comparator callback: compares
 * the u16 field at offset +0x4 of both elements. Confirmed real caller:
 * fn_8010CB10 (still undecompiled, immediately follows this function in
 * retail) loads a specific table base + this comparator and calls
 * BinarySearch with them. Table/field real meaning not confirmed.
 * Sibling comparators at the same field offset: CompareU16Field4B (was
 * fn_8010CCD4, game/CompareU16Field4B.c, also used by a 2nd wrapper
 * fn_8010CD40 - i.e. shared across 2 different search sites) and
 * CompareU16Field4C (was fn_8010CD9C, game/CompareU16Field4C.c); at
 * offset +0x0: CompareU16Field0A/B (game/CompareU16Field0A.c,
 * game/CompareU16Field0B.c).
 */
s32 CompareU16Field4A(u16 *a, u16 *b) {
    return a[2] - b[2];
}
