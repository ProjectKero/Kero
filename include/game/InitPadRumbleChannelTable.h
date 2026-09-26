#ifndef GAME_INITPADRUMBLECHANNELTABLE_H
#define GAME_INITPADRUMBLECHANNELTABLE_H

#include <dolphin/types.h>

void *InitPadRumbleChannelTable(void);

/* The 4-channel pad rumble table (0x24 bytes per channel), allocated at boot
 * by InitPadRumbleChannelTable. */
extern void *g_padRumbleChannels;

#endif
