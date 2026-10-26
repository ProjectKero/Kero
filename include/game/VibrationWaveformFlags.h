#ifndef _GAME_VIBRATIONWAVEFORMFLAGS
#define _GAME_VIBRATIONWAVEFORMFLAGS

#include <dolphin/types.h>

/* A rumble waveform's state byte (RumbleWaveformSine, RumbleWaveformDecay,
 * RumbleWaveformPulse, RumbleWaveformRamp). */
typedef struct VibrationWaveformFlags {
    u8 kind : 7;     /* +0x0, bits 0x02-0x80 - which g_rumbleWaveformSteps entry runs (kind - 1); 0 when idle */
    u8 active : 1;   /* +0x0, bit 0x01 - real meaning unconfirmed (cleared when the waveform finishes) */
} VibrationWaveformFlags;

#endif
