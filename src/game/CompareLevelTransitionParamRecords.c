#include <dolphin/types.h>

/**
 * @note Address: 0x800850D0
 * @note Size: 0x10
 * @note Match: 100%
 *
 * First-time decompile of a previously fully-unclaimed gap (was
 * game/sweep/sweep_800850D0.c). qsort comparator (see the sole real
 * caller, game/fn_80085054.c: `qsort(g_levelTransitionParams + 4,
 * g_levelTransitionParams[2], 0x24, (_compare_function) CompareLevelTransitionParamRecords)`) -
 * a plain signed-32-bit subtraction of both 0x24-byte records' own
 * `+0xC` field.
 */
s32 CompareLevelTransitionParamRecords(const void *elem1, const void *elem2) {
    return *(s32 *) ((u8 *) elem1 + 0xC) - *(s32 *) ((u8 *) elem2 + 0xC);
}
