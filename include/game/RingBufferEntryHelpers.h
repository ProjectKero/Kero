#ifndef GAME_RINGBUFFERENTRYHELPERS_H
#define GAME_RINGBUFFERENTRYHELPERS_H

#include <dolphin/types.h>

struct Actor;

void AddMountaintopCollider(struct Actor *actor, struct Actor *collider);
void SetMountaintopTier(struct Actor *actor, s32 tier, f32 radius, s32 value);
void AppendSecondTimedPoint(struct Actor *actor, Vec *point, f32 time);
void AppendTimedPoint(struct Actor *actor, Vec *point, f32 time);

#endif
