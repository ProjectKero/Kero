#ifndef GAME_RUMBLEWAVEFORMDECAY_H
#define GAME_RUMBLEWAVEFORMDECAY_H

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

/* Vibration-waveform table entry 2 (of 4) - see game/AdvanceRumbleWaveforms.c's
 * own doc comment for the table/indexing scheme. Real 2-arg
 * (channel, dt) shape shared by all 4 table entries. */
void RumbleWaveformDecay(VibrationWaveformChannel *arg0, f32 farg0);

#endif
