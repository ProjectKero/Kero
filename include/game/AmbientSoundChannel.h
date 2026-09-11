#ifndef GAME_AMBIENTSOUNDCHANNEL_H
#define GAME_AMBIENTSOUNDCHANNEL_H

#include <dolphin/types.h>

void MaybeUpdateAmbientSoundChannel(void);
s32 MaybeSetAmbientSoundChannelVolume(s32 unused, s32 pan, s32 volume);
void MaybeSetAmbientSoundChannel(s32 unused, s32 channelPlusOne);

#endif
