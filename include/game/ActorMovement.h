#ifndef GAME_ACTORMOVEMENT_H
#define GAME_ACTORMOVEMENT_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/AbandonGroundMovement.h"
#include "game/CommitSwingHitReaction.h"
#include "game/RenderSlotExtraData.h"
#include "game/DispatchActorMovementState.h"
#include "game/FindGroundHeight.h"
#include <dolphin/mtx.h>
#include "game/FindGroundHeightForActor.h"
#include "game/FindGroundHeightFromActorPos.h"
#include "game/FindGroundHeightWithOctree.h"
#include "game/FindGroundUnderActor.h"
#include "game/PickRewindRank.h"
#include "game/ProbePathGroundAhead.h"
#include "game/RefineActorGroundY.h"
#include "game/RewindActorSnapshot.h"
#include "game/SetThrowKindTexture.h"
#include "game/SnapActorToAttachPoints.h"
#include "game/MotionSweep.h"
#include "game/ShotMeter.h"
#include "game/ChampionDraw.h"
#include "game/TryLandingBounce.h"
#include "game/UpdateBounceTrajectoryMovementState.h"
#include "game/UpdateGroundLedgeProbeMovementState.h"
#include "game/UpdateGroundProbeMovementState.h"
#include "game/UpdateGroundSlideMovementState.h"
#include "game/UpdateHoleCompletionMovementState.h"
#include "game/UpdateJumpToFlyMovementState.h"
#include "game/UpdateLaunchTrajectoryMovementState.h"
#include "game/UpdateLockedLaunchTrajectoryMovementState.h"
#include "game/UpdateLockedThrowTrajectoryMovementState.h"
#include "game/UpdateSurfaceSlideMovementState.h"
#include "game/UpdateSwingRotationMovementState.h"
#include "game/UpdateSwingTrajectoryMovementState.h"
#include "game/UpdateTexturedSurfaceRollMovementState.h"
#include "game/UpdateThrowTrajectoryMovementState.h"
#include "game/UpdateTrajectoryFallbackSearchMovementState.h"
#include "game/UpdateTrajectoryGroundNormalMovementState.h"
#include "game/UpdateTrajectoryLandingSearchMovementState.h"
#include "game/UpdateYBlendMovementState.h"
#include "game/UpdateYWindowMovementState.h"

s32 SnapActorToAttachPoints(struct Actor *host, struct Actor *actor);
void SetThrowKindTexture(struct Actor *actor, struct RenderSlotExtraData *obj);
s32 PickRewindRank(struct Actor *actor, s32 rank);
void RewindActorSnapshot(struct Actor *anim, s32 rank);
s32 GetSweepPathApexPoint(Actor *actor, Vec *dest);

/* Finds the ground height under `pos` (its y is updated to the height found)
 * for `actor`, whose reach is in `obj`. Returns -1 with no surface, 0 for
 * the octree, 1 for a probed surface, 3 for a steppable node; `hitOut` (if
 * not NULL) receives the node found. */
s32 FindGroundHeightForActor(Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, Actor **hitOut);

/* FindGroundHeightForActor for an actor's own position: the ground height under `actor`
 * is stored in `heightOut`, the node it came from in `hitOut` (if not NULL).
 * Returns the kind of surface found (-1 none, 0 octree, 1 probed floor or
 * ceiling, 2 platform, 3 steppable node). */
s32 FindGroundHeightFromActorPos(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *heightOut, Actor **hitOut);

s32 FindGroundHeightWithOctree(struct Actor *actor, struct RenderSlotExtraData *obj, f32 *heightOut, Actor **hitOut);

/* Real signature derived from the richest of its 3 real callers
 * (game/UpdateHoleCompletionMovementState.c, which genuinely reads back a written `void *`
 * through this 3rd out-param - case 3 of its own switch on the return
 * value stores it to `obj+8`). game/UpdateTrajectoryGroundNormalMovementState.c/game/UpdateTrajectoryFallbackSearchMovementState.c
 * both always pass literal 0 for this argument (their own local externs
 * previously typed it `s32 zero`) - compiles identically to a NULL
 * void**, not a real disagreement, just a less precise type at those 2
 * call sites. */
s32 FindGroundHeight(struct Actor *actor, struct RenderSlotExtraData *obj, void **hitOut);

s32 FindGroundReachFraction(Actor *actor, RenderSlotExtraData *extra, f32 *dst, f32 reach);

/* Looks for a steppable collision node in front of the actor, up to `reach`
 * ahead; the last one found goes to its extra data's supportNode. Returns
 * whether there is one. */
s32 FindSteppableNodeAhead(Actor *actor, f32 reach);

/* Real signature derived from the richer of its 2 real callers
 * (game/DispatchActorMovementState.c, which genuinely reads back a written `void *`
 * through this 5th out-param - `hitOut != NULL` / `hitOut->0x10` are both
 * read after the call). game/UpdateTrajectoryFallbackSearchMovementState.c always passes literal 0 for
 * this argument (its own local extern previously typed it `s32 zero`) -
 * compiles identically to a NULL void**, not a real disagreement. */
s32 ProbePathGroundAhead(struct Actor *actor, struct RenderSlotExtraData *obj, s32 kind, Vec *pos, void **hitOut);

/* Confirmed via ground-truth disasm: 2 args (actor,obj), no meaningful
 * return - every real call site (5 across this ground/ledge-probe
 * cluster) discards the result and the body never sets r3/f1 for a
 * return before any of its `blr` paths. `actor`'s own field reads
 * (+0x38/+0x50/+0x5C/+0x64) confirm it's a real `Actor*` - matches
 * `Actor.posX`/`Actor.rot[1]`/`Actor.rot[2]`. */
void AbandonGroundMovement(Actor *actor, struct RenderSlotExtraData *obj);

/* Finds the surface under `pos` for `actor` (whose ground movement state is
 * `obj`): the node it is tracking, else the octree's nearest surface, else
 * the probes of the entries under obj+0x110. Sets pos[1] (to the height found
 * plus the state's height offset), gives the surface normal to `outNormal`,
 * and returns the node found (or NULL). */
void *FindGroundUnderActor(Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, Vec *outNormal);

/* Moves `pos` (a walker's position) onto the ground under it: the cached
 * contact node's surface, else the nearest octree node or probed surface,
 * with `weight` added to the height. Returns 8 for the contact node,
 * otherwise FindNearestNodeAndStoreResult's 0x10 found flag OR'd with
 * FindSurfacesAboveAndBelow's surface bits. */
s32 RefineActorGroundY(struct Actor *actor, struct RenderSlotExtraData *obj, Vec *pos, f32 weight);

/* Steps an actor's movement state machine by `dt`; `extra` is
 * actor->extraData. */
void DispatchActorMovementState(Actor *actor, RenderSlotExtraData *extra, f32 dt);

void UpdateGroundProbeMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateGroundSlideMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 dt);
void UpdateSurfaceSlideMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 dt);
void UpdateScrollSurfaceMovementState(Actor *actor, RenderSlotExtraData *obj, f32 dt);
void UpdateThrowTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateHoleCompletionMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
s32 CommitSwingHitReaction(struct Actor *actor, struct RenderSlotExtraData *obj, f32 farg0);
void UpdateTrajectoryLandingSearchMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateTexturedSurfaceRollMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateSwingTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 dt);
void UpdateSwingRotationMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 dt);
void UpdateYWindowMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateYBlendMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);

/* Moves `actor` by its animation's root motion and settles it on the ground;
 * returns 1 when it is on a slope steep enough to slide down. */
s32 StepRootMotionOnGround(Actor *actor, RenderSlotExtraData *obj, f32 dt);

void UpdateGroundLedgeProbeMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateTrajectoryGroundNormalMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateTrajectoryFallbackSearchMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateJumpToFlyMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateLockedThrowTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateBounceTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateLaunchTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
void UpdateLockedLaunchTrajectoryMovementState(struct Actor *arg0, struct RenderSlotExtraData *arg1, f32 farg0);
s32 TryLandingBounce(struct Actor *actor, struct RenderSlotExtraData *obj, u16 state114);

/* Starts a sweep for `actor` heading along `dir`: ResetWalkerForLaunch's sibling that
 * takes a direction instead of two floats. Returns 1 when the sweep set up. */
/* `angle` is never read by the body, but the one caller (the Blizzard
 * Monster's swirl state) computes it into f2 before the call. */
s32 StartWalkerLaunch(Actor *actor, Vec *dir, f32 speed, f32 angle);

void StartJumpToFly(Actor *actor, Actor *target);
void StartRandomLob(Actor *actor, MotionSweep *sweep);

/* Every caller passes 0 for `flag` (1 would fire event 9 instead of 10); the
 * two floats go to the sub-record at extraData+0x110. */
void ResetWalkerForLaunch(Actor *actor, s32 flag, f32 arg2, f32 arg3);

void StartWalkerSweep(Actor *actor, MotionSweep *sweep, ShotMeter *meter);
void StartWalkerSweepUnscaled(Actor *actor, MotionSweep *sweep, ShotMeter *meter);
void GrabFrog(Actor *actor, s32 anim, s32 holdFlag);

/* Real 1st param is Actor* - confirmed via game/AbandonGroundMovement.c's own
 * actor->rot[1]/rot[2]/posX field reads feeding this exact argument,
 * and this function's own actor->extraData/posX field accesses. */
void SetMovementPose(Actor *actor, s32 b);

#endif
