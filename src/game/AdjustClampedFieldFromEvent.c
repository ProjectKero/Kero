#include <dolphin/types.h>
#include "game/fn_8010CFB8.h"
#include "game/fn_80113368.h"
#include "game/fn_8011C1CC.h"
#include "game/AdjustClampedFieldFromEvent.h"


/**
 * @note Address: 0x8010D658
 * @note Size: 0xD8
 * @note Match: 100% (fuzzy)
 *
 * Unpacks a 32-bit event word: byte 3 (top) selects whether the
 * adjustment base is ctx+0x12C (u16) or ctx+0x12F (u8), byte 2 (bits
 * 8-15, signed) is added to it, and the result is clamped to [0, 0x7F]
 * and stored back at ctx+0x12C. Byte 1 (bits 16-23) is stored at
 * ctx+0x12E. If fn_80113368(ctx) is non-zero, forwards ctx+0x121/+0x122
 * and the clamped value to inpSetMidiLastNote. Finally overwrites the event
 * word with 4 and tail-calls fn_8010CFB8(ctx, event), returning its
 * result directly.
 *
 * Return type fixed from `void` to `u32`: fn_8010CFB8 itself returns a
 * real "stop the loop" flag its own caller (game/fn_801101C0.c, the
 * master (ctx,event) dispatcher for this whole gap) consumes - disasm at
 * 0x8010D714-0x8010D72C shows this function's own epilogue never
 * reassigns r3 between the `bl fn_8010CFB8` and `blr`, i.e. r3 flows
 * straight through as this function's own return value too. Purely a
 * tail-call return-register pass-through - doesn't change a single
 * emitted instruction, so the existing 100% match is unaffected.
 */
u32 AdjustClampedFieldFromEvent(void *ctx, u32 *event) {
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
        inpSetMidiLastNote(*(u8 *) ((u8 *) ctx + 0x121), *(u8 *) ((u8 *) ctx + 0x122),
                    (u8) *(u16 *) ((u8 *) ctx + 0x12C));
    }

    *event = 4;
    return fn_8010CFB8(ctx, event);
}
