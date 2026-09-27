#ifndef _GAME_STOPAMBIENTTRACK
#define _GAME_STOPAMBIENTTRACK

#include <dolphin/types.h>

/* Real 1-arg signature confirmed via direct disasm of the function's own
 * body (game/LevelStateExit.c's own loop calls it with a real channel
 * index, 7 down to 2, and it indexes g_ambientSoundChannelState by that
 * argument). See game/AmbientSoundChannel_2.c for a verified-matching
 * caller that legitimately declares this 0-arg instead - its own
 * `channel` parameter is already sitting in r3, untouched since
 * function entry, at the point of the call, so the real arg arrives
 * "for free" via register reuse (same dead-argument-setup pattern as
 * game/ReleasePoolNode.c's callers). */
void StopAmbientTrack(s32 channelIndex);

void ReleaseAmbientTrack(s32 trackId);
s32 FindAmbientTrackChannel(s32 trackId);

#endif
