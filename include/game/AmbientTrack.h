#ifndef GAME_AMBIENTTRACK_H
#define GAME_AMBIENTTRACK_H

#include <dolphin/types.h>

/* Unloads whatever ambient track channel `channelIndex` has loaded. */
void StopAmbientTrack(s32 channelIndex);

void ReleaseAmbientTrack(s32 trackId);
s32 FindAmbientTrackChannel(s32 trackId);
s32 FindChannelForTrack(s32 trackId);

s32 LoadAndPlayAmbientTrackFromDvd(s32 channel, s32 trackIndex);

s32 PlayAmbientTrack(s32 channel, s32 trackIndex);

#endif
