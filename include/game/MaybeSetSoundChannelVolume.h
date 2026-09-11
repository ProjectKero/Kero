#ifndef _GAME_MAYBESETSOUNDCHANNELVOLUME
#define _GAME_MAYBESETSOUNDCHANNELVOLUME

#include <dolphin/types.h>

/* Not yet independently decompiled. Real return type is s32: game/
 * AmbientSoundChannel.c's own MaybeSetAmbientSoundChannelVolume meaningfully
 * returns this call's result (`return MaybeSetSoundChannelVolume(...)`),
 * while its sibling caller in the same file discards the result - a
 * void declaration there would just be the weaker, incomplete guess. */
s32 MaybeSetSoundChannelVolume(s32 channel, s32 pan, s32 volume);

#endif
