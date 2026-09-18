#include <dolphin/types.h>

/**
 * @note Address: 0x8011586C
 * @note Size: 0x74
 * @note Match: 100% (fuzzy)
 *
 * Advances a 16.16 fixed-point frame timer: does nothing if ctx+0x8C
 * ("frozen"/"paused") is non-zero. Otherwise picks a per-frame delta -
 * a fixed 0x200000 (32<<16) if the nested struct at ctx+0 has type 2 at
 * its own +8, else ctx's own +0xE0 field shifted left 5 (*32, kept in
 * the low 16 bits) - adds `delta << 16` into the fractional accumulator
 * at +0xDC (the type-2 case overflows this add out to exactly 0, since
 * 0x200000 is already pre-shifted), and on unsigned overflow (carry
 * into the whole part), adds `delta >> 16` plus 1 to the whole counter
 * at +0xD8 (type 2 always takes this "+32" path in practice, since its
 * own fractional add never carries the other way); otherwise just adds
 * `delta >> 16` (no +1) since no whole tick elapsed yet.
 */
void AdvanceAnimationTimer(void *ctx) {
    u32 delta;
    u32 fracBefore;
    s32 whole;

    if (*(u32 *) ((u8 *) ctx + 0x8C) != 0) {
        return;
    }

    if (*(u16 *) ((u8 *) * (void **) ctx + 8) != 2) {
        delta = (u32) *(s32 *) ((u8 *) ctx + 0xE0) << 5;
    } else {
        delta = 0x200000;
    }

    fracBefore = *(u32 *) ((u8 *) ctx + 0xDC);
    *(u32 *) ((u8 *) ctx + 0xDC) = fracBefore + (delta << 16);

    if (fracBefore > *(u32 *) ((u8 *) ctx + 0xDC)) {
        whole = *(s32 *) ((u8 *) ctx + 0xD8);
        fracBefore = whole;
        fracBefore = (s32) (delta >> 16) + fracBefore;
        *(s32 *) ((u8 *) ctx + 0xD8) = fracBefore + 1;
        return;
    }
    *(s32 *) ((u8 *) ctx + 0xD8) = *(s32 *) ((u8 *) ctx + 0xD8) + (s32) (delta >> 16);
}
