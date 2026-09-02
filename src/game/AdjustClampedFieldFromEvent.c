#include <dolphin/types.h>

extern u32 fn_80113368(void *ctx);
extern void fn_8011C1CC(u8 a, u8 b, u8 c);
extern void fn_8010CFB8(void *ctx, u32 *event);

/**
 * @note Address: 0x8010D658
 * @note Size: 0xD8
 *
 * Confirmed via ground-truth disasm - logic/relocations fully correct
 * (including the mixed signed/unsigned clamp: the low-bound check
 * sign-extends the halfword, the high-bound check does not). Unpacks a
 * 32-bit event word: byte 3 (top) selects whether the adjustment base
 * is ctx+0x12C (u16) or ctx+0x12F (u8), byte 2 (bits 8-15, signed) is
 * added to it, and the result is clamped to [0, 0x7F] and stored back
 * at ctx+0x12C. Byte 1 (bits 16-23) is stored at ctx+0x12E. If
 * fn_80113368(ctx) (still auto-blob passthrough) is non-zero, forwards
 * ctx+0x121/+0x122 and the clamped value to fn_8011C1CC. Finally
 * overwrites the event word with 4 and calls fn_8010CFB8(ctx, event).
 * Only one direct `bl` caller found (0x801107E4), not yet identified.
 * Real struct/field names unconfirmed - looks like an input/calibration
 * event handler given the packed-event and clamped-byte-range shape.
 *
 * NonMatching: 19/54 words differ, all in the delta-extraction (each
 * branch recomputes the signed byte from `packed` rather than sharing
 * one local, matching retail's real duplication - tried this) and the
 * [0, 0x7F] clamp (tried both `if/else-if` orderings and a separate
 * "clamped" local; retail's exact register reuse there wasn't
 * reproduced). Not chased further this pass.
 */
void MaybeAdjustClampedFieldFromEvent(void *ctx, u32 *event) {
    u32 packed = *event;
    u16 value;
    u16 result;

    if ((u8) (packed >> 24) == 0) {
        value = *(u16 *) ((u8 *) ctx + 0x12C) + (s8) (u8) (packed >> 8);
    } else {
        value = *(u8 *) ((u8 *) ctx + 0x12F) + (s8) (u8) (packed >> 8);
    }

    if ((s16) value < 0) {
        result = 0;
    } else if (value > 0x7F) {
        result = 0x7F;
    } else {
        result = value;
    }
    *(u16 *) ((u8 *) ctx + 0x12C) = result;
    *(s8 *) ((u8 *) ctx + 0x12E) = (s8) (packed >> 0x10);

    if (fn_80113368(ctx) != 0) {
        fn_8011C1CC(*(u8 *) ((u8 *) ctx + 0x121), *(u8 *) ((u8 *) ctx + 0x122),
                    (u8) *(u16 *) ((u8 *) ctx + 0x12C));
    }

    *event = 4;
    fn_8010CFB8(ctx, event);
}
