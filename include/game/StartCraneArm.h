#ifndef GAME_STARTCRANEARM_H
#define GAME_STARTCRANEARM_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/Scene.h"

/* Puts `node` back to the orientation and position it saved, starts it
 * turning (state 1) and plays its sound. Does nothing for NULL. */
void StartCraneArm(Actor *node);

/* Puts `node` back to the orientation and position it saved and stops its
 * turn (mode 0). Does nothing for NULL. */
void ResetCraneArm(Actor *node);

/* Makes `node` a crane arm (code 0x32) and saves its
 * orientation and position in it, then resets it to them. */
void InitCraneArm(Actor *node);

/* Per-frame update of a crane arm: while turning, the saved
 * orientation is rotated by an eased quarter turn over two seconds; at the
 * end it stops (state 2) and plays another sound. */
void TickCraneArm(Scene *scene, Actor *node);

#endif
