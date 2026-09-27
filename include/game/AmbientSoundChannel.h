#ifndef GAME_AMBIENTSOUNDCHANNEL_H
#define GAME_AMBIENTSOUNDCHANNEL_H

#include <dolphin/types.h>

void UpdateAmbientSoundChannel(void);
s32 SetAmbientSoundChannelVolume(s32 unused, s32 volume, s32 fadeMs);
void SetAmbientSoundChannel(s32 unused, s32 channelPlusOne);

#endif
