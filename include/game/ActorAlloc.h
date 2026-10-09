#ifndef GAME_ACTORALLOC_H
#define GAME_ACTORALLOC_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ShapeRecord.h"

void *BlendShapePrimitiveVertices(void *dst, ShapePrimitive *from, ShapePrimitive *to, f32 t);
void ReleasePoolNodeFromScene(s32 arg0);
Actor *AllocActorType8Kind12(s32 initData);

/* value is s32-wide here, not s16: the real body (game/
 * SetActorExtraDataShortField0x28.c) only ever STORES this into a
 * 16-bit field (`*(s16 *)(extraData+0x28) = value`), which truncates
 * identically via `sth` no matter how wide the incoming parameter is
 * declared - so widening it lets the sole real caller (game/
 * KeroNatives_8002C040.c's OpSetActorExtraDataShortField0x28, which
 * forwards a raw un-narrowed argSlot word) use this header directly.
 * Verified 100% fuzzy-matched on both this function and its caller
 * after this change. */
void *SetActorExtraDataShortField0x28(Actor *actor, s32 value);

/* Appends `frame`, held for `duration` seconds, with `mode` to the motion
 * frame sequence of `actor` (its MotionNodeState's MotionFrames). */
void AppendMotionFrame(void *actor, u16 frame, f32 duration, s32 mode);

void ResetMotionPlayback(void *arg0);
void ReleaseActorPoolNode(void **nodeRef);
Actor *AllocChildActorWithShapeRecordBuffer(Actor *parent);

#endif
