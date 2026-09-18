#include <dolphin/types.h>

extern s16 lbl_8025C1E0[0x400];

/**
 * @note Address: 0x8011D19C
 * @note Size: 0x8C
 * @note Match: 100%
 *
 * True 100%. Fixed-point sine via a 0x400-entry quarter-wave lookup table
 * (lbl_8025C1E0, still living in an unclaimed data blob) with quadrant
 * symmetry: arg0 is a 12-bit angle (0x1000 = full circle); quadrant 0 reads
 * the table directly, quadrant 1 mirrors it, quadrants 2/3 negate the
 * quadrant-0/1 results respectively. Table values approach 0xFFF at the
 * peak, consistent with a ~Q12 fixed-point sine. Distinct mechanism from
 * game/SinCosPoly.c's polynomial approximation - a separate, simpler sine
 * implementation used elsewhere. 2 callers found (0x80107A30, 0x80107AD8),
 * both still unclaimed.
 */
s16 TableSin(s32 arg0) {
    u32 idx = arg0 & 0xFFF;

    if (idx < 0x400) {
        return lbl_8025C1E0[(u16) idx];
    }
    if (idx < 0x800) {
        return lbl_8025C1E0[0x3FF - (idx & 0x3FF)];
    }
    if (idx < 0xC00) {
        return -lbl_8025C1E0[idx & 0x3FF];
    }
    return -lbl_8025C1E0[0x3FF - (idx & 0x3FF)];
}
