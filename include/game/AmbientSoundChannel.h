#ifndef GAME_AMBIENTSOUNDCHANNEL_H
#define GAME_AMBIENTSOUNDCHANNEL_H

#include <dolphin/types.h>

/* Frames left before the ambient channel may change again. */
extern u8 g_ambientSoundFadeTimer;

void UpdateAmbientSoundChannel(void);
void SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs);
void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne);

#endif
