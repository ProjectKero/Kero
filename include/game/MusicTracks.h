#ifndef GAME_MUSICTRACKS_H
#define GAME_MUSICTRACKS_H

#include <dolphin/types.h>

void PreloadMusicTrack(s32 value);
void PlayStreamTrackAsSe(s32 track);
void PlayStreamTrackAsBgm(s32 track);
void PlayStreamTrack(s32 track);

#endif
