#ifndef GAME_ANIMBLENDSTATE_H
#define GAME_ANIMBLENDSTATE_H

#include <dolphin/types.h>

struct Actor;

/* The start of a vertex-animated actor's extraData. The actor is drawn as
 * a blend between two keyframes of its shape (DrawAnimBlendShapeNode), and
 * a frame-sequence animation node advances the keyframes and the weight
 * (UpdateFrameSequenceAnimation). */
typedef struct AnimBlendState {
    u16 fromShape;            /* 0x00: the keyframe it is leaving, a shape table index */
    u16 toShape;              /* 0x02: the keyframe it is heading to */
    f32 weight;               /* 0x04: 0 shows fromShape, 1 shows toShape */
    u8 pad08[4];
    u8 *vertexBuffer;         /* 0x0C: the blended vertices */
    s32 vertexStride;         /* 0x10: bytes per blended vertex */
    u8 pad14[4];
    struct Actor *shapeChild; /* 0x18: the child that owns vertexBuffer (AllocChildActorWithShapeRecordBuffer) */
} AnimBlendState;

#endif
