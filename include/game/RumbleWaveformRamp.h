#ifndef GAME_RUMBLEWAVEFORMRAMP_H
#define GAME_RUMBLEWAVEFORMRAMP_H

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

/* Vibration-waveform table entry 0 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. Also
 * game/InitRumbleChannelPattern.c's own hardcoded default pattern. */
void RumbleWaveformRamp(VibrationWaveformChannel *arg0, f32 farg0);

#endif
