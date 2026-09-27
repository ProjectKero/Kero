#ifndef _GAME_SETSOUNDCHANNELVOLUME
#define _GAME_SETSOUNDCHANNELVOLUME

#include <dolphin/types.h>

/* Not yet independently decompiled. Real return type is s32: game/
 * AmbientSoundChannel.c's own SetAmbientSoundChannelVolume meaningfully
 * returns this call's result (`return SetSoundChannelVolume(...)`),
 * while its sibling caller in the same file discards the result - a
 * void declaration there would just be the weaker, incomplete guess. */
s32 SetSoundChannelVolume(s32 channel, s32 pan, s32 volume);

#endif
