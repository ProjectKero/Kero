#ifndef GAME_RINGBUFFERENTRYHELPERS_H
#define GAME_RINGBUFFERENTRYHELPERS_H

#include <dolphin/types.h>

void AppendS32RingBufferEntry(s32 actorWord, s32 colliderWord);
void SetMountaintopTier(s32 actorWord, s32 tier, f32 radius, s32 value);
void AppendSecondTimedPoint(s32 actorWord, Vec *point, f32 time);
void AppendTimedPoint(s32 actorWord, Vec *point, f32 time);

#endif
