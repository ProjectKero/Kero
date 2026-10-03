#ifndef GAME_SCENEVIEWCONSTANTS_H
#define GAME_SCENEVIEWCONSTANTS_H

#include <dolphin/types.h>

/* 5.0f: how fast a camera's look target catches up with its goal, per second. */
extern const f32 kSceneViewCatchUpRate;

/* 1e-7: smallest change the orbit camera's easing bothers with. */
/* 0.0625: fraction of the way the orbit camera's pitch eases per step. */
/* 0.1: how much the orbit camera's follow distance shrinks per step while geometry pushes it. */
/* 2.0: the follow distance stops shrinking there. */
/* 0.01: squared distance at which the eye counts as having reached eyeGoal. */
/* 0.25: fraction of the way the eye closes toward eyeGoal per step. */
/* Smallest eye distance the spring camera acts on. */

/* pi and 180.0: degrees to radians for the duel camera's orbit angle. */
/* 0.1: the eye distance a duel camera starts out easing toward. */

/* -1.0, 30 degrees in radians (and its negative), 1.0 and 1.5: the rebound camera's constants. */

/* 0.99999994, 0.45 and -2.0: the reaction shot cameras' constants. */

#endif
