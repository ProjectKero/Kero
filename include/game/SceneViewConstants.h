#ifndef GAME_SCENEVIEWCONSTANTS_H
#define GAME_SCENEVIEWCONSTANTS_H

#include <dolphin/types.h>

/* 5.0f: how fast a camera's look target catches up with its goal, per second. */
extern const f32 kSceneViewCatchUpRate;

/* 1e-7: smallest change the orbit camera's easing bothers with. */
extern const f32 kSceneViewEpsilon;
/* 0.0625: fraction of the way the orbit camera's pitch eases per step. */
extern const f32 kSceneViewPitchEase;
/* 0.1: how much the orbit camera's follow distance shrinks per step while geometry pushes it. */
extern const f32 kSceneViewPushbackShrink;
/* 2.0: the follow distance stops shrinking there. */
extern const f32 kSceneViewMinFollowDistance;
/* 0.01: squared distance at which the eye counts as having reached eyeGoal. */
extern const f32 kSceneViewGoalSnapDistSq;
/* 0.25: fraction of the way the eye closes toward eyeGoal per step. */
extern const f32 kSceneViewGoalCatchUp;
/* Smallest eye distance the spring camera acts on. */
extern const f32 kSceneViewSpringMinDistance;

/* pi and 180.0: degrees to radians for the duel camera's orbit angle. */
extern const f32 lbl_8029E510;
extern const f32 lbl_8029E514;
/* 0.1: the eye distance a duel camera starts out easing toward. */
extern const f32 lbl_8029E51C;

/* -1.0, 30 degrees in radians (and its negative), 1.0 and 1.5: the rebound camera's constants. */
extern const f32 lbl_8029EE1C;
extern const f32 lbl_8029EE24;
extern const f32 lbl_8029EE28;
extern const f32 kNegativeThirtyDegreesInRadians;
extern const f32 kOnePointFive;

/* 0.99999994, 0.45 and -2.0: the reaction shot cameras' constants. */
extern const f32 lbl_8029EE2C;
extern const f32 lbl_8029EE30;
extern const f32 lbl_8029EE38;

#endif
