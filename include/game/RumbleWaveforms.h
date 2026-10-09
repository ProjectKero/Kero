#ifndef GAME_RUMBLEWAVEFORMS_H
#define GAME_RUMBLEWAVEFORMS_H

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

/* Vibration-waveform table entry 3 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. */
void ComputeVibrationWaveformEntry3(VibrationWaveformChannel *arg0, f32 farg0);

/* Vibration-waveform table entry 2 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. */
void RumbleWaveformDecay(VibrationWaveformChannel *arg0, f32 farg0);

/* Vibration-waveform table entry 1 (of 4, 0-indexed) - see
 * game/AdvanceRumbleWaveforms.c's own doc comment for the table/indexing scheme.
 * Real 2-arg (channel, dt) shape shared by all 4 table entries. */
void ComputeVibrationWaveformEntry1(VibrationWaveformChannel *arg0, f32 farg0);

/* Vibration-waveform table entry 0 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. Also
 * game/InitRumbleChannelPattern.c's own hardcoded default pattern. */
void RumbleWaveformRamp(VibrationWaveformChannel *arg0, f32 farg0);

/* The waveform step of each channel kind (VibrationWaveformFlags.kind - 1). */
extern void (*g_rumbleWaveformSteps[4])(VibrationWaveformChannel *channel, f32 dt);

#endif
