#ifndef GAME_INITPADRUMBLECHANNELTABLE_H
#define GAME_INITPADRUMBLECHANNELTABLE_H

#include <dolphin/types.h>
#include "game/VibrationWaveformChannel.h"

void *InitPadRumbleChannelTable(void);

/* The 4-channel pad rumble table (0x24 bytes per channel), allocated at boot
 * by InitPadRumbleChannelTable. */
extern PadRumbleTable *g_padRumbleChannels;

#endif
