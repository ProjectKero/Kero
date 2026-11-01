#ifndef GAME_PADRUMBLE_H
#define GAME_PADRUMBLE_H

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

void AdvanceRumbleWaveforms(PadRumbleTable *table, f32 dt);

void DriveRumbleMotor(PadRumbleTable *rumble, s32 vibration);

PadRumbleTable *InitPadRumbleChannelTable(void);

void InitRumbleChannelPattern(PadRumbleTable *table, s32 index, f32 rateUp, f32 rateDown, f32 max, f32 bound);

/* Vibration-waveform table entry 3 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. */
void RumbleWaveformSine(VibrationWaveformChannel *channel, f32 dt);

/* Vibration-waveform table entry 2 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. */
void RumbleWaveformDecay(VibrationWaveformChannel *channel, f32 dt);

/* Vibration-waveform table entry 1 (of 4, 0-indexed) - see
 * game/AdvanceRumbleWaveforms.c's own doc comment for the table/indexing scheme.
 * Real 2-arg (channel, dt) shape shared by all 4 table entries. */
void RumbleWaveformPulse(VibrationWaveformChannel *channel, f32 dt);

/* Vibration-waveform table entry 0 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. Also
 * game/InitRumbleChannelPattern.c's own hardcoded default pattern. */
void RumbleWaveformRamp(VibrationWaveformChannel *channel, f32 dt);

/* The waveform step of each channel kind (VibrationWaveformFlags.kind - 1). */
extern void (*g_rumbleWaveformSteps[4])(VibrationWaveformChannel *channel, f32 dt);

void SetRumbleEnabled(s32 *enabledFlag, s32 enabled);

void StepPadRumbleChannels(PadRumbleTable *table);

#endif
