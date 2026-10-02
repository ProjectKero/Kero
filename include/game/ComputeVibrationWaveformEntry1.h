#ifndef _GAME_COMPUTEVIBRATIONWAVEFORMENTRY1
#define _GAME_COMPUTEVIBRATIONWAVEFORMENTRY1

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

/* Vibration-waveform table entry 1 (of 4, 0-indexed) - see
 * game/AdvanceRumbleWaveforms.c's own doc comment for the table/indexing scheme.
 * Real 2-arg (channel, dt) shape shared by all 4 table entries. */
void ComputeVibrationWaveformEntry1(VibrationWaveformChannel *arg0, f32 farg0);

#endif
