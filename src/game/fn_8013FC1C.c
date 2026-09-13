#include <dolphin/types.h>
#include <dolphin/pad.h>
#include "game/fn_8013FC1C.h"

/* Retail's real codegen for this byte's 2 writes below uses `rlwimi`
 * with a materialized 0 register (an INSERT, not a mask-with-`&=`) -
 * the tell for a real C bitfield write, not manual bit twiddling. */
typedef struct RumbleChannelFlags {
    u8 reserved : 7; /* +0x4, bits 0x02-0x80 - real meaning unconfirmed */
    u8 active : 1;   /* +0x4, bit 0x01 - gates the PADStopMotorHard call below */
} RumbleChannelFlags;

/**
 * @note Address: 0x8013FC1C
 * @note Size: 0x84
 *
 * First-time decompile of a previously fully-unclaimed gap. No-op if
 * `a` is NULL (0). Otherwise walks the 4-entry, 0x24-byte-stride
 * pad-rumble "channel" array `a` (same real array
 * game/InitPadRumbleChannelTable.c/game/fn_8013F7B8.c/game/fn_8013F894.c
 * already document, base cached project-wide as `lbl_8029C068`) and, for
 * each channel `i`: if the channel's own `+0x4` byte has bit 0 set,
 * clears just that bit and calls `PADStopMotorHard(i)`; then
 * unconditionally clears the channel's own `+0x4` byte down to just bit
 * 0 (bits 1-7). The 2 separate bit-clear operations (rather than a
 * single `+0x4 = 0`) are retail's own real instruction shape - the net
 * effect happens to always be `+0x4 = 0` either way (bit 0 is 0 going
 * into the 2nd clear on both paths), but this exact 2-step form is
 * required to match retail's real, slightly redundant-looking codegen.
 *
 * TRUE 100% match (report.json). Needed: the `RumbleChannelFlags`
 * bitfield above (a plain `&=`/`|=` mask compiles to `rlwinm` without
 * a materialized 0 register, not retail's real `rlwimi`-with-r31
 * shape); testing `a` itself for NULL before creating the local `p`
 * copy (testing `p != NULL` instead merges the parameter-to-local move
 * and the compare into one `mr.`, which retail keeps as 2 separate
 * instructions); an explicit `(u32) a` cast on that same test (retail's
 * `cmplwi`, an unsigned compare, vs. the `cmpwi` a bare `s32 a != 0`
 * compiles to here); and declaring the loop counter `i` AFTER the
 * pointer local `p` (declaring it first, at the top of the function,
 * flips which of the 2 gets r29 vs r30).
 */
void fn_8013FC1C(s32 a) {
    if ((u32) a != 0) {
        void *p = (void *) a;
        s32 i;

        for (i = 0; i < 4; i++, p = (u8 *) p + 0x24) {
            RumbleChannelFlags *flags = (RumbleChannelFlags *) ((u8 *) p + 4);

            if (flags->active) {
                flags->active = 0;
                PADStopMotorHard(i);
            }
            flags = (RumbleChannelFlags *) ((u8 *) p + 4);
            flags->reserved = 0;
        }
    }
}
