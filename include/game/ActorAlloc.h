#ifndef GAME_ACTORALLOC_H
#define GAME_ACTORALLOC_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"

void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t);
void ReleaseActorFromScene(Actor *actor);
Actor *AllocAnimationFrames(Actor *owner);

/* Stores `value` into the extra data's 16-bit field at +0x28. Called by
 * OpSetAnimationFramesRepeats with a full script argument word. */
void *SetAnimationFramesRepeats(Actor *actor, s32 value);

/* Appends `frame`, held for `duration` seconds, with `mode` to the motion
 * frame sequence of `actor` (its AnimationNodeState's AnimationFrames). */
void AppendAnimationFrame(Actor *actor, u16 frame, f32 duration, s32 mode);

void ResetAnimationPlayback(Actor *actor);
void ReleaseActorPoolNode(Actor *node);
Actor *AllocChildActorWithShapeRecordBuffer(Actor *parent);

#endif
