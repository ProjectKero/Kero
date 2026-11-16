#ifndef GAME_SCENEVIEWCAMERAS_H
#define GAME_SCENEVIEWCAMERAS_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Scene.h"
#include "game/MotionSweep.h"
#include "game/Actor.h"

struct SceneView;

void StartSceneViewTransition(SceneView *view, f32 duration, Vec *eye, Vec *target);
void StartSceneViewCloseOrbit(struct SceneView *view, struct Actor *target);
void StartSceneViewFollow(SceneView *view, Actor *target, BOOL atTarget);
void StartSceneViewRebound(SceneView *view, Actor *target);
/* The framings StartSceneViewReactionShot picks from (SceneView.shot). */
typedef enum ReactionShot {
    REACTION_SHOT_RANDOM = -1,          /* picks 1 to 8 at random (8 falls back to the overhead shot) */
    REACTION_SHOT_OVERHEAD = 0,         /* SCENE_VIEW_FACING_UP: straight down from above the target */
    REACTION_SHOT_OVERHEAD_1 = 1,       /* the same as OVERHEAD */
    REACTION_SHOT_SIDE_BEHIND = 2,      /* SCENE_VIEW_SIDE_ORBIT: behind and above, to the left or right at random */
    REACTION_SHOT_NODE_OFFSET = 3,      /* SCENE_VIEW_LOOK_AT_TARGET: an offset turned by the target's node matrix */
    REACTION_SHOT_ABOVE_FRONT = 4,      /* SCENE_VIEW_SIDE_ORBIT: above and in front */
    REACTION_SHOT_ABOVE_BEHIND = 5,     /* SCENE_VIEW_SIDE_ORBIT: above and behind */
    REACTION_SHOT_BELOW_BEHIND = 6,     /* SCENE_VIEW_SIDE_ORBIT: below and behind */
    REACTION_SHOT_HEADING_OFFSET = 7    /* SCENE_VIEW_SIDE_LOOK: an offset turned by the target's heading */
} ReactionShot;

void StartSceneViewReactionShot(SceneView *view, Actor *target, Vec *pos, ReactionShot shot);
void PlaceFollowViewEye(SceneView *view, f32 yaw, f32 pitch, f32 distance);
void SetArcChaseGoals(struct SceneView *view, struct MotionSweep *sweep);

/* Puts `view`, the scene view ActivateSceneView just returned, on the chase
 * of the arc in `sweep`, the shot record at ctx+0x300; `keepEye` leaves the
 * eye goal where it is. */
void StartArcChaseCamera(SceneView *view, MotionSweep *sweep, s32 keepEye);

void StartSceneViewOverhead(struct SceneView *view, Vec *pos, Vec *heading, f32 height);

/* Resets a scene view's orbit camera tuning to its defaults. */
void ResetSceneViewOrbit(struct SceneView *view);

void OrbitSceneViewCamera(SceneView *view, Vec *direction, BOOL zoomed);
void SetVec3(Vec *dst, f32 x, f32 y, f32 z);
void SetSceneViewFollowTarget(struct SceneView *actor, Actor *srcVec, f32 f1, f32 f2, f32 f3);
void StepSceneViewFrames(SceneView *view, s32 frames);
void UpdateSceneViews(Scene *scene);

/* SCENE_VIEW_TRANSITION: blends the view's eye and orientation from where it started
 * to where it is going over the transition's duration, then goes back to
 * SCENE_VIEW_IDLE. */
void UpdateSceneViewTransition(SceneView *view, f32 dt);

/* SCENE_VIEW_SIDE_LOOK: looks at the followed actor plus the offset, with an up
 * vector perpendicular to both the line of sight and `sideAxis`. */
void UpdateSceneViewSideLook(SceneView *view, f32 dt);

void UpdateSceneViewLookAtTarget(SceneView *view, f32 dt);

/* SCENE_VIEW_SIDE_ORBIT: the eye sits off the followed actor along `sideAxis`,
 * turned into the actor's heading, looking at the actor. */
void UpdateSceneViewSideOrbit(SceneView *view, f32 dt);

/* SCENE_VIEW_FACING_UP: eye offset from the followed actor along `sideAxis`,
 * looking at the actor with a horizontal up vector. */
void UpdateSceneViewFacingUp(SceneView *view, f32 dt);

void UpdateFollowSceneViewCamera(SceneView *view, f32 dt);

/* SCENE_VIEW_CHASE_TARGET: the look target eases toward the followed actor. */
void UpdateSceneViewChaseTarget(SceneView *view, f32 dt);

/* SCENE_VIEW_SPRING_FOLLOW: the eye is pulled toward the follow distance from eyeGoal
 * as on a damped spring, and pushed out of the level geometry. */
void UpdateSceneViewSpringFollow(SceneView *view, f32 dt);

void UpdateSceneViewOverhead(SceneView *view, f32 dt);

/* Camera modes 1 and 17: the eye orbits the followed actor at the follow
 * distance and pitch, easing toward them. */
void UpdateSceneViewOrbitFollow(SceneView *view, f32 dt);

/* How fast a camera's look target catches up with its goal, per second. */
extern f32 kSceneViewCatchUpRate;

/* Gives `dst` the camera and look target of `src`, the follow start at
 * `src`'s eye, and re-aims it. */
void CopySceneViewCamera(SceneView *dst, SceneView *src);

void UpdateSceneViewIdle(SceneView *view, f32 dt);

#endif
