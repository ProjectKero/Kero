#ifndef GAME_PROJECTILESWEEP_H
#define GAME_PROJECTILESWEEP_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/SweepContact.h"
#include "game/SweepQuery.h"
#include "game/MotionSweep.h"
#include "game/NarrowSortedRange.h"
#include "game/SegmentHitsPolygon.h"

void DrawChampionAimRibbon(struct MotionSweep *sweep, s32 flag);

/* Collects the contacts of the sweep along `sweep->path` with the scene's
 * two collision-node lists into `sweep->contacts`, sorted. Always returns 0. */
s32 CollectSweepHits(MotionSweep *sweep);

int CompareSweepContacts(const void *a, const void *b);

/* Tests the sweep along the `count` points at `path` against `node` in the
 * query's frame and writes the contacts to `out`; returns how many. */
s32 CollectNodeSweepContacts(SweepQuery *query, Actor *node, Vec *path, int count, int apexStep, SweepContact *out);

/* Narrows the index range [*lo, *hi] of `elements` (sorted by key) to the
 * elements whose keys lie between `a` and `b`, given that the range may start
 * or end outside them. Returns whether any range is left. */
BOOL NarrowSortedRange(KeyedElement *elements, s32 *lo, s32 *hi, f32 a, f32 b);

/* Whether `segment` crosses the front of the convex planar polygon of `count`
 * `vertices` (facing along `normal`) within its length; fills in
 * `segment->hit` when it gets as far as the plane. */
s32 SegmentHitsPolygon(Segment *segment, s32 count, Vec *vertices, Vec *normal);

/* Sets up g_sweepQuery's frame for the `count - first` points of `path` from
 * `first` (its box, and axes that run along the path and across it) and
 * moves the nodes whose shape the path touches onto `sweep->touchedNodes`.
 * Returns 0 when the path is too short to have a direction or no node is
 * near it, 1 otherwise. */
s32 CollectSweepPathNodes(MotionSweep *sweep, Vec *path, s32 first, s32 count);

/* Whether `node` touches the swept path of `count` points from `path`, in the query's frame. */
s32 NodeTouchesSweepPath(SweepQuery *query, Actor *node, Vec *path, s32 count);

/* Marches the arc of `sweep` (launched from its origin along its heading) in
 * fine fixed steps, recording each point in `sweep->path`, until it comes down
 * on the ground or falls below the world; `useExtraAccel` adds the sweep's
 * extraAccel to the pull (unless the level is in mode 0x10). On landing it
 * fills in `landing` (where it came down), `sweep->landingNormal`,
 * `sweep->landed` and `sweep->pathCount`, and returns 1; 0 if it never
 * landed. */
s32 SimulateProjectileLanding(MotionSweep *sweep, Vec *landing, BOOL useExtraAccel);

/* Marches the arc of `sweep` (launched from its origin along its heading) in
 * fixed steps, recording each point in `sweep->path`, and writes to
 * `hitSteps` the index of every step that ends on the ground, stopping at
 * the first once the arc has passed its apex. Returns how many steps hit the
 * ground, or minus that if the arc fell below the world first. `unused` is
 * not read. */
s32 FindProjectileGroundHits(MotionSweep *sweep, void *unused, u16 *hitSteps);

f32 CalcProjectileRange(f32 speed, f32 angle, f32 divisor);
f32 CalcProjectileSpeed(f32 range, f32 angle, f32 divisor);

extern SweepQuery g_sweepQuery;
extern Vec g_polygonScratch[64];

#endif
