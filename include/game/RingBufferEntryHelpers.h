#ifndef GAME_RINGBUFFERENTRYHELPERS_H
#define GAME_RINGBUFFERENTRYHELPERS_H

#include <dolphin/types.h>

void AppendS32RingBufferEntry(s32 a, s32 b);
void SetMountaintopTier(s32 a, s32 b, f32 c, s32 d);
void AppendSecondTimedPoint(s32 a, Vec *b, f32 c);
void AppendTimedPoint(s32 a, Vec *b, f32 c);

#endif
