#include <dolphin/types.h>
#include <dolphin/pad.h>
#include <stddef.h>

#include "game/StepPadRumbleChannels.h"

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
 * @note Match: 100%
 *
 * No-op if `channels` is NULL. Otherwise walks the 4-entry, 0x24-byte-stride
 * pad-rumble channel array `channels` (g_padRumbleChannels) and, for each channel `i`: if the channel's own
 * `+0x4` byte has bit 0 set, clears just that bit and calls
 * `PADStopMotorHard(i)`; then unconditionally clears the channel's own
 * `+0x4` byte down to just bit 0.
 */
void StepPadRumbleChannels(void *channels) {
    if (channels != NULL) {
        void *p = channels;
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
