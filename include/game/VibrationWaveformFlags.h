#ifndef _GAME_VIBRATIONWAVEFORMFLAGS
#define _GAME_VIBRATIONWAVEFORMFLAGS

#include <dolphin/types.h>

/* Real codegen for this byte's clear (in game/ComputeVibrationWaveformEntry3.c/RumbleWaveformDecay.c/
 * ComputeVibrationWaveformEntry1.c/RumbleWaveformRamp.c) uses `rlwimi` with a materialized 0
 * register (an INSERT), not a mask-with-`&=` (`rlwinm`/`clrlwi`) -
 * the tell for a real C bitfield write, not manual bit twiddling. */
typedef struct VibrationWaveformFlags {
    u8 kind : 7;     /* +0x0, bits 0x02-0x80 - which g_rumbleWaveformSteps entry runs (kind - 1); 0 when idle */
    u8 active : 1;   /* +0x0, bit 0x01 - real meaning unconfirmed (cleared when the waveform finishes) */
} VibrationWaveformFlags;

#endif
