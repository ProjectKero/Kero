#include <dolphin/types.h>
#include "game/fn_8010CFB8.h"
#include "game/fn_80113368.h"
#include "game/fn_8011C1CC.h"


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
 * TRUE 100% (2026-09-04, was 19/54 words differ). The real fix touched
 * 3 things retail's disasm actually does, all different from the first
 * decompile's guesses: (1) each branch stores its raw, UNCLAMPED delta
 * result straight to `ctx+0x12C` (a real store, not just a local) - the
 * clamp then re-reads that field fresh rather than reusing a cached
 * "value" local; (2) the final byte1 extraction (`packed>>0x10`) is a
 * genuine fresh re-read of `*event`, not a reuse of the `packed` local
 * cached at function entry (retail's own `lwz` for this specific field
 * uses the event-pointer register, not the already-loaded word); (3)
 * the clamp's middle "> 0x7F" case must produce a plain `s32`-typed
 * intermediate, not a `u16` one - assigning the ternary
 * `(v > 0x7F) ? 0x7F : v` (an `int`-promoted expression) into a `u16`
 * local forces MWCC to emit a real `clrlwi` truncation-mask instruction
 * that retail's own object doesn't have (retail relies on the trailing
 * `sth`'s natural 16-bit store truncation instead). All 3 fixes
 * combined close the gap exactly.
 */
void MaybeAdjustClampedFieldFromEvent(void *ctx, u32 *event) {
    u32 packed = *event;
    s32 result;
    u16 v;

    if ((u8) (packed >> 24) == 0) {
        *(u16 *) ((u8 *) ctx + 0x12C) = *(u16 *) ((u8 *) ctx + 0x12C) + (s8) (u8) (packed >> 8);
    } else {
        *(u16 *) ((u8 *) ctx + 0x12C) = *(u8 *) ((u8 *) ctx + 0x12F) + (s8) (u8) (packed >> 8);
    }

    v = *(u16 *) ((u8 *) ctx + 0x12C);
    if ((s16) v < 0) {
        result = 0;
    } else {
        result = (v > 0x7F) ? 0x7F : v;
    }
    *(u16 *) ((u8 *) ctx + 0x12C) = result;
    *(s8 *) ((u8 *) ctx + 0x12E) = (s8) (*event >> 0x10);

    if (fn_80113368(ctx) != 0) {
        fn_8011C1CC(*(u8 *) ((u8 *) ctx + 0x121), *(u8 *) ((u8 *) ctx + 0x122),
                    (u8) *(u16 *) ((u8 *) ctx + 0x12C));
    }

    *event = 4;
    fn_8010CFB8(ctx, event);
}
