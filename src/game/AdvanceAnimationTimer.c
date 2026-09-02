#include <dolphin/types.h>

/**
 * @note Address: 0x8011586C
 * @note Size: 0x74
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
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
 * `delta >> 16` (no +1) since no whole tick elapsed yet. Only 2 direct `bl` callers found
 * (0x801171C4, 0x801173BC), neither yet identified. Real struct/field
 * names unconfirmed.
 *
 * raw_bytes_match 4/29 words differ, all in the "+1" carry path: retail
 * schedules `lwz whole` before `srwi delta>>16`, this compile does the
 * reverse. Tried materializing both operands into separate named
 * locals in the retail order - no change, so this is a pure MWCC
 * scheduling choice for this expression shape, not something source
 * restructuring can influence (same class of gap as
 * MaybeSendQueueMessage, game/SendQueueMessage.c). Accepted as a
 * documented NonMatching plateau.
 */
void MaybeAdvanceAnimationTimer(void *ctx) {
    u32 delta;
    u32 fracBefore;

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
        *(s32 *) ((u8 *) ctx + 0xD8) = *(s32 *) ((u8 *) ctx + 0xD8) + (s32) (delta >> 16) + 1;
        return;
    }
    *(s32 *) ((u8 *) ctx + 0xD8) = *(s32 *) ((u8 *) ctx + 0xD8) + (s32) (delta >> 16);
}
