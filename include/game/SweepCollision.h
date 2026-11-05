#ifndef GAME_SWEEPCOLLISION_H
#define GAME_SWEEPCOLLISION_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/SweepQuery.h"
#include "game/SweepQueryContext.h"
#include "game/PlaneOutcode.h"
#include "game/ShapeRecord.h"
#include "game/ParseResourceBlobAndComputeBounds.h"

struct SweepQueryContext;


struct Actor;

s32 ClipSegmentAgainstAabbPlanes(struct Actor *node, Vec *start, Vec *end);

/* Tests the sweep in `ctx` against the collision meshes of the model `entry`
 * of `node` (skinned to the current pose when they have blend weights); the
 * push goes to ctx->delta. PushSweepEndOutOfNode's mesh case. */
s32 PushSweepOutOfModelMeshes(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *entry);

s32 TestSweepVsFaceWithComputedNormal(SweepQueryContext *ctx, u16 *face, Vec *vertices);

/* PushSweepOutOfModelMeshes with the full six-sided bounds test.
 * FindNodeHitBySweep's mesh case. */
s32 TestSweepHitsModelMeshes(SweepQueryContext *ctx, Actor *node, ParsedBlobHeader *entry);

s32 AccumulateSweepAgainstFaceRecordList(Actor *node, Actor *actor, Vec *target, Vec *hitPosOut, f32 threshold);
s32 TestSweepVsFacePlaneAndPolygon(SweepQueryContext *ctx, u16 *face, Vec *vertices, Vec *normal);
BOOL PushSweepEndOutOfNode(Actor *node, Actor *mover, Vec *from, Vec *to, f32 radius);
s32 PushPointOutOfCapsule(SweepQueryContext *ctx, Actor *node);
s32 TestSweepVsFaceMesh(SweepQueryContext *ctx, Actor *node, ShapeRecord *shape);
s32 TestLocalSweepVsFacePlaneAndPolygon(SweepQueryContext *ctx, u16 *face, Vec *vertices, Vec *normal);
s32 TestVerticalProbeVsActor(Actor *node, Actor *mover, Vec *pos, Vec *out, f32 threshold);
void ResolveCircleOverlapXZ(s32 count, struct Actor **array, f32 x, f32 y, struct Actor *actor, Vec *pt);
s32 TestSweepVsFacePlaneAndPolygonWithThreshold(SweepQueryContext *rec, Vec *vertices, u16 *face, Vec *normal, f32 threshold);
s32 ResolveSweepVsCapsuleNode(struct Actor *node, struct SweepQueryContext *ctx, s32 canStepUp, f32 threshold, f32 yPad);
s32 ResolveSweepVsQuadFootprint(Actor *node, struct Actor *ref, void *pos, f32 *outT, f32 radius, f32 yPad);
s32 FindNearestSteppableNodeY(struct Actor *actor, Vec *pos, f32 *outValue, void **outNode, f32 radius);
s32 ResolveActorSweepCollision(struct Actor *actor, Vec *dest, s32 canStepUp, f32 threshold, f32 yPad);
s32 CollectAabbNodesAlongClippedSegment(SweepQuery *outList, Actor *listHead, f32 *segA, f32 *segB);

/* Whether the segment from `start` by `delta` crosses `plane` from its front;
 * the crossing point goes to `hit` unless that is NULL. */
s32 SegmentHitsPlane(Plane *plane, Vec *start, Vec *delta, Vec *hit);

/* Whether the node's position, taken through `toLocal`, is within the node's
 * scaled shape radius of the box `box` (its minimum, then its maximum). */
s32 TestSphereNodeVsBox(Actor *actor, Vec *aabb, Mtx44 mtx);

/* Whether the 8 world-space `corners` of a box touch the node's sphere shape. */
s32 TestCapsuleNodeVsCorners(Actor *node, Vec *corners);

/* Whether any of the 8 world-space `corners` (a BuildAabbCorners result) is
 * inside the node's own box: 0 when all of them lie outside one face of it. */
s32 TestNodeBoxVsCorners(Actor *node, Vec *corners);

/* Fills query->hits with the nodes that touch the query's oriented box; returns
 * whether there are any. */
s32 CollectSweepQueryNodes(SweepQuery *query);

/* Tests a segment vs a Actor's own capsule shape - see
 * TestSegmentVsCapsuleNode's own doc comment. */
s32 TestSegmentVsCapsuleNode(SweepQueryContext *rec, Actor *node);

/* Tests the segment in `rec` against `node`'s face mesh, or against
 * `shape` (one of its shape table entry's face meshes) when given. */
s32 TestSegmentVsFaceNode(SweepQueryContext *rec, Actor *node, ShapeRecord *shape);

/* Tests the point `pos` against `node` for the
 * actor `self`, within `threshold`; returns non-zero on a hit. */
s32 TestPointVsActor(struct Actor *actor, struct Actor *node, Vec *pos, f32 threshold);

/* Collects every actor within `threshold` of the segment from `actor`'s
 * position to `*pos`, spliced into a list through listNext. */
Actor *CollectActorsAlongSweep(Actor *actor, Vec *pos, f32 threshold);

/* Whether a sweep from `from` to `to`, `radius` thick, touches any collision
 * node near `self`; the first node touched goes to `hitNode`. */
s32 FindNodeHitBySweep(Actor *actor, Actor **hitNode, Vec *from, Vec *to, f32 radius);

s32 TestPointInsideConvexFaceRegion(struct Actor *region, struct Actor *other);
BOOL TestActorAabbOverlap(Actor *node, f32 *boxMin, f32 *boxMax);
BOOL IsActorCollisionEnabled(Actor *node);
Actor *QueryCollisionTreeRange(Actor *node, f32 *boxMin, f32 *boxMax, s32 mask);

extern Vec g_skinnedVertices[0x100];

#endif
