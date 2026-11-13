#ifndef _GAME_VIBRATIONWAVEFORMCHANNEL
#define _GAME_VIBRATIONWAVEFORMCHANNEL

#include <dolphin/types.h>

/* A rumble waveform's state byte (RumbleWaveformSine, RumbleWaveformDecay,
 * RumbleWaveformPulse, RumbleWaveformRamp). */
typedef struct VibrationWaveformFlags {
    u8 kind : 7;     /* +0x0, bits 0x02-0x80 - which g_rumbleWaveformSteps entry runs (kind - 1); 0 when idle */
    u8 active : 1;   /* +0x0, bit 0x01 - real meaning unconfirmed (cleared when the waveform finishes) */
} VibrationWaveformFlags;

/* One vibration-waveform channel record - the object the g_rumbleWaveformSteps callback
 * table entries are invoked with as `channel + 4` (see AdvanceRumbleWaveforms (game/PadRumble.c)). Shared by
 * the four table callbacks: RumbleWaveformPulse, RumbleWaveformDecay,
 * RumbleWaveformSine, RumbleWaveformRamp. */
typedef struct VibrationWaveformChannel {
    VibrationWaveformFlags flags; /* +0x00 - active bit + reserved */
    u8 padIndex;                  /* +0x01 - the pad this channel drives (InitPadRumbleChannelTable) */
    u8 direction;                 /* +0x02 - 0 = ramp up, 1 = ramp down */
    u8 output;                    /* +0x03 - quantized from value */
    f32 level;                    /* +0x04 - channel's own level, decremented by dt */
    f32 pulseLevels[2];           /* +0x08 - RumbleWaveformPulse: the level it restarts from, per direction */
    f32 value;                    /* +0x10 - the ramped value */
    f32 rateUp;                   /* +0x14 - ramp-up rate */
    f32 rateDown;                 /* +0x18 - ramp-down rate */
    union {
        struct {
            f32 bound;            /* +0x1C - zero short-circuit bound */
            f32 max;              /* +0x20 - ramp-up target */
        };
        f32 pulseStrengths[2];    /* +0x1C - RumbleWaveformPulse: the strength per direction */
    };
} VibrationWaveformChannel;

/* The pad rumble table (g_padRumbleChannels): one channel per pad. */
typedef struct PadRumbleTable {
    s32 enabled;                          /* +0x00: the vibration option (SetRumbleEnabled); motors only start while set */
    VibrationWaveformChannel channels[4]; /* +0x04 */
} PadRumbleTable;

#endif
