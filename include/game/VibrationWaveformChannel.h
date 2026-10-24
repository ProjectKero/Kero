#ifndef _GAME_VIBRATIONWAVEFORMCHANNEL
#define _GAME_VIBRATIONWAVEFORMCHANNEL

#include <dolphin/types.h>
#include "game/VibrationWaveformFlags.h"

/* One vibration-waveform channel record - the object the g_rumbleWaveformSteps callback
 * table entries are invoked with as `channel + 4` (see AdvanceRumbleWaveforms.c). Shared by
 * the four table callbacks: RumbleWaveformPulse, RumbleWaveformDecay,
 * RumbleWaveformSine, RumbleWaveformRamp. Offsets/types from each callback's
 * retail disasm. */
typedef struct VibrationWaveformChannel {
    VibrationWaveformFlags flags; /* +0x00 - active bit + reserved */
    u8 padIndex;                  /* +0x01 - the pad this channel drives (InitPadRumbleChannelTable) */
    u8 direction;                 /* +0x02 - 0 = ramp up, 1 = ramp down */
    u8 output;                    /* +0x03 - quantized from value */
    f32 level;                    /* +0x04 - channel's own level, decremented by dt */
    u8 pad08[8];                  /* +0x08 */
    f32 value;                    /* +0x10 - the ramped value */
    f32 rateUp;                   /* +0x14 - ramp-up rate */
    f32 rateDown;                 /* +0x18 - ramp-down rate */
    f32 bound;                    /* +0x1C - zero short-circuit bound */
    f32 max;                      /* +0x20 - ramp-up target */
} VibrationWaveformChannel;

/* The pad rumble table (g_padRumbleChannels): one channel per pad. */
typedef struct PadRumbleTable {
    s32 enabled;                          /* +0x00: the vibration option (SetRumbleEnabled); motors only start while set */
    VibrationWaveformChannel channels[4]; /* +0x04 */
} PadRumbleTable;

#endif
