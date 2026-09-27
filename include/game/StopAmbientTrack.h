#ifndef _GAME_STOPAMBIENTTRACK
#define _GAME_STOPAMBIENTTRACK

#include <dolphin/types.h>

/* Unloads whatever ambient track channel `channelIndex` has loaded. */
void StopAmbientTrack(s32 channelIndex);

void ReleaseAmbientTrack(s32 trackId);
s32 FindAmbientTrackChannel(s32 trackId);
s32 FindChannelForTrack(s32 trackId);

#endif
