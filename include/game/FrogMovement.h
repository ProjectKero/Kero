#ifndef GAME_FROGMOVEMENT_H
#define GAME_FROGMOVEMENT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ModelExtraData.h"
#include <dolphin/mtx.h>
#include "game/MotionSweep.h"
#include "game/ShotMeter.h"
#include "game/PlaneOutcode.h"

s32 SnapActorToAttachPoints(struct Actor *host, struct Actor *actor);

void SetFrogEnergyTexture(struct Actor *actor, struct ModelExtraData *obj);

s32 PickRewindRank(struct Actor *actor, s32 rank);

void RewindActorSnapshot(struct Actor *anim, s32 rank);

s32 GetSweepPathApexPoint(Actor *actor, Vec *dest);

/* Finds the ground height under `pos` (its y is updated to the height found)
 * for `actor`, whose reach is in `obj`. Returns -1 with no surface, 0 for
 * the course mesh, 1 for a probed surface, 3 for a steppable node; `hitOut` (if
 * not NULL) receives the node found. */
s32 FindGroundHeightForActor(Actor *actor, struct ModelExtraData *obj, Vec *pos, Actor **hitOut);

/* ModelExtraData.surface: the ground state under the frog, copied from the
 * collision face it stands on (g_scene->courseMesh->cachedKind). The upper byte is the
 * kind of ground, which picks the landing sound, whether the frog bounces and which
 * slide pose it takes; the low byte is a signed grip: the more positive, the more of
 * its speed the frog loses each frame (the speed scale is 0.9 - 0.1 * grip / 128),
 * and at SURFACE_GRIP_MAX it stops dead. */
#define SURFACE_TYPE_MASK 0xFF00
#define SURFACE_OUT_OF_BOUNDS 0x8000 /* loses the shot: the kill planes 15 courses lay under the course (lava, water, the outer field), and what the code sets when there is nothing under the frog */

/* The upper byte of `surface`, by what the code does with each kind. What the ground is in the
 * game is not known; the names say how it behaves.
 *  - SLIPPERY_300/700 and the SLIDE_* kinds put a landed frog into the slip or slide pose of the
 *    same number (SLIDE_SLOPE: the slope pose), and none of them bounces. The Rock item ("makes
 *    frogs so heavy they don't slip") makes the SLIPPERY kinds bounce like ordinary ground. The Ice planet's
 *    flat ice and the City planet's floors and ramps are SLIPPERY_300/700, their grip byte saying how
 *    slippery (city4's chutes, grip -128, do not damp the slide at all). A slip that runs off 0x300 hops; off 0x700 it
 *    carries on into the halfpipe or hops off;
 *  - ROUGH (rough grass and sand), ROUGH_800 and SNOW (Ice planet snow) play the rough-ground
 *    landing sound, damp the frog's slide more and raise dust; ROUGH_800 and SNOW bounce once,
 *    ROUGH not at all;
 *  - BOUNCE_COUNTS_TWICE uses up two bounces of the allowance and has its own landing sound on
 *    Ribbetopia; NO_BOUNCE_900 never bounces and lands silently.
 * No course uses SLIDE_SLOPE (0x500) or 0x600. A few stray faces carry upper bytes 0x39, 0x4A and
 * 0xFB, which no code tests, so they act as ordinary ground. */
#define SURFACE_BOUNCE_COUNTS_TWICE 0x100
#define SURFACE_ROUGH 0x200
#define SURFACE_SLIPPERY_300 0x300
#define SURFACE_HALFPIPE 0x400 /* the halfpipe slide down the Ice planet's mountain */
#define SURFACE_SLIDE_SLOPE 0x500
#define SURFACE_SLIPPERY_700 0x700
#define SURFACE_ROUGH_800 0x800
#define SURFACE_NO_BOUNCE_900 0x900
#define SURFACE_SNOW 0xA00
#define SURFACE_CUP_WALL 0xB00 /* the steep inside wall of a hole's cup: each of the three ResolvedCourseHandle.zones sits on a cup's rim, and the course script hangs the spinning hole marker above the aim zone. space1 also uses it on its sunken centre ring. The flight and skid skip their steep-wall tests on it so the frog can drop into the cup. city3 and ice3 build the same cups but leave their walls kind 0, so a frog can wall-splat on the rim there, slide down into the cup trigger and still score */

#define SURFACE_GRIP(surface) ((s8) (u8) (surface))
#define SURFACE_GRIP_MAX 0x7F

/* What the ground-height searches (FindGroundHeight, FindGroundHeightFromActorPos,
 * FindGroundHeightWithCourseMesh) found under the actor. */
typedef enum GroundHeightKind {
    GROUND_HEIGHT_NONE = -1,
    GROUND_HEIGHT_COURSE_MESH = 0,      /* a face of the course mesh (found through its octree) */
    GROUND_HEIGHT_FLOOR = 1,            /* a probed floor (or a ceiling the actor came up through) */
    GROUND_HEIGHT_LIQUID = 2,           /* the surface of an ACTOR_FLAG_LIQUID node */
    GROUND_HEIGHT_STEPPABLE_NODE = 3,   /* a steppable node; FindGroundHeight stores it through `hitOut` */
    GROUND_HEIGHT_LAVA = 4,             /* a liquid that is also ACTOR_FLAG_LAVA */
    GROUND_HEIGHT_WALL = 5              /* the nearest face leans slightly downward (normal.y < 0): also drops the frog into the hole (WALL_SPLAT); the plane is left in g_groundHitPlane */
} GroundHeightKind;

/* FindGroundHeightForActor for an actor's own position: the ground height under `actor`
 * is stored in `heightOut`, the node it came from in `hitOut` (if not NULL).
 * Returns the GroundHeightKind found. */
s32 FindGroundHeightFromActorPos(struct Actor *actor, struct ModelExtraData *obj, f32 *heightOut, Actor **hitOut);

s32 FindGroundHeightWithCourseMesh(struct Actor *actor, struct ModelExtraData *obj, f32 *heightOut, Actor **hitOut);

/* Writes a pointer through `hitOut`: UpdateWallSplatMovementState
 * reads it back when the result is GROUND_HEIGHT_STEPPABLE_NODE and stores it in obj->contact;
 * UpdateLandingMovementState and
 * UpdateFlightMovementState pass NULL. */
s32 FindGroundHeight(struct Actor *actor, struct ModelExtraData *obj, struct Actor **hitOut);

s32 FindGroundReachFraction(Actor *actor, ModelExtraData *extra, f32 *dst, f32 reach);

/* Looks for a steppable collision node in front of the actor, up to `reach`
 * ahead; the last one found goes to its extra data's supportNode. Returns
 * whether there is one. */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach);

/* What ProbePathGroundAhead found at the path point it looked ahead to. */
typedef enum PathGroundKind {
    PATH_GROUND_NO_HIT = 0,          /* the look-ahead point is on the path, but no contact node has ground within reach of it (or there are no contacts) */
    PATH_GROUND_SOLID = 1,           /* ground on a node that is not an ACTOR_FLAG_LIQUID node */
    PATH_GROUND_LIQUID = 2,          /* the surface of an ACTOR_FLAG_LIQUID node */
    PATH_GROUND_PAST_PATH_END = 3    /* the look-ahead point is past the path's last point: nothing is probed; `*pos` is that last point */
} PathGroundKind;

/* Writes a pointer through `hitOut`: DispatchFrogMovementState reads it
 * back (and its +0x10) after the call;
 * UpdateFlightMovementState passes NULL. */
PathGroundKind ProbePathGroundAhead(struct Actor *actor, struct ModelExtraData *obj, s32 steps, Vec *pos, struct Actor **hitOut);

/* Called from 5 sites across the ground/ledge-probe movement states. */
void ChooseGroundPose(Actor *actor, struct ModelExtraData *obj);

/* Finds the surface under `pos` for `actor` (whose ground movement state is
 * `obj`): the node it is tracking, else the course mesh's nearest surface, else
 * the probes of the entries under obj+0x110. Sets pos[1] (to the height found
 * plus the state's height offset), gives the surface normal to `outNormal`,
 * and returns the node found (or NULL). */
void *FindGroundUnderActor(Actor *actor, struct ModelExtraData *obj, Vec *pos, Vec *outNormal);

/* RefineActorGroundY's result: REFINE_GROUND_CONTACT_HELD when the cached contact node still
 * holds; otherwise the nearest-node search's REFINE_GROUND_NODE_FOUND (0x10) if it found a node,
 * ORed with the GROUND_PROBE_* bits of the surfaces around the actor. */
#define REFINE_GROUND_CONTACT_HELD 0x8
#define REFINE_GROUND_NODE_FOUND 0x10

/* Moves `pos` (the frog's position) onto the ground under it: the cached
 * contact node's surface, else the nearest course mesh face or probed surface,
 * with `weight` added to the height. Returns 8 for the contact node,
 * otherwise FindNearestNodeAndStoreResult's 0x10 found flag OR'd with
 * FindSurfacesAboveAndBelow's surface bits. */
s32 RefineActorGroundY(struct Actor *actor, struct ModelExtraData *obj, Vec *pos, f32 weight);

/* Steps an actor's movement state machine by `dt`; `extra` is
 * actor->extraData. */
void DispatchFrogMovementState(Actor *actor, ModelExtraData *extra, f32 dt);

void UpdateHalfpipeMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateSlopeSlideMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateSlipMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateConveyorBeltMovementState(Actor *actor, ModelExtraData *obj, f32 dt);

void UpdateStrikeTrajectoryMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateWallSplatMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

s32 EnterLiquid(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateTrajectoryLandingSearchMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateRestingMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateHopOutMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateSwimMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateLavaDropMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateSplashDownMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

/* Moves `actor` by its animation's root motion and settles it on the ground;
 * returns 1 when it is on a slope steep enough to slide down. */
s32 StepRootMotionOnGround(Actor *actor, ModelExtraData *obj, f32 dt);

void UpdateSkidMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateLandingMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateFlightMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateJumpToFlyMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdatePuttTrajectoryMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

void UpdateLavaBounceMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateLaunchTrajectoryMovementState(struct Actor *actor, struct ModelExtraData *obj, f32 dt);

void UpdateLockedLaunchTrajectoryMovementState(struct Actor *actor, struct ModelExtraData *extra, f32 dt);

s32 TryLandingBounce(struct Actor *actor, struct ModelExtraData *obj, u16 state114);

/* Starts a sweep for `actor` heading along `dir`: LaunchFrog's sibling that
 * takes a direction instead of two floats. Returns 1 when the sweep set up.
 * `angle` is unused, though the one caller (the Blizzard Monster's swirl
 * state) computes and passes it. */
s32 LaunchFrogAlong(Actor *actor, Vec *dir, f32 speed, f32 angle);

void StartJumpToFly(Actor *actor, Actor *target);

void StartRandomLob(Actor *actor, MotionSweep *sweep);

/* Every caller passes 0 for `flag` (1 would fire event 9 instead of 10); the
 * two floats go to the sub-record at extraData+0x110. */
void LaunchFrog(Actor *actor, s32 flag, f32 speed, f32 angle);

void StartPutt(Actor *actor, MotionSweep *sweep, ShotMeter *meter);

void StartFrogShot(Actor *actor, MotionSweep *sweep, ShotMeter *meter);

void GrabFrog(Actor *actor, s32 animChannel, s32 loop);

void SetMovementPose(Actor *actor, s32 pose);

/* The plane FindGroundHeightWithCourseMesh found when it returns GROUND_HEIGHT_WALL. */
extern Plane *g_groundHitPlane;

#endif
