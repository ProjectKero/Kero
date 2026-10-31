#ifndef GAME_GRABBERFLAGS_H
#define GAME_GRABBERFLAGS_H

/* Flag bits shared by the actors that take hold of the player (Bomb, Chomp,
 * MeteorCrater, BubbleGhost): the low bits of the `flags` halfword in their
 * extra data. */
#define GRABBER_FLAG_HOLDING 0x1         /* it has hold of the player (GrabFrog) */
#define GRABBER_FLAG_TRACKER_RUNNING 0x2 /* its StartStepTracker timed-event log is running */

#endif
