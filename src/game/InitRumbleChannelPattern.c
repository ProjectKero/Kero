#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"
#include "game/InitRumbleChannelPattern.h"

/**
 * @note Address: 0x8013F764
 * @note Size: 0x54
 * @note Match: 100.00% (fuzzy)
 *
 * Starts channel `index` of the pad rumble table (g_padRumbleChannels; its
 * channels follow a 4-byte header) on waveform 1, inactive and ramping
 * up from `bound` at `rateUp` toward `max`, then down at `rateDown`.
 */
void InitRumbleChannelPattern(void *table, s32 index, f32 rateUp, f32 rateDown, f32 max, f32 bound) {
    VibrationWaveformChannel *channel;

    if (table == NULL) {
        return;
    }
    channel = (VibrationWaveformChannel *) ((u8 *) table + index * sizeof(VibrationWaveformChannel) + 4);
    channel->flags.reserved = 1;
    channel->flags.active = 0;
    channel->direction = 0;
    channel->rateUp = rateUp;
    channel->rateDown = rateDown;
    channel->max = max;
    channel->bound = bound;
    channel->value = bound;
    channel->output = 0;
}
